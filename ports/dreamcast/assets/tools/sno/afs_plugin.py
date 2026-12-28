"""build_dc_afs.py plugin: .sno models with Dreamcast-native mesh packets (NM1).  docs/VU1.md "Native mesh packets".

A rigid Ninja vertex list {flags, qwc, packet, ..} REFs a prebuilt VIF1 packet: per batch (one triangle strip of 3-26
vertices) 17 words of VIF codes, header and GIF tag, the three vertex streams, MSCNT and alignment NOPs.  The runtime
used to parse those codes into a table (nm_parse) and walk them again whenever the table was full.  Here the table is
built once, at build time, and takes the place of the codes:
    w0 magic, w1 words in the packet, w2 batches | format << 16, w3 vertices, w4-7 sphere grid {origin xyz, step}
    one 16-byte entry for the whole mesh (dc_nm1_all_t: u32 smallest alpha | largest |u| << 8 | |v| << 20, u16 centre x y z, u16 radius / 2, u16 smallest strip radius, u16 largest batch radius)
    one 16-byte entry per batch (struct dc_nnmesh_pk in src/platform/dc_nnmesh.h):
        u32 vertices << 26 | strip starts (bit i: vertex i starts a new strip; the first strip's bit is not set)
        u16 centre x y z on the grid, u16 radius, u16 largest radius of one of its strips, u16 smallest alpha
    the batches' streams, one batch after another: positions, colours (or normals), uvs, copied bit for bit; in the format most
    stage meshes have (V2-16 uvs, no alpha above 0x80; a brighter colour is 255 on the PVR either way) one 20-byte record a vertex instead, in the order the TA loop reads
    it, the colour as the PVR's (records); a lit or environment-mapped mesh (normals, no colours) 24 bytes a vertex (lit)
The strips are not the exporter's (new_strips): the same triangles, each with its winding and its vertices' words, in strips with fewer entries.  A mesh that blends keeps its triangles'
order as well: its strips are only cut where the exporter's join costs more than a start (recode).  Triangles that cover each other on one plane keep their order in every rigid mesh (layers).
Strips are stitched into batches of up to 26 vertices (groups; tiny strips apart from large ones): the strips' vertices one after another, none added,
none changed; at a strip start the runtime ends the TA strip (or sets the GS ADC bit on its first two vertices).
Prelit vertex lists with float uvs (flags 6) become flags 0xA lists, the form of all other stage meshes, where every strip fits s16 uv / 4096 (short_uv): the
game's own table then picks c7a466da / 6acba9e3, the same programs but for that division, in place of d8dd38e2 / c515657b.
A packet whose layout is not exactly the exporter's stays as it is (the VIF1 code path runs it).  A rigid mesh's vertex list gets its box (box_word) in a word the game leaves 0.  Mesh sets of
one state follow each other (sort_sets).  The model file is
compacted (packets are 16-byte aligned, nothing else moves relative to its neighbours) and every pointer in its NOF0
list, the chunk sizes and the header offsets follow, so the original loader and draw code read it unchanged.
tests/vu1/nm1_check.py proves every model: the same triangles with the same vertex words, in the same order where the mesh blends.
"""
import ctypes, hashlib, importlib.util, math, os, struct, subprocess

MAGIC = 0x004E4D31                                 # VIF code 0 (NOP) with a non-zero immediate: never in a PS2 packet
TA, SKIN, BONE1, LIT, UV11, DIR, BOX = 0x80, 0x40, 4, 0x100, 0x200, 0x400, 0x800   # src/platform/dc_nnmesh.h DC_NM1_TA, _SKIN, _BONE1, _LIT, _UV11, _DIR, _BOX
VMAX = 26                                          # vertices of a VU1 batch (the kernels' limit)
B = 0x20                                           # NSIF data base
COL_USN, UV16, SHAPE_L, N16 = 1, 2, 16, 32         # src/platform/dc_sd.h DC_SD_*
TAG1 = (0x300E4000, 0x412, 0)                      # GIF tag words 1-3: PRE, triangle strip with IIP TME FGE; ST RGBAQ XYZF2
f32 = lambda x: struct.unpack('<f', struct.pack('<f', x))[0]

def parse(w):
    """VIF1 mesh packet (words) -> (format, [(vertices, position, colour / normal, uv word offsets)]) or None"""
    e, p, out, fmt, top = len(w), 0, [], None, 0x200
    while True:
        while p < e and w[p] == 0: p += 1
        if p >= e: return None
        if w[p] != 0x01000404: return None
        if not any(w[p + 1:]): return (fmt, out) if out else None      # the exporter's last STCYCL 4/4
        if e - p < 17 or w[p + 1] != (0x6C020000 | top): return None
        n = (w[p + 11] >> 16) & 0xFF
        if not 3 <= n <= VMAX or w[p + 2:p + 6] != (n, 0, 0, n * 208) or w[p + 6:p + 10] != (0x8000 | n,) + TAG1: return None
        if w[p + 10] != 0x01000103 or w[p + 11] != (0x78000000 | n << 16 | (top + 2)): return None
        c = p + 12 + 3 * n
        if c >= e: return None
        k = w[c]
        if k == (0x7E004000 | n << 16 | (top + 3)): f, cw = COL_USN, n
        elif k == (0x78000000 | n << 16 | (top + 3)): f, cw = SHAPE_L, 3 * n
        elif k == (0x79000000 | n << 16 | (top + 3)): f, cw = SHAPE_L | N16, (3 * n + 1) // 2
        else: return None
        u = c + 1 + cw
        if u >= e: return None
        if w[u] == (0x75000000 | n << 16 | (top + 4)): f |= UV16; uw = n
        elif w[u] == (0x74000000 | n << 16 | (top + 4)): uw = 2 * n
        else: return None
        p = u + 1 + uw
        if p >= e or w[p] != 0x17000000 or (fmt is not None and f != fmt): return None
        p += 1; fmt = f; top ^= 0x200
        out.append((n, c - 3 * n, c + 1, u + 1))

