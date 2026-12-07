"""CFG + pipeline-source resolution for one VU1 chunk (used by vu1c.py).

Model: one instruction pair issues per cycle, no stall modelling.  Flag/Q/P results become visible 'lat' cycles after the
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
