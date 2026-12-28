#!/usr/bin/env python3
"""The last check of a stage's hidden lists, with cameras a player can bring about; what fails is cut.
  hidden_turn.py SCENE.pkl TABLE.hid OUT.hid SECONDS TRACE.csv...    PROCS: processes
TRACE: memory traces of runs of the stage (names stage, updates, ms_state, cam0-2 the camera's place, g0-2 the point it looks at).  Eyes: every logged place, and circles around the point
looked at (yaw by 30 degrees, pitch -30, 0, 30, 60, radius as logged and 1.5 times), half a unit apart.  Each eye looks in all directions (six faces, 1024 across), so yaw, pitch and field of
view at one place are in it.  One pixel of a hidden mesh, seen past the record's own hiders: the eye's 5-unit cell leaves the record.  The logged places come first, then the cells in turn."""
import sys, os, csv, ctypes, math, pickle, struct, subprocess, tempfile, time, zlib, multiprocessing as mp
import numpy as np
P = lambda a: a.ctypes.data_as(ctypes.c_void_p); F = lambda v: struct.unpack('<f', struct.pack('<I', v & 0xFFFFFFFF))[0]

def read(t):
    g, ck, nm, nr, sz = struct.unpack_from('<4sI2HI', t); o = 16 + 4 * nm
    if g != b'HID1' or ck != zlib.crc32(t[16:]) or sz & 0xFFFFF != len(t): raise SystemExit('not a table')
    return [struct.unpack_from('<2H', t, 16 + 4 * i)[0] for i in range(nm)], [list(struct.unpack_from('<IQ2H', t, o + 16 * i)) for i in range(nr)], t[o + 16 * nr:], sz >> 20
def write(t, R):
    nm = struct.unpack_from('<H', t, 8)[0]; nr = struct.unpack_from('<H', t, 10)[0]; o = 16 + 4 * nm; b = t[16:o] + b''.join(struct.pack('<IQ2H', *r) for r in R) + t[o + 16 * nr:]
    return struct.pack('<4sI2HI', b'HID1', zlib.crc32(b), nm, len(R), 16 + len(b) | struct.unpack_from('<I', t, 12)[0] >> 20 << 20) + b
def cell(e): c = [math.floor(v / 5) for v in e]; return ((c[0] >> 2) + 512) << 20 | ((c[1] >> 2) + 512) << 10 | ((c[2] >> 2) + 512), (c[0] & 3) + 4 * (c[1] & 3) + 16 * (c[2] & 3)
class Table:
    def __init__(s, R):
        s.R, s.at = R, {}
        for i, r in enumerate(R): s.at.setdefault(r[0], []).append(i)
    def find(s, e): k, b = cell(e); return next(((i, b) for i in s.at.get(k, ()) if s.R[i][1] >> b & 1), None)
def places(files, no, yaw=0, pitch=(-30, 0, 30, 60), far=(1, 1.5)):
    k = no // 100; sid = 0x30 * k + (0 if k else 6) + (no % 100 // 10 - 1) * 6 + no % 10 - 1; Q = []
    for f in files:
        c = {}
        for r in csv.DictReader(open(f)):
            try: c[r['name']] = int(r['value'])
            except (ValueError, TypeError): continue
            if r['name'] == 'updates' and 'cam2' in c and 8 <= c.get('ms_state', 0) < 64 and c.get('stage') == sid: Q.append([F(c.get(x, 0x7FC00000)) for x in ('cam0', 'cam1', 'cam2', 'g0', 'g1', 'g2')])
    Q = np.array(Q, float).reshape(-1, 6); Q = Q[np.isfinite(Q[:, :3]).all(1) & (abs(Q[:, :3]) < 1e5).all(1)]; d = np.linalg.norm(Q[:, :3] - Q[:, 3:], axis=1); ok = (d > .3) & (d < 15); E = [(Q[:, :3], 0)]
    for y in range(yaw, 360 + yaw, 30):
        for p in pitch:
            a, b = np.radians(y), np.radians(p); u = np.array([np.cos(b) * np.cos(a), np.sin(b), np.cos(b) * np.sin(a)])
            for k in far: E.append((Q[ok, 3:] + u * (d[ok] * k)[:, None], 1))
    K = np.concatenate([np.full(len(e), k) for e, k in E]); E = np.concatenate([e for e, _ in E]); i = np.unique(np.round(E * 2).astype(int), axis=0, return_index=True)[1]; i.sort(); return E[i], K[i]

