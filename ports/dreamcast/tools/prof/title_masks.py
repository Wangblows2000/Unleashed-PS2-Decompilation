#!/usr/bin/env python3
"""Cells of the title's textures for src/pvr/title_cells.h, from TA captures of the title (tools/flycast/0007-ta-dump.patch).
   title_masks.py FILE.tad[:IDS]... > src/pvr/title_masks.h
IDS: a file of lines "ADDR ID" (hex: texture address as in the TCW, low word of the upload's record hash: gs_pvr.c upl_t.id, read from a save
state of the same disc's title); without it the key is the address (host test only).
A cell (1/16 x 1/16 of the texture) is empty if no texel a bilinear sample in it may take shows anything: alpha 0, or for an added
layer (SRCALPHA, ONE) black; opaque if all of them have full alpha."""
import struct, sys
import numpy as np
def caps(fn):
    d = open(fn, 'rb').read(); p = 0; sc = []; vram = None
    while p + 8 <= len(d):
        t = d[p:p+4]; n = struct.unpack_from('<I', d, p + 4)[0]; p += 8
        if t == b'SCN1': p += 0x2000
        if t == b'VRAM': vram = np.frombuffer(d, np.uint8, n, p)
        else: sc.append(np.frombuffer(d, np.uint32, n // 4, p).reshape(-1, 8))
        p += n
    return sc, vram
def twid(w, h):
    u, v = np.meshgrid(np.arange(w, dtype=np.uint32), np.arange(h, dtype=np.uint32)); r = np.zeros_like(u); m = min(w, h); b = 0; k = 1
    while k < m: r |= ((v >> b) & 1) << (2 * b) | ((u >> b) & 1) << (2 * b + 1); k <<= 1; b += 1
    return r | (((u >> b) if w > h else (v >> b)) << (2 * b))
def texture(vram, tcw, w, h):       # RGBA levels 0..255
    fmt = tcw >> 27 & 7; vq = tcw >> 30 & 1; base = (tcw & 0x1FFFFF) << 3
    if tcw >> 31 or fmt > 2: return None
    if vq:
        cb = vram[base:base+2048].view(np.uint16).reshape(256, 4); ix = vram[base+2048+twid(w // 2, h // 2)]
        c = np.zeros((h, w), np.uint16); q = cb[ix]
        c[0::2, 0::2] = q[..., 0]; c[1::2, 0::2] = q[..., 1]; c[0::2, 1::2] = q[..., 2]; c[1::2, 1::2] = q[..., 3]
    else: c = vram[base:base+w*h*2].view(np.uint16)[twid(w, h)]
    c = c.astype(int)
    if fmt == 1: return np.dstack([(c >> 11 & 31) * 8, (c >> 5 & 63) * 4, (c & 31) * 8, np.full_like(c, 255)])
    if fmt == 2: return np.dstack([(c >> 8 & 15) * 17, (c >> 4 & 15) * 17, (c & 15) * 17, (c >> 12) * 17])
    return np.dstack([(c >> 10 & 31) * 8, (c >> 5 & 31) * 8, (c & 31) * 8, (c >> 15) * 255])
def grow(m, w, h, all_):            # one texel further, over the edge too (repeat)
    out = np.zeros((16, 16), bool)
    for r in range(16):
        for c in range(16):
            ys = np.arange(r * h // 16 - 1, (r + 1) * h // 16 + 1) % h; xs = np.arange(c * w // 16 - 1, (c + 1) * w // 16 + 1) % w
            s = m[np.ix_(ys, xs)]; out[r, c] = s.all() if all_ else s.any()
    return out
def fewer(any_, op, strip=1.0):
    """The same cells in fewer strips: rows are taken together in bands, and in a band an empty cell may be drawn and an opaque one blended where that
    costs less than another strip. strip: cost of a strip (4 vertices for the SH-4 and the TA) in cells; a blended cell counts 2, it hides nothing."""
    E, R, O = 0, 1, 2; INF = 1e9
    def band(a, b):
        y = b - a; an = any_[a:b].any(0); o = op[a:b].all(0); st = {E: (0, []), R: (strip, []), O: (strip, [])}
        for c in range(16):
            cost = {E: INF if an[c] else 0, R: 2 * y, O: y if o[c] else INF}
            st = {s: min(((st[p][0] + (strip if c and p != s and s != E else 0) + cost[s], st[p][1] + [s]) for p in st), key=lambda x: x[0]) for s in st}
        return min(st.values(), key=lambda x: x[0])
    best = [(0, [])]
    for b in range(1, 17): best.append(min(((best[a][0] + (q := band(a, b))[0], best[a][1] + [(a, b, q[1])]) for a in range(b)), key=lambda x: x[0]))
    A = np.zeros((16, 16), bool); P = np.zeros((16, 16), bool)
    for a, b, s in best[16][1]: A[a:b] = np.array(s) != E; P[a:b] = np.array(s) == O
    assert not (any_ & ~A).any() and not (P & ~op).any()
    return A, P
def main():
    tab = {}
    for fn in sys.argv[1:]:
        fn, _, idf = fn.partition(':'); ids = dict((int(x.split()[0], 16), int(x.split()[1], 16)) for x in open(idf)) if idf else None
        sc, vram = caps(fn); seen = {}
        for e in sc[0].tolist():
            if e[0] >> 29 != 4 or (e[0] >> 24 & 7) != 2 or not e[0] & 8: continue
            w, h = 8 << (e[2] >> 3 & 7), 8 << (e[2] & 7); seen.setdefault((e[3], w, h, e[2] >> 19 & 1), set()).add(e[2] >> 26)
        for (tcw, w, h, ta), bl in seen.items():
            if w < 64 or h < 32: continue
            t = texture(vram, tcw, w, h)
            if t is None: continue
            if ta: t[..., 3] = 255
            ad = tcw & 0x1FFFFF
            if ids is not None and ad not in ids: print('no id: %s %06x' % (fn, ad), file=sys.stderr); continue
            key = ids[ad] if ids is not None else ad
            vis = t[..., 3] > 0
            if bl == {4 << 3 | 1}: vis &= t[..., :3].max(2) > 0
            any_ = grow(vis, w, h, False); op = grow(t[..., 3] == 255, w, h, True) & any_
            if key in tab: any_ |= tab[key][0]; op &= tab[key][1]
            tab[key] = (any_, op)
    tab = {k: fewer(*x) for k, x in tab.items()}
    tab = {k: x for k, x in tab.items() if not x[0].all() or x[1].any()}
    print('/* made by tools/prof/title_masks.py: the title\'s textures in 16 x 16 cells (title_cells.h); ascending keys */')
    print('static const tc_mask_t tc_masks[] = {')
    for k in sorted(tab):
        f = lambda m: ', '.join('0x%x' % sum(1 << c for c in range(16) if m[r, c]) for r in range(16))
        print('    { 0x%08xu, { %s },\n      { %s } },' % (k, f(tab[k][0]), f(tab[k][1])))
    print('};')
    print('%d textures, cells empty %d opaque %d of %d' % (len(tab), sum((~x[0]).sum() for x in tab.values()), sum(x[1].sum() for x in tab.values()), 256 * len(tab)), file=sys.stderr)
main()
