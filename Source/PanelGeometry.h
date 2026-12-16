// Made by tools/ui/render-assets.js from tools/ui/panel.py. Do not edit by hand.
// Coordinates are panel pixels; panel.jpg is this size, the sprites are 2x.
#pragma once
#include <array>

namespace briino::geometry
{
    using R = std::array<float, 4>;
    struct Slider { float x, top, bottom, capW, capH; int steps; };     // the cap's centre moves top..bottom
    struct Switch { float x, up, down; R hit; };
    struct Named { const char* id; R r; };
    struct NamedPoint { const char* id; float x, y; };
    struct NamedSlider { const char* id; Slider s; };
    struct NamedSwitch { const char* id; Switch s; };

    constexpr float width = 2400.0f, height = 830.0f;
    constexpr int lowestNote = 36;

    constexpr std::array<NamedSlider, 21> sliders { {
        { "volume", { 260.0f, 162.0f, 260.0f, 26.0f, 22.0f, 0 } },
        { "lfoRate", { 387.0f, 136.0f, 252.0f, 26.0f, 22.0f, 0 } },
        { "lfoDelay", { 437.0f, 136.0f, 252.0f, 26.0f, 22.0f, 0 } },
        { "dcoLfo", { 524.7f, 136.0f, 252.0f, 26.0f, 22.0f, 0 } },
        { "dcoPwm", { 574.7f, 136.0f, 252.0f, 26.0f, 22.0f, 0 } },
        { "sub", { 866.7f, 136.0f, 252.0f, 26.0f, 22.0f, 0 } },
        { "noise", { 916.7f, 136.0f, 252.0f, 26.0f, 22.0f, 0 } },
        { "hpf", { 1003.3f, 136.0f, 252.0f, 26.0f, 22.0f, 4 } },
        { "vcfFreq", { 1102.0f, 136.0f, 252.0f, 26.0f, 22.0f, 0 } },
        { "vcfRes", { 1152.0f, 136.0f, 252.0f, 26.0f, 22.0f, 0 } },
        { "vcfEnv", { 1246.0f, 136.0f, 252.0f, 26.0f, 22.0f, 0 } },
        { "vcfLfo", { 1296.0f, 136.0f, 252.0f, 26.0f, 22.0f, 0 } },
        { "vcfKybd", { 1346.0f, 136.0f, 252.0f, 26.0f, 22.0f, 0 } },
        { "vcaLevel", { 1477.7f, 136.0f, 252.0f, 26.0f, 22.0f, 0 } },
        { "envA", { 1565.3f, 136.0f, 252.0f, 26.0f, 22.0f, 0 } },
        { "envD", { 1615.3f, 136.0f, 252.0f, 26.0f, 22.0f, 0 } },
        { "envS", { 1665.3f, 136.0f, 252.0f, 26.0f, 22.0f, 0 } },
        { "envR", { 1715.3f, 136.0f, 252.0f, 26.0f, 22.0f, 0 } },
        { "bendDco", { 92.0f, 510.0f, 594.0f, 22.0f, 18.0f, 0 } },
        { "bendVcf", { 152.0f, 510.0f, 594.0f, 22.0f, 18.0f, 0 } },
        { "bendLfo", { 212.0f, 510.0f, 594.0f, 22.0f, 18.0f, 0 } }
    } };
    constexpr std::array<NamedSwitch, 3> switches { {
        { "pwmMode", { 617.7f, 164.0f, 228.0f, { 595.7f, 126.0f, 44.0f, 136.0f } } },
        { "envPolarity", { 1195.0f, 164.0f, 228.0f, { 1173.0f, 126.0f, 44.0f, 136.0f } } },
        { "vcaMode", { 1426.7f, 164.0f, 228.0f, { 1404.7f, 126.0f, 44.0f, 136.0f } } }
    } };
    constexpr std::array<Named, 34> buttons { {
        { "range0", { 645.7f, 154.0f, 28.0f, 40.0f } },
        { "range1", { 681.7f, 154.0f, 28.0f, 40.0f } },
        { "range2", { 717.7f, 154.0f, 28.0f, 40.0f } },
        { "pulse", { 763.7f, 154.0f, 28.0f, 40.0f } },
        { "saw", { 799.7f, 154.0f, 28.0f, 40.0f } },
        { "chorus0", { 1778.0f, 154.0f, 28.0f, 40.0f } },
        { "chorus1", { 1816.0f, 154.0f, 28.0f, 40.0f } },
        { "chorus2", { 1854.0f, 154.0f, 28.0f, 40.0f } },
        { "keyTranspose", { 374.0f, 326.0f, 30.0f, 44.0f } },
        { "transpose", { 412.0f, 326.0f, 30.0f, 44.0f } },
        { "hold", { 450.0f, 326.0f, 30.0f, 44.0f } },
        { "group", { 536.0f, 326.0f, 30.0f, 44.0f } },
        { "bank0", { 622.0f, 326.0f, 30.0f, 44.0f } },
        { "bank1", { 660.0f, 326.0f, 30.0f, 44.0f } },
        { "bank2", { 698.0f, 326.0f, 30.0f, 44.0f } },
        { "bank3", { 736.0f, 326.0f, 30.0f, 44.0f } },
        { "bank4", { 774.0f, 326.0f, 30.0f, 44.0f } },
        { "bank5", { 812.0f, 326.0f, 30.0f, 44.0f } },
        { "bank6", { 850.0f, 326.0f, 30.0f, 44.0f } },
        { "bank7", { 888.0f, 326.0f, 30.0f, 44.0f } },
        { "patch0", { 1108.0f, 326.0f, 30.0f, 44.0f } },
        { "patch1", { 1146.0f, 326.0f, 30.0f, 44.0f } },
        { "patch2", { 1184.0f, 326.0f, 30.0f, 44.0f } },
        { "patch3", { 1222.0f, 326.0f, 30.0f, 44.0f } },
        { "patch4", { 1260.0f, 326.0f, 30.0f, 44.0f } },
        { "patch5", { 1298.0f, 326.0f, 30.0f, 44.0f } },
        { "patch6", { 1336.0f, 326.0f, 30.0f, 44.0f } },
        { "patch7", { 1374.0f, 326.0f, 30.0f, 44.0f } },
        { "manual", { 1460.0f, 326.0f, 34.0f, 44.0f } },
        { "write", { 1506.0f, 326.0f, 34.0f, 44.0f } },
        { "save", { 1596.0f, 326.0f, 30.0f, 44.0f } },
        { "verify", { 1636.0f, 326.0f, 30.0f, 44.0f } },
        { "load", { 1676.0f, 326.0f, 30.0f, 44.0f } },
        { "lfoTrig", { 74.0f, 654.0f, 36.0f, 26.0f } }
    } };
    constexpr std::array<NamedPoint, 31> leds { {
        { "range0", 659.7f, 140.0f },
        { "range1", 695.7f, 140.0f },
        { "range2", 731.7f, 140.0f },
        { "pulse", 777.7f, 140.0f },
        { "saw", 813.7f, 140.0f },
        { "chorus0", 1792.0f, 140.0f },
        { "chorus1", 1830.0f, 140.0f },
        { "chorus2", 1868.0f, 140.0f },
        { "keyTranspose", 389.0f, 312.0f },
        { "transpose", 427.0f, 312.0f },
        { "hold", 465.0f, 312.0f },
        { "group", 551.0f, 312.0f },
        { "bank0", 637.0f, 316.0f },
        { "bank1", 675.0f, 316.0f },
        { "bank2", 713.0f, 316.0f },
        { "bank3", 751.0f, 316.0f },
        { "bank4", 789.0f, 316.0f },
        { "bank5", 827.0f, 316.0f },
        { "bank6", 865.0f, 316.0f },
        { "bank7", 903.0f, 316.0f },
        { "patch0", 1123.0f, 316.0f },
        { "patch1", 1161.0f, 316.0f },
        { "patch2", 1199.0f, 316.0f },
        { "patch3", 1237.0f, 316.0f },
        { "patch4", 1275.0f, 316.0f },
        { "patch5", 1313.0f, 316.0f },
        { "patch6", 1351.0f, 316.0f },
        { "patch7", 1389.0f, 316.0f },
        { "manual", 1477.0f, 312.0f },
        { "write", 1523.0f, 312.0f },
        { "lfoTrig", 92.0f, 644.0f }
    } };
    constexpr R display = { 980.0f, 318.0f, 66.0f, 52.0f };
    // Each digit: x, y of its top left and its scale (segments as in panel.py).
    constexpr std::array<std::array<float, 3>, 2> digits { { { 990.0f, 321.0f, 1.0f }, { 1018.0f, 321.0f, 1.0f } } };
    // Bender lever: pivot and travel; hit area.
    constexpr float leverX = 190.0f, leverY = 708.0f, leverTravel = 64.0f;
    constexpr R leverHit = { 90.0f, 688.0f, 200.0f, 110.0f };
    constexpr std::array<R, 36> whiteKeys { {
        { 301.0f, 446.0f, 55.1f, 354.0f },
        { 358.1f, 446.0f, 55.1f, 354.0f },
        { 415.2f, 446.0f, 55.1f, 354.0f },
        { 472.3f, 446.0f, 55.1f, 354.0f },
        { 529.4f, 446.0f, 55.1f, 354.0f },
        { 586.6f, 446.0f, 55.1f, 354.0f },
        { 643.7f, 446.0f, 55.1f, 354.0f },
        { 700.8f, 446.0f, 55.1f, 354.0f },
        { 757.9f, 446.0f, 55.1f, 354.0f },
        { 815.0f, 446.0f, 55.1f, 354.0f },
        { 872.1f, 446.0f, 55.1f, 354.0f },
        { 929.2f, 446.0f, 55.1f, 354.0f },
        { 986.3f, 446.0f, 55.1f, 354.0f },
        { 1043.4f, 446.0f, 55.1f, 354.0f },
        { 1100.6f, 446.0f, 55.1f, 354.0f },
        { 1157.7f, 446.0f, 55.1f, 354.0f },
        { 1214.8f, 446.0f, 55.1f, 354.0f },
        { 1271.9f, 446.0f, 55.1f, 354.0f },
        { 1329.0f, 446.0f, 55.1f, 354.0f },
        { 1386.1f, 446.0f, 55.1f, 354.0f },
        { 1443.2f, 446.0f, 55.1f, 354.0f },
        { 1500.3f, 446.0f, 55.1f, 354.0f },
        { 1557.4f, 446.0f, 55.1f, 354.0f },
        { 1614.6f, 446.0f, 55.1f, 354.0f },
        { 1671.7f, 446.0f, 55.1f, 354.0f },
        { 1728.8f, 446.0f, 55.1f, 354.0f },
        { 1785.9f, 446.0f, 55.1f, 354.0f },
        { 1843.0f, 446.0f, 55.1f, 354.0f },
        { 1900.1f, 446.0f, 55.1f, 354.0f },
        { 1957.2f, 446.0f, 55.1f, 354.0f },
        { 2014.3f, 446.0f, 55.1f, 354.0f },
        { 2071.4f, 446.0f, 55.1f, 354.0f },
        { 2128.6f, 446.0f, 55.1f, 354.0f },
        { 2185.7f, 446.0f, 55.1f, 354.0f },
        { 2242.8f, 446.0f, 55.1f, 354.0f },
        { 2299.9f, 446.0f, 55.1f, 354.0f }
    } };
    constexpr std::array<R, 25> blackKeys { {
        { 336.0f, 444.0f, 33.1f, 219.5f },
        { 402.2f, 444.0f, 33.1f, 219.5f },
        { 506.2f, 444.0f, 33.1f, 219.5f },
        { 569.0f, 444.0f, 33.1f, 219.5f },
        { 631.8f, 444.0f, 33.1f, 219.5f },
        { 735.8f, 444.0f, 33.1f, 219.5f },
        { 802.0f, 444.0f, 33.1f, 219.5f },
        { 905.9f, 444.0f, 33.1f, 219.5f },
        { 968.8f, 444.0f, 33.1f, 219.5f },
        { 1031.6f, 444.0f, 33.1f, 219.5f },
        { 1135.5f, 444.0f, 33.1f, 219.5f },
        { 1201.8f, 444.0f, 33.1f, 219.5f },
        { 1305.7f, 444.0f, 33.1f, 219.5f },
        { 1368.5f, 444.0f, 33.1f, 219.5f },
        { 1431.4f, 444.0f, 33.1f, 219.5f },
        { 1535.3f, 444.0f, 33.1f, 219.5f },
        { 1601.6f, 444.0f, 33.1f, 219.5f },
        { 1705.5f, 444.0f, 33.1f, 219.5f },
        { 1768.3f, 444.0f, 33.1f, 219.5f },
        { 1831.1f, 444.0f, 33.1f, 219.5f },
        { 1935.1f, 444.0f, 33.1f, 219.5f },
        { 2001.3f, 444.0f, 33.1f, 219.5f },
        { 2105.3f, 444.0f, 33.1f, 219.5f },
        { 2168.1f, 444.0f, 33.1f, 219.5f },
        { 2230.9f, 444.0f, 33.1f, 219.5f }
    } };
}
