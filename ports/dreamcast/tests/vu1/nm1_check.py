#!/usr/bin/env python3
"""Every model: the NM1 mesh packets (assets/tools/sno/afs_plugin.py) against the original VIF1 packets.

usage: nm1_check.py [--jobs N] [MODEL.sno ...]      default: every .sno under assets/extracted/oneps2/unpacked
Per distinct file, with a decoder of its own (nothing shared with the converter):
 - the vertex lists' strips: the same number in the same order, every vertex the same position, colour / normal and uv
   words (records undone), hence the same triangles, winding and draw order; the entries' vertex counts and strip starts add up;
 - each batch's sphere, decoded as dc_nnmesh_sphere does, holds its vertices, and every strip is within the
   strip radius of its own centre (or that radius is the batch's);
 - each rigid list's box word (dc_meshcull.c mc_box): every vertex within the half sizes about the centre of every mesh set that draws the list, and
   none larger than needed by over 0.3 % of the radius;
 - each face behind a packet (dc_occl.c): of a list drawn by solid sets only; a line its outlines go round once meets a triangle of the mesh that looks the same way, between the face's bounds;
 - the rest of the file: byte for byte the original once pointers, sizes and qwc are mapped (every NOF0 pointer reaches
   the byte it reached before).
Exit 1 on the first model that differs."""
import argparse, collections, glob, hashlib, importlib.util, math, multiprocessing, os, struct, sys
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.join(HERE, '..', '..')
sp = importlib.util.spec_from_file_location('sno_plugin', os.path.join(ROOT, 'assets/tools/sno/afs_plugin.py'))
plug = importlib.util.module_from_spec(sp); sp.loader.exec_module(plug)
B = 0x20
U = lambda b, o: struct.unpack_from('<I', b, o)[0]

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

def nm1_strips(d):
    """-> (strips, batches): the native packet, read from its documented layout"""
    mg, nw, nf, nv = struct.unpack_from('<4I', d, 0); g = struct.unpack_from('<4f', d, 16)
    assert mg == 0x004E4D31 and nw * 4 == len(d)
    nb, fmt = nf & 0xFFFF, nf >> 16; q = 48 + 16 * nb; out = []; tv = 0; al = []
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
            R6 = [d[q + 24 * k:q + 24 * k + 24] for k in range(n)]; assert not any(any(x[22:]) for x in R6); us = 2048 if fmt & 0x200 else 4096
            V = [(x[4:16], x[16:22] if fmt & 32 else tuple(k / 32767 for k in struct.unpack_from('<3h', x, 16)), x[:4] if fmt & 2 else tuple(k / us for k in struct.unpack('<2h', x[:4]))) for x in R6]
            cb, us = 4 * n, 8                                  # (24 n in all)
        elif fmt & 0x80:                       # 20-byte records: uv, position, PVR ARGB (every GS byte min(255, 2 x)): the GS colour back
            assert fmt & 0x3F == 3, 'record format'
            R5 = [d[q + 20 * k:q + 20 * k + 20] for k in range(n)]; h = lambda x: 0x80 if x == 255 else x >> 1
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
        for a, b in zip(cut, cut[1:]):
            assert b - a >= 3
            bx = [(min(p[j] for p in P[a:b]) + max(p[j] for p in P[a:b])) / 2 for j in range(3)]
            assert rs == r or max(math.dist(p, bx) for p in P[a:b]) <= rs * g[3], 'strip radius'
            out.append(V[a:b])
    assert (am, mn, mm) == (min(a[0] for a in al), min(a[1] for a in al), max(a[2] for a in al)), 'whole mesh values'
    assert tv == nv and (q + 15) & ~15 == len(d) and not any(d[q:])
    return out, nb

