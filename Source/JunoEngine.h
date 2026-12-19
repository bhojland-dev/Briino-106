#pragma once
#include <juce_audio_basics/juce_audio_basics.h>
#include <cmath>
#include <random>
#include "Patch.h"

// The Briino-106 sound engine, modelled on the Juno-106's signal path:
//   6 voices, each: DCO (saw, pulse with PWM, square sub-oscillator one octave down, white noise)
//   -> VCF (4-pole low pass with resonance, IR3109 style) -> VCA (ENV or GATE)
//   then for all voices together: HPF (4 positions) -> BBD chorus (I / II, stereo).
// One LFO (triangle, with delay) and one ADSR per voice, as on the original. No velocity.
namespace briino
{
    // Performance controls that are not part of a patch.
    struct Controls
    {
        float bend = 0.0f;       // bender lever, -1..1
        float mod = 0.0f;        // lever pushed forward / mod wheel, 0..1 (LFO onto the DCO)
        bool lfoTrig = false;    // LFO TRIG button held
        float bendDco = 0.3f, bendVcf = 0.0f, bendLfo = 0.5f;   // BENDER sliders, 0..1
        float volume = 0.75f;
        int transpose = 0;       // semitones
        bool hold = false;
    };

    namespace detail
    {
        inline float polyBlep (float t, float dt)
        {
            if (t < dt) { t /= dt; return t + t - t * t - 1.0f; }
            if (t > 1.0f - dt) { t = (t - 1.0f) / dt; return t * t + t + t + 1.0f; }
            return 0.0f;
        }

        struct OnePole   // smoothing
        {
            float y = 0.0f, a = 0.0f;
            void set (double sr, double ms) { a = (float) std::exp (-1.0 / (sr * ms * 0.001)); }
            float operator() (float x) { y = x + (y - x) * a; return y; }
        };

        // Output gain: one key at the default VOLUME peaks around -9 dBFS, like a hardware synth
        // into a line input. Before 0.1.1 it came out about 9.5 dB lower.
        constexpr float outputGain = 2.4f;

        // Clean up to 0.6, then a smooth knee up to 0.98 (-0.2 dBFS).
        inline float softLimit (float x)
        {
            const float a = std::abs (x);
            if (a <= 0.6f) return x;
            return std::copysign (0.6f + 0.38f * std::tanh ((a - 0.6f) / 0.38f), x);
        }

        // Exponential slider laws (time in seconds, frequency in Hz).
        inline float expMap (float v, float lo, float hi) { return lo * std::pow (hi / lo, juce::jlimit (0.0f, 1.0f, v)); }
        // Envelope slider: 1.5 ms at the bottom, `longest` seconds at the top, cubic in between.
        inline float envTime (float v, float longest) { v = juce::jlimit (0.0f, 1.0f, v); return 0.0015f + longest * v * v * v; }
    }

    class Engine
    {
    public:
        static constexpr int numVoices = 6;

        void prepare (double sampleRate)
        {
            sr = sampleRate;
            for (auto& v : voices) v = Voice {};
            for (auto& s : smooth) s.set (sr, 6.0);
            const int maxDelay = (int) (sr * 0.02) + 8;
            for (auto& d : delayLine) d.assign ((size_t) maxDelay, 0.0f);
            writePos = 0;
            hpfState = hpfState2 = bassState = 0.0f;
            dcL = dcR = dcXL = dcXR = 0.0f;
            bbdL1 = bbdL2 = bbdR1 = bbdR2 = 0.0f;
            lfoPhase = 0.0; chorusPhase = 0.0;
            lfoClock = 0.0;
            setPatch (patch);
        }

        void setPatch (const Patch& p) { patch = p; }
        const Patch& getPatch() const { return patch; }
        void setControls (const Controls& c)
        {
            const bool wasHolding = controls.hold;
            controls = c;
            if (wasHolding && ! c.hold && ! midiSustain) releaseHeld();
        }

        void allNotesOff()
        {
            for (auto& v : voices) { v.gate = false; v.sustained = false; }
        }

