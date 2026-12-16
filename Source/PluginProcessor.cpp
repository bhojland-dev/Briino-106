#include "PluginProcessor.h"
#include "PluginEditor.h"
#include "Presets.h"
#include "PatchFile.h"

namespace
{
    struct FloatParam { const char* id; const char* name; float briino::Patch::*field; };
    const FloatParam floatParams[] = {
        { "lfoRate", "LFO Rate", &briino::Patch::lfoRate },
        { "lfoDelay", "LFO Delay Time", &briino::Patch::lfoDelay },
        { "dcoLfo", "DCO LFO", &briino::Patch::dcoLfo },
        { "dcoPwm", "DCO PWM", &briino::Patch::dcoPwm },
        { "sub", "DCO Sub Osc", &briino::Patch::sub },
        { "noise", "DCO Noise", &briino::Patch::noise },
        { "vcfFreq", "VCF Freq", &briino::Patch::vcfFreq },
        { "vcfRes", "VCF Res", &briino::Patch::vcfRes },
        { "vcfEnv", "VCF Env", &briino::Patch::vcfEnv },
        { "vcfLfo", "VCF LFO", &briino::Patch::vcfLfo },
        { "vcfKybd", "VCF Kybd", &briino::Patch::vcfKybd },
        { "vcaLevel", "VCA Level", &briino::Patch::vcaLevel },
        { "envA", "Env Attack", &briino::Patch::envA },
        { "envD", "Env Decay", &briino::Patch::envD },
        { "envS", "Env Sustain", &briino::Patch::envS },
        { "envR", "Env Release", &briino::Patch::envR },
    };

    juce::AudioProcessorValueTreeState::ParameterLayout createLayout()
    {
        using namespace juce;
        AudioProcessorValueTreeState::ParameterLayout layout;
        const briino::Patch d = briino::factoryPatches()[0];
        auto add = [&] (const char* id, const char* name, float def)
        {
            layout.add (std::make_unique<AudioParameterFloat> (ParameterID { id, 1 }, name, NormalisableRange<float> (0.0f, 1.0f), def));
        };
        for (const auto& f : floatParams) add (f.id, f.name, d.*(f.field));
        layout.add (std::make_unique<AudioParameterChoice> (ParameterID { "range", 1 }, "DCO Range", StringArray { "16'", "8'", "4'" }, d.range));
        layout.add (std::make_unique<AudioParameterBool> (ParameterID { "pulse", 1 }, "DCO Pulse", d.pulse));
        layout.add (std::make_unique<AudioParameterBool> (ParameterID { "saw", 1 }, "DCO Saw", d.saw));
        layout.add (std::make_unique<AudioParameterChoice> (ParameterID { "pwmMode", 1 }, "PWM Mode", StringArray { "LFO", "MAN" }, d.pwmManual ? 1 : 0));
        layout.add (std::make_unique<AudioParameterInt> (ParameterID { "hpf", 1 }, "HPF Freq", 0, 3, d.hpf));
        layout.add (std::make_unique<AudioParameterChoice> (ParameterID { "envPolarity", 1 }, "VCF Env Polarity", StringArray { "+", "-" }, d.envNegative ? 1 : 0));
        layout.add (std::make_unique<AudioParameterChoice> (ParameterID { "vcaMode", 1 }, "VCA Mode", StringArray { "ENV", "GATE" }, d.vcaGate ? 1 : 0));
        layout.add (std::make_unique<AudioParameterChoice> (ParameterID { "chorus", 1 }, "Chorus", StringArray { "Off", "I", "II" }, d.chorus));
        add ("bendDco", "Bender DCO", 0.3f);
        add ("bendVcf", "Bender VCF", 0.0f);
        add ("bendLfo", "Bender LFO", 0.5f);
        add ("volume", "Volume", 0.75f);
        return layout;
    }
}

const juce::StringArray& BriinoProcessor::sliderIds()
{
    static const juce::StringArray ids = []
    {
        juce::StringArray s;
        for (const auto& f : floatParams) s.add (f.id);
        return s;
    }();
    return ids;
}

