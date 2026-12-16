#include "PluginEditor.h"
#include "PanelGeometry.h"
#include "PatchFile.h"
#include "Presets.h"
#include "BinaryData.h"

namespace g = briino::geometry;

namespace
{
    juce::Rectangle<float> rect (const g::R& r) { return { r[0], r[1], r[2], r[3] }; }

    // Segments of the display's digits (as drawn in tools/ui/panel.py): x, y, width, height.
    struct Seg { char id; float x, y, w, h; };
    const Seg segments[] = { { 'a', 4, 0, 18, 4 }, { 'b', 22, 4, 4, 18 }, { 'c', 22, 26, 4, 18 }, { 'd', 4, 44, 18, 4 },
                             { 'e', 0, 26, 4, 18 }, { 'f', 0, 4, 4, 18 }, { 'g', 4, 22, 18, 4 } };

    const char* segmentsFor (juce::juce_wchar c)
    {
        switch (c)
        {
            case '0': return "abcdef"; case '1': return "bc"; case '2': return "abged"; case '3': return "abgcd";
            case '4': return "fgbc"; case '5': return "afgcd"; case '6': return "afedcg"; case '7': return "abc";
            case '8': return "abcdefg"; case '9': return "abcdfg"; case '-': return "g";
            default: return "";
        }
    }

    bool blink() { return (juce::Time::getMillisecondCounter() / 300) % 2 == 0; }

    juce::Typeface::Ptr labelTypeface()
    {
        static auto t = juce::Typeface::createSystemTypefaceFor (BinaryData::BarlowSemiCondensedSemiBold_ttf,
                                                                 BinaryData::BarlowSemiCondensedSemiBold_ttfSize);
        return t;
    }
}

BriinoEditor::BriinoEditor (BriinoProcessor& p)
    : AudioProcessorEditor (p), processor (p)
{
    panel = juce::ImageCache::getFromMemory (BinaryData::panel_jpg, BinaryData::panel_jpgSize);
    capImage = juce::ImageCache::getFromMemory (BinaryData::cap_png, BinaryData::cap_pngSize);
    capSmallImage = juce::ImageCache::getFromMemory (BinaryData::capSmall_png, BinaryData::capSmall_pngSize);
    switchImage = juce::ImageCache::getFromMemory (BinaryData::switch_png, BinaryData::switch_pngSize);
    leverImage = juce::ImageCache::getFromMemory (BinaryData::lever_png, BinaryData::lever_pngSize);
    group = processor.currentPatch.load() >= 64 ? 1 : 0;

    constrainer.setFixedAspectRatio (g::width / g::height);
    constrainer.setSizeLimits (800, (int) (800 * g::height / g::width), 2400, (int) (2400 * g::height / g::width));
    setConstrainer (&constrainer);
    setResizable (true, true);
    setSize (1200, (int) std::round (1200 * g::height / g::width));
    startTimerHz (30);
}

BriinoEditor::~BriinoEditor() { stopTimer(); }

float BriinoEditor::scale() const { return (float) getWidth() / g::width; }
juce::Point<float> BriinoEditor::toPanel (juce::Point<float> p) const { return p / scale(); }
juce::Rectangle<float> BriinoEditor::toScreen (juce::Rectangle<float> r) const
{
    const float s = scale();
    return { r.getX() * s, r.getY() * s, r.getWidth() * s, r.getHeight() * s };
}

void BriinoEditor::timerCallback() { repaint(); }

// ---------------------------------------------------------------------------- controls
float BriinoEditor::sliderValue (int index) const
{
    if (auto* p = processor.state.getParameter (g::sliders[(size_t) index].id)) return p->getValue();
    return 0.0f;
}

void BriinoEditor::setSliderValue (int index, float value)
{
    const auto& s = g::sliders[(size_t) index].s;
    value = juce::jlimit (0.0f, 1.0f, value);
    if (s.steps > 1) value = std::round (value * (float) (s.steps - 1)) / (float) (s.steps - 1);
    if (auto* p = processor.state.getParameter (g::sliders[(size_t) index].id))
        if (std::abs (p->getValue() - value) > 1.0e-5f) p->setValueNotifyingHost (value);
}

int BriinoEditor::sliderAt (juce::Point<float> p) const
{
    for (int i = 0; i < (int) g::sliders.size(); ++i)
    {
        const auto& s = g::sliders[(size_t) i].s;
        if (std::abs (p.x - s.x) <= s.capW * 0.8f && p.y >= s.top - s.capH && p.y <= s.bottom + s.capH) return i;
    }
    return -1;
}