        // Renders into the buffer (1 or 2 channels), handling the MIDI in it.
        void process (juce::AudioBuffer<float>& buffer, const juce::MidiBuffer& midi)
        {
            const int n = buffer.getNumSamples();
            int pos = 0;
            for (const auto m : midi)
            {
                const int at = juce::jlimit (0, n, m.samplePosition);
                render (buffer, pos, at - pos);
                pos = at;
                handle (m.getMessage());
            }
            render (buffer, pos, n - pos);
        }

        int activeVoices() const
        {
            int c = 0;
            for (auto& v : voices) if (v.active) ++c;
            return c;
        }

        void noteOn (int note)
        {
            // The original assigns voices in turn, so a new note does not cut a releasing one.
            int chosen = -1;
            for (int i = 0; i < numVoices; ++i)
            {
                const int k = (nextVoice + i) % numVoices;
                if (! voices[(size_t) k].active) { chosen = k; break; }
            }
            if (chosen < 0)
                for (int i = 0; i < numVoices; ++i)
                {
                    const int k = (nextVoice + i) % numVoices;
                    if (! voices[(size_t) k].gate && ! voices[(size_t) k].sustained) { chosen = k; break; }
                }
            if (chosen < 0)
            {
                // All six held: take the oldest.
                chosen = 0;
                for (int i = 1; i < numVoices; ++i)
                    if (voices[(size_t) i].age < voices[(size_t) chosen].age) chosen = i;
            }
            nextVoice = (chosen + 1) % numVoices;

            if (! anyGate()) lfoClock = 0.0;    // the LFO delay starts again with the first key
            auto& v = voices[(size_t) chosen];
            v.note = note;
            v.gate = true;
            v.sustained = false;
            v.age = ++ageCounter;
            v.stage = Voice::Stage::attack;
            if (! v.active) { v.phase = 0.0f; v.subUp = true; v.env = 0.0f; v.gateAmp = 0.0f; }
            v.active = true;
        }

        void noteOff (int note)
        {
            for (auto& v : voices)
                if (v.gate && v.note == note)
                {
                    v.gate = false;
                    if (controls.hold || midiSustain) v.sustained = true;
                    else v.stage = Voice::Stage::release;
                }
        }

    private:
        struct Voice
        {
            enum class Stage { attack, decay, release, idle };
            int note = 60;
            bool gate = false, sustained = false, active = false;
            juce::uint64 age = 0;
            float phase = 0.0f;
            bool subUp = true;
            float env = 0.0f, gateAmp = 0.0f;
            Stage stage = Stage::idle;
            float s1 = 0, s2 = 0, s3 = 0, s4 = 0;   // filter states
        };

        bool anyGate() const
        {
            for (auto& v : voices) if (v.gate || v.sustained) return true;
            return false;
        }

        void releaseHeld()
        {
            for (auto& v : voices)
                if (v.sustained) { v.sustained = false; v.stage = Voice::Stage::release; }
        }

        void handle (const juce::MidiMessage& m)
        {
            if (m.isNoteOn()) noteOn (m.getNoteNumber());
            else if (m.isNoteOff()) noteOff (m.getNoteNumber());
            else if (m.isPitchWheel()) midiBend = (float) (m.getPitchWheelValue() - 8192) / 8192.0f;
            else if (m.isController() && m.getControllerNumber() == 1) midiMod = (float) m.getControllerValue() / 127.0f;
            else if (m.isController() && m.getControllerNumber() == 64)
            {
                const bool on = m.getControllerValue() >= 64;
                if (midiSustain && ! on && ! controls.hold) releaseHeld();
                midiSustain = on;
            }
            else if (m.isAllNotesOff() || m.isAllSoundOff()) allNotesOff();
        }

