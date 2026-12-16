# The Briino-106 wordmark: hand-drawn strokes (cap height 100), the two I's joined by a hairline foot.
import base64, sys
H = 100.0
S = 19.0           # stroke width
h = S / 2
y0, y1 = h, H - h  # centreline top/bottom
ym = H * 0.5
GAP = 20

def B(x, W, r=15):
    xr1 = x + W - h - 6
    xr2 = x + W - h
    x0 = x + h
    return (f"M{x0},{H+20} V{y0} H{xr1-r} A{r},{r} 0 0 1 {xr1},{y0+r} V{ym-r} A{r},{r} 0 0 1 {xr1-r},{ym} H{x0} "
            f"M{x0-h},{ym} H{xr2-r} A{r},{r} 0 0 1 {xr2},{ym+r} V{y1-r} A{r},{r} 0 0 1 {xr2-r},{y1} H{x0-h}")

def R(x, W, r=15):
    xr = x + W - h
    x0 = x + h
    return (f"M{x0},{H+20} V{y0} H{xr-r} A{r},{r} 0 0 1 {xr},{y0+r} V{ym-r} A{r},{r} 0 0 1 {xr-r},{ym} H{x0-h} "
            f"M{x+W*0.48},{ym} L{xr+4},{H+12}")

def N(x, W):
    x0, xr = x + h, x + W - h
    return f"M{x0},{H+20} V{y0-2} L{xr},{y1+2} V-20"

def O(x, W, r=30):
    x0, xr = x + h, x + W - h
    return (f"M{x0+r},{y0} H{xr-r} A{r},{r} 0 0 1 {xr},{y0+r} V{y1-r} A{r},{r} 0 0 1 {xr-r},{y1} "
            f"H{x0+r} A{r},{r} 0 0 1 {x0},{y1-r} V{y0+r} A{r},{r} 0 0 1 {x0+r},{y0} Z")

def dash(x, W):
    return f"M{x},{ym} H{x+W}"

def one(x, W):
    xr = x + W - h
    return f"M{xr},{H+20} V{y0} H{xr-h-22}"

def six(x, W, r=24):
    x0, xr = x + h, x + W - h
    yt = ym - 6
    return (f"M{xr},{y0} H{x0+r} A{r},{r} 0 0 0 {x0},{y0+r} V{y1-r} A{r},{r} 0 0 0 {x0+r},{y1} H{xr-r} "
            f"A{r},{r} 0 0 0 {xr},{y1-r} V{yt+r} A{r},{r} 0 0 0 {xr-r},{yt} H{x0}")

# ---- the "II that reads as U" variants ----
def ii_split(x, W, gap=7, r=30):
    """Two hooked I's: a U with a slit at the bottom centre."""
    x0, xr = x + h, x + W - h
    c = x + W / 2
    return (f"M{x0},-20 V{y1-r} A{r},{r} 0 0 0 {x0+r},{y1} H{c-gap/2} "
            f"M{xr},-20 V{y1-r} A{r},{r} 0 0 1 {xr-r},{y1} H{c+gap/2}")

def ii_hair(x, W):
    return ii_split(x, W, gap=3)

def ii_hairfoot(x, W, w=2.0):
    x0, xr = x + h, x + W - h
    return (f"M{x0},-20 V{H} M{xr},-20 V{H}", f"M{x0},{H-w/2} H{xr}", w)

def ii_bar(x, W):
    """Two straight I's, joined by a thin foot, read as U."""
    x0, xr = x + h, x + W - h
    return (f"M{x0},-20 V{H} M{xr},-20 V{H}", f"M{x0},{H-3.5} H{xr}")

def ii_square(x, W, gap=10):
    """Square-cornered L + mirrored L: ⌊⌋"""
    x0, xr = x + h, x + W - h
    c = x + W / 2
    return f"M{x0},-20 V{y1} H{c-gap/2} M{xr},-20 V{y1} H{c+gap/2}"

def build(ii, colors):
    layout = [(B, 112), (R, 112), (ii, 118), (N, 118), (O, 128), (dash, 50), (one, 52), (O, 108), (six, 108)]
    x = 0
    paths, extras = [], []
    for i, (f, W) in enumerate(layout):
        if f is dash:
            x += 4
        p = f(x, W)
        if isinstance(p, tuple):
            paths.append(p[0]); extras.append((p[1], p[2] if len(p) > 2 else 7))
        else:
            paths.append(p)
        x += W + (GAP if f not in (dash,) else GAP + 4)
    total = x - GAP
    return total, paths, extras

def svg(ii, fg="#f1f0ec", bg="#3b3b3d", sub=True, stripes=True, scale=1.0):
    total, paths, extras = build(ii, None)
    padx, pady = 70, 70
    Wd = total + 2 * padx
    Hd = H + 2 * pady + (40 if sub else 0)
    clip = f'<clipPath id="c"><rect x="-5" y="0" width="{total+10}" height="{H}"/></clipPath>'
    g = "".join(f'<path d="{p}"/>' for p in paths)
    e = "".join(f'<path d="{p}" stroke-width="{w}"/>' for p, w in extras)
    out = [f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {Wd} {Hd}" width="{Wd*scale}" height="{Hd*scale}">',
           f'<defs>{clip}</defs><rect width="{Wd}" height="{Hd}" fill="{bg}"/>']
    if stripes:
        out.append(f'<rect x="0" y="22" width="{Wd}" height="16" fill="#2f8fd8"/>')
        out.append(f'<rect x="0" y="{pady+H+18}" width="{Wd}" height="6" fill="#2f8fd8"/>')
    out.append(f'<g transform="translate({padx},{pady})" clip-path="url(#c)" fill="none" stroke="{fg}" '
               f'stroke-width="{S}" stroke-linecap="butt" stroke-linejoin="miter" stroke-miterlimit="10">{g}{e}</g>')
    if sub:
        out.append(f'<text x="{Wd/2}" y="{pady+H+58}" fill="{fg}" font-family="Michroma" font-size="17" stroke="{fg}" stroke-width="0.7" '
                   f'text-anchor="middle" textLength="{total*0.82}" lengthAdjust="spacing">PROGRAMMABLE POLYPHONIC SYNTHESIZER</text>')
    out.append('</svg>')
    return "".join(out)

