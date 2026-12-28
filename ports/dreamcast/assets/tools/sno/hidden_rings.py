#!/usr/bin/env python3
"""Rings behind course, from the disc's data alone: assets/hidden/MD5.rng, which hidden_plugin.py puts behind the stage's hidden lists and src/platform/dc_hidden.c reads.
  hidden_rings.py scene SCENE.pkl OUT.pkl [UNPACKED]   the scene of hidden.py with the rings of the stage's set files as meshes of their own
  hidden.py lists OUT.pkl OUT_DIR                      ROOM: bytes a table; the rest as there
  hidden_rings.py check OUT.pkl TABLE.rng CAMS.txt     the table's own bytes against the picture: from every camera place of CAMS and 12 beside it, how many pixels (1024 across 90 degrees) of the rings
                                                       left out there are to be seen behind the course that is switched on; then again with one ring in view left out more: that must be found
  hidden_rings.py models OUT.pkl OUT_DIR               MD5.hid with the models and no lists, for a stage that has none: the rings' hiders are named by it
A ring stands as the eight-sided body round the sphere the game tests it with (0x7F8264: radius 0.5, the larger kinds 1; at day all rings are 1.4 times as
large, + 0x1A4 of the ring; the table says up to which size it holds).  Only rings that stand still are here: single ones (GIM_RING)
and the rows of GIM_RING_GENERATOR (func_0041BDC0: the ring numbered i, k is i x spacing across and k x spacing along the maker's z).  The game knows a ring by its place."""
import glob, os, pickle, re, struct, sys, zlib
import numpy as np
FAR = 139.          # dc_nncull.c NC_RING_PX: a ring of 0.5 is under 1.5 pixels beyond
def size16(st): return 16 if st[3] == '1' else 23       # the rings' size in 1/16: stg1xx: night

