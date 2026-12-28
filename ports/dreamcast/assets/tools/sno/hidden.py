#!/usr/bin/env python3
"""Hidden lists of the stages, from the disc's data alone: assets/hidden/MD5.hid (MD5: of the stage's clip_cube.wcb), which hidden_plugin.py puts behind the
clip boxes and src/platform/dc_hidden.c reads.  Made once a stage and kept in the repository (10 to 60 minutes on four cores).
  hidden.py scene STAGE OUT.pkl [UNPACKED]    STAGE: a name in STAGES; UNPACKED: assets/extracted/oneps2/unpacked
  hidden.py lists SCENE.pkl OUT_DIR           PROCS: processes, ROOM: bytes a table (8192), CAMS: a text of real camera places, x y z a line
                                              NEARCAM: only boxes with such a place in them or this near; rings: 5, and without CAMS there is no table; PAD: margin round a box when its clip boxes are asked (10)
OUT_DIR keeps STAGE.v2.part, the records and their proofs: hidden_pick.py chooses a table from them by where the camera really was.
The route is taken from the game's own numbered boxes (id_cube.wic) and the shortest tree over them.  Near it and inside the clip boxes a camera place counts if it is 0.5 to 12 units
over solid ground and not in the ground or a wall.  For each box of 20 units: up to three groups of 5-unit cells with the course meshes that no eye in them sees,
found with the corners, the middles and random eyes until four rounds of 60 find nothing more, twelve for a record worth over 3 ms.  Hiders: solid parts that every clip box there switches on, not animated,
within the draw distance, drawn one pixel smaller.  The records are looked at by 600 other eyes; one in which they see 2 pixels or more is proved anew, once, without the meshes seen:
by 1200 new eyes and 400 near those that failed.  If one of these sees 2 pixels or more the record is left out."""
import sys, os, re, glob, hashlib, ctypes, pickle, struct, subprocess, tempfile, time, zlib
import numpy as np
from hidtab import table
HERE = os.path.dirname(os.path.abspath(__file__)); ASSETS = os.path.dirname(os.path.dirname(HERE))
# the models' name: information archive, first and last model archive, and those of a second set (a model that differs there neither hides nor is hidden)
STAGES = {'stg011': (2912, 2914, 2917), 'stg012': (2926, 2928, 2938), 'stg021': (2960, 2962, 2969), 'stg031': (2990, 2992, 2999), 'stg032': (3008, 3010, 3017), 'stg033': (3026, 3028, 3029),
          'stg041': (3051, 3053, 3060), 'stg042': (3069, 3071, 3077), 'stg051': (3120, 3122, 3130), 'stg052': (3139, 3141, 3147), 'stg061': (3156, 3158, 3163), 'stg062': (3172, 3174, 3181),
          'stg071': (3203, 3205, 3221), 'stg111': (3255, 3257, 3265), 'stg121': (3303, 3305, 3313, 3324, 3332), 'stg131': (3362, 3364, 3377), 'stg141': (3391, 3393, 3407),
          'stg151': (3462, 3464, 3476, 3487, 3499), 'stg161': (3547, 3549, 3562, 3573, 3591), 'stg171': (3605, 3607, 3622, 3633, 3653)}
Fl = ctypes.c_float; PT = lambda a, t: a.ctypes.data_as(ctypes.POINTER(t)); U8 = lambda a: a.ctypes.data_as(ctypes.c_void_p)

_names, _solid = None, {}
def solid(name):                 # every texture of this name without a hole
    global _names
    tools = os.path.dirname(HERE)
    for p in (tools, os.path.join(tools, 'pvrtex')):
        if p not in sys.path: sys.path.append(p)
    import svr, pvrtex
    if _names is None:
        root = os.environ.get('PVRTEX_ASSETS', ASSETS)
        _names = {}
        for path, sha in pvrtex.svr_index(root, os.environ.get('PVRTEX_OUT', os.path.join(root, 'converted', 'pvrtex'))).items():
            _names.setdefault(os.path.basename(path).lower(), {})[sha] = os.path.join(root, path)
    k = name.lower()
    if k not in _solid:
        try: _solid[k] = k in _names and all(np.asarray(svr.decode(p))[..., 3].min() >= 250 for p in _names[k].values())
        except Exception: _solid[k] = False
    return _solid[k]