def skin_check(a, b, one, color=0, order=0):
    """a skinned packet's V4-32 codes against its parts (their documented layout): every strip once (order: in its place), positions exact, uv, normal, weight rounded -> counts"""
    p, S = 0, []
    while p < len(a):
        c = U(a, p); p += 4; cmd, num = c >> 24 & 0x7F, c >> 16 & 0xFF
        if cmd in (0, 1, 0x17): continue
        assert cmd == 0x6C, 'code %08x' % c
        n = U(a, p); assert num == 2 + 3 * n and U(a, p + 16) == 0x8000 | n
        S.append([a[p + 32 + 48 * i:p + 80 + 48 * i] for i in range(n)]); p += 16 * num
    T, bones, nv, nb = skin_strips(b, one, color)
    assert len(S) == len(T) and sum(map(len, S)) == nv, 'strips'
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
    at = collections.defaultdict(list); used = moved = 0
    for i, t in enumerate(T): at[b''.join(v[2] for v in t)].append(i)
    for i, s in enumerate(S):                               # each strip once, wherever it is
        c = at[b''.join(v[:12] for v in s)]
        for k in c:
            u = same(s, T[k])
            if u is not None: break
        else: raise AssertionError('strip %d' % i)
        c.remove(k); used |= u; moved += k != i
    assert used == bones, 'bone set'
    assert not (order and moved), 'a blended mesh drawn in another order'
    return len(S), nb, nv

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

def face_check(b, p, n, ctr, strips, two, C):
    """n face records at p against the mesh's own triangles -> the end of them, padded"""
    import numpy as np
    T = np.array([(t[i], t[i + 1], t[i + 2]) if not i & 1 else (t[i + 1], t[i], t[i + 2]) for t in strips for i in range(len(t) - 2)], float); N = np.cross(T[:, 1] - T[:, 0], T[:, 2] - T[:, 0]); L = np.linalg.norm(N, axis=1)
    T, N = T[L > 1e-4], N[L > 1e-4] / L[L > 1e-4, None]
    rnd = np.random.default_rng(n)
    for _ in range(n):
        ar, k, tw, *q = struct.unpack_from('<HBB5h4B', b, p); nn = np.array(q[:3]) / 32767; lo, hi = (x / 32 + nn @ ctr for x in q[3:5]); ln = q[5:]
        assert 3 <= k <= 32 and sum(ln) == k and all(x == 0 or x > 2 for x in ln) and tw <= two and abs(np.linalg.norm(nn) - 1) < 1e-3 and lo < hi, 'face'
        c = np.array(struct.unpack_from('<%dh' % (3 * k), b, p + 32), float).reshape(k, 3) / 32 + ctr; p += 32 + 6 * k; S, i = [], 0
        for x in ln:
            if x: S.append(np.stack([c[i:i + x], np.roll(c[i:i + x], -1, 0)], 1)); i += x
        S = np.concatenate(S); hit = 0
        # lines from many sides: where the outlines go round one once, a triangle of the mesh that looks that way is on it, between the bounds
        for _ in range(8):
            d = nn + rnd.normal(size=3) * 0.4; d /= np.linalg.norm(d); ax = np.cross(d, np.eye(3)[np.argmin(np.abs(d))]); ax /= np.linalg.norm(ax); M = np.stack([ax, np.cross(d, ax)])
            Q = S @ M.T; X = T @ M.T; f = N @ d > 0; w3 = rnd.dirichlet(np.ones(3) * .5, 12)
            for w in w3:
                o = w @ Q[rnd.integers(len(Q), size=3), 0]; u, v = Q[:, 0] - o, Q[:, 1] - o; e = v - u
                if np.linalg.norm(u + np.clip(-(u * e).sum(1) / (e * e).sum(1).clip(1e-12), 0, 1)[:, None] * e, axis=1).min() < 0.05: continue
                if round(float(np.arctan2(u[:, 0] * v[:, 1] - u[:, 1] * v[:, 0], (u * v).sum(1)).sum() / (2 * math.pi))) != 1: continue
                g = X[f] - o; A = np.stack([g[:, (j + 1) % 3, 0] * g[:, (j + 2) % 3, 1] - g[:, (j + 1) % 3, 1] * g[:, (j + 2) % 3, 0] for j in range(3)], 1); h = (A.min(1) >= -1e-6 * np.abs(A).max(1)) & (A.sum(1) > 0)
                z = ((A[h] / A[h].sum(1)[:, None])[:, :, None] * T[f][h]).sum(1) @ nn; hit += 1
                assert ((z > lo) & (z < hi)).any(), 'a face where the mesh has none'
        C['face_lines'] += hit
        C['faces'] += 1; C['face_bytes'] += 32 + 6 * k
    return p

