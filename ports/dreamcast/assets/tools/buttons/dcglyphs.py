#!/usr/bin/env python3
"""Original procedural Dreamcast controller glyphs (no game art, no system fonts: letters are stroke polylines),
rendered deterministically with 8x supersampling. draw(kind, w, h, style) -> uint8 RGBA (h, w, 4), alpha 0..255.

kinds : A B X Y (face buttons, DC colours A red / B blue / X yellow / Y green), L R (analogue triggers),
        START, DPAD, STICK (analogue thumb pad)
style : 'icon' (coloured, dark bezel like the PS2 icons it replaces) or 'mono' (white, for font atlases: the
        text renderer tints glyphs with the run colour, so font glyphs stay white + alpha like the originals)."""
import math
import numpy as np
from PIL import Image, ImageDraw

SS = 8
FACE = {'A': (214, 34, 44), 'B': (34, 96, 214), 'X': (240, 190, 24), 'Y': (34, 160, 70)}

def _arc(cx, cy, rx, ry, a0, a1, n=10):
    return [(cx + rx * math.cos(math.radians(a0 + (a1 - a0) * i / n)), cy + ry * math.sin(math.radians(a0 + (a1 - a0) * i / n))) for i in range(n + 1)]

# letters in a unit box (x right, y down); each letter = list of polylines
LET = {
    'A': [[(0.12, 1.0), (0.5, 0.0), (0.88, 1.0)], [(0.27, 0.64), (0.73, 0.64)]],
    'B': [[(0.22, 0.0), (0.22, 1.0)], [(0.22, 0.0), (0.55, 0.0)] + _arc(0.55, 0.24, 0.22, 0.24, -90, 90) + [(0.22, 0.48)],
          [(0.22, 0.48), (0.6, 0.48)] + _arc(0.6, 0.74, 0.24, 0.26, -90, 90) + [(0.22, 1.0)]],
    'X': [[(0.16, 0.0), (0.84, 1.0)], [(0.84, 0.0), (0.16, 1.0)]],
    'Y': [[(0.14, 0.0), (0.5, 0.5), (0.86, 0.0)], [(0.5, 0.5), (0.5, 1.0)]],
    'L': [[(0.25, 0.0), (0.25, 1.0), (0.82, 1.0)]],
    'R': [[(0.22, 1.0), (0.22, 0.0), (0.56, 0.0)] + _arc(0.56, 0.25, 0.24, 0.25, -90, 90) + [(0.22, 0.5)], [(0.46, 0.5), (0.82, 1.0)]],
    'S': [_arc(0.5, 0.25, 0.34, 0.25, -25, -270, 14) + _arc(0.5, 0.75, 0.34, 0.25, -90, 155, 14)],
    'T': [[(0.08, 0.0), (0.92, 0.0)], [(0.5, 0.0), (0.5, 1.0)]],
}

def _stroke(d, pts, w, fill):
    d.line(pts, fill=fill, width=max(1, int(round(w))), joint='curve')
    r = w / 2
    for x, y in (pts[0], pts[-1]): d.ellipse([x - r, y - r, x + r, y + r], fill=fill)

def _text(d, s, x0, y0, cw, ch, gap, w, fill):
    for i, c in enumerate(s):
        ox = x0 + i * (cw + gap)
        for pl in LET[c]: _stroke(d, [(ox + px * cw, y0 + py * ch) for px, py in pl], w, fill)

def _glaze(im, shape, box, fill, **kw):
    """translucent highlight composited OVER the drawing (ImageDraw alone would replace the pixels' alpha)"""
    lay = Image.new('RGBA', im.size, (0, 0, 0, 0)); getattr(ImageDraw.Draw(lay), shape)(box, fill=fill, **kw)
    im.alpha_composite(lay)

def _finish(im, w, h):
    return np.asarray(im.resize((w, h), Image.BOX), np.uint8).copy()

