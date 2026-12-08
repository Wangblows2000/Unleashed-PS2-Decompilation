#!/usr/bin/env python3
"""Decoder for Sonic Unleashed PS2 SVR textures (GBIX + PVRT header, PS2 pixel layouts).

Header: 'GBIX' u32 len, global index...; 'PVRT' u32 len, u8 pixel_fmt, u8 data_fmt, u16 0, u16 w, u16 h.
pixel_fmt: 8 = GS PSMCT16 (R bits 0-4, G 5-9, B 10-14, A bit 15), 9 = ARGB8888 (stored R,G,B,A bytes, PS2 alpha
0..0x80). Direct CT16 levels of 64x64 and larger are uploaded as PSMCT32 (w, h/2) and stored in GS memory order
(PSM table 0x817C20 of SLUS_218.46: CT16 min 64x64); pvrtex.ct16_in_ct32 maps them (fixed 2026-12-08: this decoder
read CT16 as RGB5A3 with red/blue swapped and ignored the CT32 storage, test_svr_ct16.py).
data_fmt : 0x60 direct, 0x66/0x68 4-bit indexed (16/32-bit palette), 0x6A/0x6C 8-bit indexed.
Validated: palette precedes indices; 8-bit CLUT in PS2 CSM1 order; swizzle rule in swizzled().
decode(path) -> PIL RGBA image.
"""
import struct, sys

DECODE_VERSION = {8: 3, 9: 2}   # per pixel_fmt: bump when that format's decoding changes (convert_textures reconverts)
import numpy as np
from PIL import Image

def header(b):
    assert b[:4] == b'GBIX'
    o = 8 + struct.unpack_from('<I', b, 4)[0]
    assert b[o:o + 4] == b'PVRT', 'no PVRT'
    ln = struct.unpack_from('<I', b, o + 4)[0]
    pf, df = b[o + 8], b[o + 9]
    w, h = struct.unpack_from('<HH', b, o + 12)
    return pf, df, w, h, o + 16, ln

def colors16(a):
    """GS PSMCT16 -> RGBA8 (5-bit channels widened like gs_pvr / pvrtex.clut_entries: v << 3 | v >> 2; A bit -> 255 / 0)."""
    a = a.astype(np.uint32)
    out = np.zeros(a.shape + (4,), np.uint8)
    r5, g5, b5 = a & 31, (a >> 5) & 31, (a >> 10) & 31
    out[..., 0] = (r5 << 3) | (r5 >> 2)
    out[..., 1] = (g5 << 3) | (g5 >> 2)
    out[..., 2] = (b5 << 3) | (b5 >> 2)
    out[..., 3] = np.where(a & 0x8000, 255, 0)
    return out

