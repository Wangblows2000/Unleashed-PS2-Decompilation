#!/usr/bin/env python3
"""All-paths audit of the value rules in tools/mips2c.py and tools/argmask.py (docs/ABI_AUDIT.md): every SLUS function is
disassembled, its control flow (delay slots, branch-likely, jump tables: mips2c.x_cfg) walked completely, and the answer
compared with the rule the translation uses.
usage: flow_audit.py SLUS_218.46 BUILD_GAME_DIR OUT   (BUILD_GAME_DIR: build/game of a finished build: argmask_eff.txt,
maydef.txt, units.list, funcaddrs.txt; ~/src/venv/bin/python).  One line a finding: CLASS function t|- index what; `t`: linked as a translation.
 L  a caller-saved register, HI/LO, condition flag or accumulator that the callee may write, read after the call before it is
    written (the translation has the caller's old value there, the original the callee's leftover)
 B  a call taken as float (f0) whose v0 is read as well
 H  a register that is no argument read at the function's entry (a hidden input; the translation starts it at 0)
 R  an argument register read at entry (own code) outside the function's argmask row
 F  f0 of a call reaches the return on some path of an f32 function, not taken by f0_pass_after
 W  a 64-bit argument (upper half used on some path) that the row does not have as wide;  w: the row has it, no path found
 V  a call's v0 used as 64 bits on some path, callee not a 64-bit return;  I: the same at a call through a pointer
 S  the address of the incoming stack arguments taken (mips2c copies them only for direct sp accesses)"""
import builtins, collections, functools, os, re, sys
ELF, BG, OUT = sys.argv[1:4]
for k, f in (('MASKS', 'argmask_eff.txt'), ('MAYDEF', 'maydef.txt')): os.environ['MIPS2C_' + k] = os.path.join(BG, f)
os.environ['MIPS2C_ARGSP'] = 'sel'
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
_open = builtins.open
builtins.open = lambda f, *a, **k: _open(ELF if str(f).endswith('orig/SLUS_218.46') else f, *a, **k)
import bin2asm as B, mips2c as M
M.load_tables(); M._SLUS[0] = _open(ELF, 'rb').read()   # (a worktree without orig/: the jump tables)
ARGI = M.ARGR[:8]; ARGF = M.ARGR[8:]
LEFT = ['v0', 'v1', 'at'] + ARGI + ['t4', 't5', 't6', 't7', 't8', 't9'] + [f'f{n}' for n in range(20)] + ['hi', 'lo', 'hi1', 'lo1', 'fcc', 'acc']
KEPT = ['s0', 's1', 's2', 's3', 's4', 's5', 's6', 's7', 'fp'] + [f'f{n}' for n in range(20, 32)]
ALL = LEFT + KEPT; BIT = {r: 1 << k for k, r in enumerate(ALL)}
CALLER = sum(BIT[r] for r in LEFT); ARGB = sum(BIT[r] for r in M.ARGR); KEPTB = sum(BIT[r] for r in KEPT)
def rn(o): r = o.strip().lstrip('$'); return 'fp' if r == 's8' else r
def regs(o):
    m = re.fullmatch(r'.*\((\S+)\)', o.strip()); return BIT.get(rn(m.group(1) if m else o), 0), bool(m)
