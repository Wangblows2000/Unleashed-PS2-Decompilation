"""A finished hidden table against eyes in its own cells, spread evenly: what fails is cut.
  hidden_cut.py SCENE.pkl TABLE.hid OUT.hid ROUNDS TRACE.csv...    PROCS: processes, BESIDE=0: no cells beside logged ones, FIRST: number of the first round (its eyes hang on it)
Each round, in every cell of the table: the logged places, up to 16 of the circles round the player, and 27 places, one at random in each part of a 3 x 3 x 3 grid of the cell, others each round,
and the 26 corners, edge and face middles.
A cell from which a pixel of the game's picture or more of a hidden mesh shows leaves the table, and one with most of its eyes in a wall (not proven).  Ends after a round without one, or after ROUNDS (0: only the planted faults).
Last it puts a mesh that does show into 40 of the lists and counts how many of them the same look with other eyes finds."""
import sys, os, pickle, time, ctypes, multiprocessing as mp, numpy as np
import hidden_turn as HT, hidden_pick as HP
P = HT.P; t0 = time.time(); s = pickle.load(open(sys.argv[1], 'rb')); cod, R, L, no = HT.read(open(sys.argv[2], 'rb').read()); rounds = int(sys.argv[4]); files = sys.argv[5:]; M, MESH = s['M'], s['MESH']; nm = len(MESH)
T = np.ascontiguousarray(s['T'], np.float32); TN = np.searchsorted(s['ID'], np.arange(nm + 1)).astype(np.int32); FULL = np.array([TN[i] < TN[i + 1] and s['FL'][TN[i]] == 1 for i in range(nm)]); MM = np.array([m[0] for m in MESH]); NV = np.array([m[2] for m in MESH]); code = {m['code']: i for i, m in enumerate(M)}
def rec(r):
    p = r[3]; on = np.zeros(len(M), bool); on[[code[cod[L[p + 1 + j]]] for j in range(L[p])]] = True; p = r[2]; n = L[p]; p += 1; q = np.zeros(nm, bool)
    for _ in range(n):
        m, k = code[cod[L[p]]], L[p + 1]; p += 2
        if k == 255: q |= MM == m
        else: v = int.from_bytes(L[p:p + k], 'little'); p += k; q |= np.array([z[0] == m and z[1] < 64 and v >> z[1] & 1 == 1 for z in MESH])
    return on, q