def box(P):
    lo = [min(p[j] for p in P) for j in range(3)]; hi = [max(p[j] for p in P) for j in range(3)]
    return [(lo[j] + hi[j]) * 0.5 for j in range(3)], sum(hi[j] - lo[j] for j in range(3))
def dist(P, c): return math.sqrt(max((p[0] - c[0]) ** 2 + (p[1] - c[1]) ** 2 + (p[2] - c[2]) ** 2 for p in P))

_SRC = tuple(os.path.join(os.path.dirname(os.path.abspath(__file__)), f) for f in ('afs_plugin.py', 'strips.c', 'layers.py', '../svr.py', '../pvrtex/pvrtex.py', '../pvrtex/join.py', '../pvrtex/join.tsv'))
_lib = None
def lib():
    """strips.c, built once for each text of it"""
    global _lib
    if _lib is None:
        d = os.path.join(os.path.dirname(_SRC[1]), '..', '..', 'converted'); so = os.path.join(d, 'libstrips-%s.so' % hashlib.sha1(open(_SRC[1], 'rb').read()).hexdigest()[:8])
        if not os.path.exists(so):
            os.makedirs(d, exist_ok=True); tmp = '%s.%d.tmp' % (so, os.getpid())       # (AFS workers may build it at once)
            subprocess.check_call(['cc', '-O2', '-shared', '-fPIC', '-o', tmp, _SRC[1]]); os.replace(tmp, so)
        _lib = ctypes.CDLL(so); _lib.strips.argtypes = [ctypes.c_int, ctypes.c_void_p] + [ctypes.c_int] * 3 + [ctypes.c_uint64, ctypes.c_void_p, ctypes.c_void_p]; _lib.layers.argtypes = [ctypes.c_int, ctypes.c_char_p, ctypes.c_void_p]
        _lib.before.argtypes = [ctypes.c_int, ctypes.c_char_p, ctypes.c_void_p, ctypes.c_int, ctypes.c_char_p]; _lib.before.restype = None
        _lib.turn.argtypes = [ctypes.c_int, ctypes.c_void_p, ctypes.c_char_p, ctypes.c_int] + [ctypes.c_double] * 5 + [ctypes.c_int] + [ctypes.c_void_p] * 2
        _lib.away.argtypes = [ctypes.c_int, ctypes.c_char_p, ctypes.c_char_p, ctypes.c_void_p, ctypes.c_double, ctypes.c_void_p]; _lib.away.restype = None
    return _lib
_s = importlib.util.spec_from_file_location('sno_layers', _SRC[2]); layers = importlib.util.module_from_spec(_s); _s.loader.exec_module(layers)

def recode(T):
    """triangles in their order -> strips of them in that order with the fewest entries: a next triangle on the last edge costs one, on the edge before it two (the corner), a new strip three"""
    lay = []                                               # a triangle: {(last two vertices, 1: an odd one follows): (entries, state before, entries written, 1: a new strip)}
    for t in T:
        cur = {}
        def put(st, c, *b):
            if st not in cur or c < cur[st][0]: cur[st] = (c, *b)
        bs, bc = min(((k, v[0]) for k, v in lay[-1].items()), key=lambda x: x[1]) if lay else (None, 0)
        for a, b, c in (t, t[1:] + t[:1], t[2:] + t[:2]):
            put((b, c, 1), bc + 3, bs, (a, b, c), 1)
            if lay:
                for (x, y, p), v in lay[-1].items():
                    if (a, b) == ((y, x) if p else (x, y)): put((y, c, 1 - p), v[0] + 1, (x, y, p), (c,), 0); put((x, c, p), v[0] + 2, (x, y, p), (x, c), 0)
        lay.append(cur)
    out, cur, st = [], [], min(lay[-1], key=lambda k: lay[-1][k][0]) if lay else None
    for l in reversed(lay):
        _, bs, e, new = l[st]; cur = list(e) + cur; st = bs
        if new: out.append(cur); cur = []
    return out[::-1]

SORT = True                                                # (nm1_check.py's count without: False)
NEW = True                                                 # (tests that compare with the exporter's packets strip by strip: False)
MOVES, TRIES = 60, 3                                       # strips.c: more finds under 0.1 % (docs/VU1.md "New strips")
BATCH, SEEN = 4.0, 0.25                                # groups, strips.c turn: a batch's fixed cost in vertices; 1 / the radius always drawn
def turn(S, V, pos, one):
    """strips (of vertices' numbers) of a mesh -> [the strips of a batch], neighbours together, and where it is drawn from one side (one) those that face one way: the runtime leaves out a batch
    that is wholly turned away"""
    n = len(S); o = (ctypes.c_int * n)(); z = (ctypes.c_int * n)()
    m = lib().turn(n, (ctypes.c_int * n)(*map(len, S)), b''.join(pos(V[k]) for r in S for k in r), VMAX, BATCH, SEEN, 0.05, 3.0, 0.25, one, o, z); out, i = [], 0
    for k in z[:m]: out.append([S[j] for j in o[i:i + k]]); i += k
    return out