STORE = {'sb', 'sh', 'sw', 'sd', 'sq', 'swc1', 'sqc2', 'sdl', 'sdr', 'swl', 'swr'}
NOREG = {'zero', 'ra', 'sp', 'gp', 'k0', 'k1'}
def ud(mn, ops):
    """(reads, writes) as bits of ALL"""
    b = BIT
    if mn in ('nop', 'sync', 'pref', 'cache', 'di', 'ei', 'break', 'eret', 'vnop', 'vcallms', 'vcallmsr') or not ops and mn != 'syscall': return 0, 0
    if mn == 'syscall': return b['a0'] | b['a1'] | b['a2'] | b['a3'] | b['v1'], b['v0'] | b['v1']
    if mn == 'c1':
        i = M.num(ops[0]); return b.get(f'f{i >> 16 & 31}', 0), b.get(f'f{i >> 6 & 31}', 0)
    R = [regs(o) for o in ops]; allr = 0
    for r, _ in R: allr |= r
    h = b['hi'] | b['lo']; h1 = b['hi1'] | b['lo1']
    if mn in STORE or mn in ('mtsab', 'mtsah', 'mtsa', 'ctc1', 'mtc0', 'lqc2') or mn.startswith(('ctc2', 'qmtc2')): return allr, 0
    if mn in ('mtc1', 'dmtc1'): return R[0][0], R[1][0]
    if mn.startswith('c.'): return allr, b['fcc']
    if mn.endswith('a.s'): return allr | (b['acc'] if mn.startswith(('madd', 'msub')) else 0), b['acc']
    if mn in ('bc1t', 'bc1f', 'bc1tl', 'bc1fl'): return b['fcc'], 0
    if mn in M.BRANCH: return (R[-1][0] if mn in ('jalr', 'jr') else 0 if mn in ('j', 'jal', 'b') else allr), 0
    if mn.startswith('v'): return 0, 0
    first = not R[0][1] and (R[0][0] or rn(ops[0]) in NOREG); rd = R[0][0] if first else 0; src = 0
    for r, _ in (R[1:] if first else R): src |= r
    if mn in ('madd.s', 'msub.s'): return src | b['acc'], rd
    if mn in ('mult', 'multu', 'div', 'divu', 'mult1', 'multu1', 'div1', 'divu1', 'madd', 'maddu', 'madd1', 'maddu1'):
        k = h1 if mn.endswith('1') else h; three = len(ops) == 3
        return (src if three else allr) | (k if mn.startswith('madd') else 0), k | (rd if three and not mn.startswith('div') else 0)
    if mn in ('mfhi', 'mflo', 'mfhi1', 'mflo1'): return b[mn[2:]], rd
    if mn in ('mthi', 'mtlo', 'mthi1', 'mtlo1'): return allr, b[mn[2:]]
    if mn.startswith(('pmfhl', 'pmfhi', 'pmflo')): return h | h1, rd
    if mn.startswith(('pmthl', 'pmthi', 'pmtlo')): return allr, h | h1
    if mn.startswith(('pmult', 'pdiv', 'phmadh', 'phmsbh')): return src if len(ops) == 3 else allr, h | h1 | (rd if len(ops) == 3 else 0)
    if mn.startswith(('pmadd', 'pmsub')): return src | h | h1, h | h1 | rd
    if mn in ('lwl', 'lwr', 'ldl', 'ldr', 'movz', 'movn'): return src | rd, rd
    return src, rd
def live_in(n, succ, gen, kill):
    P = [[] for _ in range(n)]
    for i in range(n):
        for s in succ[i]: P[s].append(i)
    st = [0] * n; work = list(range(n)); inw = [True] * n
    while work:
        i = work.pop(); inw[i] = False; x = 0
        for s in succ[i]: x |= st[s]
        v = gen[i] | x & ~kill[i]
        if v != st[i]:
            st[i] = v
            for q in P[i]:
                if not inw[q]: inw[q] = True; work.append(q)
    return st
units = set()
for l in _open(os.path.join(BG, 'units.list')):
    p = l.rstrip('\n').split('\t')
    if os.path.exists(os.path.join(BG, 'mips2c', os.path.basename(p[0]))) or '/bin2asm/asm/' in p[0]: units.update(int(x, 16) for x in re.findall(r'\b[0-9A-F]{8}\b', p[2]))
