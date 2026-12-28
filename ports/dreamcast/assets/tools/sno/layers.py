"""Two-layer materials: the triangles that need only one of the layers get a one-layer material (build time; docs/PVR.md "Two-layer materials").

An NN material with flag 0x800 draws its mesh twice.  split() finds, triangle by triangle from the textures' texels, where one of the layers can change no pixel:
  added      second layer Cs As + Cd (ALPHA 0x48) with a texture that is black all over the triangle: the first layer alone
  masked     first layer Cs (FIX 0x80), second Cs (1 - Ad) + Cd Ad (ALPHA 0x11), the first one's texture alpha 0 all over the triangle: the second layer alone, drawn like the first
They leave the mesh for one of their own behind it, with a material of 28 words made of the kept layer's.  -> the model file in the original format, or None.

All over the triangle: each texel that a filtered look-up inside it can read, at the size the texture has on the disc (pvrtex.py diet_shift, 1/2 to 1/8 a side): the map is reduced to that (a
texel counts if one of its own does) and widened by one, the triangle looked at every half texel.  Texture coordinates are taken as they stand in the file: the first layer's in both cases (a reflection's come from the normal).
Triangles that lie on one plane with one of the other kind and cover it stay as they were, where the order says which is seen."""
import ctypes, csv, hashlib, math, os, struct, sys

HERE = os.path.dirname(os.path.abspath(__file__)); sys.path[:0] = [os.path.join(HERE, '..'), os.path.join(HERE, '..', 'pvrtex')]
B = 0x20
LEAST = 200                                        # triangles: a mesh of its own costs about 0.05-0.1 ms, a triangle's layer about 0.4 us
u32 = lambda b, o: struct.unpack_from('<I', b, o)[0]

_tex, _sno, _got = {}, {}, {}
def _list(A):
    if not _tex:
        with open(os.path.join(A, 'manifest.csv')) as f:
            for r in csv.DictReader(f):
                p = r['extracted_path']
                if r['format'] == 'svr_texture': _tex.setdefault(os.path.basename(p).lower(), []).append(p)
                elif p.lower().endswith('.sno'): _sno.setdefault(int(r['size']), []).append(p)
_root = lambda: os.environ.get('PVRTEX_ASSETS', os.path.normpath(os.path.join(HERE, '..', '..')))
_up = lambda p: os.path.dirname(os.path.dirname(p))

def homes(b):
    """the archives that have this model"""
    A = _root(); _list(A); return {_up(p) for p in _sno.get(len(b), []) if open(os.path.join(A, p), 'rb').read() == b}

def textures(name, home=()):
    """every distinct texture of the disc with this file name: (array h, w, RGBA; the shifts (u, v) of its size on the disc).  home (homes()): where each of these archives has one of join.tsv by this
    name, those alone, as join.py stores them"""
    import numpy as np, join, pvrtex, svr
    A = _root(); _list(A); o = {}
    for p in _tex.get(name.lower(), []):
        if p not in _got:
            q = os.path.join(A, p); h = hashlib.sha1(open(q, 'rb').read()).hexdigest()
            if h in join.OF: t, s = join.pair(h)[join.OF[h].index(h)], (0, 0); t = np.pad(t, ((0, 0), (0, 0), (0, 1)), constant_values=255)      # (at the disc's size already)
            else: t = np.asarray(svr.decode(q).convert('RGBA')).astype(int); s = pvrtex.diet_shift(pvrtex.path_class(p), t.shape[1], t.shape[0])
            _got[p] = h, t, s
        o[p] = _got[p]
    own = {_up(p): x for p, x in o.items() if _up(p) in home and x[0] in join.OF}
    return [(t, s) for t, s in {h: (t, s) for h, t, s in (own if home and len(own) == len(home) else o).values()}.values()]

def reach(m, sh):
    """map of the texels that count -> at the size on the disc, widened by one texel each way (the texture repeats)"""
    import numpy as np
    m = np.asarray(m, bool); h, w = m.shape; m = m.reshape(h >> sh[1], 1 << sh[1], w >> sh[0], 1 << sh[0]).any((1, 3))
    for a in (0, 1): m = m | np.roll(m, 1, a) | np.roll(m, -1, a)
    return m

