#!/usr/bin/env python3
r"""Order of an SH-4 loop's instructions over several rounds (software pipelining), by the timing model's rules.

usage: looporder.py FILE.loop [SECONDS] [SEED]      prints the loop, the rounds before it, its cycles
FILE: one line an instruction, in the order of one vertex's work; `!` a comment;  `.sz 1`: FMOV moves pairs; `.free REG..`: registers whose value is not
followed (an accumulator); `.ptr REG STEP`: a pointer, STEP bytes a vertex; `.last REG..`: stores through these and what is marked `!L` are the last round's
(the loop may then start vertices past the end: they read, but write nothing);  `!W50` .. `!R50` on two
lines (50 .. 53): the second comes after the first (two stores to one address).  DT and the branch are added.
An instruction may move over the loop's end into another round.  Every order tried is run symbolically for several rounds: each source must hold the value of its own
vertex, each address its own offset.  Cost: flycast's cachesim.cpp issueOp (SH7750 manual, table 8.3), steady state.  The first rounds: the loop without what belongs to vertices before the first."""
import os, re, subprocess, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
FE, LS, EX, MT, BR, CO = range(6)
UN = {}
for u, s in ((FE, 'fadd fsub fmul fdiv fmac fcmp/gt fcmp/eq float ftrc fsqrt fsrra fipr ftrv'), (LS, 'fmov fmov.s fabs fneg fldi0 fldi1 flds fsts lds sts mov.l mov.w mov.b movca.l pref'),
             (EX, 'add addc sub and or xor shld shad shll shll2 shll8 shll16 shlr shlr2 shlr8 shlr16 rotr rotl rotcl rotcr dt extu.b extu.w exts.w not neg movt swap.w xtrct'), (MT, 'cmp/eq cmp/gt cmp/hi tst nop')):
    for x in s.split(): UN[x] = u
def num(r):
    if r == 'T': return 48
    if r == 'fpul': return 49
    m = re.fullmatch(r'(r|fr|xf)(\d+)', r); return int(m[2]) + {'r': 0, 'fr': 16, 'xf': 32}[m[1]]
def parse(l, sz):
    """-> dict(unit, lat, lock, src, dst, inc: [(reg, step, before)], adr: (reg, disp), st)"""
    t = l.split('!')[0].split(None, 1); op = t[0]; a = [x.strip() for x in re.split(r',(?![^(]*\))', t[1])] if len(t) > 1 else []
    d = dict(unit=UN[op], lat=1, lock=0, src=[], dst=[], inc=None, adr=None, st=0, text=l.split('!')[0].strip(), last='!L' in l)
    fm = op.startswith('fmov'); size = 8 if fm and sz else {'mov.w': 2, 'mov.b': 1}.get(op, 4)
    def reg(x):
        if x == 'xmtrx': return []
        if re.fullmatch(r'fv\d+', x): return [num('fr%d' % (int(x[2:]) + i)) for i in range(4)]
        k = num(x); return [k & ~1, k | 1] if fm and sz and 16 <= k < 32 else [k]
    def mem(x, store):
        m = re.fullmatch(r'@\((\d+),(r\d+)\)', x)
        if m: d['adr'] = (num(m[2]), int(m[1]))
        elif x.startswith('@-'): k = num(x[2:]); d['inc'] = (k, -size); d['adr'] = (k, -size)
        elif x.endswith('+'): k = num(x[1:-1]); d['inc'] = (k, size); d['adr'] = (k, 0)
        else: d['adr'] = (num(x[1:]), 0)
    two = {'xtrct', 'fadd', 'fsub', 'fmul', 'fdiv', 'add', 'addc', 'sub', 'and', 'or', 'xor', 'shld', 'shad', 'fipr'}
    if op == 'pref': mem(a[0], 0)
    elif op == 'movca.l': d['src'] = [0]; mem(a[1], 1); d['movca'] = 1
    elif op == 'ftrv': d['src'] = reg(a[1]); d['dst'] = reg(a[1]); d['lat'] = 7; d['lock'] = 4
    elif op == 'fmac': d['src'] = reg(a[0]) + reg(a[1]) + reg(a[2]); d['dst'] = reg(a[2]); d['lat'] = 3
    elif op in ('fcmp/gt', 'fcmp/eq', 'cmp/eq', 'cmp/gt', 'cmp/hi', 'tst'): d['src'] = [k for x in a if x[0] != '#' for k in reg(x)]; d['dst'] = [48]; d['lat'] = 2 if op[0] == 'f' else 1
    elif len(a) == 1:
        d['dst'] = reg(a[0]); d['src'] = [] if op in ('fldi0', 'fldi1', 'movt') else reg(a[0])
        if op in ('fabs', 'fneg', 'fldi0', 'fldi1'): d['lat'] = 0
        if op in ('fsrra',): d['lat'] = 3
        if op == 'movt': d['src'] = [48]
        if op in ('shll', 'shlr', 'rotr', 'rotl', 'rotcl', 'rotcr', 'dt'): d['dst'].append(48)
        if op in ('rotcl', 'rotcr'): d['src'].append(48)
    else:
        x, y = a
        if x[0] == '@': mem(x, 0); d['dst'] = reg(y); d['lat'] = 2
        elif y[0] == '@': mem(y, 1); d['src'] = reg(x); d['st'] = int(UN[op] == LS and x.startswith('fr')); d['store'] = 1
        elif x[0] == '#': d['dst'] = reg(y); d['src'] = reg(y) if op == 'add' else []; d['imm'] = int(x[1:], 0)
        else:
            d['src'] = reg(x) + (reg(y) if op in two else []); d['dst'] = reg(y)
            if op == 'fipr': d['dst'] = [reg(y)[3]]
            if op == 'addc': d['src'].append(48); d['dst'].append(48)
            d['lat'] = {'fdiv': 12, 'fipr': 4, 'sts': 3}.get(op, 0 if fm or op in ('mov', 'flds', 'fsts') else 3 if UN[op] == FE else 1)
            if op == 'fdiv': d['lock'] = 10
    return d
