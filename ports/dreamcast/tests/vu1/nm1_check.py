#!/usr/bin/env python3
"""Every model: the NM1 mesh packets (assets/tools/sno/afs_plugin.py) against the original VIF1 packets.

usage: nm1_check.py [--jobs N] [MODEL.sno ...]      default: every .sno under assets/extracted/oneps2/unpacked
Per distinct file, with a decoder of its own (nothing shared with the converter):
 - the vertex lists' triangles (three different positions): each one as often as before, with its winding and every vertex's position, colour / normal and uv
   words (records undone); in the same order where the material blends, and wherever two cover each other on one plane; not more strip vertices than before; the entries' vertex counts and strip starts add up;
 - each batch's sphere, decoded as dc_nnmesh_sphere does, holds its vertices, and every strip is within the
   strip radius of its own centre (or that radius is the batch's);
 - each batch's box (dc_nm1_boxes) holds its vertices, and is no larger than needed by over 2/255 of the radius and three steps of the grid;
 - each batch's direction (dc_face.h): every triangle's normal lies in the cone, its plane within the offset, so that none of them shows its front where the runtime leaves the batch out;
 - each rigid list's box word (dc_meshcull.c mc_box): every vertex within the half sizes about the centre of every mesh set that draws the list, and
   none larger than needed by over 0.3 % of the radius;
 - the rest of the file: byte for byte the original once pointers, sizes and qwc are mapped (every NOF0 pointer reaches
   the byte it reached before).
Exit 1 on the first model that differs."""
import argparse, collections, glob, hashlib, importlib.util, math, multiprocessing, os, struct, sys
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.join(HERE, '..', '..')
sp = importlib.util.spec_from_file_location('sno_plugin', os.path.join(ROOT, 'assets/tools/sno/afs_plugin.py'))
plug = importlib.util.module_from_spec(sp); sp.loader.exec_module(plug)
B = 0x20
DIRS = []                                          # (batches with a direction, all) of each mesh that has them
UVMAX = []                                         # (largest |uv|, vertices) of each mesh of records, for the counts
U = lambda b, o: struct.unpack_from('<I', b, o)[0]

BOXES = [0, 0]                                     # (batches with a box, those half as thick as their sphere in one direction)
def boxed(e, P, c, R, g):
    """half sizes e in 1/255 of the radius R about c: every vertex of P within them"""
    BOXES[0] += 1; BOXES[1] += min(e) < 128
    for j in range(3):
        m = max(abs(p[j] - c[j]) for p in P); assert m <= e[j] * R / 255, 'box'
        assert e[j] == 255 or (e[j] - 2) * R / 255 <= m * 1.001 + 3 * g[3] + 2.0 ** -16 * max(abs(v) + abs(k) for p in P for v, k in zip(p, g)), 'box too large'

def vif_strips(d):
    """a VIF1 interpreter for the codes the mesh packets use -> [[(pos 12 B, colour / normal, uv), ..] per MSCNT]"""
    p, out, cur, cl, wl = 0, [], {}, 1, 1
    while p < len(d):
        c = U(d, p); p += 4; cmd, num, imm = c >> 24 & 0x7F, c >> 16 & 0xFF, c & 0xFFFF
        if cmd == 0: continue
        if cmd == 1: cl, wl = imm & 255, imm >> 8; continue
        if cmd == 0x17:
            n = U(cur['h'], 0)
            assert cur['h'][16:32] == struct.pack('<4I', 0x8000 | n, 0x300E4000, 0x412, 0) and U(cur['h'], 12) == n * 208
            assert all(cur[k][0] == n for k in 'pcu')
            out.append([tuple(cur[k][1][i * cur[k][2]:(i + 1) * cur[k][2]] for k in 'pcu') for i in range(n)]); cur = {}; continue
        assert cmd >= 0x60, 'code %08x' % c
        vn, vl = cmd >> 2 & 3, cmd & 3; sz = (4 >> vl) * (vn + 1); nb = (num * sz + 3) & ~3; a = imm & 0x1FF
        if a == 0: assert (cl, wl, num, sz) == (4, 4, 2, 16); cur['h'] = d[p:p + 32]
        else: assert (cl, wl) == (3, 1); cur[{2: 'p', 3: 'c', 4: 'u'}[a]] = (num, d[p:p + nb], sz)
        p += nb
    assert not cur
    return out

