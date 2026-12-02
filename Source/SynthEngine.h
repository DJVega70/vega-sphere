#pragma once
#include <juce_audio_basics/juce_audio_basics.h>
#include <juce_audio_processors/juce_audio_processors.h>
#include "Parameters.h"
#include "Wavetables.h"

// =====================================================================
//  Shared building blocks
// =====================================================================
struct SampleData : public juce::ReferenceCountedObject
{
    using Ptr = juce::ReferenceCountedObjectPtr<SampleData>;
    juce::AudioBuffer<float> buffer;   // mono
    double sampleRate = 44100.0;
    juce::String path, name;
};

class Envelope
{
public:
    enum Stage { idle, attack, decay, sustain, release };
    void set (float a, float d, float s, float r, double sr)
    {
        attackInc = 1.0f / (float) std::max (1.0, a * sr);
        decayCoef = coef (d, sr);
        sustainLevel = s;
        releaseCoef = coef (r, sr);
    }
    void noteOn()  { stage = attack; }
    void noteOff() { if (stage != idle) stage = release; }
    void reset()   { stage = idle; value = 0.0f; }
    bool isActive() const { return stage != idle; }
    float get() const { return value; }

    // advance n samples, return new value
    float advance (int n)
    {
        switch (stage)
        {
            case attack:
                value += attackInc * (float) n;
                if (value >= 1.0f) { value = 1.0f; stage = decay; }
                break;
            case decay:
                value = sustainLevel + (value - sustainLevel) * std::pow (decayCoef, (float) n);
                if (std::abs (value - sustainLevel) < 1.0e-4f) { value = sustainLevel; stage = sustain; }
                break;
            case sustain: value = sustainLevel; break;
            case release:
                value *= std::pow (releaseCoef, (float) n);
                if (value < 1.0e-4f) { value = 0.0f; stage = idle; }
                break;
            case idle:
            default: break;
        }
        return value;
    }
private:
    static float coef (float t, double sr) { return (float) std::exp (std::log (0.001) / std::max (1.0, t * sr)); }
    Stage stage = idle;
    float value = 0, attackInc = 0.01f, decayCoef = 0.99f, sustainLevel = 1, releaseCoef = 0.99f;
};

// Cytomic-style state variable filter
struct Svf
{
    float ic1 = 0, ic2 = 0;
    void reset() { ic1 = ic2 = 0; }
    inline void tick (float v0, float a1, float a2, float a3, float& lp, float& bp, float& hp, float k)
    {
        const float v3 = v0 - ic2;
        const float v1 = a1 * ic1 + a2 * v3;
        const float v2 = ic2 + a2 * ic1 + a3 * v3;
        ic1 = 2.0f * v1 - ic1;
        ic2 = 2.0f * v2 - ic2;
        lp = v2; bp = v1; hp = v0 - k * v1 - v2;
    }
};

struct FilterCoefs
{
    float a1 = 0, a2 = 0, a3 = 0, k = 2, a1b = 0, a2b = 0, a3b = 0, kb = 1.4f;
    void set (float fc, float res, double sr)
    {
        const float g = std::tan (juce::MathConstants<float>::pi * fc / (float) sr);
        k = 2.0f - 1.96f * juce::jlimit (0.0f, 1.0f, res);
        a1 = 1.0f / (1.0f + g * (g + k)); a2 = g * a1; a3 = g * a2;
        kb = 1.2f;
        a1b = 1.0f / (1.0f + g * (g + kb)); a2b = g * a1b; a3b = g * a2b;
    }
};

// Pointers to all the parameters a voice needs
struct LayerParams
{
    std::atomic<float> *on, *level, *pan, *src, *wave, *pw, *bank, *pos, *oct, *semi, *fine, *uni, *det, *spread,
                       *ftype, *cut, *res, *fenv, *key, *drive, *aa, *ad, *as, *ar, *fa, *fd, *fs, *fr, *vel,
                       *start, *loop, *root;
    void init (juce::AudioProcessorValueTreeState& s, int l)
    {
        auto p = [&] (const char* n) { return s.getRawParameterValue (ID::L (l, n)); };
        on = p ("on"); level = p ("level"); pan = p ("pan"); src = p ("src"); wave = p ("wave"); pw = p ("pw");
        bank = p ("bank"); pos = p ("pos"); oct = p ("oct"); semi = p ("semi"); fine = p ("fine"); uni = p ("uni");
        det = p ("det"); spread = p ("spread"); ftype = p ("ftype"); cut = p ("cut"); res = p ("res"); fenv = p ("fenv");
        key = p ("key"); drive = p ("drive"); aa = p ("aa"); ad = p ("ad"); as = p ("as"); ar = p ("ar");
        fa = p ("fa"); fd = p ("fd"); fs = p ("fs"); fr = p ("fr"); vel = p ("vel"); start = p ("start");
        loop = p ("loop"); root = p ("root");
    }
};

