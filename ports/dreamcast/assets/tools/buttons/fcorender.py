#!/usr/bin/env python3
"""Render .fco messages with their .fte atlas (verification only: build-buttons/ PNGs, never tracked).
glyph_boxes(fte, texsizes) -> per glyph (tex, x0, y0, x1, y1) in pixels (None for spaces, with the advance in x1).
render_cell(codes, boxes, atlases) -> RGBA image (code 0 = line break)."""
import os, sys
from PIL import Image
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import fcofte

def glyph_boxes(fte):
    out = []
    for t, l, tp, r, b in fte['glyphs']:
        _, w, h = fte['tex'][t]
        x0, y0, x1, y1 = l * w, tp * h, r * w, b * h
        if y1 - y0 < 0.5: out.append((t, None, None, x1 - x0, None))
        else: out.append((t, int(round(x0)), int(round(y0)), int(round(x1)), int(round(y1))))
    return out

def render_cell(codes, boxes, atlases, bg=(30, 30, 60, 255)):
    lines, cur = [], []
    for c in codes:
        if c == 0: lines.append(cur); cur = []
        else: cur.append(c - fcofte.GLYPH0)
    lines.append(cur)
    lh = max([b[4] - b[2] for b in boxes if b[1] is not None] or [16])
    W = 8 + max(sum((b[3] - b[1]) if b[1] is not None else int(b[3]) for b in (boxes[g] for g in ln if 0 <= g < len(boxes))) for ln in lines)
    im = Image.new('RGBA', (max(W, 8), 4 + lh * len(lines)), bg)
    y = 2
    for ln in lines:
        x = 4
        for g in ln:
            if not (0 <= g < len(boxes)): continue
            t, x0, y0, x1, y1 = boxes[g]
            if x0 is None: x += int(x1); continue
            im.alpha_composite(atlases[t].crop((x0, y0, x1, y1)), (x, y))
            x += x1 - x0
        y += lh
    return im
