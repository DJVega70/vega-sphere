#pragma once
#include <juce_core/juce_core.h>
#include <vector>
#include <cmath>

// =====================================================================
//  Band-limited wavetable banks (built once, shared by all instances)
//  Each bank: 8 frames, each frame stored at 10 mip levels
//  (512, 256 ... 1 harmonics) so high notes never alias.
// =====================================================================
class WavetableSet
{
public:
    static constexpr int N = 2048, numFrames = 8, numMips = 10, maxH = 512, numBanks = 6;

    WavetableSet()
    {
        data.assign ((size_t) numBanks * numFrames * numMips * (N + 1), 0.0f);
        sinTab.resize (N);
        for (int i = 0; i < N; ++i) sinTab[(size_t) i] = (float) std::sin (juce::MathConstants<double>::twoPi * i / N);

        std::vector<float> a (maxH + 1), b (maxH + 1);
        for (int bank = 0; bank < numBanks; ++bank)
            for (int f = 0; f < numFrames; ++f)
            {
                std::fill (a.begin(), a.end(), 0.0f);
                std::fill (b.begin(), b.end(), 0.0f);
                spectrum (bank, (float) f / (float) (numFrames - 1), a, b);
                build (bank, f, a, b);
            }
    }

    // pick the mip whose harmonic count fits under Nyquist
    static int mipFor (double freq, double sampleRate)
    {
        const double allowed = sampleRate * 0.5 / std::max (1.0, freq);
        int m = 0;
        while (m < numMips - 1 && (maxH >> m) > allowed) ++m;
        return m;
    }

    const float* table (int bank, int frame, int mip) const
    {
        return data.data() + ((size_t) ((bank * numFrames + frame) * numMips + mip)) * (N + 1);
    }

    // phase 0..1, pos 0..1 (morph between frames)
    float lookup (int bank, float pos, int mip, double phase) const
    {
        const float fp = juce::jlimit (0.0f, 1.0f, pos) * (numFrames - 1);
        const int f0 = std::min ((int) fp, numFrames - 2);
        const float ff = fp - (float) f0;
        const double idx = phase * N;
        const int i = (int) idx;
        const float fr = (float) (idx - i);
        const float* t0 = table (bank, f0, mip);
        const float* t1 = table (bank, f0 + 1, mip);
        const float s0 = t0[i] + fr * (t0[i + 1] - t0[i]);
        const float s1 = t1[i] + fr * (t1[i + 1] - t1[i]);
        return s0 + ff * (s1 - s0);
    }

private:
    std::vector<float> data, sinTab;

    float sn (int k, int n) const { return sinTab[(size_t) ((k * n) & (N - 1))]; }
    float cs (int k, int n) const { return sinTab[(size_t) ((k * n + N / 4) & (N - 1))]; }

    void build (int bank, int frame, const std::vector<float>& a, const std::vector<float>& b)
    {
        std::vector<float> acc ((size_t) N, 0.0f);
        int done = 0;
        std::vector<std::vector<float>> mips ((size_t) numMips);
        for (int m = numMips - 1; m >= 0; --m)
        {
            const int H = maxH >> m;
            for (int k = done + 1; k <= H; ++k)
                if (a[(size_t) k] != 0.0f || b[(size_t) k] != 0.0f)
                    for (int n = 0; n < N; ++n)
                        acc[(size_t) n] += a[(size_t) k] * cs (k, n) + b[(size_t) k] * sn (k, n);
            done = H;
            mips[(size_t) m] = acc;
        }
        float peak = 1.0e-6f;
        for (auto v : mips[0]) peak = std::max (peak, std::abs (v));
        const float norm = 0.95f / peak;
        for (int m = 0; m < numMips; ++m)
        {
            float* dst = const_cast<float*> (table (bank, frame, m));
            for (int n = 0; n < N; ++n) dst[n] = mips[(size_t) m][(size_t) n] * norm;
            dst[N] = dst[0];
        }
    }

    // ------------------------------------------------------------------ spectra
    static float gauss (float x, float mu, float w) { const float d = (x - mu) / w; return std::exp (-0.5f * d * d); }

    void spectrum (int bank, float t, std::vector<float>& a, std::vector<float>& b)
    {
        switch (bank)
        {
            case 0: classic (t, a, b); break;
            case 1: vocal (t, b); break;
            case 2: organ (t, b); break;
            case 3: epTine (t, b); break;
            case 4: digitalSync (t, a, b); break;
            default: softPad (t, a, b); break;
        }
    }

    // sine → triangle → saw → square → pulse → thin pulse
    static void keyShape (int s, std::vector<float>& a, std::vector<float>& b)
    {
        const float pi = juce::MathConstants<float>::pi;
        for (int k = 1; k <= maxH; ++k)
        {
            float ak = 0, bk = 0;
            switch (s)
            {
                case 0: bk = k == 1 ? 1.0f : 0.0f; break;
                case 1: if (k & 1) bk = (8.0f / (pi * pi)) * (((k - 1) / 2) % 2 ? -1.0f : 1.0f) / (float) (k * k); break;
                case 2: bk = (2.0f / pi) / (float) k; break;
                case 3: if (k & 1) bk = (4.0f / pi) / (float) k; break;
                default:
                {
                    const float d = s == 4 ? 0.25f : 0.12f;
                    ak = std::sin (2 * pi * k * d) / (pi * k);
                    bk = (1.0f - std::cos (2 * pi * k * d)) / (pi * k);
                }
            }
            a[(size_t) k] = ak; b[(size_t) k] = bk;
        }
    }

