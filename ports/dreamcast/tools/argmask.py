#!/usr/bin/env python3
"""Argument-register masks for translated MIPS calls (build-time, consumed by tools/mips2c.py).

mips2c's universal call ABI passes 8 int (a0-a3, t0-t3) + 8 float (f12-f19) arguments on every call. On SH-4 that
costs 4 stack stores + 8 float moves per call and keeps every argument value alive across calls (measured: ~37% of
translated code). This pass computes which argument registers are live at each function entry of the ORIGINAL
binary (SLUS_218.46), so decomp C++ callees get masks too.

Analysis: backward liveness of the 16 argument registers over the whole main text at instruction level (no function
extents needed, so inventory-split / tail-merged functions are exact). MIPS delay slots are modelled with superset
edges (sound for normal and likely branches). Calls: the delay slot flows to the callee entry and to the return
point; callee code never flows back (jr ra ends a path), and calls are not assumed to clobber anything (safe).
Indirect calls: MW virtual call pattern `lw Y,k(this); lw R,8+4N(Y); jalr R` uses the union of every vtable's slot N
entry (vtables: mw_vtables.csv + scan of the data segment for {x, 0, code...}); any other jalr / computed jr is
"everything live", except recognised jump tables (sltiu bound + lui/addiu table base), whose targets are read from
the table. Least fixed point by worklist = exact path liveness, i.e. a safe superset of what the callee can read.

mips2c declares a translated function with only a positional prefix of the universal parameter list (up to the
highest live register in each class) and passes only the callee's prefix at direct call sites. Fewer declared
parameters stay ABI-compatible with universal-signature callers (computed calls, decomp C++): extra register args
are ignored and stack args keep their positions because the list is a prefix.

usage: argmask.py OUT.txt SDK_MAP.txt FUNCADDRS.txt   (needs rabbitizer: ~/src/venv/bin/python)
OUT lines: <func> <n_int 0-8> <n_float 0-8> <reads incoming stack args 0/1> <64-bit int args, e.g. a1,a3 or -> [w = 64-bit v0 return]. Functions replaced through sdk_map are
analysed (their original reads count for callers' liveness) but omitted, so call sites keep the universal signature.
The file is rewritten only when its content changes (mtime-based rebuilds stay incremental).
"""
import os, re, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mips2c as M
import bin2asm as B

ARGI = ['a0', 'a1', 'a2', 'a3', 't0', 't1', 't2', 't3']
ARGF = [f'f{n}' for n in range(12, 20)]
BIT = {r: 1 << i for i, r in enumerate(ARGI + ARGF)}
FULL = (1 << 16) - 1
TEXT_END = 0x006FF1E4     # end of the original main text (overlays are separate)
DATA_END = 0x00872C00
STORE = {'sw', 'sd', 'sb', 'sh', 'sq', 'swc1', 'sdc1', 'swl', 'swr', 'sdl', 'sdr', 'sqc2', 'cache', 'pref',
         'mtc0', 'mthi', 'mtlo', 'mthi1', 'mtlo1', 'ctc1', 'ctc2', 'qmtc2', 'mtsab', 'mtsah',
         'adda.s', 'mula.s', 'madda.s', 'msuba.s', 'suba.s', 'tge', 'tlt', 'teq', 'tne', 'tgei', 'tlti', 'teqi', 'tnei'}
LOADS = {'ld', 'lw', 'lwu', 'lq', 'ldl', 'ldr', 'lwl', 'lwr', 'lh', 'lhu', 'lb', 'lbu', 'lwc1', 'ldc1', 'lqc2'}
MERGE = {'ldl', 'ldr', 'lwl', 'lwr', 'movn', 'movz'}           # destination is also read
TWO_SRC = {'mult', 'multu', 'div', 'divu', 'mult1', 'multu1', 'div1', 'divu1', 'madd', 'maddu', 'madd1', 'maddu1'}
COND = {'beq', 'bne', 'beqz', 'bnez', 'blez', 'bgtz', 'bltz', 'bgez', 'beql', 'bnel', 'blezl', 'bgtzl', 'bltzl',
        'bgezl', 'bc1t', 'bc1f', 'bc1tl', 'bc1fl', 'bc0t', 'bc0f', 'bc0tl', 'bc0fl', 'beqzl', 'bnezl',
        'bltzal', 'bgezal', 'bltzall', 'bgezall'}

