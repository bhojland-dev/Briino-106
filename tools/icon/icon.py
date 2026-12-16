"""App icon: the Briino-106 wordmark on the panel's dark grey, with its blue stripes.
python3 tools/icon/icon.py && node tools/icon/render.js  ->  Resources/Icon/briino106-icon.png"""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "ui"))
import logo as gen

total, paths, extras = gen.build(lambda x, W: gen.ii_hairfoot(x, W, 2.0), None)
# Two lines: BRIINO and -106 (the glyphs after the 6th belong to "-106").
S = 1024
g1 = "".join(f'<path d="{p}"/>' for p in paths[:5]) + "".join(f'<path d="{p}" stroke-width="10"/>' for p, w in extras)
g2 = "".join(f'<path d="{p}"/>' for p in paths[5:])
w1 = 112 + 20 + 112 + 20 + 118 + 20 + 118 + 20 + 128      # B R II N O
x2 = 112 + 20 + 112 + 20 + 118 + 20 + 118 + 20 + 128 + 20 + 4  # where "-" starts
w2 = total - x2
sc = 760 / w1
svg = f'''<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {S} {S}" width="{S}" height="{S}">
<defs><linearGradient id="bg" x1="0" y1="0" x2="0.3" y2="1"><stop offset="0" stop-color="#4a4a4e"/><stop offset="1" stop-color="#2f2f32"/></linearGradient>
<clipPath id="c"><rect x="-5" y="0" width="{total+10}" height="100"/></clipPath></defs>
<rect width="{S}" height="{S}" rx="200" fill="url(#bg)"/>
<rect x="0" y="210" width="{S}" height="34" fill="#2f8fd8"/>
<g transform="translate({(S-760)/2},{340}) scale({sc})" clip-path="url(#c)" fill="none" stroke="#efeee9" stroke-width="{gen.S}">{g1}</g>
<g transform="translate({(S - w2*sc)/2 - x2*sc},{340 + 100*sc + 70}) scale({sc})" clip-path="url(#c)" fill="none" stroke="#efeee9" stroke-width="{gen.S}">{g2}</g>
<rect x="0" y="{340 + 2*100*sc + 130}" width="{S}" height="14" fill="#2f8fd8"/>
</svg>'''
open(os.path.join(HERE, "icon.html"), "w").write(f'<html><body style="margin:0;background:transparent">{svg}</body></html>')
