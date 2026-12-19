// Offline test of the Briino-106 sound engine: plays every factory patch, checks that it
// sounds, does not clip and goes quiet after the release; checks voice allocation, HOLD and
// the patch file format; and writes a demo WAV (a tour of the patches) for the download page.
//   BriinoRenderTest [demo.wav]
#include <juce_audio_formats/juce_audio_formats.h>
#include <iostream>
#include <set>
#include "JunoEngine.h"
#include "Presets.h"
#include "PatchFile.h"

namespace
{
    constexpr double sr = 48000.0;
    int failures = 0;

    void check (bool ok, const juce::String& what)
    {
        if (! ok) { ++failures; std::cout << "FAIL: " << what << "\n"; }
    }

    struct Stats { float peak = 0, rms = 0; };
    Stats stats (const juce::AudioBuffer<float>& b, int start, int len)
    {
        Stats s; double sum = 0;
        len = std::min (len, b.getNumSamples() - start);
        for (int ch = 0; ch < b.getNumChannels(); ++ch)
            for (int i = start; i < start + len; ++i)
            {
                const float x = b.getSample (ch, i);
                s.peak = std::max (s.peak, std::abs (x));
                sum += (double) x * x;
            }
        s.rms = (float) std::sqrt (sum / std::max (1, len * b.getNumChannels()));
        return s;
    }

    // Renders in host-sized blocks.
    void render (briino::Engine& e, juce::AudioBuffer<float>& out, const juce::MidiBuffer& midi, int offset = 0)
    {
        const int block = 256;
        for (int pos = 0; pos < out.getNumSamples() - offset; pos += block)
        {
            const int n = std::min (block, out.getNumSamples() - offset - pos);
            juce::MidiBuffer part;
            for (const auto m : midi)
                if (m.samplePosition >= pos && m.samplePosition < pos + n)
                    part.addEvent (m.getMessage(), m.samplePosition - pos);
            juce::AudioBuffer<float> chunk (out.getArrayOfWritePointers(), 2, offset + pos, n);
            e.process (chunk, part);
        }
    }

    bool isLow (const std::string& name)
    {
        const juce::String n (name);
        return n.containsIgnoreCase ("bass") || n == "Kick" || n == "Tom" || n == "Thunder";
    }

    // Plays a chord (or a low note for basses) for `hold` seconds, then `tail` seconds more.
    juce::AudioBuffer<float> play (const briino::Patch& p, double hold, double tail)
    {
        briino::Engine e;
        e.prepare (sr);
        e.setPatch (p);
        juce::MidiBuffer midi;
        const bool low = isLow (p.name);
        std::vector<int> notes = low ? std::vector<int> { 36, 48 } : std::vector<int> { 57, 60, 64, 67 };
        if (juce::String (p.name).containsIgnoreCase ("lead") || p.name == "Ocarina" || p.name == "Soft Flute"
            || juce::String (p.name).containsIgnoreCase ("whistle") || p.name == "Theremin-ish")
            notes = { 69 };
        for (int k : notes) midi.addEvent (juce::MidiMessage::noteOn (1, k, (juce::uint8) 100), 0);
        for (int k : notes) midi.addEvent (juce::MidiMessage::noteOff (1, k), (int) (hold * sr));
        juce::AudioBuffer<float> out (2, (int) ((hold + tail) * sr));
        out.clear();
        render (e, out, midi);
        return out;
    }