def toks(op):
    op = op.strip(); m = re.fullmatch(r'(-?(?:0x[0-9A-Fa-f]+|\d+))?\((\w+)\)', op)
    if m: return [m.group(2)], True
    m = re.fullmatch(r'\$?(f\d+)', op)
    return [m.group(1) if m else op], False

def bits(names):
    m = 0
    for n in names: m |= BIT.get(n, 0)
    return m

def use_def(mn, ops):
    base = mn.split('.')[0] if mn.startswith(('qmtc2', 'qmfc2', 'ctc2', 'cfc2')) else mn
    if mn == 'syscall': return bits(ARGI), 0
    if mn == 'c1' and ops:   # undecoded EE COP1.S (sqrt.s fd, ft): see mips2c
        imm = M.num(ops[0]); return bits([f'f{(imm >> 16) & 31}', f'f{(imm >> 11) & 31}']), bits([f'f{(imm >> 6) & 31}'])
    if mn == 'mtc1' and len(ops) == 2: return bits(toks(ops[0])[0]), bits(toks(ops[1])[0])
    tk = [toks(o) for o in ops]
    allr = [n for t, _ in tk for n in t]
    if base in STORE or mn in COND or mn in ('b', 'j', 'jal', 'jr', 'jalr') or mn.startswith('c.') \
            or (mn.startswith('v') and mn != 'vnop') or (mn in TWO_SRC and len(ops) == 2) or not ops:
        return bits(allr), 0
    d, ismem = tk[0]
    if ismem: return bits(allr), 0
    u = bits(n for t, _ in tk[1:] for n in t)
    if mn in MERGE: u |= bits(d)
    return u, bits(d)

def decode(a):
    """-> (mnemonic, ops list without the branch target, branch/jump target or None)"""
    i = B.ins(a); name = i.getOpcodeName()
    txt = i.disassemble().replace('$', '')
    if '#' in txt and txt.split()[1:2] and txt.split()[1].startswith('0x'):
        txt = txt.split('#')[1].strip(); name = txt.split()[0]
    parts = txt.split(None, 1)
    ops = [o.strip() for o in parts[1].split(',')] if len(parts) > 1 else []
    t = None
    if i.isBranch() and not i.isJump(): t = a + i.getBranchOffset(); ops = ops[:-1]
    elif name in ('j', 'jal'): t = i.getInstrIndexAsVram(); ops = []
    return name, ops, t

