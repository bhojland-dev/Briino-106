#pragma once
#include "PluginProcessor.h"

// The panel: the photo-style image (Resources/UI/panel.jpg) with the parts that move drawn on
// top: fader caps, switch caps, lit LEDs, the patch display, the bender lever and pressed keys.
// Everything works like on the original:
//   BANK then a NUMBER chooses a patch (A-B switches the group), MANUAL makes the sound follow
//   the panel only, WRITE then a NUMBER stores the panel, KEY then a key sets the transpose,
//   TRANS switches it on and off, HOLD holds notes. TAPE SAVE / LOAD / VERIFY use a file of
//   all 128 patches (WRITE then LOAD brings the factory patches back).
class BriinoEditor : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit BriinoEditor (BriinoProcessor&);
    ~BriinoEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override {}
    void mouseDown (const juce::MouseEvent&) override;
    void mouseDrag (const juce::MouseEvent&) override;
    void mouseUp (const juce::MouseEvent&) override;
    void mouseDoubleClick (const juce::MouseEvent&) override;
    void mouseWheelMove (const juce::MouseEvent&, const juce::MouseWheelDetails&) override;

private:
    enum class Drag { none, slider, lever, key };

    void timerCallback() override;
    juce::Point<float> toPanel (juce::Point<float>) const;
    juce::Rectangle<float> toScreen (juce::Rectangle<float>) const;
    float scale() const;

    int sliderAt (juce::Point<float>) const;
    int switchAt (juce::Point<float>) const;
    juce::String buttonAt (juce::Point<float>) const;
    int keyAt (juce::Point<float>) const;
    float sliderValue (int index) const;
    void setSliderValue (int index, float value);

    void pressButton (const juce::String& id);
    void choosePatch (int bank, int number);
    void showText (const juce::String& twoChars);
    bool ledOn (const juce::String& id) const;

    void tapeSave();
    void tapeLoad();
    void tapeVerify();

    void drawSprite (juce::Graphics&, const juce::Image&, float cx, float cy, float boxW, float boxH);
    void drawLed (juce::Graphics&, float x, float y);
    void drawDisplay (juce::Graphics&);

    BriinoProcessor& processor;
    juce::Image panel, capImage, capSmallImage, switchImage, leverImage;
    juce::ComponentBoundsConstrainer constrainer;

    Drag drag = Drag::none;
    int dragSlider = -1;
    float dragStartValue = 0.0f;
    juce::Point<float> dragStart;
    int heldKey = -1;
    juce::String pressedButton;

    int group = 0;                // 0 = A, 1 = B
    int pendingBank = -1;         // a BANK button was pressed; the NUMBER comes next
    bool writeArmed = false;
    juce::String message;         // two characters shown on the display for a moment
    juce::uint32 messageUntil = 0;
    std::unique_ptr<juce::FileChooser> chooser;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BriinoEditor)
};