    void testPatches()
    {
        const auto& bank = briino::factoryPatches();
        std::set<std::string> names;
        for (int i = 0; i < briino::numPatches; ++i)
        {
            const auto& p = bank[(size_t) i];
            const auto tag = juce::String (i < 64 ? "A" : "B") + juce::String ((i % 64) / 8 + 1) + juce::String (i % 8 + 1)
                           + " " + juce::String (p.name);
            check (! p.name.empty() && p.name.size() <= 16, tag + ": name of 1..16 letters");
            check (names.insert (p.name).second, tag + ": name used twice");

            const double hold = 1.5;
            const float releaseSec = briino::detail::envTime (p.envR, 12.0f);
            const double tail = juce::jlimit (1.0, 20.0, releaseSec * 2.5 + 0.6);
            const auto out = play (p, hold, tail);
            const auto held = stats (out, 0, (int) (hold * sr));
            const auto end = stats (out, out.getNumSamples() - (int) (0.2 * sr), (int) (0.2 * sr));
            bool finite = true;
            for (int ch = 0; ch < 2; ++ch)
                for (int s = 0; s < out.getNumSamples(); ++s) finite &= std::isfinite (out.getSample (ch, s));
            check (finite, tag + ": NaN or infinity");
            check (held.rms > 0.01f, tag + ": too quiet (rms " + juce::String (held.rms, 4) + ")");
            check (held.peak < 0.999f, tag + ": clips (peak " + juce::String (held.peak, 3) + ")");
            check (end.peak < 0.01f, tag + ": still sounds after the release (" + juce::String (end.peak, 4) + ")");
            std::cout << tag.paddedRight (' ', 24) << " rms " << juce::String (held.rms, 3) << "  peak " << juce::String (held.peak, 3) << "\n";
        }
    }

    // Loudness used to balance the factory patches: the loudest 100 ms (RMS) while the keys are held.
    float loudness (const juce::AudioBuffer<float>& b, int len)
    {
        const int win = (int) (0.1 * sr);
        float best = 0.0f;
        for (int s = 0; s + win <= len; s += win / 2) best = std::max (best, stats (b, s, win).rms);
        return best;
    }

    // Output level: one key (a low one for basses) at velocity 100 must come out at a healthy
    // level when the VOLUME control is at its default, as on hardware played into a mixer, and
    // a full chord must still stay below full scale (the output stage limits gently).
    juce::AudioBuffer<float> playNotes (const briino::Patch& p, std::vector<int> notes)
    {
        briino::Engine e;
        e.prepare (sr);
        e.setPatch (p);
        juce::MidiBuffer midi;
        for (int k : notes) midi.addEvent (juce::MidiMessage::noteOn (1, k, (juce::uint8) 100), 0);
        for (int k : notes) midi.addEvent (juce::MidiMessage::noteOff (1, k), (int) (1.0 * sr));
        juce::AudioBuffer<float> out (2, (int) (1.2 * sr));
        out.clear();
        render (e, out, midi);
        return out;
    }

    void testLevels()
    {
        std::vector<float> onePeak, oneLoud;
        float chordPeak = 0.0f;
        std::vector<float> chordPeaks;
        for (const auto& p : briino::factoryPatches())
        {
            const bool low = isLow (p.name);
            const auto one = playNotes (p, { low ? 36 : 60 });
            onePeak.push_back (stats (one, 0, one.getNumSamples()).peak);
            oneLoud.push_back (loudness (one, (int) (1.0 * sr)));
            const auto chord = playNotes (p, low ? std::vector<int> { 36, 48 } : std::vector<int> { 48, 55, 60, 64, 67, 72 });
            chordPeaks.push_back (stats (chord, 0, chord.getNumSamples()).peak);
            chordPeak = std::max (chordPeak, chordPeaks.back());
        }
        auto median = [] (std::vector<float> v) { std::sort (v.begin(), v.end()); return v[v.size() / 2]; };
        const float mp = median (onePeak), ml = median (oneLoud);
        std::cout << "Levels: one key median peak " << juce::String (mp, 3) << " ("
                  << juce::String (juce::Decibels::gainToDecibels (mp), 1) << " dB), median loudness "
                  << juce::String (ml, 3) << " (" << juce::String (juce::Decibels::gainToDecibels (ml), 1)
                  << " dB); chord peak median " << juce::String (median (chordPeaks), 3)
                  << ", loudest " << juce::String (chordPeak, 3) << "\n";
        check (mp > 0.2f, "one key is loud enough (median peak " + juce::String (mp, 3) + ")");
        check (chordPeak < 1.0f, "a six-note chord stays below full scale (peak " + juce::String (chordPeak, 3) + ")");
    }