def model(b):
    """a .sno: sphere, number of vertex lists, {list: strips of positions} of the rigid lists, the lists drawn by solid mesh sets alone"""
    import afs_plugin as A
    ch = {t: p for t, p, n in A.chunks(b)}; u = lambda o: struct.unpack_from('<I', b, o)[0]; B = A.B; obj = u(ch[b'NSOB'] + 8) + B; nv, pv = u(obj + 24), u(obj + 28); names = []
    if b'NSTL' in ch: o = u(ch[b'NSTL'] + 8) + B; q = u(o + 4) + B; names = [b[k:b.index(b'\0', k)].decode('latin1') for k in (u(q + 20 * i + 4) + B for i in range(u(o)))]
    sets = [(u(ss), u(ss + 8) + B + 36 * k) for ss in (u(obj + 60) + B + 20 * i for i in range(u(obj + 56))) for k in range(u(ss + 4))]; mat = lambda ms: u(obj + 20) + B + 8 * u(ms + 24); S = {}; good = {}
    rigid = {u(ms + 28) for t, ms in sets if not t & 0x200}; shown = not any(u(u(obj + 48) + B + 0x90 * i) & 0x30 for i in range(u(obj + 40)))
    clamped = {u(ms + 28) for t, ms in sets if u(mat(ms)) & 0x800 or u(u(mat(ms) + 4) + B + 0x54) & 0xFFFF}; blended = {u(ms + 28) for t, ms in sets if u(u(mat(ms) + 4) + B + 68) & 0x40}
    for i in sorted(rigid):
        vl = u(pv + B + 8 * i + 4) + B; qwc, pk = u(vl + 4), u(vl + 8) + B; r = A.packet(b[pk:pk + 16 * qwc], u(vl), i not in clamped, i not in blended); st = r and not u(vl + 12) and A.parse(struct.unpack_from('<%dI' % (4 * qwc), b, pk))
        if st and st[0] & A.COL_USN and u8(r, 32) & 0xFF < 0x40: good[i] = False      # a vertex with alpha near 0: can be hidden, hides nothing
        if st: S[i] = [np.array([struct.unpack_from('<3f', b, pk + 4 * (p + 3 * k)) for k in range(n)], float) for n, p, _, _ in st[1]]
    for t, ms in sets:              # solid: type 0x101, no blending, depth written, one texture without a hole (or none), the material's alpha not near 0
        v = u(ms + 28); mt = mat(ms); m = u(mt + 4) + B; m40, m44, tx = u(m + 0x40), u(m + 0x44), u(m + 0x54) >> 16
        ok = shown and t == 0x101 and u(mt) & 0xFFFF == 0x400 and not m40 & 0x10010 and not m44 & 0x40 and u(m + 0x3C) == 0x5000D and struct.unpack_from('<f', b, m + 0x1C)[0] >= 64
        good[v] = good.get(v, True) and ok and (not m44 & 0x10 or tx < len(names) and solid(names[tx]))
    return struct.unpack_from('<4f', b, obj), nv, S, {v for v in S if good.get(v)}

