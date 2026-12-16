#include "Presets.h"
#include <cassert>
#include <sstream>

// The 128 factory patches. They are Briino's own, programmed by ear after the kind of sounds
// the Juno-106 is known for; no data is taken from Roland's factory patches.
//
// Each patch is written as "key=value" pairs; anything left out keeps the default:
//   rate delay        LFO rate and delay time                     (0..1)
//   dlfo pwm sub noise  DCO LFO depth, PWM, sub level, noise      (0..1)
//   pman              PWM switch: 1 = MAN, 0 = LFO                 (default 1)
//   range             0 = 16', 1 = 8', 2 = 4'                      (default 1)
//   pulse saw         waveform buttons                             (default saw only)
//   hpf               0..3                                         (default 1 = flat)
//   freq res env flfo kybd   VCF                                   (default 1, 0, 0, 0, 0)
//   neg               ENV polarity: 1 = inverted
//   gate level        VCA: 1 = GATE mode; level                    (default ENV, 0.5)
//   a d s r           envelope                                     (default 0, .5, 1, .2)
//   ch                chorus: 0 = off, 1 = I, 2 = II
namespace briino
{
    namespace
    {
        Patch P (const char* name, const char* spec)
        {
            Patch p;
            p.name = name;
            std::istringstream in (spec);
            std::string item;
            while (in >> item)
            {
                const auto eq = item.find ('=');
                if (eq == std::string::npos) continue;
                const auto key = item.substr (0, eq);
                const float v = std::stof (item.substr (eq + 1));
                const bool on = v > 0.5f;
                if (key == "rate") p.lfoRate = v;
                else if (key == "delay") p.lfoDelay = v;
                else if (key == "dlfo") p.dcoLfo = v;
                else if (key == "pwm") p.dcoPwm = v;
                else if (key == "sub") p.sub = v;
                else if (key == "noise") p.noise = v;
                else if (key == "pman") p.pwmManual = on;
                else if (key == "range") p.range = (int) v;
                else if (key == "pulse") p.pulse = on;
                else if (key == "saw") p.saw = on;
                else if (key == "hpf") p.hpf = (int) v;
                else if (key == "freq") p.vcfFreq = v;
                else if (key == "res") p.vcfRes = v;
                else if (key == "env") p.vcfEnv = v;
                else if (key == "flfo") p.vcfLfo = v;
                else if (key == "kybd") p.vcfKybd = v;
                else if (key == "neg") p.envNegative = on;
                else if (key == "gate") p.vcaGate = on;
                else if (key == "level") p.vcaLevel = v;
                else if (key == "a") p.envA = v;
                else if (key == "d") p.envD = v;
                else if (key == "s") p.envS = v;
                else if (key == "r") p.envR = v;
                else if (key == "ch") p.chorus = (int) v;
                else assert (false && "unknown key in a factory patch");
            }
            return p;
        }