    void testVoices()
    {
        briino::Engine e;
        e.prepare (sr);
        auto p = briino::initPatch();
        p.envR = 0.5f;
        e.setPatch (p);
        juce::MidiBuffer midi;
        for (int k = 0; k < 8; ++k) midi.addEvent (juce::MidiMessage::noteOn (1, 48 + k, (juce::uint8) 100), k * 100);
        juce::AudioBuffer<float> out (2, (int) (0.5 * sr));
        out.clear();
        render (e, out, midi);
        check (e.activeVoices() == briino::Engine::numVoices, "eight keys use all six voices, not more");

        // HOLD keeps notes after their keys are released, and lets go when switched off.
        briino::Engine h;
        h.prepare (sr);
        p.envR = 0.05f;
        h.setPatch (p);
        briino::Controls c; c.hold = true;
        h.setControls (c);
        juce::MidiBuffer m2;
        m2.addEvent (juce::MidiMessage::noteOn (1, 60, (juce::uint8) 100), 0);
        m2.addEvent (juce::MidiMessage::noteOff (1, 60), 1000);
        juce::AudioBuffer<float> o2 (2, (int) sr);
        o2.clear();
        render (h, o2, m2);
        check (stats (o2, (int) (0.8 * sr), (int) (0.2 * sr)).rms > 0.01f, "HOLD keeps the note sounding");
        c.hold = false;
        h.setControls (c);
        o2.clear();
        render (h, o2, {});
        check (stats (o2, (int) (0.6 * sr), (int) (0.4 * sr)).peak < 0.001f, "the note stops when HOLD is switched off");
    }

    void testFile()
    {
        const auto& bank = briino::factoryPatches();
        const auto json = briino::patchfile::toJson (bank);
        briino::Bank back;
        juce::String error;
        check (briino::patchfile::fromJson (json, back, error), "patch file reads back: " + error);
        check (briino::patchfile::sameAs (bank, back), "patch file round trip");
        check (! briino::patchfile::fromJson ("{\"x\":1}", back, error), "a wrong file is refused");
    }

    void writeDemo (const juce::File& file)
    {
        // A short tour: these patches, each held 2.2 s.
        const char* tour[] = { "Classic Strings", "Brass Section", "Waterfall Pad", "Juno Bass", "Prog Lead",
                               "Electric Piano", "Juno Pluck", "Choir Pad", "Funk Whistle", "Jump Stab",
                               "Deep House Bass", "Northern Lights", "Resonant Sweep", "Bell" };
        const auto& bank = briino::factoryPatches();
        juce::AudioBuffer<float> all (2, 0);
        for (const char* name : tour)
        {
            const auto* p = std::find_if (bank.begin(), bank.end(), [&] (const briino::Patch& x) { return x.name == name; });
            if (p == bank.end()) { check (false, juce::String ("demo patch missing: ") + name); continue; }
            auto out = play (*p, 2.2, 1.0);
            const int start = all.getNumSamples();
            all.setSize (2, start + out.getNumSamples(), true, true);
            for (int ch = 0; ch < 2; ++ch) all.copyFrom (ch, start, out, ch, 0, out.getNumSamples());
        }
        file.deleteFile();
        juce::WavAudioFormat wav;
        std::unique_ptr<juce::OutputStream> stream (file.createOutputStream().release());
        const auto options = juce::AudioFormatWriterOptions().withSampleRate (sr).withNumChannels (2).withBitsPerSample (24);
        if (auto writer = wav.createWriterFor (stream, options))
            writer->writeFromAudioSampleBuffer (all, 0, all.getNumSamples());
    }
}

int main (int argc, char** argv)
{
    if (argc > 1 && juce::String (argv[1]) == "--levels")
    {
        // Prints each factory patch's VCA level that gives the same loudness (tools/balance.py uses it).
        const auto& bank = briino::factoryPatches();
        for (const auto& p : bank)
        {
            const auto out = play (p, 1.5, 0.1);
            const float l = loudness (out, (int) (1.5 * sr));
            const float target = 0.10f * briino::detail::outputGain;   // the balance from before the output gain
            const float level = juce::jlimit (0.15f, 1.0f, p.vcaLevel * std::sqrt (target / std::max (l, 1.0e-5f)));
            std::cout << p.name << "\t" << juce::String (level, 2) << "\t" << juce::String (l, 4) << "\n";
        }
        return 0;
    }
    testPatches();
    testVoices();
    testLevels();
    testFile();
    if (argc > 1) writeDemo (juce::File::getCurrentWorkingDirectory().getChildFile (argv[1]));
    std::cout << (failures == 0 ? "All tests passed\n" : juce::String (failures) + " failures\n");
    return failures == 0 ? 0 : 1;
}