def quat(q): x, y, z, w = q; return np.array([[1 - 2 * (y * y + z * z), 2 * (x * y + z * w), 2 * (x * z - y * w)], [2 * (x * y - z * w), 1 - 2 * (x * x + z * z), 2 * (y * z + x * w)], [2 * (x * z + y * w), 2 * (y * z - x * w), 1 - 2 * (x * x + y * y)]])
def rings(sets, wap):
    """sets: {letter of the area: area_X.set}, wap: area_points.wap -> [(kind, place)], a row's rings one behind the other"""
    area = [np.frombuffer(wap, '<f4', 16, 0x20 + 64 * i).reshape(4, 4).astype(float) for i in range(struct.unpack_from('<I', wap, 8)[0])]; r = []
    for a, b in sorted(sets.items()):
        if ord(a) - 65 >= len(area): continue
        A = area[ord(a) - 65]
        for k in range(struct.unpack_from('<I', b, 0)[0] >> 8 & 0xFFFF):
            o, n = struct.unpack_from('<2I', b, 0x10 + 8 * k); i = struct.unpack_from('<%dI' % (n // 4), b, o); f = struct.unpack_from('<%df' % (n // 4), b, o)
            if i[1] not in (0x10000001, 0x10000002): continue
            P = np.array(f[2:5]) @ A[:3, :3] + A[3, :3]; R = quat(f[5:9]) @ A[:3, :3]
            if i[1] == 0x10000001: r.append((min(i[11], 6), P))
            elif i[11] == 0: r += [(0, P + R[0] * f[13] * x + R[2] * f[15] * z) for x in range(max(i[12], 1)) for z in range(i[14])]
    return r

def scene(path, out, un):
    from hidden import STAGES
    s = pickle.load(open(path, 'rb')); st = s['st']; info = STAGES[st][0]
    sets = {p[-5]: open(p, 'rb').read() for p in glob.glob(f'{un}/*/set_stage{st[3:]}.one.d/stage{st[3:]}.one.d/area_?.set')}
    R = rings(sets, open(f'{un}/{info}_stage_model.one/information.one.d/area_points.wap', 'rb').read()); print(st, len(R), 'rings')
    if not R: return 1
    F = [(0, 2, 4), (2, 1, 4), (1, 3, 4), (3, 0, 4), (2, 0, 5), (1, 2, 5), (3, 1, 5), (0, 3, 5)]; O = np.array([[1, 0, 0], [-1, 0, 0], [0, 1, 0], [0, -1, 0], [0, 0, 1], [0, 0, -1]], float) * size16(st) / 16; T, n0, m0 = [], len(s['MESH']), len(s['M'])
    for kind, p in R:           # both sides of every face: the tests drop those turned away
        v = p + O * (1. if kind else .5) * 3 ** .5
        for f in F: T += [v[list(f)].ravel(), v[list(f[::-1])].ravel()]
    s['T'] = np.concatenate([s['T'].reshape(-1, 9), np.array(T, np.float32)]); s['ID'] = np.concatenate([s['ID'], np.repeat(np.arange(n0, n0 + len(R), dtype=np.int32), 16)]); s['FL'] = np.concatenate([s['FL'], np.full(16 * len(R), 2, np.uint8)])
    s['MESH'] = list(s['MESH']) + [(m0 + i, 0, -1) for i in range(len(R))]; s['M'] = list(s['M']) + [dict(key=-1, nm='ring', c=p, r=(1. if k else .5) * size16(st) / 16, mov=False, nv=1, code=1 << 20) for k, p in R]
    s['RINGS'] = dict(n=len(R), nv=-1, far=FAR * size16(st) / 16, size=size16(st)); pickle.dump(s, open(out, 'wb')); return 0

def models(path, out):
    from hidtab import table
    s = pickle.load(open(path, 'rb')); M = sorted((m for m in s['M'] if m['key'] >= 0), key=lambda m: m['code']); open(f'{out}/{s["WCB"]}.hid', 'wb').write(table(int(s['st'][3:]), [(m['code'], m['nv']) for m in M], [])); return 0

def runs(h):                    # bits -> [(rings to skip, rings hidden)], each at most 255
    r, at, i, h = [], 0, 0, list(h) + [0]
    while i < len(h) - 1:
        if not h[i]: i += 1; continue
        j = i
        while h[j] and j - i < 255: j += 1
        while i - at > 255: r.append((255, 0)); at += 255
        r.append((i - at, j - i)); at = i = j
    return len(r), r

def pack(rs, M, MM, some, size=16):
    """the block behind the hidden lists' table: "RNG1", u32 check of the models in HID1's table, u16 rings, u16 records, u32 bytes | largest size of a ring in 1/16 << 20;
    places s16 x 3 in 1/8 unit (padded to 4 bytes); records as those of HID1; lists: hidden: n, n x (skip,
    hidden) over the rings; hiders: n, n models by their number in HID1's table.  Rings no record hides are not in it."""
    m0 = next(i for i, m in enumerate(M) if m['key'] < 0); n0 = int(np.searchsorted(MM, m0)); codes = sorted(range(m0), key=lambda i: M[i]['code']); rank = {i: k for k, i in enumerate(codes)}
    use = np.zeros(len(MM) - n0, bool)
    for r in rs: use |= r['hid'][n0:]
    ids = np.nonzero(use)[0]; P = np.round(np.array([M[m0 + i]['c'] for i in ids]).reshape(-1, 3) * 8).astype(int)
    if len(ids) > 512 or abs(P).max(initial=0) > 32767: return None
    blob, at = b'', {}
    def put(x):
        nonlocal blob
        if x not in at: at[x] = len(blob); blob += x
        return at[x]
    have, out = [], []
    for r in sorted(rs, key=lambda r: -r['ms']):       # a list that hides nearly as much and is there already is taken again
        h = r['hid'][n0:][ids]; b = max((x for x in have if x.sum() >= .85 * h.sum() and not (x & ~h).any()), key=lambda x: x.sum(), default=None)
        if b is None: b = h; have.append(b)
        n, q = runs(b); on = sorted(rank[i] for i in range(m0) if r['on'][i] and some[i])
        if n > 255: return None
        x, y, z = (v + 512 for v in r['box']); out.append((x << 20 | y << 10 | z, sum(1 << int(i) for i in np.nonzero(r['mask'])[0]), put(bytes([n]) + b''.join(bytes(v) for v in q)), put(bytes([len(on)] + on))))
    if len(blob) > 0xFFFF: return None
    b = P.astype('<i2').tobytes(); b += bytes(-len(b) % 4) + b''.join(struct.pack('<IQ2H', *r) for r in sorted(out)) + blob; b += bytes(-len(b) % 16)
    return struct.pack('<4sI2HI', b'RNG1', zlib.crc32(b''.join(struct.pack('<2H', M[i]['code'], M[i].get('nv', 0)) for i in codes)), len(ids), len(out), 16 + len(b) | size << 20) + b

def check(path, table, cams):
    import ctypes, subprocess, tempfile
    s = pickle.load(open(path, 'rb')); t = open(table, 'rb').read(); C = np.loadtxt(cams, ndmin=2)[:, :3]; C = C[abs(C).sum(1) > 1]; M, MESH, FL, ID = s['M'], s['MESH'], s['FL'], s['ID']; nm = len(MESH); n0 = nm - s['RINGS']['n']; MM = np.array([m[0] for m in MESH])
    T = np.ascontiguousarray(s['T'], np.float32); TN = np.searchsorted(ID, np.arange(nm + 1)).astype(np.int32); FULL = np.array([TN[i] < TN[i + 1] and FL[TN[i]] == 1 for i in range(nm)]); P = lambda a: a.ctypes.data_as(ctypes.c_void_p)
    with tempfile.TemporaryDirectory() as d: subprocess.check_call(['gcc', '-DR=1024', '-O3', '-march=native', '-ffast-math', '-w', '-shared', '-fPIC', '-o', d + '/v.so', os.path.join(os.path.dirname(os.path.abspath(__file__)), 'hidden_vis.c'), '-lm']); L = ctypes.CDLL(d + '/v.so')
    L.setup(P(T), P(TN), nm); _, _, n, k, size = struct.unpack_from('<4sI2HI', t); size &= 0xFFFFF; at = np.frombuffer(t, '<i2', 3 * n, 16).reshape(-1, 3) / 8; o = 16 + (6 * n + 3 & ~3); REC = [struct.unpack_from('<IQ2H', t, o + 16 * i) for i in range(k)]; lst = o + 16 * k
    pos = np.array([m['c'] for m in M if m['key'] < 0]); num = [int(np.argmin(abs(pos - a).max(1))) for a in at]; assert size == len(t) and all(abs(pos[i] - a).max() < .125 for i, a in zip(num, at)); near = np.array([[m['key'] >= 0, m['r'], *m['c']] for m in M], float)
    def left(e):                    # rings the table leaves out at e, read as dc_hidden.c does
        c = np.floor(e / 5).astype(int); b = (c >> 2) + 512; key = int(b[0]) << 20 | int(b[1]) << 10 | int(b[2]); q = int((c[0] & 3) + 4 * (c[1] & 3) + 16 * (c[2] & 3))
        for r in REC:
            if r[0] == key and r[1] >> q & 1:
                p = lst + r[2]; i, h = 0, []
                for j in range(t[p]): i += t[p + 1 + 2 * j]; h += [num[x] for x in range(i, i + t[p + 2 + 2 * j])]; i += t[p + 2 + 2 * j]
                return h, t[lst + r[3] + 1:lst + r[3] + 1 + t[lst + r[3]]]
        return [], b''
    codes = sorted((i for i, m in enumerate(M) if m['key'] >= 0), key=lambda i: M[i]['code'])
    def seen(e, h, on):             # pixels of the rings h behind the solid parts that every clip box round e switches on
        hide = np.array([i in on for i in range(len(M))])[MM] & FULL; ask = np.zeros(nm, bool); ask[[n0 + i for i in h]] = True; px = np.zeros(nm, np.int32); L.count(P(np.array(e, np.float32)), P(hide.astype(np.uint8)), P(ask.astype(np.uint8)), P(px)); return px[n0:]
    rng = np.random.default_rng(3); eyes = out = bad = live = plant = found = 0; worst = 0
    for c in C:
        for e in [c] + [c + rng.uniform(-2.5, 2.5, 3) for _ in range(12)]:
            eyes += 1; h, hid = left(e)
            on = None                   # what the clip boxes round the place leave on
            for keys, _, half, inv in s['CUBE']:
                if (abs(e @ inv[:3, :3] + inv[3, :3]) < half).all(): on = set(keys) if on is None else on | set(keys)
            f = np.linalg.norm(near[:, 2:] - e, axis=1); on = {i for i, m in enumerate(M) if on and m['key'] in on and not m['mov'] and f[i] < 200 + 3 * m['r']}
            if not h or not all(codes[x] in on for x in hid): continue      # a hider is off: the game draws every ring
            live += 1; out += len(h); px = seen(e, h, on)
            if px.sum() > 0: bad += 1; worst = max(worst, int(px.max()))
            if plant < 40:
                v = [i for i in np.nonzero(np.linalg.norm(pos - e, axis=1) < 60)[0] if i not in h]; pv = seen(e, v, on) if v else np.zeros(1)
                if pv.max(initial=0) > 4: plant += 1; found += seen(e, h + [int(pv.argmax())], on).sum() > 0
    print(s['st'], f'{size} bytes, {n} rings, {k} records; {eyes} eyes, {live} with rings left out, {out / max(eyes, 1):.1f} an eye; eyes that see one of them: {bad}, most pixels {worst} (1.35 to a pixel of the game across); planted {plant}, found {found}'); return 1 if bad or found < plant else 0

if __name__ == '__main__':
    if sys.argv[1] == 'check': sys.exit(check(*sys.argv[2:5]))
    if sys.argv[1] == 'models': sys.exit(models(*sys.argv[2:4]))
    sys.exit(scene(sys.argv[2], sys.argv[3], sys.argv[4] if len(sys.argv) > 4 else os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'extracted/oneps2/unpacked')))
