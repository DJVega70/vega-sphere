#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include "PluginProcessor.h"
#include "VegaLookAndFeel.h"

using APVTS = juce::AudioProcessorValueTreeState;

// readable values: 350 Hz / 2.4 kHz, 120 ms / 2.5 s, -6.0 dB, 35%, +12 ct
inline juce::String formatValue (juce::RangedAudioParameter& p, float v)
{
    if (dynamic_cast<juce::AudioParameterInt*> (&p) != nullptr) return juce::String (juce::roundToInt (v));
    if (dynamic_cast<juce::AudioParameterChoice*> (&p) != nullptr || dynamic_cast<juce::AudioParameterBool*> (&p) != nullptr)
        return p.getText (p.convertTo0to1 (v), 16);
    const auto unit = p.getLabel();
    if (unit == "Hz") return v >= 1000.0f ? juce::String (v / 1000.0f, 1) + " kHz" : juce::String (v, v < 10.0f ? 2 : 0) + " Hz";
    if (unit == "s")  return v < 1.0f ? juce::String (juce::roundToInt (v * 1000.0f)) + " ms" : juce::String (v, 2) + " s";
    if (unit == "dB") return (v > 0.05f ? "+" : "") + juce::String (v, 1) + " dB";
    if (unit == "ct") return (v > 0.5f ? "+" : "") + juce::String (juce::roundToInt (v)) + " ct";
    const auto r = p.getNormalisableRange();
    const int pct = juce::roundToInt (v * 100.0f);
    return (r.start < 0.0f && pct > 0 ? "+" : "") + juce::String (pct) + "%";
}

// =====================================================================
//  Labelled knob / toggle / choice
// =====================================================================
class KnobWithLabel : public juce::Component
{
public:
    KnobWithLabel (APVTS& state, const juce::String& paramId, const juce::String& title, bool big = false)
    {
        label.setText (title, juce::dontSendNotification);
        label.setJustificationType (juce::Justification::centred);
        label.setFont (VegaFonts::ui (big ? 12.0f : 11.0f));
        label.setColour (juce::Label::textColourId, VegaColours::text);
        label.setInterceptsMouseClicks (false, false);
        addAndMakeVisible (label);

        slider.setSliderStyle (juce::Slider::RotaryVerticalDrag);
        slider.setRotaryParameters (juce::MathConstants<float>::pi * 1.25f, juce::MathConstants<float>::pi * 2.75f, true);
        slider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 80, 16);
        slider.setMouseDragSensitivity (big ? 300 : 220);
        slider.getProperties().set ("big", big);
        addAndMakeVisible (slider);
        attachment = std::make_unique<APVTS::SliderAttachment> (state, paramId, slider);
        auto* p = state.getParameter (paramId);
        slider.setDoubleClickReturnValue (true, (double) p->convertFrom0to1 (p->getDefaultValue()));
        slider.textFromValueFunction = [p] (double v) { return formatValue (*p, (float) v); };
        slider.updateText();
    }
    void resized() override
    {
        auto b = getLocalBounds();
        label.setBounds (b.removeFromTop (15));
        slider.setBounds (b);
    }
    juce::Slider slider;
    juce::Label label;
private:
    std::unique_ptr<APVTS::SliderAttachment> attachment;
};

class ToggleWithLabel : public juce::Component
{
public:
    ToggleWithLabel (APVTS& state, const juce::String& paramId, const juce::String& title)
    {
        label.setText (title, juce::dontSendNotification);
        label.setJustificationType (juce::Justification::centred);
        label.setFont (VegaFonts::ui (11.0f));
        label.setInterceptsMouseClicks (false, false);
        addAndMakeVisible (label);
        addAndMakeVisible (button);
        attachment = std::make_unique<APVTS::ButtonAttachment> (state, paramId, button);
    }
    void resized() override
    {
        auto b = getLocalBounds();
        label.setBounds (b.removeFromTop (15));
        button.setBounds (b.withSizeKeepingCentre (30, 48).withY (b.getY() + 4));
    }
    juce::ToggleButton button;
    juce::Label label;
private:
    std::unique_ptr<APVTS::ButtonAttachment> attachment;
};

