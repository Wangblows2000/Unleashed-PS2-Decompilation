#!/usr/bin/env python3
"""Pixel probes for the pvrtest scene (tests/pvr/pvrtest.c draw_scene), 640x480 framebuffer capture.

Usage: check.py build-pvr/run/last.png      -> one line per check, exit 1 on any failure.
GS 640x448 maps to PVR 640x480: each test cell is 160x160 in the capture. Colours are RGB565 (max 248/252).
Values were pinned from a visually verified capture; each check states what a correct render shows.
"""
import sys
from PIL import Image

TOL = 28


def near(c, ref, tol=TOL):
    return all(abs(a - b) <= tol for a, b in zip(c, ref))


def is_red(c): return c[0] > 200 and c[1] < 48 and c[2] < 48
def is_green(c): return c[1] > 200 and c[0] < 48 and c[2] < 48
def is_blue(c): return c[2] > 200 and c[0] < 48 and c[1] < 48
def is_yellow(c): return c[0] > 200 and c[1] > 200 and c[2] < 48
def is_white(c): return min(c) > 220
def is_orange(c): return c[0] > 200 and 60 < c[1] < 150 and c[2] < 48
def is_bg(c): return near(c, (80, 80, 80), 8)


def region(im, x0, y0, x1, y1, step=2):
    return [im.getpixel((x, y)) for y in range(y0, y1, step) for x in range(x0, x1, step)]


def frac(px, f):
    return sum(1 for c in px if f(c)) / float(len(px))


def hue_bins(px):
    bins = set()
    for r, g, b in px:
        mx, mn = max(r, g, b), min(r, g, b)
        if mx < 100 or mx - mn < 60:
            continue
        if mx == r: h = ((g - b) / (mx - mn)) % 6
        elif mx == g: h = (b - r) / (mx - mn) + 2
        else: h = (r - g) / (mx - mn) + 4
        bins.add(int(h * 2))   # 12 bins
    return len(bins)


def main():
    im = Image.open(sys.argv[1]).convert('RGB')
    assert im.size == (640, 480), im.size
    P = im.getpixel
    checks = [
        ('(0,0) Gouraud strip: red/blue/green/yellow corners', is_red(P((15, 15))) and is_blue(P((15, 145))) and is_green(P((145, 15))) and is_yellow(P((145, 145)))),
        ('(1,0) CT32 UV sprite: orange/white checker', frac(region(im, 175, 10, 305, 150), is_orange) > 0.3 and frac(region(im, 175, 10, 305, 150), is_white) > 0.3),
        ('(2,0) STQ perspective quad: trapezoid (bg at top-left, texture at bottom)', is_bg(P((335, 15))) and (is_white(P((400, 140))) or is_orange(P((400, 140)))) and frac(region(im, 330, 100, 470, 150), is_orange) > 0.2),
        ('(3,0) T8 + 256-colour CLUT: rainbow (>= 6 hue bins)', hue_bins(region(im, 490, 10, 630, 150)) >= 6),
        ('(0,1) T4 + 16-colour CLUT: red / orange / purple cells', is_red(P((32, 187))) and is_orange(P((68, 187))) and near(P((32, 292)), (128, 0, 248))),
        ('(1,1) blends: 50% red, additive red, 50% green, additive green', near(P((195, 190)), (176, 40, 40)) and near(P((195, 240)), (248, 132, 136)) and near(P((270, 190)), (80, 212, 80)) and is_white(P((270, 240)))),
        # GS Y 157.3..197.3 and 253.3..293.3 -> PVR 168.6..211.4 and 271.4..314.3
        ('(1,1) two layers: second context, destination alpha: green disc in red', is_green(P((310, 190))) and is_red(P((303, 170))) and is_red(P((316, 209)))),
        # GS Y 205.3..245.3 -> PVR 220..262.9
        ('(1,1) two layers, the second by its own alpha: half red over the green disc and its magenta corners', near(P((310, 241)), (128, 124, 0), 14) and near(P((303, 224)), (248, 0, 124), 14) and near(P((316, 259)), (248, 0, 124), 14)),
        ('(1,1) two layers over a translucent sprite: the same', is_green(P((310, 293))) and is_red(P((303, 273))) and is_red(P((316, 312)))),
        ('(2,1) alpha test GEQUAL: green disc on blue', is_green(P((400, 240))) and is_blue(P((340, 180)))),
        ('(2,1) states that can write no pixel: nothing drawn, refused before the vertices', all(is_blue(P((332, 169 + 32 * k))) for k in range(4))),
        # planes cross at the cell centre (x = 560): checker (white present) left of it, plain orange right of it
        ('(3,1) depth calibration: STQ checker left half, non-STQ orange right half', frac(region(im, 490, 175, 552, 310), is_white) > 0.2
         and frac(region(im, 568, 175, 630, 310), is_white) == 0 and frac(region(im, 568, 175, 630, 310), is_orange) > 0.95),
        ('(0,2) original SVR T8/T4 textures present', frac(region(im, 10, 330, 155, 470), lambda c: not is_bg(c)) > 0.05),
        ('(1,2) render-to-texture: pass 0 triangle, pass 1 yellow square', is_yellow(P((290, 345))) and not is_bg(P((200, 400))) and not is_blue(P((200, 400)))),
        ('(2,2) framebuffer-sourced copy of cell (0,0)',
         sum(abs(a - b) for pa, pb in zip(region(im, 330, 330, 470, 470, 4), region(im, 10, 10, 150, 150, 4)) for a, b in zip(pa, pb)) / (3.0 * len(region(im, 330, 330, 470, 470, 4))) < 12),
        ('(3,2) 2D order: red, translucent blue over red, green on top', is_red(P((520, 350))) and is_green(P((570, 420))) and near(P((520, 380)), (120, 0, 128))),
        ('(3,2) depth-tested overlay without depth write over the translucent blue', is_yellow(P((622, 458)))),
        ('(3,2) 2D STQ sprite (Q 1) depth-tested over a nearer plane: green over blue', frac(region(im, 606, 331, 624, 341), lambda c: c[1] > c[0] + 40 and c[1] > c[2] + 40) > 0.8),
        # (1,2) bottom: GS Y 390.7..442.7 -> PVR 418..474
        ('(1,2) Z beyond the Z24 maximum stored clamped: GEQUAL 2D STQ sprite at the maximum drawn over it', is_blue(P((168, 424)))
         and frac(region(im, 180, 432, 220, 460), lambda c: c[1] > c[0] + 40 and c[1] > c[2] + 40) > 0.8),
        ('(1,2) TEST.ZTE 0 writes no Z: GEQUAL sprite behind its Z drawn', is_red(P((250, 424))) and frac(region(im, 260, 432, 300, 460), is_green) > 0.8),
    ]
    bad = 0
    for name, ok in checks:
        print('%s %s' % ('PASS' if ok else 'FAIL', name))
        bad += not ok
    print('%d/%d checks passed' % (len(checks) - bad, len(checks)))
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
