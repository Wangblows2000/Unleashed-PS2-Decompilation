#!/usr/bin/env python3
"""A stage's hidden table chosen by where the camera really was, from the records hidden.py has worked out.
  hidden_pick.py SCENE.pkl OUT.hid SECONDS PART[,PART...] TRACE.csv...    ROOM: bytes (8192), PROCS: processes, BESIDE=0: no cells beside logged ones, RAW=1: ends after step 3, for hidden_cut.py
PART: the .part files of hidden.py runs of the same scene (records and their proof).  TRACE: as for hidden_turn.py.
1. Records whose proof found no fault; only cells with a logged place in them or beside them stay (5 units each way); a cell counts by the places in it and a quarter of those beside it.
2. Eyes of hidden_turn.py's kind (logged, and turned round the point looked at), up to EYES a cell, 1024 across: a mesh one of them sees is taken out of the list, the cell stays.  Cells where
   that would cost a list more than SPLIT of its worth get a list of their own.
3. What brings most for its bytes, until ROOM is full; a list that is there already and hides nearly as much is taken again.
4. The same for what was chosen with other eyes: all logged ones, circles between those of step 2 (yaw + 15, other pitches and radius), random ones in the cells; again until nothing new is chosen.
5. The check, with eyes nothing was chosen by (other circles, other random ones): what they still see is printed and taken out, then new eyes, until such a round sees less than 2 pixels of a mesh.  OUT.part keeps steps 2 and 4, a new start goes on from there.
Whatever comes out goes through hidden_cut.py before it is used."""
import sys, os, pickle, time, hashlib, ctypes, multiprocessing as mp, numpy as np
import hidden_turn as HT
from hidtab import table
P = HT.P; EYES, SPLIT, LEAST = 24, .15, .7

