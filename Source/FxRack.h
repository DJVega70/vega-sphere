#pragma once
#include <juce_dsp/juce_dsp.h>

// =====================================================================
//  FX rack: Drive → Chorus → Delay → Reverb → EQ
// =====================================================================
class FxRack
{
public:
    struct Params
    {
        bool drvOn = false; float drvAmt = 0.3f;
        bool choOn = false; float choRate = 0.6f, choDepth = 0.4f, choMix = 0.4f;
        bool dlyOn = false; int dlyDiv = 2; float dlyFb = 0.35f, dlyMix = 0.2f; bool dlyPing = true;
        bool revOn = false; float revSize = 0.6f, revDamp = 0.4f, revMix = 0.25f;
        float eqLow = 0, eqHigh = 0;
        double bpm = 120.0;
    };

    void prepare (double sampleRate, int maxBlock)
    {
        sr = sampleRate;
        juce::dsp::ProcessSpec spec { sampleRate, (juce::uint32) maxBlock, 2 };
        chorus.prepare (spec);
        chorus.setCentreDelay (8.0f);
        chorus.setFeedback (0.1f);
        reverb.prepare (spec);
        lowShelf.prepare (spec); highShelf.prepare (spec);
        const int maxDelay = (int) (sampleRate * 3.0) + 4;
        for (auto& d : delayBuf) d.assign ((size_t) maxDelay, 0.0f);
        writePos = 0;
        delaySmoothed.reset (sampleRate, 0.25);
        lastLow = lastHigh = 1000.0f;
        reset();
    }

    void reset()
    {
        chorus.reset(); reverb.reset(); lowShelf.reset(); highShelf.reset();
        for (auto& d : delayBuf) std::fill (d.begin(), d.end(), 0.0f);
        damp[0] = damp[1] = 0;
    }

    void process (juce::AudioBuffer<float>& buf, const Params& p)
    {
        const int n = buf.getNumSamples();
        auto* L = buf.getWritePointer (0);
        auto* R = buf.getNumChannels() > 1 ? buf.getWritePointer (1) : L;

        if (p.drvOn)
        {
            const float g = 1.0f + p.drvAmt * 9.0f, comp = 1.0f / std::tanh (g * 0.5f) * 0.5f;
            for (int i = 0; i < n; ++i) { L[i] = std::tanh (L[i] * g) * comp; if (R != L) R[i] = std::tanh (R[i] * g) * comp; }
        }

        juce::dsp::AudioBlock<float> block (buf);
        juce::dsp::ProcessContextReplacing<float> ctx (block);

        if (p.choOn)
        {
            chorus.setRate (p.choRate);
            chorus.setDepth (p.choDepth);
            chorus.setMix (p.choMix);
            chorus.process (ctx);
        }

        if (p.dlyOn) processDelay (L, R, n, p);
        else delaySmoothed.setCurrentAndTargetValue (delaySamples (p));

        if (p.revOn)
        {
            juce::dsp::Reverb::Parameters rp;
            rp.roomSize = 0.3f + p.revSize * 0.68f;
            rp.damping = p.revDamp;
            rp.wetLevel = p.revMix;
            rp.dryLevel = 1.0f - p.revMix * 0.6f;
            rp.width = 1.0f;
            reverb.setParameters (rp);
            reverb.process (ctx);
        }

        if (std::abs (p.eqLow) > 0.05f || std::abs (p.eqHigh) > 0.05f)
        {
            if (p.eqLow != lastLow)
            { *lowShelf.state = *juce::dsp::IIR::Coefficients<float>::makeLowShelf (sr, 150.0, 0.7, juce::Decibels::decibelsToGain (p.eqLow)); lastLow = p.eqLow; }
            if (p.eqHigh != lastHigh)
            { *highShelf.state = *juce::dsp::IIR::Coefficients<float>::makeHighShelf (sr, 7000.0, 0.7, juce::Decibels::decibelsToGain (p.eqHigh)); lastHigh = p.eqHigh; }
            lowShelf.process (ctx);
            highShelf.process (ctx);
        }
    }

private:
    double sr = 44100;
    juce::dsp::Chorus<float> chorus;
    juce::dsp::Reverb reverb;
    using Shelf = juce::dsp::ProcessorDuplicator<juce::dsp::IIR::Filter<float>, juce::dsp::IIR::Coefficients<float>>;
    Shelf lowShelf, highShelf;
    float lastLow = 1000, lastHigh = 1000;
    std::vector<float> delayBuf[2];
    int writePos = 0;
    float damp[2] {};
    juce::SmoothedValue<float> delaySmoothed;

    float delaySamples (const Params& p) const
    {
        const double beats[] { 0.25, 0.5, 0.75, 1.0, 1.5, 2.0 };
        const double secs = 60.0 / juce::jlimit (40.0, 300.0, p.bpm) * beats[juce::jlimit (0, 5, p.dlyDiv)];
        return (float) juce::jlimit (1.0, (double) delayBuf[0].size() - 2, secs * sr);
    }

    void processDelay (float* L, float* R, int n, const Params& p)
    {
        delaySmoothed.setTargetValue (delaySamples (p));
        const int size = (int) delayBuf[0].size();
        const float dampCoef = std::exp (-juce::MathConstants<float>::twoPi * 5000.0f / (float) sr);
        for (int i = 0; i < n; ++i)
        {
            const float d = delaySmoothed.getNextValue();
            float rd = (float) writePos - d; if (rd < 0) rd += (float) size;
            const int i0 = (int) rd; const int i1 = (i0 + 1) % size; const float fr = rd - (float) i0;
            float wet[2];
            for (int c = 0; c < 2; ++c)
            {
                const auto& b = delayBuf[c];
                wet[c] = b[(size_t) i0] + fr * (b[(size_t) i1] - b[(size_t) i0]);
                damp[c] = wet[c] + dampCoef * (damp[c] - wet[c]);
            }
            const float inL = L[i], inR = R[i];
            if (p.dlyPing)
            {
                delayBuf[0][(size_t) writePos] = (inL + inR) * 0.5f + damp[1] * p.dlyFb;
                delayBuf[1][(size_t) writePos] = damp[0] * p.dlyFb;
            }
            else
            {
                delayBuf[0][(size_t) writePos] = inL + damp[0] * p.dlyFb;
                delayBuf[1][(size_t) writePos] = inR + damp[1] * p.dlyFb;
            }
            L[i] = inL + wet[0] * p.dlyMix;
            if (R != L) R[i] = inR + wet[1] * p.dlyMix;
            if (++writePos >= size) writePos = 0;
        }
    }
};
