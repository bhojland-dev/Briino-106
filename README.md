# Briino-106

![Briino-106](docs/briino-106.jpg)

Briino-106 is a six-voice analog-style polysynth for the Mac (Audio Unit, VST3 and a standalone
app), modelled on the famous 1984 programmable polysynth: one oscillator per voice with saw,
pulse/PWM, sub-oscillator and noise, a high-pass filter, a resonant 24 dB low-pass filter, VCA,
one envelope, an LFO with delay and the stereo chorus, 128 patches, and a photo-style panel seen
from above. It is the sibling of [Briiz](https://github.com/bhojland-dev/briiz-download) and
[Friiz7](https://github.com/bhojland-dev/friiz7-download).

**Download page:** https://github.com/bhojland-dev/briino-106-download (its content lives in
[`download-page/`](download-page) here and is copied there by CI). How to play it is described there.

## Building

Mac only (CI: `.github/workflows/build.yml` builds a universal AU, VST3 and app, runs the sound
tests and auval, and makes `Briino-106-Installer.pkg`).

```
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

- `Source/JunoEngine.h`: the sound engine. `Source/Presets.cpp`: the 128 factory patches
  (after changing them, run `python3 tools/balance.py <BriinoRenderTest>` to even out their levels).
- `Tests/RenderTest.cpp`: plays every patch and checks it; writes the demo.
- `tools/ui/panel.py` + `render-assets.js`: draws the panel, its moving parts and
  `Source/PanelGeometry.h` (`python3 tools/ui/panel.py && node tools/ui/render-assets.js`).
  `tools/icon`: the app icon.

## The 128 patches

**Group A**

| Bank | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 |
|---|---|---|---|---|---|---|---|---|
| 1 | Brass Section | Stab Brass | Poly Horns | Fanfare | Soft Brass Pad | Swell Brass | Big Unison Brass | Brass Low 16 |
| 2 | Classic Strings | String Machine | Slow Strings | Bright Strings | Octave Strings | Chamber Ensemble | Low Strings | Pizzicato |
| 3 | Warm Pad | Waterfall Pad | Glass Pad | Dark Pad | Breathing Pad | Choir Pad | Sweep Pad | Space Pad |
| 4 | Juno Bass | Round Sub Bass | Funky Bass | Pluck Bass | Fat Saw Bass | Resonant Bass | Gate Bass | Deep House Bass |
| 5 | Prog Lead | Whistle Lead | Square Lead | Sync-ish Lead | Soft Flute | Screamer | Mellow Lead | Fifth Lead 4 |
| 6 | Electric Piano | Tine Piano | Synth Organ | Perc Organ | Clav | Harpsichord | Chord Piano | Reed Organ |
| 7 | Juno Pluck | Bell | Marimba | Kalimba | Harp | Koto | Steel Drum | Music Box |
| 8 | Resonant Sweep | Wind | Surf | Laser | Siren | Bubbles | Inverse Sweep | Wobble |

**Group B**

| Bank | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 |
|---|---|---|---|---|---|---|---|---|
| 1 | Jump Stab | Poly Stab | House Chord | Eighties Poly | Bright Poly | Soft Poly | Detune Poly | Sync Poly |
| 2 | Vox Ensemble | Ooh Choir | Aah Choir | Ensemble 16 | Cello Section | Violin Section | Full Orchestra | Soft Voices |
| 3 | Drift | Frozen Lake | Northern Lights | Dark Matter | Morning Haze | Slow Motion | Tide | Distant Bells |
| 4 | Acid-ish Bass | Slap Synth Bass | Octave Bass | Hollow Bass | Wide Bass | Soft Sub Bass | Electro Bass | Synthpop Bass |
| 5 | Funk Whistle | Saw Lead | Thin Pulse Lead | Ocarina | Soaring Lead | Chirp Lead | Nasal Lead | Theremin-ish |
| 6 | Rhodes-ish | Wurly-ish | Upright Synth | Funk Clav | Comp Organ | Chapel Organ | Accordion | Toy Piano |
| 7 | Arp Pluck | Short Saw | Blip | Rubber Pluck | Glass Pluck | Sequence 16 | Guitar-ish | Banjo-ish |
| 8 | Kick | Snare | Hi-Hat | Tom | Thunder | Helicopter | Zap | Wave Rider |
