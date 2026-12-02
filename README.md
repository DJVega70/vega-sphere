# Vega Productions Sphere

![Vega Productions Sphere](docs/screenshot.png)

A two-layer hybrid synth in the Vega Productions suite look, inspired by the big "do-everything" soft synths — built for Soulful House keys, pads, bass and leads.

## Features (v1)
- **2 layers (A / B)**, each with its own source:
  - **Analog** – saw, square (with pulse width), triangle, sine, noise (anti-aliased)
  - **Wavetable** – 6 band-limited morphing banks: Classic, Vocal, Organ, EP Tine, Digital Sync, Soft Pad
  - **Sample** – drag in any WAV/AIFF/FLAC/MP3 (loop, start point, root note)
- Up to **7-voice unison** per layer (detune + stereo spread)
- **Multimode filter** per layer: LP24, LP12, Band, HP, Notch – with drive, key tracking and its own envelope
- Amp envelope, filter envelope, velocity, glide, pitch-bend range
- **Modulation:** 2 LFOs (5 shapes, retrigger), mod envelope, **6-slot mod matrix**
  (sources: LFOs, Mod Env, Velocity, Mod Wheel, Aftertouch, Orb X/Y, Key Track, Random)
- **The Orb** – XY morph pad. Route Orb X / Orb Y anywhere in the matrix and drag it (double-click to re-centre)
- **FX rack:** Drive → Chorus → tempo-synced Delay (ping-pong) → Reverb → EQ
- **52 factory patches** (Keys, Organ, Pads, Bass, Leads, Plucks, Strings & Brass, Vocal & Textures, Arps & FX) plus your own presets
- Clickable on-screen keyboard, output scope, 75–150% zoom

## Install (Windows / FL Studio)
1. Open the latest **Release** on this repo and download `VegaSphere-Windows-Installer.exe`.
2. Run it (it installs to `C:\Program Files\Common Files\VST3\`).
3. FL Studio → **Options → Manage plugins → Find more plugins**.
4. Channel rack **+** → *Vega Productions Sphere*.

Your presets are saved to `Documents\Vega Productions\Sphere Presets` (`.vsph` files).

## Build locally
```
cmake -B build -A x64 -DVEGA_TESTS=ON
cmake --build build --config Release --target VegaSphere_VST3 VegaOfflineTest
build\VegaOfflineTest_artefacts\Release\VegaOfflineTest.exe
```