def cfg(a):
    body = M.parse(B.asm_text(a))[0][1]; jt = None
    if any(b[0] == 'ins' and b[1] == 'jr' and b[2] and b[2][0] != 'ra' for b in body):
        x = a; nb = []; have = {b[1] for b in body if b[0] == 'label'}; ao = {}
        for b in body:
            if b[0] in ('ins', 'word'):
                if f'L{x:08X}' not in have: nb.append(('label', f'A{x:08X}', []))
                ao[len(nb)] = x; x += 4
            nb.append(b)
        body = nb; jt = M.jt_target_labels(body, ao)
    nb = []
    for k, mn, ops in body:
        if k == 'word': d, o, _ = M.decode_word(mn); nb.append(('ins', d, o))
        else: nb.append((k, mn, ops))
    return nb, jt
MOVE = {'daddu', 'or', 'dadd', 'move'}; LOADS = {'ld', 'lw', 'lwu', 'lq', 'lwc1', 'lh', 'lb', 'lhu', 'lbu', 'ldl', 'ldr'}
out = []; FN = {}; WO = {}; bad = collections.Counter()
def one(a):
    nm = f'func_{a:08X}'; t = 't' if a in units else '-'
    body, jt = cfg(a); n = len(body); succ, ds = M.x_cfg(body, jt); lab = {b[1] for b in body if b[0] == 'label'}
    ins = [b if b[0] == 'ins' else ('ins', 'nop', []) for b in body]
    gen = [0] * n; kill = [0] * n; own = [0] * n; call = {}; tail = {}
    for i, (_, mn, o) in enumerate(ins):
        gen[i], kill[i] = ud(mn, o); own[i] = gen[i]
        if mn in STORE and o[1].endswith('(sp)') and gen[i] & KEPTB: own[i] = 0
    for i in range(n - 1):   # an adjacent ldl / ldr (lwl / lwr) pair is a full load: the first does not read the register
        (_, m1, o1), (_, m2, o2) = ins[i], ins[i + 1]
        if (m1, m2) in (('ldl', 'ldr'), ('ldr', 'ldl'), ('lwl', 'lwr'), ('lwr', 'lwl')) and o1[0] == o2[0]: gen[i] &= ~(kill[i] & BIT[o1[0]] if o1[0] in BIT else 0); own[i] &= gen[i]
    for d, i in ds.items():
        mn, o = ins[i][1], ins[i][2]
        if mn in ('jal', 'jalr'): call[d] = i; kill[d] |= CALLER   # the slot reads first, then the callee writes
        elif mn == 'j' and o[0] not in lab: tail[d] = i
    WO[nm] = (functools.reduce(int.__or__, (ud(mn, o)[1] for _, mn, o in ins), 0), {ins[i][2][0] if ins[i][1] == 'jal' else 'ptr' for i in call.values()}
              | {ins[i][2][0] for i in tail.values()} | ({'ptr'} if any(m == 'jr' and o[0] != 'ra' and jt is None for _, m, o in ins) else set()))
    live = live_in(n, succ, own, kill); fret = nm in M.FRET
    for d, i in call.items():
        if d + 1 >= n: continue
        lv = live[d + 1]; g = 'ptr' if ins[i][1] == 'jalr' else ins[i][2][0]; isf = M.f0_read_after(body, i)
        if isf and lv & BIT['v0']: out.append(('B', nm, t, i, g))
        x = lv & CALLER & ~BIT['v0'] & ~(BIT['f0'] if isf else 0)
        if x: out.append(('L', nm, t, i, g + ' ' + ','.join(r for r in ALL if x & BIT[r])))
        if fret and not isf and not M.f0_pass_after(body, i):
            seen = set(); st = [d + 1]; hit = False
            while st and not hit:
                q = st.pop()
                if q in seen or q >= n: continue
                seen.add(q)
                if kill[q] & BIT['f0']: continue
                if not succ[q] and q in ds and ins[ds[q]][1] == 'jr': hit = True
                st += succ[q]
            if hit: out.append(('F', nm, t, i, f'{g} {"fret" if g in M.FRET else "-"}'))
    e = live[0]; x = e & ~ARGB
    if x: out.append(('H', nm, t, 0, ','.join(r for r in ALL if x & BIT[r])))
    if nm in M.MASKS:
        ni, nf, _ = M.MASKS[nm]; x = e & ARGB & ~sum(BIT[r] for r in ARGI[:ni] + ARGF[:nf])
        if x: out.append(('R', nm, t, 0, ','.join(r for r in M.ARGR if x & BIT[r])))
    # 64-bit values: register -> bits of origins (argument k: bit k; the c-th call's v0: bit 8 + c), forward, may
    cl = sorted(call.items()); cn = {d: 8 + k for k, (d, _) in enumerate(cl)}
    fsz = max([-M.num(o[2]) for _, mn, o in ins if mn in ('addiu', 'daddiu') and o[:2] == ['sp', 'sp'] and M.num(o[2]) < 0] + [0])
    back = {o[1] for _, mn, o in ins if mn in LOADS and len(o) == 2 and o[1].endswith('(sp)')}
    ta = [M.num(o[2]) for _, mn, o in ins if mn in ('addiu', 'daddiu') and len(o) == 3 and o[1] == 'sp' and o[0] != 'sp']
    if any(x >= fsz for x in ta): out.append(('S', nm, t, 0, f'frame 0x{fsz:x}, taken ' + ','.join(hex(x) for x in sorted(set(ta)) if x >= fsz)))
    if any(mn in MOVE and 'sp' in o[1:] for _, mn, o in ins): ta.append(0)
    def step(i, st, c=True):
        _, mn, o = ins[i]; w = kill[i] & ~(CALLER if i in call else 0) or ud(mn, o)[1]
        if w and o and mn not in STORE:
            s = (o[1] if o[2] == 'zero' else o[2]) if mn in MOVE and len(o) == 3 and 'zero' in o[1:] else o[1] if mn == 'move' else None
            v = st.get(s, 0) if s else 0; r = o[0]
            if v: st = dict(st); st[r] = v
            elif r in st: st = dict(st); st.pop(r)
        if c and i in cn: st = {r: v for r, v in st.items() if r in KEPT}; st['v0'] = 1 << cn[i]
        return st
    S = [None] * n; S[0] = {r: 1 << k for k, r in enumerate(ARGI)}; work = [0]
    while work:
        i = work.pop(); q = step(i, S[i])
        for s in succ[i]:
            if S[s] is None: S[s] = dict(q); work.append(s); continue
            ch = False
            for r, v in q.items():
                if v & ~S[s].get(r, 0): S[s][r] = S[s].get(r, 0) | v; ch = True
            if ch: work.append(s)
    wd = vr = 0; fw = []
    for i, (_, mn, o) in enumerate(ins):
        st = S[i]
        if not st: continue
        if mn in ('sd', 'sdl', 'sdr', 'sq') and st.get(o[0]):
            k = M.num(o[1].split('(')[0]) if o[1].endswith('(sp)') else None
            if k is None or o[1] in back or ta and k >= min(ta): wd |= st[o[0]]
        elif mn in ('dsrl32', 'dsra32', 'dsrl', 'dsra', 'dsrlv', 'dsrav') and len(o) > 1: wd |= st.get(o[1], 0)
        elif mn == 'jr' and o[0] == 'ra':
            for q in succ[i]:
                if S[q] is not None: vr |= step(q, S[q]).get('v0', 0)
    for d, i in list(call.items()) + list(tail.items()):
        if S[d] is not None and ins[i][1] != 'jalr':
            st = step(d, S[d], False); fw.append((ins[i][2][0], {r: st[r] for r in ARGI if st.get(r)}))
    va = [k for k in range(8) if wd >> k & 1]; spill = len(va) >= 3 and va == list(range(va[0], 8))   # varargs prologue
    if spill: wd &= ~255
    FN[a] = (nm, t, wd, fw, {8 + k: (ins[i][2][0] if ins[i][1] == 'jal' else None, i) for k, (d, i) in enumerate(cl)}, vr, spill)
