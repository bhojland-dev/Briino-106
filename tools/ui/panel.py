"""Draws the Briino-106 panel (seen from above) as SVG.

  python3 tools/ui/panel.py            -> writes build-ui/*.html for render-assets.js

Two versions are made: the design preview (every part drawn, as on the design canvas) and
the static background for the plugin, where the parts that move (fader caps, switch caps,
lit LEDs, the display digits and the bender lever) are left out; the plugin draws those
from the sprites made here. Every control's place is written to build-ui/geometry.json.
"""
import base64, json, os, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import logo as gen

W, H = 2400, 830
PANEL_B = 430
KEY_T, KEY_B = 446, 800
CHEEK = 40
LEFT_END, MID_END = 330, 1922
RED = "#c8323c"; BLUE = "#2f8fd8"; WHITE = "#efeee9"
LOWEST_NOTE = 36          # 61 keys, C2..C7 in MIDI numbers 36..96

DEFS = '''<defs>
<linearGradient id="panelG" x1="0" y1="0" x2="0.3" y2="1"><stop offset="0" stop-color="#46464a"/><stop offset="1" stop-color="#353538"/></linearGradient>
<linearGradient id="cheekG" x1="0" y1="0" x2="1" y2="0"><stop offset="0" stop-color="#0c0c0d"/><stop offset="0.45" stop-color="#2a2a2c"/><stop offset="1" stop-color="#111"/></linearGradient>
<linearGradient id="capG" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#5a5a5e"/><stop offset="0.18" stop-color="#2a2a2c"/><stop offset="0.85" stop-color="#141415"/><stop offset="1" stop-color="#000"/></linearGradient>
<linearGradient id="slotG" x1="0" y1="0" x2="1" y2="0"><stop offset="0" stop-color="#050505"/><stop offset="1" stop-color="#1e1e1f"/></linearGradient>
<linearGradient id="whiteKey" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#cfcdc6"/><stop offset="0.06" stop-color="#f4f2ec"/><stop offset="0.93" stop-color="#fbfaf6"/><stop offset="0.97" stop-color="#e3e1da"/><stop offset="1" stop-color="#bdbbb3"/></linearGradient>
<linearGradient id="blackKey" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#111"/><stop offset="0.8" stop-color="#2b2b2d"/><stop offset="0.86" stop-color="#4a4a4d"/><stop offset="1" stop-color="#151516"/></linearGradient>
<linearGradient id="blackKeySide" x1="0" y1="0" x2="1" y2="0"><stop offset="0" stop-color="#000" stop-opacity="0.9"/><stop offset="0.15" stop-color="#000" stop-opacity="0"/><stop offset="0.85" stop-color="#000" stop-opacity="0"/><stop offset="1" stop-color="#000" stop-opacity="0.9"/></linearGradient>
<linearGradient id="lipShadow" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#000" stop-opacity="0.55"/><stop offset="1" stop-color="#000" stop-opacity="0"/></linearGradient>
<linearGradient id="btnW" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#fbfaf5"/><stop offset="0.8" stop-color="#e2e0d8"/><stop offset="1" stop-color="#b9b7ae"/></linearGradient>
<linearGradient id="btnO" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#ffc24a"/><stop offset="0.8" stop-color="#f0a11e"/><stop offset="1" stop-color="#c47c0c"/></linearGradient>
<linearGradient id="btnB" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#a9d6f8"/><stop offset="0.8" stop-color="#6fb4ea"/><stop offset="1" stop-color="#4a8fc6"/></linearGradient>
<linearGradient id="leverG" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#6a6a6e"/><stop offset="0.5" stop-color="#2a2a2c"/><stop offset="1" stop-color="#0d0d0e"/></linearGradient>
<radialGradient id="ledOn"><stop offset="0" stop-color="#fff2e6"/><stop offset="0.35" stop-color="#ff3b2a"/><stop offset="1" stop-color="#7a0a05"/></radialGradient>
<radialGradient id="glow"><stop offset="0" stop-color="#ff3020" stop-opacity="0.55"/><stop offset="1" stop-color="#ff3020" stop-opacity="0"/></radialGradient>
<filter id="shadow" x="-30%" y="-30%" width="160%" height="190%"><feDropShadow dx="0" dy="3" stdDeviation="2.2" flood-color="#000" flood-opacity="0.65"/></filter>
<filter id="softShadow" x="-10%" y="-10%" width="120%" height="140%"><feDropShadow dx="0" dy="2" stdDeviation="1.4" flood-color="#000" flood-opacity="0.5"/></filter>
<filter id="noise"><feTurbulence type="fractalNoise" baseFrequency="0.9" numOctaves="2" seed="3"/><feColorMatrix values="0 0 0 0 0.5  0 0 0 0 0.5  0 0 0 0 0.5  0 0 0 0.09 0"/><feComposite in2="SourceGraphic" operator="in"/></filter>
<filter id="segGlow" x="-50%" y="-50%" width="200%" height="200%"><feGaussianBlur stdDeviation="2.5" result="b"/><feMerge><feMergeNode in="b"/><feMergeNode in="SourceGraphic"/></feMerge></filter>
</defs>'''

