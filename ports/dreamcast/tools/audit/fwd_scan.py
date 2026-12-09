#!/usr/bin/env python3
"""Implicit argument forwarding in natively linked decomp functions (docs/ABI_AUDIT.md section 21).

A decomp C/C++ function can match the original bytes while declaring fewer parameters than the original passes on:
MWCC leaves an incoming argument register untouched and the callee reads it (`void func_00108500() { D_00870A30(); }`
forwards a0 to operator new). Natively compiled, GCC passes such a register only by not touching it, and translated
callers pass only the declared prefix (gamelink native-prototype narrowing). This scan finds every such site.

For each function linked from decomp C/C++ (build/game/units.list; not asm / bin2asm), a forward must-analysis over the
ORIGINAL code (SLUS_218.46, delay slots, likely branches, jump tables) gives the argument registers (a0-t3, f12-f19)
that still hold the function's entry value at each call. A call forwards register r implicitly when r holds the entry
value, the callee reads r, and r is outside the native declared prototype (gamelink.native_proto).
Callee reads: jal / j -> its argmask_eff row (none: SDK / unknown, counted); MW virtual call `lw Y,k(this);
lw R,8+4N(Y); jalr|jr R` -> union of the argmask rows of slot N over every vtable (mw_vtables.csv + data scan);
other jalr / computed jr -> every register (unknown target); a call returns with a0-t3 / f12-f19 undefined.
Kinds: tail-computed (`jr R`), computed (`jalr R`), direct (`jal`, tail `j`).
Non-tail computed calls with verdict DATA (a jal caller sets a forwarded register) are the force_bin.txt rows of
section 21 (`--force-bin` prints them); tail-computed forwarders are gamelink's ind_forwarder rule.
Direct calls: argmask_eff rows are conservative (8 8 for most translated callees), so a direct site counts only where
the callee's EXACT original reads (build-abi/argmask_exact.txt, tools/audit/argmask_exact.py) include a forwarded
register (`reads=` column). Exact-confirmed direct / direct-tail sites with verdict DATA or indirect (vtable / pointer
callers: their arguments cannot be read statically) are force_bin rows too (`fwd-direct:`).
Section 25 (`fwd-this:` rows): MW vcalls on `this` (vtable from 0(entry a0) or an s-register copy of it) reach slot N of
the vtables holding the function; entry registers past a0 still held and read by one target's exact original are
forwarded; a row unless every decomp member call passes that many integer arguments (0x201E30 -> 0x1EFD40: b22
vector::at abort). Units linked under another symbol (SYMBOL: / C++-named) are analysed through their single extern "C"
definition (--no-named: skip them).
Section 27 (`fwd-def:` rows): argument registers the original writes after its last call and passes by leaving them,
dropped by the decomp's matching calls (counted as GCC passes them after mwabi):
InvokeTargetByIdWithFileLine 0x10BBF0 `o->v1()` for `o->v1(p)` (b23-b24 stage-load fault, tea 0x74E02F86).
Every decomp call to the target must be short, with at least as many decomp calls as original ones; candidates verified
as temporaries are listed in tools/audit/fwd_def_fp.txt.
usage: ~/src/venv/bin/python tools/audit/fwd_scan.py [OUT.txt] [--force-bin] [--no-named]   (from ports/dreamcast; reads build/game only)"""
import os, sys, re, struct, bisect, collections
PORT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
os.chdir(PORT); sys.path.insert(0, os.path.join(PORT, 'tools'))
import argmask as A, bin2asm as B
import gamelink as G
ARGS = [x for x in sys.argv[1:] if not x.startswith('--')]
OUT = ARGS[0] if ARGS else os.path.join('build-abi', 'fwd', 'fwd_scan.txt')
ARGI, ARGF = A.ARGI, A.ARGF
FULL = (1 << 16) - 1
def bit_prefix(ni, nf): return ((1 << ni) - 1) | (((1 << nf) - 1) << 8)
def regs(m): return [r for r, b in A.BIT.items() if m & b]
TEXT_END, DATA_END = A.TEXT_END, A.DATA_END
w = lambda a: struct.unpack_from('<I', B.ELF, B.FOFF + a - B.BASE)[0]

