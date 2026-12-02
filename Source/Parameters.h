#pragma once
#include <juce_audio_processors/juce_audio_processors.h>

// =====================================================================
//  Vega Productions Sphere — parameter IDs and layout
// =====================================================================
namespace Choices
{
    inline const juce::StringArray source   { "Analog", "Wavetable", "Sample" };
    inline const juce::StringArray wave     { "Saw", "Square", "Triangle", "Sine", "Noise" };
    inline const juce::StringArray bank     { "Classic", "Vocal", "Organ", "EP Tine", "Digital Sync", "Soft Pad" };
    inline const juce::StringArray filter   { "LP 24", "LP 12", "Band", "HP 12", "Notch", "Off" };
    inline const juce::StringArray lfoShape { "Sine", "Triangle", "Saw", "Square", "S&H" };
    inline const juce::StringArray modSrc   { "None", "LFO 1", "LFO 2", "Mod Env", "Velocity", "Mod Wheel",
                                              "Aftertouch", "Orb X", "Orb Y", "Key Track", "Random" };
    inline const juce::StringArray modDst   { "None", "Pitch", "A Pitch", "B Pitch", "Cutoff", "A Cutoff", "B Cutoff",
                                              "Resonance", "WT Pos", "A WT Pos", "B WT Pos", "Level", "Layer Mix",
                                              "Pan", "Detune", "Pulse Width", "LFO 1 Rate", "LFO 2 Rate" };
    inline const juce::StringArray delayDiv { "1/16", "1/8", "1/8 D", "1/4", "1/4 D", "1/2" };
}

namespace ModSrc { enum { none, lfo1, lfo2, modEnv, velocity, modWheel, aftertouch, orbX, orbY, keyTrack, random, count }; }
namespace ModDst { enum { none, pitch, aPitch, bPitch, cutoff, aCutoff, bCutoff, reso, wtPos, aWtPos, bWtPos,
                          level, layerMix, pan, detune, pw, lfo1Rate, lfo2Rate, count }; }

namespace ID
{
    constexpr int numModSlots = 6;
    inline juce::String L (int layer, const char* name) { return juce::String (layer == 0 ? "a_" : "b_") + name; }
    inline juce::String modSrc (int i) { return "src" + juce::String (i + 1); }
    inline juce::String modDst (int i) { return "dst" + juce::String (i + 1); }
    inline juce::String modAmt (int i) { return "amt" + juce::String (i + 1); }
}

namespace vega
{
    inline juce::NormalisableRange<float> timeRange (float lo, float hi)
    {
        juce::NormalisableRange<float> r (lo, hi);
        r.setSkewForCentre (std::min (hi, 0.6f));
        return r;
    }