def new_strips(strips, key, place, free, pos=None, sizes=None, one=False):
    """strips (lists of vertices) -> strips of at most VMAX vertices with the same triangles.  key(vertex): equal ones are the same vertex; place(vertex): its position (a triangle with
    less than three places is none).  sizes: a list for the number of strips of each batch, if its strips may change places; one: it is drawn from one side.  free: the triangles may be drawn in another order; pos(vertex): its position's bytes, so that triangles which cover each other on one plane keep theirs.  None: no fewer entries than now"""
    if not NEW: return None
    num, V, T = {}, [], []
    for r in strips:
        n = []
        for v in r:
            k = key(v)
            if k not in num: num[k] = len(V); V.append(v)
            n.append(num[k])
        for i in range(len(n) - 2):
            t = (n[i + 1], n[i], n[i + 2]) if i & 1 else (n[i], n[i + 1], n[i + 2])
            if len({place(V[k]) for k in t}) == 3: T.append(t)
    if not T: return None
    def cut(S):                                            # (at an even place: the winding stays; a corner at the cut goes)
        o = []
        for r in S:
            if len(r) <= VMAX: o.append(r); continue
            for i in range(0, len(r) - 2, VMAX - 2): o += recode(area(r[i:i + VMAX]))
        return o
    def area(r): return [t for t in ((r[i + 1], r[i], r[i + 2]) if i & 1 else (r[i], r[i + 1], r[i + 2]) for i in range(len(r) - 2)) if len(set(t)) == 3]
    S = cut(recode(T)) if not free or len(T) < 3 else None
    if S is None:
        S = []; level = (ctypes.c_int * len(T))()
        for g in range(lib().layers(len(T), b''.join(pos(V[k]) for t in T for k in t), level) if pos else 1):
            L = [i for i, x in enumerate(level) if x == g]; m = len(L)
            a = (ctypes.c_int * (3 * m))(*(k for i in L for k in T[i])); o = (ctypes.c_int * (3 * m))(); l = (ctypes.c_int * m)()
            n = lib().strips(m, a, VMAX, MOVES, TRIES, 1, o, l); R, p = [], 0
            for k in l[:n]: R.append(o[p:p + k]); p += k
            first = {}                                     # near the exporter's order: neighbours share a batch
            for i in L: first.setdefault(tuple(sorted(T[i])), i)
            R = sorted(cut(R), key=lambda r: min(first[tuple(sorted(t))] for t in area(r)))
            if sizes is not None: R = turn(R, V, pos, one); sizes += map(len, R); R = [r for g in R for r in g]
            S += R
    if sum(map(len, S)) < sum(map(len, strips)) + (1 if sizes else 0): return [[V[k] for k in r] for r in S]
    if sizes: sizes.clear()

def levels(st, place):
    """skinned strips -> [strips] whose triangles do not cover each other on one plane as the model stands: such a pair (a thin sheet's two sides) has one depth, the later one is seen"""
    T = [t for r in st for t in ((r[i + 1], r[i], r[i + 2]) if i & 1 else (r[i], r[i + 1], r[i + 2]) for i in range(len(r) - 2)) if len(set(map(place, t))) == 3]
    level = (ctypes.c_int * len(T))(); n = lib().layers(len(T), b''.join(v[0][3][:12] for t in T for v in t), level)
    return [[t for t, x in zip(T, level) if x == k] for k in range(n)] if n > 1 else [st]

GROUP = int(os.environ.get('NM1_GROUP', VMAX))         # (tests: 0 = one strip per batch)
def groups(strips, fmt, radius):
    """strips -> batches: consecutive strips together, at most VMAX vertices.  The packet is one
    material, format, program and draw order, and the strips stay in it.  The runtime drops a batch when each of its
    strips is under a pixel on the screen, so tiny strips are kept apart from large ones where that is worth a batch:
    the cut with the least BATCH + vertices * (share of the view distances at which the largest strip is drawn), that
    share min(1, SEEN * radius) (SEEN: the share of Dragon Road's strips under a pixel in play, 18 %)"""
    if not GROUP: return [[s] for s in strips]
    best, cut = [0.0], [0]
    for i in range(1, len(strips) + 1):
        n, big, b, c = 0, 0.0, math.inf, 0
        for j in range(i - 1, -1, -1):
            n += strips[j][0]
            if n > GROUP: break
            big = max(big, radius[j]); x = best[j] + BATCH + n * min(1.0, SEEN * big)
            if x < b: b, c = x, j
        best.append(b); cut.append(c)
    out, i = [], len(strips)
    while i: out.append(strips[cut[i]:i]); i = cut[i]
    return out[::-1]

