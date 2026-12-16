#pragma once
#include <array>
#include <string>

namespace briino
{
    // One sound, holding what the original's patch memory holds: every slider (0..1, as the
    // slider's position) and every switch and button of the sections LFO .. CHORUS.
    struct Patch
    {
        std::string name;

        float lfoRate = 0.5f, lfoDelay = 0.0f;
        float dcoLfo = 0.0f, dcoPwm = 0.0f, sub = 0.0f, noise = 0.0f;
        float vcfFreq = 1.0f, vcfRes = 0.0f, vcfEnv = 0.0f, vcfLfo = 0.0f, vcfKybd = 0.0f;
        float vcaLevel = 0.5f;
        float envA = 0.0f, envD = 0.5f, envS = 1.0f, envR = 0.2f;

        int range = 1;          // 0 = 16', 1 = 8', 2 = 4'
        bool pulse = false, saw = true;
        bool pwmManual = true;  // PWM switch: false = LFO, true = MAN
        int hpf = 1;            // 0 = bass boost, 1 = flat, 2 and 3 = high pass
        bool envNegative = false;
        bool vcaGate = false;   // VCA MODE: false = ENV, true = GATE
        int chorus = 0;         // 0 = off, 1 = I, 2 = II
    };

    // Patch memory, as on the original: groups A and B, 8 banks, 8 patches = 128.
    constexpr int numPatches = 128;
    using Bank = std::array<Patch, numPatches>;

    inline int patchIndex (int group, int bank, int number) { return group * 64 + bank * 8 + number; }
}
