#!/usr/bin/env python3
r"""Reorders a straight-line SH-4 block for dual issue (docs/VU1.md "Kernel pairing and vertex pipelining").
Used by gen_native_sh4.py on the lines between `! SCHED-BEGIN` and `! SCHED-END` of native_sh4.s (the source keeps the
block in its logical order; the generated C gets the reordered one).  A legal reordering: every instruction stays
behind the instructions it depends on (register, FPUL and T reads / writes; memory by class, see mem()).
Cost model = tests/vu1/fcost.py (flycast sh4_cycles.cpp): an instruction is free beside one of another group (MT
with anything), so the order alternates FE with LS / EX / MT.  Greedy list scheduling by critical path, the best of
RUNS seeded orders; deterministic.  A block may hold `.if` / `.else` / `.endif` sections, nested, on expressions
of macro arguments (`\x`: + - * == != < > and parentheses): every combination of the arguments is selected and
scheduled whole (equal selections once), and emitted under nested `.if \x` / `.else` per argument that changes the
selection.  An argument takes 0 and 1, or the values the invocations of the region's macro give it when those are
others (`.if \x == v` / `.else` per value).  FSCHG and FRCHG are barriers for every instruction naming a floating
point register.
usage (check): pairsched.py file.s   -> cost before / after of each region"""
import re, sys, random
RUNS = 400
FE = {'fadd', 'fsub', 'fmul', 'fdiv', 'fcmp/gt', 'fcmp/eq', 'float', 'ftrc', 'fsqrt', 'fsrra', 'fmac', 'frchg', 'fschg'}
LS = {'fmov.s', 'fmov', 'flds', 'fsts', 'lds', 'sts', 'fldi0', 'fldi1', 'fabs', 'fneg', 'mov.l', 'mov.w'}
EX = {'add', 'sub', 'and', 'or', 'xor', 'neg', 'not', 'movt', 'subc', 'dt', 'shll', 'shlr', 'shll8', 'shll16', 'shll2', 'shlr2', 'shlr8', 'shlr16',
      'swap.w', 'extu.b', 'extu.w', 'shld', 'shad'}
MT = {'cmp/pz', 'cmp/pl', 'cmp/gt', 'cmp/hi', 'cmp/eq', 'tst', 'nop'}
TW = {'fcmp/gt', 'fcmp/eq', 'subc', 'dt', 'shll', 'shlr'} | MT - {'nop'}          # write T
TR = {'movt', 'subc'}                                             # read T
RW2 = {'fadd', 'fsub', 'fmul', 'fdiv', 'add', 'sub', 'and', 'or', 'xor', 'subc', 'shld', 'shad'}   # op a,b: b = b op a
def mem(base, disp):
    """memory class of an access through `base`: accesses of different classes never alias (the kernel's contract)"""
    return 'M:%s:%s' % (base, disp) if base == 'r4' else 'M:' + base
FPR = re.compile(r'\b(fr|dr|xd|xf)\d+\b')
def parse(line):
    """-> (group, reads, writes) of one instruction.  FRCHG / FSCHG write BANK, which every instruction naming a floating
    point register reads: those stay on their side of it (the names are the bank's at that point), the others move
    across it freely"""
    g, R, W = parse1(line)
    if line.split()[0] in ('frchg', 'fschg'): W.add('BANK')
    elif FPR.search(line.split('!')[0]): R.add('BANK')
    return g, R, W
def parse1(line):
    t = line.split('!')[0].split()
    op = t[0]; a = [x for x in ''.join(t[1:]).replace('@(', '@(').split(',')] if len(t) > 1 else []
    s = ''.join(t[1:])
    R, W = set(), set()
    if op in ('mov', 'mov.l', 'mov.w', 'movca.l', 'fmov.s', 'fmov', 'lds.l'):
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
    elif op in ('fabs', 'fneg', 'fsrra', 'fsqrt', 'dt', 'shll', 'shlr', 'shll8', 'shll16', 'shll2', 'shlr2', 'shlr8', 'shlr16'): R.add(a[0]); W.add(a[0])
    elif op in ('nop', 'frchg', 'fschg'): pass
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
    c0 = cost([p[0] for p in P])
    if best[0] >= c0: best = (c0, list(range(n)))           # no better order found: the source's
    return [ins[i] for i in best[1]], c0, best[0]