u8 = lambda b, o: struct.unpack_from('<I', b, o)[0]
def numbered(b): return [(f[4:7], f[8:].reshape(4, 4)) for f in (np.frombuffer(b, '<f4', 24, 0x20 + 104 * i + 8).astype(float) for i in range(u8(b, 8)))]      # id_cube.wic: half sizes, world to box
def scene(st, out, un):
    info, a0, a1, *alt = STAGES[st]; files = lambda a, b: [p for k in range(a, b + 1) for p in sorted(glob.glob(f'{un}/{k:04d}_*/**/{st}_o*.sno', recursive=True))]; info = f'{un}/{info}_stage_model.one/information.one.d/'
    b = open(info + 'area_points.wap', 'rb').read(); AREA = [np.frombuffer(b, '<f4', 16, 0x20 + 64 * i).reshape(4, 4).astype(float) for i in range(u8(b, 8))]; CUBE = []; ALT = {}
    b = open(info + 'clip_cube.wcb', 'rb').read(); WCB = hashlib.md5(b).hexdigest()
    for i in range(u8(b, 8)):
        o = 0x20 + 0xA0 * i; n = struct.unpack_from('<H', b, o + 2)[0]; f = np.frombuffer(b, '<f4', 24, o + 0x40).astype(float); CUBE.append((set(struct.unpack_from(f'<{n}h', b, o + 4)), f[:3], f[4:7], f[8:].reshape(4, 4)))
    b = open(info + 'id_cube.wic', 'rb').read(); ROUTE = [AREA[0][3, :3]] + [np.frombuffer(b, '<f4', 3, 0x20 + 104 * i + 8).astype(float) for i in range(u8(b, 8))]; IDB = numbered(b)
    for p in files(*alt) if alt else []: ALT[os.path.basename(p)] = open(p, 'rb').read()
    M, T, ID, FL, MESH, seen = [], [], [], [], [], set()          # MESH: (model, vertex list, vertices); T: triangles, ID their mesh, FL 1: of a solid list
    for p in files(a0, a1):
        nm = os.path.basename(p)[:-4]; m = re.match(r'stg\d+_(og?)_([A-Z])(\d+)$', nm)
        if not m or nm in seen or ord(m[2]) - 65 >= len(AREA): continue
        seen.add(nm); b = open(p, 'rb').read(); sp, nv, S, good = model(b)
        if not S: continue
        R = AREA[ord(m[2]) - 65]; w = lambda P: P @ R[:3, :3] + R[3, :3]; mov = any(os.path.exists(p[:-4] + x) for x in ('.snm', '.snv')) or bool(ALT) and ALT.get(nm + '.sno') != b
        for k in sorted(S):
            n0 = len(T)
            for P in map(w, S[k]): T += [(P[z], P[z + 1], P[z + 2]) if not z & 1 else (P[z + 1], P[z], P[z + 2]) for z in range(len(P) - 2)]
            ID += [len(MESH)] * (len(T) - n0); FL += [1 if k in good and not mov else 2] * (len(T) - n0); MESH.append((len(M), k, sum(map(len, S[k]))))
        M.append(dict(key=(ord(m[2]) - 65) * 100 + int(m[3]), nm=nm, c=w(np.array(sp[:3])), r=sp[3], mov=mov, nv=nv, code=(ord(m[2]) - 65) << 10 | (1 if m[1] == 'og' else 2) << 7 | int(m[3])))
    print(st, len(M), 'models', len(MESH), 'meshes', len(T), 'triangles', len(CUBE), 'clip boxes', flush=True)
    pickle.dump(dict(st=st, WCB=WCB, NAREA=len(AREA), ROUTE=np.array(ROUTE), M=M, T=np.array(T, np.float32).reshape(-1, 9), ID=np.array(ID, np.int32), FL=np.array(FL, np.uint8), MESH=MESH, CUBE=CUBE, IDB=IDB), open(out, 'wb'))

JOB = {}
def job(a): return a[1], JOB[a[0]](a[1])
def saved(part):
    with open(part, 'ab+') as f:
        f.seek(0)
        while True:
            try: k, i, _ = pickle.load(f); yield k, i
            except (EOFError, pickle.UnpicklingError, ValueError): return
def spread(name, ids, part):            # (i, JOB[name](i)) for i in ids, in processes that see what is there now; results are kept in PART as they come, a new start goes on from them
    import multiprocessing as mp
    done = set(); want = set(ids)
    with open(part, 'ab+') as f:
        f.seek(0); end = 0
        while True:
            try: k, i, r = pickle.load(f)
            except (EOFError, pickle.UnpicklingError, ValueError): break
            end = f.tell()
            if k == name and i in want and i not in done: done.add(i); yield i, r
        f.truncate(end)                                         # a result cut off by the stop
    with open(part, 'ab') as f, mp.get_context('fork').Pool(int(os.environ.get('PROCS', 4))) as P:
        for i, r in P.imap_unordered(job, [(name, i) for i in ids if i not in done], 1): pickle.dump((name, i, r), f); f.flush(); yield i, r