def records(p, c, t):
    """streams (positions, GS colours R G B A no alpha above 0x80, V2-16 uvs) -> DC_NM1_TA records: uv, position, PVR ARGB with every
    byte min(255, 2 x)"""
    o = []
    for i in range(len(c) // 4):
        r, g, b, a = (min(255, 2 * x) for x in c[4 * i:4 * i + 4])
        o += [t[4 * i:4 * i + 4], p[12 * i:12 * i + 12], bytes((b, g, r, a))]
    return b''.join(o)

def short_uv(data, strips, repeat):
    """V2-32 uvs -> (data with their V2-16 form behind it, strips that point there); None: triangles that do not fit.  Error <= 1 / 8192.
    repeat: the texture repeats both ways, so a strip may move by whole textures; one that is too long for that is cut, each part moves by its own (between two
    pieces that the exporter joined with triangles without an area the uvs may jump: such triangles go)"""
    def short(uv):
        q = [0] * len(uv)
        for k in (0, 1):
            x = uv[k::2]
            d = math.floor((min(x) + max(x)) / 2 + 0.5) if max(map(abs, x)) > 7.99 and repeat else 0
            q[k::2] = [int(math.floor((y - d) * 4096 + 0.5)) for y in x]
        return q if min(q) >= -32768 and max(q) <= 32767 else None
    o = []; e = len(data) // 4; r = []
    for n, p, c, t in strips:
        uv = struct.unpack_from('<%df' % (2 * n), data, 4 * t); i = 0
        if not all(map(math.isfinite, uv)): return None
        while i < n - 2:                                  # part i .. m: the next one starts with its last two vertices, at an even place (the winding stays)
            m = n; q = short(uv[2 * i:])
            while q is None and m > i + 4: m = (m - 1) & ~1; q = short(uv[2 * i:2 * m])
            if q: o.append(struct.pack('<%dh' % len(q), *q)); r.append((m - i, p + 3 * i, c + i, e)); e += m - i; i = m - 2; continue
            if any(len({data[4 * p + 12 * k:4 * p + 12 * k + 12] for k in range(j, j + 3)}) == 3 for j in range(i, min(i + 2, n - 2))): return None
            i += 2
    return data + b''.join(o), r

def lit(p, c, t, fmt):
    """streams (positions, normals, uvs) -> DC_NM1_LIT records: s16 uv / 4096 (UV11: / 2048), position, s16 normal / 32767, 0.  V3-16 normals and
    V2-16 uvs (N16 UV16: the program divides both by 4096) stay as they are"""
    o = []
    for i in range(len(p) // 12):
        if fmt & N16: n, u = c[6 * i:6 * i + 6], t[4 * i:4 * i + 4]
        else:
            k = 2048 if fmt & UV11 else 4096
            n = struct.pack('<3h', *(int(math.floor(min(1.0, max(-1.0, x)) * 32767 + 0.5)) for x in struct.unpack_from('<3f', c, 12 * i)))
            u = struct.pack('<2h', *(int(math.floor(x * k + 0.5)) for x in struct.unpack_from('<2f', t, 8 * i)))
        o += [u, p[12 * i:12 * i + 12], n, bytes(2)]
    return b''.join(o)

UMAX = 128                                         # vertices worked out per part (dc_nnmesh.h DC_NM1_UMAX)
def parts(st, free):
    """strips (lists of (what is worked out, uv)) -> [batches] a part: strips stitched while they fit, a part's different vertices at most UMAX.
    free: the strips in another order, each next one the strip that brings the fewest new vertices (0.5: and finishes the most)"""
    if not free:
        g = [[]]
        for r in st:
            if sum(map(len, g[-1])) + len(r) > VMAX: g.append([])
            g[-1].append(r)
        out, cur = [[]], set()
        for x in g:
            k = {v[0] for r in x for v in r}
            if len(cur | k) > UMAX: out.append([]); cur = set()
            cur |= k; out[-1].append(x)
        return out
    S = [{v[0] for v in r} for r in st]; at = {}
    for i, s in enumerate(S):
        for k in s: at.setdefault(k, []).append(i)
    use = {k: len(v) for k, v in at.items()}; left = dict.fromkeys(range(len(S))); out = []
    while left:
        cur, shared, seq = set(), {}, []
        while left:
            best = None
            for i in shared or [next(iter(left))]:
                new = len(S[i]) - shared.get(i, 0)
                if len(cur) + new > UMAX: continue
                c = (new - 0.5 * sum(use[k] == 1 for k in S[i]), i)
                if best is None or c < best: best = c
            if best is None:
                i = next((i for i in left if len(cur) + len(S[i]) <= UMAX), None)      # (nothing near it fits: any)
                if shared or i is None: break
            else: i = best[1]
            seq.append(i); del left[i]; shared.pop(i, None)
            for k in S[i]:
                use[k] -= 1
                if k not in cur:
                    cur.add(k)
                    for j in at[k]:
                        if j in left: shared[j] = shared.get(j, 0) + 1
        g = []                                             # batches: the fullest one with room
        for i in seq:
            r = st[i]; f = max((x for x in g[-8:] if sum(map(len, x)) + len(r) <= VMAX), key=lambda x: sum(map(len, x)), default=None)
            if f is None: g.append([r])
            else: f.append(r)
        out.append(g)
    return out

def skin(data, bone1, color=0, free=True, new=True):
    """skinned mesh packet (vertex list flags 0x11: two bones, 0x31: one) -> native packet (dc_nnmesh.h DC_NM1_SKIN), None = not one: a vertex that several
    strips have is there once, all of one bone (or of one pair) together, and the strips say which one, with their uv.
    header (the grid's words: the bones used, bit by bit; the parts' number; floats, the largest |u| and |v| in the strips' units), then the parts: u16 batches, vertices, runs, words of the part; a word per batch (vertices, strip starts);
    a word per run: u8 bones A, B (the same: one bone; else A has at least half, colour lists as in the file), u16 vertices; color: a u16 per batch, its smallest GS alpha; 20 bytes a vertex: position, s16 unit
    normal / 32767, u16 weight of B / 65535; 6 bytes a strip vertex: u16 24 x its number, s16 uv / 2048; one more of zeros (dc_skin_e reads one ahead)
    color (flags 0x12, 0x32; format + TA): in the normal's place the colour as in DC_NM1_TA records, 0
    free: the strips may be drawn in another order (parts)"""
    w = struct.unpack('<%dI' % (len(data) // 4), data); p, st, bones, top, big = 0, [], 0, 0x200, [0, 0]
    while any(w[p:]):
        while w[p] == 0: p += 1
        if w[p] != 0x01000404: return None
        p += 1
        if not any(w[p:]): break
        while w[p] == 0: p += 1
        n = ((w[p] >> 16 & 0xFF) - 2) // 3
        if not 3 <= n <= VMAX or w[p] != (0x6C000000 | (2 + 3 * n) << 16 | top) or p + 1 & 3: return None
        if w[p + 1:p + 5] != (n, 0, 0, n * 208) or w[p + 5:p + 9] != (0x8000 | n,) + TAG1: return None
        p += 9; r = []
        for i in range(n):
            q = p + 12 * i; f = struct.unpack_from('<10f', data, 4 * q)
            wt, b, a = (1.0, w[q + 3], w[q + 3]) if bone1 else (f[3], w[q + 10], w[q + 11])
            if (a | b) & 3 or max(a, b) > 108 or not 0 <= wt <= 1 or not all(map(math.isfinite, f[:3] + f[8:])): return None
            wt = int(wt * 65535 + 0.5); a = b if wt == 65535 else a; b = a if wt == 0 else b
            if a == b: wt = 0
            elif not color and (wt > 32768 or wt > 32766 and b < a): a, b, wt = b, a, 65535 - wt   # A: the bone with more of it, whose normal the light takes (dc_strip.c u_nrm); halves: the lower one
            uv = [int(math.floor(x * 2048 + 0.5)) for x in f[8:10]]
            if max(map(abs, uv)) > 32767: return None
            big = [max(x, abs(y)) for x, y in zip(big, uv)]
            z = 0
            if color:
                c = w[q + 4:q + 8]                          # integers R G B A, the GIF packet's: a byte of each
                if max(c) > 255 or c[3] > 0x80: return None
                n6 = bytes(min(255, 2 * c[k]) for k in (2, 1, 0, 3)) + bytes(2); z = c[3]
            else:
                if not all(map(math.isfinite, f[4:7])): return None
                l = math.sqrt(sum(x * x for x in f[4:7]))
                if l < 1e-6: return None
                n6 = struct.pack('<3h', *[int(math.floor(x / l * 32767 + 0.5)) for x in f[4:7]])
            bones |= 1 << a // 4 | 1 << b // 4
            r.append(((a != b, a // 4, b // 4, struct.pack('<3f', *f[:3]) + n6 + struct.pack('<H', wt)), struct.pack('<2h', *uv), z))
        p += 12 * n; top ^= 0x200
        while w[p] == 0: p += 1
        if w[p] != 0x17000000: return None
        p += 1; st.append(r)
    if not st: return None
    place = lambda v: v[0][:3] + (v[0][3][:12], v[0][3][18:])
    L = levels(st, place) if free and new else [st]; N = [new_strips(x, lambda v: v[:2], place, free) if new else None for x in L]
    fresh = len(L) == 1 and N[0]; L = [n or x for n, x in zip(N, L)]
    st = [r for x in L for r in x]
    out, nb = [], 0
    for g in (g for x in L for g in parts(x, free)):       # (a level of its own parts)
        ns, zs, ev, at = [], [], [], {}
        for x in g:
            n = starts = 0; zs.append(min(v[2] for r in x for v in r))
            for r in x:
                starts |= (1 << n) if n else 0; n += len(r)
                for v in r: at.setdefault(v[0], len(at))
            ns.append(n << 26 | starts)
        U = sorted(at, key=lambda k: (k[:3], at[k])); no = {k: 24 * i for i, k in enumerate(U)}; run = []
        for k in U:
            if run and run[-1][0] == k[1:3]: run[-1][1] += 1
            else: run.append([k[1:3], 1])
        ev = b''.join(struct.pack('<H', no[v[0]]) + v[1] for x in g for r in x for v in r) + bytes(6)
        b = struct.pack('<%dI' % len(ns), *ns) + b''.join(struct.pack('<2BH', *k, n) for k, n in run)
        if color: b += struct.pack('<%dH' % len(zs), *zs); b += bytes(-len(b) % 4)
        b += b''.join(k[3] for k in U) + ev; b += bytes(-len(b) % 4)
        if len(b) // 4 + 2 > 0xFFFF: return None
        out.append(struct.pack('<4H', len(ns), len(U), len(run), len(b) // 4 + 2) + b); nb += len(ns)
    b = struct.pack('<6I2f', MAGIC, 0, nb | (SKIN | (BONE1 if bone1 else 0) | (TA if color else 0)) << 16, sum(map(len, st)), bones, len(out), *big) + b''.join(out)
    b = bytearray(b + bytes(-len(b) % 16)); struct.pack_into('<I', b, 4, len(b) // 4)
    if fresh:                                                # (other parts can hold a vertex once more: then the exporter's strips)
        o = skin(data, bone1, color, free, False)
        if len(o) < len(b): return o
    return bytes(b)

def packet(data, flags=0, repeat=False, free=True, one=False):
    """VIF1 mesh packet of a vertex list with these flags -> NM1 packet (bytes), None = not one.  A flags 6 list whose packet comes back with DC_NM1_TA
    is a flags 0xA list from then on.  free: the mesh's triangles may change places.  one: a material that draws it shows one side of the triangles"""
    if flags in (0x11, 0x31, 0x12, 0x32): return skin(data, flags & 0x20, flags & 2, free)
    w = struct.unpack('<%dI' % (len(data) // 4), data)
    r = parse(w)
    if r is None: return None
    fmt, strips = r
    col = lambda s: data[4 * s[2]:4 * s[2] + (6 * s[0] if fmt & N16 else 4 * s[0] if fmt & COL_USN else 12 * s[0])]   # (without V3-16's padding)
    if flags == 6 and fmt == COL_USN and max(max(col(s)[3::4]) for s in strips) <= 0x80:
        r = short_uv(data, strips, repeat)
        if r: (data, strips), fmt = r, COL_USN | UV16
    cs = 6 if fmt & N16 else 4 if fmt & COL_USN else 12; us = 4 if fmt & UV16 else 8
    V = [[(data[4 * p + 12 * i:4 * p + 12 * i + 12], data[4 * c + cs * i:4 * c + cs * i + cs], data[4 * t + us * i:4 * t + us * i + us]) for i in range(n)] for n, p, c, t in strips]
    sizes = [] if free and GROUP == VMAX else None
    bright = fmt == COL_USN | UV16 and all(v[1][3] <= 0x80 for r in V for v in r)       # (records: a colour above 0x80 is the PVR's 255 like 0x80)
    V = new_strips(V, (lambda v: (v[0], bytes(min(0x80, x) for x in v[1]), v[2])) if bright else lambda v: v, lambda v: v[0], free, lambda v: v[0], sizes, one)
    if V:
        o, strips, e = [], [], 0                           # the strips' streams as a packet has them (a word between positions and colours)
        for r in V:
            n = len(r); x = [b''.join(v[0] for v in r) + bytes(4), b''.join(v[1] for v in r), b''.join(v[2] for v in r)]; x[1] += bytes(-len(x[1]) % 4)
            strips.append((n, e, e + 3 * n + 1, e + 3 * n + 1 + len(x[1]) // 4)); o += x; e += sum(map(len, x)) // 4
        data = b''.join(o)
    pos = lambda s: [struct.unpack_from('<3f', data, 4 * (s[1] + 3 * i)) for i in range(s[0])]
    if not all(math.isfinite(x) for s in strips for p in pos(s) for x in p): return None
    if sizes: it = iter(strips); gs = [[next(it) for _ in range(k)] for k in sizes]
    else: gs = groups(strips, fmt, [dist(p, box(p)[0]) for p in map(pos, strips)])
    if len(gs) > 0xFFFF: return None
    if fmt == COL_USN | UV16 and max(max(col(s)[3::4]) for s in strips) <= 0x80: fmt |= TA
    if fmt == SHAPE_L | N16 | UV16: fmt |= LIT
    elif fmt == SHAPE_L:                                   # unit normals (the exporter's), uvs within +-16
        nrm = [struct.unpack_from('<3f', data, 4 * (s[2] + 3 * i)) for s in strips for i in range(s[0])]
        big = max(abs(x) for s in strips for x in struct.unpack_from('<%df' % (2 * s[0]), data, 4 * s[3]))
        if big < 15.99 and all(abs(x * x + y * y + z * z - 1) < 1e-4 for x, y, z in nrm): fmt |= LIT | (UV11 if big >= 7.99 else 0)
    if fmt & SHAPE_L and not fmt & LIT: return None         # (none on the disc)
    P = [[pos(s) for s in g] for g in gs]; Q = [[p for s in g for p in s] for g in P]
    # the grid holds the boxes' centres; one step is coarse enough for the radii as well (<= half a box's side sum)
    C = [box(q) for q in Q]
    lo = [min(c[j] for c, _ in C) for j in range(3)]
    ext = max(max(c[j] for c, _ in C) - lo[j] for j in range(3)); rmax = max(s for _, s in C)
    org = [f32(x) for x in lo]
    step = f32(max(max(ext, rmax) / 65535.0 * 1.0002, 1.0e-20))
    mag = max([ext] + [abs(x) + ext for x in org])         # the largest coordinate a decoded centre can have
    slop = mag * 2.0 ** -18                                # the decode's rounding in either FP mode
    out = [struct.pack('<4I4f', MAGIC, 0, len(gs) | fmt << 16, sum(s[0] for s in strips), *org, step), b'']; T = []
    for g, ps, q, (c, _) in zip(gs, P, Q, C):
        qc = [min(max(int((c[j] - org[j]) / step + 0.5), 0), 65535) for j in range(3)]
        r = int((dist(q, [org[j] + qc[j] * step for j in range(3)]) * 1.0001 + slop) / step) + 2
        rs = r if len(g) == 1 else min(r, int((max(dist(p, box(p)[0]) for p in ps) * 1.0001 + slop) / step) + 2)
        if r >= 65000: raise ValueError('nm1: sphere radius off the grid')
        n = starts = 0
        for s in g: starts |= (1 << n) if n else 0; n += s[0]
        u = sum((s[0] + 3) // 6 for s in g); ub = u - len(g)   # pieces of <= 6 triangles
        if u > 15: raise ValueError('nm1: strip units')
        al = min(b''.join(col(s) for s in g)[3::4]) if fmt & COL_USN else 0
        T.append((qc, r, rs, al)); out.append(struct.pack('<I6H', n << 26 | starts, *qc, r, rs, al | (u | ub << 4) << 8))
    # the whole mesh: a sphere on the grid around the batches' spheres, its radius in two steps
    qm = [min(max((min(q[j] - r for q, r, _, _ in T) + max(q[j] + r for q, r, _, _ in T)) // 2, 0), 65535) for j in range(3)]
    out[1] = struct.pack('<I6H', min(t[3] for t in T), *qm, int((max(math.dist(q, qm) + r for q, r, _, _ in T) + 1) / 2) + 1, min(t[2] for t in T), max(t[1] for t in T))
    big = [0, 0]; face = b''
    if one and fmt & (TA | LIT):                           # which way each batch faces, about its sphere's centre as decoded
        o = (ctypes.c_byte * 5)(); far = 1
        for g, q, (qc, r, _, _) in zip(gs, Q, T):
            first = b''.join(b'\1' + bytes(s[0] - 1) for s in g)
            lib().away(len(q), struct.pack('<%df' % (3 * len(q)), *(x for p in q for x in p)), first, (ctypes.c_double * 3)(*(org[j] + qc[j] * step for j in range(3))), r * step, o); face += bytes(o); far &= o[3] == 127
        if far: face = b''
    bx = b''
    if len(gs) > 1 and fmt & (TA | LIT):                   # half its size in x y z about its sphere's centre as decoded, in 1/255 of the radius, rounded up
        for q, (qc, r, _, _) in zip(Q, T):
            bx += bytes(min(255, math.ceil(((max(abs(p[j] - (org[j] + qc[j] * step)) for p in q) * 1.0001 + slop) / step + 1) / r * 255)) for j in range(3))
    for g in gs:
        st = [b''.join(x) for x in zip(*((data[4 * s[1]:4 * (s[2] - 1)], col(s), data[4 * s[3]:4 * (s[3] + s[0] * (1 if fmt & UV16 else 2))]) for s in g))]
        out += [records(*st)] if fmt & TA else [lit(*st, fmt)] if fmt & LIT else st
        if fmt & (TA | LIT):
            uv = [struct.unpack_from('<2h', out[-1], k) for k in range(0, len(out[-1]), 20 if fmt & TA else 24)]; big = [max(big[j], *(abs(x[j]) for x in uv)) for j in (0, 1)]
    if fmt & (TA | LIT):                                   # largest |u|, |v| in 1/256, rounded up; 4095: that or more; 0: not said
        k = 8 if fmt & UV11 else 16; u, v = (min(4095, max(1, (x + k - 1) // k)) for x in big)
        out[1] = struct.pack('<I', struct.unpack_from('<I', out[1])[0] | u << 8 | v << 20) + out[1][4:]
    b = bytearray(b''.join(out)); b += bytes(-(len(b) + len(bx) + len(face)) % 16) + bx + face       # (at the packet's end)
    struct.pack_into('<I', b, 4, len(b) // 4)
    if bx or face: struct.pack_into('<H', b, 10, fmt | (BOX if bx else 0) | (DIR if face else 0))
    return bytes(b)

def box_word(P, S):
    """the box of the positions P for src/platform/dc_meshcull.c mc_box: 1 << 30 | z << 20 | y << 10 | x, half sizes about the centre of the mesh set's sphere (x, y, z, radius) in 1/1000 of
    its radius, rounded up; the largest of all spheres S that use the vertex list.  0: none"""
    h = [0, 0, 0]
    for s in S:
        if not 0 < s[3] < math.inf: return 0
        for j in range(3): h[j] = max(h[j], math.ceil(max(abs(p[j] - s[j]) for p in P) / s[3] * 1000 + 0.01))
    return 1 << 30 | h[2] << 20 | h[1] << 10 | h[0] if S and max(h) < 1024 else 0

def reads_back(b, m, two):
    """does the material at m need what is behind it: PRMODE's ABE (+ 0x44), but not where ALPHA (+ 0x48; FIX in the upper half) is Cs x 1.0 + 0, the texel itself as without ABE, and
    TEST (+ 0x3C) is depth GEQUAL alone and the depth is written (+ 0x40): then the nearest triangle is seen, whatever the order.  two: a second layer (+ 0x70)
    is drawn on the first; it is seen where its depth is the first one's, so GEQUAL for it too"""
    prmode, alpha, test, flags = (struct.unpack_from('<I', b, m + k)[0] for k in (0x44, 0x48, 0x3C, 0x40))
    return prmode & 0x40 != 0 and not (alpha == 0x8000A8 and test & 0x74001 == 0x50000 and not flags & 0x10000
                                     and (not two or struct.unpack_from('<I', b, m + 0xAC)[0] & 0x70000 == 0x50000))

def chunks(b):
    ch, p = [], 0
    while True:
        tag, n = b[p:p + 4], struct.unpack_from('<I', b, p + 4)[0]
        ch.append((tag, p, n))
        if tag == b'NEND': return ch
        p += 8 + n

def set_order(K, first):
    """mesh sets with keys K [(state, texture)] -> their new order: a next set of the same state and texture, else of the same state, else the first one left.  first[j]: the sets j has to follow"""
    left, out = list(range(len(K))), []
    while left:
        c = [j for j in left if not first[j] & set(left)]; o = c[0]
        if out:
            l = K[out[-1]]
            o = min(c, key=lambda j: (K[j] != l, K[j][0] != l[0], j))
        out.append(o); left.remove(o)
    return out

def sort_sets(b, s, u, obj, tris):
    """the mesh sets of each opaque sub-object: those whose materials differ in the texture only one behind the other (a49a's runs with several textures: one opening for all of
    them), in s, the copy of the model file b.  A material is its block without the texture's words: + 0x56 its number, + 0x60-0x67 its LOD.  Not touched: skinned sub-objects, those with a
    set that blends, has two layers, does not write or test depth in the usual way; sets of another node are not passed; two sets with triangles on one plane that cover
    each other keep their order (the later one is seen).  Nothing else names a mesh set by its number"""
    for i in range(u(obj + 56)):
        ss = u(obj + 60) + B + 20 * i; n = u(ss + 4); at = u(ss + 8) + B
        if n < 3 or u(ss) & 0x200: continue
        K, node, ok = [], [], True
        for k in range(n):
            ms = at + 36 * k; mt = u(obj + 20) + B + 8 * u(ms + 24); m = u(mt + 4) + B; vl = u(u(obj + 28) + B + 8 * u(ms + 28) + 4) + B; test = u(m + 0x3C)
            ok = ok and u(mt) == 0x400 and not u(m + 0x44) & 0x40 and not u(m + 0x40) & 0x10000 and test >> 16 & 7 == 5 and not (test & 1 and test >> 12 & 3)
            if not ok: break
            K.append(((b[m:m + 0x56], b[m + 0x58:m + 0x60], b[m + 0x68:m + 0x70], struct.unpack_from('<I', s, vl)[0] & 0xB), b[m + 0x56:m + 0x58])); node.append(b[ms + 16:ms + 24])
        if not ok: continue
        new, k = [], 0
        while k < n:
            e = k
            while e < n and node[e] == node[k]: e += 1
            K_ = K[k:e]; joins = lambda o: sum(K_[x][0] == K_[y][0] for x, y in zip(o, o[1:])); r = list(range(e - k))
            if joins(r) < len(r) - len({x[0] for x in K_}):
                T = [tris(u(at + 36 * (k + j) + 28)) for j in r]
                if None not in T:
                    m = ctypes.create_string_buffer(len(r) ** 2); N = [j for j in r for _ in range(len(T[j]) // 36)]
                    lib().before(len(N), b''.join(T), (ctypes.c_int * len(N))(*N), len(r), m)
                    o = set_order(K_, [{x for x in range(j) if m.raw[x * len(r) + j]} for j in r])
                    if joins(o) > joins(r): r = o
            new += [k + j for j in r]; k = e
        for k, j in enumerate(new): s[at + 36 * k:at + 36 * k + 36] = b[at + 36 * j:at + 36 * j + 36]

def convert(b, name=''):
    """.sno -> .sno with NM1 mesh packets; None = nothing to convert"""
    if b[:4] != b'NSIF': return None
    b = layers.split(b, parse, lib) or b                   # (layers.py: the triangles of two-layer materials that need one)
    ch = {t: (p, n) for t, p, n in chunks(b)}
    u = lambda o: struct.unpack_from('<I', b, o)[0]
    op, on = ch[b'NSOB']; np_, nn = ch[b'NOF0']
    obj = u(op + 8) + B
    nvtx, pvtx = u(obj + 24), u(obj + 28)
    blended = set()                                       # vertex lists drawn with a material that blends (reads_back): their strips stay in order
    balls = {}                                            # vertex list -> the spheres of the rigid mesh sets that draw it
    single = set()                                        # vertex lists drawn with a material that shows one side (+ 0x40 bit 0 clear: 0x5246B0 sets 0x89C8F0, no cullsign)
    clamped = set()                                       # vertex lists drawn with a texture that does not repeat (material + 0x54), or with two
    for i in range(u(obj + 56)):
        ss = u(obj + 60) + B + 20 * i
        for k in range(u(ss + 4)):
            ms = u(ss + 8) + B + 36 * k; mt = u(obj + 20) + B + 8 * u(ms + 24)
            if u(mt) & 0x800 or u(u(mt + 4) + B + 0x54) & 0xFFFF: clamped.add(u(ms + 28))
            if reads_back(b, u(mt + 4) + B, u(mt) & 0x800): blended.add(u(ms + 28))
            if not u(u(mt + 4) + B + 0x40) & 1 and not u(ss) & 0x200: single.add(u(ms + 28))
            if not u(ss) & 0x200: balls.setdefault(u(ms + 28), []).append(struct.unpack_from('<4f', b, ms))
    cnt = u(np_ + 8); ofs = struct.unpack_from('<%dI' % cnt, b, np_ + 16); moved = set(ofs)
    boxes = []                                            # (file offset of the word, box)
    rep = []                                              # (file offset, old bytes, new packet, vertex list)
    for i in range(nvtx):
        vl = u(pvtx + B + 8 * i + 4) + B
        qwc, pk = u(vl + 4), u(vl + 8) + B
        r = packet(b[pk:pk + 16 * qwc], u(vl), i not in clamped, i not in blended, i in single)
        if r is None: continue
        if pk < op + 8 or pk + 16 * qwc > op + 8 + on or pk & 15: raise ValueError('nm1: %s: packet %d' % (name, i))
        rep.append((pk, 16 * qwc, r, vl))
        if i in balls and not u(vl + 12) and not u(vl + 16) and vl + 16 - B not in moved:
            w = struct.unpack_from('<%dI' % (4 * qwc), b, pk); st = parse(w)
            if st: boxes.append((vl + 16, box_word([struct.unpack_from('<3f', b, pk + 4 * (p + 3 * k)) for n, p, _, _ in st[1] for k in range(n)], balls[i])))
    if not rep: return None
    rep.sort()
    cuts = []                                             # (end of the old packet, bytes removed up to it; a single long lit strip grows)
    tot = 0
    for pk, sz, r, vl in rep: tot += sz - len(r); cuts.append((pk + sz, tot))
    ends = [c[0] for c in cuts]
    from bisect import bisect_right
    def new(o):                                           # file offset -> its new file offset
        k = bisect_right(ends, o); d = cuts[k - 1][1] if k else 0
        if k < len(rep) and rep[k][0] < o: raise ValueError('nm1: %s: pointer into a mesh packet' % name)
        return o - d
    s = bytearray(b)
    for pk, sz, r, vl in rep:
        struct.pack_into('<I', s, vl + 4, len(r) // 16)
        if u(vl) == 6 and struct.unpack_from('<I', r, 8)[0] >> 16 & TA: struct.pack_into('<I', s, vl, 0xA)
    for o, w in boxes: struct.pack_into('<I', s, o, w)
    def tris(i):                                          # vertex list i -> its triangles' positions, None: no rigid packet
        vl = u(pvtx + B + 8 * i + 4) + B; qwc, pk = u(vl + 4), u(vl + 8) + B; st = parse(struct.unpack_from('<%dI' % (4 * qwc), b, pk))
        if st is None: return None
        return b''.join(b[pk + 4 * (p + 3 * k):pk + 4 * (p + 3 * k) + 36] for n, p, _, _ in st[1] for k in range(n - 2))
    if any(moved & set(range(u(ss + 8), u(ss + 8) + 36 * u(ss + 4), 4)) for ss in (u(obj + 60) + B + 20 * i for i in range(u(obj + 56)))): raise ValueError('nm1: %s: pointer in a mesh set' % name)
    if SORT: sort_sets(b, s, u, obj, tris)
    for k, o in enumerate(ofs):
        t = u(o + B)
        struct.pack_into('<I', s, o + B, new(t + B) - B)
        struct.pack_into('<I', s, np_ + 16 + 4 * k, new(o + B) - B)
    struct.pack_into('<I', s, op + 4, on - tot)
    if op + 8 - B not in ofs: struct.pack_into('<I', s, op + 8, new(obj) - B)
    h = u(16), u(20)                                      # NSIF header: NOF0 relative to the base, NOF0 in the file
    if h != (np_ - B, np_): raise ValueError('nm1: %s: header' % name)
    struct.pack_into('<II', s, 16, np_ - B - tot, np_ - tot)
    out, p = [], 0
    for pk, sz, r, vl in rep: out += [s[p:pk], r]; p = pk + sz
    return b''.join(bytes(x) for x in out + [s[p:]])

# The tag names the cached leaves and is compared before a disc is written (Makefile AFS_TAGCHECK).  The number is the format's, the rest the hash of the files in _SRC: two branches
# that both changed the converter can not take each other's models, whatever number they gave
CONVERTERS = {'.sno': ('sno-nm1-v23-' + hashlib.sha1(b''.join(open(f, 'rb').read() for f in _SRC)).hexdigest()[:8], convert)}
