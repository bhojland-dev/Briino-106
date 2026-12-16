// Renders the panel made by panel.py: Resources/UI/panel.jpg (the static background, at the
// size of the panel's coordinates, 2400 x 830), the moving parts as PNG sprites at 2x, and
// Source/PanelGeometry.h. Run: python3 tools/ui/panel.py && node tools/ui/render-assets.js
const path = require('path');
const fs = require('fs');
const { chromium } = require('playwright');

(async () => {
  const here = __dirname;
  const root = path.resolve(here, '..', '..');
  const out = path.join(here, 'build-ui');
  const ui = path.join(root, 'Resources', 'UI');
  fs.mkdirSync(ui, { recursive: true });
  const browser = await chromium.launch();

  const shot = async (name, file, scale, opts) => {
    const page = await browser.newPage({ viewport: { width: 2400, height: 830 }, deviceScaleFactor: scale });
    await page.goto('file://' + path.join(out, name + '.html'));
    await page.evaluate(() => document.fonts.ready);
    await page.waitForTimeout(200);
    await (await page.$('svg')).screenshot({ path: file, ...opts });
    await page.close();
  };
  await shot('static', path.join(ui, 'panel.jpg'), 1, { type: 'jpeg', quality: 92 });
  await shot('design', path.join(out, 'design.png'), 1, {});
  for (const k of ['cap', 'capSmall', 'switch', 'lever'])
    await shot(k, path.join(ui, k + '.png'), 2, { omitBackground: true });
  await browser.close();

  const g = JSON.parse(fs.readFileSync(path.join(out, 'geometry.json'), 'utf8'));
  const f = (v) => (Math.round(v * 10) / 10).toFixed(1) + 'f';
  const r = (a) => `{ ${a.map(f).join(', ')} }`;
  const sl = (id) => { const s = g.sliders[id]; return `{ ${f(s.x)}, ${f(s.top)}, ${f(s.bottom)}, ${f(s.capW)}, ${f(s.capH)}, ${s.steps} }`; };
  const sw = (id) => { const s = g.switches[id]; return `{ ${f(s.x)}, ${f(s.up)}, ${f(s.down)}, ${r(s.hit)} }`; };
  const list = (ids, fn) => ids.map((id) => `        ${fn(id)}, // ${id}`).join('\n');
  const sliderIds = Object.keys(g.sliders);
  const switchIds = Object.keys(g.switches);
  const buttonIds = Object.keys(g.buttons);
  const ledIds = Object.keys(g.leds);
  const h = `// Made by tools/ui/render-assets.js from tools/ui/panel.py. Do not edit by hand.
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

    constexpr float width = ${f(g.size[0])}, height = ${f(g.size[1])};
    constexpr int lowestNote = ${g.lowestNote};

    constexpr std::array<NamedSlider, ${sliderIds.length}> sliders { {
${sliderIds.map((id) => `        { "${id}", ${sl(id)} }`).join(',\n')}
    } };
    constexpr std::array<NamedSwitch, ${switchIds.length}> switches { {
${switchIds.map((id) => `        { "${id}", ${sw(id)} }`).join(',\n')}
    } };
    constexpr std::array<Named, ${buttonIds.length}> buttons { {
${buttonIds.map((id) => `        { "${id}", ${r(g.buttons[id])} }`).join(',\n')}
    } };
    constexpr std::array<NamedPoint, ${ledIds.length}> leds { {
${ledIds.map((id) => `        { "${id}", ${f(g.leds[id][0])}, ${f(g.leds[id][1])} }`).join(',\n')}
    } };
    constexpr R display = ${r(g.display)};
    // Each digit: x, y of its top left and its scale (segments as in panel.py).
    constexpr std::array<std::array<float, 3>, 2> digits { { ${g.digits.map(r).join(', ')} } };
    // Bender lever: pivot and travel; hit area.
    constexpr float leverX = ${f(g.lever.x)}, leverY = ${f(g.lever.y)}, leverTravel = ${f(g.lever.travel)};
    constexpr R leverHit = ${r(g.lever.hit)};
    constexpr std::array<R, ${g.whiteKeys.length}> whiteKeys { {
${g.whiteKeys.map((a) => '        ' + r(a)).join(',\n')}
    } };
    constexpr std::array<R, ${g.blackKeys.length}> blackKeys { {
${g.blackKeys.map((a) => '        ' + r(a)).join(',\n')}
    } };
}
`;
  fs.writeFileSync(path.join(root, 'Source', 'PanelGeometry.h'), h);
  console.log('Wrote Resources/UI and Source/PanelGeometry.h');
})();
