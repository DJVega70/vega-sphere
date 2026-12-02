#pragma once
#include <juce_core/juce_core.h>

// =====================================================================
//  Factory patches — original Vega Productions sounds.
//  Each patch starts from the default (init) state and overrides
//  the listed parameters. Choice values are indices into Choices::*.
//
//  Cheat sheet
//   src: 0 Analog 1 Wavetable 2 Sample     wave: 0 Saw 1 Square 2 Tri 3 Sine 4 Noise
//   bank: 0 Classic 1 Vocal 2 Organ 3 EP Tine 4 Digital Sync 5 Soft Pad
//   ftype: 0 LP24 1 LP12 2 Band 3 HP 4 Notch 5 Off
//   mod src: 1 LFO1 2 LFO2 3 ModEnv 4 Vel 5 ModWheel 6 AT 7 OrbX 8 OrbY 9 Key 10 Random
//   mod dst: 1 Pitch 2 A Pitch 3 B Pitch 4 Cutoff 5 A Cut 6 B Cut 7 Reso 8 WT 9 A WT 10 B WT
//            11 Level 12 Layer Mix 13 Pan 14 Detune 15 PW 16 LFO1 Rate 17 LFO2 Rate
//   dly_div: 0 1/16 1 1/8 2 1/8D 3 1/4 4 1/4D 5 1/2
// =====================================================================
struct FactoryPreset { const char* name; const char* category; const char* settings; };