// small text toggle (e.g. RETRIG, LOOP, PING)
class SmallToggle : public juce::TextButton
{
public:
    SmallToggle (APVTS& state, const juce::String& paramId, const juce::String& buttonText) : juce::TextButton (buttonText)
    {
        setClickingTogglesState (true);
        setColour (juce::TextButton::buttonOnColourId, VegaColours::accent);
        attachment = std::make_unique<APVTS::ButtonAttachment> (state, paramId, *this);
    }
private:
    std::unique_ptr<APVTS::ButtonAttachment> attachment;
};

class ChoiceBox : public juce::ComboBox
{
public:
    ChoiceBox (APVTS& state, const juce::String& paramId, const juce::StringArray& items)
    {
        addItemList (items, 1);
        attachment = std::make_unique<APVTS::ComboBoxAttachment> (state, paramId, *this);
    }
private:
    std::unique_ptr<APVTS::ComboBoxAttachment> attachment;
};

// horizontal bipolar amount bar for the mod matrix
class AmountSlider : public juce::Slider
{
public:
    AmountSlider (APVTS& state, const juce::String& paramId)
    {
        setSliderStyle (juce::Slider::LinearBar);
        setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
        setMouseDragSensitivity (200);
        attachment = std::make_unique<APVTS::SliderAttachment> (state, paramId, *this);
        setDoubleClickReturnValue (true, 0.0);
        setPopupDisplayEnabled (true, true, nullptr);
    }
    void paint (juce::Graphics& g) override
    {
        auto b = getLocalBounds().toFloat().reduced (0.5f, 3.0f);
        g.setColour (juce::Colour (0xff151515));
        g.fillRoundedRectangle (b, 2.0f);
        g.setColour (VegaColours::line);
        g.drawRoundedRectangle (b, 2.0f, 1.0f);
        const float v = (float) getValue();
        const float cx = b.getCentreX();
        const float x = cx + v * b.getWidth() * 0.5f;
        g.setColour (v >= 0 ? VegaColours::accent : VegaColours::gold);
        g.fillRect (juce::Rectangle<float> (std::min (cx, x), b.getY() + 2, std::abs (x - cx), b.getHeight() - 4));
        g.setColour (VegaColours::textDim.withAlpha (0.6f));
        g.drawVerticalLine ((int) cx, b.getY(), b.getBottom());
        g.setFont (VegaFonts::ui (10.0f, true));
        const auto t = juce::String (v * 100.0f, std::abs (v) < 0.1f && std::abs (v) > 0.0004f ? 1 : 0) + "%";
        g.setColour (juce::Colours::black.withAlpha (0.8f));
        g.drawText (t, b.toNearestInt().translated (1, 1), juce::Justification::centred);
        g.setColour (juce::Colours::white);
        g.drawText (t, b.toNearestInt(), juce::Justification::centred);
    }
private:
    std::unique_ptr<APVTS::SliderAttachment> attachment;
};

// =====================================================================
//  The Orb — XY morph pad
// =====================================================================
class OrbPad : public juce::Component
{
public:
    OrbPad (APVTS& s) : state (s)
    {
        px = state.getParameter ("orbx"); py = state.getParameter ("orby");
        setRepaintsOnMouseActivity (true);
    }

    void tick()
    {
        phase += 0.02f;
        const juce::Point<float> p (px->getValue(), py->getValue());
        trail.insert (trail.begin(), p);
        if (trail.size() > 24) trail.pop_back();
        repaint();
    }