def lists(path, out):                   # OUT_DIR/STAGE.v2.part keeps what is done: another number after a change of the scene, solve or prove
    b = open(path, 'rb').read(); s = pickle.loads(b); part = f'{out}/{s["st"]}.v2.part'; st, M, T, ID, FL, MESH, CUBE, ROUTE = (s[k] for k in ('st', 'M', 'T', 'ID', 'FL', 'MESH', 'CUBE', 'ROUTE')); t0 = time.time(); say = lambda *a: print(st, *a, f'| {time.time() - t0:.0f} s', flush=True)
    RG = s.get('RINGS')                     # hidden_rings.py: the rings stand behind the models as meshes of their own, nothing else is looked for
    S, Q, QUIET, LEAST, BEHIND, FPX = 20., 5., 60, .7, 300, (2 / 1024 * 240 * 1.74) ** 2       # box, cell, eyes a round, ms a record must save, 1/1000 of directions met from behind (real cameras of 0x07: up to 85), a proof picture's pixel in game pixels
    MM = np.array([x[0] for x in MESH]); NV = np.array([x[2] for x in MESH]); nm = len(MESH); mov = np.array([m['mov'] for m in M]); KEY = [m['key'] for m in M]; LIM = [200 + 3 * m['r'] for m in M]     # LIM: dc_nncull.c nc_past
    T = np.ascontiguousarray(T, np.float32); TN = np.searchsorted(ID, np.arange(nm + 1)).astype(np.int32); FULL = np.array([TN[i] < TN[i + 1] and FL[TN[i]] == 1 for i in range(nm)])
    def lib(r):
        with tempfile.TemporaryDirectory() as d: subprocess.check_call(['gcc', f'-DR={r}', '-O3', '-march=native', '-ffast-math', '-w', '-shared', '-fPIC', '-o', d + '/v.so', HERE + '/hidden_vis.c', '-lm']); l = ctypes.CDLL(d + '/v.so'); l.setup(PT(T, Fl), U8(TN), nm); return l
    L, LOW, FINE = lib(256), lib(64), lib(1024)
    GAIN = .5e-3 * .4 * NV + .08 * .5   # ms a hidden mesh saves on average, rough: 0.5 a 1,000 vertices sent, 0.08 a run; shares in view and sent assumed
    if RG: GAIN = np.where(NV == RG['nv'], .1, 0.); LEAST = .15; LIM = [x if m['key'] >= 0 else RG['far'] - m['r'] for x, m in zip(LIM, M)]
    X = T.reshape(-1, 3, 3).astype(float); n = np.cross(X[:, 1] - X[:, 0], X[:, 2] - X[:, 0]); l = np.linalg.norm(n, axis=1); fl = X[(n[:, 1] > .5 * l) & (l > 1e-6) & (FL == 1)]; flo, fhi = fl.min(1), fl.max(1)      # solid ground
    def cubes(lo, hi, pad=10.):         # clip boxes that touch a box
        c = np.array([[(lo - pad, hi + pad)[z >> q & 1][q] for q in range(3)] for z in range(8)]); r = []
        for i, (_, _, half, inv) in enumerate(CUBE):
            p = c @ inv[:3, :3] + inv[3, :3]
            if (p.min(0) < half).all() and (p.max(0) > -half).all(): r.append(i)
        return r
    def reach(lo, hi):                  # cells the camera can be in: {box: 64 weights}
        k = (fhi[:, 0] > lo[0]) & (flo[:, 0] < hi[0]) & (fhi[:, 2] > lo[2]) & (flo[:, 2] < hi[2]); t = np.ascontiguousarray(fl[k].reshape(-1, 9), np.float32); mx = 1 << 20
        while True:
            o = np.zeros((mx, 4), np.int32); n = L.reach(PT(t, Fl), len(t), PT(np.array(lo, np.float32), Fl), PT(np.array(hi, np.float32), Fl), U8(o), mx)
            if n >= 0: break
            mx *= 4
        W = {}; o = np.unique(o[:n], axis=0)                      # near ones last: they win
        for x, y, z, g in o.tolist(): W.setdefault((x >> 2, y >> 2, z >> 2), np.zeros(64))[(x & 3) + 4 * (y & 3) + 16 * (z & 3)] = 1 if g else .4
        return W
    CORN = np.array([[x, y, z] for z in range(5) for y in range(5) for x in range(5)], float) * Q; MID = np.array([[x, y, z] for z in range(4) for y in range(4) for x in range(4)], float) * Q + 2.5
    CI = np.array([[(x + a) + 5 * (y + b) + 25 * (z + c) for a in (0, 1) for b in (0, 1) for c in (0, 1)] for z in range(4) for y in range(4) for x in range(4)])
    f32 = lambda e: np.ascontiguousarray(e, np.float32)
    CAM = f32(np.loadtxt(os.environ['CAMS'], ndmin=2).reshape(-1, 3)) if os.environ.get('CAMS') else np.zeros((0, 3), np.float32); cb = np.zeros(len(CAM), np.int32); LOW.behinds(PT(CAM, Fl), len(CAM), U8(FULL.astype(np.uint8)), U8(cb)); BEHIND = max(BEHIND, -int(-2 * np.percentile(cb, 99) // 50) * 50 if len(cb) else 0)
    say(len(CAM), 'real camera places; from behind, of 1000:', 'half', int(np.median(cb)) if len(cb) else 0, 'most', int(cb.max(initial=0)), '; limit', BEHIND)
    def real(rng, box, mask):           # real camera places in and beside the cells, 12 more round each: none is left out
        o = np.array(box) * S; c = CAM[((CAM > o - Q) & (CAM < o + S + Q)).all(1)]; c = np.concatenate([c, (c[:, None] + rng.uniform(-2.5, 2.5, (len(c), 12, 3))).reshape(-1, 3)]); k = np.floor((c - o) / Q).astype(int); ok = ((k >= 0) & (k < 4)).all(1); ok[ok] = mask[k[ok] @ [1, 4, 16]]; return f32(c[ok])
    def outside(e, hide): e = f32(e); o = np.zeros(len(e), np.int32); LOW.behinds(PT(e, Fl), len(e), U8(hide), U8(o)); return o <= BEHIND
    def looks(e, hide, cand): e = f32(e); v = np.zeros((len(e), nm), np.uint8); L.looks(PT(e, Fl), len(e), U8(hide), U8(cand), U8(v)); return v.astype(bool)
    def some(rng, box, cells, n, hide):                           # random eyes in the cells, half of them on a cell's side
        e = rng.uniform(0, Q, (n, 3)); q = rng.random(n) < .5; ax = rng.integers(3, size=n); e[q, ax[q]] = np.round(e[q, ax[q]] / Q) * Q; e += MID[np.array(cells)[rng.integers(len(cells), size=n)]] - 2.5 + np.array(box) * S; return e[outside(e, hide)]
    def solve_rings(box, w, seed):          # the cells for themselves that have the same clip boxes: whole boxes leave hardly a hider that is always on
        G, o = {}, np.array(box) * S
        for i in np.nonzero(w > 0)[0]: a = o + MID[i] - 2.5; G.setdefault(tuple(cubes(a, a + Q, 0.)), []).append(i)
        return [r for k, (cs, i) in enumerate(sorted(G.items())) if cs for r in solve(box, np.where(np.isin(np.arange(64), i), w, 0), seed + [k], cs, 6)]
    def solve(box, w, seed, cs=None, most=3):
        o = np.array(box) * S; lo, hi = o, o + S; cs = cs or cubes(lo, hi, float(os.environ.get('PAD', 10)))
        if not cs: return []
        on = set.intersection(*(CUBE[i][0] for i in cs)); may = set.union(*(CUBE[i][0] for i in cs)); f = [np.linalg.norm(np.maximum(np.abs(lo - m['c']), np.abs(hi - m['c']))) for m in M]; g = [np.linalg.norm(np.maximum(0, np.maximum(lo - m['c'], m['c'] - hi))) for m in M]
        hm = np.array([KEY[i] in on and not mov[i] and f[i] < .9 * LIM[i] for i in range(len(M))]); cm = np.array([KEY[i] in may and not mov[i] and g[i] < 1.1 * LIM[i] for i in range(len(M))])
        hide = (hm[MM] & FULL).astype(np.uint8); cand = (cm[MM] if not RG else np.array([m['key'] < 0 and g[i] < LIM[i] for i, m in enumerate(M)])[MM]).astype(np.uint8); c = cand.astype(bool)
        if not c.any(): return []
        use = w > 0; near = np.zeros(125, bool); near[CI[use].ravel()] = True; near[near] = outside(CORN[near] + o, hide); mid = use.copy(); mid[mid] = outside(MID[mid] + o, hide); use &= mid | (near[CI].sum(1) >= 3)
        if not use.any(): return []
        vc = np.zeros((125, nm), bool); vm = np.zeros((64, nm), bool)
        if near.any(): vc[near] = looks(CORN[near] + o, hide, cand)
        if mid.any(): vm[mid] = looks(MID[mid] + o, hide, cand)
        see = vc[CI].any(1) | vm; rng = np.random.default_rng(seed); free = use.copy(); r = []
        while free.any() and len(r) < most:
            val = np.where(free, ((~see & c) * GAIN).sum(1), 0); best = (0, None, None)
            for s in np.argsort(-val * w)[:4]:                    # grow the group while the sum of weight x saving rises
                if not val[s] > 0: continue
                S_, V = [int(s)], see[s].copy(); W_ = w[s]; tot = W_ * val[s]; rest = set(np.nonzero(free)[0].tolist()) - {int(s)}
                while rest:
                    q = np.array(sorted(rest)); t = ((~(see[q] | V) & c) * GAIN).sum(1) * (W_ + w[q]); k = int(np.argmax(t))
                    if t[k] <= tot * .999: break
                    tot = t[k]; S_.append(int(q[k])); V |= see[q[k]]; W_ += w[q[k]]; rest.discard(int(q[k]))
                if tot > best[0]: best = (tot, S_, V)
            if best[1] is None: break
            S_, V = best[1], best[2]; free[S_] = False
            if w[S_].sum() < .5 or best[0] / w[S_].sum() < LEAST: continue
            quiet = n = 0; mask = np.zeros(64, bool); mask[S_] = True; e = real(rng, box, mask)
            if len(e): V = V | looks(e, hide, cand).any(0) & c
            while quiet < (12 if (GAIN * (c & ~V)).sum() > 3 else 4) and n < 4000: v = looks(some(rng, box, S_, QUIET, hide), hide, cand) & c; n += max(len(v), 1); new = v.any(0) & ~V; V = V | new; quiet = 0 if new.any() else quiet + 1
            hid = c & ~V; ms = float((GAIN * hid).sum())
            if ms >= LEAST: r.append(dict(box=box, mask=mask, hid=hid, on=hm, ms=ms))
        return r
    W = {}
    for _, c, half, inv in CUBE:
        e = np.abs(np.linalg.inv(inv)[:3, :3]).T @ half
        for b, w in reach(c - e, c + e).items(): W[b] = np.maximum(W[b], w) if b in W else w
    C = ROUTE; n = len(C); inn = np.zeros(n, bool); inn[0] = True; d = np.linalg.norm(C - C[0], axis=1); par = np.zeros(n, int); E = []
    for _ in range(n - 1): d2 = np.where(inn, 1e18, d); j = int(d2.argmin()); E.append((par[j], j)); inn[j] = True; q = np.linalg.norm(C - C[j], axis=1); m = q < d; d[m] = q[m]; par[m] = j
    A = C[[a for a, _ in E]]; D = C[[b for _, b in E]] - A; D2 = np.maximum((D[:, [0, 2]] ** 2).sum(1), 1e-9)
    VOL = [x for x in s['IDB'] if np.linalg.norm(x[0]) < 150]; VH = np.array([h for h, _ in VOL]); VR = np.array([m[:3, :3] for _, m in VOL]); VP = np.array([m[3, :3] for _, m in VOL])      # the numbered boxes themselves, without those round half the stage
    def off(b):                         # how far a box is from the numbered boxes or, 10 more, from the tree; and from the tree alone, height counted a little less
        p = (np.array(b) + .5) * S; t = np.clip(((p - A) * D)[:, [0, 2]].sum(1) / D2, 0, 1); q = p - A - D * t[:, None]; a = float(np.sqrt(q[:, 0] ** 2 + q[:, 2] ** 2 + (.7 * q[:, 1]) ** 2).min()); return min(a + 10, float(np.linalg.norm(np.maximum(0, abs((p[:, None] * VR).sum(1) + VP) - VH), axis=1).min())), a
    OFF = {b: off(b) for b in W}; BOX = sorted((b for b in W if OFF[b][0] < 50 and cubes(np.array(b) * S, np.array(b) * S + S, 0.)), key=lambda b: (OFF[b], b)); NEAR = {b: 1 / (1 + (OFF[b][0] / 15) ** 2) for b in W}
    if len(CAM):                        # with real places: those boxes first, and the more a record counts the nearer it is to one
        D_ = {b: float(np.linalg.norm(np.maximum(0, abs(CAM - (np.array(b) + .5) * S) - S / 2), axis=1).min()) for b in W}; NEAR = {b: .3 * NEAR[b] + 1 / (1 + (D_[b] / 10) ** 2) for b in W}; BOX.sort(key=lambda b: min(D_[b], 15 + OFF[b][0]))
    if os.environ.get('NEARCAM'):         # only boxes with a real camera place in them or this near
        d = float(os.environ['NEARCAM']); n0 = len(BOX); BOX = [b for b in BOX if len(CAM) and (abs(CAM - (np.array(b) + .5) * S) < S / 2 + d).all(1).any()]; say(len(BOX), 'of', n0, 'boxes have a real camera place within', d)
    say(len(BOX), 'boxes near the route of', len(W))
    codes = sorted(range(len(M)), key=lambda i: M[i]['code']); rank = {i: k for k, i in enumerate(codes)}; ofm = [np.nonzero(MM == i)[0] for i in range(len(M))]; VL = np.array([x[1] for x in MESH]); some_ = np.array([FULL[k].any() for k in ofm])
    def bits(h):                        # {model: bits, None: every list the model has}
        o = {}
        for i in range(len(M)):
            k = ofm[i][h[ofm[i]]]
            if len(k) == M[i]['nv']: o[rank[i]] = None
            elif (VL[k] < 64).any(): o[rank[i]] = sum(1 << int(x) for x in VL[k] if x < 64)
        return o
    def pack(rs):                       # a list that hides nearly as much and is there already is taken again
        have, rec = [], []
        for r in sorted(rs, key=lambda r: -r['ms']):
            best = max((x for x in have if x[0] >= .85 * r['ms'] and not (x[1] & ~r['hid']).any()), key=lambda x: x[0], default=None)
            if best is None: best = (r['ms'], r['hid'], bits(r['hid'])); have.append(best)
            rec.append((r['box'], sum(1 << int(i) for i in np.nonzero(r['mask'])[0]), best[2], [rank[i] for i in codes if r['on'][i] and some_[i]]))
        return table(int(st[3:]), [(M[i]['code'], M[i]['nv']) for i in codes], rec)
    if RG: import hidden_rings; pack = lambda rs: hidden_rings.pack(rs, M, MM, some_, RG['size'])
    CELLS = {(x + i, y + j, z + k) for x, y, z in np.floor(CAM / Q).astype(int).tolist() for i in (-1, 0, 1) for j in (-1, 0, 1) for k in (-1, 0, 1)}      # rings: hidden only in cells with a real camera place in them or beside them, as hidden_pick.py does
    def seen_cells(r): r['mask'] = r['mask'] & np.array([(r['box'][0] * 4 + (m & 3), r['box'][1] * 4 + (m >> 2 & 3), r['box'][2] * 4 + (m >> 4)) in CELLS for m in range(64)]); return bool(r['mask'].any())
    def fault(r, e):                    # what the eyes e see of the hidden meshes: which, and the pixels of each eye
        hide = (r['on'][MM] & FULL).astype(np.uint8); v = looks(e, hide, r['hid'].astype(np.uint8)); px = np.zeros(len(e))
        for q in np.nonzero(v.any(1))[0]: n = np.zeros(nm, np.int32); FINE.count(PT(e[q:q + 1], Fl), U8(hide), U8(v[q].astype(np.uint8)), U8(n)); px[q] = float(n.max()) * FPX
        return v.any(0), px
    def other(i, n, k):                 # n eyes in record i's cells that solve has not used; k: another set
        r = rec[i]; return f32(some(np.random.default_rng([10 ** 6 + k, *(x + 512 for x in i[0]), i[1]]), r['box'], np.nonzero(r['mask'])[0], n, (r['on'][MM] & FULL).astype(np.uint8)))
    def seen(i): return real(np.random.default_rng([10 ** 6 + 4, *(x + 512 for x in i[0]), i[1]]), i[0], rec[i]['mask'])
    def key(i): e = seen(i); return (*i[:2], zlib.crc32(np.asarray(e, np.float32).tobytes()) ^ BEHIND) if len(e) or BEHIND > 300 else i[:2]      # a saved proof counts only for the same real places near the record and the same limit
    def prove(i): i = i[:2]; a = other(i, 600, 0); b = seen(i); v, px = fault(rec[i], np.concatenate([a, b])); hid = rec[i]['hid'] & ~v; return hid, float((GAIN * hid).sum()), [px.max(initial=0), 600 - len(a), len(b)]
    def mend(i):                        # a record with a fault: without the meshes seen it is proved anew, once, by 1200 new eyes and 400 within 2.5 units of those that failed
        i = i[:2]; r = rec[i]; e = np.concatenate([other(i, 600, 0), seen(i)]); v, px = fault(dict(r, hid=r['all']), e); bad = e[px >= 2]; rng = np.random.default_rng([10 ** 6 + 2, *(x + 512 for x in i[0]), i[1]]); near = np.zeros((0, 3)); hide = (r['on'][MM] & FULL).astype(np.uint8)
        for _ in range(20):
            c = bad[rng.integers(len(bad), size=400)] + rng.uniform(-2.5, 2.5, (400, 3)); k = np.floor((c - np.array(r['box']) * S) / Q).astype(int); ok = ((k >= 0) & (k < 4)).all(1); ok[ok] = r['mask'][k[ok] @ [1, 4, 16]]; c = c[ok]; near = np.concatenate([near, c[outside(c, hide)] if len(c) else c])[:400]
            if len(near) == 400: break
        v, px = fault(r, np.concatenate([other(i, 1200, 1), f32(near), seen(i)])); hid = r['hid'] & ~v; return hid, float((GAIN * hid).sum()), [px.max(initial=0), len(near)]
    JOB['solve'] = lambda b: (solve if not RG else solve_rings)(b, np.maximum(W[b], .02), [x + 512 for x in b]); JOB['prove'] = prove; JOB['mend'] = mend; good, first, rec, again, out_ = [], [], {}, [], [0, 0]; room = int(os.environ.get('ROOM', 8192)); low = {x: W[x] == 1 for x in BOX if OFF[x][0] < 5}
    ROUND = 250 if not RG else 60; rounds = int(os.environ.get('ROUNDS', 99)); full = False
    old = {k[1] for k in saved(part) if k[0] == 'solve'}; a = 0; new_ = [b for b in BOX if b not in old]
    for z, ids in enumerate([[b for b in BOX if b in old]] + [new_[k:k + ROUND] for k in range(0, len(new_), ROUND)]):   # those of an earlier start, then the nearest boxes first; a table is written after every round, until one is full
        if full or z and a >= rounds * ROUND: break
        if not ids: continue
        new = []; a += len(ids)
        for i, r in spread('solve', ids, part):
            for j, x in enumerate(r): x['score'] = x['ms'] * NEAR[x['box']] * float((np.maximum(W[x['box']], .02) * x['mask']).sum()); rec[i, j] = x; new.append((i, j))
        say(a, 'boxes', len(rec), 'records')
        for i, (h, ms, big) in spread('prove', [key(i) for i in sorted(new)], part):
            r = rec[i[:2]]; r['all'] = r['hid']; r['hid'] = h; r['ms'] = ms; first.append(big[0]); out_[0] += big[1]; out_[1] += big[2]; r['ok'] = big[0] < 2 and ms >= LEAST * .7
        for i, (h, ms, big) in spread('mend', [key(i) for i in sorted(new, key=lambda i: -rec[i]['score']) if not rec[i]['ok'] and rec[i]['ms'] >= LEAST * .7], part):
            r = rec[i[:2]]; r['hid'] = h; r['ms'] = ms; r['ok'] = big[0] < 2 and big[1] >= 300 and ms >= LEAST * .7; again.append((big[0], r['ok']))
        good += [rec[i] for i in new if rec[i]['ok'] and (not RG or seen_cells(rec[i]))]      # fewer cells than were proved
        if RG:
            for r in good: r['score'] = r['ms'] * NEAR[r['box']] * float((np.maximum(W[r['box']], .02) * r['mask']).sum())
        for r in good: r['worth'] = r['score'] / (16 + (sum(2 + (0 if v is None else (v.bit_length() + 7) // 8) for v in bits(r['hid']).values()) if not RG else 2 * hidden_rings.runs(r['hid'][nm - RG['n']:])[0]))      # its own bytes, a list not shared
        good.sort(key=lambda r: (-r['worth'], r['box'])); lo, hi = 0, len(good)
        while lo < hi:
            m = (lo + hi + 1) // 2; b = pack(good[:m])
            if b is not None and len(b) <= room: lo = m
            else: hi = m - 1
        b = pack(good[:lo]); open(f'{out}/{s["WCB"]}.tmp', 'wb').write(b); os.replace(f'{out}/{s["WCB"]}.tmp', f'{out}/{s["WCB"]}' + ('.rng' if RG else '.hid')); f = np.array(first or [0])
        full = lo < len(good) and z >= 4; say(f'eyes left out as in a wall {out_[0]} of {600 * len(rec)} random, 0 of {out_[1]} at real camera places; {lo} of {len(good)} good records fit into {room} bytes, {len(rec) - len(good)} left out; largest fault, game pixels: none {(f == 0).sum()}, under 2 {((f > 0) & (f < 2)).sum()}, more {(f >= 2).sum()}; proved anew {len(again)}, of them good {sum(x[1] for x in again)}, largest fault left out {max([x[0] for x in again if not x[1]] or [0]):.0f}; {len(b)} bytes; '
            f'cells low over the route covered: {sum(int((low[r["box"]] & r["mask"]).sum()) for r in good[:lo] if r["box"] in low)} of {sum(int(x.sum()) for x in low.values())}; about {np.mean([r["ms"] for r in good[:lo]] or [0]):.1f} ms a record')
    say('complete' if not full else 'full')

if __name__ == '__main__':
    if sys.argv[1] == 'scene': scene(sys.argv[2], sys.argv[3], sys.argv[4] if len(sys.argv) > 4 else ASSETS + '/extracted/oneps2/unpacked')
    else: lists(sys.argv[2], sys.argv[3])