SEG = {"0": "abcdef", "1": "bc", "2": "abged", "3": "abgcd", "4": "fgbc", "5": "afgcd", "6": "afedcg",
       "7": "abc", "8": "abcdefg", "9": "abcdfg", "-": "g", " ": ""}
SEG_RECTS = {"a": (4, 0, 18, 4), "b": (22, 4, 4, 18), "c": (22, 26, 4, 18), "d": (4, 44, 18, 4),
             "e": (0, 26, 4, 18), "f": (0, 4, 4, 18), "g": (4, 22, 18, 4)}


def render(static):
    o = []
    G = {"size": [W, H], "sliders": {}, "switches": {}, "buttons": {}, "leds": {}, "digits": [],
         "lowestNote": LOWEST_NOTE}

    def a(s): o.append(s)

    def text(x, y, s, size=13, fill=WHITE, anchor="middle", font="Barlow", ls=0.6, weight=600):
        a(f'<text x="{x}" y="{y}" font-family="{font}" font-size="{size}" fill="{fill}" text-anchor="{anchor}" '
          f'letter-spacing="{ls}" font-weight="{weight}">{s}</text>')

    def cap(x, cy, w, h):
        a(f'<g filter="url(#shadow)"><rect x="{x-w/2}" y="{cy-h/2}" width="{w}" height="{h}" rx="2.5" fill="url(#capG)"/></g>')
        a(f'<rect x="{x-w/2+2}" y="{cy-1}" width="{w-4}" height="2" fill="#f2f1ec"/>')

    def slider(pid, x, top, h, val, label, label2=None, ticks=11, tick_labels=None):
        if label2:
            text(x, top - 26, label, size=11.5); text(x, top - 13, label2, size=11.5)
        else:
            text(x, top - 13, label, size=11.5)
        for i in range(ticks):
            y = top + 6 + i * (h - 12) / (ticks - 1)
            wdt = 9 if (ticks != 11 or i % 5 == 0) else 6
            a(f'<rect x="{x-17-wdt}" y="{y-0.7}" width="{wdt}" height="1.4" fill="#d9d8d3"/>')
            if tick_labels:
                text(x + 22, y + 4, tick_labels[ticks - 1 - i], size=10, fill="#d9d8d3")
        a(f'<rect x="{x-3.5}" y="{top}" width="7" height="{h}" rx="3" fill="url(#slotG)"/>')
        # travel of the cap's centre: top+6 .. top+h-6
        G["sliders"][pid] = {"x": x, "top": top + 6, "bottom": top + h - 6, "capW": 26, "capH": 22,
                             "steps": ticks if tick_labels else 0}
        if not static:
            cap(x, top + 6 + (1 - val) * (h - 12), 26, 22)

    def switch(pid, x, top, h, up, l_top, l_bot, label):
        text(x, top - 13, label, size=11.5)
        text(x, top + 10, l_top, size=10, fill="#d9d8d3")
        text(x, top + h - 2, l_bot, size=10, fill="#d9d8d3")
        a(f'<rect x="{x-6}" y="{top+22}" width="12" height="{h-40}" rx="3" fill="#0a0a0b"/>')
        G["switches"][pid] = {"x": x, "up": top + 34, "down": top + h - 30, "w": 16, "h": 18,
                              "hit": [x - 22, top - 4, 44, h + 8]}
        if not static:
            cy = top + 34 if up else top + h - 30
            a(f'<g filter="url(#shadow)"><rect x="{x-8}" y="{cy-9}" width="16" height="18" rx="2" fill="url(#capG)"/></g>')

    def led(pid, x, y, on):
        G["leds"][pid] = [x, y]
        if on and not static:
            a(f'<circle cx="{x}" cy="{y}" r="11" fill="url(#glow)"/>')
            a(f'<circle cx="{x}" cy="{y}" r="3.6" fill="url(#ledOn)"/>')
        else:
            a(f'<circle cx="{x}" cy="{y}" r="3.6" fill="#4a1512" stroke="#1a0606" stroke-width="1"/>')

    def button(pid, x, y, w, h, kind="W"):
        G["buttons"][pid] = [x, y, w, h]
        a(f'<g filter="url(#softShadow)"><rect x="{x}" y="{y}" width="{w}" height="{h}" rx="3" fill="url(#btn{kind})"/></g>')
        a(f'<rect x="{x+2}" y="{y+1.5}" width="{w-4}" height="2" rx="1" fill="#fff" opacity="0.45"/>')

    def header(x0, x1, label, color=RED):
        a(f'<rect x="{x0}" y="48" width="{x1-x0}" height="26" fill="{color}"/>')
        text((x0 + x1) / 2, 67, label, size=17, ls=2.5, weight=600)

    a(DEFS)
    # ---------- cabinet ----------
    a(f'<rect x="0" y="0" width="{W}" height="{H}" rx="10" fill="#0e0e0f"/>')
    a(f'<rect x="{CHEEK}" y="0" width="{W-2*CHEEK}" height="{PANEL_B}" fill="url(#panelG)"/>')
    a(f'<rect x="{CHEEK}" y="0" width="{W-2*CHEEK}" height="{PANEL_B}" fill="#fff" filter="url(#noise)"/>')
    a(f'<rect x="{CHEEK}" y="0" width="{W-2*CHEEK}" height="36" fill="#2e2e31"/>')
    a(f'<rect x="{CHEEK}" y="36" width="{W-2*CHEEK}" height="2" fill="#1b1b1d"/>')
    a(f'<rect x="{CHEEK}" y="38" width="{W-2*CHEEK}" height="1" fill="#59595d"/>')
    for x, s in [(120, "POWER"), (300, "MEMORY PROTECT"), (560, "TAPE"), (1460, "MIDI"), (1620, "FUNCTION"),
                 (2050, "OUTPUT"), (2250, "PHONES")]:
        text(x, 24, s, size=11, fill="#bdbcb8", ls=1)
    for x in (LEFT_END, MID_END):
        a(f'<rect x="{x-1}" y="44" width="2" height="{PANEL_B-52}" fill="#8b8b8f" opacity="0.55"/>')

    # ---------- left block: name plate and volume ----------
    a(f'<rect x="{CHEEK+24}" y="52" width="{LEFT_END-CHEEK-48}" height="20" fill="#c9c9c6"/>')
    a(f'<rect x="{CHEEK+24}" y="78" width="{LEFT_END-CHEEK-48}" height="1.5" fill="#8b8b8f" opacity="0.6"/>')
    text(CHEEK + 30, 112, "BRIINO", size=15, anchor="start", fill="#d8d7d2", ls=3)
    text(CHEEK + 30, 130, "SYNTHESIZER SERIES", size=10, anchor="start", fill="#a9a8a4", ls=2)
    slider("volume", LEFT_END - 70, 156, 110, 0.75, "VOLUME")
    a(f'<rect x="{CHEEK+24}" y="300" width="{LEFT_END-CHEEK-48}" height="3" fill="{RED}"/>')

    # ---------- mid block: the sections ----------
    ST, SH = 118, 128
    sections = [
        ("LFO", [("s", "lfoRate", "RATE", None, .55), ("s", "lfoDelay", "DELAY", "TIME", .2)]),
        ("DCO", [("s", "dcoLfo", "LFO", None, .1), ("s", "dcoPwm", "PWM", None, .45),
                 ("w", "pwmMode", "LFO", "MAN", "PWM", True),
                 ("r", "RANGE"), ("v", "WAVE"), ("s", "sub", "SUB", "OSC", .6), ("s", "noise", "NOISE", None, 0)]),
        ("HPF", [("h", "hpf", "FREQ", None, 1 / 3)]),
        ("VCF", [("s", "vcfFreq", "FREQ", None, .62), ("s", "vcfRes", "RES", None, .3),
                 ("w", "envPolarity", "+", "−", "ENV", True),
                 ("s", "vcfEnv", "ENV", None, .4), ("s", "vcfLfo", "LFO", None, .05), ("s", "vcfKybd", "KYBD", None, .5)]),
        ("VCA", [("w", "vcaMode", "ENV", "GATE", "MODE", True), ("s", "vcaLevel", "LEVEL", None, .55)]),
        ("ENV", [("s", "envA", "A", None, .05), ("s", "envD", "D", None, .45), ("s", "envS", "S", None, .6),
                 ("s", "envR", "R", None, .35)]),
        ("CHORUS", [("c", "")]),
    ]
    widths = {"s": 50, "h": 60, "w": 44, "r": 118, "v": 80, "c": 120}
    pad = 14
    total = sum(sum(widths[c[0]] for c in cols) + 2 * pad for _, cols in sections)
    gapS = ((MID_END - 14) - (LEFT_END + 14) - total) / (len(sections) - 1)
    x = LEFT_END + 14
    for name, cols in sections:
        w = sum(widths[c[0]] for c in cols) + 2 * pad
        header(x, x + w, name)
        cx = x + pad
        for c in cols:
            cw = widths[c[0]]
            m = cx + cw / 2
            if c[0] == "s":
                slider(c[1], m + 4, ST + 12, SH, c[4], c[2], c[3])
            elif c[0] == "h":
                slider(c[1], m - 2, ST + 12, SH, c[4], c[2], c[3], ticks=4, tick_labels=["0", "1", "2", "3"])
            elif c[0] == "w":
                switch(c[1], m, ST + 12, SH, c[5], c[2], c[3], c[4])
            elif c[0] == "r":
                text(m, ST - 1, "RANGE", size=11.5)
                for i, lab in enumerate(["16'", "8'", "4'"]):
                    bx = cx + 6 + i * 36
                    led(f"range{i}", bx + 14, ST + 22, i == 1)
                    button(f"range{i}", bx, ST + 36, 28, 40, "W")
                    text(bx + 14, ST + 96, lab, size=11)
            elif c[0] == "v":
                text(m, ST - 1, "WAVE", size=11.5)
                for i, pid in enumerate(["pulse", "saw"]):
                    bx = cx + 6 + i * 36
                    led(pid, bx + 14, ST + 22, i == 1)
                    button(pid, bx, ST + 36, 28, 40, "W")
                    yy = ST + 96
                    if i == 0:
                        a(f'<path d="M{bx+4},{yy} V{yy-10} H{bx+14} V{yy} H{bx+24} V{yy-10}" fill="none" stroke="#e6e5e0" stroke-width="1.6"/>')
                    else:
                        a(f'<path d="M{bx+4},{yy} L{bx+14},{yy-10} V{yy} L{bx+24},{yy-10} V{yy}" fill="none" stroke="#e6e5e0" stroke-width="1.6"/>')
            elif c[0] == "c":
                for i, lab in enumerate(["OFF", "I", "II"]):
                    bx = cx + 4 + i * 38
                    led(f"chorus{i}", bx + 14, ST + 22, i == 2)
                    button(f"chorus{i}", bx, ST + 36, 28, 40, "O")
                    text(bx + 14, ST + 96, lab, size=12)
            cx += cw
        x += w + gapS

    # ---------- mid block: lower button row ----------
    BY = 318
    a(f'<rect x="{LEFT_END+14}" y="272" width="{MID_END-LEFT_END-28}" height="1.5" fill="#8b8b8f" opacity="0.5"/>')

    def btn_group(x0, ids, labels, kind, label_bar=None, bar_color=BLUE, w=30, step=38, lit=None):
        if label_bar:
            bw = step * (len(labels) - 1) + w
            a(f'<rect x="{x0}" y="{BY-30}" width="{bw}" height="16" fill="{bar_color}"/>')
            text(x0 + bw / 2, BY - 17.5, label_bar, size=12, ls=3)
        for i, lab in enumerate(labels):
            bx = x0 + i * step
            if lit is not None:
                led(ids[i], bx + w / 2, BY - 6 if not label_bar else BY - 2, lit[i])
            button(ids[i], bx, BY + 8, w, 44, kind)
            text(bx + w / 2, BY + 74, lab, size=11)

    GAP = 56
    xx = LEFT_END + 44
    btn_group(xx, ["keyTranspose", "transpose", "hold"], ["KEY", "TRANS", "HOLD"], "W", lit=[False, False, True])
    text(xx + 49, BY + 89, "TRANSPOSE", size=9.5, fill="#bdbcb8")
    xx += 2 * 38 + 30 + GAP
    btn_group(xx, ["group"], ["A-B"], "B", lit=[False]); xx += 30 + GAP
    btn_group(xx, [f"bank{i}" for i in range(8)], [str(i) for i in range(1, 9)], "B", label_bar="BANK",
              lit=[i == 0 for i in range(8)]); xx += 7 * 38 + 30 + GAP
    a(f'<rect x="{xx}" y="{BY-6}" width="78" height="64" rx="4" fill="#0b0b0c" stroke="#262628" stroke-width="2"/>')
    a(f'<rect x="{xx+6}" y="{BY}" width="66" height="52" rx="2" fill="#240505"/>')
    G["display"] = [xx + 6, BY, 66, 52]

    def digit(dx, dy, ch, s):
        G["digits"].append([dx, dy, s])
        on = "" if static else SEG[ch]
        g = []
        for k, (sx, sy, sw, sh) in SEG_RECTS.items():
            col = "#ff3322" if k in on else "#2c0705"
            g.append(f'<rect x="{dx+sx*s-(sy*0.12)}" y="{dy+sy*s}" width="{sw*s}" height="{sh*s}" rx="1.2" fill="{col}"/>')
        a('<g filter="url(#segGlow)">' + "".join(g) + '</g>')
    digit(xx + 16, BY + 3, "1", 0.95)
    digit(xx + 44, BY + 3, "6", 0.95)
    text(xx + 39, BY + 74, "PATCH", size=11)
    xx += 78 + GAP
    btn_group(xx, [f"patch{i}" for i in range(8)], [str(i) for i in range(1, 9)], "B", label_bar="PATCH NUMBER",
              lit=[i == 5 for i in range(8)]); xx += 7 * 38 + 30 + GAP
    btn_group(xx, ["manual", "write"], ["MANUAL", "WRITE"], "W", w=34, step=46, lit=[False, False]); xx += 46 + 34 + GAP
    btn_group(xx, ["save", "verify", "load"], ["SAVE", "VERIFY", "LOAD"], "O", w=30, step=40, label_bar="TAPE",
              bar_color="#7a7a7e")

    # ---------- right block: logo ----------
    a(f'<rect x="{MID_END+1}" y="48" width="{W-CHEEK-MID_END-1}" height="26" fill="{BLUE}"/>')
    total_w, paths, extras = gen.build(lambda x, Wd: gen.ii_hairfoot(x, Wd, 2.0), None)
    lw = W - CHEEK - MID_END - 90
    sc = lw / total_w
    lx, ly = MID_END + 45, 236
    a(f'<defs><clipPath id="lc"><rect x="-5" y="0" width="{total_w+10}" height="{gen.H}"/></clipPath></defs>')
    g = "".join(f'<path d="{p}"/>' for p in paths) + "".join(f'<path d="{p}" stroke-width="{1.7/sc}"/>' for p, w in extras)
    a(f'<g transform="translate({lx},{ly}) scale({sc})"><g clip-path="url(#lc)" fill="none" stroke="{WHITE}" '
      f'stroke-width="{gen.S}" stroke-linecap="butt" stroke-linejoin="miter" stroke-miterlimit="10">{g}</g></g>')
    lb = ly + gen.H * sc
    a(f'<rect x="{MID_END+1}" y="{lb+16}" width="{W-CHEEK-MID_END-1}" height="6" fill="{BLUE}"/>')
    a(f'<text x="{lx + lw/2}" y="{lb+48}" fill="{WHITE}" font-family="Michroma" font-size="10.5" text-anchor="middle" '
      f'textLength="{lw*0.96}" lengthAdjust="spacing" stroke="{WHITE}" stroke-width="0.4">PROGRAMMABLE POLYPHONIC SYNTHESIZER</text>')

    # ---------- panel front lip ----------
    a(f'<rect x="{CHEEK}" y="{PANEL_B}" width="{W-2*CHEEK}" height="{KEY_T-PANEL_B}" fill="#19191a"/>')
    a(f'<rect x="{CHEEK}" y="{PANEL_B}" width="{W-2*CHEEK}" height="1.5" fill="#6a6a6e"/>')

    # ---------- bender block ----------
    KX0 = 300
    a(f'<rect x="{CHEEK}" y="{KEY_T}" width="{KX0-CHEEK-6}" height="{KEY_B-KEY_T}" fill="url(#panelG)"/>')
    a(f'<rect x="{CHEEK}" y="{KEY_T}" width="{KX0-CHEEK-6}" height="{KEY_B-KEY_T}" fill="#fff" filter="url(#noise)"/>')
    text(CHEEK + 18, KEY_T + 26, "BENDER", size=11.5, anchor="start", ls=1.5)
    a(f'<rect x="{CHEEK+16}" y="{KEY_T+32}" width="{KX0-CHEEK-40}" height="2" fill="{RED}"/>')
    for i, (pid, lab, v) in enumerate([("bendDco", "DCO", .3), ("bendVcf", "VCF", .0), ("bendLfo", "LFO", .5)]):
        sx = CHEEK + 52 + i * 60
        for k in range(6):
            y = KEY_T + 66 + k * 16
            a(f'<rect x="{sx-20}" y="{y-0.6}" width="6" height="1.2" fill="#d9d8d3"/>')
        a(f'<rect x="{sx-3}" y="{KEY_T+58}" width="6" height="96" rx="3" fill="url(#slotG)"/>')
        G["sliders"][pid] = {"x": sx, "top": KEY_T + 64, "bottom": KEY_T + 148, "capW": 22, "capH": 18, "steps": 0}
        if not static:
            cap(sx, KEY_T + 64 + (1 - v) * 84, 22, 18)
        text(sx, KEY_T + 174, lab, size=11)
    led("lfoTrig", CHEEK + 52, KEY_T + 198, False)
    button("lfoTrig", CHEEK + 34, KEY_T + 208, 36, 26, "W")
    text(CHEEK + 52, KEY_T + 252, "LFO TRIG", size=10)
    lvx, lvy = CHEEK + 150, KEY_T + 262
    a(f'<rect x="{lvx-80}" y="{lvy-10}" width="160" height="20" rx="10" fill="#0a0a0b" stroke="#2b2b2e"/>')
    G["lever"] = {"x": lvx, "y": lvy, "travel": 64, "hit": [lvx - 100, lvy - 20, 200, 110]}
    if not static:
        a(f'<g filter="url(#shadow)"><rect x="{lvx-7}" y="{lvy-6}" width="14" height="66" rx="3" fill="url(#leverG)"/>'
          f'<rect x="{lvx-24}" y="{lvy+52}" width="48" height="22" rx="6" fill="url(#leverG)"/></g>')
    text(lvx - 92, lvy + 5, "−", size=16, anchor="end")
    text(lvx + 92, lvy + 5, "+", size=16, anchor="start")

    # ---------- keyboard: 61 keys ----------
    KX1 = W - CHEEK - 4
    nW = 36
    kw = (KX1 - KX0) / nW
    a(f'<rect x="{KX0-6}" y="{KEY_T}" width="{KX1-KX0+10}" height="{KEY_B-KEY_T+8}" fill="#060606"/>')
    whites, blacks = [], []
    for i in range(nW):
        x = KX0 + i * kw
        whites.append([x + 1, KEY_T, kw - 2, KEY_B - KEY_T])
        a(f'<rect x="{x+1}" y="{KEY_T}" width="{kw-2}" height="{KEY_B-KEY_T}" rx="3" fill="url(#whiteKey)"/>')
        a(f'<rect x="{x+kw-1.5}" y="{KEY_T}" width="1" height="{KEY_B-KEY_T-4}" fill="#9a988f" opacity="0.6"/>')
    BLK = {0: -0.08, 1: 0.08, 3: -0.1, 4: 0, 5: 0.1}
    bh = (KEY_B - KEY_T) * 0.62
    bw = kw * 0.58
    for i in range(nW - 1):
        n = i % 7
        if n in BLK:
            cx = KX0 + (i + 1) * kw + BLK[n] * kw
            x = cx - bw / 2
            blacks.append([x, KEY_T - 2, bw, bh])
            a(f'<g filter="url(#shadow)"><rect x="{x}" y="{KEY_T-2}" width="{bw}" height="{bh}" rx="2.5" fill="url(#blackKey)"/></g>')
            a(f'<rect x="{x}" y="{KEY_T-2}" width="{bw}" height="{bh}" rx="2.5" fill="url(#blackKeySide)"/>')
            a(f'<rect x="{x+3}" y="{KEY_T+8}" width="{bw-6}" height="{bh*0.72}" rx="2" fill="#fff" opacity="0.05"/>')
    G["whiteKeys"], G["blackKeys"] = whites, blacks
    a(f'<rect x="{CHEEK}" y="{KEY_T}" width="{W-2*CHEEK}" height="26" fill="url(#lipShadow)"/>')

    for cx in (0, W - CHEEK):
        a(f'<rect x="{cx}" y="0" width="{CHEEK}" height="{H}" rx="8" fill="url(#cheekG)"/>')
    a(f'<rect x="{CHEEK}" y="{KEY_B+8}" width="{W-2*CHEEK}" height="{H-KEY_B-8}" fill="#121213"/>')
    a(f'<rect x="{CHEEK}" y="{KEY_B+8}" width="{W-2*CHEEK}" height="1.5" fill="#3a3a3d"/>')

    svg = f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {W} {H}" width="{W}" height="{H}">' + "".join(o) + '</svg>'
    return svg, G