rows = {}
for l in open(os.path.join('build', 'game', 'argmask_eff.txt')):
    p = l.split()
    if len(p) >= 3 and p[0].startswith('func_'): rows[int(p[0][5:], 16)] = bit_prefix(int(p[1]), int(p[2]))
EXACT = {}
for l in open(os.path.join('build-abi', 'argmask_exact.txt')):   # tools/audit/argmask_exact.py
    p = l.split()
    if len(p) >= 3 and p[0].startswith('func_'): EXACT[int(p[0][5:], 16)] = bit_prefix(int(p[1]), int(p[2]))
def exact(tgt): return EXACT.get(int(tgt[5:], 16), FULL) if tgt.startswith('func_') else FULL
fa = sorted(int(l.split()[0][5:], 16) if l.startswith('func_') else int(l.split()[0], 16)
            for l in open(os.path.join('build', 'game', 'funcaddrs.txt')) if l.strip())
fset = set(fa)
# vtable slot unions (argmask.py's primary + secondary vtable scan, main data)
starts = set()
for l in open(os.path.join('src', 'game', 'mw_vtables.csv')):
    m = re.search(r',(0x[0-9A-Fa-f]+)', l)
    if m: starts.add(int(m.group(1), 16))
for a in range(TEXT_END & ~3, DATA_END - 8, 4):
    if (w(a + 4) == 0 or (w(a + 4) >= 0xFFFF0000 and not w(a + 4) & 3 and TEXT_END <= w(a) < DATA_END)) and w(a + 8) in fset:
        starts.add(a)
slot = collections.defaultdict(int)
slot_t = collections.defaultdict(set)   # slot -> every target (section 27)
vt_of = collections.defaultdict(set)   # function -> vtables (start addresses) holding it: targets of a vcall on `this`
for v in starts:
    k = 0
    while v + 8 + 4 * k < DATA_END and w(v + 8 + 4 * k) in fset:
        slot[k] |= rows.get(w(v + 8 + 4 * k), FULL); vt_of[w(v + 8 + 4 * k)].add(v); slot_t[k].add(w(v + 8 + 4 * k)); k += 1

units = {}
for l in open(os.path.join('build', 'game', 'units.list')):
    p = l.rstrip('\n').split('\t')
    if len(p) >= 3 and p[2] != '-': units.setdefault(int(p[2], 16), p[0])
def native(path):
    if '/bin2asm/' in path or '/asm/' in path or not path.endswith(('.c', '.cpp')): return False
    try: return not re.search(r'^extern "C" asm ', open(path, errors='replace').read(), re.M)
    except OSError: return False

DEFMODE = [False]
this_sites = []   # (function, site, vslotN, entry registers past a0 still held): MW vcalls on `this` (section 25)
def proto_named(path, a):
    """(ni, nf) of a unit linked under another symbol (SYMBOL: Class_vfuncN, C++-named units): the instance block's
    single extern "C" definition. None when it is not one scalar extern "C" definition."""
    try: t = open(path, errors='replace').read()
    except OSError: return None
    m = re.search(r'SLUS_218\.46 0x%08X\b' % a, t)
    if m:
        nx = re.search(r'/\* SLUS_218\.46 0x[0-9A-F]{8}', t[m.end():]); t = t[m.end(): m.end() + nx.start() if nx else len(t)]
    t = re.sub(r'/\*.*?\*/|//[^\n]*', ' ', t, flags=re.S)
    ms = list(re.finditer(r'extern\s+"C"\s+([\w\s\*&]+?)\b(\w+)\s*\(([^()]*)\)\s*\{', t))
    if len(ms) != 1: return None
    return G.scalar_proto(ms[0].group(1), ms[0].group(3))
