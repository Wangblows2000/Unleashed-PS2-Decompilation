#!/usr/bin/env python3
"""Lossless index-level SVR read/write for in-place glyph replacement (decoder rules from ../svr.py).

read(b)  -> Tex: header bytes kept verbatim; palette as RGBA rows in logical (CLUT CSM1-resolved) order with the raw
           PS2 alpha (0..0x80 for 32-bit palettes); pixels as a linear index array (h, w) or, for direct-colour
           textures, an RGBA array with raw alpha.
write(t) -> bytes. write(read(b)) == b for every texture this module accepts (checked by survey.py on all SVRs
           that are edited), so pixels outside replaced rectangles stay bit-identical.
Supported: pixel format 9 (32-bit RGBA, PS2 alpha) with data 0x60 (direct), 0x68 (4-bit) and 0x6C (8-bit);
pixel format 8 (16-bit RGB5A3) with 0x66 (4-bit), 0x6A (8-bit) and 0x60 (direct)."""
import struct
import numpy as np
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
import svr

class Tex:
    pass

def _csm(n):
    """logical index -> stored palette slot (CSM1 swaps 8..15 with 16..23 in every 32-entry block; an involution)"""
    p = np.arange(n)
    if n == 256:
        for i in range(256):
            if (i & 0x18) == 8: p[i], p[i + 8] = i + 8, i
    return p

def read(b):
    t = Tex()
    pf, df, w, h, o, ln = svr.header(b)
    t.pf, t.df, t.w, t.h, t.o = pf, df, w, h, o
    t.head = b[:o]
    if df in (0x60, 0x61):
        n = w * h * (4 if pf == 9 else 2)
        t.bits, t.pal = 0, None
        if pf == 9: t.rgba = np.frombuffer(b[o:o + n], np.uint8).reshape(h, w, 4).copy()
        else: t.raw16 = np.frombuffer(b[o:o + n], '<u2').reshape(h, w).copy()
        t.tail = b[o + n:]
        return t
    t.bits = 4 if df in (0x66, 0x67, 0x68, 0x69) else 8
    n = 1 << t.bits
    psz = n * (4 if pf == 9 else 2)
    dsz = w * h * t.bits // 8
    praw, draw = b[o:o + psz], b[o + psz:o + psz + dsz]
    t.tail = b[o + psz + dsz:]
    if pf == 9: stored = np.frombuffer(praw, np.uint8).reshape(n, 4).copy()
    else: stored = np.frombuffer(praw, '<u2').copy()
    t.pal = stored[_csm(n)]          # logical order
    d = np.frombuffer(draw, np.uint8)
    t.swz = svr.swizzled(t.bits, w, h)
    if t.bits == 4:
        idx = np.empty(w * h, np.uint8); idx[0::2] = d & 15; idx[1::2] = d >> 4
        if t.swz: idx = idx[svr.map4(w, h)]
    else:
        idx = d[svr.map8(w, h)] if t.swz else d.copy()
    t.idx = idx.reshape(h, w).copy()
    return t

def write(t):
    o = bytearray(t.head)
    if t.bits == 0:
        o += (t.rgba.tobytes() if t.pf == 9 else t.raw16.astype('<u2').tobytes()) + t.tail
        return bytes(o)
    n = 1 << t.bits
    stored = t.pal[_csm(n)]          # involution: logical -> stored
    o += stored.astype(np.uint8 if t.pf == 9 else '<u2').tobytes()
    lin = t.idx.ravel()
    if t.bits == 4:
        if t.swz:
            sw = np.empty_like(lin); sw[svr.map4(t.w, t.h)] = lin; lin = sw
        o += (lin[0::2] | (lin[1::2] << 4)).astype(np.uint8).tobytes()
    else:
        if t.swz:
            sw = np.empty_like(lin); sw[svr.map8(t.w, t.h)] = lin; lin = sw
        o += lin.astype(np.uint8).tobytes()
    o += t.tail
    return bytes(o)

def rgba(t):
    """display RGBA (alpha scaled to 0..255) of the whole texture"""
    if t.bits == 0:
        if t.pf == 9: return np.concatenate([t.rgba[..., :3], np.minimum(t.rgba[..., 3:].astype(int) * 255 // 128, 255).astype(np.uint8)], 2)
        return svr.colors16(t.raw16)
    if t.pf == 9:
        p = t.pal.copy(); p[:, 3] = np.minimum(p[:, 3].astype(int) * 255 // 128, 255)
        return p[t.idx]
    return svr.colors16(t.pal)[t.idx]
