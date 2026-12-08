#!/usr/bin/env python3
"""Sonic Unleashed PS2 .fco (message table) / .fte (glyph atlas table) reader and writer. Big-endian u32 words.

FTE: u32 4, u32 0, u32 ntex, ntex x {u32 namelen, name padded with '@' to 4 bytes, u32 w, u32 h},
     u32 nglyph, nglyph x {u32 tex, f32 left, top, right, bottom (UV 0..1)}; zero-height entries are spaces
     (their width is the advance).
FCO: u32 4, u32 0, u32 ngroup, ngroup x {u32 namelen, name@, u32 ncell, ncell x cell};
     cell = {u32 namelen, name@, u32 len, len x u32 code, u32 n1, n1 x {start, end, kind, value},
             u32 n2, n2 x {start, end, kind, value}, u32 n3, n3 x {start, end, u32 n, n x code}}
             (runs over code positions: colour/size/...; list 3 = ruby readings in the Japanese tables).
     code 0 = line break; code c >= 10 draws glyph (c - 10) of the FTE with the same base name (max code is
     always nglyph + 9 over all 3,402 tables; codes 1-9 never occur).
Layout validated by parsing every .fco/.fte of the extracted AFS to the exact end of file (see survey.py)."""
import struct

GLYPH0 = 10

class R:
    def __init__(self, b): self.b, self.o = b, 0
    def u(self):
        v = struct.unpack_from('>I', self.b, self.o)[0]; self.o += 4; return v
    def f4(self):
        v = struct.unpack_from('>4f', self.b, self.o); self.o += 16; return v
    def name(self):
        n = self.u(); s = self.b[self.o:self.o + n].decode('latin-1'); self.o += (n + 3) // 4 * 4; return s

def read_fte(b):
    r = R(b); hdr = (r.u(), r.u())
    tex = [(r.name(), r.u(), r.u()) for _ in range(r.u())]
    glyphs = []
    for _ in range(r.u()):
        t = r.u(); glyphs.append((t,) + r.f4())
    assert r.o == len(b), 'fte trailing bytes'
    return {'hdr': hdr, 'tex': tex, 'glyphs': glyphs}

def read_fco(b):
    r = R(b); hdr = (r.u(), r.u())
    groups = []
    for _ in range(r.u()):
        gname = r.name(); cells = []
        for _ in range(r.u()):
            cname = r.name(); n = r.u()
            codes = [r.u() for _ in range(n)]
            runs1 = [tuple(r.u() for _ in range(4)) for _ in range(r.u())]
            runs2 = [tuple(r.u() for _ in range(4)) for _ in range(r.u())]
            runs3 = []
            for _ in range(r.u()):   # ruby (furigana): start, end, n, n reading codes
                a, e, n = r.u(), r.u(), r.u(); runs3.append((a, e, [r.u() for _ in range(n)]))
            cells.append({'name': cname, 'codes': codes, 'runs1': runs1, 'runs2': runs2, 'runs3': runs3})
        groups.append({'name': gname, 'cells': cells})
    assert r.o == len(b), 'fco trailing bytes'
    return {'hdr': hdr, 'groups': groups}

def _name(s):
    e = s.encode('latin-1'); return struct.pack('>I', len(e)) + e + b'@' * ((4 - len(e) % 4) % 4)

def write_fte(d):
    o = struct.pack('>III', d['hdr'][0], d['hdr'][1], len(d['tex']))
    for n, w, h in d['tex']: o += _name(n) + struct.pack('>II', w, h)
    o += struct.pack('>I', len(d['glyphs']))
    for g in d['glyphs']: o += struct.pack('>I4f', *g)
    return o

def write_fco(d):
    o = struct.pack('>III', d['hdr'][0], d['hdr'][1], len(d['groups']))
    for g in d['groups']:
        o += _name(g['name']) + struct.pack('>I', len(g['cells']))
        for c in g['cells']:
            o += _name(c['name']) + struct.pack('>I', len(c['codes'])) + struct.pack('>%dI' % len(c['codes']), *c['codes'])
            for runs in (c['runs1'], c['runs2']):
                o += struct.pack('>I', len(runs)) + b''.join(struct.pack('>4I', *x) for x in runs)
            o += struct.pack('>I', len(c['runs3']))
            for a, e, rc in c['runs3']: o += struct.pack('>3I', a, e, len(rc)) + b''.join(struct.pack('>I', x) for x in rc)
    return o
