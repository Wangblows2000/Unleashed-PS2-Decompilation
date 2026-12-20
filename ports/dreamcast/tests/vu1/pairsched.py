#!/usr/bin/env python3
"""Reorders a straight-line SH-4 block for dual issue (docs/VU1.md "Kernel pairing and vertex pipelining").
Used by gen_native_sh4.py on the lines between `! SCHED-BEGIN` and `! SCHED-END` of native_sh4.s (the source keeps the
block in its logical order; the generated C gets the reordered one).  A legal reordering: every instruction stays
behind the instructions it depends on (register, FPUL and T reads / writes; memory by class, see mem()).
Cost model = tests/vu1/fcost.py (flycast sh4_cycles.cpp): an instruction is free beside one of another group (MT
with anything), so the order alternates FE with LS / EX / MT.  Greedy list scheduling by critical path, the best of
RUNS seeded orders; deterministic.  A block may hold `.if x` / `.else` / `.endif` sections (one
expression, not nested): both variants are scheduled whole and emitted under the same `.if`.
usage (check): pairsched.py file.s   -> cost before / after of each region"""
import re, sys, random
RUNS = 400
FE = {'fadd', 'fsub', 'fmul', 'fdiv', 'fcmp/gt', 'fcmp/eq', 'float', 'ftrc', 'fsqrt', 'fsrra', 'fmac'}
LS = {'fmov.s', 'fmov', 'flds', 'fsts', 'lds', 'sts', 'fldi0', 'fldi1', 'fabs', 'fneg', 'mov.l', 'mov.w'}
EX = {'add', 'sub', 'and', 'or', 'xor', 'neg', 'not', 'movt', 'subc', 'dt', 'shll', 'shlr', 'shll8', 'shll16', 'shll2', 'shlr2', 'shlr8',
      'swap.w', 'extu.b', 'extu.w'}
MT = {'cmp/pz', 'cmp/pl', 'cmp/gt', 'cmp/hi', 'cmp/eq', 'tst', 'nop'}
TW = {'fcmp/gt', 'fcmp/eq', 'subc', 'dt', 'shll', 'shlr'} | MT - {'nop'}          # write T
TR = {'movt', 'subc'}                                             # read T
RW2 = {'fadd', 'fsub', 'fmul', 'fdiv', 'add', 'sub', 'and', 'or', 'xor', 'subc'}   # op a,b: b = b op a
def mem(base, disp):
    """memory class of an access through `base`: accesses of different classes never alias (the kernel's contract)"""
    return 'M:%s:%s' % (base, disp) if base == 'r4' else 'M:' + base
def parse(line):
    """-> (group, reads, writes) of one instruction"""
    t = line.split('!')[0].split()
    op = t[0]; a = [x for x in ''.join(t[1:]).replace('@(', '@(').split(',')] if len(t) > 1 else []
    s = ''.join(t[1:])
    R, W = set(), set()
    if op in ('mov', 'mov.l', 'mov.w', 'movca.l', 'fmov.s', 'fmov'):
        src, dst = re.match(r'(@\([^)]*\)|[^,]+),(.+)', s).groups()
        pair = lambda o: {'fr%d' % int(o[2:]), 'fr%d' % (int(o[2:]) + 1)} if o.startswith('dr') else {o}   # FMOV pair (SZ = 1)
        for o, isdst in ((src, 0), (dst, 1)):
            m = re.match(r'@\((\w+),(\w+)\)$', o)
            if m:
                d, b = m.groups()
                if d == 'r0': R.add('r0'); d = '*'
                R.add(b); (W if isdst else R).add(mem(b, d))
            elif o.startswith('@-'): b = o[2:]; R.add(b); W.add(b); W.add(mem(b, '*')); assert isdst
            elif o.endswith('+'): b = o[1:-1]; R.add(b); W.add(b); R.add(mem(b, '*')); assert not isdst
            elif o.startswith('@'): b = o[1:]; R.add(b); (W if isdst else R).add(mem(b, '0'))
            elif o.startswith('#'): pass
            else: (W if isdst else R).update(pair(o))
        g = 'MT' if op == 'mov' and not src.startswith('#') else 'EX' if op == 'mov' else 'LS'
        return g, R, W
    g = 'FE' if op in FE else 'LS' if op in LS else 'EX' if op in EX else 'MT' if op in MT else None
    if g is None: raise SystemExit('pairsched: unknown instruction: ' + line)
    if op in RW2: x, y = a; R |= {y} | ({x} if not x.startswith('#') else set()); W.add(y)
    elif op in ('fcmp/gt', 'fcmp/eq', 'cmp/gt', 'cmp/hi', 'cmp/eq', 'tst'): R |= set(a)
    elif op in ('cmp/pz', 'cmp/pl'): R.add(a[0])
    elif op in ('flds', 'lds', 'float', 'ftrc', 'fsts', 'sts', 'neg', 'not', 'swap.w', 'extu.b', 'extu.w'): R.add(a[0]); W.add(a[1])
    elif op == 'fmac': R |= set(a); W.add(a[2])
    elif op in ('fldi0', 'fldi1', 'movt'): W.add(a[0])
    elif op in ('fabs', 'fneg', 'fsrra', 'dt', 'shll', 'shlr', 'shll8', 'shll16', 'shll2', 'shlr2', 'shlr8'): R.add(a[0]); W.add(a[0])
    elif op == 'nop': pass
    else: raise SystemExit('pairsched: no operand rule: ' + line)
    if op in TW: W.add('T')
    if op in TR: R.add('T')
    return g, R, W
