#!/usr/bin/env python3
"""assets/tools/sno/layers.py against the disc's models: what left a two-layer mesh needed one layer, and nothing else changed.

usage (port root; PVRTEX_ASSETS=the assets folder with manifest.csv): layer_check.py [--fault N] [MODEL.sno...]      without a model: every distinct one of the manifest
Its own readers: the packets by their VIF codes, and instead of samples in the triangle every texel that counts is taken by itself: the square from which a filtered look-up at the disc's size
reads it, and every repetition of it near the triangle, must not touch the triangle (separating axes).
--fault 1: the converter's margin left out; 2: a run's odd start without its extra corner; 3: the other layer kept; each has to be found."""
import collections, csv, hashlib, importlib.util, os, struct, sys
import numpy as np
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path[:0] = [HERE, HERE + '/../../assets/tools', HERE + '/../../assets/tools/pvrtex']
import pvrtex, svr
from mesh_corpus import Sno, B
sp = importlib.util.spec_from_file_location('sno_plugin', HERE + '/../../assets/tools/sno/afs_plugin.py'); pl = importlib.util.module_from_spec(sp); sp.loader.exec_module(pl)
A = os.environ.get('PVRTEX_ASSETS', HERE + '/../../assets')

def strips(d, flags):
    """[[(position, everything else, u v)]] by the UNPACKs of the packet"""
    p, out, un = 0, [], []
    while p + 4 <= len(d):
        c, = struct.unpack_from('<I', d, p); p += 4; cmd, num, imm = c >> 24 & 0x7F, c >> 16 & 255, c & 0xFFFF
        if cmd >= 0x60: n = num * ((32 >> (cmd & 3)) * ((cmd >> 2 & 3) + 1)) // 8; un.append((cmd, num, imm & 0x1FF, d[p:p + n])); p += n + 3 & ~3
        elif cmd == 0x17:
            h = un[0]; n = struct.unpack_from('<I', h[3])[0]; tag = h[3][:32]; assert h[2] == 0 and struct.unpack_from('<I', tag, 16)[0] == 0x8000 | n
            if flags & 0x10: v = [h[3][32 + 48 * i:80 + 48 * i] for i in range(n)]; out.append([(x[:12], x, struct.unpack_from('<2f', x, 32)) for x in v])
            else:
                q, nr, uv = (un[k][3] for k in (1, 2, 3)); assert [x[2] for x in un] == [0, 2, 3, 4] and len(nr) == 12 * n and len(uv) == 8 * n
                out.append([(q[12 * i:12 * i + 12], nr[12 * i:12 * i + 12] + uv[8 * i:8 * i + 8], struct.unpack_from('<2f', uv, 8 * i)) for i in range(n)])
            un = []
        else: assert cmd in (0, 1), 'VIF code %x' % cmd
    assert not un
    return out
def tris(S):
    o = []
    for r in S:
        for i in range(len(r) - 2):
            t = (r[i + 1], r[i], r[i + 2]) if i & 1 else (r[i], r[i + 1], r[i + 2])
            if len({v[0] for v in t}) == 3: k = min(range(3), key=lambda j: t[j][:2]); o.append(t[k:] + t[:k])
    return o
