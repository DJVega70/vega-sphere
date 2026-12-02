#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_audio_formats/juce_audio_formats.h>
#include <juce_audio_utils/juce_audio_utils.h>
#include "Parameters.h"
#include "SynthEngine.h"
#include "FxRack.h"
#include "Presets.h"

class VegaSphereProcessor : public juce::AudioProcessor, private juce::Timer
{
public:
    VegaSphereProcessor();
    ~VegaSphereProcessor() override;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout&) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    using juce::AudioProcessor::processBlock;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "Vega Productions Sphere"; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 4.0; }

    int getNumPrograms() override { return numFactoryPresets; }
    int getCurrentProgram() override { return currentProgram; }
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock&) override;
    void setStateInformation (const void*, int) override;

    // ---- presets
    void applyFactoryPreset (int index);
    bool savePreset (const juce::File&);
    bool loadPreset (const juce::File&);
    static juce::File userPresetFolder();
    juce::String getPresetName() const { return presetName; }
    void setPresetName (const juce::String& n) { presetName = n; }

    // ---- samples (message thread)
    bool loadSample (int layer, const juce::File&);
    void clearSample (int layer);
    SampleData::Ptr getSample (int layer) const;

    // ---- UI helpers
    juce::AudioProcessorValueTreeState apvts;
    juce::MidiKeyboardState keyboardState;
    const WavetableSet& getWavetables() const { return *wavetables; }

    static constexpr int scopeSize = 1024;
    float scope[scopeSize] {};
    std::atomic<int> scopePos { 0 };
    std::atomic<float> uiScale { 1.0f };
    std::atomic<float> outPeak { 0.0f };

private:
    void timerCallback() override;
    FxRack::Params readFxParams();

    juce::SharedResourcePointer<WavetableSet> wavetables;
    SharedState shared;
    juce::Synthesiser synth;
    FxRack fx;
    juce::AudioFormatManager formats;

    mutable juce::SpinLock sampleLock;
    SampleData::Ptr pendingSamples[2];
    juce::ReferenceCountedArray<SampleData> graveyard;

    juce::SmoothedValue<float> volume;
    int currentProgram = 0;
    juce::String presetName { "Init Sphere" };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (VegaSphereProcessor)
};
