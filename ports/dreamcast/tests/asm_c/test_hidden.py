"""test_hidden.py OUT [TABLES]: random hidden lists and camera places, with the answers from the lists themselves"""
import os, random, struct, sys
import numpy as np
sys.path.insert(0, 'assets/tools/sno'); from hidtab import table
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
    out.append(u(R.randrange(1, 60), len(tab), nm, stg) + tab + b''.join(u(l, ty, n) for l, ty, n in codes))
    for q in range(120):
        r = R.choice(recs) if recs and (R.random() < .8 or q == 119) else None; cell = R.choice([i for i in range(64) if r[1] >> i & 1]) if r else R.randrange(64); box = r[0] if r else tuple(c + R.randrange(-5, 6) for c in ctr)
        e = [(box[k] * 4 + (cell >> 2 * k & 3)) * 5 + R.uniform(.1, 4.9) for k in range(3)]
        if q == 0 and last: e, box, cell = last       # the place of the table before
        last = e, box, cell; hit = [x for x in recs if x[0] == box and x[1] >> cell & 1]; r = hit[0] if hit else None
        A = np.linalg.qr(np.array([[R.gauss(0, 1) for _ in range(3)] for _ in range(3)]))[0]; off = R.randrange(nm) if R.random() < .3 else -1; how = R.randrange(7)
        ans = {} if not r or off in r[3] else r[2]
        out.append(u(1 if R.random() < .8 else 2) + struct.pack('<3f9f', *e, *A.ravel()) + u(off, how) + b''.join(u(1, 0, 0) if m in ans and ans[m] is None else u(0, ans.get(m, 0), ans.get(m, 0) >> 32) for m in range(nm)))
    out.append(u(0))
open(sys.argv[1], 'wb').write(b''.join(out))
