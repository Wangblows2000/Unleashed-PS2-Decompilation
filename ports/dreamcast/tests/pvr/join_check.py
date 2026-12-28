#!/usr/bin/env python3
"""assets/tools/pvrtex/join.py: the two leaves of every pair as they go on the disc, read back; and that no other material uses them.

usage (port root; PVRTEX_ASSETS=the assets folder with manifest.csv): join_check.py [--fault 1]      (1: the glow left as it was: has to be found)"""
import csv, hashlib, os, struct, sys, tempfile
import numpy as np
H = os.path.dirname(os.path.abspath(__file__)); sys.path[:0] = [H + '/../vu1', H + '/../../assets/tools', H + '/../../assets/tools/pvrtex']
import join, pvrtex, svr
from mesh_corpus import Sno
A = os.environ.get('PVRTEX_ASSETS', H + '/../../assets'); F = {}; M = []; bad = 0
N = {r[k] for r in csv.DictReader(open(H + '/../../assets/tools/pvrtex/join.tsv'), delimiter='\t') for k in ('first_name', 'glow_name')}
R = list(csv.DictReader(open(A + '/manifest.csv'))); P = [(r['first'], r['glow']) for r in csv.DictReader(open(H + '/../../assets/tools/pvrtex/join.tsv'), delimiter='\t')]
for r in R:
    p = r['extracted_path']
    if r['format'] == 'svr_texture' and os.path.basename(p) in N: F.setdefault(hashlib.sha1(open(os.path.join(A, p), 'rb').read()).hexdigest(), []).append(p)
def leaf(sha):
    """the level's texels as 8-bit colours, and its size"""
    b = open(os.path.join(A, F[sha][0]), 'rb').read(); d = tempfile.mkdtemp(); pvrtex._hashlib(d); o = svr.header(b)[4]
    if '1' in sys.argv[2:]: join.OF = {}
    x = pvrtex.native_block(b, None, 0, o + 16, cls=pvrtex.path_class(F[sha][0])); r = [q for q in x[4] if q[2] == pvrtex.K_TEX]; assert len(r) == 1; r = r[0]
    fmt = r[7]; w, h = (1 << r[4]) >> (fmt & 3), (1 << r[5]) >> (fmt >> 2 & 3); 
    if fmt >> 27 & 7 != 1 or fmt >> 30 & 1: return np.zeros((1, 1, 3))                       # (not RGB565)
    v = np.frombuffer(r[8], '<u2').astype(int); t = np.empty((h, w), int); s = min(w, h)
    for y in range(h):
        for i in range(w):                                                                   # Morton order in squares
            k = 0
            for z in range(s.bit_length() - 1): k |= (y >> z & 1) << 2 * z | (i >> z & 1) << 2 * z + 1
            t[y, i] = v[k + s * s * (i // s + y // s)]
    return np.stack([(t >> 11) * 255 / 31, (t >> 5 & 63) * 255 / 63, (t & 31) * 255 / 31], -1)
for a, g in P:
    x, y = leaf(a), leaf(g); u, v = (np.asarray(svr.decode(os.path.join(A, F[s][0])).convert('RGB')).astype(float) for s in (a, g)); h, w = x.shape[:2]
    S = sum(np.array([[m[i * m.shape[0] // h:(i + 1) * m.shape[0] // h, j * m.shape[1] // w:(j + 1) * m.shape[1] // w].mean((0, 1)) for j in range(w)] for i in range(h)]) for m in (u, v))
    ok = x.shape == y.shape and np.abs(np.minimum(S, 255) - x).max() <= 8.8 and np.abs(np.maximum(S - 255, 0) - y).max() <= 8.8 and not y[np.rint(S).max(2) <= 255].any()
    bad += not ok; print('%s + %s: %dx%d, sum off by at most %.1f, glow black in %.1f%%: %s' % (a[:8], g[:8], w, h, np.abs(S - x - y).max() if x.shape == y.shape else -1, 100 * (y.max(2) == 0).mean(), 'ok' if ok else 'DIFFERS'))
for r in R:
    p = r['extracted_path']
    if not p.lower().endswith('.sno'): continue
    b = open(os.path.join(A, p), 'rb').read()
    if not any(q[:-4].encode() in b for q in N): continue
    m = Sno(b); n = m.textures(); u = 0; q = {hashlib.sha1(open(os.path.join(os.path.dirname(os.path.dirname(os.path.join(A, p))), 'texture.one.d', z), 'rb').read()).hexdigest() for z in n if z in N}
    if not any(q & set(z) for z in P): continue
    for i in range(m.nmat):
        w = m.material(i); t = [n[w[k] >> 16].lower() if w[k] >> 16 < len(n) else '' for k in ((21, 49) if len(w) == 56 else (21,))]
        if not any(q in N for q in t): continue
        u += 1; ok = len(w) == 56 and all(q in N for q in t) and w[46] == 0x48 and w[17] & 0x60 == 0 and w[45] & 0x60 == 0x40 and w[:15] == w[28:43] and w[19:21] == w[47:49]      # (the first layer solid, no fog in either, one set of colours)
        if not ok: bad += 1; print('material %d of %s: %s ALPHA %x' % (i, p, t, w[18]), ['%d: %x %x' % (k, w[k], w[k + 28]) for k in range(28) if len(w) == 56 and w[k] != w[k + 28]])
        M.append(w)
    print(p.split('unpacked/')[1].split('/')[0], os.path.basename(p), u, 'materials', ['%d: %x %x' % (k, w[k], w[k + 28]) for k in range(28) if len(w) == 56 and w[k] != w[k + 28]] if u else '')
print('join_check:', 'FAILED' if bad else 'PASS'); sys.exit(bad > 0)