def clear(m, uv):
    """no texel that counts anywhere in the triangle"""
    import numpy as np
    h, w = m.shape; a = np.array(uv, float) * (w, h)
    if not np.isfinite(a).all(): return False
    e, f = a[1] - a[0], a[2] - a[0]; n = 2 * int(math.ceil(max(np.abs(e).max(), np.abs(f).max(), np.abs(e - f).max()))) + 1
    if n > 2000: return False
    s, t = np.meshgrid(np.arange(n + 1) / n, np.arange(n + 1) / n); k = s + t <= 1 + 1e-9
    p = np.floor(a[0] + s[k][:, None] * e + t[k][:, None] * f).astype(int)
    return not m[p[:, 1] % h, p[:, 0] % w].any()

def kind(w, names, home):
    """material words (two layers of 28) -> (kept layer, maps of the texels of the first u v that count: none in the triangle: the other layer goes), None: neither"""
    if len(w) != 56 or w[21] & 0xFFFF or w[49] & 0xFFFF or max(w[21], w[49]) >> 16 >= len(names): return None      # (textures that repeat)
    t = [textures(names[w[k] >> 16], home) for k in (21, 49)]
    if not t[0] or not t[1]: return None
    if w[46] == 0x48 and w[45] & 0x60 == 0x40 and w[20] & 0xFF00 == w[48] & 0xFF00 == 0x100:                       # no fog; both by the vertices' u v
        return 0, [reach(x[:, :, :3].max(2) > 0, sh) for x, sh in t[1]]
    if w[46] == 0x11 and w[18] == 0x8000A8 and w[45] & 0x60 == w[17] & 0x60 and w[20] & 0xFF00 == 0x100 and not w[15] & 1 and w[43] in (w[15], w[15] | 1, w[15] | 0xD) and all((x[:, :, 3] > 0).all() for x, _ in t[1]):
        return 1, [reach(x[:, :, 3] > 0, sh) for x, sh in t[0]]

def batches(w, flags, parse):
    """mesh packet -> strips of vertices (words that move together, position, u v), and how to write strips again; None: not such a packet"""
    raw = lambda a, n: struct.pack('<%dI' % n, *w[a:a + n])
    if flags & 0x10:
        out, p, top = [], 0, 0x200
        while any(w[p:]):
            while w[p] == 0: p += 1
            if w[p] != 0x01000404: return None
            p += 1
            if not any(w[p:]): break
            while w[p] == 0: p += 1
            n = ((w[p] >> 16 & 0xFF) - 2) // 3
            if not 3 <= n <= 26 or w[p] != (0x6C000000 | (2 + 3 * n) << 16 | top) or w[p + 1] != n: return None
            r = [raw(p + 9 + 12 * i, 12) for i in range(n)]; tag = w[p + 6:p + 9]; p += 9 + 12 * n; top ^= 0x200
            while w[p] == 0: p += 1
            if w[p] != 0x17000000: return None
            p += 1; out.append([(v, v[:12], struct.unpack_from('<2f', v, 32)) for v in r])
        def write(S):
            o, top = [], 0x200
            for r in S:
                n = len(r); o.append(0x01000404)
                while len(o) + 1 & 3: o.append(0)
                o += [0x6C000000 | (2 + 3 * n) << 16 | top, n, 0, 0, n * 208, 0x8000 | n, *tag]
                for v in r: o += struct.unpack('<12I', v[0])
                o.append(0x17000000); top ^= 0x200
            o.append(0x01000404); o += [0] * (-len(o) % 4)
            return struct.pack('<%dI' % len(o), *o)
        return (out, write) if out else None
    q = parse(w)
    if q is None or q[0] != 16: return None                # (float normals and u v, the only form of these models)
    out = [[(raw(c + 3 * i, 3) + raw(t + 2 * i, 2), raw(a + 3 * i, 3), struct.unpack('<2f', raw(t + 2 * i, 2))) for i in range(n)] for n, a, c, t in q[1]]
    def write(S):
        o, top = [], 0x200
        for r in S:
            n = len(r); o += [0x01000404, 0x6C020000 | top, n, 0, 0, n * 208, 0x8000 | n, 0x300E4000, 0x412, 0, 0x01000103, 0x78000000 | n << 16 | top + 2]
            for v in r: o += struct.unpack('<3I', v[1])
            o.append(0x78000000 | n << 16 | top + 3)
            for v in r: o += struct.unpack_from('<3I', v[0])
            o.append(0x74000000 | n << 16 | top + 4)
            for v in r: o += struct.unpack_from('<2I', v[0], 12)
            o.append(0x17000000); top ^= 0x200
        o.append(0x01000404); o += [0] * (-len(o) % 4)
        return struct.pack('<%dI' % len(o), *o)
    return out, write