def member_call_args(path, a):
    """Integer argument registers the decomp source's member calls pass (this + arguments), when all member calls
    (`->f(` / `.f(`) of the function body pass the same number; None when unknown."""
    try: t = open(path, errors='replace').read()
    except OSError: return None
    m = re.search(r'SLUS_218\.46 0x%08X\b' % a, t)
    if m:
        nx = re.search(r'/\* SLUS_218\.46 0x[0-9A-F]{8}', t[m.end():]); t = t[m.end(): m.end() + nx.start() if nx else len(t)]
    t = re.sub(r'/\*.*?\*/|//[^\n]*', ' ', t, flags=re.S)
    ms = [x for x in re.finditer(r'extern\s+"C"\s+[\w\s\*&]+?\b(\w+)\s*\(([^()]*)\)\s*\{', t)]
    ms = [x for x in ms if x.group(1) == 'func_%08X' % a] or (ms if len(ms) == 1 else [])
    if not ms: return None
    i = j = ms[0].end(); d = 1
    while j < len(t) and d: d += {'{': 1, '}': -1}.get(t[j], 0); j += 1
    b = t[i:j]; n = set()
    for c in re.finditer(r'(?:->|\.)\s*~?\w+\s*\(', b):
        k = c.end(); d = 1; commas = 0; body = False
        while k < len(b) and d:
            ch = b[k]
            if ch in '([{': d += 1
            elif ch in ')]}': d -= 1
            elif ch == ',' and d == 1: commas += 1
            if d and not ch.isspace(): body = True
            k += 1
        n.add(1 + (commas + 1 if body else 0))
    return n.pop() if len(n) == 1 else None