    void paint (juce::Graphics& g) override
    {
        using namespace VegaColours;
        auto b = getLocalBounds().toFloat().reduced (4.0f);
        const auto c = b.getCentre();
        const float r = std::min (b.getWidth(), b.getHeight()) * 0.5f;

        juce::Path sh; sh.addEllipse (b.translated (0, 4));
        juce::DropShadow (juce::Colours::black.withAlpha (0.8f), 18, {}).drawForPath (g, sh);

        g.setGradientFill (juce::ColourGradient (juce::Colour (0xff1c1c1c), c.x, c.y - r,
                                                 juce::Colour (0xff070707), c.x, c.y + r, false));
        g.fillEllipse (b);
        g.setColour (juce::Colour (0xff3e3e3e));
        g.drawEllipse (b, 1.5f);

        // rings + crosshair
        for (int i = 1; i <= 4; ++i)
        {
            const float rr = r * (float) i / 4.0f;
            g.setColour (accent.withAlpha (0.05f + 0.03f * std::sin (phase + i)));
            g.drawEllipse (c.x - rr, c.y - rr, rr * 2, rr * 2, 1.0f);
        }
        g.setColour (textDim.withAlpha (0.2f));
        g.drawHorizontalLine ((int) c.y, c.x - r, c.x + r);
        g.drawVerticalLine ((int) c.x, c.y - r, c.y + r);

        // trail
        for (size_t i = 1; i < trail.size(); ++i)
        {
            const auto p = toScreen (trail[i], b);
            const float a = 1.0f - (float) i / (float) trail.size();
            g.setColour (accent.withAlpha (0.25f * a));
            g.fillEllipse (p.x - 5 * a, p.y - 5 * a, 10 * a, 10 * a);
        }

        // the orb
        const auto p = toScreen ({ px->getValue(), py->getValue() }, b);
        const float glow = 18.0f + 3.0f * std::sin (phase * 2.0f);
        g.setGradientFill (juce::ColourGradient (accent.withAlpha (0.55f), p.x, p.y,
                                                 accent.withAlpha (0.0f), p.x + glow, p.y, true));
        g.fillEllipse (p.x - glow, p.y - glow, glow * 2, glow * 2);
        g.setGradientFill (juce::ColourGradient (juce::Colours::white, p.x - 3, p.y - 3, accent, p.x + 6, p.y + 6, true));
        g.fillEllipse (p.x - 8, p.y - 8, 16, 16);

        g.setFont (VegaFonts::ui (9.5f, true));
        g.setColour (textDim.withAlpha (0.7f));
        g.drawText ("X", juce::Rectangle<float> (c.x + r - 22, c.y - 14, 14, 12).toNearestInt(), juce::Justification::centred);
        g.drawText ("Y", juce::Rectangle<float> (c.x + 4, c.y - r + 6, 14, 12).toNearestInt(), juce::Justification::centred);
    }

    void mouseDown (const juce::MouseEvent& e) override
    {
        px->beginChangeGesture(); py->beginChangeGesture();
        mouseDrag (e);
    }
    void mouseDrag (const juce::MouseEvent& e) override
    {
        auto b = getLocalBounds().toFloat().reduced (4.0f);
        const auto c = b.getCentre();
        const float r = std::min (b.getWidth(), b.getHeight()) * 0.5f;
        auto d = e.position - c;
        if (d.getDistanceFromOrigin() > r - 8) d = d * ((r - 8) / d.getDistanceFromOrigin());
        px->setValueNotifyingHost (juce::jlimit (0.0f, 1.0f, 0.5f + d.x / (2 * (r - 8))));
        py->setValueNotifyingHost (juce::jlimit (0.0f, 1.0f, 0.5f - d.y / (2 * (r - 8))));
    }
    void mouseUp (const juce::MouseEvent&) override { px->endChangeGesture(); py->endChangeGesture(); }
    void mouseDoubleClick (const juce::MouseEvent&) override
    {
        px->setValueNotifyingHost (0.5f); py->setValueNotifyingHost (0.5f);
    }

private:
    APVTS& state;
    juce::RangedAudioParameter *px, *py;
    std::vector<juce::Point<float>> trail;
    float phase = 0;