def main():
    t0 = time.time(); s = pickle.load(open(sys.argv[1], 'rb')); limit = float(sys.argv[3]); files = sys.argv[5:]; no = int(s['st'][3:]); room = int(os.environ.get('ROOM', 8192)); procs = int(os.environ.get('PROCS', 2)); say = lambda *a: print(s['st'], *a, f'| {time.time() - t0:.0f} s', flush=True)
    M, MESH = s['M'], s['MESH']; nm = len(MESH); T = np.ascontiguousarray(s['T'], np.float32); TN = np.searchsorted(s['ID'], np.arange(nm + 1)).astype(np.int32); FULL = np.array([TN[i] < TN[i + 1] and s['FL'][TN[i]] == 1 for i in range(nm)])
    MM = np.array([m[0] for m in MESH]); NV = np.array([m[2] for m in MESH]); VL = np.array([m[1] for m in MESH]); GAIN = .5e-3 * .4 * NV + .08 * .5      # hidden.py's
    codes = sorted(range(len(M)), key=lambda i: M[i]['code']); rank = {i: k for k, i in enumerate(codes)}; ofm = [np.nonzero(MM == i)[0] for i in range(len(M))]; some = np.array([FULL[k].any() for k in ofm])
    solved, proved = {}, {}
    for f in sys.argv[4].split(','):
        S, V = {}, {}
        with open(f, 'rb') as h:
            while True:
                try: k, i, r = pickle.load(h)
                except (EOFError, pickle.UnpicklingError): break
                n = k if isinstance(k, str) else k[0]
                if n == 'solve':
                    for j, x in enumerate(r): S[i, j] = x
                else: V[i[:2]] = r                                # (a second proof comes later and wins; a newer hidden.py adds a check word)
        for i, x in S.items():
            if i in V and V[i][2][0] < 2 and V[i][1] >= LEAST * .7: solved[f, i] = dict(box=x['box'], mask=x['mask'].copy(), hid=np.asarray(V[i][0], bool).copy(), on=np.asarray(x['on'], bool))
    R = list(solved.values()); E, K = HT.places(files, no); logged = E[K == 0]; vis = {}
    for c in np.floor(logged / 5).astype(int).tolist(): vis[tuple(c)] = vis.get(tuple(c), 0) + 1
    near = {}
    for c, n in vis.items():
        for d in np.ndindex(3, 3, 3) if os.environ.get('BESIDE') != '0' else [(1, 1, 1)]: q = (c[0] + d[0] - 1, c[1] + d[1] - 1, c[2] + d[2] - 1); near[q] = near.get(q, 0) + (n if d == (1, 1, 1) else .25 * n)
    cells = lambda r: [(r['box'][0] * 4 + (m & 3), r['box'][1] * 4 + (m >> 2 & 3), r['box'][2] * 4 + (m >> 4)) for m in map(int, np.flatnonzero(r['mask']))]
    bit = lambda c: (c[0] & 3) + 4 * (c[1] & 3) + 16 * (c[2] & 3); weight = lambda r: sum(near.get(c, 0) + .02 for c in cells(r)); worth = lambda h: float(GAIN[h].sum())
    for r in R:                           # nothing is hidden where no run has been
        for c in cells(r): r['mask'][bit(c)] = c in near
    R = [r for r in R if r['mask'].any()]; say(len(R), 'good records with a cell at a logged place or beside one,', len(logged), 'logged places,', len(E), 'eyes with the turned ones')
    l, low = ctypes.CDLL(build(1024)), ctypes.CDLL(build(64)); l.setup(P(T), P(TN), nm); low.setup(P(T), P(TN), nm); real = {x.tobytes() for x in logged.astype(np.float32)}
    cb = np.zeros(len(logged), np.int32); low.behinds(P(np.ascontiguousarray(logged, np.float32)), len(logged), P(FULL.astype(np.uint8)), P(cb)); wall = max(300, -int(-2 * np.percentile(cb, 99) // 50) * 50)      # hidden.py's
    main.look = lambda a: look(l, low, wall, real, MM, FULL, nm, *a); say('eyes with more than', wall, 'of 1000 directions met from behind are in a wall: not used, but for logged places')
    store = sys.argv[2] + '.part'; old = {}
    if os.path.exists(store):
        with open(store, 'rb') as h:
            while True:
                try: k, v = pickle.load(h); old[k] = v
                except (EOFError, pickle.UnpicklingError): break
    def seen(jobs):                       # [(eyes, on, asked)] -> what each set of eyes sees of the meshes asked for
        key = [hashlib.md5(np.asarray(e, np.float32).tobytes() + o.tobytes() + h.tobytes() + b'2').digest() for e, o, h in jobs]; new = [j for j, k in enumerate(key) if k not in old]; t = time.time()
        with open(store, 'ab') as f, mp.get_context('fork').Pool(procs) as p:
            for n, (j, v) in enumerate(p.imap_unordered(call, [(j, jobs[j]) for j in new], 1)):
                old[key[j]] = v; pickle.dump((key[j], v), f); f.flush()
                if time.time() - t > 60: t = time.time(); say('  ', n + 1, 'of', len(new), 'cells')
        return [old[k] for k in key]
    by = {}
    for j, c in enumerate(np.floor(E / 5).astype(int).tolist()): by.setdefault(tuple(c), []).append(j)
    rng = np.random.default_rng(11)
    # 2.
    jobs, at = [], []
    for i, r in enumerate(R):
        for c in cells(r):
            j = by.get(c)
            if j: j = sorted(rng.permutation(j).tolist(), key=lambda z: K[z])[:EYES]; jobs.append((E[j], r['on'], r['hid'])); at.append((i, c))
    say(len(jobs), 'cells of records with eyes,', sum(len(j[0]) for j in jobs), 'eyes'); out = [x[0] for x in seen(jobs)]; per = {}
    for (i, c), v in zip(at, out):
        if v.any(): per.setdefault(i, []).append((c, v))
    say('cells with a mesh showing', sum(map(len, per.values())), 'in', len(per), 'records'); extra = []
    for i, L in per.items():
        r = R[i]; w = worth(r['hid']); own = [(c, v) for c, v in L if worth(v) > SPLIT * w]; rest = [v for c, v in L if worth(v) <= SPLIT * w]
        if own:
            n = dict(r, mask=np.zeros(64, bool), hid=r['hid'] & ~np.any([v for _, v in own], 0))
            for c, _ in own: n['mask'][bit(c)] = True; r['mask'][bit(c)] = False
            extra.append(n)
        if rest: r['hid'] = r['hid'] & ~np.any(rest, 0)
    R = [r for r in R + extra if r['mask'].any() and worth(r['hid']) >= LEAST * .7]
    # 3.
    def bits(h):
        o = {}
        for i in range(len(M)):
            k = ofm[i][h[ofm[i]]]
            if len(k) == M[i]['nv']: o[rank[i]] = None
            elif (VL[k] < 64).any(): o[rank[i]] = sum(1 << int(x) for x in VL[k] if x < 64)
        return o
    size = lambda b: 1 + sum(2 if v is None else 2 + (v.bit_length() + 7) // 8 for v in b.values()); onl = lambda r: tuple(rank[i] for i in codes if r['on'][i] and some[i])
    def choose():
        left = 16 + 4 * len(M); have, ons, pick, todo = [], set(), [], [dict(r, mask=r['mask'].copy(), w=weight(r), b=bits(r['hid']), o=onl(r), v=worth(r['hid'])) for r in R]
        while todo:
            best = None
            for r in todo:
                old = max((h for h in have if h[0] >= .85 * r['v'] and not (h[1] & ~r['hid']).any()), key=lambda h: h[0], default=None); n = 16 + (0 if r['o'] in ons else 1 + len(r['o'])); a = old[0] if old else 0
                for v, m, h in ([(a, n, old)] if old else []) + [(r['v'], n + size(r['b']), None)]:
                    q = v * r['w'] / m
                    if left + m <= room - 16 and (best is None or q > best[0]): best = (q, r, m, h)
            if best is None: break
            _, r, m, h = best; h = h or (r['v'], r['hid'], r['b'])
            if not any(h is x for x in have): have.append(h)
            ons.add(r['o']); left += m; pick.append(dict(r, hid=h[1], b=h[2])); todo = [x for x in todo if x is not r]
            for x in todo:                                        # a cell has one list
                if x['box'] == r['box'] and (x['mask'] & r['mask']).any(): x['mask'] &= ~r['mask']; x['w'] = weight(x)
            todo = [x for x in todo if x['mask'].any()]
        return pick
    pack = lambda pk: table(no, [(M[i]['code'], M[i]['nv']) for i in codes], [(r['box'], sum(1 << int(i) for i in np.flatnonzero(r['mask'])), r['b'], list(r['o'])) for r in pk])
    def cover(pk):
        d = {c: worthv(r['hid']) for r in pk for c in cells(r)}; L = np.floor(logged / 5).astype(int).tolist(); g = [d.get(tuple(c), 0) for c in L]; return sum(x > 0 for x in g), sum(g) / max(1, len(g))
    worthv = lambda h: int(NV[h].sum())
    # 4., 5.
    def group(X):
        d = {}
        for e in X: d.setdefault(tuple(np.floor(e / 5).astype(int).tolist()), []).append(e)
        return d
    X = group(circles(logged, files, no, 15, (-45, -15, 15, 45), (.8, 1.25))); done = set(); own = lambda q, c: q['mask'][bit(c)]
    def test(pk, X, seed, each, few, every):    # cells of the table with a mesh showing; each: circle eyes a cell, few: random ones in a cell with a logged place in or beside it, every: in any other
        jobs, at = [], []
        for r in pk:
            for c in cells(r):
                rg = np.random.default_rng([seed, *(v + 5000 for v in c)]); n = few if c in near else every; e = [np.array(c) * 5 + rg.random((n, 3)) * 5] if n else []
                if c in X: e.append(np.array(X[c])[rg.permutation(len(X[c]))[:each]])
                if c in vis: e.append(E[[j for j in by[c] if K[j] == 0]])
                k = (seed, c, r['hid'].tobytes())
                if e and k not in done: done.add(k); jobs.append((np.concatenate(e), r['on'], r['hid'])); at.append((r, c))
        out = seen(jobs) if jobs else []; bad = [(r, c, v[0]) for (r, c), v in zip(at, out) if v[0].any()]; say('   eyes in a wall', sum(x[1] for x in out), '; most pixels of a mesh, eye:', sorted(((x[2], x[3]) for x in out if x[0].any()), key=lambda x: -x[0])[:5])
        for r, c, v in bad:                                       # out of every record that hides it from this cell
            for q in R:
                if q['box'] == r['box'] and own(q, c): q['hid'] = q['hid'] & ~v
        R[:] = [r for r in R if worth(r['hid']) >= LEAST * .7]
        return sum(len(j[0]) for j in jobs), len(jobs), len(bad), max((worthv(v) for _, _, v in bad), default=0), max((x[2] for x in out if x[0].any()), default=0)
    turn = last = 0; good = False
    while True:
        pk = choose(); b = pack(pk); n, v = cover(pk); say('table', turn, len(pk), 'records', len(b), 'bytes; logged places with a list', n, 'of', len(logged), 'mean vertices', round(v))
        if os.environ.get('RAW'): good, a = True, (0, 0, 0); break
        if time.time() - t0 > limit: break
        a = test(pk, X, 1, 24, 6, 1); say('other eyes: %d in %d cells, a mesh shows in %d, at most %d vertices of it, %.1f pixels' % a); turn += 1
        if a[2]: continue
        if good: break
        last += 1; Y = group(circles(logged, files, no, 7 + 5 * last % 30, (-37 + 4 * last % 15, -22 + 4 * last % 15, 8 + 4 * last % 15, 37 + 4 * last % 15), (.9 + .1 * (last % 5),)))
        a = test(pk, Y, 1 + last, 16, 8, 0); say('CHECK', last, 'with eyes nothing was chosen by: %d in %d cells, a mesh shows in %d, at most %d vertices of it, %.1f pixels' % a)
        if not a[2]: good = True; break
        good = a[4] < 2                                           # as hidden.py's proof; what showed is out all the same
    ok = good and not a[2]
    if ok: open(sys.argv[2], 'wb').write(b)
    say('finished, table written' if ok else 'NOT FINISHED, no table'); return 0 if ok else 2
def build(r):
    import subprocess, tempfile
    d = tempfile.mkdtemp(); so = d + '/v.so'; subprocess.check_call(['gcc', '-DR=%d' % r, '-O3', '-march=native', '-ffast-math', '-w', '-shared', '-fPIC', '-o', so, os.path.join(os.path.dirname(os.path.abspath(__file__)), 'hidden_vis.c'), '-lm']); return so
def look(l, low, wall, real, MM, FULL, nm, e, on, hid):      # -> meshes seen, eyes left out, the most pixels (of the game's picture) one eye sees of a mesh, that eye
    e = np.ascontiguousarray(e, np.float32); h = (on[MM] & FULL).astype(np.uint8); b = np.zeros(len(e), np.int32); low.behinds(P(e), len(e), P(h), P(b)); ok = (b <= wall) | np.array([x.tobytes() in real for x in e]); out = int((~ok).sum()); e = np.ascontiguousarray(e[ok]); v = np.zeros((len(e), nm), np.uint8)
    if len(e): l.looks(P(e), len(e), P(h), P(hid.astype(np.uint8)), P(v))
    px, at = 0., None
    for q in np.flatnonzero(v.any(1))[:8]:
        n = np.zeros(nm, np.int32); l.count(P(e[q:q + 1]), P(h), P(np.ascontiguousarray(v[q])), P(n)); z = round(float(n.max()) * .665, 1)
        if z >= px: px, at = z, e[q].round(1).tolist()
    return v.any(0) & hid, out, px, at
def call(a): return a[0], main.look(a[1])
def circles(logged, files, no, *a): return HT.places(files, no, *a)[0]
if __name__ == '__main__': sys.exit(main())