ARG = re.compile(r'\\(\w+)')
def select(reg, env):
    """the region's lines under argument values env (nested .if / .else / .endif)"""
    out = []; stack = []                      # per open .if: (parent on, this branch on)
    on = True
    for x in reg:
        t = x.strip()
        if t.startswith('.if'):
            e = ARG.sub(lambda m: str(env[m.group(1)]), t[3:].strip())
            assert re.fullmatch(r'[0-9+\-*()<>=! ]+', e), 'pairsched: .if expression: ' + t
            stack.append((on, bool(eval(e)))); on = on and stack[-1][1]
        elif t.startswith('.else'): p, c = stack[-1]; stack[-1] = (p, not c); on = p and not c
        elif t.startswith('.endif'): on = stack.pop()[0]
        elif on: out.append(x)
    assert not stack, 'pairsched: unbalanced .if'
    return out
def macros(src):
    """.macro definitions: name -> (parameters [(name, default)], body lines)"""
    M = {}; cur = None
    for l in src:
        t = l.strip()
        if t.startswith('.macro '):
            f = t[7:].replace(',', ' ').split(); cur = (f[0], [(x.split('=')[0], x.split('=')[1] if '=' in x else None) for x in f[1:]], [])
        elif t.startswith('.endm') and cur: M[cur[0]] = (cur[1], cur[2]); cur = None
        elif cur: cur[2].append(l)
    return M
def expand(reg, M):
    """macro invocations in a region replaced by their bodies (arguments substituted; no \\@ labels)"""
    out = []
    for x in reg:
        t = x.split('!')[0].split(None, 1)
        if t and t[0] in M:
            ps, body = M[t[0]]; av = [a.strip() for a in t[1].split(',')] if len(t) > 1 else []
            env = {p: (av[i] if i < len(av) and av[i] else d) for i, (p, d) in enumerate(ps)}
            assert all(v is not None for v in env.values()), 'pairsched: macro argument missing: ' + x
            sub = [re.sub(r'\\(\w+)', lambda m: env.get(m.group(1), m.group(0)), b) for b in body]
            assert not any('\\@' in b or b.strip().endswith(':') for b in sub), 'pairsched: label in a scheduled macro'
            out += expand(sub, M)
        else: out.append(x)
    return out
def domains(src, M, mac):
    """argument name -> the values the invocations of macro mac give it (those other than 0 / 1 only)"""
    D = {}
    if mac not in M: return D
    ps = M[mac][0]
    for l in src:
        t = l.split('!')[0].split(None, 1)
        if not t or t[0] != mac: continue
        av = [a.strip() for a in t[1].split(',')] if len(t) > 1 else []
        for i, (p, d) in enumerate(ps):
            v = av[i] if i < len(av) and av[i] else d
            if v is not None and re.fullmatch(r'-?[0-9]+', v): D.setdefault(p, set()).add(int(v))
    return {p: sorted(v) for p, v in D.items() if not v <= {0, 1}}
def apply(src):
    """src lines -> lines with every SCHED region reordered (macro invocations in a region are expanded first)"""
    out = []; reg = None; M = macros(src); mac = None
    for l in src:
        t = l.strip()
        if t.startswith('.macro '): mac = t[7:].replace(',', ' ').split()[0]
        elif t.startswith('.endm'): mac = None
        if l.strip().startswith('! SCHED-BEGIN'): reg = []; out.append(l); continue
        if l.strip().startswith('! SCHED-END'):
            reg = expand(reg, M)
            names = sorted({a for x in reg if x.strip().startswith('.if') for a in ARG.findall(x)})
            dom = domains(src, M, mac)
            sel = {}                          # argument values -> selected lines
            import itertools
            for vals in itertools.product(*[dom.get(a, (0, 1)) for a in names]):
                sel[vals] = select(reg, dict(zip(names, vals)))
            done = {}; note = []
            def sched(lines):
                k = tuple(lines)
                if k not in done:
                    s, c0, c1 = schedule(lines); done[k] = s; note.append('%d -> %d issue slots, %d instructions' % (c0, c1, len(s)))
                return done[k]
            def emit(fixed):
                group = [v for v in sel if v[:len(fixed)] == fixed]
                if len({tuple(sel[v]) for v in group}) == 1: out.extend(sched(sel[group[0]])); return
                a = names[len(fixed)]
                if a not in dom:
                    out.append('.if \\' + a); emit(fixed + (1,)); out.append('.else'); emit(fixed + (0,)); out.append('.endif')
                    return
                vs = dom[a]                   # several values: .if \a == v / .else per value, the last one in the .else
                for v in vs[:-1]: out.append('.if \\%s == %d' % (a, v)); emit(fixed + (v,)); out.append('.else')
                emit(fixed + (vs[-1],)); out.extend(['.endif'] * (len(vs) - 1))
            emit(())
            out.append(l + ' (pairsched.py: %s)' % '; '.join(note)); reg = None; continue
        (out if reg is None else reg).append(l)
    assert reg is None
    return out
if __name__ == '__main__':
    for l in apply(open(sys.argv[1]).read().split('\n')):
        if 'SCHED-END' in l: print(l)
