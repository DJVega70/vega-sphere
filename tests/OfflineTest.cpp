// Offline sanity test: plays a chord on every factory patch and checks the output
// is finite, audible, not clipping hard, and decays after note-off.
#include "../Source/PluginProcessor.h"
#include <iostream>

int main()
{
    juce::ScopedJuceInitialiser_GUI init;
    std::unique_ptr<juce::AudioProcessor> base (createPluginFilter());
    auto& p = dynamic_cast<VegaSphereProcessor&> (*base);
    const double fs = 48000; const int block = 256;
    p.setPlayConfigDetails (0, 2, fs, block);
    p.prepareToPlay (fs, block);

    // write a test sample so the sample path is exercised too
    auto wav = juce::File::getSpecialLocation (juce::File::tempDirectory).getChildFile ("vega_sphere_test.wav");
    {
        juce::WavAudioFormat fmt;
        std::unique_ptr<juce::FileOutputStream> os (wav.createOutputStream());
        os->setPosition (0); os->truncate();
        std::unique_ptr<juce::AudioFormatWriter> w (fmt.createWriterFor (os.get(), 44100, 1, 16, {}, 0));
        if (w != nullptr) os.release();
        juce::AudioBuffer<float> b (1, 44100);
        for (int i = 0; i < 44100; ++i) b.setSample (0, i, 0.5f * std::sin (juce::MathConstants<float>::twoPi * 261.63f * i / 44100.0f));
        w->writeFromAudioSampleBuffer (b, 0, b.getNumSamples());
    }

    int fails = 0;
    const int chord[] { 48, 55, 60, 64, 67, 71 };
    for (int preset = 0; preset <= numFactoryPresets; ++preset)
    {
        const bool sampleTest = preset == numFactoryPresets;
        p.applyFactoryPreset (sampleTest ? 0 : preset);
        if (sampleTest)
        {
            if (! p.loadSample (0, wav)) { std::cout << "FAIL could not load test sample\n"; ++fails; continue; }
            auto* src = p.apvts.getParameter ("a_src"); src->setValueNotifyingHost (src->convertTo0to1 (2));
            auto* uni = p.apvts.getParameter ("a_uni"); uni->setValueNotifyingHost (uni->convertTo0to1 (3));
        }
        juce::AudioBuffer<float> buf (2, block);
        for (int b = 0; b < 40; ++b) { juce::MidiBuffer none; p.processBlock (buf, none); }   // let smoothing settle
        float peak = 0, energy = 0, tail = 0; bool finite = true;
        const int onBlocks = (int) (fs * 2.5 / block), offBlocks = (int) (fs * 6.0 / block);
        for (int b = 0; b < onBlocks + offBlocks; ++b)
        {
            juce::MidiBuffer midi;
            if (b == 0) for (int n : chord) midi.addEvent (juce::MidiMessage::noteOn (1, n, (juce::uint8) 100), 0);
            if (b == 10) midi.addEvent (juce::MidiMessage::pitchWheel (1, 12000), 0);
            if (b == onBlocks) for (int n : chord) midi.addEvent (juce::MidiMessage::noteOff (1, n), 0);
            p.processBlock (buf, midi);
            for (int c = 0; c < 2; ++c)
                for (int i = 0; i < block; ++i)
                {
                    const float v = buf.getSample (c, i);
                    if (! std::isfinite (v)) finite = false;
                    peak = std::max (peak, std::abs (v));
                    if (b < onBlocks) energy += v * v;
                    if (b >= onBlocks + offBlocks - 4) tail = std::max (tail, std::abs (v));
                }
        }
        const float rms = std::sqrt (energy / (onBlocks * block * 2.0f));
        const juce::String name = sampleTest ? juce::String ("[sample layer test]") : juce::String (factoryPresets[preset].name);
        const bool ok = finite && rms > 0.005f && peak < 2.0f && tail < 0.02f;
        std::cout << (ok ? "ok   " : "FAIL ") << name.paddedRight (' ', 24) << " rms " << juce::String (juce::Decibels::gainToDecibels (rms), 1)
                  << " dB  peak " << juce::String (juce::Decibels::gainToDecibels (peak), 1) << " dB  tail " << tail
                  << (finite ? "" : "  NaN!") << "\n";
        if (! ok) ++fails;
    }
    wav.deleteFile();
    std::cout << (fails == 0 ? "ALL PASSED" : juce::String (fails) + " FAILURES") << "\n";
    return fails == 0 ? 0 : 1;
}