inline const FactoryPreset factoryPresets[] =
{
    { "Init Sphere", "Init", "" },

    // ------------------------------------------------------------------ Keys
    { "Deep Tine EP", "Keys",
      "a_src=1 a_bank=3 a_pos=0.35 a_ftype=1 a_cut=3500 a_fenv=0.3 a_fd=0.8 a_fs=0.2 a_aa=0.002 a_ad=2.5 a_as=0.35 a_ar=0.6 a_vel=0.8 "
      "src2=4 dst2=9 amt2=0.5 b_on=1 b_wave=3 b_level=0.35 b_ad=1.2 b_as=0.2 b_ar=0.5 b_ftype=5 "
      "cho_on=1 cho_mix=0.35 cho_rate=0.8 rev_on=1 rev_mix=0.18" },
    { "Sunday Suitcase", "Keys",
      "a_src=1 a_bank=3 a_pos=0.5 a_ftype=1 a_cut=4200 a_aa=0.002 a_ad=3 a_as=0.3 a_ar=0.5 a_vel=0.85 "
      "src2=4 dst2=9 amt2=0.45 src3=1 dst3=13 amt3=0.55 l1rate=4.8 l1shape=0 "
      "b_on=1 b_wave=3 b_oct=1 b_level=0.15 b_ad=0.4 b_as=0 b_ar=0.3 b_ftype=5 rev_on=1 rev_mix=0.2 vol=-9" },
    { "Velvet Wurli", "Keys",
      "a_src=1 a_bank=3 a_pos=0.7 a_drive=0.35 a_ftype=1 a_cut=2600 a_res=0.2 a_aa=0.002 a_ad=1.8 a_as=0.4 a_ar=0.35 a_vel=0.75 "
      "b_on=1 b_wave=1 b_pw=0.3 b_level=0.2 b_cut=1800 b_ad=0.6 b_as=0.1 b_ar=0.3 "
      "src3=1 dst3=11 amt3=0.25 l1rate=5.5 cho_on=1 cho_mix=0.25 rev_on=1 rev_mix=0.15" },
    { "Glass Keys", "Keys",
      "a_src=1 a_bank=0 a_pos=0.2 a_ftype=1 a_cut=6000 a_aa=0.002 a_ad=1.6 a_as=0.25 a_ar=0.9 a_vel=0.7 "
      "b_on=1 b_wave=3 b_oct=1 b_level=0.4 b_ad=0.9 b_as=0.1 b_ar=0.9 b_ftype=5 "
      "rev_on=1 rev_size=0.75 rev_mix=0.3 dly_on=1 dly_div=2 dly_mix=0.12 vol=-7.5" },
    { "Late Night Clav", "Keys",
      "a_wave=1 a_pw=0.18 a_ftype=2 a_cut=1400 a_res=0.35 a_fenv=0.4 a_fd=0.18 a_fs=0 a_aa=0.001 a_ad=0.45 a_as=0.25 a_ar=0.12 a_vel=0.9 "
      "a_key=0.6 drv_on=1 drv_amt=0.25 cho_on=1 cho_mix=0.2 vol=0" },
    { "Soft Chord Stab", "Keys",
      "a_uni=3 a_det=0.2 a_cut=900 a_res=0.2 a_fenv=0.45 a_fd=0.35 a_fs=0.1 a_aa=0.002 a_ad=0.5 a_as=0.0 a_ar=0.3 a_vel=0.7 "
      "b_on=1 b_wave=1 b_pw=0.5 b_oct=-1 b_level=0.35 b_cut=700 b_fenv=0.3 b_fd=0.3 b_fs=0 b_ad=0.5 b_as=0 b_ar=0.3 "
      "rev_on=1 rev_mix=0.22 dly_on=1 dly_div=2 dly_mix=0.15" },
    { "Rhodes in the Rain", "Keys",
      "a_src=1 a_bank=3 a_pos=0.25 a_ftype=1 a_cut=2800 a_aa=0.002 a_ad=3.5 a_as=0.3 a_ar=1.2 a_vel=0.8 "
      "src2=4 dst2=9 amt2=0.55 cho_on=1 cho_mix=0.4 cho_rate=0.5 dly_on=1 dly_div=4 dly_fb=0.45 dly_mix=0.18 "
      "rev_on=1 rev_size=0.8 rev_mix=0.3 eq_high=-2" },

    // ------------------------------------------------------------------ Organ
    { "Basement Tonewheel", "Organ",
      "a_src=1 a_bank=2 a_pos=0.55 a_ftype=5 a_aa=0.003 a_ad=0.1 a_as=1 a_ar=0.08 a_vel=0 "
      "src3=1 dst3=1 amt3=0.004 l1rate=6.2 cho_on=1 cho_rate=1.2 cho_depth=0.5 cho_mix=0.45 drv_on=1 drv_amt=0.2 vol=-1" },
    { "Rhythm Organ Stab", "Organ",
      "a_src=1 a_bank=2 a_pos=0.82 a_ftype=1 a_cut=6000 a_aa=0.001 a_ad=0.35 a_as=0.0 a_ar=0.2 a_vel=0.4 "
      "b_on=1 b_wave=1 b_level=0.2 b_ad=0.25 b_as=0 b_ar=0.15 b_cut=2500 rev_on=1 rev_mix=0.25 dly_on=1 dly_div=2 dly_mix=0.12" },
    { "Jazz Club Drawbars", "Organ",
      "a_src=1 a_bank=2 a_pos=0.28 a_ftype=5 a_aa=0.003 a_ad=0.1 a_as=1 a_ar=0.06 a_vel=0 "
      "cho_on=1 cho_rate=0.7 cho_depth=0.35 cho_mix=0.35 rev_on=1 rev_mix=0.12" },
    { "Cathedral Stops", "Organ",
      "a_src=1 a_bank=2 a_pos=1 a_ftype=5 a_aa=0.04 a_ad=0.1 a_as=1 a_ar=1.5 a_vel=0 "
      "b_on=1 b_src=1 b_bank=2 b_pos=0.6 b_oct=-1 b_level=0.5 b_ftype=5 b_aa=0.04 b_as=1 b_ar=1.5 b_vel=0 "
      "rev_on=1 rev_size=0.95 rev_damp=0.3 rev_mix=0.45 vol=-16" },
    { "Garage Organ Bass", "Organ",
      "a_src=1 a_bank=2 a_pos=0.3 a_oct=-1 a_ftype=1 a_cut=1500 a_aa=0.001 a_ad=0.3 a_as=0.5 a_ar=0.08 a_vel=0.5 vol=-2" },

    // ------------------------------------------------------------------ Pads
    { "Warm Analog Pad", "Pads",
      "a_uni=5 a_det=0.35 a_cut=1800 a_res=0.15 a_fenv=0.2 a_fa=1.5 a_fd=2 a_aa=1.2 a_ad=1 a_as=0.9 a_ar=2.5 a_vel=0.3 "
      "b_on=1 b_wave=1 b_oct=-1 b_level=0.4 b_cut=1200 b_aa=1.2 b_as=0.9 b_ar=2.5 "
      "cho_on=1 cho_mix=0.35 rev_on=1 rev_size=0.8 rev_mix=0.35 vol=-9.5" },
    { "Sphere Halo", "Pads",
      "a_src=1 a_bank=5 a_pos=0.3 a_uni=3 a_det=0.2 a_cut=5000 a_aa=1.5 a_ad=2 a_as=0.85 a_ar=3.5 a_vel=0.2 "
      "src2=2 dst2=9 amt2=0.35 l2rate=0.12 "
      "b_on=1 b_src=1 b_bank=1 b_pos=0.1 b_oct=1 b_level=0.3 b_cut=4000 b_aa=2.5 b_as=0.8 b_ar=4 "
      "rev_on=1 rev_size=0.95 rev_mix=0.45 dly_on=1 dly_div=4 dly_fb=0.5 dly_mix=0.15 vol=-11" },
    { "Choir of Strangers", "Pads",
      "a_src=1 a_bank=1 a_pos=0.2 a_uni=5 a_det=0.18 a_spread=0.9 a_cut=4500 a_aa=0.9 a_ad=1 a_as=0.9 a_ar=2.5 a_vel=0.3 "
      "src2=2 dst2=9 amt2=0.4 l2rate=0.18 rev_on=1 rev_size=0.85 rev_mix=0.4 cho_on=1 cho_mix=0.3 vol=-3" },
    { "Midnight String Pad", "Pads",
      "a_uni=7 a_det=0.28 a_cut=2400 a_res=0.05 a_aa=0.8 a_ad=1 a_as=0.9 a_ar=1.8 a_vel=0.4 "
      "src2=1 dst2=1 amt2=0.004 l1rate=5 cho_on=1 cho_mix=0.45 rev_on=1 rev_size=0.75 rev_mix=0.3 eq_low=-2" },
    { "Soulful Wash", "Pads",
      "a_src=1 a_bank=5 a_pos=0.55 a_uni=4 a_det=0.25 a_cut=3500 a_aa=1 a_as=0.9 a_ar=3 "
      "b_on=1 b_src=1 b_bank=0 b_pos=0.35 b_uni=3 b_level=0.4 b_cut=2000 b_aa=1.4 b_as=0.9 b_ar=3 "
      "dly_on=1 dly_div=4 dly_fb=0.45 dly_mix=0.2 rev_on=1 rev_size=0.85 rev_mix=0.35 vol=-8" },
    { "Dawn Breathing Pad", "Pads",
      "a_src=1 a_bank=5 a_pos=0.2 a_uni=3 a_cut=2500 a_aa=1.8 a_as=0.85 a_ar=3 "
      "b_on=1 b_wave=4 b_level=0.18 b_ftype=2 b_cut=1800 b_res=0.6 b_aa=2.5 b_as=0.8 b_ar=3 "
      "src2=2 dst2=6 amt2=0.35 l2rate=0.15 src3=2 dst3=4 amt3=0.15 rev_on=1 rev_size=0.9 rev_mix=0.4 vol=-9" },
    { "Lush Detune Pad", "Pads",
      "a_uni=7 a_det=0.5 a_spread=1 a_cut=3200 a_res=0.1 a_aa=0.6 a_as=0.9 a_ar=2.2 "
      "b_on=1 b_uni=5 b_det=0.4 b_oct=1 b_level=0.3 b_cut=2600 b_aa=0.9 b_as=0.9 b_ar=2.2 "
      "cho_on=1 cho_mix=0.3 rev_on=1 rev_mix=0.3" },
    { "Orb Morph Pad", "Pads",
      "a_src=1 a_bank=0 a_pos=0.4 a_uni=3 a_cut=4000 a_aa=0.8 a_as=0.9 a_ar=2.5 "
      "b_on=1 b_src=1 b_bank=1 b_pos=0.4 b_uni=3 b_level=0.7 b_cut=4000 b_aa=0.8 b_as=0.9 b_ar=2.5 "
      "src5=7 dst5=9 amt5=0.6 src6=8 dst6=10 amt6=0.6 src2=7 dst2=12 amt2=0.5 "
      "rev_on=1 rev_size=0.8 rev_mix=0.35 vol=-9" },
    { "Velvet Rope Pad", "Pads",
      "a_uni=5 a_det=0.3 a_cut=650 a_res=0.45 a_fenv=0.25 a_fa=2 a_fd=3 a_fs=0.3 a_aa=0.9 a_as=0.9 a_ar=2.5 "
      "src2=2 dst2=4 amt2=0.12 l2rate=0.2 cho_on=1 cho_mix=0.3 rev_on=1 rev_mix=0.3" },
    { "Afterglow", "Pads",
      "a_src=1 a_bank=4 a_pos=0.1 a_uni=3 a_cut=2200 a_res=0.2 a_aa=1.2 a_as=0.9 a_ar=3 "
      "src2=2 dst2=9 amt2=0.3 l2rate=0.08 b_on=1 b_src=1 b_bank=5 b_pos=0.7 b_level=0.5 b_aa=1.6 b_as=0.9 b_ar=3 "
      "dly_on=1 dly_div=4 dly_mix=0.18 rev_on=1 rev_size=0.9 rev_mix=0.4 vol=-9.5" },

    // ------------------------------------------------------------------ Bass
    { "Deep Sub Bass", "Bass",
      "a_wave=3 a_oct=-1 a_ftype=5 a_aa=0.003 a_ad=0.5 a_as=0.9 a_ar=0.12 a_vel=0.3 src5=0 src6=0 "
      "b_on=1 b_wave=2 b_oct=-1 b_level=0.15 b_ftype=1 b_cut=400 b_aa=0.003 b_as=0.9 b_ar=0.12 vol=-3" },
    { "Chicago Pluck Bass", "Bass",
      "a_oct=-1 a_cut=300 a_res=0.45 a_fenv=0.55 a_fd=0.25 a_fs=0 a_key=0.2 a_aa=0.001 a_ad=0.5 a_as=0.6 a_ar=0.1 a_vel=0.6 "
      "drv_on=1 drv_amt=0.2 vol=-1" },
    { "Rubber Bass", "Bass",
      "a_wave=1 a_pw=0.3 a_oct=-1 a_cut=450 a_res=0.3 a_fenv=0.4 a_fd=0.2 a_fs=0.1 a_aa=0.001 a_ad=0.4 a_as=0.7 a_ar=0.1 "
      "b_on=1 b_wave=3 b_oct=-2 b_level=0.6 b_ftype=5 b_aa=0.001 b_as=1 b_ar=0.1 src6=0 vol=-10" },
    { "Round Analog Bass", "Bass",
      "a_oct=-1 a_cut=600 a_res=0.2 a_fenv=0.3 a_fd=0.35 a_fs=0.2 a_drive=0.3 a_aa=0.002 a_as=0.85 a_ar=0.12 "
      "b_on=1 b_wave=1 b_oct=-1 b_fine=-6 b_level=0.5 b_cut=500 b_fenv=0.25 b_fd=0.35 b_fs=0.2 b_ar=0.12 glide=0.05 src6=0 vol=-3" },
    { "Fretless Night", "Bass",
      "a_wave=3 a_oct=-1 a_ftype=5 a_aa=0.01 a_ad=1.2 a_as=0.6 a_ar=0.25 "
      "b_on=1 b_wave=2 b_oct=-1 b_level=0.5 b_ftype=1 b_cut=700 b_fenv=0.25 b_fd=0.3 b_fs=0.1 b_aa=0.01 b_ad=1.2 b_as=0.6 b_ar=0.25 "
      "src2=3 dst2=1 amt2=-0.02 ma=0.001 md=0.08 glide=0.08 src6=0 vol=-3" },
    { "Sync Growl Bass", "Bass",
      "a_src=1 a_bank=4 a_pos=0.4 a_oct=-1 a_cut=1200 a_res=0.3 a_aa=0.002 a_as=0.9 a_ar=0.1 "
      "src2=1 dst2=9 amt2=0.3 l1rate=3 l1retrig=1 b_on=1 b_wave=3 b_oct=-2 b_level=0.5 b_ftype=5 b_as=1 b_ar=0.1 src6=0 "
      "drv_on=1 drv_amt=0.35 vol=0" },

    // ------------------------------------------------------------------ Leads
    { "Smooth Saw Lead", "Leads",
      "a_uni=3 a_det=0.15 a_cut=4500 a_res=0.15 a_aa=0.01 a_as=0.9 a_ar=0.3 glide=0.06 "
      "src2=1 dst2=1 amt2=0.006 l1rate=5.5 dly_on=1 dly_div=2 dly_mix=0.2 rev_on=1 rev_mix=0.2 vol=-8" },
    { "Whistle Sine Lead", "Leads",
      "a_wave=3 a_oct=1 a_ftype=5 a_aa=0.04 a_as=1 a_ar=0.35 b_on=1 b_wave=2 b_oct=1 b_level=0.2 b_ftype=5 b_aa=0.04 b_ar=0.35 "
      "glide=0.1 src2=1 dst2=1 amt2=0.008 l1rate=5.2 src6=0 dly_on=1 dly_div=4 dly_mix=0.25 rev_on=1 rev_mix=0.25 vol=-10" },
    { "Soul Synth Lead", "Leads",
      "a_wave=1 a_pw=0.4 a_cut=2800 a_res=0.25 a_fenv=0.2 a_fd=0.5 a_aa=0.005 a_as=0.9 a_ar=0.25 "
      "b_on=1 b_fine=7 b_level=0.5 b_cut=2500 b_ar=0.25 src2=1 dst2=15 amt2=0.2 l1rate=0.7 glide=0.04 src6=0 "
      "cho_on=1 cho_mix=0.2 dly_on=1 dly_div=2 dly_mix=0.15" },
    { "Vox Lead", "Leads",
      "a_src=1 a_bank=1 a_pos=0.1 a_uni=2 a_det=0.1 a_cut=5000 a_aa=0.02 a_as=0.9 a_ar=0.3 "
      "src2=3 dst2=9 amt2=0.5 ma=0.05 md=0.6 ms=0.2 src3=6 dst3=9 amt3=0.4 src4=1 dst4=1 amt4=0.006 l1rate=5 "
      "glide=0.05 rev_on=1 rev_mix=0.2" },
    { "Digital Sync Lead", "Leads",
      "a_src=1 a_bank=4 a_pos=0.1 a_uni=2 a_cut=7000 a_aa=0.003 a_as=0.9 a_ar=0.2 "
      "src2=3 dst2=9 amt2=0.7 ma=0.001 md=0.5 ms=0.2 src6=0 dly_on=1 dly_div=1 dly_mix=0.18 drv_on=1 drv_amt=0.2 vol=-1" },

    // ------------------------------------------------------------------ Plucks
    { "Garage Pluck", "Plucks",
      "a_uni=3 a_det=0.18 a_cut=600 a_res=0.25 a_fenv=0.6 a_fd=0.2 a_fs=0 a_aa=0.001 a_ad=0.35 a_as=0 a_ar=0.25 a_vel=0.7 "
      "dly_on=1 dly_div=2 dly_fb=0.4 dly_mix=0.22 rev_on=1 rev_mix=0.2" },
    { "Marimba Night", "Plucks",
      "a_wave=3 a_ftype=5 a_aa=0.001 a_ad=0.45 a_as=0 a_ar=0.3 a_vel=0.8 "
      "b_on=1 b_wave=3 b_oct=2 b_level=0.25 b_ftype=5 b_aa=0.001 b_ad=0.08 b_as=0 b_ar=0.08 src6=0 rev_on=1 rev_mix=0.2" },
    { "Kalimba Dust", "Plucks",
      "a_src=1 a_bank=3 a_pos=0.9 a_ftype=1 a_cut=5000 a_aa=0.001 a_ad=0.7 a_as=0 a_ar=0.5 a_vel=0.8 "
      "dly_on=1 dly_div=4 dly_fb=0.3 dly_mix=0.15 rev_on=1 rev_size=0.7 rev_mix=0.28" },
    { "Bell Tower", "Plucks",
      "a_src=1 a_bank=3 a_pos=1 a_ftype=5 a_aa=0.001 a_ad=3 a_as=0 a_ar=2.5 a_vel=0.6 "
      "b_on=1 b_wave=3 b_oct=1 b_semi=7 b_level=0.3 b_ftype=5 b_aa=0.001 b_ad=1.5 b_as=0 b_ar=1.5 src6=0 "
      "rev_on=1 rev_size=0.9 rev_mix=0.4" },
    { "Glass Pluck Delay", "Plucks",
      "a_src=1 a_bank=0 a_pos=0.15 a_ftype=1 a_cut=3000 a_fenv=0.35 a_fd=0.15 a_fs=0 a_aa=0.001 a_ad=0.5 a_as=0 a_ar=0.4 "
      "dly_on=1 dly_div=2 dly_fb=0.55 dly_mix=0.3 rev_on=1 rev_mix=0.25" },

    // ------------------------------------------------------------------ Strings & Brass
    { "Disco Strings", "Strings & Brass",
      "a_uni=5 a_det=0.3 a_cut=5000 a_res=0 a_aa=0.25 a_as=0.9 a_ar=0.8 "
      "b_on=1 b_uni=3 b_oct=1 b_level=0.4 b_cut=6000 b_aa=0.3 b_as=0.9 b_ar=0.8 src6=0 cho_on=1 cho_mix=0.4 rev_on=1 rev_mix=0.25" },
    { "Philly Strings", "Strings & Brass",
      "a_uni=7 a_det=0.25 a_cut=3800 a_aa=0.4 a_as=0.9 a_ar=1 src2=1 dst2=1 amt2=0.004 l1rate=5.5 "
      "b_on=1 b_uni=5 b_oct=-1 b_level=0.35 b_cut=2500 b_aa=0.5 b_as=0.9 b_ar=1 src6=0 cho_on=1 cho_mix=0.35 "
      "rev_on=1 rev_size=0.8 rev_mix=0.3" },
    { "Soul Brass Stab", "Strings & Brass",
      "a_uni=3 a_det=0.12 a_cut=900 a_res=0.1 a_fenv=0.45 a_fa=0.04 a_fd=0.3 a_fs=0.3 a_aa=0.02 a_ad=0.4 a_as=0.7 a_ar=0.2 a_vel=0.7 "
      "b_on=1 b_wave=1 b_level=0.35 b_cut=800 b_fenv=0.4 b_fa=0.04 b_fd=0.3 b_fs=0.3 b_aa=0.02 b_ar=0.2 src6=0 "
      "src2=4 dst2=4 amt2=0.25 rev_on=1 rev_mix=0.18" },
    { "Muted Horns", "Strings & Brass",
      "a_uni=2 a_det=0.1 a_cut=650 a_res=0.05 a_fenv=0.3 a_fa=0.08 a_fd=0.5 a_fs=0.4 a_aa=0.04 a_as=0.8 a_ar=0.3 "
      "b_on=1 b_wave=2 b_level=0.4 b_cut=900 b_aa=0.04 b_ar=0.3 src6=0 rev_on=1 rev_mix=0.2" },

    // ------------------------------------------------------------------ Vocal & Textures
    { "Ahh Vox Pad", "Vocal & Textures",
      "a_src=1 a_bank=1 a_pos=0 a_uni=5 a_det=0.15 a_cut=5000 a_aa=0.7 a_as=0.9 a_ar=2 "
      "src2=2 dst2=9 amt2=0.12 l2rate=0.3 rev_on=1 rev_size=0.85 rev_mix=0.35" },
    { "Ooh Choir", "Vocal & Textures",
      "a_src=1 a_bank=1 a_pos=0.85 a_uni=5 a_det=0.15 a_cut=3500 a_aa=0.8 a_as=0.9 a_ar=2.2 "
      "b_on=1 b_src=1 b_bank=1 b_pos=0.65 b_oct=-1 b_level=0.4 b_uni=3 b_aa=1 b_as=0.9 b_ar=2.2 "
      "rev_on=1 rev_size=0.9 rev_mix=0.4" },
    { "Vowel Sweep", "Vocal & Textures",
      "a_src=1 a_bank=1 a_pos=0.5 a_uni=3 a_cut=6000 a_aa=0.05 a_as=0.9 a_ar=0.6 "
      "src5=7 dst5=9 amt5=0.5 src2=1 dst2=9 amt2=0.25 l1rate=0.5 dly_on=1 dly_div=2 dly_mix=0.2 rev_on=1 rev_mix=0.25" },
    { "Ocean Air", "Vocal & Textures",
      "a_wave=4 a_ftype=2 a_cut=1200 a_res=0.55 a_aa=2 a_as=0.9 a_ar=3 a_level=0.5 "
      "src2=2 dst2=5 amt2=0.4 l2rate=0.07 b_on=1 b_src=1 b_bank=5 b_pos=0.1 b_level=0.5 b_aa=2.5 b_as=0.9 b_ar=3.5 "
      "rev_on=1 rev_size=1 rev_mix=0.5 vol=-10" },
    { "Tape Dream", "Vocal & Textures",
      "a_src=1 a_bank=5 a_pos=0.45 a_uni=3 a_cut=3000 a_aa=0.5 a_as=0.9 a_ar=2 "
      "src2=2 dst2=1 amt2=0.008 l2rate=0.6 src3=10 dst3=1 amt3=0.003 drv_on=1 drv_amt=0.3 "
      "cho_on=1 cho_mix=0.3 rev_on=1 rev_mix=0.3 eq_high=-4" },

    // ------------------------------------------------------------------ Arps & FX
    { "Ping Pong Stab", "Arps & FX",
      "a_wave=1 a_pw=0.35 a_cut=1500 a_res=0.3 a_fenv=0.4 a_fd=0.15 a_fs=0 a_aa=0.001 a_ad=0.25 a_as=0 a_ar=0.2 "
      "dly_on=1 dly_div=1 dly_fb=0.5 dly_mix=0.35 dly_ping=1 rev_on=1 rev_mix=0.2" },
    { "Riser Sweep", "Arps & FX",
      "a_wave=4 a_ftype=2 a_cut=200 a_res=0.5 a_aa=4 a_as=1 a_ar=1.5 src2=3 dst2=4 amt2=1 ma=6 md=1 ms=1 "
      "b_on=1 b_uni=5 b_det=0.6 b_level=0.4 b_cut=300 b_aa=4 b_as=1 b_ar=1.5 src3=3 dst3=6 amt3=0.9 "
      "rev_on=1 rev_size=1 rev_mix=0.45 vol=-2" },
    { "Random Sparkle", "Arps & FX",
      "a_src=1 a_bank=3 a_pos=1 a_oct=1 a_ftype=1 a_cut=7000 a_aa=0.001 a_ad=0.3 a_as=0 a_ar=0.3 "
      "src2=10 dst2=13 amt2=0.8 src3=10 dst3=9 amt3=0.3 dly_on=1 dly_div=0 dly_fb=0.5 dly_mix=0.3 rev_on=1 rev_mix=0.35" },
    { "Filter Gate Chords", "Arps & FX",
      "a_uni=3 a_det=0.2 a_cut=1200 a_res=0.3 a_aa=0.005 a_as=0.9 a_ar=0.3 "
      "src2=1 dst2=4 amt2=0.5 l1shape=3 l1rate=4 l1retrig=1 b_on=1 b_wave=1 b_oct=-1 b_level=0.3 b_cut=1000 src6=0 "
      "rev_on=1 rev_mix=0.2 vol=-8" },
};

inline constexpr int numFactoryPresets = (int) (sizeof (factoryPresets) / sizeof (factoryPresets[0]));