def runs(S, take):
    """the triangles of the strips with take[number], as strips: each run of neighbours one, from an odd place with its first corner twice (the winding)"""
    out, k = [], 0
    for r in S:
        i = 0
        while i < len(r) - 2:
            j = i
            while j < len(r) - 2 and take[k + j]: j += 1
            if j > i: out.append(([r[i]] if i & 1 else []) + r[i:j + 2])
            i = max(j, i + 1)
        k += len(r) - 2
    return out

def split(b, parse, lib):
    if b[:4] != b'NSIF': return None
    ch, p = {}, 0
    while True:
        t, n = b[p:p + 4], u32(b, p + 4); ch[t] = (p, n)
        if t == b'NEND': break
        p += 8 + n
    op, on = ch[b'NSOB']; n0, nn = ch[b'NOF0']; end = op + 8 + on; obj = u32(b, op + 8) + B
    nmat, pmat, nvtx, pvtx, nsub, psub = (u32(b, obj + k) for k in (16, 20, 24, 28, 56, 60))
    if not any(u32(b, pmat + B + 8 * i) & 0x800 for i in range(nmat)): return None
    names, home = [], homes(b)
    if b'NSTL' in ch:
        q = u32(b, ch[b'NSTL'][0] + 8) + B; n, q = u32(b, q), u32(b, q + 4) + B
        for i in range(n): x = u32(b, q + 20 * i + 4); names.append(b[x + B:b.index(b'\0', x + B)].decode('latin1') if x else '')
    MS = [(s, k, u32(b, psub + B + 20 * s + 8) + B + 36 * k) for s in range(nsub) for k in range(u32(b, psub + B + 20 * s + 4))]
    uses = [u32(b, m + 28) for _, _, m in MS]
    sets, cut, own, kinds = {}, [], {}, {}                  # (sub-object, mesh set) -> (own material, packet or None: the whole mesh changes its material); packets that shrink; new materials
    for s, k, m in MS:
        mt, vl = u32(b, m + 24), u32(b, m + 28)
        if not u32(b, pmat + B + 8 * mt) & 0x800 or uses.count(vl) != 1: continue
        if mt not in kinds: kinds[mt] = kind(struct.unpack_from('<56I', b, u32(b, pmat + B + 8 * mt + 4) + B), names, home)
        if kinds[mt] is None: continue
        keep, maps = kinds[mt]; v = u32(b, pvtx + B + 8 * vl + 4) + B; qwc, pk = u32(b, v + 4), u32(b, v + 8) + B
        r = batches(struct.unpack_from('<%dI' % (4 * qwc), b, pk), u32(b, v), parse)
        if r is None: continue
        S, write = r; T = [x[i:i + 3] for x in S for i in range(len(x) - 2)]; area = [len({y[1] for y in t}) == 3 for t in T]
        one = [a and all(clear(x, [y[2] for y in t]) for x in maps) for t, a in zip(T, area)]
        if sum(one) < LEAST and sum(one) < sum(area): continue
        if sum(one) < sum(area):
            n = len(T); M = ctypes.create_string_buffer(n * n); lib().before(n, b''.join(y[1] for t in T for y in t), (ctypes.c_int * n)(*range(n)), n, M)
            near = [[] for _ in T]
            at = M.raw.find(b'\1')
            while at >= 0: i, j = divmod(at, n); near[i].append(j); near[j].append(i); at = M.raw.find(b'\1', at + 1)
            todo = [i for i in range(n) if area[i] and not one[i]]
            while todo:
                for j in near[todo.pop()]:
                    if one[j]: one[j] = False; todo.append(j)
            if sum(one) < LEAST: continue
        mat = own.setdefault((mt, keep), nmat + len(own))
        if sum(one) == sum(area): sets[s, k] = (mat, None); continue
        sets[s, k] = (mat, (vl, write(runs(S, one)))); cut.append((pk, 16 * qwc, write(runs(S, [a and not o for a, o in zip(area, one)])), v))
    if not sets: return None
    # ---- the file again: shorter packets, the new things behind the object's data, every pointer moved
    tail, ptr = bytearray(), []                             # ptr: (place in the tail, target as an old file offset, or ('t', place in the tail))
    def add(x):
        o = len(tail); tail.extend(x); tail.extend(bytes(-len(tail) % 16)); return o
    lists = []
    for key in sorted(sets):
        mat, new = sets[key]
        if new:
            vl, data = new; v = u32(b, pvtx + B + 8 * vl + 4) + B; q = add(data); o = add(struct.pack('<5I', u32(b, v), len(data) // 16, 0, u32(b, v + 12), 0)); ptr.append((o + 8, ('t', q)))
            if u32(b, v + 12): ptr.append((o + 16, u32(b, v + 16) + B))
            sets[key] = (mat, nvtx + len(lists)); lists.append(o)
    head = {}                                               # words of the old file: offset -> value or tail place
    def table(at, old, n, new):
        """an array of n entries {word, pointer} at old, with the tail places new behind it"""
        o = add(b[old + B:old + B + 8 * n] + bytes(8 * len(new)))
        for i in range(n): ptr.append((o + 8 * i + 4, u32(b, old + B + 8 * i + 4) + B))
        for i, (f, x) in enumerate(new): struct.pack_into('<I', tail, o + 8 * (n + i), f); ptr.append((o + 8 * (n + i) + 4, ('t', x)))
        head[at] = n + len(new); head[at + 4] = ('t', o)
    M = []
    for (mt, keep), _ in sorted(own.items(), key=lambda x: x[1]):
        w = list(struct.unpack_from('<56I', b, u32(b, pmat + B + 8 * mt + 4) + B)); x = w[28 * keep:28 * keep + 28]
        x[15:19] = w[15:19]; x[25] = w[25]                  # (tested, written and blended as the first layer)
        M.append((0x400, add(struct.pack('<28I', *x))))
    table(obj + 16, pmat, nmat, M)
    if lists: table(obj + 24, pvtx, nvtx, [(0, o) for o in lists])
    for s in range(nsub):
        ss = psub + B + 20 * s; n, at = u32(b, ss + 4), u32(b, ss + 8) + B
        if not any((s, k) in sets for k in range(n)): continue
        o = []
        for k in range(n):
            r = b[at + 36 * k:at + 36 * k + 36]; mat, vl = sets.get((s, k), (None, None))
            if mat is None or vl is not None: o.append(r)
            if mat is not None: o.append(r[:24] + struct.pack('<I', mat) + (struct.pack('<I', vl) if vl is not None else r[28:32]) + r[32:])
        head[ss + 4] = len(o); head[ss + 8] = ('t', add(b''.join(o)))
    tail.extend(bytes(-len(tail) % 16)); cut.sort(); ends = [(p + z, z - len(d)) for p, z, d, _ in cut]
    new = lambda o: o - sum(d for e, d in ends if o >= e)
    base = new(end); place = lambda x: base + x[1] if isinstance(x, tuple) else new(x)
    f = bytearray(b)
    for p, z, d, v in cut: struct.pack_into('<I', f, v + 4, len(d) // 16)
    ofs = [x + B for x in struct.unpack_from('<%dI' % u32(b, n0 + 8), b, n0 + 16)]
    for o in ofs: struct.pack_into('<I', f, o, new(u32(b, o) + B) - B)
    for o, x in head.items(): struct.pack_into('<I', f, o, place(x) - B if isinstance(x, tuple) else x)
    if op + 8 not in ofs: struct.pack_into('<I', f, op + 8, new(obj) - B)
    for o, x in ptr: struct.pack_into('<I', tail, o, place(x) - B)
    size = base + len(tail) - new(op) - 8; struct.pack_into('<I', f, op + 4, size)
    out, p = [], 0
    for q, z, d, _ in cut: out += [f[p:q], d]; p = q + z
    out += [f[p:end], tail]; N = sorted([new(o) - B for o in ofs] + [base + o - B for o, _ in ptr])
    nof = struct.pack('<2I', len(N), u32(b, n0 + 12)) + struct.pack('<%dI' % len(N), *N); nof += bytes(-(len(nof) + 8) % 16)
    at = base + len(tail); out += [b'NOF0' + struct.pack('<I', len(nof)) + nof, b[n0 + 8 + nn:]]
    r = bytearray(b''.join(bytes(x) for x in out)); struct.pack_into('<3I', r, 16, at - B, at, len(nof) + 8)
    if (u32(b, 16), u32(b, 20), u32(b, 24)) != (n0 - B, n0, nn + 8): raise ValueError('layers: header')
    return bytes(r)