starts = sorted({int(l, 16) for l in _open(os.path.join(BG, 'funcaddrs.txt')) if l.strip()})
starts = [a for a in starts if 0xD0000 <= a < 0x6FF1E4]
for a in starts:
    try: one(a)
    except BaseException as e:
        if isinstance(e, KeyboardInterrupt): raise
        bad[f'{type(e).__name__}: {str(e)[:60]}'] += 1
name = lambda g: M.NAME2F.get(g, g)
TW = {f: w for f, (w, _) in WO.items()}; ch = True      # registers a function writes, its calls included ('ptr', unknown: all)
while ch:
    ch = False
    for f, (w, gs) in WO.items():
        v = TW[f]
        for g in gs: v |= TW.get(name(g), CALLER) if g != 'ptr' else CALLER
        if v != TW[f]: TW[f] = v; ch = True
def lref(x):   # L: only the registers the callee may write
    if x[0] != 'L': return x
    g, r = x[4].split(' '); r = [q for q in r.split(',') if g == 'ptr' or TW.get(name(g), CALLER) & BIT[q]]
    d = [q for q in r if g != 'ptr' and WO.get(name(g), (CALLER,))[0] & BIT[q]]
    return ('L',) + x[1:4] + (f"{g} {','.join(r)} {'itself' if d else 'through calls' if g != 'ptr' else 'ptr'}",) if r else None