    inline juce::AudioProcessorValueTreeState::ParameterLayout createLayout()
    {
        using namespace juce;
        AudioProcessorValueTreeState::ParameterLayout layout;
        auto fl = [&] (const String& id, const String& name, NormalisableRange<float> r, float def, const String& suffix = {})
        {
            layout.add (std::make_unique<AudioParameterFloat> (ParameterID { id, 1 }, name, r, def,
                                                               AudioParameterFloatAttributes().withLabel (suffix)));
        };
        auto in = [&] (const String& id, const String& name, int lo, int hi, int def)
        { layout.add (std::make_unique<AudioParameterInt> (ParameterID { id, 1 }, name, lo, hi, def)); };
        auto ch = [&] (const String& id, const String& name, const StringArray& c, int def)
        { layout.add (std::make_unique<AudioParameterChoice> (ParameterID { id, 1 }, name, c, def)); };
        auto bo = [&] (const String& id, const String& name, bool def)
        { layout.add (std::make_unique<AudioParameterBool> (ParameterID { id, 1 }, name, def)); };

        NormalisableRange<float> cutRange (20.0f, 20000.0f);
        cutRange.setSkewForCentre (1000.0f);

        for (int l = 0; l < 2; ++l)
        {
            const String n = l == 0 ? "A " : "B ";
            bo (ID::L (l, "on"),     n + "On", l == 0);
            fl (ID::L (l, "level"),  n + "Level", { 0.0f, 1.0f }, 0.8f);
            fl (ID::L (l, "pan"),    n + "Pan", { -1.0f, 1.0f }, 0.0f);
            ch (ID::L (l, "src"),    n + "Source", Choices::source, 0);
            ch (ID::L (l, "wave"),   n + "Wave", Choices::wave, 0);
            fl (ID::L (l, "pw"),     n + "Pulse Width", { 0.05f, 0.95f }, 0.5f);
            ch (ID::L (l, "bank"),   n + "Wavetable", Choices::bank, 0);
            fl (ID::L (l, "pos"),    n + "WT Position", { 0.0f, 1.0f }, 0.0f);
            in (ID::L (l, "oct"),    n + "Octave", -3, 3, 0);
            in (ID::L (l, "semi"),   n + "Semitone", -12, 12, 0);
            fl (ID::L (l, "fine"),   n + "Fine", { -100.0f, 100.0f }, 0.0f, "ct");
            in (ID::L (l, "uni"),    n + "Unison", 1, 7, 1);
            fl (ID::L (l, "det"),    n + "Detune", { 0.0f, 1.0f }, 0.3f);
            fl (ID::L (l, "spread"), n + "Spread", { 0.0f, 1.0f }, 0.6f);
            ch (ID::L (l, "ftype"),  n + "Filter Type", Choices::filter, 0);
            fl (ID::L (l, "cut"),    n + "Cutoff", cutRange, 8000.0f, "Hz");
            fl (ID::L (l, "res"),    n + "Resonance", { 0.0f, 1.0f }, 0.1f);
            fl (ID::L (l, "fenv"),   n + "Filter Env", { -1.0f, 1.0f }, 0.0f);
            fl (ID::L (l, "key"),    n + "Key Track", { 0.0f, 1.0f }, 0.3f);
            fl (ID::L (l, "drive"),  n + "Drive", { 0.0f, 1.0f }, 0.0f);
            fl (ID::L (l, "aa"),     n + "Amp Attack", timeRange (0.001f, 10.0f), 0.005f, "s");
            fl (ID::L (l, "ad"),     n + "Amp Decay", timeRange (0.001f, 10.0f), 0.3f, "s");
            fl (ID::L (l, "as"),     n + "Amp Sustain", { 0.0f, 1.0f }, 0.8f);
            fl (ID::L (l, "ar"),     n + "Amp Release", timeRange (0.001f, 15.0f), 0.3f, "s");
            fl (ID::L (l, "fa"),     n + "Filter Attack", timeRange (0.001f, 10.0f), 0.005f, "s");
            fl (ID::L (l, "fd"),     n + "Filter Decay", timeRange (0.001f, 10.0f), 0.4f, "s");
            fl (ID::L (l, "fs"),     n + "Filter Sustain", { 0.0f, 1.0f }, 0.5f);
            fl (ID::L (l, "fr"),     n + "Filter Release", timeRange (0.001f, 15.0f), 0.4f, "s");
            fl (ID::L (l, "vel"),    n + "Velocity", { 0.0f, 1.0f }, 0.5f);
            fl (ID::L (l, "start"),  n + "Sample Start", { 0.0f, 1.0f }, 0.0f);
            bo (ID::L (l, "loop"),   n + "Sample Loop", true);
            in (ID::L (l, "root"),   n + "Sample Root", 0, 127, 60);
        }

        for (int i = 0; i < 2; ++i)
        {
            const String n = "LFO " + String (i + 1);
            NormalisableRange<float> rr (0.02f, 20.0f); rr.setSkewForCentre (2.0f);
            fl (i == 0 ? "l1rate" : "l2rate", n + " Rate", rr, i == 0 ? 2.0f : 0.25f, "Hz");
            ch (i == 0 ? "l1shape" : "l2shape", n + " Shape", Choices::lfoShape, i == 0 ? 0 : 1);
            bo (i == 0 ? "l1retrig" : "l2retrig", n + " Retrigger", false);
        }
        fl ("ma", "Mod Env Attack", timeRange (0.001f, 10.0f), 0.01f, "s");
        fl ("md", "Mod Env Decay", timeRange (0.001f, 10.0f), 0.6f, "s");
        fl ("ms", "Mod Env Sustain", { 0.0f, 1.0f }, 0.0f);
        fl ("mr", "Mod Env Release", timeRange (0.001f, 15.0f), 0.5f, "s");

        const int defSrc[] { ModSrc::modWheel, ModSrc::none, ModSrc::none, ModSrc::none, ModSrc::orbX, ModSrc::orbY };
        const int defDst[] { ModDst::cutoff,   ModDst::none, ModDst::none, ModDst::none, ModDst::cutoff, ModDst::layerMix };
        const float defAmt[] { 0.3f, 0.0f, 0.0f, 0.0f, 0.35f, 0.6f };
        for (int i = 0; i < ID::numModSlots; ++i)
        {
            ch (ID::modSrc (i), "Mod " + String (i + 1) + " Source", Choices::modSrc, defSrc[i]);
            ch (ID::modDst (i), "Mod " + String (i + 1) + " Dest", Choices::modDst, defDst[i]);
            fl (ID::modAmt (i), "Mod " + String (i + 1) + " Amount", { -1.0f, 1.0f }, defAmt[i]);
        }

        fl ("orbx", "Orb X", { 0.0f, 1.0f }, 0.5f);
        fl ("orby", "Orb Y", { 0.0f, 1.0f }, 0.5f);
        fl ("vol", "Master Volume", { -48.0f, 6.0f }, -6.0f, "dB");
        in ("bend", "Pitch Bend Range", 0, 24, 2);
        fl ("glide", "Glide", timeRange (0.0f, 2.0f), 0.0f, "s");

        // FX rack
        bo ("drv_on", "Drive On", false);
        fl ("drv_amt", "Drive Amount", { 0.0f, 1.0f }, 0.3f);
        bo ("cho_on", "Chorus On", false);
        fl ("cho_rate", "Chorus Rate", { 0.05f, 5.0f }, 0.6f, "Hz");
        fl ("cho_depth", "Chorus Depth", { 0.0f, 1.0f }, 0.4f);
        fl ("cho_mix", "Chorus Mix", { 0.0f, 1.0f }, 0.4f);
        bo ("dly_on", "Delay On", false);
        ch ("dly_div", "Delay Time", Choices::delayDiv, 2);
        fl ("dly_fb", "Delay Feedback", { 0.0f, 0.95f }, 0.35f);
        fl ("dly_mix", "Delay Mix", { 0.0f, 1.0f }, 0.2f);
        bo ("dly_ping", "Delay Ping-Pong", true);
        bo ("rev_on", "Reverb On", false);
        fl ("rev_size", "Reverb Size", { 0.0f, 1.0f }, 0.6f);
        fl ("rev_damp", "Reverb Damping", { 0.0f, 1.0f }, 0.4f);
        fl ("rev_mix", "Reverb Mix", { 0.0f, 1.0f }, 0.25f);
        fl ("eq_low", "EQ Low", { -12.0f, 12.0f }, 0.0f, "dB");
        fl ("eq_high", "EQ High", { -12.0f, 12.0f }, 0.0f, "dB");
        return layout;
    }
}