BriinoProcessor::BriinoProcessor()
    : AudioProcessor (BusesProperties().withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      state (*this, nullptr, "Briino106State", createLayout())
{
    bank = briino::factoryPatches();
}

bool BriinoProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto& out = layouts.getMainOutputChannelSet();
    return out == juce::AudioChannelSet::mono() || out == juce::AudioChannelSet::stereo();
}

void BriinoProcessor::prepareToPlay (double sampleRate, int)
{
    engine.prepare (sampleRate);
    keyboardState.reset();
}

briino::Patch BriinoProcessor::panelPatch() const
{
    briino::Patch p;
    auto v = [this] (const char* id) { return state.getRawParameterValue (id)->load(); };
    for (const auto& f : floatParams) p.*(f.field) = v (f.id);
    p.range = juce::jlimit (0, 2, (int) std::round (v ("range")));
    p.pulse = v ("pulse") > 0.5f;
    p.saw = v ("saw") > 0.5f;
    p.pwmManual = v ("pwmMode") > 0.5f;
    p.hpf = juce::jlimit (0, 3, (int) std::round (v ("hpf")));
    p.envNegative = v ("envPolarity") > 0.5f;
    p.vcaGate = v ("vcaMode") > 0.5f;
    p.chorus = juce::jlimit (0, 2, (int) std::round (v ("chorus")));
    return p;
}

void BriinoProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi)
{
    juce::ScopedNoDenormals noDenormals;
    buffer.clear();

    // The on-screen keys join the host's MIDI.
    keyboardState.processNextMidiBuffer (midi, 0, buffer.getNumSamples(), true);

    // Program changes choose a patch (0..127); KEY TRANSPOSE takes the next key instead of playing it.
    juce::MidiBuffer playable;
    for (const auto m : midi)
    {
        const auto msg = m.getMessage();
        if (msg.isProgramChange())
        {
            pendingProgram = msg.getProgramChangeNumber();
            triggerAsyncUpdate();
            continue;
        }
        if (keyTransposeArmed.load() && msg.isNoteOn())
        {
            transpose = juce::jlimit (-12, 12, msg.getNoteNumber() - 60);
            transposeOn = true;
            keyTransposeArmed = false;
            continue;
        }
        playable.addEvent (msg, m.samplePosition);
    }

    briino::Controls c;
    c.bend = lever.load();
    c.mod = leverMod.load();
    c.lfoTrig = lfoTrig.load();
    c.bendDco = state.getRawParameterValue ("bendDco")->load();
    c.bendVcf = state.getRawParameterValue ("bendVcf")->load();
    c.bendLfo = state.getRawParameterValue ("bendLfo")->load();
    c.volume = state.getRawParameterValue ("volume")->load();
    c.transpose = transposeOn.load() ? transpose.load() : 0;
    c.hold = hold.load();
    engine.setControls (c);
    engine.setPatch (panelPatch());
    engine.process (buffer, playable);
}

juce::AudioProcessorEditor* BriinoProcessor::createEditor()
{
    return new BriinoEditor (*this);
}

// ---------------------------------------------------------------------------- patches
juce::String BriinoProcessor::patchLabel (int index)
{
    index = juce::jlimit (0, briino::numPatches - 1, index);
    return juce::String (index < 64 ? "A" : "B") + juce::String ((index % 64) / 8 + 1) + juce::String (index % 8 + 1);
}

const juce::String BriinoProcessor::getProgramName (int index)
{
    if (! juce::isPositiveAndBelow (index, briino::numPatches)) return {};
    const juce::SpinLock::ScopedLockType l (bankLock);
    return patchLabel (index) + " " + juce::String (bank[(size_t) index].name);
}

void BriinoProcessor::setParam (const juce::String& id, float plainValue)
{
    if (auto* p = state.getParameter (id))
    {
        const float norm = p->convertTo0to1 (plainValue);
        if (std::abs (p->getValue() - norm) > 1.0e-6f)
            p->setValueNotifyingHost (norm);
    }
}