        Bank makeFactory()
        {
            const Patch list[] = {
                // ---- A1: brass
                P ("Brass Section",   "freq=.30 res=.08 env=.46 kybd=.5 a=.20 d=.48 s=.55 r=.30 ch=1 level=.4"),
                P ("Stab Brass",      "freq=.24 res=.12 env=.58 kybd=.5 a=.03 d=.40 s=.40 r=.24 ch=2 level=.43"),
                P ("Poly Horns",      "pulse=1 pwm=.30 freq=.33 env=.42 kybd=.6 a=.12 d=.50 s=.60 r=.34 ch=1 level=.38"),
                P ("Fanfare",         "range=2 pulse=1 pwm=.2 freq=.38 env=.38 kybd=.6 a=.10 d=.45 s=.70 r=.30 ch=2 level=.41"),
                P ("Soft Brass Pad",  "freq=.26 res=.05 env=.40 kybd=.4 a=.42 d=.58 s=.65 r=.48 ch=1 level=.39"),
                P ("Swell Brass",     "freq=.18 env=.62 kybd=.5 a=.60 d=.62 s=.70 r=.42 ch=1 dlfo=.12 delay=.6 rate=.55 level=.37"),
                P ("Big Unison Brass","pulse=1 pwm=.35 pman=0 rate=.42 sub=.45 freq=.28 env=.50 kybd=.5 a=.16 d=.50 s=.60 r=.30 ch=2 level=.34"),
                P ("Brass Low 16",     "range=0 sub=.3 freq=.27 env=.52 kybd=.5 a=.12 d=.46 s=.50 r=.26 ch=1 level=.37"),
                // ---- A2: strings
                P ("Classic Strings", "pulse=1 pwm=.40 pman=0 rate=.40 saw=1 freq=.55 res=.05 kybd=.4 a=.45 d=.60 s=.85 r=.55 ch=1 hpf=2 level=.46"),
                P ("String Machine",  "freq=.60 kybd=.3 a=.38 d=.55 s=.90 r=.50 ch=2 hpf=2 level=.44"),
                P ("Slow Strings",    "pulse=1 pwm=.45 pman=0 rate=.35 freq=.50 kybd=.4 a=.62 d=.60 s=.90 r=.62 ch=1 hpf=2 level=.59"),
                P ("Bright Strings",  "freq=.70 res=.10 kybd=.5 a=.32 d=.55 s=.85 r=.48 ch=2 hpf=3 level=.64"),
                P ("Octave Strings",  "range=2 sub=.6 freq=.58 kybd=.4 a=.40 d=.55 s=.88 r=.55 ch=1 hpf=2 level=.42"),
                P ("Chamber Ensemble","pulse=1 pwm=.55 pman=0 rate=.48 saw=0 freq=.52 kybd=.5 a=.35 d=.55 s=.80 r=.50 ch=2 hpf=2 level=.41"),
                P ("Low Strings",     "range=0 freq=.42 kybd=.5 a=.40 d=.55 s=.85 r=.50 ch=1 level=.54"),
                P ("Pizzicato",       "freq=.42 env=.30 kybd=.6 a=0 d=.30 s=0 r=.30 ch=2 hpf=2 level=.7"),
                // ---- A3: pads
                P ("Warm Pad",        "pulse=1 pwm=.38 pman=0 rate=.30 sub=.30 freq=.35 res=.10 env=.12 kybd=.4 a=.55 d=.65 s=.80 r=.65 ch=1 level=.49"),
                P ("Waterfall Pad",   "pulse=1 pwm=.50 pman=0 rate=.36 freq=.22 res=.35 env=.45 kybd=.4 a=.62 d=.75 s=.50 r=.70 ch=2 level=.37"),
                P ("Glass Pad",       "range=2 pulse=1 pwm=.20 saw=0 freq=.55 res=.40 env=.15 kybd=.6 a=.45 d=.65 s=.75 r=.68 ch=2 hpf=2 level=.31"),
                P ("Dark Pad",        "sub=.5 freq=.22 res=.15 env=.10 kybd=.3 a=.58 d=.70 s=.85 r=.66 ch=1 level=.97"),
                P ("Breathing Pad",   "pulse=1 pwm=.40 pman=0 rate=.25 freq=.38 flfo=.25 res=.20 kybd=.4 a=.60 d=.70 s=.85 r=.66 ch=1 level=.44"),
                P ("Choir Pad",       "pulse=1 pwm=.62 pman=0 rate=.46 saw=0 freq=.40 res=.30 kybd=.5 a=.50 d=.65 s=.85 r=.62 ch=2 hpf=2 level=.58"),
                P ("Sweep Pad",       "freq=.12 res=.45 env=.55 kybd=.4 a=.70 d=.78 s=.40 r=.70 ch=1 level=.37"),
                P ("Space Pad",       "pulse=1 pwm=.45 pman=0 rate=.30 noise=.15 freq=.38 res=.25 env=.20 kybd=.4 a=.66 d=.72 s=.80 r=.78 ch=2 level=.38"),
                // ---- A4: bass
                P ("Juno Bass",       "pulse=1 pwm=.0 saw=0 sub=.8 range=0 freq=.30 res=.15 env=.30 kybd=.5 a=0 d=.40 s=.50 r=.12 level=.32"),
                P ("Round Sub Bass",  "saw=0 pulse=0 sub=1 range=0 freq=.25 kybd=.4 a=0 d=.50 s=.80 r=.12 hpf=0 level=.3"),
                P ("Funky Bass",      "sub=.5 range=0 freq=.20 res=.50 env=.45 kybd=.5 a=0 d=.30 s=.10 r=.10 level=.58"),
                P ("Pluck Bass",      "pulse=1 pwm=.25 sub=.6 range=0 freq=.18 res=.25 env=.55 kybd=.5 a=0 d=.28 s=0 r=.12 level=.62"),
                P ("Fat Saw Bass",    "sub=.9 range=0 freq=.28 res=.20 env=.40 kybd=.5 a=0 d=.42 s=.40 r=.10 hpf=0 level=.33"),
                P ("Resonant Bass",   "range=0 freq=.14 res=.72 env=.50 kybd=.5 a=0 d=.34 s=.05 r=.10 level=.51"),
                P ("Gate Bass",       "pulse=1 pwm=.15 sub=.6 range=0 freq=.32 res=.20 env=.20 kybd=.5 gate=1 d=.35 s=.3 r=.05 level=.36"),
                P ("Deep House Bass", "pulse=1 saw=0 pwm=.5 sub=.6 range=0 freq=.22 res=.30 env=.35 kybd=.5 a=0 d=.36 s=.2 r=.14 hpf=0 level=.3"),
                // ---- A5: leads
                P ("Prog Lead",       "sub=.4 freq=.40 res=.30 env=.30 kybd=.7 a=.02 d=.50 s=.70 r=.25 dlfo=.20 delay=.55 rate=.60 level=.53"),
                P ("Whistle Lead",    "range=2 saw=0 pulse=0 sub=0 freq=.48 res=1 kybd=1 a=.12 d=.5 s=1 r=.30 dlfo=.16 delay=.5 rate=.62 level=.61"),
                P ("Square Lead",     "pulse=1 saw=0 pwm=.0 freq=.52 res=.12 env=.20 kybd=.7 a=.02 d=.5 s=.8 r=.25 dlfo=.18 delay=.5 rate=.6 level=.43"),
                P ("Sync-ish Lead",   "pulse=1 pwm=.55 pman=0 rate=.70 freq=.45 res=.55 env=.40 kybd=.7 a=.02 d=.40 s=.60 r=.25 level=.62"),
                P ("Soft Flute",      "pulse=1 saw=0 pwm=.10 noise=.10 freq=.50 res=.20 kybd=.8 a=.20 d=.5 s=.9 r=.30 dlfo=.14 delay=.6 rate=.6 level=.42"),
                P ("Screamer",        "pulse=1 sub=.5 freq=.55 res=.70 env=.25 kybd=.8 a=.02 d=.5 s=.8 r=.22 ch=1 level=.36"),
                P ("Mellow Lead",     "freq=.32 res=.18 env=.25 kybd=.8 a=.06 d=.5 s=.75 r=.28 ch=1 dlfo=.15 delay=.55 rate=.58 level=.49"),
                P ("Fifth Lead 4",    "range=2 pulse=1 pwm=.3 sub=.7 freq=.50 res=.25 env=.25 kybd=.7 a=.02 d=.5 s=.8 r=.25 level=.46"),
                // ---- A6: keys and organ
                P ("Electric Piano",  "pulse=1 saw=0 pwm=.20 freq=.30 res=.10 env=.40 kybd=.7 a=0 d=.55 s=0 r=.38 ch=1 level=.34"),
                P ("Tine Piano",      "range=2 pulse=1 saw=0 pwm=.35 freq=.34 res=.30 env=.45 kybd=.8 a=0 d=.52 s=0 r=.35 ch=2 level=.32"),
                P ("Synth Organ",     "pulse=1 saw=0 pwm=.0 sub=.7 freq=.55 kybd=.5 gate=1 ch=2 level=.3"),
                P ("Perc Organ",      "pulse=1 saw=0 pwm=.0 sub=.6 freq=.40 env=.25 kybd=.6 a=0 d=.35 s=.65 r=.10 ch=1 level=.33"),
                P ("Clav",            "pulse=1 saw=0 pwm=.70 freq=.40 res=.30 env=.40 kybd=.8 a=0 d=.30 s=0 r=.12 hpf=3 level=.78"),
                P ("Harpsichord",     "range=2 pulse=1 pwm=.65 freq=.55 res=.10 env=.30 kybd=.8 a=0 d=.40 s=0 r=.30 hpf=2 level=.49"),
                P ("Chord Piano",     "freq=.38 res=.05 env=.35 kybd=.7 a=0 d=.58 s=.10 r=.40 ch=1 level=.42"),
                P ("Reed Organ",      "pulse=1 pwm=.40 freq=.48 kybd=.5 gate=1 ch=1 hpf=2 level=.63"),
                // ---- A7: plucks and bells
                P ("Juno Pluck",      "pulse=1 pwm=.30 freq=.24 res=.30 env=.50 kybd=.6 a=0 d=.34 s=0 r=.34 ch=2 level=.49"),
                P ("Bell",            "range=2 pulse=1 saw=0 pwm=.75 freq=.60 res=.60 env=.10 kybd=1 a=0 d=.62 s=0 r=.60 ch=1 level=.3"),
                P ("Marimba",         "pulse=1 saw=0 pwm=.0 freq=.20 res=.40 env=.45 kybd=.9 a=0 d=.30 s=0 r=.30 level=.44"),
                P ("Kalimba",         "range=2 pulse=1 saw=0 pwm=.0 freq=.28 res=.55 env=.35 kybd=1 a=0 d=.28 s=0 r=.30 ch=1 level=.85"),
                P ("Harp",            "freq=.30 res=.10 env=.45 kybd=.7 a=0 d=.48 s=0 r=.50 ch=2 hpf=2 level=.49"),
                P ("Koto",            "pulse=1 pwm=.80 freq=.38 res=.40 env=.35 kybd=.8 a=0 d=.40 s=0 r=.35 hpf=2 level=.52"),
                P ("Steel Drum",      "range=2 pulse=1 saw=0 pwm=.50 freq=.34 res=.65 env=.30 kybd=1 a=0 d=.38 s=0 r=.30 level=.36"),
                P ("Music Box",       "range=2 pulse=1 saw=0 pwm=.10 freq=.62 res=.50 env=.10 kybd=1 a=0 d=.48 s=0 r=.48 ch=2 hpf=3 level=.45"),
                // ---- A8: sweeps and effects
                P ("Resonant Sweep",  "freq=.30 res=.80 flfo=.45 rate=.25 kybd=.5 a=.10 d=.5 s=1 r=.45 ch=1 level=.28"),
                P ("Wind",            "saw=0 noise=1 freq=.40 res=.75 flfo=.40 rate=.18 a=.55 d=.5 s=1 r=.60 ch=2 level=.7"),
                P ("Surf",            "saw=0 noise=1 freq=.45 res=.30 flfo=.55 rate=.10 a=.60 d=.5 s=1 r=.70 ch=1 level=1"),
                P ("Laser",           "range=2 freq=.20 res=.85 env=.80 neg=0 kybd=.5 a=0 d=.35 s=0 r=.30 level=.42"),
                P ("Siren",           "pulse=1 saw=0 dlfo=.75 rate=.45 freq=.60 a=.05 d=.5 s=1 r=.30 level=.29"),
                P ("Bubbles",         "pulse=1 saw=0 freq=.25 res=.85 flfo=.55 rate=.80 kybd=.6 a=0 d=.5 s=1 r=.30 level=.46"),
                P ("Inverse Sweep",   "freq=.75 res=.50 env=.60 neg=1 kybd=.5 a=.30 d=.70 s=.20 r=.50 ch=2 level=.4"),
                P ("Wobble",          "sub=.6 range=0 freq=.20 res=.55 flfo=.70 rate=.62 kybd=.5 a=0 d=.5 s=1 r=.15 level=.29"),

                // ---- B1: poly synths
                P ("Jump Stab",       "freq=.42 res=.05 env=.30 kybd=.5 a=0 d=.45 s=.65 r=.25 ch=2 level=.39"),
                P ("Poly Stab",       "pulse=1 pwm=.30 freq=.30 res=.20 env=.45 kybd=.5 a=0 d=.35 s=.20 r=.25 ch=1 level=.47"),
                P ("House Chord",     "pulse=1 pwm=.20 freq=.28 res=.30 env=.35 kybd=.5 a=0 d=.40 s=0 r=.30 ch=2 hpf=2 level=.53"),
                P ("Eighties Poly",   "pulse=1 pwm=.45 pman=0 rate=.45 freq=.40 res=.15 env=.30 kybd=.5 a=.05 d=.55 s=.60 r=.40 ch=1 level=.42"),
                P ("Bright Poly",     "freq=.60 res=.20 env=.20 kybd=.5 a=.02 d=.50 s=.80 r=.35 ch=2 hpf=2 level=.42"),
                P ("Soft Poly",       "pulse=1 pwm=.35 freq=.32 env=.20 kybd=.5 a=.08 d=.55 s=.75 r=.40 ch=1 level=.42"),
                P ("Detune Poly",     "pulse=1 pwm=.50 pman=0 rate=.60 sub=.30 freq=.45 env=.20 kybd=.5 a=.03 d=.5 s=.8 r=.35 ch=2 level=.36"),
                P ("Sync Poly",       "pulse=1 pwm=.65 pman=0 rate=.66 freq=.36 res=.45 env=.40 kybd=.5 a=0 d=.46 s=.40 r=.30 ch=1 level=.4"),
                // ---- B2: ensemble and voices
                P ("Vox Ensemble",    "pulse=1 saw=0 pwm=.58 pman=0 rate=.44 freq=.36 res=.35 kybd=.5 a=.45 d=.6 s=.85 r=.55 ch=2 level=.62"),
                P ("Ooh Choir",       "pulse=1 saw=0 pwm=.70 pman=0 rate=.40 freq=.30 res=.45 kybd=.6 a=.50 d=.6 s=.9 r=.6 ch=1 level=.67"),
                P ("Aah Choir",       "pulse=1 pwm=.55 pman=0 rate=.42 freq=.42 res=.40 kybd=.6 a=.48 d=.6 s=.9 r=.6 ch=2 hpf=2 level=.55"),
                P ("Ensemble 16",     "range=0 pulse=1 pwm=.40 pman=0 rate=.38 freq=.45 kybd=.4 a=.40 d=.6 s=.85 r=.55 ch=1 level=.48"),
                P ("Cello Section",   "range=0 freq=.36 res=.10 env=.10 kybd=.5 a=.30 d=.55 s=.85 r=.45 ch=1 dlfo=.12 delay=.55 rate=.58 level=.44"),
                P ("Violin Section",  "range=2 freq=.50 res=.10 env=.10 kybd=.5 a=.32 d=.55 s=.85 r=.45 ch=2 hpf=2 dlfo=.12 delay=.55 rate=.6 level=.45"),
                P ("Full Orchestra",  "pulse=1 pwm=.35 pman=0 rate=.40 sub=.4 freq=.46 env=.15 kybd=.5 a=.36 d=.6 s=.85 r=.55 ch=2 level=.37"),
                P ("Soft Voices",     "pulse=1 saw=0 pwm=.45 pman=0 rate=.30 noise=.08 freq=.38 res=.25 kybd=.5 a=.60 d=.6 s=.9 r=.65 ch=1 level=.64"),
                // ---- B3: ambient
                P ("Drift",           "pulse=1 pwm=.50 pman=0 rate=.20 freq=.38 flfo=.20 res=.30 kybd=.4 a=.70 d=.7 s=.85 r=.78 ch=2 level=.49"),
                P ("Frozen Lake",     "range=2 pulse=1 saw=0 pwm=.30 freq=.48 res=.55 env=.12 kybd=.6 a=.66 d=.75 s=.7 r=.8 ch=1 level=.26"),
                P ("Northern Lights", "pulse=1 pwm=.55 pman=0 rate=.28 noise=.10 freq=.26 res=.40 env=.40 kybd=.4 a=.72 d=.80 s=.45 r=.80 ch=2 level=.39"),
                P ("Dark Matter",     "range=0 sub=.8 freq=.18 res=.30 flfo=.15 rate=.15 kybd=.3 a=.70 d=.7 s=.9 r=.8 ch=1 level=.73"),
                P ("Morning Haze",    "pulse=1 pwm=.40 pman=0 rate=.32 freq=.34 res=.15 env=.18 kybd=.4 a=.64 d=.70 s=.80 r=.72 ch=1 hpf=2 level=.5"),
                P ("Slow Motion",     "freq=.16 res=.30 env=.50 kybd=.4 a=.80 d=.82 s=.60 r=.80 ch=2 level=.39"),
                P ("Tide",            "saw=0 noise=.7 pulse=1 pwm=.3 freq=.32 res=.40 flfo=.45 rate=.12 a=.70 d=.6 s=1 r=.8 ch=2 level=.97"),
                P ("Distant Bells",   "range=2 pulse=1 saw=0 pwm=.70 freq=.56 res=.62 env=.10 kybd=1 a=.30 d=.70 s=.20 r=.78 ch=2 level=.29"),
                // ---- B4: synth bass
                P ("Acid-ish Bass",   "range=0 freq=.12 res=.80 env=.55 kybd=.5 a=0 d=.30 s=0 r=.10 level=.62"),
                P ("Slap Synth Bass", "pulse=1 pwm=.40 sub=.5 range=0 freq=.24 res=.35 env=.60 kybd=.6 a=0 d=.26 s=.10 r=.10 level=.65"),
                P ("Octave Bass",     "sub=1 range=1 saw=1 freq=.26 res=.10 env=.35 kybd=.5 a=0 d=.40 s=.30 r=.12 hpf=0 level=.33"),
                P ("Hollow Bass",     "pulse=1 saw=0 pwm=.0 range=0 freq=.34 res=.20 env=.25 kybd=.5 a=0 d=.40 s=.60 r=.12 level=.39"),
                P ("Wide Bass",       "pulse=1 pwm=.45 pman=0 rate=.45 sub=.6 range=0 freq=.26 res=.20 env=.40 kybd=.5 a=0 d=.38 s=.30 r=.12 ch=1 level=.38"),
                P ("Soft Sub Bass",   "saw=0 sub=1 range=0 freq=.18 kybd=.3 a=.05 d=.5 s=1 r=.18 hpf=0 level=.37"),
                P ("Electro Bass",    "pulse=1 pwm=.2 sub=.7 range=0 freq=.16 res=.55 env=.60 kybd=.5 a=0 d=.22 s=0 r=.08 level=.76"),
                P ("Synthpop Bass",   "sub=.6 range=0 freq=.30 res=.25 env=.45 kybd=.5 a=0 d=.34 s=.25 r=.10 hpf=0 level=.4"),
                // ---- B5: leads 2
                P ("Funk Whistle",    "range=2 saw=0 freq=.50 res=1 kybd=1 a=.20 d=.5 s=1 r=.30 dlfo=.20 delay=.45 rate=.64 ch=1 level=.56"),
                P ("Saw Lead",        "freq=.50 res=.20 env=.25 kybd=.7 a=.02 d=.5 s=.8 r=.25 dlfo=.16 delay=.5 rate=.6 level=.57"),
                P ("Thin Pulse Lead", "pulse=1 saw=0 pwm=.82 freq=.55 res=.20 kybd=.7 a=.02 d=.5 s=.9 r=.25 dlfo=.15 delay=.5 rate=.6 level=.6"),
                P ("Ocarina",         "pulse=1 saw=0 pwm=.0 noise=.05 freq=.50 res=.10 kybd=1 a=.10 d=.5 s=1 r=.25 dlfo=.10 delay=.5 rate=.62 level=.44"),
                P ("Soaring Lead",    "pulse=1 pwm=.40 pman=0 rate=.50 sub=.40 freq=.48 res=.35 env=.20 kybd=.7 a=.10 d=.5 s=.85 r=.40 ch=1 dlfo=.18 delay=.55 level=.47"),
                P ("Chirp Lead",      "pulse=1 pwm=.30 freq=.30 res=.60 env=.55 kybd=.7 a=0 d=.30 s=.50 r=.22 level=.65"),
                P ("Nasal Lead",      "pulse=1 saw=0 pwm=.88 freq=.56 res=.45 kybd=.7 a=.02 d=.5 s=.9 r=.25 hpf=3 level=.83"),
                P ("Theremin-ish",    "range=2 saw=0 freq=.40 res=1 kybd=1 a=.30 d=.5 s=1 r=.40 dlfo=.30 delay=.3 rate=.66 ch=1 level=.6"),
                // ---- B6: comp and keys 2
                P ("Rhodes-ish",      "pulse=1 saw=0 pwm=.10 freq=.26 res=.15 env=.42 kybd=.7 a=0 d=.60 s=.05 r=.42 ch=1 pman=1 level=.33"),
                P ("Wurly-ish",       "pulse=1 pwm=.30 freq=.30 res=.25 env=.38 kybd=.7 a=0 d=.52 s=.05 r=.35 ch=1 level=.43"),
                P ("Upright Synth",   "freq=.34 res=.10 env=.38 kybd=.8 a=0 d=.55 s=0 r=.42 ch=2 level=.42"),
                P ("Funk Clav",       "pulse=1 saw=0 pwm=.80 freq=.38 res=.45 env=.50 kybd=.8 a=0 d=.26 s=0 r=.10 hpf=3 level=.86"),
                P ("Comp Organ",      "pulse=1 pwm=.20 sub=.4 freq=.45 env=.10 kybd=.5 gate=1 ch=1 hpf=2 level=.48"),
                P ("Chapel Organ",    "range=0 pulse=1 saw=0 pwm=0 sub=.5 freq=.50 kybd=.5 gate=1 r=.3 ch=2 level=.29"),
                P ("Accordion",       "pulse=1 pwm=.60 pman=0 rate=.62 freq=.50 kybd=.5 a=.06 d=.5 s=1 r=.15 ch=1 hpf=2 level=.57"),
                P ("Toy Piano",       "range=2 pulse=1 saw=0 pwm=.40 freq=.50 res=.40 env=.30 kybd=1 a=0 d=.40 s=0 r=.30 hpf=3 level=.52"),
                // ---- B7: arpeggio-friendly plucks
                P ("Arp Pluck",       "pulse=1 pwm=.25 freq=.22 res=.40 env=.55 kybd=.6 a=0 d=.28 s=0 r=.25 ch=1 level=.59"),
                P ("Short Saw",       "freq=.25 res=.25 env=.55 kybd=.6 a=0 d=.24 s=0 r=.20 ch=2 level=.77"),
                P ("Blip",            "range=2 pulse=1 saw=0 pwm=.10 freq=.50 res=.30 env=.40 kybd=.8 a=0 d=.18 s=0 r=.15 level=.74"),
                P ("Rubber Pluck",    "sub=.4 freq=.15 res=.65 env=.55 kybd=.6 a=0 d=.30 s=0 r=.20 level=.48"),
                P ("Glass Pluck",     "range=2 pulse=1 pwm=.60 freq=.40 res=.55 env=.40 kybd=.8 a=0 d=.34 s=0 r=.40 ch=2 hpf=2 level=.5"),
                P ("Sequence 16",     "range=0 pulse=1 pwm=.3 sub=.4 freq=.18 res=.50 env=.55 kybd=.6 a=0 d=.26 s=0 r=.15 level=.59"),
                P ("Guitar-ish",      "pulse=1 pwm=.50 freq=.34 res=.20 env=.40 kybd=.7 a=0 d=.45 s=.10 r=.30 ch=1 hpf=2 level=.52"),
                P ("Banjo-ish",       "range=2 pulse=1 saw=0 pwm=.85 freq=.44 res=.30 env=.35 kybd=.8 a=0 d=.30 s=0 r=.25 hpf=3 level=.83"),
                // ---- B8: drums and effects
                P ("Kick",            "saw=0 sub=1 range=0 freq=.12 res=.65 env=.50 kybd=.3 a=0 d=.28 s=0 r=.20 hpf=0 level=.43"),
                P ("Snare",           "saw=0 noise=1 pulse=1 pwm=.5 range=1 freq=.62 res=.20 env=.30 a=0 d=.24 s=0 r=.20 hpf=2 level=.6"),
                P ("Hi-Hat",          "saw=0 noise=1 freq=.92 env=.0 a=0 d=.22 s=0 r=.18 hpf=3 level=1"),
                P ("Tom",             "saw=0 sub=.7 pulse=1 pwm=0 freq=.24 res=.70 env=.45 kybd=.8 a=0 d=.30 s=0 r=.25 level=.44"),
                P ("Thunder",         "saw=0 noise=1 range=0 freq=.20 res=.40 env=.40 a=.10 d=.75 s=0 r=.75 ch=1 hpf=0 level=1"),
                P ("Helicopter",      "saw=0 noise=1 freq=.40 res=.30 flfo=.90 rate=.70 a=.20 d=.5 s=1 r=.4 ch=2 level=.87"),
                P ("Zap",             "range=2 pulse=1 freq=.25 res=.90 env=.85 a=0 d=.20 s=0 r=.18 level=.75"),
                P ("Wave Rider",      "saw=0 noise=.8 freq=.30 res=.55 flfo=.65 rate=.22 dlfo=0 a=.40 d=.5 s=1 r=.6 ch=2 level=.95"),
            };
            Bank b;
            for (size_t i = 0; i < b.size(); ++i) b[i] = list[i];
            static_assert (sizeof (list) / sizeof (list[0]) == numPatches, "128 patches");
            return b;
        }
    }

    const Bank& factoryPatches()
    {
        static const Bank bank = makeFactory();
        return bank;
    }

    Patch initPatch() { return P ("Init", "freq=.6 kybd=.5 ch=0"); }
}