UN['mov'] = MT
def main():
    f = open(sys.argv[1]).read().split('\n'); secs = float(sys.argv[2]) if len(sys.argv) > 2 else 20; seed = sys.argv[3] if len(sys.argv) > 3 else '1'
    sz = 0; free = [48 + 5]; ptr = {}; last = []; I = []
    for l in f:
        s = l.split('!')[0].strip()
        if not s: continue
        if s[0] == '.':
            k = s.split()
            if k[0] == '.sz': sz = int(k[1])
            elif k[0] == '.free': free += map(num, k[1:])
            elif k[0] == '.ptr': ptr[num(k[1])] = int(k[2])
            elif k[0] == '.last': last += map(num, k[1:])
            continue
        d = parse(l, sz); d['dst'] += [int(x) for x in re.findall(r'!W(\d+)', l)]; d['src'] += [int(x) for x in re.findall(r'!R(\d+)', l)]; I.append(d)
    for d in I: d['last'] |= bool(d.get('store') or d.get('movca')) and d['adr'][0] in last
    o = ['%d %s %d' % (len(I), seed, int(secs * 1000)), ' '.join(str(ptr.get(k, 0) if k in ptr else -9999) for k in range(16)), ' '.join('1' if k in free else '0' for k in range(54))]
    for d in I:
        for k in {x[0] for x in (d['inc'], d['adr']) if x}:            # an address that is no pointer: a value like any other
            if k in ptr: continue
            d['src'] = d['src'] + [k]
            if d['inc'] and d['inc'][0] == k: d['dst'] = d['dst'] + [k]
        inc = d['inc'] or (-1, 0); adr = d['adr'] or (-1, 0)
        if 'imm' in d and d['dst'][0] in ptr: inc = (d['dst'][0], d['imm']); d['src'] = []; d['dst'] = []; add = 1
        else: add = 0
        o.append(' '.join(map(str, [d['unit'], d['lat'], d['lock'], d['st'], int(d['last']), inc[0], inc[1], adr[0], adr[1], add, len(d['src'])] + d['src'] + [len(d['dst'])] + d['dst'])))
    with tempfile.TemporaryDirectory() as T:
        subprocess.run(['g++', '-O3', '-march=native', '-o', T + '/l', os.path.join(HERE, 'looporder.cpp')], check=True)
        R = []
        for k in range(int(os.environ.get('SEEDS', 4))):
            o[0] = '%d %d %d' % (len(I), int(seed) + k, int(secs * 1000)); p = subprocess.Popen([T + '/l'], stdin=subprocess.PIPE, stdout=subprocess.PIPE, text=True)
            p.stdin.write('\n'.join(o) + '\n'); p.stdin.close(); R.append(p)
        R = [(p.stdout.read(), p.wait()) for p in R]
    if any(c for _, c in R): sys.exit(R[0][0])
    r = min((t for t, _ in R), key=lambda t: float(re.search(r'([\d.]+) cycles', t)[1])); print('! ' + ' '.join(re.search(r'([\d.]+) cycles', t)[1] for t, _ in R))
    out = r.split('\n'); print('! ' + out[0]); body = [tuple(map(int, x.split())) for x in out[1:] if x.strip()]
    n = max(s for _, s in body)
    for k in range(n):
        print('! round %d before the loop' % (k + 1))
        for i, s in body:
            if i >= 0 and s <= k: print('\t' + I[i]['text'])
    print('! loop')
    for i, s in body: print('\t' + ('dt\tCOUNT' if i == -1 else 'bf/s\t1b' if i == -2 else I[i]['text']) + '\t! %d' % s)
main()