struct SharedState
{
    LayerParams layer[2];
    std::atomic<float> *lfoRate[2], *lfoShape[2], *lfoRetrig[2], *ma, *md, *ms, *mr, *orbX, *orbY, *bend, *glide;
    std::atomic<float> *modSrc[ID::numModSlots], *modDst[ID::numModSlots], *modAmt[ID::numModSlots];
    const WavetableSet* wavetables = nullptr;
    SampleData::Ptr samples[2];          // set by the processor at the start of each block
    double freeLfoPhase[2] { 0, 0 };     // free-running LFO phase (for non-retriggered LFOs)
    float modWheel = 0, aftertouch = 0;
    float lastNote = -1;                  // for glide

    void init (juce::AudioProcessorValueTreeState& s)
    {
        for (int l = 0; l < 2; ++l) layer[l].init (s, l);
        lfoRate[0] = s.getRawParameterValue ("l1rate"); lfoRate[1] = s.getRawParameterValue ("l2rate");
        lfoShape[0] = s.getRawParameterValue ("l1shape"); lfoShape[1] = s.getRawParameterValue ("l2shape");
        lfoRetrig[0] = s.getRawParameterValue ("l1retrig"); lfoRetrig[1] = s.getRawParameterValue ("l2retrig");
        ma = s.getRawParameterValue ("ma"); md = s.getRawParameterValue ("md");
        ms = s.getRawParameterValue ("ms"); mr = s.getRawParameterValue ("mr");
        orbX = s.getRawParameterValue ("orbx"); orbY = s.getRawParameterValue ("orby");
        bend = s.getRawParameterValue ("bend"); glide = s.getRawParameterValue ("glide");
        for (int i = 0; i < ID::numModSlots; ++i)
        {
            modSrc[i] = s.getRawParameterValue (ID::modSrc (i));
            modDst[i] = s.getRawParameterValue (ID::modDst (i));
            modAmt[i] = s.getRawParameterValue (ID::modAmt (i));
        }
    }
};

inline float lfoValue (int shape, double phase, float sh)
{
    const float p = (float) phase;
    switch (shape)
    {
        case 0: return std::sin (juce::MathConstants<float>::twoPi * p);
        case 1: return 1.0f - 4.0f * std::abs (p - 0.5f);
        case 2: return 1.0f - 2.0f * p;
        case 3: return p < 0.5f ? 1.0f : -1.0f;
        default: return sh;
    }
}

inline float polyBlep (double t, double dt)
{
    if (t < dt) { const double x = t / dt; return (float) (x + x - x * x - 1.0); }
    if (t > 1.0 - dt) { const double x = (t - 1.0) / dt; return (float) (x * x + x + x + 1.0); }
    return 0.0f;
}

// =====================================================================
//  Voice
// =====================================================================
struct SphereSound : public juce::SynthesiserSound
{
    bool appliesToNote (int) override { return true; }
    bool appliesToChannel (int) override { return true; }
};

class SphereVoice : public juce::SynthesiserVoice
{
public:
    static constexpr int maxUni = 7, controlBlock = 32;

    explicit SphereVoice (SharedState& s) : sh (s) {}
    using juce::SynthesiserVoice::renderNextBlock;

    bool canPlaySound (juce::SynthesiserSound* s) override { return dynamic_cast<SphereSound*> (s) != nullptr; }