def sprite(kind):
    """Moving parts, on a transparent ground, centred in their box."""
    if kind == "cap":       # 26 x 22, box 40 x 40
        body = ('<g filter="url(#shadow)"><rect x="7" y="9" width="26" height="22" rx="2.5" fill="url(#capG)"/></g>'
                '<rect x="9" y="19" width="22" height="2" fill="#f2f1ec"/>')
        box = (40, 40)
    elif kind == "capSmall":  # 22 x 18, box 36 x 36
        body = ('<g filter="url(#shadow)"><rect x="7" y="9" width="22" height="18" rx="2.5" fill="url(#capG)"/></g>'
                '<rect x="9" y="17" width="18" height="2" fill="#f2f1ec"/>')
        box = (36, 36)
    elif kind == "switch":  # 16 x 18, box 30 x 30
        body = '<g filter="url(#shadow)"><rect x="7" y="6" width="16" height="18" rx="2" fill="url(#capG)"/></g>'
        box = (30, 30)
    else:                   # lever: pivot at (40, 16) of an 80 x 100 box
        body = ('<g filter="url(#shadow)"><rect x="33" y="10" width="14" height="66" rx="3" fill="url(#leverG)"/>'
                '<rect x="16" y="68" width="48" height="22" rx="6" fill="url(#leverG)"/></g>')
        box = (80, 100)
    return (f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {box[0]} {box[1]}" width="{box[0]}" height="{box[1]}">'
            f'{DEFS}{body}</svg>')


def page(svg):
    f1 = base64.b64encode(open(os.path.join(HERE, "Michroma.ttf"), "rb").read()).decode()
    f2 = base64.b64encode(open(os.path.join(HERE, "Barlow.ttf"), "rb").read()).decode()
    style = (f"<style>@font-face{{font-family:Michroma;src:url(data:font/ttf;base64,{f1})}}"
             f"@font-face{{font-family:Barlow;src:url(data:font/ttf;base64,{f2})}}"
             "body{margin:0;background:transparent}svg{display:block}</style>")
    return f"<html><head>{style}</head><body>{svg}</body></html>"


if __name__ == "__main__":
    out = os.path.join(HERE, "build-ui")
    os.makedirs(out, exist_ok=True)
    design, _ = render(False)
    static, geo = render(True)
    open(os.path.join(out, "design.html"), "w").write(page(design))
    open(os.path.join(out, "static.html"), "w").write(page(static))
    for k in ("cap", "capSmall", "switch", "lever"):
        open(os.path.join(out, f"{k}.html"), "w").write(page(sprite(k)))
    json.dump(geo, open(os.path.join(out, "geometry.json"), "w"), indent=1)
    print("wrote", out)
