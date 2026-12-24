"""CFG + pipeline-source resolution for one VU1 chunk (used by vu1c.py).

Model: one instruction pair issues per cycle; mac_sources also counts the waits for a VF result, sources does not.  Flag/Q/P results become visible 'lat' cycles after the
issuing pair.  A reader sees the most recent writer that completed on each path; a path reaching the chunk start
yields ENTRY (state carried in from the previous microprogram run)."""
from vu1dec import *

BR = ('b', 'bal', 'ibeq', 'ibne', 'ibltz', 'ibgtz', 'iblez', 'ibgez', 'jr', 'jalr')
COND = ('ibeq', 'ibne', 'ibltz', 'ibgtz', 'iblez', 'ibgez')
MACW = ('add', 'sub', 'mul', 'madd', 'msub', 'opmula', 'opmsub')
MACR = ('fmand', 'fmeq', 'fmor')
CLIPR = ('fceq', 'fcand', 'fcor', 'fcget')
STATR = ('fseq', 'fsand', 'fsor')
QW = {'div': 7, 'sqrt': 7, 'rsqrt': 13}
PW = {'esadd': 11, 'ersadd': 18, 'eleng': 24, 'erleng': 24, 'eatanxy': 54, 'eatanxz': 54, 'esum': 12, 'esqrt': 12, 'ersqrt': 18,
      'ercpr': 12, 'esin': 29, 'eatan': 54, 'eexp': 44}
ENTRY = -1


def writes_mac(p):
    return p['up']['op'] in MACW


def vf_lanes(p):
    """-> (read, written) sets of (VF register, lane) of a pair; VF0 never waits."""
    R = set(); W = set(); u = p['up']; l = p['lo']; op = u['op']
    L = lambda d: [c for c in range(4) if d['dest'] & (8 >> c)]
    if op in ('itof', 'ftoi', 'abs'): R |= {(u['fs'], c) for c in L(u)}; W |= {(u['ft'], c) for c in L(u)}
    elif op == 'clip': R |= {(u['fs'], c) for c in range(3)} | {(u['ft'], 3)}
    elif op not in ('nop', '?'):
        R |= {(u['fs'], c) for c in L(u)}
        if u['src2'] == 'ft': R |= {(u['ft'], c) for c in L(u)}
        elif u['src2'].startswith('bc'): R.add((u['ft'], 'xyzw'.index(u['src2'][2])))
        if not u.get('acc'): W |= {(u['fd'], c) for c in L(u)}
    op = l['op']
    if op == 'move': R |= {(l['fs'], c) for c in L(l)}
    elif op == 'mr32': R |= {(l['fs'], (c + 1) & 3) for c in L(l)}
    elif op in ('sq', 'sqi', 'sqd'): R |= {(l['fs'], c) for c in L(l)}
    elif op in ('mtir', 'esqrt', 'ersqrt', 'ercpr', 'esin', 'eatan', 'eexp'): R.add((l['fs'], l['fsf']))
    elif op in ('esadd', 'ersadd', 'eleng', 'erleng', 'eatanxy', 'eatanxz', 'esum'): R |= {(l['fs'], c) for c in range(4 if op == 'esum' else 3)}
    if op in ('div', 'rsqrt'): R.add((l['fs'], l['fsf']))
    if op in ('div', 'rsqrt', 'sqrt'): R.add((l['ft'], l['ftf']))
    if op in ('move', 'mr32', 'lq', 'lqi', 'lqd', 'mfir', 'mfp'): W |= {(l['ft'], c) for c in L(l)}
    return {x for x in R if x[0]}, {x for x in W if x[0]}


def target(i, p):
    return i + 1 + p['lo']['imm']


class Flow:
    def __init__(s, pairs, n):
        """pairs: decoded pairs of the chunk plus lookahead; first n are the chunk's own."""
        s.P = pairs; s.n = n
        s.succ = {}; s.pred = {}
        lab = {0}
        for i in range(n):
            p = s.P[i]; l = p['lo']
            if p['e']: lab.add(i + 2)
            if l['op'] in BR:
                if l['op'] not in ('jr', 'jalr'): lab.add(target(i, p))
                lab.add(i + 2)
        s.labels = {x for x in lab if 0 <= x < n}
        for i in range(len(pairs)):
            p = s.P[i]; l = p['lo']
            if p['e']: ns = [('e', i + 1)]
            elif l['op'] in BR: ns = [(i + 1, i)]
            else: ns = [(i + 1, -2)]
            s.succ[(i, -2)] = ns
        for b in range(len(pairs) - 1):
            l = s.P[b]['lo']
            if l['op'] in BR:
                ns = []
                if l['op'] not in ('jr', 'jalr'): ns.append((target(b, s.P[b]), -2))
                if l['op'] in COND or l['op'] in ('bal', 'jalr'): ns.append((b + 2, -2)) if l['op'] in COND else None
                s.succ[(b + 1, b)] = ns
        for k, v in s.succ.items():
            for t in v:
                if t[0] != 'e': s.pred.setdefault(t, []).append(k)

    def sources(s, iswriter, cap, readers, waitq=None):
        """-> {reader node: set(writer idx | ENTRY)}.  iswriter(pair)->latency (0 = not a writer)."""
        nodes = [n for n in s.succ if n[0] < len(s.P)]
        S = {(n, d): set() for n in nodes for d in range(cap + 1)}
        ch = True
        while ch:
            ch = False
            for (n, d), cur in S.items():
                new = set(cur)
                ps = s.pred.get(n, [])
                if n == (0, -2): new.add(ENTRY)
                for p in ps:
                    pp = s.P[p[0]]
                    w = iswriter(pp)
                    dd = cap if (waitq and waitq(pp)) else min(d + 1, cap)
                    if w and d + 1 >= w: new.add(p[0])
                    elif (p, dd) in S: new |= S[(p, dd)]
                if len(new) != len(cur): S[(n, d)] = new; ch = True
        return {r: S[(r, 0)] for r in readers if (r, 0) in S}

    def mac_sources(s, readers, back=10):
        """sources() for the MAC flags with the waits for VF results counted (result + 4 cycles, per lane): a pair that waits issues
        later and sees a newer flag. The VU0 program relies on it (`add.x vf0, vf4, vf4` before a flag test only waits)."""
        rw = {}; out = {}
        old = s.sources(lambda p: 4 if writes_mac(p) else 0, 4, [n for n in s.succ if n[0] < len(s.P)])
        def one(path):   # path: nodes, oldest first, the reader last
            ready = {}; t = -1; T = []
            for n in path:
                if n[0] not in rw: rw[n[0]] = vf_lanes(s.P[n[0]])
                R, W = rw[n[0]]; t = max([t + 1] + [ready.get(x, 0) for x in R]); T.append(t)
                for x in W: ready[x] = t + 4
            for k in range(len(path) - 2, -1, -1):
                if writes_mac(s.P[path[k][0]]) and T[k] + 4 <= t: return {path[k][0]}
            return None
        for r in readers:
            if r not in old: continue
            res = set(); st = [[r]]
            while st:
                path = st.pop(); ps = s.pred.get(path[0], [])
                if path[0] == (0, -2) or not ps or len(path) > back:
                    res |= one(path) or (old[r] if len(path) > back else {ENTRY} if path[0] == (0, -2) else set())   # no way in: nothing
                if len(path) <= back: st += [[p] + path for p in ps]
            out[r] = res
        return out