int BriinoEditor::switchAt (juce::Point<float> p) const
{
    for (int i = 0; i < (int) g::switches.size(); ++i)
        if (rect (g::switches[(size_t) i].s.hit).contains (p)) return i;
    return -1;
}

juce::String BriinoEditor::buttonAt (juce::Point<float> p) const
{
    for (const auto& b : g::buttons)
        if (rect (b.r).expanded (3.0f).contains (p)) return b.id;
    return {};
}

int BriinoEditor::keyAt (juce::Point<float> p) const
{
    // Black keys lie on top. Their notes follow C, D, F, G and A of each octave.
    static const int whiteSteps[] = { 0, 2, 4, 5, 7, 9, 11 };
    int b = 0;
    for (int i = 0; i < (int) g::whiteKeys.size() - 1; ++i)
    {
        const int n = i % 7;
        if (n == 2 || n == 6) continue;
        if (b < (int) g::blackKeys.size() && rect (g::blackKeys[(size_t) b]).contains (p))
            return g::lowestNote + 12 * (i / 7) + whiteSteps[n] + 1;
        ++b;
    }
    for (int i = 0; i < (int) g::whiteKeys.size(); ++i)
        if (rect (g::whiteKeys[(size_t) i]).contains (p))
            return g::lowestNote + 12 * (i / 7) + whiteSteps[i % 7];
    return -1;
}

// ---------------------------------------------------------------------------- buttons
void BriinoEditor::showText (const juce::String& text)
{
    message = text;
    messageUntil = juce::Time::getMillisecondCounter() + 2200;
}

void BriinoEditor::choosePatch (int bank, int number)
{
    const int index = briino::patchIndex (group, bank, number);
    if (writeArmed)
    {
        processor.writePatch (index);
        writeArmed = false;
        showText ("Written to " + BriinoProcessor::patchLabel (index));
    }
    else
        processor.selectPatch (index);
    pendingBank = -1;
}

void BriinoEditor::pressButton (const juce::String& id)
{
    auto set = [this] (const char* param, float plain)
    {
        if (auto* p = processor.state.getParameter (param)) p->setValueNotifyingHost (p->convertTo0to1 (plain));
    };
    auto get = [this] (const char* param) { return processor.state.getRawParameterValue (param)->load(); };

    if (id.startsWith ("range")) set ("range", (float) id.getTrailingIntValue());
    else if (id == "pulse") set ("pulse", get ("pulse") > 0.5f ? 0.0f : 1.0f);
    else if (id == "saw") set ("saw", get ("saw") > 0.5f ? 0.0f : 1.0f);
    else if (id.startsWith ("chorus")) set ("chorus", (float) id.getTrailingIntValue());
    else if (id == "keyTranspose") processor.keyTransposeArmed = ! processor.keyTransposeArmed.load();
    else if (id == "transpose") processor.transposeOn = ! processor.transposeOn.load();
    else if (id == "hold") processor.hold = ! processor.hold.load();
    else if (id == "lfoTrig") processor.lfoTrig = true;
    else if (id == "group")
    {
        group = 1 - group;
        if (! processor.isManual() && ! writeArmed)
        {
            const int cur = processor.currentPatch.load() % 64;
            processor.selectPatch (group * 64 + cur);
        }
    }
    else if (id.startsWith ("bank")) pendingBank = id.getTrailingIntValue();
    else if (id.startsWith ("patch"))
    {
        const int bank = pendingBank >= 0 ? pendingBank : (processor.currentPatch.load() % 64) / 8;
        choosePatch (bank, id.getTrailingIntValue());
    }
    else if (id == "manual") { processor.setManual(); pendingBank = -1; writeArmed = false; }
    else if (id == "write") writeArmed = ! writeArmed;
    else if (id == "save") tapeSave();
    else if (id == "load") tapeLoad();
    else if (id == "verify") tapeVerify();
}

void BriinoEditor::tapeSave()
{
    chooser = std::make_unique<juce::FileChooser> ("Save all 128 patches",
        juce::File::getSpecialLocation (juce::File::userDocumentsDirectory).getChildFile ("Briino-106 patches.briino106"),
        "*.briino106");
    chooser->launchAsync (juce::FileBrowserComponent::saveMode | juce::FileBrowserComponent::canSelectFiles
                          | juce::FileBrowserComponent::warnAboutOverwriting,
        [this] (const juce::FileChooser& fc)
        {
            auto file = fc.getResult();
            if (file == juce::File()) return;
            file = file.withFileExtension (briino::patchfile::extension());
            showText (file.replaceWithText (briino::patchfile::toJson (processor.getBank())) ? "Saved" : "Could not save");
        });
}