    static juce::Point<float> toScreen (juce::Point<float> v, juce::Rectangle<float> b)
    {
        const auto c = b.getCentre();
        const float r = std::min (b.getWidth(), b.getHeight()) * 0.5f - 8;
        return { c.x + (v.x * 2 - 1) * r, c.y - (v.y * 2 - 1) * r };
    }
};

// =====================================================================
//  Oscillator / sample display (OLED style)
// =====================================================================
class WaveDisplay : public juce::Component, public juce::FileDragAndDropTarget
{
public:
    WaveDisplay (VegaSphereProcessor& p) : proc (p) {}
    void setLayer (int l) { layer = l; lastHash = -1; }
    std::function<void (const juce::File&)> onFileDropped;

    void tick()
    {
        auto v = [this] (const char* n) { return proc.apvts.getRawParameterValue (ID::L (layer, n))->load(); };
        auto sd = proc.getSample (layer);
        const double h = v ("src") * 1000 + v ("wave") * 100 + v ("bank") * 10 + v ("pos") * 7 + v ("pw") * 13
                         + v ("start") * 17 + (sd != nullptr ? (double) (juce::pointer_sized_int) sd.get() : 0.0) + layer * 3;
        if (h != lastHash) { lastHash = h; repaint(); }
    }

    bool isInterestedInFileDrag (const juce::StringArray& files) override
    {
        return files.size() > 0 && juce::File (files[0]).hasFileExtension ("wav;aif;aiff;flac;mp3;ogg");
    }
    void fileDragEnter (const juce::StringArray&, int, int) override { dragging = true; repaint(); }
    void fileDragExit (const juce::StringArray&) override { dragging = false; repaint(); }
    void filesDropped (const juce::StringArray& files, int, int) override
    {
        dragging = false; repaint();
        if (onFileDropped) onFileDropped (juce::File (files[0]));
    }

