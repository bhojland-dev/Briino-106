// Renders icon.html (made by icon.py) to Resources/Icon/briino106-icon.png.
const path = require('path');
const { chromium } = require('playwright');
(async () => {
  const b = await chromium.launch();
  const p = await b.newPage({ viewport: { width: 1024, height: 1024 } });
  await p.goto('file://' + path.join(__dirname, 'icon.html'));
  await (await p.$('svg')).screenshot({ path: path.join(__dirname, '..', '..', 'Resources', 'Icon', 'briino106-icon.png'), omitBackground: true });
  await b.close();
})();