    void startNote (int note, float vel, juce::SynthesiserSound*, int pitchWheel) override
    {
        const double sr = getSampleRate();
        midiNote = (float) note;
        velocity = vel;
        bendSemis = pitchFromWheel (pitchWheel);
        randomValue = rng.nextFloat() * 2.0f - 1.0f;

        const float glideT = sh.glide->load();
        glideFrom = (glideT > 0.0005f && sh.lastNote >= 0) ? sh.lastNote : midiNote;
        glideCoef = glideT > 0.0005f ? (float) std::exp (-1.0 / (glideT * sr / controlBlock * 0.25)) : 0.0f;
        currentPitch = glideFrom;
        sh.lastNote = midiNote;

        for (int l = 0; l < 2; ++l)
        {
            auto& p = sh.layer[l];
            auto& L = layers[l];
            L.amp.set (p.aa->load(), p.ad->load(), p.as->load(), p.ar->load(), sr);
            L.fenv.set (p.fa->load(), p.fd->load(), p.fs->load(), p.fr->load(), sr);
            L.amp.reset(); L.fenv.reset();
            L.amp.noteOn(); L.fenv.noteOn();
            const int uni = juce::jlimit (1, maxUni, (int) p.uni->load());
            const bool isSample = (int) p.src->load() == 2;
            double startPos = 0;
            if (isSample && sh.samples[l] != nullptr)
                startPos = p.start->load() * (sh.samples[l]->buffer.getNumSamples() - 1);
            for (int u = 0; u < maxUni; ++u)
                L.phase[u] = isSample ? startPos : (uni > 1 ? rng.nextDouble() : 0.0);
            for (auto& f : L.f) f.reset();
            L.done = false;
            L.lastGainL = L.lastGainR = 0;
        }
        menv.set (sh.ma->load(), sh.md->load(), sh.ms->load(), sh.mr->load(), sr);
        menv.reset(); menv.noteOn();
        for (int i = 0; i < 2; ++i)
        {
            lfoPhase[i] = sh.lfoRetrig[i]->load() > 0.5f ? 0.0 : sh.freeLfoPhase[i];
            shValue[i] = rng.nextFloat() * 2.0f - 1.0f;
        }
        dstPrev.fill (0.0f);
    }

    void stopNote (float, bool allowTailOff) override
    {
        if (allowTailOff)
        {
            for (auto& L : layers) { L.amp.noteOff(); L.fenv.noteOff(); }
            menv.noteOff();
        }
        else
        {
            for (auto& L : layers) { L.amp.reset(); L.fenv.reset(); }
            clearCurrentNote();
        }
    }

    void pitchWheelMoved (int v) override { bendSemis = pitchFromWheel (v); }
    void controllerMoved (int cc, int v) override { if (cc == 1) sh.modWheel = (float) v / 127.0f; }
    void aftertouchChanged (int v) override { sh.aftertouch = (float) v / 127.0f; }
    void channelPressureChanged (int v) override { sh.aftertouch = (float) v / 127.0f; }

    void renderNextBlock (juce::AudioBuffer<float>& out, int start, int num) override
    {
        if (! isVoiceActive()) return;
        while (num > 0)
        {
            const int n = std::min (num, controlBlock);
            renderChunk (out, start, n);
            start += n; num -= n;
            if (! layers[0].amp.isActive() && ! layers[1].amp.isActive()) { clearCurrentNote(); return; }
        }
    }

private:
    struct Layer
    {
        Envelope amp, fenv;
        double phase[maxUni] {};
        Svf f[4];               // L/R × two stages
        bool done = false;
        float lastGainL = 0, lastGainR = 0;
    };

    SharedState& sh;
    Layer layers[2];
    Envelope menv;
    juce::Random rng { juce::Random::getSystemRandom().nextInt64() };
    float midiNote = 60, velocity = 1, bendSemis = 0, randomValue = 0;
    float glideFrom = 60, glideCoef = 0, currentPitch = 60;
    double lfoPhase[2] {};
    float shValue[2] {};
    std::array<float, ModDst::count> dstPrev {};

    float pitchFromWheel (int v) const { return ((float) v - 8192.0f) / 8192.0f * sh.bend->load(); }

