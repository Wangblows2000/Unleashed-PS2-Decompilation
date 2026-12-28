"""test_hidden.py OUT [TABLES]: random hidden lists and camera places, with the answers from the lists themselves"""
import os, random, struct, sys
import numpy as np
sys.path.insert(0, 'assets/tools/sno'); from hidtab import table; import hidden_rings
R = random.Random(5); last = None; out = [struct.pack('<I', int(sys.argv[2]) if len(sys.argv) > 2 else 60)]; u = lambda *a: struct.pack('<%dI' % len(a), *(x & 0xFFFFFFFF for x in a))
for t in range(int(sys.argv[2]) if len(sys.argv) > 2 else 60):
    stg = R.randrange(1, 180); nm = R.randrange(1, 90); codes = sorted(R.sample([(l, ty, n) for l in range(5) for ty in (1, 2) for n in range(40)], nm)); models = [(l << 10 | ty << 7 | n, R.randrange(1, 60)) for l, ty, n in codes]; recs = []
    ctr = [R.randrange(-300, 300) for _ in range(3)]
    for b in {tuple(c + R.randrange(-3, 4) for c in ctr) for _ in range(R.randrange(0, 60))}:
        free = list(range(64)); R.shuffle(free)
        for _ in range(R.randrange(1, 4)):
            n = R.randrange(1, 22); cells, free = free[:n], free[n:]; on = R.sample(range(nm), R.randrange(0, min(nm, 9) + 1)); hid = {m: None if R.random() < .4 else R.getrandbits(models[m][1]) or 1 for m in R.sample(range(nm), R.randrange(1, nm + 1))}
            recs.append((b, sum(1 << c for c in cells), hid, on))
    tab = b'' if t % 9 == 8 else table(stg, models, recs); recs = recs if tab else []
    nr = R.randrange(1, 300); pl = np.array([[c * 20 + R.uniform(-100, 100) for c in ctr] for _ in range(nr)]); rr = []      # rings, a mesh each behind the models
    for b in {tuple(c + R.randrange(-3, 4) for c in ctr) for _ in range(R.randrange(1, 40))} if tab and t % 7 else ():
        free = list(range(64)); R.shuffle(free)
        for _ in range(R.randrange(1, 4)):
            n = R.randrange(1, 22); cells, free = free[:n], free[n:]; m = np.zeros(64, bool); m[cells] = True; p = R.random(); h = np.zeros(nm + nr, bool); h[nm:] = [R.random() < p for _ in range(nr)]; onm = np.zeros(nm + nr, bool); onm[R.sample(range(nm), R.randrange(0, min(nm, 9) + 1))] = True
            rr.append(dict(box=b, mask=m, hid=h, on=onm, ms=float(h.sum())))
    M = [dict(key=i, code=c) for i, (c, _) in enumerate(models)] + [dict(key=-1, code=1 << 20, c=p) for p in pl]; rtab = b''
    if rr:                          # a list taken again hides less than its own: the answers are what pack makes of it
        have = []
        for r in sorted(rr, key=lambda r: -r['ms']):
            k = max((x for x in have if x.sum() >= .85 * r['hid'].sum() and not (x & ~r['hid']).any()), key=lambda x: x.sum(), default=None)
            if k is None: k = r['hid']; have.append(k)
            r['ans'] = k
        rtab = hidden_rings.pack(rr, M, np.arange(nm + nr), np.ones(nm + nr, bool), 23) or b''; rr = rr if rtab else []
        if rtab: old = R.random() < .2; rtab = rtab[:4] + bytes(x ^ old for x in tab[4:8]) + rtab[8:]      # old: the block of another table, still in the heap: hides nothing
    out.append(u(R.randrange(1, 60), len(tab) + len(rtab), nm, stg) + tab + rtab + b''.join(u(l, ty, n) for l, ty, n in codes) + u(nr) + pl.astype('<f4').tobytes())
    for q in range(120):
        r = R.choice(recs) if recs and (R.random() < .8 or q == 119) else None; r = (z['box'], sum(1 << int(i) for i in np.nonzero(z['mask'])[0])) if rr and q % 3 == 1 and (z := R.choice(rr)) else r; cell = R.choice([i for i in range(64) if r[1] >> i & 1]) if r else R.randrange(64); box = r[0] if r else tuple(c + R.randrange(-5, 6) for c in ctr)
        e = [(box[k] * 4 + (cell >> 2 * k & 3)) * 5 + R.uniform(.1, 4.9) for k in range(3)]
        if q == 0 and last: e, box, cell = last       # the place of the table before
        last = e, box, cell; hit = [x for x in recs if x[0] == box and x[1] >> cell & 1]; r = hit[0] if hit else None
        A = np.linalg.qr(np.array([[R.gauss(0, 1) for _ in range(3)] for _ in range(3)]))[0]; off = R.randrange(nm) if R.random() < .3 else -1; how = R.randrange(7)
        ans = {} if not r or off in r[3] else r[2]
        out.append(u(1 if R.random() < .8 else 2) + struct.pack('<3f9f', *e, *A.ravel()) + u(off, how) + b''.join(u(1, 0, 0) if m in ans and ans[m] is None else u(0, ans.get(m, 0), ans.get(m, 0) >> 32) for m in range(nm)))
        hr = [x for x in rr if x['box'] == tuple(box) and x['mask'][cell]]; hr = hr[0] if hr and not old and off not in np.nonzero(hr[0]['on'])[0].tolist() else None; out.append(bytes(hr['ans'][nm:].astype(np.uint8)) if hr else bytes(nr))
    out.append(u(0))
open(sys.argv[1], 'wb').write(b''.join(out))
