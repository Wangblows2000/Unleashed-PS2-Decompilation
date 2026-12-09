#!/usr/bin/env python3
"""Host decoder for PVN1 native leaves (src/pvr/pvrtex.h): leaf bytes -> records and level-0 RGBA pixels, the way the
PowerVR2 samples them (5/6-bit channels bit-replicated, 4-bit x17, ARGB1555 alpha 0/255; PAL4/PAL8 through the CLUT
record's ARGB8888 entries; VQ through its codebook). Used by the button-prompt and .nep checks (tests/pvr).

usage (dev): pvn_decode.py LEAF.svr [OUT.png]
"""
import os, struct, sys
import numpy as np
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'assets', 'tools', 'pvrtex'))
import pvrtex  # noqa: E402

REC = struct.Struct('<3I4B4I')     # pvtx_rec_t: hhi hlo usize kind psm twth flags fmt off len aux

def stub_at(b, so):
    """(check, blk, span) of the stub at byte so, or None"""
    if so + 16 > len(b): return None
    mg, chk, blk, span = struct.unpack_from('<IIiI', b, so)
    return (chk, blk, span) if mg == pvrtex.PVN_MAGIC else None

def block(b, so):
    """records [(kind, psm, tw, th, flags, fmt, data bytes, aux, usize)], svr_id, src offsets of the stub at so"""
    chk, blk, span = stub_at(b, so)
    bp = so + blk
    n, doff, sid, _ = struct.unpack_from('<4I', b, bp)
    recs = []
    for k in range(n):
        hhi, hlo, us, kind, psm, twth, fl, fmt, off, ln, aux = REC.unpack_from(b, bp + 16 + 32 * k)
        recs.append((kind, psm, twth & 15, twth >> 4, fl, fmt, b[bp + off:bp + off + ln] if ln else b'', aux, us))
    src = struct.unpack_from('<%dI' % n, b, bp + 16 + 32 * n)
    hl = 16 + 36 * n
    ok = pvrtex.phash(b[bp:bp + hl]) & 0xFFFFFFFF == chk
    return recs, sid, src, ok

def _x5(v): return (v << 3) | (v >> 2)
def _x6(v): return (v << 2) | (v >> 4)

def expand16(v, pfmt):
    """PVR 16-bit texels (array) -> RGBA uint8 (..., 4)"""
    v = v.astype(np.uint32)
    if pfmt == 1: c = [_x5(v >> 11 & 31), _x6(v >> 5 & 63), _x5(v & 31), np.full_like(v, 255)]
    elif pfmt == 0: c = [_x5(v >> 10 & 31), _x5(v >> 5 & 31), _x5(v & 31), (v >> 15) * 255]
    elif pfmt == 2: c = [(v >> 8 & 15) * 17, (v >> 4 & 15) * 17, (v & 15) * 17, (v >> 12) * 17]
    else: raise ValueError('16-bit pixel format %d' % pfmt)
    return np.stack(c, -1).astype(np.uint8)

def argb_rgba(t):
    t = t.astype(np.uint32)
    return np.stack([t >> 16 & 255, t >> 8 & 255, t & 255, t >> 24], -1).astype(np.uint8)

def tex_rgba(rec, clut=None):
    """level-0 RGBA (h, w, 4) of a TEX record; clut = ARGB8888 entries (uint32 array) for PAL4/PAL8"""
    kind, psm, tw, th, fl, fmt, d = rec[:7]
    su, sv = pvrtex.ns_of(fmt) if kind == pvrtex.K_TEX else (0, 0)   # texture diet: data at the reduced size
    w, h = (1 << tw) >> su, (1 << th) >> sv
    tz = pvrtex.twid(w, h)                       # raster position -> twiddled index
    pfmt = fmt >> 27 & 7
    if fmt & pvrtex.F_VQ:
        cbn = (len(d) - w * h // 4) // 8
        cb = np.frombuffer(d[:cbn * 8], '<u2').reshape(cbn, 4)
        ind = np.frombuffer(d[cbn * 8:cbn * 8 + w * h // 4], np.uint8).astype(np.int64) - (256 - cbn)
        y, x = np.mgrid[0:h, 0:w]; bt = pvrtex.twid(w // 2, h // 2).reshape(h // 2, w // 2)
        return expand16(cb[ind[bt[y // 2, x // 2]], (x & 1) * 2 + (y & 1)], pfmt)
    if pfmt == 5:
        a = np.frombuffer(d, np.uint8); i4 = np.empty(a.size * 2, np.uint8); i4[0::2] = a & 15; i4[1::2] = a >> 4
        return argb_rgba(clut[i4[tz]]).reshape(h, w, 4)
    if pfmt == 6:
        return argb_rgba(clut[np.frombuffer(d, np.uint8)[tz]]).reshape(h, w, 4)
    return expand16(np.frombuffer(d, '<u2')[tz], pfmt).reshape(h, w, 4)

def decode_at(b, so):
    """(rgba, recs, svr_id, check_ok) for the PVN1 stub at byte so; rgba of the first TEX record with a view"""
    recs, sid, src, ok = block(b, so)
    clut = None; img = None
    for r in recs:
        if r[0] == pvrtex.K_CLUT: clut = np.frombuffer(r[6], '<u4')
        elif r[0] == pvrtex.K_TEX and img is None: img = tex_rgba(r, clut)
    return img, recs, sid, ok

def svr_leaf(b):
    """PVN1 .svr leaf -> (rgba, recs, svr_id, check_ok), or None when b is not a PVN1 leaf"""
    try: o = pvrtex.svr.header(b)[4]
    except Exception: return None
    if not stub_at(b, o): return None
    return decode_at(b, o)

def is_vq(recs): return any(r[0] == pvrtex.K_TEX and r[5] & pvrtex.F_VQ for r in recs)

if __name__ == '__main__':
    pvrtex._hashlib(os.path.join(HERE, '..', '..', 'build-pvr', 'pvrtex'))
    r = svr_leaf(open(sys.argv[1], 'rb').read())
    if r is None: sys.exit('not a PVN1 leaf')
    img, recs, sid, ok = r
    print('svr_id %08x check %s records %d tex fmt %s' % (sid, 'ok' if ok else 'BAD', len(recs),
          [hex(x[5]) for x in recs if x[0] == pvrtex.K_TEX]))
    if len(sys.argv) > 2:
        from PIL import Image
        Image.fromarray(img, 'RGBA').save(sys.argv[2])