def analyse(a, end, declared):
    n = (end - a) // 4
    dec = [A.decode(a + 4 * i) for i in range(n)]
    st = [None] * (n + 1); st[0] = 0 if DEFMODE[0] else FULL; work = [0]; sites = []
    def flow(i, s):
        if 0 <= i < n and (st[i] is None or st[i] & s != st[i]):
            st[i] = s if st[i] is None else st[i] & s; work.append(i)
    def defs(i, s):   # entry pass: registers still holding their entry value; DEFMODE (section 27): registers written since
        u = A.use_def(dec[i][0], dec[i][1])[1]   # the last call (a call leaves a0-t3 / f12-f19 undefined)
        return (s | u) & FULL if DEFMODE[0] else s & ~u
    def defn(i, r, lim=16):
        for k in range(i - 1, max(-1, i - lim), -1):
            mn, ops, t = dec[k]
            if t is not None or mn in ('jr', 'jalr'): return None
            if ops and A.toks(ops[0])[0] == [r] and mn not in A.STORE and mn not in A.COND: return k
        return None
    def vslot(i, r):
        k = defn(i, r)
        if k is None or dec[k][0] != 'lw': return None
        m = re.fullmatch(r'(-?(?:0x[0-9A-Fa-f]+|\d+))\((\w+)\)', dec[k][1][1])
        if not m or A.M.num(m.group(1)) < 8 or (A.M.num(m.group(1)) - 8) % 4: return None
        k2 = defn(k, m.group(2))
        return (A.M.num(m.group(1)) - 8) // 4 if k2 is not None and dec[k2][0] == 'lw' else None
    def on_this(i, r):   # vcall whose object is the function's own entry a0 (`this`): lw Y,K(a0) with a0 unchanged;
        k = defn(i, r)    # -> the vptr offset K (MW puts the vptr after the first virtual class's data members), else None
        if k is None: return None
        m = re.fullmatch(r'(-?(?:0x[0-9A-Fa-f]+|\d+))\((\w+)\)', dec[k][1][1]) if dec[k][0] == 'lw' else None
        k2 = defn(k, m.group(2)) if m else None
        if k2 is None or dec[k2][0] != 'lw': return None
        m2 = re.fullmatch(r'(-?(?:0x[0-9A-Fa-f]+|\d+))\((\w+)\)', dec[k2][1][1])
        if not m2 or A.M.num(m2.group(1)) < 0 or A.M.num(m2.group(1)) & 3: return None
        o = m2.group(2)
        if o == 'a0': ok = bool(st[k2] is not None and st[k2] & A.BIT['a0'])
        else: ok = o in this_regs()
        return A.M.num(m2.group(1)) if ok else None
    tr = []
    def this_regs():   # s0-s8 whose every definition (prologue / epilogue stack loads aside) copies the entry a0
        if not tr:
            ok = {f's{k}' for k in range(9)}; seen = set()
            for k in range(n):
                mn, ops, _ = dec[k]
                if not ops or A.toks(ops[0])[0][:1] != [ops[0]] or ops[0] not in ok or mn in A.STORE or mn in A.COND: continue
                if mn in ('lq', 'ld', 'lw') and ops[1].endswith('(sp)'): continue
                if mn in ('daddu', 'addu', 'or') and len(ops) == 3 and sorted(ops[1:]) == ['a0', 'zero'] and st[k] is not None and st[k] & A.BIT['a0']:
                    seen.add(ops[0]); continue
                ok.discard(ops[0])
            tr.append(ok & seen)
        return tr[0]
    def jtable(i, r):
        k = defn(i, r)
        if k is None or dec[k][0] != 'lw': return None
        hi = lo = bound = None
        for j in range(k - 1, max(-1, k - 14), -1):
            mn, ops, t = dec[j]
            if mn == 'lui' and hi is None: hi = A.M.num(ops[1]) & 0xFFFF
            elif mn == 'addiu' and lo is None and len(ops) == 3 and ops[0] == ops[1]: lo = A.M.num(ops[2])
            elif mn == 'sltiu' and bound is None: bound = A.M.num(ops[2])
        if hi is None or lo is None or not bound or bound > 4096: return None
        tb = ((hi << 16) + lo) & 0xFFFFFFFF
        if not TEXT_END <= tb < DATA_END: return None
        return [w(tb + 4 * e) for e in range(bound)]
    final = [False]   # sites are recorded only in the pass over the converged states
    def site(i, s, kind, need, tgt, this=None):
        f = s & ~declared if DEFMODE[0] else s & need & ~declared
        if f and final[0]: sites.append((a + 4 * i, kind, tgt, f))
        if DEFMODE[0]: return
        if this is not None and final[0] and s & ~1: this_sites.append((a, a + 4 * i, tgt, s & ~1, this))   # entry registers past a0 held
    def step(i):
        s = st[i]; mn, ops, t = dec[i]
        likely = mn.endswith('l') and mn in A.COND
        if mn in ('jal', 'jalr', 'j') or (mn == 'jr' and ops and A.toks(ops[0])[0][0] != 'ra') or (t is not None):
            sd = defs(i + 1, defs(i, s)) if i + 1 < n else defs(i, s)   # state after the delay slot
            if mn == 'jal':
                site(i, sd, 'direct', rows.get(t, 0), f'func_{t:08X}'); flow(i + 2, sd & ~FULL)
            elif mn == 'jalr':
                r = A.toks(ops[-1])[0][0]; sl = vslot(i, r)
                site(i, sd, 'computed', slot.get(sl, FULL) if sl is not None else FULL, f'vslot{sl}' if sl is not None else 'callback',
                     on_this(i, r) if sl is not None else None)
                flow(i + 2, sd & ~FULL)
            elif mn == 'jr':
                r = A.toks(ops[0])[0][0]; tb = jtable(i, r)
                if tb is not None:
                    for x in tb:
                        if a <= x < end: flow((x - a) // 4, sd)
                else:
                    sl = vslot(i, r)
                    site(i, sd, 'tail-computed', slot.get(sl, FULL) if sl is not None else FULL, f'vslot{sl}' if sl is not None else 'callback',
                         on_this(i, r) if sl is not None else None)
            elif mn == 'j' or mn == 'b':
                if a <= t < end: flow((t - a) // 4, sd)
                else: site(i, sd, 'direct-tail', rows.get(t, 0), f'func_{t:08X}')
            else:   # conditional branch
                if a <= t < end: flow((t - a) // 4, sd)
                flow(i + 2, defs(i, s) if likely else sd)
        else:
            flow(i + 1, defs(i, s))
    while work: step(work.pop())
    final[0] = True
    for i in range(n):
        if st[i] is not None: step(i)
    return sites

res = []; def_sites = []; skipped = collections.Counter(); nfun = 0; named = 0
NAMED = '--no-named' not in sys.argv   # units linked under another symbol (SYMBOL: / C++-named one-function units): section 25
for a, path in sorted(units.items()):
    if not (B.BASE <= a < TEXT_END) or not native(path): continue
    k = bisect.bisect_right(fa, a); end = fa[k] if k < len(fa) else a + 4
    pr = G.native_proto(path, a)
    if pr is None and NAMED: pr = proto_named(path, a); named += pr is not None
    if pr is None:
        skipped['no scalar extern "C" prototype'] += 1; continue
    nfun += 1
    for pc, kind, tgt, f in analyse(a, end, bit_prefix(*pr)):
        res.append((a, path.split('/src/')[-1], pr, pc, kind, tgt, f))
    DEFMODE[0] = True
    for pc, kind, tgt, f in analyse(a, end, 0): def_sites.append((a, end, pc, kind, tgt, f))
    DEFMODE[0] = False
# Caller side: a forwarded register carries data only where some caller of the function sets it for the call. For each
# jal F in the main text, the argument registers written in the straight-line code before the call (delay slot included,
# back to a label / branch / call, 24 instructions) and not read again before it are the ones that caller passes (MWCC
# uses a0-t3 as temporaries too: a temporary is read after its definition). F with no jal site (called through
# a pointer or vtable only) is "indirect": its callers cannot be read statically.
targets = {r[0] for r in res}
setby = collections.defaultdict(int); ncall = collections.Counter()
for pc in range(B.BASE, TEXT_END, 4):
    x = w(pc)
    if x >> 26 != 3: continue
    t = (x & 0x3FFFFFF) << 2
    if t not in targets: continue
    ncall[t] += 1; blk = []
    for q in range(pc - 4, max(B.BASE, pc - 100), -4):
        mn, ops, tq = A.decode(q)
        if tq is not None or mn in ('jr', 'jalr', 'jal', 'j') or q in fset: break
        pm = A.decode(q - 4)
        if pm[2] is not None or pm[0] in ('jr', 'jalr', 'jal', 'j'):   # q = delay slot of an earlier transfer
            if pm[0] in A.COND and not pm[0].endswith('l'): blk.append((mn, ops))   # runs on the fall-through path too
            break   # likely branch: taken path only; call: its own argument, undefined after the return; jump: not reached
        blk.append((mn, ops))
    blk = blk[::-1] + [A.decode(pc + 4)[:2]]   # straight-line block in order, the call's delay slot last
    m = 0
    for mn, ops in blk:   # set for the call = written and not read afterwards (a temporary is read before the call)
        u, d = A.use_def(mn, ops)
        m = (m & ~u) | d
    setby[t] |= m
os.makedirs(os.path.dirname(OUT), exist_ok=True)
cls = collections.defaultdict(lambda: collections.defaultdict(set))   # kind -> verdict -> functions
lines = []
for a, p, pr, pc, kind, tgt, f in res:
    v = 'indirect' if not ncall[a] else ('DATA' if f & setby[a] else 'junk')
    cls[kind][v].add(a)
    lines.append(f'func_{a:08X} {p} {pr[0]},{pr[1]} {pc:08X} {kind} {tgt} {",".join(regs(f))} {v}'
                 + (f' {",".join(regs(f & setby[a]))}' if v == 'DATA' else '')
                 + (f' reads={",".join(regs(f & exact(tgt))) or "-"}' if kind.startswith('direct') else ''))
with open(OUT, 'w') as fo:
    fo.write(f'# {nfun} native decomp functions analysed; skipped: {dict(skipped)}\n')
    fo.write('# func source declared(ni,nf) site kind callee forwarded-registers verdict [registers some jal caller sets]\n')
    fo.write('# verdict: DATA = a jal caller sets a forwarded register (real data reaches the callee only by implicit forwarding);\n'
             '#          junk = no jal caller sets them; indirect = no jal caller (pointer / vtable calls only)\n')
    fo.write(''.join(l + '\n' for l in lines))
print(f'fwd_scan: {nfun} native decomp functions (skipped {dict(skipped)}); implicit-forwarding functions by kind '
      '(DATA / junk / indirect): ' + ', '.join(f'{k} {len(cls[k]["DATA"])}/{len(cls[k]["junk"])}/{len(cls[k]["indirect"])}'
                                               for k in ('tail-computed', 'computed', 'direct', 'direct-tail')) + f' -> {OUT}')
# Section 25: an MW vcall on `this` reaches a slot of the function's own vtable(s) (or a derived class's: the vtables
# holding the function). Entry registers past a0 still held at the call and read by the EXACT original of one of
# those slot targets carry the caller's data (MWCC forwards them by not touching them); the decomp source's member
# call passes only `this` + its written arguments, and GCC reuses the rest (CPhysicsUnit_vfunc03 0x201E30:
# `self->unk_v9()`, r5 = the vtable pointer -> SetCollisionFilter 0x1EFD40 stores it as the filter index).
# The vptr need not be at offset 0: MW places it after the data members of the first class that declares a virtual
# (NeParticle::Model, vptr at +0x24). A vcall through `lw Y,K(this)` with K != 0 reaches the function's own vtables only
# where their constructors install them at that offset (`lui/addiu vt; sw vt,K(obj)`), so the targets are restricted to
# those vtables (none known: no row). func_000FFD20 `if (o->f10) o->v4(); else if (o->f18) o->v5();` forwards a1-a3 to
# NeParticle::Model::vfunc05 0xFF6E0 (color*, uv*, n); the decomp's `self->v5()` let GCC pass r6 = 5 (the slot index it
# had loaded for dc_mw_null_slot): DR (stage hot-set build c.elf) faulted reading 0x00000005 in vfunc05.
VPTR_AT = collections.defaultdict(set)   # vtable -> offsets its constructors store it at
_W = [w(x) for x in range(B.BASE, TEXT_END, 4)]
for _i, _x in enumerate(_W):
    if _x >> 26 != 0xF: continue   # lui rt,hi
    _rt = (_x >> 16) & 31
    for _j in range(_i + 1, min(len(_W), _i + 12)):
        _y = _W[_j]
        if _y >> 26 == 9 and (_y >> 21) & 31 == _rt:   # addiu rd,rt,lo
            _v = (((_x & 0xFFFF) << 16) + ((_y & 0xFFFF) ^ 0x8000) - 0x8000) & 0xFFFFFFFF
            if _v in starts:
                for _k in range(_j + 1, min(len(_W), _j + 12)):
                    _z = _W[_k]
                    if _z >> 26 == 0x2B and (_z >> 16) & 31 == (_y >> 16) & 31: VPTR_AT[_v].add(_z & 0xFFFF); break
            break
del _W
fthis = collections.defaultdict(list)
for a, pc, tgt, held, K in this_sites:
    sl = int(tgt[5:]); vts = [v for v in vt_of.get(a, ()) if K == 0 or K in VPTR_AT.get(v, ())]
    tg = sorted({w(v + 8 + 4 * sl) for v in vts if v + 8 + 4 * sl < DATA_END and w(v + 8 + 4 * sl) in fset})
    rd = 0
    for x in tg: rd |= EXACT.get(x, rows.get(x, FULL))
    x = held & rd & 0xFF
    n = member_call_args(units[a], a)
    drop = x & ~((1 << n) - 1) if n is not None else x
    if drop: fthis[a].append((pc, tgt, tg, regs(drop), n, K))
with open(OUT, 'a') as fo:
    fo.write('# section 25 this-vcall forwarders: func site vslot targets dropped-registers native-int-args\n')
    for a in sorted(fthis):
        for pc, tgt, tg, rr, n, K in fthis[a]:
            fo.write(f'this-vcall{"@%X" % K if K else ""} func_{a:08X} {units[a].split("/src/")[-1]} {pc:08X} {tgt} {"/".join("%X" % x for x in tg[:6])} '
                     f'{",".join(rr)} {n if n is not None else "?"}\n')
print(f'fwd_scan: section 25 this-vcall forwarders: {len(fthis)} functions')
# Section 27: an argument register the original WRITES in the function (after its last call: a load, a computed value)
# and passes by leaving it in place, where the decomp call omits that argument. MWCC emits no dead definitions; the
# matched decomp often reuses the register for the next call (`if (p) o->v1(p)` written `o->v1()`): GCC then passes
# whatever it last put there (InvokeTargetByIdWithFileLine 0x10BBF0: r5 = the receiver's vtable 0x84E970 -> message
# dispatch 0x10C1A0 reads the vtable as the message -> TLB miss at 0x74E02F86 = code bytes of slot 0x1CFC10).
# Pairing: the decomp body shows at least as many matching calls as the original makes (calls hidden in inline helpers
# leave the pairing unknown) and EVERY one of them passes fewer integer arguments than the register needs. Callee
# reads: exact original reads (direct) or the union of the exact reads of every vtable's slot N (vcall). Decomp
# argument counts as GCC passes them after mwabi: a non-scalar return adds the hidden pointer, an explicit `p->~T()`
# of a virtual destructor or `delete p` passes this + the MW flag (-1 / 1). The vslot union over-approximates (it reads a1 for some class
# where the receiver's class does not): candidates verified as temporaries by hand are in tools/audit/fwd_def_fp.txt
# (one reason each) and are reported as `def-arg-fp`, not as force_bin rows.
IR8 = ['a0', 'a1', 'a2', 'a3', 't0', 't1', 't2', 't3']
SCALAR_RET = re.compile(r'\*|&|\b(?:void|int|s32|u32|s16|u16|s8|u8|s64|u64|f32|f64|float|double|bool|char|short|long|'
                        r'unsigned|signed|size_t|BOOL|Bool)\b')
def ret_is_struct(rt, tx):
    rt = re.sub(r'"C"|\b(?:virtual|static|inline|extern|const|volatile)\b', '', rt).strip()
    if not rt or SCALAR_RET.search(rt): return False
    nm_ = re.findall(r'\w+', rt)
    if not nm_: return False
    nm_ = nm_[-1]
    return not (re.search(r'\benum\s+%s\b' % nm_, tx) or re.search(r'typedef\s+(?:[\w\s]*\b(?:int|s32|u32|s16|u16|s8|u8|char|'
                r'short|long|float|f32|bool|enum\b[^;]*))\s*\b%s\s*;' % nm_, tx))
def decl_ret(name, tx):
    for m in re.finditer(r'(?:^|[;{}\n])\s*([\w\s\*&:<>,"]*?)\b%s\s*\(' % re.escape(name), tx):
        rt = m.group(1).strip()
        if rt and not re.search(r'\b(?:return|if|while|for|switch)\b|=', rt): return rt
    return None
DEF_FP = {}
_fp = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'fwd_def_fp.txt')
if os.path.exists(_fp):
    for l in open(_fp):
        m = re.match(r'([0-9A-F]{8})\s+(\S.*)', l)
        if m: DEF_FP[int(m.group(1), 16)] = m.group(2)
def unit_block(path, a):
    try: tx = open(path, errors='replace').read()
    except OSError: return ''
    m = re.search(r'SLUS_218\.46 0x%08X\b' % a, tx)
    if m:
        nx = re.search(r'/\* SLUS_218\.46 0x[0-9A-F]{8}', tx[m.end():]); tx = tx[m.end(): m.end() + nx.start() if nx else len(tx)]
    return re.sub(r'/\*.*?\*/|//[^\n]*', ' ', tx, flags=re.S)
def def_body(tx, a):
    ms = list(re.finditer(r'extern\s+"C"\s+[\w\s\*&]+?\b(\w+)\s*\(([^()]*)\)\s*\{', tx))
    ms = [x for x in ms if x.group(1) == 'func_%08X' % a] or (ms if len(ms) == 1 else [])
    if not ms: return None
    i = j = ms[0].end(); d = 1
    while j < len(tx) and d: d += {'{': 1, '}': -1}.get(tx[j], 0); j += 1
    return tx[i:j]
def call_args(b, k):
    d = 1; c = 0; nz = False
    while k < len(b) and d:
        ch = b[k]
        if ch in '([{': d += 1
        elif ch in ')]}': d -= 1
        elif ch == ',' and d == 1: c += 1
        if d and not ch.isspace(): nz = True
        k += 1
    return c + 1 if nz else 0
def defined_names(t_):
    s = {f'func_{t_:08X}'}
    if t_ in units:
        try: s |= set(re.findall(r'extern\s+"C"\s+(?:asm\s+)?[\w\s\*&]*?\b(\w+)\s*\([^()]*\)\s*\{', open(units[t_], errors='replace').read()))
        except OSError: pass
    return s
fdef = collections.defaultdict(list)
for a, end, pc, kind, tgt, f in def_sites:
    if kind not in ('direct', 'direct-tail', 'computed'): continue
    if tgt.startswith('func_'): need = EXACT.get(int(tgt[5:], 16), 0)
    elif tgt.startswith('vslot'):
        need = 0
        for x in slot_t.get(int(tgt[5:]), ()): need |= EXACT.get(x, 0)
    else: continue
    x = f & need & 0xFE
    if not x: continue
    ws = [w(q) for q in range(a, end, 4)]
    tx = unit_block(units[a], a); b = def_body(tx, a)
    if not b: continue
    if tgt.startswith('func_'):
        tt = int(tgt[5:], 16)
        norig = sum(1 for y in ws if y >> 26 in (2, 3) and (y & 0x3FFFFFF) << 2 == tt)
        ar = []
        for nm_ in defined_names(tt):
            rt = decl_ret(nm_, tx); h = 1 if rt and ret_is_struct(rt, tx) else 0
            ar += [call_args(b, m.end()) + h for m in re.finditer(r'\b%s\s*\(' % re.escape(nm_), b)]
    else:
        norig = sum(1 for y in ws if y >> 26 == 0 and y & 0x3F == 9); ar = []
        for m in re.finditer(r'(?:->|\.)\s*(~?)(\w+)\s*\(', b):
            if m.group(1):   # explicit destructor: slot call with the MW flag only when the destructor is virtual (mwabi)
                ar.append(2 if re.search(r'\bvirtual\s+~\s*%s\b' % re.escape(m.group(2)), tx) else 1); continue
            rt = decl_ret(m.group(2), tx); ar.append(call_args(b, m.end()) + 1 + (1 if rt and ret_is_struct(rt, tx) else 0))
        ar += [2 for m in re.finditer(r'\bdelete\b(?!\s*\[)', b)]
    if not ar or len(ar) < norig: continue
    drop = x & ~((1 << max(ar)) - 1)
    if drop: fdef[a].append((pc, tgt, [r for i, r in enumerate(IR8) if drop >> i & 1], max(ar)))
with open(OUT, 'a') as fo:
    fo.write('# section 27 defined-register forwarders: func site callee dropped-registers decomp-call-int-args\n')
    for a in sorted(fdef):
        for pc, tgt, rr, n in fdef[a]:
            fo.write(f'def-arg{"-fp" if a in DEF_FP else ""} func_{a:08X} {units[a].split("/src/")[-1]} {pc:08X} {tgt} '
                     f'{",".join(rr)} {n}\n')
print(f'fwd_scan: section 27 defined-register candidates: {len(fdef)} functions, {sum(1 for a in fdef if a in DEF_FP)} '
      f'verified temporaries (fwd_def_fp.txt), {sum(1 for a in fdef if a not in DEF_FP)} rows; stale fp entries: '
      f'{sorted("%08X" % a for a in DEF_FP if a not in fdef)}')
if '--force-bin' in sys.argv:
    for a in sorted(fthis):
        s = fthis[a][0]
        print(f'{a:08X}  fwd-this: vcall on this{"+0x%X" % s[5] if s[5] else ""} at 0x{s[0]:06X} ({s[1]} -> {",".join("%X" % x for x in s[2][:3])}) forwards '
              f'{",".join(s[3])} (read by the original slot target); the decomp member call passes '
              f'{s[4] if s[4] is not None else "?"} ({units[a].split("/src/")[-1]}): GCC reuses it')
    for a in sorted(fdef):
        if a in fthis or a in DEF_FP: continue
        s = fdef[a][0]
        print(f'{a:08X}  fwd-def: call at 0x{s[0]:06X} ({s[1]}) passes {",".join(s[2])} written by the original (read by the '
              f'callee); the decomp call passes {s[3]} ({units[a].split("/src/")[-1]}): GCC reuses it')
    fb = collections.defaultdict(list)
    for a, p, pr, pc, kind, tgt, f in res:
        if kind == 'computed' and ncall[a] and f & setby[a]: fb[a].append((pc, tgt, regs(f & setby[a])))
    for a in sorted(fb):
        s = fb[a][0]
        print(f'{a:08X}  fwd: computed call at 0x{s[0]:06X} ({s[1]}) forwards {",".join(s[2])} that callers pass, '
              f'beyond the decomp prototype ({units[a].split("/src/")[-1]}): GCC drops it')
    fd = collections.defaultdict(list)
    for a, p, pr, pc, kind, tgt, f in res:
        x = f & exact(tgt)
        if kind.startswith('direct') and x and (not ncall[a] or f & setby[a]):
            fd[a].append((pc, kind, tgt, regs(x), 'callers set ' + ",".join(regs(f & setby[a])) if ncall[a] else 'vtable/pointer callers'))
    for a in sorted(fd):
        s = fd[a][0]
        print(f'{a:08X}  fwd-direct: {"tail " if s[1] == "direct-tail" else ""}call at 0x{s[0]:06X} to {s[2]} forwards '
              f'{",".join(s[3])} (read by the original callee; {s[4]}), beyond the decomp prototype '
              f'({units[a].split("/src/")[-1]}): GCC drops it')
