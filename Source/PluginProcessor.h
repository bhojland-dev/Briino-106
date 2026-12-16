#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_audio_utils/juce_audio_utils.h>
#include "JunoEngine.h"

// Briino-106. The panel's sliders and switches are host parameters (automatable). The patch
// memory works like the original's: 128 patches in groups A and B, banks 1..8, numbers 1..8.
// Choosing a patch moves the panel to its settings; WRITE stores the panel into a patch.
class BriinoProcessor : public juce::AudioProcessor, private juce::AsyncUpdater
{
public:
    BriinoProcessor();
    ~BriinoProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    using AudioProcessor::processBlock;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 4.0; }

    int getNumPrograms() override { return briino::numPatches; }
    int getCurrentProgram() override { return currentPatch.load(); }
    void setCurrentProgram (int index) override { selectPatch (index); }
    const juce::String getProgramName (int index) override;
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    // ---- Patch memory (message thread).
    void selectPatch (int index);              // sets the panel to the patch
    void setManual();                          // MANUAL: the sound is just the panel
    bool isManual() const { return manual.load(); }
    void writePatch (int index);               // WRITE: panel -> memory
    briino::Patch panelPatch() const;          // the panel's settings as a patch
    briino::Bank getBank() const;
    void setBank (const briino::Bank&);        // TAPE LOAD
    static juce::String patchLabel (int index); // "A11"

    // ---- Panel state that is not a patch.
    std::atomic<int> currentPatch { 0 };
    std::atomic<bool> manual { false };
    std::atomic<int> transpose { 0 };          // semitones, -12..12
    std::atomic<bool> transposeOn { false };
    std::atomic<bool> keyTransposeArmed { false };   // KEY: the next key sets the transpose
    std::atomic<bool> hold { false };
    std::atomic<bool> lfoTrig { false };
    std::atomic<float> lever { 0.0f }, leverMod { 0.0f };

    juce::AudioProcessorValueTreeState state;
    juce::MidiKeyboardState keyboardState;     // the on-screen keys

    // Parameter ids of the panel's controls.
    static const juce::StringArray& sliderIds();   // in the order of briino::Patch's floats

private:
    void handleAsyncUpdate() override;
    void applyPatchToParameters (const briino::Patch&);
    void setParam (const juce::String& id, float plainValue);

    briino::Engine engine;
    mutable juce::SpinLock bankLock;
    briino::Bank bank;
    std::atomic<int> pendingProgram { -1 };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BriinoProcessor)
};