    void paint (juce::Graphics& g) override
    {
        using namespace VegaColours;
        auto b = getLocalBounds().toFloat();
        g.setColour (juce::Colour (0xff101010));
        g.fillRoundedRectangle (b, 3.0f);
        auto s = b.reduced (4.0f);
        g.setColour (oled);
        g.fillRect (s);
        auto v = [this] (const char* n) { return proc.apvts.getRawParameterValue (ID::L (layer, n))->load(); };
        const int src = (int) v ("src");
        const juce::Colour ink = layer == 0 ? accent : gold;

        juce::Path path;
        juce::String caption;
        auto plot = [&] (std::function<float (float)> fn)
        {
            const int W = (int) s.getWidth();
            for (int x = 0; x <= W; ++x)
            {
                const float y = s.getCentreY() - fn ((float) x / (float) W) * s.getHeight() * 0.42f;
                if (x == 0) path.startNewSubPath (s.getX() + x, y); else path.lineTo (s.getX() + x, y);
            }
        };

        if (src == 0)
        {
            const int wave = (int) v ("wave");
            const float pw = v ("pw");
            caption = Choices::wave[wave];
            juce::Random r (7);
            plot ([&] (float p)
            {
                switch (wave)
                {
                    case 0: return 1.0f - 2.0f * std::fmod (p * 2.0f, 1.0f);
                    case 1: return std::fmod (p * 2.0f, 1.0f) < pw ? 0.9f : -0.9f;
                    case 2: { const float q = std::fmod (p * 2.0f, 1.0f); return 1.0f - 4.0f * std::abs (q - 0.5f); }
                    case 3: return std::sin (juce::MathConstants<float>::twoPi * 2.0f * p);
                    default: return r.nextFloat() * 1.6f - 0.8f;
                }
            });
        }
        else if (src == 1)
        {
            const int bank = (int) v ("bank");
            const float pos = v ("pos");
            caption = Choices::bank[bank] + "  " + juce::String (juce::roundToInt (pos * 100)) + "%";
            // ghost frames for a 3D feel
            for (int f = 0; f < WavetableSet::numFrames; ++f)
            {
                juce::Path ghost;
                const float off = (float) f * 3.0f;
                const int W = (int) s.getWidth() - 24;
                for (int x = 0; x <= W; x += 2)
                {
                    const float val = proc.getWavetables().lookup (bank, (float) f / 7.0f, 3, (double) x / W);
                    const float y = s.getCentreY() + 10 - off - val * s.getHeight() * 0.3f;
                    if (x == 0) ghost.startNewSubPath (s.getX() + 4 + off * 2.5f + x, y); else ghost.lineTo (s.getX() + 4 + off * 2.5f + x, y);
                }
                g.setColour (ink.withAlpha (0.08f));
                g.strokePath (ghost, juce::PathStrokeType (1.0f));
            }
            plot ([&] (float p) { return proc.getWavetables().lookup (bank, pos, 2, (double) p); });
        }
        else
        {
            auto sd = proc.getSample (layer);
            if (sd == nullptr)
            {
                g.setColour (dragging ? ink : textDim);
                g.setFont (VegaFonts::ui (11.0f));
                g.drawText ("Drop a WAV here or click LOAD", s.toNearestInt(), juce::Justification::centred);
                drawCaption (g, s, "Sample", ink);
                return;
            }
            caption = sd->name;
            const auto* d = sd->buffer.getReadPointer (0);
            const int len = sd->buffer.getNumSamples();
            const int W = (int) s.getWidth();
            g.setColour (ink.withAlpha (0.8f));
            for (int x = 0; x < W; ++x)
            {
                const int a = (int) ((juce::int64) x * len / W), e = std::min (len, (int) ((juce::int64) (x + 1) * len / W));
                float mx = 0;
                for (int i = a; i < e; i += std::max (1, (e - a) / 64)) mx = std::max (mx, std::abs (d[i]));
                const float h = mx * s.getHeight() * 0.45f;
                g.drawVerticalLine ((int) s.getX() + x, s.getCentreY() - h, s.getCentreY() + h);
            }
            const float sx = s.getX() + v ("start") * s.getWidth();
            g.setColour (juce::Colours::white);
            g.drawVerticalLine ((int) sx, s.getY(), s.getBottom());
            drawCaption (g, s, caption, ink);
            if (dragging) { g.setColour (ink.withAlpha (0.2f)); g.fillRect (s); }
            return;
        }

        g.setColour (ink.withAlpha (0.25f));
        g.strokePath (path, juce::PathStrokeType (5.0f));
        g.setColour (ink);
        g.strokePath (path, juce::PathStrokeType (1.6f));
        drawCaption (g, s, caption, ink);
        if (dragging) { g.setColour (ink.withAlpha (0.2f)); g.fillRect (s); }
    }

private:
    VegaSphereProcessor& proc;
    int layer = 0;
    double lastHash = -1;
    bool dragging = false;

    static void drawCaption (juce::Graphics& g, juce::Rectangle<float> s, const juce::String& t, juce::Colour ink)
    {
        g.setFont (VegaFonts::mono (10.0f));
        g.setColour (ink.withAlpha (0.9f));
        g.drawText (t.toUpperCase(), s.reduced (5, 3).toNearestInt(), juce::Justification::topLeft);
    }
};