def main():
    out, sdk, fa = sys.argv[1], sys.argv[2], sys.argv[3]
    excl = set()
    if sdk != '-' and os.path.exists(sdk):
        for l in open(sdk):
            m = re.match(r'\s*(0x[0-9A-Fa-f]+)\s+\S', l)
            if m: excl.add(int(m.group(1), 16))
    addrs = sorted({int(l, 16) for l in open(fa) if l.strip()})
    addrs = [a for a in addrs if B.BASE <= a < TEXT_END]
    fset = set(addrs)
    def w(a): return struct.unpack_from('<I', B.ELF, B.FOFF + a - B.BASE)[0]
    N = (TEXT_END - B.BASE) // 4
    def ix(a): return (a - B.BASE) >> 2
    FULLNODE = N; CBNODE = N + 1; SLOT0 = N + 2   # pseudo nodes: constant FULL; address-taken union; vtable slots
    # ---- vtables -> slot entry sets
    starts = set()
    for l in open(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'src', 'game', 'mw_vtables.csv')):
        m = re.search(r',(0x[0-9A-Fa-f]+)', l)
        if m: starts.add(int(m.group(1), 16))
    for a in range(TEXT_END & ~3, DATA_END - 8, 4):
        if w(a + 4) == 0 and w(a + 8) in fset: starts.add(a)
    slotf = {}
    for v in starts:
        k = 0
        while v + 8 + 4 * k < DATA_END and w(v + 8 + 4 * k) in fset:
            slotf.setdefault(k, set()).add(w(v + 8 + 4 * k)); k += 1
    nslot = max(slotf) + 1 if slotf else 0
    total = N + 2 + nslot
    taken = {w(a) for a in range(TEXT_END & ~3, DATA_END, 4)} & fset
    use = [0] * total; dfn = [0] * total; succ = [()] * total; isds = bytearray(total)
    use[FULLNODE] = 0 if os.environ.get('ARGMASK_NOFULL') else FULL
    for k in range(nslot): succ[SLOT0 + k] = () if os.environ.get('ARGMASK_NOINDIRECT') else tuple(ix(f) for f in slotf.get(k, ()))
    # ---- decode main text
    dec = [None] * N
    for n in range(N):
        try: dec[n] = decode(B.BASE + 4 * n)
        except Exception: dec[n] = ('?', [], None)
    def tgt_ok(t): return t is not None and B.BASE <= t < TEXT_END and not t & 3
    def defn(n, r, lim=16):
        for k in range(n - 1, max(-1, n - lim), -1):
            mn, ops, t = dec[k]
            if t is not None or mn in ('jr', 'jalr'): return None
            if ops and toks(ops[0])[0] == [r] and mn not in STORE and mn not in COND: return k
        return None
    def vslot(n, r):
        k = defn(n, r)
        if k is None or dec[k][0] != 'lw': return None
        m = re.fullmatch(r'(-?(?:0x[0-9A-Fa-f]+|\d+))\((\w+)\)', dec[k][1][1])
        if not m: return None
        off = M.num(m.group(1))
        if off < 8 or (off - 8) % 4: return None
        k2 = defn(k, m.group(2))
        if k2 is None or dec[k2][0] != 'lw': return None
        return (off - 8) // 4
    def jtable(n, r):
        """jump table: lw r,0(x) <- addu x,idx,base <- lui/addiu base, sltiu bound -> target list or None"""
        k = defn(n, r)
        if k is None or dec[k][0] != 'lw' or not re.fullmatch(r'(0x0|0)?\(\w+\)', dec[k][1][1]): return None
        hi = lo = bound = None
        for j in range(k - 1, max(-1, k - 14), -1):
            mn, ops, t = dec[j]
            if mn == 'lui' and hi is None: hi = M.num(ops[1]) & 0xFFFF
            elif mn == 'addiu' and lo is None and len(ops) == 3 and ops[0] == ops[1]: lo = M.num(ops[2])
            elif mn == 'sltiu' and bound is None: bound = M.num(ops[2])
            if (t is not None and mn not in COND) or mn in ('jr', 'jalr'): break
        if hi is None or lo is None or not bound or bound > 4096: return None
        tb = ((hi << 16) + lo) & 0xFFFFFFFF
        if not (TEXT_END <= tb < DATA_END): return None
        ts = [w(tb + 4 * e) for e in range(bound)]
        return ts if all(tgt_ok(t) for t in ts) else None
    for n in range(1, N):   # code-built function addresses (lui/addiu, lui/ori) are address-taken too
        mn, ops, t = dec[n]
        if mn in ('addiu', 'ori') and len(ops) == 3:
            k = defn(n, ops[1], 6)
            if k is not None and dec[k][0] == 'lui':
                v = ((M.num(dec[k][1][1]) & 0xFFFF) << 16) + (M.num(ops[2]) if mn == 'addiu' else M.num(ops[2]) & 0xFFFF)
                if (v & 0xFFFFFFFF) in fset: taken.add(v & 0xFFFFFFFF)
    succ[CBNODE] = tuple(ix(f) for f in sorted(taken))
    if os.environ.get('ARGMASK_NOINDIRECT'): succ[CBNODE] = ()
    nt = [0, 0, 0, 0]
    for n in range(N):
        mn, ops, t = dec[n]
        use[n], dfn[n] = use_def(mn, ops)
        if not (t is not None or mn in ('jr', 'jalr')):
            if not isds[n]: succ[n] = (n + 1,) if n + 1 < N else ()
            continue
        ds = n + 1
        if ds >= N: succ[n] = (FULLNODE,); continue
        after = (n + 2,) if n + 2 < N else ()
        tn = (ix(t),) if tgt_ok(t) else (FULLNODE,) if t is not None else ()
        if mn in COND:
            succ[n] = (ds,) + after; dss = tn + after
        elif mn == 'jal':
            succ[n] = (ds,); dss = tn + after
        elif mn in ('j', 'b'):
            succ[n] = (ds,); dss = tn
        elif mn == 'jalr':
            sl = vslot(n, toks(ops[-1])[0][0])
            succ[n] = (ds,); dss = ((SLOT0 + sl,) if sl is not None and sl < nslot else (CBNODE,)) + after
            nt[0 if sl is None else 1] += 1
        else:   # jr
            r = toks(ops[0])[0][0]
            succ[n] = (ds,)
            if r == 'ra': dss = ()
            else:
                ts = jtable(n, r)
                if ts is not None: dss = tuple(sorted({ix(x) for x in ts})); nt[2] += 1
                else:
                    sl = vslot(n, r)
                    dss = (SLOT0 + sl,) if sl is not None and sl < nslot else (CBNODE,); nt[3] += 1
        succ[ds] = dss; isds[ds] = 1
    # ---- worklist least fixed point
    preds = [[] for _ in range(total)]
    for n in range(total):
        for s in succ[n]: preds[s].append(n)
    live = [0] * total; live[FULLNODE] = use[FULLNODE]
    work = list(range(total)); inw = bytearray(b'\1') * total
    while work:
        n = work.pop(); inw[n] = 0
        o = 0
        for s in succ[n]: o |= live[s]
        v = use[n] | (o & ~dfn[n])
        if v != live[n]:
            live[n] = v
            for p in preds[n]:
                if not inw[p]: inw[p] = 1; work.append(p)
    # ---- incoming stack args (mips2c's rule over the inventory extent; conservative when it has no return)
    def inargs(k, a):
        end = min(addrs[k + 1] if k + 1 < len(addrs) else TEXT_END, a + 0x10000)
        own = 0; ret = False
        for b in range(a, end, 4):
            mn, ops, t = dec[ix(b)]
            if mn in ('addiu', 'daddiu') and ops[:2] == ['sp', 'sp'] and M.num(ops[2]) < 0: own = max(own, -M.num(ops[2]))
            if mn == 'jr' and ops and ops[0] == 'ra': ret = True
        if not ret: return 1
        for b in range(a, end, 4):
            mn, ops, t = dec[ix(b)]
            if mn in ('addiu', 'daddiu'): continue
            for o in ops:
                m = re.fullmatch(r'(-?(?:0x[0-9A-Fa-f]+|\d+))\(sp\)', o)
                if m and M.num(m.group(1)) >= own: return 1
        return 0
    if os.environ.get('ARGMASK_DEBUG'):
        from collections import Counter
        print('callback union', hex(live[CBNODE]), len(taken), 'address-taken')
        print('slot unions', [hex(live[SLOT0 + k]) for k in range(min(nslot, 48))])
        # seeds: nodes whose successor is FULLNODE -> owning function (nearest start <= node)
        import bisect
        seeds = Counter()
        for n in range(N):
            if FULLNODE in succ[n]:
                k = bisect.bisect_right(addrs, B.BASE + 4 * n) - 1
                mn = dec[n - 1][0] if n else '?'
                seeds[mn] += 1
        print('FULLNODE edges by preceding insn', seeds.most_common(8))
        print('jal/j out of text:', sorted({hex(dec[n - 1][2]) for n in range(1, N) if FULLNODE in succ[n] and dec[n - 1][0] in ('jal', 'j')})[:20])
        # which functions are all-live through their own code (no call/indirect reaching FULL): top candidates
        u7 = Counter(); ex = {}
        for n in range(N):
            if use[n] & 0x8080:
                u7[dec[n][0]] += 1; ex.setdefault(dec[n][0], (hex(B.BASE + 4 * n), dec[n][1]))
        print('readers of t3/f19:', u7.most_common(15)); print(list(ex.items())[:15])
        def explain(a, bit):
            n = ix(a); path = []; seen = set()
            while n not in seen:
                seen.add(n)
                if use[n] & bit: return path + [f'USE@{B.BASE + 4 * n:08X} {dec[n][0]} {",".join(dec[n][1])}' if n < N else f'node{n}']
                nxt = [x for x in succ[n] if live[x] & bit]
                if not nxt: return path + ['?']
                m = nxt[0]
                if m < N and n < N and abs(m - n) > 1: path.append(f'{B.BASE + 4 * n:08X}->{B.BASE + 4 * m:08X}')
                n = m
            return path + ['loop']
        for a in (0x000D18D0, 0x000D1950, 0x000D2090):
            print(hex(a), 'f19:', explain(a, 0x8000)[-6:]); print('   t3:', explain(a, 0x80)[-6:])
        cand = [a for a in addrs if live[ix(a)] & 0x8080]
        inslot = {f for fs in slotf.values() for f in fs}
        print('t3/f19-live functions in vtable slots:', len([a for a in cand if a in inslot]), [hex(a) for a in cand if a in inslot][:30])
        print('all-live sample', [hex(a) for a in cand[:12]])
    # ---- 64-bit register arguments (MW passes an 8-byte struct / u64 by value in ONE 64-bit GPR; GCC SH-4 and the
    # translated ABI use two 32-bit slots). A function's argument is wide when its code reads the upper half: stored
    # with sd/sdl/sdr/sq, or dsrl32/dsra32 of it, directly or through register copies (daddu/or x, a, zero; callee-saved
    # copies survive calls), or when it is forwarded unchanged to a callee that reads it wide (least fixed point).
    # Scan: linear from the entry over the function extent (superset of paths; defs kill aliases).
    MOVE = {'daddu', 'or', 'dadd'}
    CALLEE_SAVED = {'s0', 's1', 's2', 's3', 's4', 's5', 's6', 's7', 'fp'}
    wide = {}; fwd = {}
    for k, a in enumerate(addrs):
        end = min(addrs[k + 1] if k + 1 < len(addrs) else TEXT_END, a + 0x800)
        al = {r: r for r in ARGI}; wd = set(); fw = []; b = a; stop = None
        # stores below the register save area go to the outgoing argument area: EABI stack args (9+) take 8-byte
        # slots written with sd whatever their type
        save_lo = min([M.num(ops[1].split('(')[0]) for mn, ops, t in (dec[ix(x)] for x in range(a, min(end, a + 64), 4))
                       if mn in ('sd', 'sq') and len(ops) == 2 and ops[1].endswith('(sp)')
                       and ops[0] in ('ra', 'fp', 's0', 's1', 's2', 's3', 's4', 's5', 's6', 's7')] or [0])
        # ... unless the function reads the slot back or takes its address: then it is a local spill (libgcc fp-bit
        # __adddf3 spills both doubles below its s0/ra slots and passes &slot to unpack_d; softfp_abi.md)
        # An address taken at sp+t can be a local struct reaching up from t (fp-bit make_dp 0x00689158 builds an
        # fp_number at sp+0 with `sd a3, 0x10(sp)` = the 64-bit fraction and passes sp to pack_d): every slot at or
        # above the lowest taken address is then local too.
        local = set(); taken = []
        for x in range(a, end, 4):
            mn, ops, t = dec[ix(x)]
            if mn in LOADS and len(ops) == 2 and ops[1].endswith('(sp)'): local.add(M.num(ops[1].split('(')[0]))
            elif mn in ('addiu', 'daddiu') and len(ops) == 3 and ops[1] == 'sp' and ops[0] != 'sp': local.add(M.num(ops[2])); taken.append(M.num(ops[2]))
            elif mn in MOVE and len(ops) == 3 and 'sp' in ops[1:] and 'zero' in ops[1:]: local.add(0); taken.append(0)
        tmin = min(taken) if taken else None
        while b < end:
            mn, ops, t = dec[ix(b)]
            if mn in ('sd', 'sdl', 'sdr', 'sq') and ops and ops[0] in al and not (
                    len(ops) == 2 and ops[1].endswith('(sp)') and M.num(ops[1].split('(')[0]) < save_lo
                    and M.num(ops[1].split('(')[0]) not in local
                    and not (tmin is not None and M.num(ops[1].split('(')[0]) >= tmin)): wd.add(al[ops[0]])
            if mn in ('dsrl32', 'dsra32') and len(ops) > 1 and ops[1] in al: wd.add(al[ops[1]])
            if stop is None and mn in ('jal', 'j', 'jr', 'jalr', 'b'): stop = b + 4   # acts after its delay slot
            # defs (delay slot included before the transfer takes effect)
            if not (mn in STORE or mn in COND or mn in ('b', 'j', 'jal', 'jr', 'jalr') or not ops):
                d, ismem = toks(ops[0])
                if not ismem:
                    d = d[0]
                    if mn in MOVE and len(ops) == 3 and 'zero' in ops[1:] and (ops[1] if ops[2] == 'zero' else ops[2]) in al:
                        al[d] = al[ops[1] if ops[2] == 'zero' else ops[2]]
                    else: al.pop(d, None)
            if b == stop:
                pm, pops, pt = dec[ix(b - 4)]
                if pm in ('jal', 'j') and pt is not None:
                    fw.append((pt, {r: al[r] for r in ARGI if r in al}))
                if pm in ('jr', 'j') or (pm == 'b'): break
                if pm in ('jal', 'jalr'):   # caller-saved registers are dead after the call
                    al = {r: v for r, v in al.items() if r in CALLEE_SAVED}
                stop = None
            b += 4
        st = sorted(ARGI.index(x) for x in wd)   # varargs prologue spills a_k..t3 with sd: not wide (before propagation)
        if 't3' in wd and len(st) >= 3 and st == list(range(st[0], 8)): wd = set()
        wide[a] = wd; fwd[a] = fw
    changed = True
    while changed:
        changed = False
        for a in addrs:
            for c, m in fwd[a]:
                for cr, ours in m.items():
                    if cr in wide.get(c, ()) and ours not in wide[a]: wide[a].add(ours); changed = True
    # ---- 64-bit returns (fp-bit doubles come back in ONE 64-bit v0; the translated ABI returned u32). A function
    # returns wide when a caller reads the upper half of its v0 after the call (sd/sq/sdl/sdr, dsrl32/dsra32, or v0
    # passed on as a wide argument of the next call), or when it returns, unchanged, the v0 of a callee whose result
    # is read wide (least fixed point over `jal g ... jr ra` with v0 intact). mips2c then defines it with a u64 return
    # and keeps the full v0 at direct call sites; 32-bit callers still see the low word (GCC SH-4: u64 in r0:r1).
    wret = set(); retfrom = {}
    for k, a in enumerate(addrs):
        end = min(addrs[k + 1] if k + 1 < len(addrs) else TEXT_END, a + 0x800)
        b = a; V = None; src = None; stop = None; pend = None
        while b < end:
            mn, ops, t = dec[ix(b)]
            if V is not None:
                if mn in ('sd', 'sdl', 'sdr', 'sq') and ops and ops[0] in V: wret.add(src)
                if mn in ('dsrl32', 'dsra32') and len(ops) > 1 and ops[1] in V: wret.add(src)
            if stop is None and mn in ('jal', 'j', 'jr', 'jalr', 'b'): stop = b + 4
            if V is not None and not (mn in STORE or mn in COND or mn in ('b', 'j', 'jal', 'jr', 'jalr') or not ops):
                d, ismem = toks(ops[0])
                if not ismem:
                    d = d[0]
                    if mn in MOVE and len(ops) == 3 and 'zero' in ops[1:] and (ops[1] if ops[2] == 'zero' else ops[2]) in V: V.add(d)
                    else: V.discard(d)
                if not V: V = None
            if b == stop:
                pm, pops, pt = dec[ix(b - 4)]
                if V is not None and pm in ('jal', 'j') and pt is not None and V & wide.get(pt, set()): wret.add(src)
                if V is not None and pm == 'jr' and pops and pops[0] == 'ra' and 'v0' in V: retfrom.setdefault(a, set()).add(src)
                if pm in ('jal',) and pt is not None: V = {'v0'}; src = pt
                elif pm in ('jalr',): V = None
                elif pm in ('jr', 'j', 'b'): V = None
                stop = None
            b += 4
    changed = True
    while changed:
        changed = False
        for a in list(wret):
            for g in retfrom.get(a, ()):
                if g not in wret: wret.add(g); changed = True
    def counts(m):
        return (max([i + 1 for i in range(8) if m >> i & 1] + [0]), max([i + 1 for i in range(8) if m >> (8 + i) & 1] + [0]))
    lines = []; si = sf = full = 0
    for k, a in enumerate(addrs):
        ni, nf = counts(live[ix(a)]); si += ni; sf += nf; full += live[ix(a)] == FULL
        if a in excl: continue
        wd = ','.join(r for r in ARGI[:ni] if r in wide[a]) or '-'
        lines.append(f'func_{a:08X} {ni} {nf} {inargs(k, a)} {wd}' + (' w' if a in wret else '') + '\n')
    txt = ''.join(lines)
    if not os.path.exists(out) or open(out).read() != txt: open(out, 'w').write(txt)
    print(f'argmask: {sum(1 for a in addrs if wide[a])} functions take 64-bit register arguments; {len(wret & set(addrs))} return 64-bit v0')
    print(f'argmask: {len(addrs)} functions, avg {si / len(addrs):.2f} int + {sf / len(addrs):.2f} float args (was 8+8), '
          f'{full} all-live; jalr unknown/vtable {nt[0]}/{nt[1]}, jr table/other {nt[2]}/{nt[3]}; {len(starts)} vtables')

if __name__ == '__main__':
    main()