def cost(groups):
    last = 'CO'; c = 0
    for u in groups:
        if last == 'CO' or (last == u and last != 'MT'): last = u; c += 1
        else: last = 'CO'
    return c
def schedule(lines):
    ins = [l for l in lines if l.strip() and not l.strip().startswith('!')]
    P = [parse(l) for l in ins]; n = len(ins)
    pred = [set() for _ in range(n)]
    for j in range(n):
        gj, Rj, Wj = P[j]
        for i in range(j):
            gi, Ri, Wi = P[i]
            if (Wi & Rj) or (Wi & Wj) or (Ri & Wj): pred[j].add(i)
    succ = [[] for _ in range(n)]
    for j in range(n):
        for i in pred[j]: succ[i].append(j)
    depth = [1] * n
    for i in range(n - 1, -1, -1):
        for j in succ[i]: depth[i] = max(depth[i], depth[j] + 1)
    best = None
    for run in range(RUNS):
        rnd = random.Random(run); jit = 0 if run == 0 else rnd.choice((1, 2, 4, 8))
        left = [len(p) for p in pred]; ready = [i for i in range(n) if not left[i]]; order = []; last = 'CO'
        cnt = {'FE': 0, 'LS': 0, 'EX': 0, 'MT': 0}
        for p in P: cnt[p[0]] += 1
        while ready:
            def key(i):
                g = P[i][0]
                if last == 'CO': pair = 0                # opens a slot: the scarcer side waits for a partner
                else: pair = 1 if (g != last or g == 'MT') else -1
                return (pair, depth[i] + (rnd.random() * jit if jit else 0), -i)
            i = max(ready, key=key); ready.remove(i); order.append(i); g = P[i][0]
            if last == 'CO' or (last == g and g != 'MT'): last = g
            else: last = 'CO'
            for j in succ[i]:
                left[j] -= 1
                if not left[j]: ready.append(j)
        c = cost([P[i][0] for i in order])
        if best is None or c < best[0]: best = (c, order)
    assert sorted(best[1]) == list(range(n))
    return [ins[i] for i in best[1]], cost([p[0] for p in P]), best[0]
def apply(src):
    """src lines -> lines with every SCHED region reordered"""
    out = []; reg = None
    for l in src:
        if l.strip().startswith('! SCHED-BEGIN'): reg = []; out.append(l); continue
        if l.strip().startswith('! SCHED-END'):
            # one level of .if / .else / .endif inside a block: each variant is scheduled whole
            cond = [x for x in reg if x.strip().startswith('.if')]
            note = []
            for var in ((1, 0) if cond else (None,)):
                sel = []; on = None
                for x in reg:
                    t = x.strip()
                    if t.startswith('.if'): assert on is None and t == cond[0].strip(), 'one .if expression per block'; on = 1
                    elif t.startswith('.else'): on = 0
                    elif t.startswith('.endif'): on = None
                    elif on is None or on == var: sel.append(x)
                s, c0, c1 = schedule(sel)
                if cond: out.append(cond[0] if var else '.else')
                out += s; note.append('%d -> %d issue slots, %d instructions' % (c0, c1, len(s)))
            if cond: out.append('.endif')
            out.append(l + ' (pairsched.py: %s)' % '; '.join(note)); reg = None; continue
        (out if reg is None else reg).append(l)
    assert reg is None
    return out
if __name__ == '__main__':
    for l in apply(open(sys.argv[1]).read().split('\n')):
        if 'SCHED-END' in l: print(l)