def draw(kind, w, h, style='icon'):
    kind, _, arg = kind.partition(':')          # STICK:<dx>[/<dy>] = thumb cap tilted by dx, dy * size (animation frames)
    W, H = w * SS, h * SS
    im = Image.new('RGBA', (W, H), (0, 0, 0, 0)); d = ImageDraw.Draw(im)
    s = min(W, H); cx, cy = W / 2, H / 2
    if kind in FACE:
        r = s * 0.48
        if style == 'mono':
            ring = s * 0.085
            d.ellipse([cx - r, cy - r, cx + r, cy + r], fill=(255, 255, 255, 255))
            d.ellipse([cx - r + ring, cy - r + ring, cx + r - ring, cy + r - ring], fill=(0, 0, 0, 0))
            lw, lh = s * 0.40, s * 0.44
            _text(d, kind, cx - lw / 2, cy - lh / 2, lw, lh, 0, s * 0.10, (255, 255, 255, 255))
        else:
            col = FACE[kind]
            d.ellipse([cx - r, cy - r, cx + r, cy + r], fill=(22, 22, 26, 255))                    # bezel
            ri = r * 0.80
            d.ellipse([cx - ri, cy - ri, cx + ri, cy + ri], fill=col + (255,))
            hl = tuple(min(255, c + 70) for c in col)                                              # top highlight
            _glaze(im, 'ellipse', [cx - ri * 0.72, cy - ri * 0.86, cx + ri * 0.72, cy - ri * 0.05], hl + (70,))
            lw, lh = ri * 0.95, ri * 1.05
            ink = (40, 30, 0, 255) if kind == 'X' else (255, 255, 255, 255)
            _text(d, kind, cx - lw / 2, cy - lh / 2, lw, lh, 0, ri * 0.24, ink)
    elif kind in ('L', 'R'):
        pad = H * 0.06
        box = [pad, pad, W - pad, H - pad]
        fill = (255, 255, 255, 255) if style == 'mono' else (34, 34, 38, 255)
        d.rounded_rectangle(box, radius=(H - 2 * pad) * 0.45, fill=fill)
        if style != 'mono':
            _glaze(im, 'rounded_rectangle', [pad * 2, pad * 2, W - pad * 2, H * 0.48], (120, 120, 130, 90), radius=H * 0.2)
        lh = (H - 2 * pad) * 0.66; lw = lh * 0.7
        ink = (0, 0, 0, 0) if style == 'mono' else (255, 255, 255, 255)
        _text(d, kind, cx - lw / 2, cy - lh / 2, lw, lh, 0, lh * 0.2, ink)
    elif kind == 'START':
        r = min(W, H * 0.62) * 0.40
        by = H * 0.34
        d.ellipse([cx - r, by - r, cx + r, by + r], fill=(22, 22, 26, 255))
        d.ellipse([cx - r * 0.72, by - r * 0.72, cx + r * 0.72, by + r * 0.72], fill=(120, 120, 128, 255))
        ch = H * 0.26; cw = min(ch * 0.62, W / 6.2); gap = cw * 0.22
        tw = 5 * cw + 4 * gap
        _text(d, 'START', cx - tw / 2, H * 0.70, cw, ch, gap, max(SS * 1.1, ch * 0.2), (255, 255, 255, 255))
    elif kind == 'DPAD':
        a = s * 0.47; t = s * 0.17
        for box in ([cx - t, cy - a, cx + t, cy + a], [cx - a, cy - t, cx + a, cy + t]):
            d.rounded_rectangle(box, radius=t * 0.5, fill=(22, 22, 26, 255))
        t2 = t * 0.62; a2 = a * 0.9
        for box in ([cx - t2, cy - a2, cx + t2, cy + a2], [cx - a2, cy - t2, cx + a2, cy + t2]):
            d.rounded_rectangle(box, radius=t2 * 0.5, fill=(110, 110, 118, 255))
        d.ellipse([cx - t2 * 0.6, cy - t2 * 0.6, cx + t2 * 0.6, cy + t2 * 0.6], fill=(60, 60, 66, 255))
    elif kind == 'STICK' and style == 'mono':      # top view of the thumb cap: ring + grip dot (white, tinted)
        r = s * 0.47; ring = max(SS * 1.2, s * 0.13)
        d.ellipse([cx - r, cy - r, cx + r, cy + r], fill=(255, 255, 255, 255))
        d.ellipse([cx - r + ring, cy - r + ring, cx + r - ring, cy + r - ring], fill=(0, 0, 0, 0))
        r4 = s * 0.17
        d.ellipse([cx - r4, cy - r4, cx + r4, cy + r4], fill=(255, 255, 255, 255))
    elif kind == 'STICK':
        r = s * 0.48
        d.ellipse([cx - r, cy - r, cx + r, cy + r], fill=(22, 22, 26, 255))                       # gate
        dx, dy = ([float(q) * s for q in arg.split('/')] + [0.0, 0.0])[:2] if arg else (0.0, 0.0); r2 = r * 0.78
        tx = min(max(cx + dx, r2), W - r2)                                                          # tilted cap
        ty = min(max(cy + dy, r2), H - r2)
        d.ellipse([tx - r2, ty - r2, tx + r2, ty + r2], fill=(150, 150, 158, 255))
        r3 = r * 0.52
        d.ellipse([tx - r3, ty - r3, tx + r3, ty + r3], fill=(100, 100, 108, 255))
        _glaze(im, 'ellipse', [tx - r3 * 0.8, ty - r3 * 0.95, tx + r3 * 0.6, ty - r3 * 0.1], (190, 190, 198, 120))
    else:
        raise ValueError(kind)
    return _finish(im, w, h)

if __name__ == '__main__':   # preview sheet: python3 dcglyphs.py out.png
    import sys
    tiles = [(k, st, (20, 20)) for k in 'ABXY' for st in ('icon', 'mono')] + [('L', 'icon', (32, 16)), ('R', 'icon', (32, 16)),
             ('START', 'icon', (24, 20)), ('DPAD', 'icon', (21, 21)), ('STICK', 'icon', (25, 24)), ('A', 'icon', (50, 50))]
    sheet = Image.new('RGBA', (len(tiles) * 56, 60), (60, 60, 110, 255))
    for i, (k, st, (w, h)) in enumerate(tiles):
        sheet.alpha_composite(Image.fromarray(draw(k, w, h, st), 'RGBA'), (i * 56 + 3, 5))
    sheet.resize((sheet.width * 3, sheet.height * 3), Image.NEAREST).save(sys.argv[1])