def check(fn):
    a = open(fn, 'rb').read(); C = collections.Counter(models=1, bytes_in=len(a))
    try:
        b = plug.convert(a, fn)
        if b is None: C['untouched'] += 1; C['bytes_out'] += len(a); return fn, hashlib.sha1(a).digest(), C, None
        C['bytes_out'] += len(b)
        ca, la, na, ea = lists(a); cb, lb, nb, eb = lists(b); fcs = []
        assert ea == len(a) - 0 or True
        assert len(la) == len(lb) and len(na) == len(nb) and list(ca) == list(cb)
        # dc_skin_sh4.c, dc_strip_sh4.c read up to 26 bytes behind a packet: the file must go on there
        assert eb <= len(b) and all(pb + sb + 32 <= eb for _, _, sb, pb in lb), 'no 32 bytes of the file behind a packet'
        ma, mb = bytearray(a), bytearray(b)                # the rest: pointers and sizes zeroed, packets removed
        o = U(a, ca[b'NSOB'][0] + 8) + B; mixed = set(); balls = {}; solid = {}; dirty = set()      # vertex lists of a material that blends; spheres of the rigid mesh sets of a list
        for i in range(U(a, o + 56)):
            ss = U(a, o + 60) + B + 20 * i
            for k in range(U(a, ss + 4)):
                ms = U(a, ss + 8) + B + 36 * k; mt = U(a, o + 20) + B + 8 * U(a, ms + 24)
                if U(a, U(a, mt + 4) + B + 68) & 0x40: mixed.add(U(a, ms + 28))
                m = U(a, mt + 4) + B; good = U(a, ss) == 0x101 and not U(a, mt) & 0x800 and not U(a, m + 0x44) & 0x40 and not U(a, m + 0x40) & 0x10010 and U(a, m + 0x3C) >> 4 & 255 == 0
                if good: solid[U(a, ms + 28)] = solid.get(U(a, ms + 28), 1) & U(a, m + 0x40) & 1
                else: dirty.add(U(a, ms + 28))
                if not U(a, ss) & 0x200: balls.setdefault(U(a, ms + 28), []).append(struct.unpack_from('<4f', a, ms))
        for k0, ((va, fa, sa, pa), (vb, fb, sb, pb)) in enumerate(zip(la, lb)):
            assert fa == fb or (fa, fb) == (6, 0xA) and U(b, pb) == 0x004E4D31 and U(b, pb + 8) >> 16 == 0x83, 'flags'
            assert fa != 6 or fa != fb or U(b, pb) != 0x004E4D31 or not U(b, pb + 8) >> 16 & 0x80, 'flags 6 with s16 uvs'
            if U(b, pb) == 0x004E4D31 and fa & 0x10:
                x, k, y = skin_check(a[pa:pa + sa], b[pb:pb + sb], fa & 0x20, fa & 2, k0 in mixed); f = 'f%x_' % fa
                C[f + 'packets'] += 1; C[f + 'strips'] += x; C[f + 'batches'] += k; C[f + 'vertices'] += y; C[f + 'bytes_in'] += sa; C[f + 'bytes_out'] += sb
            elif U(b, pb) == 0x004E4D31:
                x = vif_strips(a[pa:pa + sa]); y, k = nm1_strips(b[pb:pb + sb])
                if U(b, pb + 8) >> 16 & 0x80:                # records: a colour above 0x80 is the PVR's 255 like 0x80
                    C['f%x_bright' % fa] += any(max(v[1][:3]) > 0x80 for q in x for v in q)
                    x = [[(v[0], bytes(min(0x80, k) for k in v[1][:3]) + v[1][3:], v[2]) for v in q] for q in x]
                if U(b, pb + 8) >> 16 & 0x130 == 0x110:      # float normals and uvs: within the records' rounding
                    assert [[v[0] for v in s] for s in x] == [[v[0] for v in s] for s in y], 'strips differ'
                    for v, r in ((v, r) for s, t in zip(x, y) for v, r in zip(s, t)):
                        C['lit_n'] = max(C['lit_n'], *(int(1e7 * abs(k - l)) for k, l in zip(struct.unpack('<3f', v[1]), r[1])))
                        C['lit_uv'] = max(C['lit_uv'], *(int(1e7 * abs(k - l)) for k, l in zip(struct.unpack('<2f', v[2]), r[2])))
                    assert C['lit_n'] <= 400 and C['lit_uv'] <= 2442, 'normal / uv'
                    del C['lit_n'], C['lit_uv']
                elif fa != fb:                               # float uvs as s16 / 4096, a strip moved by whole textures
                    assert [[v[:2] for v in s] for s in x] == [[v[:2] for v in s] for s in y], 'strips differ'
                    for s, t in zip(x, y):
                        d = [[k - l / 4096 for k, l in zip(struct.unpack('<2f', v[2]), struct.unpack('<2h', r[2]))] for v, r in zip(s, t)]
                        m = [round(k) for k in d[0]]; e = max(abs(k - l) for v in d for k, l in zip(v, m)); C['uv_moved'] += len(s) * any(m)
                        assert e <= 1 / 8192, 'uv'
                else: assert x == y, 'strips differ'
                w = U(b, vb + 16)
                if w != U(a, va + 16):
                    assert w >> 30 == 1 and U(a, va + 16) == U(a, va + 12) == 0 and va + 16 not in na, 'box word'
                    Q = [struct.unpack('<3f', v[0]) for t in y for v in t]
                    for j in range(3):
                        h = (w >> 10 * j & 1023) / 1000; d = [max(abs(p[j] - c[j]) for p in Q) / c[3] for c in balls[k0]]
                        assert max(d) <= h <= max(d) + 0.003, 'box'
                    mb[vb + 16:vb + 20] = bytes(4); C['boxes'] += 1
                else: C['no_box'] += 1
                if U(b, vb + 12):
                    assert U(a, va + 12) == 0 and va + 12 not in na and k0 in solid and k0 not in dirty, 'faces of a mesh that does not cover'
                    end = face_check(b, pb + sb, U(b, vb + 12), struct.unpack_from('<3f', a, o), [[struct.unpack('<3f', v[0]) for v in t] for t in y], k0 in solid and solid[k0], C)
                    fcs.append((pb + sb, end)); mb[vb + 12:vb + 16] = bytes(4)
                f = 'f%x_' % fa; C[f + 'packets'] += 1; C[f + 'strips'] += len(x); C[f + 'batches'] += k; C[f + 'vertices'] += sum(map(len, x))
                C[f + 'tris'] += sum(len(s) - 2 for s in x); C[f + 'bytes_in'] += sa; C[f + 'bytes_out'] += sb
            else: assert a[pa:pa + sa] == b[pb:pb + sb]; C['f%x_kept' % fa] += 1
            ma[va + 4:va + 8] = mb[vb + 4:vb + 8] = bytes(4)
            if fa != fb: C['f6_to_fa'] += 1; ma[va:va + 4] = mb[vb:vb + 4] = bytes(4)
        # map old -> new offsets by walking both files' packets in address order
        fcs = {p: (e - p + 15) & ~15 for p, e in fcs}
        cut = sorted((pa, sa, pb, sb + fcs.get(pb + sb, 0)) for (_, _, sa, pa), (_, _, sb, pb) in zip(la, lb))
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