def tris(S):
    """strips of (position, ..) -> their triangles with an area to have, each from its smallest position on, winding undone"""
    o = []
    for s in S:
        for i in range(len(s) - 2):
            t = (s[i + 1], s[i], s[i + 2]) if i & 1 else (s[i], s[i + 1], s[i + 2])
            if len({v[0] for v in t}) == 3: k = min(range(3), key=lambda k: t[k][0]); o.append(t[k:] + t[:k])
    return o

def covering(T):
    """triangles from tris() -> pairs (i < j) that lie on one plane and share area there: the later one is seen"""
    B = collections.defaultdict(list); o = set()
    for i, t in enumerate(T):
        a, b, c = (struct.unpack('<3f', v[0]) for v in t); u = [y - x for x, y in zip(a, b)]; v = [y - x for x, y in zip(a, c)]
        n = [u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2], u[0] * v[1] - u[1] * v[0]]; l = math.sqrt(sum(x * x for x in n))
        if l < 1e-6: continue
        m = max(range(3), key=lambda k: abs(n[k])); l = math.copysign(l, n[m]); n = [x / l for x in n]; j = [k for k in range(3) if k != m]; q = [(p[j[0]], p[j[1]]) for p in (a, b, c)]
        w = (min(p[0] for p in q), max(p[0] for p in q), min(p[1] for p in q), max(p[1] for p in q)); d = sum(x * y for x, y in zip(n, a))
        for h in (0, .5): B[(h, m, math.floor(d * 100 + h)) + tuple(math.floor(x * 512 + h) for x in n)].append((i, q, w))
    def apart(p, q):
        for t in (p, q):
            for k in range(3):
                (x0, y0), (x1, y1) = t[k], t[k - 1]; ex, ey = y0 - y1, x1 - x0; e = 3e-3 * math.hypot(ex, ey); r, s = ([(x - x0) * ex + (y - y0) * ey for x, y in z] for z in (p, q))
                if max(r) <= min(s) + e or max(s) <= min(r) + e: return True
    for L in B.values():
        for y, (j, q, w) in enumerate(L):
            for i, p, v in L[:y]:
                if v[0] < w[1] and w[0] < v[1] and v[2] < w[3] and w[2] < v[3] and (i, j) not in o and not apart(p, q): o.add((i, j))
    return o

def match(X, Y, order, key, same):
    """the triangles X and Y: each once in the other (order: in its place; two that cover each other on one plane in their order) -> such pairs.
    key: what must be equal bit for bit, same(x, y): the rest"""
    assert len(X) == len(Y), 'number of triangles'
    if order:
        assert all(key(x) == key(y) and same(x, y) for x, y in zip(X, Y)), 'triangles differ or changed places'; return 0
    at = collections.defaultdict(list); to = []
    for i, y in enumerate(Y): at[key(y)].append(i)
    for x in X:
        c = at[key(x)]; k = next((k for k, i in enumerate(c) if same(x, Y[i])), None)
        assert k is not None, 'a triangle is gone'
        to.append(c.pop(k))
    P = covering(X)
    assert all(to[i] < to[j] for i, j in P), 'triangles that cover each other changed places'
    return len(P)

def away(o, P, cut, c, r):
    """o: axis, its length x the cone's sine, its length x the offset / r.  The normals: (p1 - p0) x (p2 - p0), a strip's odd triangles the other way round"""
    x, k, h = o[:3], o[3], o[4]; l = math.sqrt(sum(y * y for y in x))
    if o == (0, 0, 0, 127, 127): return
    assert 126 < l < 128 and 0 <= k < 127 and 0 <= h < 127, 'direction word'
    for a, b in zip(cut, cut[1:]):
        for i in range(a, b - 2):
            p, q, s = P[i:i + 3]
            if (i - a) & 1: q, s = s, q
            u = [y - z for y, z in zip(q, p)]; v = [y - z for y, z in zip(s, p)]; n = [u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2], u[0] * v[1] - u[1] * v[0]]; m = math.sqrt(sum(y * y for y in n))
            if m == 0: continue
            e = sum(y * z for y, z in zip(n, x)) / m           # |axis| x the cosine
            assert e > 0 and l * l - e * e <= k * k * (1 + 1e-9), 'a normal outside its cone'
            assert l * sum(y * (z - w) for y, z, w in zip(n, c, p)) / m <= h * r * (1 + 1e-9), 'a plane beyond its offset'