    void renderChunk (juce::AudioBuffer<float>& out, int start, int n)
    {
        const double sr = getSampleRate();

        // ---- modulation sources (control rate)
        float lfo[2];
        for (int i = 0; i < 2; ++i)
        {
            lfo[i] = lfoValue ((int) sh.lfoShape[i]->load(), lfoPhase[i], shValue[i]);
            const float rateMod = dstPrev[(size_t) (i == 0 ? ModDst::lfo1Rate : ModDst::lfo2Rate)];
            const double rate = sh.lfoRate[i]->load() * std::pow (2.0, rateMod * 3.0);
            lfoPhase[i] += rate * n / sr;
            if (lfoPhase[i] >= 1.0) { lfoPhase[i] -= std::floor (lfoPhase[i]); shValue[i] = rng.nextFloat() * 2.0f - 1.0f; }
        }
        const float mod = menv.advance (n);

        float S[ModSrc::count] {};
        S[ModSrc::lfo1] = lfo[0]; S[ModSrc::lfo2] = lfo[1]; S[ModSrc::modEnv] = mod;
        S[ModSrc::velocity] = velocity; S[ModSrc::modWheel] = sh.modWheel; S[ModSrc::aftertouch] = sh.aftertouch;
        S[ModSrc::orbX] = sh.orbX->load() * 2.0f - 1.0f; S[ModSrc::orbY] = sh.orbY->load() * 2.0f - 1.0f;
        S[ModSrc::keyTrack] = (midiNote - 60.0f) / 60.0f; S[ModSrc::random] = randomValue;

        std::array<float, ModDst::count> D {};
        for (int i = 0; i < ID::numModSlots; ++i)
        {
            const int s = (int) sh.modSrc[i]->load(), d = (int) sh.modDst[i]->load();
            if (s > 0 && d > 0 && s < ModSrc::count && d < ModDst::count)
                D[(size_t) d] += S[s] * sh.modAmt[i]->load();
        }
        dstPrev = D;

        // glide
        currentPitch = midiNote + (currentPitch - midiNote) * glideCoef;

        for (int l = 0; l < 2; ++l)
        {
            auto& p = sh.layer[l];
            auto& L = layers[l];
            if (p.on->load() < 0.5f || ! L.amp.isActive()) { L.amp.advance (n); L.fenv.advance (n); continue; }

            const int src = (int) p.src->load();
            const float pitchMod = (D[ModDst::pitch] + D[(size_t) (l == 0 ? ModDst::aPitch : ModDst::bPitch)]) * 12.0f;
            const float semis = currentPitch + p.oct->load() * 12.0f + p.semi->load() + p.fine->load() * 0.01f + bendSemis + pitchMod;
            const double freq = 440.0 * std::pow (2.0, (semis - 69.0) / 12.0);

            const float fenvStart = L.fenv.get();
            const float fe = L.fenv.advance (n);
            juce::ignoreUnused (fenvStart);
            const float ampStart = L.amp.get();
            const float ampEnd = L.amp.advance (n);

            // filter
            const int ftype = (int) p.ftype->load();
            float logCut = std::log2 (p.cut->load()) + p.fenv->load() * fe * 6.0f
                           + p.key->load() * (midiNote - 60.0f) / 12.0f
                           + (D[ModDst::cutoff] + D[(size_t) (l == 0 ? ModDst::aCutoff : ModDst::bCutoff)]) * 5.0f;
            const float fc = juce::jlimit (20.0f, (float) std::min (20000.0, sr * 0.45), std::exp2 (logCut));
            FilterCoefs fcs;
            fcs.set (fc, juce::jlimit (0.0f, 1.0f, p.res->load() + D[ModDst::reso]), sr);
            const float drive = p.drive->load();
            const float driveGain = 1.0f + drive * 5.0f;
            const float driveComp = 1.0f / std::sqrt (driveGain);

            // gain / pan
            const float velGain = 1.0f - p.vel->load() * (1.0f - velocity);
            float lvl = p.level->load() * juce::jlimit (0.0f, 2.0f, 1.0f + D[ModDst::level]) * velGain;
            const float mix = D[ModDst::layerMix];
            lvl *= l == 0 ? juce::jlimit (0.0f, 1.0f, 1.0f - mix) : juce::jlimit (0.0f, 1.0f, 1.0f + mix);
            const float pan = juce::jlimit (-1.0f, 1.0f, p.pan->load() + D[ModDst::pan]);
            const float pa = (pan + 1.0f) * juce::MathConstants<float>::pi * 0.25f;
            const float gL0 = L.lastGainL, gR0 = L.lastGainR;
            const float gL1 = lvl * std::cos (pa) * ampEnd * 0.35f, gR1 = lvl * std::sin (pa) * ampEnd * 0.35f;
            juce::ignoreUnused (ampStart);
            L.lastGainL = gL1; L.lastGainR = gR1;

            // unison
            const int uni = juce::jlimit (1, maxUni, (int) p.uni->load());
            const float det = juce::jlimit (0.0f, 1.0f, p.det->load() + D[ModDst::detune]) * 0.6f;
            const float spread = p.spread->load();
            double inc[maxUni]; float uL[maxUni], uR[maxUni];
            const float uniNorm = 1.0f / std::sqrt ((float) uni);
            for (int u = 0; u < uni; ++u)
            {
                const float t = uni == 1 ? 0.0f : (float) u / (float) (uni - 1) * 2.0f - 1.0f;
                inc[u] = freq * std::pow (2.0, t * det / 12.0) / sr;
                const float up = (t * spread + 1.0f) * juce::MathConstants<float>::pi * 0.25f;
                uL[u] = std::cos (up) * 1.4142f * uniNorm; uR[u] = std::sin (up) * 1.4142f * uniNorm;
            }

            const int wave = (int) p.wave->load();
            const float pw = juce::jlimit (0.05f, 0.95f, p.pw->load() + D[ModDst::pw] * 0.45f);
            const int bank = juce::jlimit (0, WavetableSet::numBanks - 1, (int) p.bank->load());
            const float wtPos = juce::jlimit (0.0f, 1.0f, p.pos->load() + D[ModDst::wtPos]
                                                         + D[(size_t) (l == 0 ? ModDst::aWtPos : ModDst::bWtPos)]);
            const int mip = WavetableSet::mipFor (freq * std::pow (2.0, det / 12.0), sr);

            SampleData* smp = sh.samples[l].get();
            double smpRate = 0; int smpLen = 0; double loopStart = 0; bool loop = p.loop->load() > 0.5f;
            if (src == 2)
            {
                if (smp == nullptr || smp->buffer.getNumSamples() < 2) { L.amp.reset(); continue; }
                smpLen = smp->buffer.getNumSamples();
                loopStart = p.start->load() * (smpLen - 1);
                smpRate = std::pow (2.0, (semis - p.root->load()) / 12.0) * smp->sampleRate / sr;
            }

            auto* outL = out.getWritePointer (0, start);
            auto* outR = out.getNumChannels() > 1 ? out.getWritePointer (1, start) : nullptr;

            for (int i = 0; i < n; ++i)
            {
                float sl = 0, sr2 = 0;
                for (int u = 0; u < uni; ++u)
                {
                    double& ph = L.phase[u];
                    float v = 0;
                    if (src == 0)
                    {
                        const double dt = inc[u];
                        switch (wave)
                        {
                            case 0: v = (float) (2.0 * ph - 1.0) - polyBlep (ph, dt); break;
                            case 1:
                            {
                                v = ph < pw ? 1.0f : -1.0f;
                                v += polyBlep (ph, dt);
                                double p2 = ph + 1.0 - pw; p2 -= std::floor (p2);
                                v -= polyBlep (p2, dt);
                                break;
                            }
                            case 2: v = 1.0f - 4.0f * (float) std::abs (ph - 0.5); break;
                            case 3: v = std::sin (juce::MathConstants<float>::twoPi * (float) ph); break;
                            default: v = rng.nextFloat() * 2.0f - 1.0f; break;
                        }
                        ph += dt; if (ph >= 1.0) ph -= 1.0;
                    }
                    else if (src == 1)
                    {
                        v = sh.wavetables->lookup (bank, wtPos, mip, ph);
                        ph += inc[u]; if (ph >= 1.0) ph -= 1.0;
                    }
                    else
                    {
                        if (ph >= smpLen - 1)
                        {
                            if (loop && smpLen - 1 - loopStart > 16) ph = loopStart + std::fmod (ph - loopStart, smpLen - 1 - loopStart);
                            else { v = 0; continue; }
                        }
                        const int i0 = (int) ph; const float fr = (float) (ph - i0);
                        const float* d = smp->buffer.getReadPointer (0);
                        v = d[i0] + fr * (d[i0 + 1] - d[i0]);
                        ph += smpRate * (inc[u] / inc[uni / 2]);
                    }
                    sl += v * uL[u]; sr2 += v * uR[u];
                }

                if (drive > 0.001f) { sl = std::tanh (sl * driveGain) * driveComp; sr2 = std::tanh (sr2 * driveGain) * driveComp; }

                if (ftype != 5)
                {
                    float lp, bp, hp, lp2, bp2, hp2;
                    float ch[2] { sl, sr2 };
                    for (int c = 0; c < 2; ++c)
                    {
                        L.f[c].tick (ch[c], fcs.a1, fcs.a2, fcs.a3, lp, bp, hp, fcs.k);
                        switch (ftype)
                        {
                            case 0: L.f[c + 2].tick (lp, fcs.a1b, fcs.a2b, fcs.a3b, lp2, bp2, hp2, fcs.kb); ch[c] = lp2; break;
                            case 1: ch[c] = lp; break;
                            case 2: ch[c] = bp * fcs.k; break;
                            case 3: ch[c] = hp; break;
                            default: ch[c] = lp + hp; break;
                        }
                    }
                    sl = ch[0]; sr2 = ch[1];
                }

                const float t = (float) (i + 1) / (float) n;
                const float gl = gL0 + t * (gL1 - gL0), gr = gR0 + t * (gR1 - gR0);
                outL[i] += sl * gl;
                if (outR != nullptr) outR[i] += sr2 * gr; else outL[i] += sr2 * gr;
            }
        }
    }
};