    static void classic (float t, std::vector<float>& a, std::vector<float>& b)
    {
        constexpr int K = 6;
        const float kp = t * (K - 1);
        const int k0 = std::min ((int) kp, K - 2);
        const float kf = kp - (float) k0;
        std::vector<float> a0 (maxH + 1), b0 (maxH + 1), a1 (maxH + 1), b1 (maxH + 1);
        keyShape (k0, a0, b0); keyShape (k0 + 1, a1, b1);
        for (int k = 1; k <= maxH; ++k)
        {
            a[(size_t) k] = a0[(size_t) k] + kf * (a1[(size_t) k] - a0[(size_t) k]);
            b[(size_t) k] = b0[(size_t) k] + kf * (b1[(size_t) k] - b0[(size_t) k]);
        }
    }

    // vowels A → E → I → O → U → A (formants placed for a ~130 Hz voice)
    static void vocal (float t, std::vector<float>& b)
    {
        const float F[6][3] { { 800, 1150, 2900 }, { 450, 1900, 2600 }, { 300, 2300, 3000 },
                              { 500, 900, 2500 }, { 330, 800, 2400 }, { 800, 1150, 2900 } };
        const float vp = t * 5.0f;
        const int v0 = std::min ((int) vp, 4);
        const float vf = vp - (float) v0;
        float f[3];
        for (int i = 0; i < 3; ++i) f[i] = F[v0][i] + vf * (F[v0 + 1][i] - F[v0][i]);
        for (int k = 1; k <= 64; ++k)
        {
            const float hz = 130.0f * k;
            const float env = 0.15f + gauss (hz, f[0], 110) + 0.7f * gauss (hz, f[1], 140) + 0.35f * gauss (hz, f[2], 180);
            b[(size_t) k] = env / std::pow ((float) k, 0.7f);
        }
    }

    // tonewheel drawbar registrations, mellow → full
    static void organ (float t, std::vector<float>& b)
    {
        //            8'   4'  2 2/3' 2'  1 3/5' 1 1/3' 1'
        const int harm[] { 1, 2, 3, 4, 5, 6, 8 };
        const float reg[8][7] { { 1, 0, 0, 0, 0, 0, 0 }, { 1, .5f, 0, 0, 0, 0, 0 }, { 1, .8f, .6f, 0, 0, 0, 0 },
                                { 1, .8f, .8f, .5f, 0, 0, 0 }, { 1, 1, .8f, .8f, 0, .4f, .3f }, { 1, 1, 1, .8f, .3f, .6f, .6f },
                                { 1, .6f, .9f, .9f, .5f, .8f, .9f }, { 1, 1, 1, 1, .7f, 1, 1 } };
        const float fp = t * 7.0f;
        const int r0 = std::min ((int) fp, 6);
        const float rf = fp - (float) r0;
        for (int i = 0; i < 7; ++i)
            b[(size_t) harm[i]] += reg[r0][i] + rf * (reg[r0 + 1][i] - reg[r0][i]);
    }

    // electric-piano style: warm body, tine harmonics rise with position
    static void epTine (float t, std::vector<float>& b)
    {
        b[1] = 1.0f; b[2] = 0.32f + 0.2f * t; b[3] = 0.12f; b[4] = 0.08f + 0.15f * t;
        const int tine[] { 5, 6, 7, 9, 11, 14, 17, 21 };
        for (int i = 0; i < 8; ++i)
            b[(size_t) tine[i]] = t * t * 0.35f / (1.0f + i * 0.6f);
    }

    // hard-sync saw sweep, computed in the time domain then analysed
    void digitalSync (float t, std::vector<float>& a, std::vector<float>& b)
    {
        const float ratio = 1.0f + t * 7.0f;
        std::vector<float> x ((size_t) N);
        for (int n = 0; n < N; ++n)
        {
            const float p = (float) n / N * ratio;
            x[(size_t) n] = 2.0f * (p - std::floor (p)) - 1.0f;
        }
        analyse (x, a, b, 256);
    }

    // soft pad: steep → gentle rolloff, random phases for width
    static void softPad (float t, std::vector<float>& a, std::vector<float>& b)
    {
        juce::Random rnd (1234);
        const float p = 2.6f - 1.4f * t;
        for (int k = 1; k <= maxH; ++k)
        {
            const float amp = (k & 1 ? 1.0f : 0.55f + 0.45f * t) / std::pow ((float) k, p);
            const float ph = rnd.nextFloat() * juce::MathConstants<float>::twoPi * (k > 1 ? 1.0f : 0.0f);
            a[(size_t) k] = amp * std::sin (ph);
            b[(size_t) k] = amp * std::cos (ph);
        }
    }

    void analyse (const std::vector<float>& x, std::vector<float>& a, std::vector<float>& b, int H)
    {
        for (int k = 1; k <= H; ++k)
        {
            double sa = 0, sb = 0;
            for (int n = 0; n < N; ++n) { sa += x[(size_t) n] * cs (k, n); sb += x[(size_t) n] * sn (k, n); }
            a[(size_t) k] = (float) (2.0 * sa / N);
            b[(size_t) k] = (float) (2.0 * sb / N);
        }
    }
};