E, K = HT.places(files, no); logged = E[K == 0]; E2 = HT.places(files, no, 12, (-37, -22, 8, 37), (1.,))[0]; l, low = ctypes.CDLL(HP.build(1024)), ctypes.CDLL(HP.build(64)); l.setup(P(T), P(TN), nm); low.setup(P(T), P(TN), nm)
real = {x.tobytes() for x in logged.astype(np.float32)}; cb = np.zeros(len(logged), np.int32); low.behinds(P(np.ascontiguousarray(logged, np.float32)), len(logged), P(FULL.astype(np.uint8)), P(cb)); wall = max(300, -int(-2 * np.percentile(cb, 99) // 50) * 50)
f5 = lambda e: tuple(np.floor(e / 5).astype(int).tolist()); at = {}
for j, e in enumerate(E): at.setdefault(f5(e), ([], []))[int(K[j] != 0)].append(e)
for e in E2: at.setdefault(f5(e), ([], []))[1].append(e)
GRID = np.array(list(np.ndindex(3, 3, 3)), float); EDGE = np.array(list(np.ndindex(3, 3, 3)), float) / 2 * 4.98 + .01; EDGE = EDGE[np.any((GRID != 1), 1)]; t = open(sys.argv[2], 'rb').read()
def one(j): return HP.look(l, low, wall, real, MM, FULL, nm, *j[:3])
def eyes(c, turn):                      # corners, edges and faces of the cell each round, the others new each round
    a = at.get(c, ([], [])); rng = np.random.default_rng([4242, turn, *(v + 5000 for v in c)])
    return np.array(list(a[0]) + [a[1][k] for k in rng.permutation(len(a[1]))[:16]] + list(np.array(c) * 5 + (GRID + rng.random((27, 3))) * 5 / 3) + list(np.array(c) * 5 + EDGE))
print(os.path.basename(sys.argv[2]), len(R), 'records,', sum(bin(r[1]).count('1') for r in R), 'cells, wall limit', wall, flush=True)
cellof = lambda r, i: ((((r[0] >> 20) & 1023) - 512) * 4 + (i & 3), (((r[0] >> 10) & 1023) - 512) * 4 + (i >> 2 & 3), ((r[0] & 1023) - 512) * 4 + (i >> 4))
if os.environ.get('BESIDE') == '0':     # only cells with a logged place
    for r in R: r[1] = sum(1 << i for i in range(64) if r[1] >> i & 1 and at.get(cellof(r, i), ([],))[0])
    R = [r for r in R if r[1]]
def jobs(turn):
    J = []
    for q, r in enumerate(R):
        on, hid = rec(r); J += [(eyes(cellof(r, i), turn), on, hid, q, i) for i in range(64) if r[1] >> i & 1]
    return J
def pool(J):
    with mp.get_context('fork').Pool(int(os.environ.get('PROCS', 5))) as p: return p.map(one, J, 4)
first = int(os.environ.get('FIRST', 1)); bad = wallc = []
for turn in range(first, first + rounds):
    J = jobs(turn); o = pool(J); wallc = [(j[3], j[4]) for x, j in zip(o, J) if 2 * x[1] > len(j[0])]
    bad = sorted([(x[2], int(NV[x[0]].sum()), x[3], j[3], j[4]) for x, j in zip(o, J) if x[0].any()], key=lambda x: -x[0])
    for q, i in [x[3:] for x in bad if x[0] >= 1] + wallc: R[q][1] &= ~(1 << i)
    print('round', turn, len(J), 'cells', sum(len(j[0]) for j in J), 'eyes,', sum(x[1] for x in o), 'left out as in a wall; a mesh shows in', len(bad), 'cells, 1 px or more, cut:', sum(x[0] >= 1 for x in bad), '; most eyes in a wall, cut:', len(wallc), '| %.0f s' % (time.time() - t0), flush=True)
    for x in bad[:6]: print('   %.1f px, %d vertices, eye %s' % x[:3], flush=True)
    R = [r for r in R if r[1]]; open(sys.argv[3], 'wb').write(HT.write(t, R))
    bad = [x for x in bad if x[0] >= 1]
    if not bad and not wallc: break
if rounds: print('CLEAN' if not bad and not wallc else 'NOT CLEAN: the last round still cut cells', len(R), 'records', os.path.getsize(sys.argv[3]), 'bytes', flush=True)
# planted faults: a mesh that shows from inside the cell goes into its list; only the 27 inside places of another round look for it
IN = slice(-53, -26); J = jobs(100); rng = np.random.default_rng(5); J = [J[k] for k in rng.permutation(len(J))[:40]]; o = pool([(j[0][IN], j[1], np.ones(nm, bool)) for j in J]); K2 = []
for x, j in zip(o, J):
    m = np.flatnonzero(x[0] & ~j[2])
    if len(m): h = j[2].copy(); h[rng.choice(m)] = True; K2.append((j, h))
Z = {(j[3], j[4]): j[0] for j in jobs(101)}; o = pool([(Z[j[3], j[4]][IN], j[1], h) for j, h in K2]); miss = [k for k, x in enumerate(o) if not x[0].any()]
print('planted', len(K2), 'found', len(K2) - len(miss), 'by the inside places of another round | %.0f s' % (time.time() - t0), flush=True)
if miss:
    o = pool([(K2[k][0][0][IN], K2[k][0][1], K2[k][1]) for k in miss]); print('   not found, pixels where it showed:', sorted(x[2] for x in o))