def colors32(raw):
    c = np.frombuffer(raw, np.uint8).reshape(-1, 4).copy()   # R,G,B,A
    c[:, 3] = np.minimum(c[:, 3].astype(np.uint16) * 255 // 128, 255).astype(np.uint8)
    return c

_MAP8, _MAP4 = {}, {}

def map8(w, h):
    """PS2 PSMT8 -> linear byte index map (GS swizzle as stored by the original tools)."""
    if (w, h) not in _MAP8:
        y, x = np.mgrid[0:h, 0:w]
        block = (y & ~0xf) * w + (x & ~0xf) * 2
        swap = (((y + 2) >> 2) & 1) * 4
        py = (((y & ~3) >> 1) + (y & 1)) & 7
        col = py * w * 2 + ((x + swap) & 7) * 4
        byte = ((y >> 1) & 1) + ((x >> 2) & 2)
        _MAP8[(w, h)] = (block + col + byte).ravel()
    return _MAP8[(w, h)]

def _page4():
    """Square PSMT4 page (128x128 texels) -> nibble index into its 64x32 PSMCT32 page (8 KiB, raster order)."""
    y, x = np.mgrid[0:128, 0:128]
    block = ((x & ~0x1f) >> 1) * 128 + (y & ~0xf) * 2
    swap = (((y + 2) >> 2) & 1) * 4
    py = (((y & ~3) >> 1) + (y & 1)) & 7
    col = py * 256 + ((x + swap) & 7) * 4
    return (block + col + ((x >> 3) & 3)) * 2 + ((y >> 1) & 1)

def map4(w, h):
    """PS2 PSMT4 -> linear nibble index map of the data uploaded as PSMCT32 (w/2, h/4), DBW = w/128, TBW = w/64.
    A PSMT4 page (128x128) and a PSMCT32 page (64x32) are both 8 KiB and a page row holds w/128 of each, so texel page
    (x/128, y/128) is CT32 page (x/128, y/128) of the upload; inside it the square-page layout _page4 applies.
    Checked against the GS block/column tables for 128..1024 x 128..1024 (tests/pvr/test_swizzle.py); before
    2026-12-08 the page and row terms used min(w, h) and were right only for square textures (234 SVRs had
    scrambled pixels, e.g. the Yes/No labels ui_fs_12/13)."""
    if (w, h) not in _MAP4:
        loc = _page4()
        y, x = np.mgrid[0:h, 0:w]
        n = loc[y & 127, x & 127]
        word = n >> 3                                   # CT32 word in the page: x' = word & 63, y' = word >> 6
        g = ((y >> 7) * 32 + (word >> 6)) * (w // 2) + (x >> 7) * 64 + (word & 63)
        _MAP4[(w, h)] = (g * 8 + (n & 7)).ravel()
    return _MAP4[(w, h)]

def unswizzle8(data, w, h):
    return np.asarray(data)[map8(w, h)]

def unswizzle4(nib, w, h):
    return np.asarray(nib)[map4(w, h)]

def clut_csm1(p):
    p = p.copy()
    if len(p) == 256:
        for i in range(256):
            if (i & 0x18) == 8:
                p[i], p[i + 8] = p[i + 8].copy(), p[i].copy()
    return p

def swizzled(bits, w, h):
    # PS2 GS page sizes: PSMT8 128x64, PSMT4 128x128. Textures at least one page are stored swizzled.
    return (w >= 128 and h >= 64) if bits == 8 else (w >= 128 and h >= 128)

def decode(path, pal_first=True, swz=None, csm=True):
    b = open(path, 'rb').read()
    pf, df, w, h, o, ln = header(b)
    if df in (0x60, 0x61):
        if pf == 9: px = colors32(b[o:o + w * h * 4])
        else:
            hw = np.frombuffer(b[o:o + w * h * 2], '<u2')
            if w >= 64 and h >= 64:                  # CT16 stored as CT32 (GS memory order)
                import os
                sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), 'pvrtex'))
                from pvrtex import ct16_in_ct32
                hw = hw[ct16_in_ct32(w, h) % len(hw)]
            px = colors16(hw)
        return Image.fromarray(px[:w * h].reshape(h, w, 4), 'RGBA')
    bits = 4 if df in (0x66, 0x67, 0x68, 0x69) else 8
    n = 16 if bits == 4 else 256
    psz = n * (4 if pf == 9 else 2)
    dsz = w * h * bits // 8
    if pal_first: praw, draw = b[o:o + psz], b[o + psz:o + psz + dsz]
    else: draw, praw = b[o:o + dsz], b[o + dsz:o + dsz + psz]
    pal = colors32(praw) if pf == 9 else colors16(np.frombuffer(praw, '<u2'))
    if csm: pal = clut_csm1(pal)
    d = np.frombuffer(draw, np.uint8)
    if swz is None: swz = swizzled(bits, w, h)
    if bits == 4:
        idx = np.empty(w * h, np.uint8); idx[0::2] = d & 15; idx[1::2] = d >> 4
        if swz: idx = unswizzle4(idx, w, h)
    else:
        idx = unswizzle8(d, w, h) if swz else d
    return Image.fromarray(pal[idx].reshape(h, w, 4), 'RGBA')

if __name__ == '__main__':
    decode(sys.argv[1]).save(sys.argv[2])
