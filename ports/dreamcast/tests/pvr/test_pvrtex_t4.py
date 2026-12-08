#!/usr/bin/env python3
"""Converter test (assets/tools/pvrtex/pvrtex.py, host): T4 bake (palette RAM overflow plan) and alpha level flags.

usage: python3 -B tests/pvr/test_pvrtex_t4.py [--pvrtex DIR]     (DIR: a pvrtex.py copy, default assets/tools/pvrtex)

Synthetic SVRs (GBIX + PVRT, CT32 CLUT): T4 64x64 (own-PSM upload), T4 128x128 (CT32-swizzled upload), T8 128x64,
CT32 32x32, with alpha sets {0x80}, {0x10..0x80}, {0, 0x80}; the same with CT16 (bit 15 = GS alpha >= 0x80; the
backend draws CT16 alpha as converted, bit 15 -> 255 / 0) for {0x80} and {0, 0x80}.  Checks, per SVR:
  - unbaked T4: one PAL4 record, aux = PAL4_MASK | mask of the indices the texels use, CLUT record kept (entries);
  - baked T4 (t4_bake): flags BAKED, aux = CLUT transfer hash low word (what gs_pvr.c view_load checks), 16-bit colour
    equal texel by texel to the PAL4 record's indices through the CLUT record's entries (exact form, no VQ cache),
    CLUT record KNOWN without data (CLUT_DROPPED: no unbaked T4 view left);
  - flags bits 6-7 (FL_AMIN): 2 when every texel's GS alpha >= 0x80, 1 when >= 1, else 0, for PAL4 (always 0: the
    backend decides with the bound CLUT), baked T4 / T8 and direct CT32 records;
  - native_block / leaf_svr route FORCE_T4BAKE (by SVR sha1) to the bake.
Exit 1 on any failure."""
import hashlib, os, struct, sys
import numpy as np
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
D = sys.argv[sys.argv.index('--pvrtex') + 1] if '--pvrtex' in sys.argv else os.path.join(ROOT, 'assets', 'tools', 'pvrtex')
sys.path.insert(0, os.path.abspath(D))
sys.path.insert(1, os.path.join(ROOT, 'assets', 'tools'))
import pvrtex as P  # noqa: E402

fails = 0
def check(ok, what):
    global fails
    if not ok: fails += 1
    print(('PASS ' if ok else 'FAIL ') + what)

def svr_bytes(pf, df, w, h, payload):
    pv = b'PVRT' + struct.pack('<I', 8 + len(payload)) + bytes([pf, df, 0, 0]) + struct.pack('<HH', w, h) + payload
    return b'GBIX' + struct.pack('<I', 8) + b'\0' * 8 + pv

def clut32(alphas, rng):
    c = rng.integers(0, 256, (16, 3), dtype=np.uint32)
    a = np.array([alphas[i % len(alphas)] for i in range(16)], np.uint32)
    return (c[:, 0] | (c[:, 1] << 8) | (c[:, 2] << 16) | (a << 24)).astype('<u4').tobytes()

def clut16(alphas, rng, n=16):
    c = rng.integers(0, 0x8000, n, dtype=np.uint32)
    a = np.array([alphas[i % len(alphas)] >= 0x80 for i in range(n)], np.uint32)
    return (c | (a << 15)).astype('<u2').tobytes()

def t4_svr(w, h, alphas, rng, use=None, pf=9):
    """T4 SVR (pf 9 = CT32 CLUT, 8 = CT16 CLUT; df 0x66): CLUT + level 0 (4 bits per texel, uploaded bytes as the game
    sends them); use: the palette indices the texels take (default all 16)"""
    lb = w * h // 2
    u = np.array(use if use else range(16), np.uint8)
    nib = u[rng.integers(0, len(u), 2 * lb)]
    cl = clut32(alphas, rng) if pf == 9 else clut16(alphas, rng)
    return svr_bytes(pf, 0x66, w, h, cl + (nib[0::2] | (nib[1::2] << 4)).astype(np.uint8).tobytes()), u

def untwid16(nat, w, h):
    return np.frombuffer(nat, '<u2')[P.twid(w, h)]

def pal4_idx(nat, w, h):
    p = np.frombuffer(nat, np.uint8); t = np.empty(w * h, np.uint8); t[0::2] = p & 15; t[1::2] = p >> 4
    return t[P.twid(w, h)]

def tex(recs):
    r = [x for x in recs if x[2] == P.K_TEX]
    assert len(r) == 1, recs
    return r[0]

def lv(flags): return (flags >> P.FL_AMIN_SHIFT) & 3

