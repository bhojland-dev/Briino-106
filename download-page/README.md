<p align="center"><img src="docs/icon.png" width="120" alt="Briino-106"></p>

<h1 align="center">Briino-106</h1>

<p align="center">A six-voice analog-style polysynth with the classic stereo chorus, for Mac, as AU, VST3 and a standalone app.</p>

<p align="center"><a href="https://github.com/bhojland-dev/briino-106-download/releases/latest/download/Briino-106-Installer.pkg"><b>⬇&nbsp;&nbsp;Download Briino-106 for Mac</b></a></p>

<p align="center"><img src="docs/briino-106.jpg" alt="Briino-106"></p>

<p align="center">🔊&nbsp;&nbsp;<a href="https://github.com/bhojland-dev/briino-106-download/releases/latest/download/Briino-106-Demo.m4a"><b>Hear Briino-106</b></a>: a short tour of its patches.</p>

Runs on macOS 11 or later, on both Apple Silicon and Intel Macs.
[What's new and earlier versions](https://github.com/bhojland-dev/briino-106-download/releases).

Briino-106 is modelled on the famous six-voice programmable polysynth from 1984: one oscillator
per voice with saw, pulse (with pulse width modulation), sub-oscillator and noise, a high-pass
filter, a resonant 24 dB low-pass filter, one envelope, an LFO with delay and the stereo chorus
that made it famous. It has 128 patches, a photo-style panel seen from above, and nothing the
original didn't have. Briino-106 is the sibling of [Briiz](https://github.com/bhojland-dev/briiz-download)
and [Friiz7](https://github.com/bhojland-dev/friiz7-download).

## How to install

1. Click **Download Briino-106 for Mac** above and double-click the downloaded **Briino-106-Installer.pkg**.
2. The first time, macOS says it cannot verify that the file is free of malware, because Briino-106
   is not signed by Apple. Click **Done** (not "Move to Bin"), and then:
   - Open **System Settings → Privacy & Security**
   - Scroll down to the message about "Briino-106-Installer.pkg" and click **Open Anyway**
   - Enter your password
3. Follow the installer: **Continue → Install**. Under *Customize* you can leave out the AU, the VST3 or the app.
4. Restart your music app and find **Briino-106** among your instruments.

| Part | For | Location |
|---|---|---|
| Audio Unit | GarageBand, Logic Pro, MainStage | `/Library/Audio/Plug-Ins/Components/Briino-106.component` |
| VST3 | Ableton Live, Bitwig, Cubase, Reaper and others | `/Library/Audio/Plug-Ins/VST3/Briino-106.vst3` |
| App | Play without a music app | `/Applications/Briino-106.app` |

**Updating?** Install the new version the same way. Quit your music app completely first (**⌘Q**) and open it again afterwards, so it loads the new version.

**Logic Pro doesn't find it?** Open *Logic Pro → Settings → Plug-in Manager* and click *Reset & Rescan Selection*.

**Uninstall:** delete the three files above.

## How to play it

- **Choose a patch:** press a **BANK** button (1–8) and then a **PATCH NUMBER** button (1–8). The
  display shows bank and number. **A-B** switches between group A and group B (its light is on for
  B). Your music app can also choose patches (program change 0–127).
- **Shape the sound:** every slider, switch and button works. Drag a slider (hold **Shift** for
  fine steps) or use the mouse wheel over it. Your music app can record and automate them.
- **MANUAL** makes the sound follow the panel only. **WRITE** and then a **PATCH NUMBER** stores
  the panel's sound in that patch (in the bank shown).
- **KEY TRANSPOSE:** press **KEY**, then a key (middle C = no transpose); **TRANS** switches the
  transpose on and off. **HOLD** holds the notes you play (like a sustain pedal, which also works).
- **Bender:** drag the lever sideways to bend the pitch and forward (up) for vibrato. The three
  small sliders above it set how much it bends the pitch (**DCO**), the filter (**VCF**) and how
  deep the vibrato is (**LFO**). **LFO TRIG** gives vibrato while you hold it, and so does your
  keyboard's modulation wheel.
- **TAPE:** **SAVE** writes all 128 patches to a file, **LOAD** reads them back, and **VERIFY**
  checks a file against the memory. **WRITE** and then **LOAD** brings the factory patches back.
- Play the keys with the mouse or a MIDI keyboard. Briino-106 plays six notes at a time, as the
  original does.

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
Your stored patches and the panel as you left it are saved with your music project.