void BriinoProcessor::applyPatchToParameters (const briino::Patch& p)
{
    for (const auto& f : floatParams) setParam (f.id, p.*(f.field));
    setParam ("range", (float) p.range);
    setParam ("pulse", p.pulse ? 1.0f : 0.0f);
    setParam ("saw", p.saw ? 1.0f : 0.0f);
    setParam ("pwmMode", p.pwmManual ? 1.0f : 0.0f);
    setParam ("hpf", (float) p.hpf);
    setParam ("envPolarity", p.envNegative ? 1.0f : 0.0f);
    setParam ("vcaMode", p.vcaGate ? 1.0f : 0.0f);
    setParam ("chorus", (float) p.chorus);
}

void BriinoProcessor::selectPatch (int index)
{
    if (! juce::isPositiveAndBelow (index, briino::numPatches)) return;
    briino::Patch p;
    {
        const juce::SpinLock::ScopedLockType l (bankLock);
        p = bank[(size_t) index];
    }
    currentPatch = index;
    manual = false;
    applyPatchToParameters (p);
    updateHostDisplay (ChangeDetails().withProgramChanged (true));
}

void BriinoProcessor::setManual() { manual = true; }

void BriinoProcessor::writePatch (int index)
{
    if (! juce::isPositiveAndBelow (index, briino::numPatches)) return;
    auto p = panelPatch();
    {
        const juce::SpinLock::ScopedLockType l (bankLock);
        // The new patch keeps the name of the one it was made from.
        p.name = bank[(size_t) juce::jlimit (0, briino::numPatches - 1, currentPatch.load())].name;
        bank[(size_t) index] = p;
    }
    currentPatch = index;
    manual = false;
    updateHostDisplay (ChangeDetails().withProgramChanged (true));
}

briino::Bank BriinoProcessor::getBank() const
{
    const juce::SpinLock::ScopedLockType l (bankLock);
    return bank;
}

void BriinoProcessor::setBank (const briino::Bank& b)
{
    {
        const juce::SpinLock::ScopedLockType l (bankLock);
        bank = b;
    }
    selectPatch (currentPatch.load());
}

void BriinoProcessor::handleAsyncUpdate()
{
    const int p = pendingProgram.exchange (-1);
    if (p >= 0) selectPatch (p);
}

// ---------------------------------------------------------------------------- state
void BriinoProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto tree = state.copyState();
    tree.setProperty ("currentPatch", currentPatch.load(), nullptr);
    tree.setProperty ("manual", manual.load(), nullptr);
    tree.setProperty ("transpose", transpose.load(), nullptr);
    tree.setProperty ("transposeOn", transposeOn.load(), nullptr);
    tree.setProperty ("hold", hold.load(), nullptr);
    tree.setProperty ("patches", briino::patchfile::toJson (getBank()), nullptr);
    if (auto xml = tree.createXml())
        copyXmlToBinary (*xml, destData);
}

void BriinoProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    const auto xml = getXmlFromBinary (data, sizeInBytes);
    if (xml == nullptr || ! xml->hasTagName (state.state.getType())) return;
    auto tree = juce::ValueTree::fromXml (*xml);
    briino::Bank b;
    juce::String error;
    if (briino::patchfile::fromJson (tree.getProperty ("patches").toString(), b, error))
    {
        const juce::SpinLock::ScopedLockType l (bankLock);
        bank = b;
    }
    currentPatch = juce::jlimit (0, briino::numPatches - 1, (int) tree.getProperty ("currentPatch", 0));
    manual = (bool) tree.getProperty ("manual", false);
    transpose = juce::jlimit (-12, 12, (int) tree.getProperty ("transpose", 0));
    transposeOn = (bool) tree.getProperty ("transposeOn", false);
    hold = (bool) tree.getProperty ("hold", false);
    for (auto* key : { "currentPatch", "manual", "transpose", "transposeOn", "hold", "patches" })
        tree.removeProperty (key, nullptr);
    state.replaceState (tree);   // the panel as it was saved, edits included
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new BriinoProcessor();
}