        void render (juce::AudioBuffer<float>& buffer, int start, int count)
        {
            if (count <= 0) return;
            const float invSr = (float) (1.0 / sr);
            const auto& p = patch;

            // Targets for the smoothed sliders.
            const float tFreq = p.vcfFreq, tRes = p.vcfRes, tPwm = p.dcoPwm, tSub = p.sub, tNoise = p.noise;
            const float tLevel = p.vcaLevel, tVol = controls.volume;

            const float lfoHz = detail::expMap (p.lfoRate, 0.1f, 22.0f);
            const float delayTime = 2.2f * p.lfoDelay * p.lfoDelay;     // then the same again to fade in
            const float attack = detail::envTime (p.envA, 3.0f);
            const float decay = detail::envTime (p.envD, 12.0f);
            const float release = detail::envTime (p.envR, 12.0f);
            const float attackStep = invSr / attack;
            const float decayCoef = std::exp (-4.0f * invSr / decay);
            const float releaseCoef = std::exp (-4.0f * invSr / release);
            const float gateCoef = std::exp (-invSr / 0.0012f);
            const float rangeSemis = p.range == 0 ? -12.0f : (p.range == 2 ? 12.0f : 0.0f);
            const float bendAmount = juce::jlimit (-1.0f, 1.0f, controls.bend + midiBend);
            const float modAmount = juce::jmax (controls.mod, midiMod, controls.lfoTrig ? 1.0f : 0.0f);
            const float bendSemis = bendAmount * controls.bendDco * 12.0f;
            const float bendOct = bendAmount * controls.bendVcf * 4.0f;
            const float sustain = p.envS;
            const float envSign = p.envNegative ? -1.0f : 1.0f;

            // High pass filter coefficients (global, after the voices).
            const float hpfHz = p.hpf == 2 ? 240.0f : 720.0f;
            const float hpfA = std::exp (-2.0f * juce::MathConstants<float>::pi * hpfHz * invSr);
            const float bassA = std::exp (-2.0f * juce::MathConstants<float>::pi * 90.0f * invSr);

            // Chorus: BBD delay swept by a triangle; the right side gets the inverted sweep.
            const double chorusHz = p.chorus == 1 ? 0.513 : 0.863;
            const float minDelay = 0.00166f, maxDelay = p.chorus == 1 ? 0.00535f : 0.00535f;
            const float bbdA = std::exp (-2.0f * juce::MathConstants<float>::pi * 8000.0f * invSr);
            const int dlSize = (int) delayLine[0].size();

            auto* left = buffer.getWritePointer (0);
            auto* right = buffer.getNumChannels() > 1 ? buffer.getWritePointer (1) : nullptr;

            for (int i = start; i < start + count; ++i)
            {
                const float freqV = smooth[0] (tFreq), res = smooth[1] (tRes), pwmV = smooth[2] (tPwm);
                const float subLvl = smooth[3] (tSub), noiseLvl = smooth[4] (tNoise);
                const float level = smooth[5] (tLevel), vol = smooth[6] (tVol);

                // LFO: triangle, -1..1, with the delay and fade in for the DCO and VCF.
                lfoPhase += lfoHz * invSr;
                if (lfoPhase >= 1.0) lfoPhase -= 1.0;
                const float tri = (float) (lfoPhase < 0.5 ? 4.0 * lfoPhase - 1.0 : 3.0 - 4.0 * lfoPhase);
                lfoClock += invSr;
                float lfoGain = 1.0f;
                if (delayTime > 0.0f)
                    lfoGain = juce::jlimit (0.0f, 1.0f, (float) (lfoClock - delayTime) / delayTime);
                const float lfo = tri * lfoGain;

                const float pitchMod = lfo * p.dcoLfo * p.dcoLfo * 7.0f + tri * modAmount * controls.bendLfo * 1.5f + bendSemis;
                const float pw = p.pwmManual ? 0.5f - 0.46f * pwmV : 0.5f - 0.46f * pwmV * (0.5f + 0.5f * tri);
                const float cutoffBase = freqV * 11.0f;   // octaves above 10 Hz
                const float k = 4.15f * std::pow (res, 0.8f);

                float mix = 0.0f;
                for (auto& v : voices)
                {
                    if (! v.active) continue;

                    // Envelope.
                    switch (v.stage)
                    {
                        case Voice::Stage::attack:
                            v.env += attackStep;
                            if (v.env >= 1.0f) { v.env = 1.0f; v.stage = Voice::Stage::decay; }
                            break;
                        case Voice::Stage::decay:
                            v.env = sustain + (v.env - sustain) * decayCoef;
                            break;
                        case Voice::Stage::release:
                            v.env *= releaseCoef;
                            break;
                        case Voice::Stage::idle: break;
                    }
                    const bool open = v.gate || v.sustained;
                    v.gateAmp = (open ? 1.0f : 0.0f) + (v.gateAmp - (open ? 1.0f : 0.0f)) * gateCoef;

                    // DCO.
                    const float semis = (float) (v.note + controls.transpose - 69) + rangeSemis + pitchMod;
                    const float hz = 440.0f * std::exp2 (semis / 12.0f);
                    const float dt = juce::jmin (0.45f, hz * invSr);
                    v.phase += dt;
                    if (v.phase >= 1.0f) { v.phase -= 1.0f; v.subUp = ! v.subUp; }
                    const float t = v.phase;

                    float osc = 0.0f;
                    if (p.saw) osc += (2.0f * t - 1.0f) - detail::polyBlep (t, dt);
                    if (p.pulse)
                    {
                        float pulse = t < pw ? 1.0f : -1.0f;
                        pulse += detail::polyBlep (t, dt);
                        float t2 = t - pw; if (t2 < 0.0f) t2 += 1.0f;
                        pulse -= detail::polyBlep (t2, dt);
                        osc += pulse;
                    }
                    if (subLvl > 0.0005f)
                    {
                        // Square one octave down: flips at each reset of the saw. The step is
                        // band limited like the saw's (up when subUp has just become true).
                        const float now = v.subUp ? 1.0f : -1.0f;
                        const float dir = t < dt ? now : (t > 1.0f - dt ? -now : 0.0f);
                        osc += (now + dir * detail::polyBlep (t, dt)) * subLvl;
                    }
                    if (noiseLvl > 0.0005f) osc += noise() * noiseLvl * 0.8f;
                    osc = osc * 0.5f + noise() * 0.0002f;   // the analog noise floor lets a self-oscillating filter start

                    // VCF: cutoff in octaves above 10 Hz.
                    float oct = cutoffBase
                              + p.vcfKybd * (float) (v.note + controls.transpose - 60) / 12.0f
                              + envSign * p.vcfEnv * v.env * 9.0f
                              + p.vcfLfo * lfo * 3.5f
                              + bendOct;
                    const float fc = juce::jlimit (8.0f, (float) sr * 0.45f, 10.0f * std::exp2 (oct));
                    const float g = std::tan (juce::MathConstants<float>::pi * fc * invSr);
                    const float G = g / (1.0f + g);
                    const float inv = 1.0f / (1.0f + g);
                    const float S = G * G * G * v.s1 * inv + G * G * v.s2 * inv + G * v.s3 * inv + v.s4 * inv;
                    const float G4 = G * G * G * G;
                    const float y4est = (G4 * osc + S) / (1.0f + k * G4);
                    float u = osc - k * y4est;
                    u = std::tanh (u * 1.1f) / 1.1f;
                    auto stage = [G] (float x, float& s) { const float vv = (x - s) * G; const float y = vv + s; s = y + vv; return y; };
                    const float y1 = stage (u, v.s1);
                    const float y2 = stage (y1, v.s2);
                    const float y3 = stage (y2, v.s3);
                    const float y4 = stage (y3, v.s4);
                    const float filtered = y4 * (1.0f + 0.45f * k);

                    const float amp = p.vcaGate ? v.gateAmp : v.env;
                    mix += filtered * amp;

                    if (v.stage == Voice::Stage::release && v.env < 0.0002f && v.gateAmp < 0.0002f)
                    {
                        v.active = false; v.stage = Voice::Stage::idle; v.env = 0.0f;
                        v.s1 = v.s2 = v.s3 = v.s4 = 0.0f;
                    }
                }

                // VCA level (the original's -10 .. +10 dB range around the middle).
                float x = mix * level * level * 2.0f;

                // HPF.
                if (p.hpf == 0)
                {
                    bassState = x + (bassState - x) * bassA;
                    x += bassState * 0.9f;
                }
                else if (p.hpf >= 2)
                {
                    hpfState = x + (hpfState - x) * hpfA;
                    x -= hpfState;
                    if (p.hpf == 3) { hpfState2 = x + (hpfState2 - x) * hpfA; x -= hpfState2; }
                }

                // Chorus.
                float outL = x, outR = x;
                delayLine[0][(size_t) writePos] = x;
                if (p.chorus > 0)
                {
                    chorusPhase += chorusHz * invSr;
                    if (chorusPhase >= 1.0) chorusPhase -= 1.0;
                    const float ct = (float) (chorusPhase < 0.5 ? 4.0 * chorusPhase - 1.0 : 3.0 - 4.0 * chorusPhase);
                    const float mid = 0.5f * (minDelay + maxDelay), half = 0.5f * (maxDelay - minDelay);
                    float wl = readDelay ((mid + half * ct) * (float) sr, dlSize);
                    float wr = readDelay ((mid - half * ct) * (float) sr, dlSize);
                    // The bucket brigade's own low pass (two poles) and a little hiss.
                    bbdL1 = wl + (bbdL1 - wl) * bbdA; bbdL2 = bbdL1 + (bbdL2 - bbdL1) * bbdA;
                    bbdR1 = wr + (bbdR1 - wr) * bbdA; bbdR2 = bbdR1 + (bbdR2 - bbdR1) * bbdA;
                    const float hiss = 0.00035f;
                    outL = 0.72f * (x + bbdL2 + noise() * hiss);
                    outR = 0.72f * (x + bbdR2 + noise() * hiss);
                }
                writePos = (writePos + 1) % dlSize;

                // DC blocker, output level and the output stage's soft limit.
                const float g = vol * vol * 1.4f * detail::outputGain;
                float yl = outL - dcXL + 0.9995f * dcL; dcXL = outL; dcL = yl;
                float yr = outR - dcXR + 0.9995f * dcR; dcXR = outR; dcR = yr;
                yl = detail::softLimit (yl * g);
                yr = detail::softLimit (yr * g);
                if (right != nullptr) { left[i] += yl; right[i] += yr; }
                else left[i] += 0.5f * (yl + yr);
            }
        }

