#pragma once
#include "PluginProcessor.h"
#include "Widgets.h"

// One synth layer's controls (A or B)
class LayerPanel : public juce::Component
{
public:
    LayerPanel (VegaSphereProcessor&, int layer);
    void paint (juce::Graphics&) override;
    void resized() override;
    void refresh();

private:
    void chooseSample();

    VegaSphereProcessor& proc;
    APVTS& state;
    const int layer;
    std::unique_ptr<juce::FileChooser> chooser;

    SmallToggle onBtn;
    ChoiceBox srcBox, waveBox, bankBox;
    juce::TextButton loadBtn { "LOAD" }, clearBtn { "CLEAR" };
    SmallToggle loopBtn;
    WaveDisplay display;

    KnobWithLabel pw, pos, start, root, oct, semi, fine, level, pan;
    KnobWithLabel uni, det, spread;
    ChoiceBox ftype;
    KnobWithLabel cut, res, fenv, key, drive;
    KnobWithLabel aa, ad, as, ar, vel, fa, fd, fs, fr;
    int lastSrc = -1;
};

class MainPanel : public juce::Component
{
public:
    static constexpr int W = 1280, H = 736;
    explicit MainPanel (VegaSphereProcessor&);
    void paint (juce::Graphics&) override;
    void resized() override;
    void refresh();
    void mouseUp (const juce::MouseEvent&) override;
    std::function<void()> onScaleChanged;

private:
    void showLayer (int l);
    void showPresetMenu();
    void stepPreset (int delta);
    void savePresetAs();
    void loadPresetFromFile();

    VegaSphereProcessor& proc;
    APVTS& state;
    std::unique_ptr<juce::FileChooser> chooser;

    // top bar
    juce::Label presetName;
    IconButton presetUp { IconButton::up }, presetDown { IconButton::down },
               loadBtn { IconButton::folder }, saveBtn { IconButton::save }, infoBtn { IconButton::info };
    juce::ComboBox zoomBox;

    // layers
    juce::TextButton aBtn { "A" }, bBtn { "B" };
    LayerPanel layerA { proc, 0 }, layerB { proc, 1 };
    int shownLayer = 0;

    // orb + master
    OrbPad orb { state };
    KnobWithLabel glide { state, "glide", "Glide" }, bend { state, "bend", "Bend" }, vol { state, "vol", "Volume" };
    juce::String orbXText, orbYText;

    // modulation
    KnobWithLabel l1rate { state, "l1rate", "Rate" }, l2rate { state, "l2rate", "Rate" };
    ChoiceBox l1shape { state, "l1shape", Choices::lfoShape }, l2shape { state, "l2shape", Choices::lfoShape };
    SmallToggle l1retrig { state, "l1retrig", "RETRIG" }, l2retrig { state, "l2retrig", "RETRIG" };
    KnobWithLabel ma { state, "ma", "Attack" }, md { state, "md", "Decay" }, ms { state, "ms", "Sustain" }, mr { state, "mr", "Release" };
    std::vector<std::unique_ptr<ChoiceBox>> modSrc, modDst;
    std::vector<std::unique_ptr<AmountSlider>> modAmt;

    // fx rack
    ToggleWithLabel drvOn { state, "drv_on", "Drive" }, choOn { state, "cho_on", "Chorus" },
                    dlyOn { state, "dly_on", "Delay" }, revOn { state, "rev_on", "Reverb" };
    KnobWithLabel drvAmt { state, "drv_amt", "Amount" },
                  choRate { state, "cho_rate", "Rate" }, choDepth { state, "cho_depth", "Depth" }, choMix { state, "cho_mix", "Mix" },
                  dlyFb { state, "dly_fb", "Feedback" }, dlyMix { state, "dly_mix", "Mix" },
                  revSize { state, "rev_size", "Size" }, revDamp { state, "rev_damp", "Damp" }, revMix { state, "rev_mix", "Mix" },
                  eqLow { state, "eq_low", "Low" }, eqHigh { state, "eq_high", "High" };
    ChoiceBox dlyDiv { state, "dly_div", Choices::delayDiv };
    SmallToggle dlyPing { state, "dly_ping", "PING" };
    ScopeView scope { proc };

    juce::MidiKeyboardComponent keyboard { proc.keyboardState, juce::MidiKeyboardComponent::horizontalKeyboard };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MainPanel)
};

class VegaSphereEditor : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit VegaSphereEditor (VegaSphereProcessor&);
    ~VegaSphereEditor() override;
    void resized() override;
    void paint (juce::Graphics& g) override { g.fillAll (VegaColours::background); }

private:
    void timerCallback() override { panel.refresh(); }
    void applyScale();

    VegaSphereProcessor& proc;
    VegaLookAndFeel lnf;
    MainPanel panel;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (VegaSphereEditor)
};