// =====================================================================
//  Output scope
// =====================================================================
class ScopeView : public juce::Component
{
public:
    ScopeView (VegaSphereProcessor& p) : proc (p) {}
    void paint (juce::Graphics& g) override
    {
        auto b = getLocalBounds().toFloat();
        g.setColour (juce::Colour (0xff101010));
        g.fillRoundedRectangle (b, 3.0f);
        auto s = b.reduced (4.0f);
        g.setColour (VegaColours::oled);
        g.fillRect (s);
        const int N = VegaSphereProcessor::scopeSize;
        const int start = proc.scopePos.load();
        // find a rising zero crossing for a stable picture
        int z = start;
        for (int i = 0; i < N / 2; ++i)
        {
            const int a = (start + i) % N, c = (start + i + 1) % N;
            if (proc.scope[a] <= 0 && proc.scope[c] > 0) { z = c; break; }
        }
        juce::Path p;
        const int W = (int) s.getWidth(), span = N / 2;
        for (int x = 0; x <= W; ++x)
        {
            const float v = juce::jlimit (-1.0f, 1.0f, proc.scope[(z + x * span / W) % N]);
            const float y = s.getCentreY() - v * s.getHeight() * 0.45f;
            if (x == 0) p.startNewSubPath (s.getX(), y); else p.lineTo (s.getX() + x, y);
        }
        g.setColour (VegaColours::accent.withAlpha (0.25f));
        g.strokePath (p, juce::PathStrokeType (4.0f));
        g.setColour (VegaColours::accent);
        g.strokePath (p, juce::PathStrokeType (1.3f));
        const float pk = proc.outPeak.load();
        g.setFont (VegaFonts::mono (9.5f));
        g.setColour (pk > 0.99f ? juce::Colour (0xffff5a5a) : VegaColours::textDim);
        g.drawText (pk > 1.0e-4f ? juce::String (juce::Decibels::gainToDecibels (pk), 1) + " dB" : "-inf",
                    s.reduced (4, 2).toNearestInt(), juce::Justification::bottomRight);
    }
private:
    VegaSphereProcessor& proc;
};

// small icon buttons (arrows / folder / save / info)
class IconButton : public juce::Button
{
public:
    enum Kind { up, down, folder, save, info };
    IconButton (Kind k) : juce::Button ("icon"), kind (k) {}
    void paintButton (juce::Graphics& g, bool over, bool isDown) override
    {
        auto b = getLocalBounds().toFloat().reduced (0.5f);
        g.setColour (juce::Colour (over ? 0xff474747 : 0xff3a3a3a).darker (isDown ? 0.2f : 0.0f));
        g.fillRoundedRectangle (b, 2.0f);
        g.setColour (juce::Colours::black.withAlpha (0.5f));
        g.drawRoundedRectangle (b, 2.0f, 1.0f);
        const auto c = b.getCentre();
        g.setColour (VegaColours::text);
        juce::Path p;
        switch (kind)
        {
            case up:   p.addTriangle (c.x - 3.5f, c.y + 2, c.x + 3.5f, c.y + 2, c.x, c.y - 2.5f); g.fillPath (p); break;
            case down: p.addTriangle (c.x - 3.5f, c.y - 2, c.x + 3.5f, c.y - 2, c.x, c.y + 2.5f); g.fillPath (p); break;
            case folder:
                p.startNewSubPath (c.x - 6, c.y - 4); p.lineTo (c.x - 2, c.y - 4); p.lineTo (c.x - 1, c.y - 2.5f);
                p.lineTo (c.x + 6, c.y - 2.5f); p.lineTo (c.x + 6, c.y + 4.5f); p.lineTo (c.x - 6, c.y + 4.5f); p.closeSubPath();
                g.fillPath (p); break;
            case save:
                g.fillRoundedRectangle (c.x - 5.5f, c.y - 5.5f, 11, 11, 1.2f);
                g.setColour (juce::Colour (0xff3a3a3a));
                g.fillRect (c.x - 3.0f, c.y - 5.5f, 6.0f, 3.5f);
                g.fillRect (c.x - 3.5f, c.y + 1.0f, 7.0f, 4.5f);
                break;
            case info:
                g.setFont (VegaFonts::ui (12.0f, true));
                g.drawText ("i", b.toNearestInt(), juce::Justification::centred);
                break;
        }
    }
private:
    Kind kind;
};