void BriinoEditor::tapeLoad()
{
    if (writeArmed)
    {
        // WRITE then LOAD: back to the factory patches.
        writeArmed = false;
        processor.setBank (briino::factoryPatches());
        showText ("Factory patches");
        return;
    }
    chooser = std::make_unique<juce::FileChooser> ("Load 128 patches",
        juce::File::getSpecialLocation (juce::File::userDocumentsDirectory), "*.briino106");
    chooser->launchAsync (juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles,
        [this] (const juce::FileChooser& fc)
        {
            const auto file = fc.getResult();
            if (! file.existsAsFile()) return;
            briino::Bank b;
            juce::String error;
            if (briino::patchfile::fromJson (file.loadFileAsString(), b, error))
            {
                processor.setBank (b);
                showText ("Loaded");
            }
            else showText (error);
        });
}

void BriinoEditor::tapeVerify()
{
    chooser = std::make_unique<juce::FileChooser> ("Verify a patch file against the memory",
        juce::File::getSpecialLocation (juce::File::userDocumentsDirectory), "*.briino106");
    chooser->launchAsync (juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles,
        [this] (const juce::FileChooser& fc)
        {
            const auto file = fc.getResult();
            if (! file.existsAsFile()) return;
            briino::Bank b;
            juce::String error;
            if (! briino::patchfile::fromJson (file.loadFileAsString(), b, error)) { showText (error); return; }
            showText (briino::patchfile::sameAs (b, processor.getBank()) ? "Verify OK" : "Verify: differs");
        });
}

bool BriinoEditor::ledOn (const juce::String& id) const
{
    auto get = [this] (const char* param) { return processor.state.getRawParameterValue (param)->load(); };
    const int cur = processor.currentPatch.load();
    const bool manual = processor.isManual();
    if (id.startsWith ("range")) return (int) std::round (get ("range")) == id.getTrailingIntValue();
    if (id == "pulse") return get ("pulse") > 0.5f;
    if (id == "saw") return get ("saw") > 0.5f;
    if (id.startsWith ("chorus")) return (int) std::round (get ("chorus")) == id.getTrailingIntValue();
    if (id == "keyTranspose") return processor.keyTransposeArmed.load() && blink();
    if (id == "transpose") return processor.transposeOn.load();
    if (id == "hold") return processor.hold.load();
    if (id == "lfoTrig") return processor.lfoTrig.load();
    if (id == "group") return group == 1;
    if (id.startsWith ("bank"))
    {
        if (pendingBank >= 0) return pendingBank == id.getTrailingIntValue();
        return ! manual && cur / 64 == group && (cur % 64) / 8 == id.getTrailingIntValue();
    }
    if (id.startsWith ("patch"))
        return pendingBank < 0 && ! manual && cur / 64 == group && cur % 8 == id.getTrailingIntValue();
    if (id == "manual") return manual;
    if (id == "write") return writeArmed && blink();
    return false;
}

// ---------------------------------------------------------------------------- mouse
void BriinoEditor::mouseDown (const juce::MouseEvent& e)
{
    const auto p = toPanel (e.position);
    dragStart = p;

    const auto button = buttonAt (p);
    if (button.isNotEmpty())
    {
        pressedButton = button;
        pressButton (button);
        repaint();
        return;
    }
    const int sw = switchAt (p);
    if (sw >= 0)
    {
        if (auto* param = processor.state.getParameter (g::switches[(size_t) sw].id))
            param->setValueNotifyingHost (param->getValue() > 0.5f ? 0.0f : 1.0f);
        return;
    }
    const int sl = sliderAt (p);
    if (sl >= 0)
    {
        drag = Drag::slider;
        dragSlider = sl;
        const auto& s = g::sliders[(size_t) sl].s;
        // Clicking beside the cap moves it there, as a quick way to set it; dragging the cap moves it from where it is.
        const float capY = s.bottom - sliderValue (sl) * (s.bottom - s.top);
        if (std::abs (p.y - capY) > s.capH * 0.6f)
            setSliderValue (sl, (s.bottom - p.y) / (s.bottom - s.top));
        dragStartValue = sliderValue (sl);
        if (auto* param = processor.state.getParameter (g::sliders[(size_t) sl].id)) param->beginChangeGesture();
        return;
    }
    if (rect (g::leverHit).contains (p)) { drag = Drag::lever; return; }
    const int key = keyAt (p);
    if (key >= 0)
    {
        drag = Drag::key;
        heldKey = key;
        processor.keyboardState.noteOn (1, key, 0.8f);
    }
}