def touched(m, uv, sh):
    """does a texel of m (h, w: it counts) reach the triangle"""
    h, w = m.shape; K = np.array([1 << sh[0], 1 << sh[1]]); e = 2 * int(K.max()) + 2; P = np.array(uv, float) * (w, h); ys, xs = np.nonzero(m)
    if not len(xs): return False
    lo, hi = P.min(0), P.max(0); C = []
    for kx in range(int(np.floor((lo[0] - e) / w)), int(np.floor((hi[0] + e) / w)) + 1):
        for ky in range(int(np.floor((lo[1] - e) / h)), int(np.floor((hi[1] + e) / h)) + 1): C.append(np.stack([xs + kx * w, ys + ky * h], 1))
    C = np.concatenate(C).astype(float); a = (C // K - .5) * K; b = a + 2 * K      # the disc's texel, read from half of one round it
    k = (a[:, 0] < hi[0]) & (b[:, 0] > lo[0]) & (a[:, 1] < hi[1]) & (b[:, 1] > lo[1]); a, b = a[k], b[k]
    for i in range(3):
        e = P[(i + 1) % 3] - P[i]; n = np.array([-e[1], e[0]]); d = P @ n; c = np.stack([np.stack([x[:, 0], y[:, 1]], 1) @ n for x in (a, b) for y in (a, b)])
        k = (c.max(0) > d.min()) & (c.min(0) < d.max()); a, b = a[k], b[k]
    return len(a) > 0

T = collections.defaultdict(list)
def tex(n):
    if not T:
        for r in csv.DictReader(open(os.path.join(A, 'manifest.csv'))):
            if r['format'] == 'svr_texture': T[os.path.basename(r['extracted_path']).lower()].append(r['extracted_path'])
    pic = lambda p: np.asarray(svr.decode(os.path.join(A, p)).convert('RGBA')).astype(int); o = []
    q = [p for p in T[n.lower()] if os.path.dirname(os.path.dirname(p)) == HOME[0] and hashlib.sha1(open(os.path.join(A, p), 'rb').read()).hexdigest() in JOIN]
    for p in q or T[n.lower()]:
        x = pic(p); sh = pvrtex.diet_shift(pvrtex.path_class(p), x.shape[1], x.shape[0]); h = hashlib.sha1(open(os.path.join(A, p), 'rb').read()).hexdigest()
        if h in JOIN and JOIN[h] != h:            # a glow of join.tsv: what is over 255 in the sum of both averages, at the first texture's size on the disc
            q = [r for r in T[GLOW[os.path.basename(p)]] if os.path.dirname(r) == os.path.dirname(p)][0]; y = pic(q); assert hashlib.sha1(open(os.path.join(A, q), 'rb').read()).hexdigest() == JOIN[h]
            k = 1 << pvrtex.diet_shift(pvrtex.path_class(q), y.shape[1], y.shape[0])[0]; H, W = y.shape[0] // k, y.shape[1] // k; z = np.zeros((H, W, 4), int); z[:, :, 3] = 255
            for i in range(H):
                for j in range(W): z[i, j, :3] = [max(0, int(round(c)) - 255) for c in sum(np.mean(m[i * m.shape[0] // H:(i + 1) * m.shape[0] // H, j * m.shape[1] // W:(j + 1) * m.shape[1] // W, :3], (0, 1)) for m in (x, y))]
            x, sh = z, (0, 0)
        o.append((x, sh))
    return o
HOME = ['']                                        # the archive of the model at hand
JOIN = {s: r['first'] for r in csv.DictReader(open(HERE + '/../../assets/tools/pvrtex/join.tsv'), delimiter='\t') for s in (r['first'], r['glow'])}
GLOW = {r['glow_name']: r['first_name'] for r in csv.DictReader(open(HERE + '/../../assets/tools/pvrtex/join.tsv'), delimiter='\t')}

def check(a, C):
    b = pl.layers.split(a, pl.parse, pl.lib)
    if b is None: return None
    x, y = Sno(a), Sno(b); u = lambda m, o: struct.unpack_from('<I', m.b, o)[0]
    # the file's frame
    n0 = y.ch[b'NOF0'] - 8; cnt = u(y, n0 + 8); O = struct.unpack_from('<%dI' % cnt, b, n0 + 16); assert len(set(O)) == cnt and all(32 <= o + B < n0 and o + B + 4 <= n0 for o in O)
    assert struct.unpack_from('<3I', b, 16) == (n0 - B, n0, u(y, n0 + 4) + 8) and b.endswith(a[x.ch[b'NFN0'] - 8:]) and x.b[8:16] == y.b[8:16] and n0 % 16 == 0
    assert all(B <= u(y, o + B) + B < n0 for o in O) and x.textures() == y.textures() and x.nnode == y.nnode and a[x.pnode + B:x.pnode + B + 0x90 * x.nnode] == b[y.pnode + B:y.pnode + B + 0x90 * y.nnode]
    P = set(O); need = lambda o: (o - B) in P
    assert all(x.material(i) == y.material(i) and u(x, x.pmat + B + 8 * i) == u(y, y.pmat + B + 8 * i) for i in range(x.nmat)) and all(need(y.pmat + B + 8 * i + 4) for i in range(y.nmat)) and all(need(y.pvtx + B + 8 * i + 4) for i in range(y.nvtx))
    assert x.nsub == y.nsub; names = x.textures()
    def lst(m, i):
        o = u(m, m.pvtx + B + 8 * i + 4) + B; fl, q, pk, nm, mp = struct.unpack_from('<5I', m.b, o); assert pk % 16 == 0 or m is x; assert m is x or need(o + 8) and (not nm or need(o + 16))
        return fl, m.b[pk + B:pk + B + 16 * q], (nm, m.b[mp + B:mp + B + 4 * nm] if nm else b'')
    for s in range(x.nsub):
        sx, sy = (struct.unpack_from('<5I', m.b, m.psub + B + 20 * s) for m in (x, y)); assert sx[0] == sy[0] and a[sx[4] + B:sx[4] + B + 4 * sx[3]] == b[sy[4] + B:sy[4] + B + 4 * sy[3]]; j = 0
        for k in range(sx[1]):
            X = a[sx[2] + B + 36 * k:sx[2] + B + 36 * k + 36]; G = []
            while j < sy[1] and len(G) < 2:
                Y = b[sy[2] + B + 36 * j:sy[2] + B + 36 * j + 36]
                if Y[:24] != X[:24] or Y[32:] != X[32:] or (G and u(y, y.pmat + B + 8 * struct.unpack_from('<I', Y, 24)[0]) & 0x800) or (G and struct.unpack_from('<I', Y, 24)[0] < x.nmat): break
                G.append(struct.unpack_from('<2I', Y, 24)); j += 1
                if len(G) == 1 and G[0][0] >= x.nmat: break
            mt, vl = struct.unpack_from('<2I', X, 24); assert G, 'a mesh set is gone'
            f, d, bones = lst(x, vl); L = [lst(y, v) for _, v in G]; assert all(l[0] == f and l[2] == bones for l in L)
            if len(G) == 1 and G[0][0] == mt: assert L[0][1] == d; continue
            w = x.material(mt); C['meshes'] += 1; C['split'] += len(G) == 2; R = tris(strips(d, f)); Q = [tris(strips(l[1], f)) for l in L]
            assert len(G) == 1 or G[0][0] == mt, 'the rest has another material'
            c = lambda t: tuple(v[:2] for v in t); W = collections.Counter(map(c, Q[-1])); left = []
            for t in R:
                if W[c(t)]: W[c(t)] -= 1
                else: left.append(c(t))
            assert not +W and (left == list(map(c, Q[0])) if len(G) == 2 else not left), 'triangles'
            keep = 0 if w[46] == 0x48 else 1; e = list(w[28 * keep:28 * keep + 28]); e[15:19] = w[15:19]; e[25] = w[25]
            assert list(y.material(G[-1][0])) == e and u(y, y.pmat + B + 8 * G[-1][0]) == 0x400, 'material'
            for t, sh in tex(names[w[49 if keep == 0 else 21] >> 16]):
                m = t[:, :, :3].max(2) > 0 if keep == 0 else t[:, :, 3] > 0
                assert not any(touched(m, [v[2] for v in t_], sh) for t_ in Q[-1]), 'a texel that counts'
            if keep: assert all((t[:, :, 3] > 0).all() for t, _ in tex(names[w[49] >> 16])), 'reflection'
            C['tris'] += len(R); C['tris_one'] += len(Q[-1]); C['kept_%d' % keep] += len(Q[-1])
        assert j == sy[1], 'a mesh set too many'
    C['models'] += 1; C['bytes'] += len(b) - len(a)
    return b

def main():
    a = sys.argv[1:]; fault = int(a.pop(a.index('--fault') + 1)) if '--fault' in a else 0; a = [x for x in a if x != '--fault']; L = pl.layers
    if fault == 1: L.reach = lambda m, sh: np.asarray(m, bool)[::1 << sh[1], ::1 << sh[0]]
    if fault == 2: r0 = L.runs; L.runs = lambda S, k: [x[1:] if x[0] is x[1] or len(x) > 3 and x[0] == x[1] else x for x in r0(S, k)]
    if fault == 3: k0 = L.kind; L.kind = lambda *q: (lambda r: r and (1 - r[0], r[1]))(k0(*q))
    if not a:
        seen = set()
        for r in csv.DictReader(open(os.path.join(A, 'manifest.csv'))):
            if r['extracted_path'].lower().endswith('.sno'):
                h = hashlib.sha1(open(os.path.join(A, r['extracted_path']), 'rb').read()).digest()
                if h not in seen: seen.add(h); a.append(os.path.join(A, r['extracted_path']))
    C = collections.Counter(); bad = 0
    for f in a:
        C['files'] += 1
        HOME[0] = os.path.dirname(os.path.dirname(os.path.relpath(f, A)))
        try: check(open(f, 'rb').read(), C)
        except AssertionError as e:
            import traceback; bad += 1; print('FAIL', os.path.basename(f), e or traceback.format_exc().splitlines()[-2].strip()[:200])
    print('%s %s' % (dict(C), 'found' if fault and bad else 'NOT FOUND' if fault else 'FAILED' if bad else 'PASS')); sys.exit(not bad if fault else bad > 0)
if __name__ == '__main__': main()