out[:] = [y for y in map(lref, out) if y]
VB = {f[0]: f[2] for f in FN.values()}; W = {k: v & 255 for k, v in VB.items()}; ch = True   # wide arguments: own use, then forwarding
while ch:
    ch = False
    for nm, t, wd, fw, cs, vr, sp in FN.values():
        for g, m in fw:
            wg = W.get(name(g), 0) | sum(1 << ARGI.index(r) for r in M.WIDE.get(g, ()))
            for r, v in m.items():
                if wg >> ARGI.index(r) & 1 and v & ~VB[nm]: VB[nm] |= v; W[nm] |= 0 if sp else v & 255; ch = True
WR = {name(g) for g in M.WRET}; ch = True                                   # 64-bit results: used so by a caller, or handed back
while ch:
    ch = False
    for nm, t, wd, fw, cs, vr, _ in FN.values():
        for k, (g, i) in cs.items():
            if g and name(g) not in WR and (VB[nm] >> k & 1 or nm in WR and vr >> k & 1): WR.add(name(g)); ch = True
for a, (nm, t, wd, fw, cs, vr, _) in FN.items():
    row = M.WIDE.get(nm, set()); mine = {r for k, r in enumerate(ARGI) if W[nm] >> k & 1}
    if mine - row: out.append(('W', nm, t, 0, ','.join(sorted(mine - row)) + (' own' if any(wd >> ARGI.index(r) & 1 for r in mine - row) else ' forwarded')))
    if row - mine: out.append(('w', nm, t, 0, ','.join(sorted(row - mine))))
    for k, (g, i) in cs.items():
        if VB[nm] >> k & 1 or nm in M.WRET and vr >> k & 1:
            if g is None: out.append(('I', nm, t, i, 'ptr'))
            elif g not in M.WRET: out.append(('V', nm, t, i, g + (' t' if re.fullmatch(r'func_\w{8}', name(g)) and int(name(g)[5:], 16) in units else ' -')))
with _open(OUT, 'w') as f:
    for x in out: f.write(' '.join(str(y) for y in x) + '\n')
print(len(starts), 'functions, not read', dict(bad), len(units), 'translated')
for k in 'LBHRFWwVIS': print(k, 'all', sum(x[0] == k for x in out), 'translated', sum(x[0] == k and x[2] == 't' for x in out))