void BriinoEditor::mouseDrag (const juce::MouseEvent& e)
{
    const auto p = toPanel (e.position);
    if (drag == Drag::slider && dragSlider >= 0)
    {
        const auto& s = g::sliders[(size_t) dragSlider].s;
        const float fine = e.mods.isShiftDown() ? 0.25f : 1.0f;
        setSliderValue (dragSlider, dragStartValue + (dragStart.y - p.y) * fine / (s.bottom - s.top));
    }
    else if (drag == Drag::lever)
    {
        processor.lever = juce::jlimit (-1.0f, 1.0f, (p.x - dragStart.x) / g::leverTravel);
        processor.leverMod = juce::jlimit (0.0f, 1.0f, (dragStart.y - p.y) / 40.0f);
    }
    else if (drag == Drag::key)
    {
        const int key = keyAt (p);
        if (key != heldKey)
        {
            if (heldKey >= 0) processor.keyboardState.noteOff (1, heldKey, 0.0f);
            heldKey = key;
            if (key >= 0) processor.keyboardState.noteOn (1, key, 0.8f);
        }
    }
}

void BriinoEditor::mouseUp (const juce::MouseEvent&)
{
    if (drag == Drag::slider && dragSlider >= 0)
        if (auto* param = processor.state.getParameter (g::sliders[(size_t) dragSlider].id)) param->endChangeGesture();
    if (drag == Drag::lever) { processor.lever = 0.0f; processor.leverMod = 0.0f; }   // the lever springs back
    if (heldKey >= 0) processor.keyboardState.noteOff (1, heldKey, 0.0f);
    if (pressedButton == "lfoTrig") processor.lfoTrig = false;
    heldKey = -1;
    drag = Drag::none;
    dragSlider = -1;
    pressedButton.clear();
    repaint();
}

void BriinoEditor::mouseDoubleClick (const juce::MouseEvent&) {}

void BriinoEditor::mouseWheelMove (const juce::MouseEvent& e, const juce::MouseWheelDetails& w)
{
    const int sl = sliderAt (toPanel (e.position));
    if (sl < 0) return;
    const auto& s = g::sliders[(size_t) sl].s;
    const float step = s.steps > 1 ? 1.0f / (float) (s.steps - 1) * (w.deltaY > 0 ? 1.0f : -1.0f) : w.deltaY * 0.15f;
    setSliderValue (sl, sliderValue (sl) + step);
}

// ---------------------------------------------------------------------------- drawing
void BriinoEditor::drawSprite (juce::Graphics& gr, const juce::Image& img, float cx, float cy, float boxW, float boxH)
{
    gr.setOpacity (1.0f);
    gr.drawImage (img, toScreen ({ cx - boxW * 0.5f, cy - boxH * 0.5f, boxW, boxH }), juce::RectanglePlacement::stretchToFit);
}

void BriinoEditor::drawLed (juce::Graphics& gr, float x, float y)
{
    const float s = scale();
    const juce::Point<float> c (x * s, y * s);
    juce::ColourGradient glow (juce::Colour (0x8cff3020), c, juce::Colour (0x00ff3020), c.translated (11.0f * s, 0), true);
    gr.setGradientFill (glow);
    gr.fillEllipse (c.x - 11.0f * s, c.y - 11.0f * s, 22.0f * s, 22.0f * s);
    juce::ColourGradient led (juce::Colour (0xfffff2e6), c, juce::Colour (0xff7a0a05), c.translated (3.6f * s, 0), true);
    led.addColour (0.35, juce::Colour (0xffff3b2a));
    gr.setGradientFill (led);
    gr.fillEllipse (c.x - 3.6f * s, c.y - 3.6f * s, 7.2f * s, 7.2f * s);
}