def main():
    t0 = time.time(); s = pickle.load(open(sys.argv[1], 'rb')); t = open(sys.argv[2], 'rb').read(); cod, R, L, no = read(t); limit = float(sys.argv[4]); E, K = places(sys.argv[5:], no); M, MESH = s['M'], s['MESH']; nm = len(MESH)
    T = np.ascontiguousarray(s['T'], np.float32); TN = np.searchsorted(s['ID'], np.arange(nm + 1)).astype(np.int32); FULL = np.array([TN[i] < TN[i + 1] and s['FL'][TN[i]] == 1 for i in range(nm)]); MM = np.array([m[0] for m in MESH]); NV = np.array([m[2] for m in MESH]); code = {m['code']: i for i, m in enumerate(M)}
    def lib(r):
        d = tempfile.mkdtemp(); so = d + '/v.so'; subprocess.check_call(['gcc', '-DR=%d' % r, '-O3', '-march=native', '-ffast-math', '-w', '-shared', '-fPIC', '-o', so, os.path.join(os.path.dirname(os.path.abspath(__file__)), 'hidden_vis.c'), '-lm'])
        l = ctypes.CDLL(so); os.unlink(so); os.rmdir(d); l.setup(P(T), P(TN), nm); return l
    G, tab, mem = lib(1024), Table(R), {}
    def rec(i):
        if i not in mem:
            p = R[i][3]; on = [code[cod[L[p + 1 + j]]] for j in range(L[p])]; p = R[i][2]; n = L[p]; p += 1; q = np.zeros(nm, bool)
            for _ in range(n):
                m, k = code[cod[L[p]]], L[p + 1]; p += 2
                if k == 255: q |= MM == m
                else: v = int.from_bytes(L[p:p + k], 'little'); p += k; q |= np.array([z[0] == m and z[1] < 64 and v >> z[1] & 1 == 1 for z in MESH])
            mem[i] = (np.isin(MM, on) & FULL).astype(np.uint8), q.astype(np.uint8)
        return mem[i]
    C = [(j, h) for j, h in ((j, tab.find(e)) for j, e in enumerate(E)) if h]; cnt, rank = {}, {}
    for z in np.random.default_rng(5).permutation(len(C)): c = C[z][1]; rank[z] = cnt.get(c, 0); cnt[c] = rank[z] + 1
    for _, h in C: rec(h[0])
    print('stg%03d: eyes %d (logged %d), in a cell with a list %d (logged %d), cells %d, records %d of %d' % (no, len(E), (K == 0).sum(), len(C), sum(K[j] == 0 for j, _ in C), len(cnt), len({h[0] for _, h in C}), len(R)), flush=True)
    def part(a):
        w, n = a; own = {c for i, c in enumerate(sorted(cnt)) if i % n == w}; out, done = {}, 0
        for z in sorted((z for z in range(len(C)) if C[z][1] in own), key=lambda z: (K[C[z][0]], rank[z])):
            if time.time() - t0 > limit: return out, done, False
            j, h = C[z]
            if h in out: continue
            e = np.ascontiguousarray(E[j:j + 1], np.float32); on, ask = rec(h[0]); v = np.zeros((1, nm), np.uint8); G.looks(P(e), 1, P(on), P(ask), P(v)); done += 1
            if v.any(): q = np.zeros(nm, np.int32); G.count(P(e), P(on), P(v[0]), P(q)); out[h] = (E[j].round(1).tolist(), int(K[j]), round(float(q.max()) * .665, 1))
        return out, done, True
    main.part = part; n = int(os.environ.get('PROCS', 2))
    with mp.get_context('fork').Pool(n) as p: res = p.map(call, [(w, n) for w in range(n)], 1)
    bad = {k: v for r in res for k, v in r[0].items()}
    for (i, b), v in sorted(bad.items()): print('  cut: record %d cell %d, eye %s %s, %s pixels' % (i, b, v[0], 'turned' if v[1] else 'LOGGED', v[2]))
    logged = [e for e, k in zip(E, K) if k == 0]; N = [list(r) for r in R]
    for i, b in bad: N[i][1] &= ~(1 << b)
    new = Table(N); hit = [h for h in map(new.find, logged) if h]; f = lambda a: sum(a) / max(1, len(logged)); hid = [rec(h[0])[1].astype(bool) for h in hit]; N2 = [r for r in N if r[1]]; b = write(t, N2); open(sys.argv[3], 'wb').write(b); read(b)
    print('stg%03d: %s, %d eyes looked at in %d s; cells cut %d (from a logged place %d), records %d -> %d, %d bytes; logged places with a list %d -> %d of %d; there hidden: %.0f of %d meshes (%.0f %%), %.0f vertices; mean over all logged places %.0f vertices'
          % (no, 'finished' if all(r[2] for r in res) else 'NOT FINISHED', sum(r[1] for r in res), time.time() - t0, len(bad), sum(not v[1] for v in bad.values()), len(R), len(N2), len(b), sum(bool(tab.find(e)) for e in logged), len(hit), len(logged),
             np.mean([h.sum() for h in hid] or [0]), nm, 100 * np.mean([h.sum() / nm for h in hid] or [0]), np.mean([NV[h].sum() for h in hid] or [0]), f([NV[h].sum() for h in hid])), flush=True)
    return 0 if all(r[2] for r in res) else 2
def call(a): return main.part(a)
if __name__ == '__main__': sys.exit(main())