def run_t4(w, h, alphas, want_lv, rng, use=None, pf=9):
    b, u = t4_svr(w, h, alphas, rng, use, pf)
    xf = P.svr_transfers(b)
    tag = 'T4 %dx%d %s alpha %s' % (w, h, 'CT32' if pf == 9 else 'CT16', '/'.join('%x' % a for a in sorted(set(alphas))))
    # unbaked: PAL4 + CLUT record
    recs, notes = P.convert_transfers(xf, None, 0)
    t = tex(recs); cl = [x for x in recs if x[2] == P.K_CLUT]
    idx = pal4_idx(t[8], w, h)
    mask = int(sum(1 << int(i) for i in np.unique(idx)))
    if use: check(mask == int(sum(1 << int(i) for i in u)), '%s: texels use exactly the indices %s' % (tag, [int(x) for x in u]))
    check(t[7] == P.F_PAL4 and t[9] == P.PAL4_MASK | mask and lv(t[6]) == 0 and len(cl) == 1,
          '%s unbaked: PAL4, aux %x = mask %x | PAL4_MASK, level 0, CLUT record kept' % (tag, t[9], mask))
    # baked
    recs2, notes2 = P.convert_transfers(xf, None, 0, t4_bake=True)
    t2 = tex(recs2); c2 = [x for x in recs2 if x[1] == len(xf[0][1]) and x[0] == P.phash(xf[0][1])][0]
    pal = np.frombuffer(cl[0][8], '<u4').astype(np.uint32)
    argb = pal[idx]; al = argb >> 24
    kind = 0 if (al == 255).all() else 2 if ((al > 0) & (al < 255)).any() else 1
    want = P.pack16(kind, argb)
    got = untwid16(t2[8], w, h)
    check(bool(t2[6] & P.FL_BAKED) and not (t2[6] & P.FL_VQ) and t2[9] == P.phash(xf[0][1]) & 0xFFFFFFFF
          and t2[7] == (P.F_RGB565, P.F_ARGB1555, P.F_ARGB4444)[kind] and np.array_equal(got, want),
          '%s baked: BAKED, aux = CLUT hash, fmt kind %d, %d texels equal PAL4 + CLUT' % (tag, kind, w * h))
    check(lv(t2[6]) == want_lv, '%s baked: alpha level %d (want %d)' % (tag, lv(t2[6]), want_lv))
    check(c2[2] == P.K_KNOWN and c2[9] == P.CLUT_DROPPED and not c2[8], '%s baked: CLUT record KNOWN, dropped entries' % tag)
    return b

def run_t8(alphas, want_lv, rng):
    w, h = 128, 64
    c = rng.integers(0, 256, (256, 3), dtype=np.uint32)
    a = np.array([alphas[i % len(alphas)] for i in range(256)], np.uint32)
    clut = (c[:, 0] | (c[:, 1] << 8) | (c[:, 2] << 16) | (a << 24)).astype('<u4').tobytes()
    b = svr_bytes(9, 0x6A, w, h, clut + rng.integers(0, 256, w * h, dtype=np.uint8).tobytes())
    recs, notes = P.convert_transfers(P.svr_transfers(b), None, 0)
    t = tex(recs)
    check(bool(t[6] & P.FL_BAKED) and lv(t[6]) == want_lv, 'T8 128x64 alpha %s: level %d (want %d)' %
          ('/'.join('%x' % x for x in sorted(set(alphas))), lv(t[6]), want_lv))

def run_ct32(alphas, want_lv, rng, pf=9):
    w = h = 32
    if pf == 9:
        c = rng.integers(0, 256, (w * h, 3), dtype=np.uint32)
        a = np.array([alphas[i % len(alphas)] for i in range(w * h)], np.uint32)
        px = (c[:, 0] | (c[:, 1] << 8) | (c[:, 2] << 16) | (a << 24)).astype('<u4').tobytes()
    else:
        px = clut16(alphas, rng, w * h)
    b = svr_bytes(pf, 0x60, w, h, px)
    recs, notes = P.convert_transfers(P.svr_transfers(b), None, 0)
    t = tex(recs)
    check(lv(t[6]) == want_lv, '%s 32x32 alpha %s: level %d (want %d)' % ('CT32' if pf == 9 else 'CT16',
          '/'.join('%x' % x for x in sorted(set(alphas))), lv(t[6]), want_lv))

def main():
    P._hashlib(os.path.join(ROOT, 'build-pvr', 'pvrtex'))
    rng = np.random.default_rng(1)
    cases = [([0x80], 2), ([0x10, 0x40, 0x80, 0xFF], 1), ([0, 0x80], 0)]
    last = None
    for alphas, want in cases:
        run_t4(64, 64, alphas, want, rng)
        last = run_t4(128, 128, alphas, want, rng)
        run_t8(alphas, want, rng)
        run_ct32(alphas, want, rng)
    run_t4(64, 64, [0, 0x80], 2, rng, use=[1, 3, 5])   # alpha 0 only in unused entries (CLUT alternates 0 / 0x80)
    for alphas, want in [([0x80], 2), ([0, 0x80], 0)]:   # CT16: bit 15 -> converted alpha 255 / 0
        run_t4(64, 64, alphas, want, rng, pf=8)
        run_t4(128, 128, alphas, want, rng, pf=8)
        run_ct32(alphas, want, rng, pf=8)
    run_t4(64, 64, [0, 0x80], 2, rng, use=[1, 3, 5], pf=8)
    # plan routing: leaf_svr bakes the T4 views of a FORCE_T4BAKE sha1 only
    sha = hashlib.sha1(last).hexdigest()
    fl = []
    for plan in (frozenset(), frozenset([sha])):
        P.FORCE_T4BAKE = plan
        pf, df, w, h, o, ln = P.svr.header(last)
        recs = P.native_block(last, None, 0, o + 16, t4_bake=sha in P.FORCE_T4BAKE)[4]
        fl.append(tex(recs)[6] & P.FL_BAKED)
        P.leaf_svr(last, None)          # the leaf path with the plan (no exception)
    P.FORCE_T4BAKE = frozenset()
    check(fl == [0, P.FL_BAKED], 'FORCE_T4BAKE routes the SVR to the bake (flags %s)' % fl)
    print('%s: %d failure(s)' % (os.path.basename(sys.argv[0]), fails))
    sys.exit(1 if fails else 0)

if __name__ == '__main__':
    main()