void BriinoEditor::drawDisplay (juce::Graphics& gr)
{
    const int cur = processor.currentPatch.load();
    juce::String text;
    if (processor.keyTransposeArmed.load()) text = blink() ? "--" : "  ";
    else if (pendingBank >= 0) text = juce::String (pendingBank + 1) + (blink() ? "-" : " ");
    else if (processor.isManual()) text = "--";
    else text = juce::String ((cur % 64) / 8 + 1) + juce::String (cur % 8 + 1);

    const float s = scale();
    for (int d = 0; d < 2; ++d)
    {
        const auto& dg = g::digits[(size_t) d];
        const juce::String on (segmentsFor (text[d]));
        juce::Path lit;
        for (const auto& seg : segments)
            if (on.containsChar (seg.id))
            {
                const float x = dg[0] + seg.x * dg[2] - seg.y * 0.12f, y = dg[1] + seg.y * dg[2];
                lit.addRoundedRectangle (x * s, y * s, seg.w * dg[2] * s, seg.h * dg[2] * s, 1.2f * s);
            }
        gr.setColour (juce::Colour (0x40ff3322));
        gr.strokePath (lit, juce::PathStrokeType (3.0f * s));
        gr.setColour (juce::Colour (0xffff3322));
        gr.fillPath (lit);
    }

    // A short note above the display (file results, WRITE).
    if (juce::Time::getMillisecondCounter() < messageUntil && message.isNotEmpty())
    {
        const auto disp = rect (g::display);
        auto box = juce::Rectangle<float> (0, 0, 200, 22).withCentre ({ disp.getCentreX(), disp.getY() - 34.0f });
        box = toScreen (box);
        gr.setColour (juce::Colour (0xe0101011));
        gr.fillRoundedRectangle (box, 4.0f * s);
        gr.setColour (juce::Colour (0xffff5040));
        gr.setFont (juce::FontOptions (labelTypeface()).withHeight (15.0f * s));
        gr.drawText (message.toUpperCase(), box, juce::Justification::centred);
    }
}

void BriinoEditor::paint (juce::Graphics& gr)
{
    gr.fillAll (juce::Colour (0xff0e0e0f));
    gr.drawImage (panel, getLocalBounds().toFloat(), juce::RectanglePlacement::stretchToFit);

    // Pressed button: it dips a little darker.
    if (pressedButton.isNotEmpty())
        for (const auto& b : g::buttons)
            if (pressedButton == b.id)
            {
                gr.setColour (juce::Colours::black.withAlpha (0.28f));
                gr.fillRoundedRectangle (toScreen (rect (b.r)), 3.0f * scale());
            }

    for (const auto& l : g::leds)
        if (ledOn (l.id)) drawLed (gr, l.x, l.y);

    drawDisplay (gr);

    // Switch caps (up = the first choice) and fader caps.
    for (const auto& sw : g::switches)
    {
        const float v = processor.state.getParameter (sw.id)->getValue();
        drawSprite (gr, switchImage, sw.s.x, v > 0.5f ? sw.s.down : sw.s.up, 30.0f, 30.0f);
    }
    for (int i = 0; i < (int) g::sliders.size(); ++i)
    {
        const auto& s = g::sliders[(size_t) i].s;
        const float y = s.bottom - sliderValue (i) * (s.bottom - s.top);
        const bool small = s.capW < 24.0f;
        drawSprite (gr, small ? capSmallImage : capImage, s.x, y, small ? 36.0f : 40.0f, small ? 36.0f : 40.0f);
    }

    // Bender lever: moves sideways for the bend, forward for the LFO.
    const float lx = g::leverX + processor.lever.load() * g::leverTravel;
    const float ly = g::leverY - processor.leverMod.load() * 12.0f;
    drawSprite (gr, leverImage, lx, ly + 34.0f, 80.0f, 100.0f);   // pivot sits 16 below the box's top

    // Pressed keys.
    static const int whiteSteps[] = { 0, 2, 4, 5, 7, 9, 11 };
    for (int i = 0; i < (int) g::whiteKeys.size(); ++i)
        if (processor.keyboardState.isNoteOnForChannels (0xffff, g::lowestNote + 12 * (i / 7) + whiteSteps[i % 7]))
        {
            auto k = toScreen (rect (g::whiteKeys[(size_t) i]));
            juce::ColourGradient pg (juce::Colour (0x38000000), k.getX(), k.getY(), juce::Colour (0x10000000), k.getX(), k.getBottom(), false);
            gr.setGradientFill (pg);
            gr.fillRect (k);
        }
    int b = 0;
    for (int i = 0; i < (int) g::whiteKeys.size() - 1; ++i)
    {
        const int n = i % 7;
        if (n == 2 || n == 6) continue;
        if (b >= (int) g::blackKeys.size()) break;
        if (processor.keyboardState.isNoteOnForChannels (0xffff, g::lowestNote + 12 * (i / 7) + whiteSteps[n] + 1))
        {
            gr.setColour (juce::Colours::white.withAlpha (0.10f));
            gr.fillRect (toScreen (rect (g::blackKeys[(size_t) b])));
        }
        ++b;
    }
}