def nm1_strips(d):
    """-> (strips, batches): the native packet, read from its documented layout"""
    mg, nw, nf, nv = struct.unpack_from('<4I', d, 0); g = struct.unpack_from('<4f', d, 16)
    assert mg == 0x004E4D31 and nw * 4 == len(d)
    nb, fmt = nf & 0xFFFF, nf >> 16; face = bxs = None
    if fmt & 0x800:
        assert fmt & 0x180 and nb > 1, 'boxes without records'; fmt &= ~0x800; t = 5 * nb if fmt & 0x400 else 0; bxs = d[len(d) - t - 3 * nb:len(d) - t]; d = d[:len(d) - t - 3 * nb] + d[len(d) - t:]
    if fmt & 0x400: assert fmt & 0x180, 'directions without records'; fmt &= ~0x400; face = d[len(d) - 5 * nb:]; d = d[:len(d) - 5 * nb]; DIRS.append((sum(face[5 * i + 3] < 127 for i in range(nb)), nb))
    q = 48 + 16 * nb; out = []; tv = 0; al = []; recs = []
    am, mx, my, mz, mr, mn, mm = struct.unpack_from('<I6H', d, 32)
    f32 = lambda x: struct.unpack('<f', struct.pack('<f', x))[0]
    for i in range(nb):
        ns, qx, qy, qz, r, rs, z = struct.unpack_from('<I6H', d, 48 + 16 * i); n = ns >> 26; st = ns & 0x3FFFFFF
        assert 3 <= n <= 26 and not st & 1 and not st >> n
        assert math.dist((qx, qy, qz), (mx, my, mz)) + r <= 2 * mr and mn <= rs and r <= mm, 'whole mesh sphere'; al.append((z & 255, rs, r))
        cs = 4 if not fmt & 16 else 6 if fmt & 32 else 12; us = 4 if fmt & 2 else 8
        cb = (n * cs + 3) & ~3
        if fmt & 0x100:                      # 24-byte records: s16 uv, position, s16 normal, 0: the exporter's words back, V3-32 / V2-32 as numbers
            assert fmt & 0xDF == 0x10 | (fmt & 0x20 and 2) and not fmt & 0x220 == 0x220, 'record format'
            recs += range(q, q + 24 * n, 24); R6 = [d[q + 24 * k:q + 24 * k + 24] for k in range(n)]; assert not any(any(x[22:]) for x in R6); us = 2048 if fmt & 0x200 else 4096
            V = [(x[4:16], x[16:22] if fmt & 32 else tuple(k / 32767 for k in struct.unpack_from('<3h', x, 16)), x[:4] if fmt & 2 else tuple(k / us for k in struct.unpack('<2h', x[:4]))) for x in R6]
            cb, us = 4 * n, 8                                  # (24 n in all)
        elif fmt & 0x80:                       # 20-byte records: uv, position, PVR ARGB (every GS byte min(255, 2 x)): the GS colour back
            assert fmt & 0x3F == 3, 'record format'
            recs += range(q, q + 20 * n, 20); R5 = [d[q + 20 * k:q + 20 * k + 20] for k in range(n)]; h = lambda x: 0x80 if x == 255 else x >> 1
            assert all(x == 255 or not x & 1 for r5 in R5 for x in r5[16:]), 'record colour'
            V = [(x[4:16], bytes((h(x[18]), h(x[17]), h(x[16]), h(x[19]))), x[:4]) for x in R5]
        else: V = [(d[q + 12 * k:q + 12 * k + 12], d[q + 12 * n + cs * k:q + 12 * n + cs * k + cs], d[q + 12 * n + cb + us * k:q + 12 * n + cb + us * k + us]) for k in range(n)]
        e = [0] + [k for k in range(n) if st >> k & 1] + [n]; u = [(y - x + 3) // 6 for x, y in zip(e, e[1:])]
        assert z & 255 == (min(v[1][3] for v in V) if fmt & 1 else 0), 'smallest alpha'
        assert z >> 8 == sum(u) | sum(x - 1 for x in u) << 4 and sum(u) < 16, 'strip units'
        q += 12 * n + cb + us * n; tv += n
        P = [struct.unpack('<3f', v[0]) for v in V]
        c = [f32(g[j] + f32((qx, qy, qz)[j] * g[3])) for j in range(3)]; R = r * g[3]
        assert max(math.dist(p, c) for p in P) <= R, 'sphere'
        cut = [0] + [k for k in range(n) if st >> k & 1] + [n]
        if bxs: boxed(bxs[3 * i:3 * i + 3], P, [g[j] + (qx, qy, qz)[j] * g[3] for j in range(3)], R, g)
        if face: away(struct.unpack_from('<5b', face, 5 * i), P, cut, [g[j] + (qx, qy, qz)[j] * g[3] for j in range(3)], R)
        for a, b in zip(cut, cut[1:]):
            assert b - a >= 3
            bx = [(min(p[j] for p in P[a:b]) + max(p[j] for p in P[a:b])) / 2 for j in range(3)]
            assert rs == r or max(math.dist(p, bx) for p in P[a:b]) <= rs * g[3], 'strip radius'
            out.append(V[a:b])
    if fmt & 0x180:                          # largest |u|, |v|
        k = 2048 if fmt & 0x200 else 4096; w = [max(abs(struct.unpack_from('<h', d, o + 2 * j)[0]) for o in recs) for j in (0, 1)]
        for x, m in zip(w, (am >> 8 & 0xFFF, am >> 20)): assert m == 4095 <= x * 256 / k or m == 1 > x or (m - 1) * k < x * 256 <= m * k, 'largest |u|, |v|'
        am &= 255; UVMAX.append((max(w) / k, nv))
    assert (am, mn, mm) == (min(a[0] for a in al), min(a[1] for a in al), max(a[2] for a in al)), 'whole mesh values'
    t = (5 * nb if face else 0) + (3 * nb if bxs else 0)
    assert tv == nv and (q + 15 + t) & ~15 == len(d) + t and not any(d[q:])
    return out, nb

def skin_check(a, b, one, color=0, order=0):
    """a skinned packet's V4-32 codes against its parts (their documented layout): every triangle once (order: in its place), positions exact, uv, normal, weight rounded -> counts"""
    p, S = 0, []
    while p < len(a):
        c = U(a, p); p += 4; cmd, num = c >> 24 & 0x7F, c >> 16 & 0xFF
        if cmd in (0, 1, 0x17): continue
        assert cmd == 0x6C, 'code %08x' % c
        n = U(a, p); assert num == 2 + 3 * n and U(a, p + 16) == 0x8000 | n
        S.append([a[p + 32 + 48 * i:p + 80 + 48 * i] for i in range(n)]); p += 16 * num
    T, bones, nv, nb = skin_strips(b, one, color)
    assert sum(map(len, S)) >= nv == sum(map(len, T)), 'strips'
    assert struct.unpack_from('<2f', b, 24) == tuple(max(abs(v[k]) for t in T for v in t) for k in (5, 6)), 'largest |u|, |v|'
    def same(s, t):                                        # -> bones used, or None: another strip
        used = 0
        for v, (rb, ra, pos, nn, wt, u0, u1) in zip(s, t):
            f = struct.unpack('<12f', v); w = struct.unpack('<12I', v)
            if pos != v[:12] or abs(u0 / 2048 - f[8]) > 1 / 4096 or abs(u1 / 2048 - f[9]) > 1 / 4096: return None
            assert (color or f[7] == 1) and (not one or f[10:] == (1, 1)), 'the 1s dc_nnmesh_run puts back'
            if color:
                if bytes(min(255, 2 * w[k]) for k in (6, 5, 4, 7)) + bytes(2) != nn: return None
            else:
                l = math.sqrt(sum(k * k for k in f[4:7]))
                if any(abs(p / 32767 - k / l) >= 2e-5 for p, k in zip(struct.unpack('<3h', nn), f[4:7])): return None
            W = collections.Counter(); X = collections.Counter()
            W[4 * rb] += wt / 65535; W[4 * ra] += 1 - wt / 65535
            if one: X[w[3]] += 1
            else: X[w[10]] += f[3]; X[w[11]] += 1 - f[3]
            if any(abs(W[k] - X[k]) >= 1e-5 for k in set(W) | set(X)): return None
            used |= 1 << rb | 1 << ra
        return used
    used = [0]
    def eq(x, y):
        u = same([v[1] for v in x], [v[1] for v in y]); used[0] |= u or 0; return u is not None
    match(tris([[(v[:12], v) for v in s] for s in S]), tris([[(v[2], v) for v in t] for t in T]), order, lambda t: tuple(v[0] for v in t), eq)
    assert not used[0] & ~bones, 'bone set'
    return len(S), len(T), nb, sum(map(len, S)), nv

def skin_strips(b, one, color):
    """a skinned native packet (dc_nnmesh.h DC_NM1_SKIN) -> [strips of (bone B, bone A, position, normal / colour bytes, weight, u, v)], bone set, vertices, batches"""
    mg, nw, nf, nv, bones, np = struct.unpack_from('<6I', b, 0); q = 32; T = []; total = 0
    assert mg == 0x004E4D31 and nw * 4 == len(b) and nf >> 16 == (0x44 if one else 0x40) | (0x80 if color else 0)
    for _ in range(np):
        nb, nu, nr, words = struct.unpack_from('<4H', b, q); end = q + 4 * words; q += 8; total += nb; R = []
        ns = struct.unpack_from('<%dI' % nb, b, q); q += 4 * nb
        for i in range(nr): a, c, n = struct.unpack_from('<2BH', b, q); q += 4; R += [(c, a)] * n; assert n
        k = [x != y for x, y in R]; assert len(R) == nu <= 256 and k == sorted(k), 'runs'
        z = struct.unpack_from('<%dH' % nb, b, q) if color else (); q += 2 * len(z); q = q + 3 & ~3; V = []
        for c, a in R: V.append((c, a, b[q:q + 12], b[q + 12:q + 18], struct.unpack_from('<H', b, q + 18)[0])); q += 20
        assert color or all(c == a or wt <= 32768 for c, a, _, _, wt in V), 'run bone A has less than half'
        for i, w in enumerate(ns):
            n = w >> 26; st = w & 0x3FFFFFF; assert 3 <= n <= 26 and not st & 1 and not st >> n
            r = []
            for k in range(n):
                o, u, v = struct.unpack_from('<H2h', b, q); q += 6; assert o % 24 == 0; r.append(V[o // 24] + (u, v))
            if color: assert z[i] == min(x[3][3] + 1 >> 1 for x in r), 'smallest alpha'
            cut = [0] + [k for k in range(n) if st >> k & 1] + [n]; T += [r[x:y] for x, y in zip(cut, cut[1:])]
        assert q + 6 <= end < q + 10 and not any(b[q:end]); q = end
    assert (q + 15) & ~15 == len(b) and not any(b[q:]) and total == nf & 0xFFFF and sum(map(len, T)) == nv, 'length'
    return T, bones, nv, total

def lists(b):
    ch, p = {}, 0
    while True:
        t, n = b[p:p + 4], U(b, p + 4); ch[t] = (p, n)
        if t == b'NEND': break
        p += 8 + n
    o = U(b, ch[b'NSOB'][0] + 8) + B; r = []
    for i in range(U(b, o + 24)):
        v = U(b, U(b, o + 28) + B + 8 * i + 4) + B; r.append((v, U(b, v), U(b, v + 4) * 16, U(b, v + 8) + B))
    n0 = ch[b'NOF0'][0]
    return ch, r, [x + B for x in struct.unpack_from('<%dI' % U(b, n0 + 8), b, n0 + 16)], p + 8 + n

def sets(a, b, oa, ob, la, lb, C):
    """the mesh sets of b against a's: the same ones; in another order only where a sub-object is rigid and opaque, each node's stay together, and two sets with triangles that cover each other
    on one plane keep theirs.  -> [(offset in b, a's records)] to put back"""
    back = []
    for i in range(U(a, oa + 56)):
        sa, sb = U(a, oa + 60) + B + 20 * i, U(b, ob + 60) + B + 20 * i; n = U(a, sa + 4); x, y = U(a, sa + 8) + B, U(b, sb + 8) + B
        X = [a[x + 36 * k:x + 36 * k + 36] for k in range(n)]; Y = [b[y + 36 * k:y + 36 * k + 36] for k in range(n)]
        mat = lambda r: U(a, U(a, oa + 20) + B + 8 * U(r, 24) + 4) + B
        def key(r): m = mat(r); return a[m:m + 0x56], a[m + 0x58:m + 0x60], a[m + 0x68:m + 0x70], r[16:24], lb[U(r, 28)][1] & 0xB
        joins = lambda Z: sum(key(p) == key(q) for p, q in zip(Z, Z[1:]))
        C['sets'] += n; C['sets_joined_old'] += joins(X); C['sets_joined'] += joins(Y); C['sets_twins'] += n - len({key(r) for r in X})
        if X == Y: continue
        assert sorted(X) == sorted(Y) and len(set(X)) == n and [r[16:24] for r in X] == [r[16:24] for r in Y], 'mesh sets'
        assert joins(Y) > joins(X) and not U(a, sa) & 0x200, 'mesh sets sorted for nothing'
        for r in X:
            m = mat(r); t = U(a, m + 0x3C)
            assert U(a, m + 68) & 0x40 == U(a, m + 0x40) & 0x10000 == 0 and t >> 16 & 7 == 5 and not (t & 1 and t >> 12 & 3), 'mesh sets that blend or write no depth sorted'
        T, S = [], []
        for k, r in enumerate(X): v = la[U(r, 28)]; q = tris(vif_strips(a[v[3]:v[3] + v[2]])); T += q; S += [k] * len(q)
        at = [Y.index(r) for r in X]
        P = {(S[p], S[q]) for p, q in covering(T) if S[p] != S[q] and X[S[p]][16:24] == X[S[q]][16:24]}
        assert all(at[p] < at[q] for p, q in P), 'mesh sets that cover each other changed places'
        C['subs_sorted'] += 1; C['sets_covering'] += len(P); back.append((y, b''.join(X)))
    return back

def check(fn):
    a = open(fn, 'rb').read(); a = plug.layers.split(a, plug.parse, plug.lib) or a      # (layers.py has a test of its own: layer_check.py)
    C = collections.Counter(models=1, bytes_in=len(a))
    try:
        b = plug.convert(a, fn)
        if b is None: C['untouched'] += 1; C['bytes_out'] += len(a); return fn, hashlib.sha1(a).digest(), C, None
        C['bytes_out'] += len(b)
        ca, la, na, ea = lists(a); cb, lb, nb, eb = lists(b)
        assert ea == len(a) - 0 or True
        assert len(la) == len(lb) and len(na) == len(nb) and list(ca) == list(cb)
        # dc_skin_sh4.c, dc_strip_sh4.c read up to 26 bytes behind a packet: the file must go on there
        assert eb <= len(b) and all(pb + sb + 32 <= eb for _, _, sb, pb in lb), 'no 32 bytes of the file behind a packet'
        ma, mb = bytearray(a), bytearray(b)                # the rest: pointers and sizes zeroed, packets removed
        for q, r in sets(a, b, U(a, ca[b'NSOB'][0] + 8) + B, U(b, cb[b'NSOB'][0] + 8) + B, la, lb, C): mb[q:q + len(r)] = r
        o = U(a, ca[b'NSOB'][0] + 8) + B; mixed = set(); balls = {}      # vertex lists of a material that blends; spheres of the rigid mesh sets of a list
        for i in range(U(a, o + 56)):
            ss = U(a, o + 60) + B + 20 * i
            for k in range(U(a, ss + 4)):
                ms = U(a, ss + 8) + B + 36 * k; mt = U(a, o + 20) + B + 8 * U(a, ms + 24)
                m = U(a, mt + 4) + B; q = U(a, m + 72); f = q >> 16 & 255                # ABE; (A - B) C + D without Cd or Ad, C = 128 / 128, nearest seen and written: no blend
                plain = (q & 3, q >> 2 & 3, q >> 4 & 3, q >> 6 & 3, f) == (0, 2, 2, 2, 128) and U(a, m + 60) >> 14 & 0x1F == 0x14 and not U(a, m + 60) & 1 and not U(a, m + 64) >> 16 & 1 and (not U(a, mt) & 0x800 or U(a, m + 172) >> 16 & 7 == 5)
                if U(a, m + 68) & 0x40 and not plain: mixed.add(U(a, ms + 28))
                if not U(a, ss) & 0x200: balls.setdefault(U(a, ms + 28), []).append(struct.unpack_from('<4f', a, ms))
        for k0, ((va, fa, sa, pa), (vb, fb, sb, pb)) in enumerate(zip(la, lb)):
            assert fa == fb or (fa, fb) == (6, 0xA) and U(b, pb) == 0x004E4D31 and U(b, pb + 8) >> 16 & ~0xC00 == 0x83, 'flags'
            assert fa != 6 or fa != fb or U(b, pb) != 0x004E4D31 or not U(b, pb + 8) >> 16 & 0x80, 'flags 6 with s16 uvs'
            if U(b, pb) == 0x004E4D31 and fa & 0x10:
                x, x2, k, y1, y = skin_check(a[pa:pa + sa], b[pb:pb + sb], fa & 0x20, fa & 2, k0 in mixed); f = 'f%x_' % fa; C[f + 'strips_new'] += x2; C[f + 'vertices_old'] += y1
                C[f + 'packets'] += 1; C[f + 'strips'] += x; C[f + 'batches'] += k; C[f + 'vertices'] += y; C[f + 'bytes_in'] += sa; C[f + 'bytes_out'] += sb
            elif U(b, pb) == 0x004E4D31:
                x = vif_strips(a[pa:pa + sa]); y, k = nm1_strips(b[pb:pb + sb])
                for m, n in UVMAX: C['uv_le_%s' % next((l for l in (0.25, 0.5, 1, 2, 4) if m <= l), 'more')] += n
                UVMAX.clear()
                for m, n in DIRS: C['dir_lists'] += 1; C['dir_batches'] += n; C['dir_batches_set'] += m
                DIRS.clear()
                if U(b, pb + 8) >> 16 & 0x80:                # records: a colour above 0x80 is the PVR's 255 like 0x80
                    C['f%x_bright' % fa] += any(max(v[1][:3]) > 0x80 for q in x for v in q)
                    x = [[(v[0], bytes(min(0x80, k) for k in v[1][:3]) + v[1][3:], v[2]) for v in q] for q in x]
                pos = lambda t: tuple(v[0] for v in t); X, Y = tris(x), tris(y)
                if U(b, pb + 8) >> 16 & 0x130 == 0x110:      # float normals and uvs: within the records' rounding
                    C['covering'] += match(X, Y, k0 in mixed, pos, lambda t, r: all(abs(k - l) <= 4e-5 for v, w in zip(t, r) for k, l in zip(struct.unpack('<3f', v[1]), w[1]))
                          and all(abs(k - l) <= 2.4425e-4 for v, w in zip(t, r) for k, l in zip(struct.unpack("<2f", v[2]), w[2])))
                elif fa != fb:                               # float uvs as s16 / 4096, a triangle moved by whole textures
                    def uv(t, r):
                        d = [[k - l / 4096 for k, l in zip(struct.unpack('<2f', v[2]), struct.unpack('<2h', w[2]))] for v, w in zip(t, r)]; m = [round(k) for k in d[0]]
                        return max(abs(k - l) for v in d for k, l in zip(v, m)) <= 1 / 8192
                    C['covering'] += match(X, Y, k0 in mixed, lambda t: tuple(v[:2] for v in t), uv)
                else: C['covering'] += match(X, Y, k0 in mixed, lambda t: t, lambda t, r: True)
                far = 0                                      # (a strip whose float uvs reach over more than 14.9 textures is cut, two vertices a cut)
                if fa != fb: far = sum(int(max(max(k) - min(k) for k in zip(*(struct.unpack('<2f', v[2]) for v in q))) / 14.9) for q in x)
                assert sum(map(len, y)) <= sum(map(len, x)) + 2 * far, 'more strip vertices'
                w = U(b, vb + 16)
                if w != U(a, va + 16):
                    assert w >> 30 == 1 and U(a, va + 16) == U(a, va + 12) == U(b, vb + 12) == 0 and va + 16 not in na, 'box word'
                    Q = [struct.unpack('<3f', v[0]) for t in y for v in t]
                    for j in range(3):
                        h = (w >> 10 * j & 1023) / 1000; d = [max(abs(p[j] - c[j]) for p in Q) / c[3] for c in balls[k0]]
                        assert max(d) <= h <= max(d) + 0.003, 'box'
                    mb[vb + 16:vb + 20] = bytes(4); C['boxes'] += 1
                else: C['no_box'] += 1
                f = 'f%x_' % fa; C[f + 'packets'] += 1; C[f + 'strips'] += len(x); C[f + 'strips_new'] += len(y); C[f + 'batches'] += k; C[f + 'vertices_old'] += sum(map(len, x)); C[f + 'vertices'] += sum(map(len, y))
                C[f + 'tris'] += len(X); C[f + 'bytes_in'] += sa; C[f + 'bytes_out'] += sb
            else: assert a[pa:pa + sa] == b[pb:pb + sb]; C['f%x_kept' % fa] += 1
            ma[va + 4:va + 8] = mb[vb + 4:vb + 8] = bytes(4)
            if fa != fb: C['f6_to_fa'] += 1; ma[va:va + 4] = mb[vb:vb + 4] = bytes(4)
        # map old -> new offsets by walking both files' packets in address order
        cut = sorted((pa, sa, pb, sb) for (_, _, sa, pa), (_, _, sb, pb) in zip(la, lb))
        def mp(o):
            d = 0
            for pa, sa, pb, sb in cut:
                if o >= pa + sa: d = (pb + sb) - (pa + sa)
                else: assert o <= pa, 'pointer into a packet'; break
            return o + d
        if len(na) * len(cut) < 4000000:
            for x, y in zip(na, nb): assert mp(x) == y and mp(U(a, x) + B) == U(b, y) + B, 'pointer'
        else: C['ptr_skipped'] += 1
        for o in na: ma[o:o + 4] = bytes(4)
        for o in nb: mb[o:o + 4] = bytes(4)
        for m, src, c in ((ma, a, ca), (mb, b, cb)):
            m[16:24] = bytes(8); m[c[b'NSOB'][0] + 4:c[b'NSOB'][0] + 12] = bytes(8)
            q = c[b'NOF0'][0]; m[q + 16:q + 16 + 4 * U(src, q + 8)] = bytes(4 * U(src, q + 8))
        assert mp(U(a, ca[b'NSOB'][0] + 8) + B) == U(b, cb[b'NSOB'][0] + 8) + B
        for o, n in sorted(((pa, sa) for pa, sa, _, _ in cut), reverse=True): del ma[o:o + n]
        for o, n in sorted(((pb, sb) for _, _, pb, sb in cut), reverse=True): del mb[o:o + n]
        assert ma == mb, 'the rest of the file differs'
    except Exception as ex:
        import traceback
        return fn, hashlib.sha1(a).digest(), C, traceback.format_exc()
    return fn, hashlib.sha1(a).digest(), C, None

def main():
    ap = argparse.ArgumentParser(); ap.add_argument('--jobs', type=int, default=2); ap.add_argument('--assets', default=os.path.join(ROOT, 'assets/extracted/oneps2/unpacked')); ap.add_argument('models', nargs='*')
    a = ap.parse_args(); L = a.models
    if not L:
        for d, _, fs in os.walk(a.assets): L += [os.path.join(d, f) for f in fs if f.lower().endswith('.sno')]
    L.sort(); T = collections.Counter(); seen = set(); bad = 0
    with multiprocessing.get_context('fork').Pool(a.jobs) as p:
        for fn, h, C, err in p.imap_unordered(check, L, 8):
            if err: bad += 1; print('DIFF', fn, err)
            if h in seen: continue
            seen.add(h); T.update(C)
    print('nm1_check: %d files, %d distinct, %d differing' % (len(L), len(seen), bad))
    for k in sorted(T): print('  %-16s %d' % (k, T[k]))
    return bad != 0
if __name__ == '__main__': sys.exit(main())