        float readDelay (float delaySamples, int size) const
        {
            float rp = (float) writePos - delaySamples;
            while (rp < 0.0f) rp += (float) size;
            const int i0 = (int) rp;
            const float f = rp - (float) i0;
            const auto& d = delayLine[0];
            const float xm1 = d[(size_t) ((i0 - 1 + size) % size)], x0 = d[(size_t) i0];
            const float x1 = d[(size_t) ((i0 + 1) % size)], x2 = d[(size_t) ((i0 + 2) % size)];
            // Hermite interpolation.
            const float c1 = 0.5f * (x1 - xm1), c2 = xm1 - 2.5f * x0 + 2.0f * x1 - 0.5f * x2;
            const float c3 = 0.5f * (x2 - xm1) + 1.5f * (x0 - x1);
            return ((c3 * f + c2) * f + c1) * f + x0;
        }

        float noise() { return dist (rng); }

        double sr = 48000.0;
        Patch patch;
        Controls controls;
        std::array<Voice, numVoices> voices {};
        int nextVoice = 0;
        juce::uint64 ageCounter = 0;
        std::array<detail::OnePole, 7> smooth {};
        double lfoPhase = 0.0, chorusPhase = 0.0, lfoClock = 0.0;
        bool midiSustain = false;
        float midiBend = 0.0f, midiMod = 0.0f;
        float hpfState = 0.0f, hpfState2 = 0.0f, bassState = 0.0f;
        float bbdL1 = 0, bbdL2 = 0, bbdR1 = 0, bbdR2 = 0;
        float dcL = 0, dcR = 0, dcXL = 0, dcXR = 0;
        std::array<std::vector<float>, 1> delayLine;
        int writePos = 0;
        std::minstd_rand rng { 106 };
        std::uniform_real_distribution<float> dist { -1.0f, 1.0f };
    };
}
