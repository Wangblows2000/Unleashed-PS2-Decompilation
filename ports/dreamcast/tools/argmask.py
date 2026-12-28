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
MW multiple-inheritance secondary vtables ({rtti, -this_delta, slots}) join the slot unions (a call through a secondary
vptr uses the same 8+4N offsets; tools/audit/jalr_wide.py).
The 11 MWo3 code overlays ($UNLEASHED_GAME/PS2ROOT/BIN) are analysed as code too (no rows of their own): calls into
an overlay region, overlay classes' vtable entries and overlay code pointers reach their liveness instead of being
missed (vtables / pointers) or read as FULL (calls). Without the BINs the default mode skips them (sound only while
the unions stay FULL); ARGMASK_CLOBBER=1 requires them.

ARGMASK_CLOBBER=1 (src/prof/patches/argmask_clobber.patch): MIPS calling-convention liveness instead of "calls keep
every register". A call's return edge drops the caller-saved argument registers (a0-a3, t0-t3, f12-f19: undefined
after a call under the EE ABI) that the callee may write (transitive may-def summary; a register it provably preserves
keeps its pre-call value in the original too, e.g. hand-written asm relying on a leaf), EXCEPT those the function's
own instructions read after the call (or after later calls) before writing them (intra-procedural pre-pass `own`):
the translation keeps every register over a call, so such reads see the pre-call value and stay live as before.
What changes: a register the caller did not write since a previous call that may write it is no longer passed on to
later callees (its value there is that callee's leftover in the original program, never an argument MWCC set up).
Also exact in this mode: a normal branch always runs its delay slot (likely: only when taken; mips2c emits the same),
syscall reads a0-a3 t0 (mips2c passes exactly those to ps2_syscall), and an adjacent ldl/ldr (lwl/lwr) pair into
one register is a full definition (the merged result does not depend on the old value).

mips2c declares a translated function with only a positional prefix of the universal parameter list (up to the
highest live register in each class) and passes only the callee's prefix at direct call sites. Fewer declared
parameters stay ABI-compatible with universal-signature callers (computed calls, decomp C++): extra register args
are ignored and stack args keep their positions because the list is a prefix.

usage: argmask.py OUT.txt SDK_MAP.txt FUNCADDRS.txt   (needs rabbitizer: ~/src/venv/bin/python)
OUT lines: <func> <n_int 0-8> <n_float 0-8> <reads incoming stack args 0/1> <64-bit int args, e.g. a1,a3 or -> [w = 64-bit v0 return
| k = keeps v0: the original never writes v0 on any path, its calls included (docs/ABI_AUDIT.md section 35)]. Functions replaced through sdk_map are
analysed (their original reads count for callers' liveness) but omitted, so call sites keep the universal signature.
The file is rewritten only when its content changes (mtime-based rebuilds stay incremental).
"""
import heapq, os, re, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mips2c as M
import bin2asm as B

ARGI = ['a0', 'a1', 'a2', 'a3', 't0', 't1', 't2', 't3']
ARGF = [f'f{n}' for n in range(12, 20)]
BIT = {r: 1 << i for i, r in enumerate(ARGI + ARGF)}
FULL = (1 << 16) - 1
TEXT_END = 0x006FF1E4     # end of the original main text (overlays are separate)
# libgcc2 DImode helpers (EE GCC: `long` / `long long` are 64-bit; the R5900 has no 64-bit multiply / divide). The EE
# passes a DImode operand in ONE 64-bit register and returns a DImode / DFmode result in v0; callers hold operands and
# results in 64-bit registers and use them through 64-bit arithmetic (daddu / dsubu / dsrl) that the sd / dsrl32 rules
# below do not follow: b112 translated __udivdi3 / __umoddi3 with 32-bit operands and results (newlib vfprintf printed
# wrong digits or looped for %u >= 2^31, %d INT_MIN and %l; the timer math of 0x663FE0), __floatdisf with a 32-bit
# operand and __fixunsdfdi with a 32-bit result. Forced here: (wide argument registers, 64-bit v0). Identified by code;
# the libgcc2 text is 0x686360-0x688050 (fp-bit follows at 0x688548). DI shifts, negation and compares are native EE
# instructions (no __ashldi3 / __negdi2 / __cmpdi2); __fixsfdi-class 0x686688 and the inner entries 0x687288 /
# 0x687968 / 0x688050 have no caller. tests/asm_c/test_di64.sh, run_sprintf_host.sh.
# decomp C/C++ callers that declare a parameter 32-bit where the wider argument evidence (below) would forward a 64-bit
# one (tools/audit/wide_callers.py): these functions keep their rows. The callers pass an `int`, and the translated
# body widens nothing from it.
DECOMP_NARROW = {0x002D3D90: 's29_func_002D3B10: func_002D3D90(void*, int, F*, void*, int, int) -> t0 to 0x2D4230 a1',
                 0x002D3E10: 's29_func_002D3B10 / s29_func_002D3B80: func_002D3E10(void*, int, F*, void*, int, int)',
                 **{a: 'strtol / strtoul: int base, passed on to the 64-bit division helpers' for a in (0x00683110, 0x00683350, 0x00683380, 0x00683598, 0x006BDDF8)}}
DI64 = {0x00686360: (('a0', 'a1'), True, '__muldi3 (mult / multu1 / madd of the halves)'),
        0x006863B0: (('a0',), True, '__floatdidf (dsra32 a0 -> 0x689008 * 2^32 + unsigned low word)'),
        0x00686448: (('a0',), False, '__floatdisf (sticky rounding: a0 + 0x7FF...; float result in v0)'),
        0x00686510: (('a0',), True, '__fixunsdfdi (double a0 -> u64; caller 0x65A048 dsubu on v0)'),
        0x00686618: (('a0',), True, '__fixdfdi (sign test, `j 0x686510`)'),
        0x00686798: (('a0', 'a1'), True, '__divdi3 (negates both operands and the quotient)'),
        0x006868C0: (('a0', 'a1'), True, 'udivmoddi4 core of __divdi3'),
        0x00686F88: (('a0', 'a1'), True, '__moddi3 (negates the dividend and the remainder)'),
        0x006870B8: (('a0', 'a1'), True, 'udivmoddi4 core of __moddi3'),
        0x00687780: (('a0', 'a1'), True, '__udivdi3 (a2 = 0, `j 0x687798`)'),
        0x00687798: (('a0', 'a1'), True, 'udivmoddi4 core of __udivdi3 (__clz_tab 0x0082E6C8, divu steps)'),
        0x00687E60: (('a0', 'a1'), True, '__umoddi3 (a2 = sp, `ld v0, 0(sp)`)'),
        0x00687E80: (('a0', 'a1'), True, 'udivmoddi4 core of __umoddi3 (remainder through a2)')}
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

def decode(a, i=None):
    """-> (mnemonic, ops list without the branch target, branch/jump target or None); i: a rabbitizer instruction
    at vram a (overlay code), default the main binary's word"""
    i = B.ins(a) if i is None else i; name = i.getOpcodeName()
    txt = i.disassemble().replace('$', '')
    if '#' in txt and txt.split()[1:2] and txt.split()[1].startswith('0x'):
        txt = txt.split('#')[1].strip(); name = txt.split()[0]
    parts = txt.split(None, 1)
    ops = [o.strip() for o in parts[1].split(',')] if len(parts) > 1 else []
    t = None
    if i.isBranch() and not i.isJump(): t = a + i.getBranchOffset(); ops = ops[:-1]
    elif name in ('j', 'jal'): t = i.getInstrIndexAsVram(); ops = []
    return name, ops, t

CLOBBER = os.environ.get('ARGMASK_CLOBBER', '0') == '1'
PAIR = {'ldr': ('ldl', 7), 'ldl': ('ldr', -7), 'lwr': ('lwl', 3), 'lwl': ('lwr', -3)}   # second op, its offset - first's

# What does not depend on ARGMASK_FIXED (the natives of the link): the call graph and every analysis of the original code.
# It takes most of the time and hardly ever changes, while the natives change with nearly every link: gamelink names a file
# for it (ARGMASK_STATIC, the name holds the content key of the inputs), and a run that finds the file only does the rest.
def static(sdk, fa):
    msgs = []; say = msgs.append; vsites = None; oin = []; odep = {}; ocb = {}; ovn = {}; cnodes = {}; hand = set(); ent = []; unk = set(); giv = []
    owner = {}; own = []; rds = {}; kmd = []; inh = []; md = []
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
    starts = set(); second = set()
    for l in open(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'src', 'game', 'mw_vtables.csv')):
        m = re.search(r',(0x[0-9A-Fa-f]+)', l)
        if m: starts.add(int(m.group(1), 16))
    for a in range(TEXT_END & ~3, DATA_END - 8, 4):
        if w(a + 4) == 0 and w(a + 8) in fset: starts.add(a)
        elif w(a + 4) >= 0xFFFF0000 and not w(a + 4) & 3 and TEXT_END <= w(a) < DATA_END and w(a + 8) in fset: second.add(a)
    slotf = {}
    for v in starts:
        k = 0
        while v + 8 + 4 * k < DATA_END and w(v + 8 + 4 * k) in fset:
            slotf.setdefault(k, set()).add(w(v + 8 + 4 * k)); k += 1
    nslot = max(slotf) + 1 if slotf else 0
    for v in second:   # secondary vtables widen the primary slots only (a slot past every primary vtable stays a callback)
        k = 0
        while k < nslot and v + 8 + 4 * k < DATA_END and w(v + 8 + 4 * k) in fset:
            slotf.setdefault(k, set()).add(w(v + 8 + 4 * k)); k += 1
    starts |= second
    taken = {w(a) for a in range(TEXT_END & ~3, DATA_END, 4)} & fset
    # ---- MWo3 code overlays ($UNLEASHED_GAME/PS2ROOT/BIN, tools/overlays.py): their code joins the graph as nodes
    # after the pseudo nodes (rows are written for the main text only). A main jal / j into an overlay region reaches
    # every overlay whose text holds the address (one overlay per region is resident, which one is unknown); overlay
    # code reaches its own image, the main text and the other region. Overlay classes' vtables (in the main data or an
    # overlay's data) join the slot unions with their entries (slots < nslot: past it a vcall-shaped site stays a
    # callback); main functions an overlay holds (data words, lui/addiu|ori pairs) and overlay code anything holds
    # (main / overlay data words, code-built addresses, the overlay's static-initialiser table) are address-taken.
    ovl = []; bdir = os.path.join(os.path.expanduser(os.environ.get('UNLEASHED_GAME', '~/Desktop/game')), 'PS2ROOT', 'BIN')
    for nm in sorted(os.listdir(bdir)) if os.path.isdir(bdir) else ():
        img = open(os.path.join(bdir, nm), 'rb').read()
        if len(img) >= 0x40 and img[:4] == b'MWo3':
            h = struct.unpack_from('<8I', img, 0); ovl.append((h[2], h[2] + 0x40 + h[3], h[2] + len(img), img, h[6], h[7]))
    if CLOBBER and not ovl: raise SystemExit(f'argmask: ARGMASK_CLOBBER needs the MWo3 overlays in {bdir}')
    OVB = N + 2 + nslot; OB = []; total = OVB
    for o in ovl: OB.append(total); total += (o[2] - o[0] - 0x40) >> 2
    olo = min((o[0] for o in ovl), default=0); ohi = max((o[2] for o in ovl), default=0)
    def onode(j, x): return OB[j] + ((x - ovl[j][0] - 0x40) >> 2)
    def onodes(x, home=None, text=True):
        """overlay nodes address x can be: inside the home overlay's text (image) its own node, else every overlay of
        ANOTHER region whose text (image) holds x; () if none"""
        if not olo <= x < ohi or x & 3: return ()
        if home is not None:
            if ovl[home][0] + 0x40 <= x < ovl[home][1 if text else 2]: return (onode(home, x),)
            return tuple(onode(j, x) for j, o in enumerate(ovl) if o[0] != ovl[home][0] and o[0] + 0x40 <= x < o[1 if text else 2])
        return tuple(onode(j, x) for j, o in enumerate(ovl) if o[0] + 0x40 <= x < o[1 if text else 2])
    slotn = {}; tnodes = set()
    def vwalk(rd, v, hi, home):
        k = 0
        while k < nslot and v + 8 + 4 * k + 4 <= hi:
            x = rd(v + 8 + 4 * k); ns = () if x in fset else onodes(x, home)
            if x in fset: slotf.setdefault(k, set()).add(x)
            elif ns: slotn.setdefault(k, set()).update(ns)
            else: break
            k += 1
    def vscan(rd, lo, hi, home):
        for a in range(lo, hi - 12, 4):
            x, d = rd(a + 8), rd(a + 4)
            if (x in fset or onodes(x, home)) and (d == 0 or (d >= 0xFFFF0000 and not d & 3 and (TEXT_END <= rd(a) < DATA_END or olo <= rd(a) < ohi))):
                vwalk(rd, a, hi, home)
    def hilo(rd, lo, hi):   # code-built addresses: lui r,hi ... addiu|ori x,r,lo within 6 words
        h16 = {}
        for a in range(lo, hi, 4):
            x = rd(a); op, rs, rt = x >> 26, (x >> 21) & 31, (x >> 16) & 31
            if op == 0x0F: h16[rt] = (a, (x & 0xFFFF) << 16)
            elif op in (0x09, 0x0D) and rs in h16 and a - h16[rs][0] <= 24:
                yield (h16[rs][1] + ((x & 0xFFFF) - ((x & 0x8000) << 1)) if op == 0x09 else h16[rs][1] | (x & 0xFFFF)) & 0xFFFFFFFF
    oread = []
    if ovl:
        vscan(w, TEXT_END & ~3, DATA_END, None)   # main-data vtables, walked through overlay entries
        for a in range(TEXT_END & ~3, DATA_END, 4): tnodes.update(onodes(w(a)))
        for j, (lo, te, fe, img, sl, sh) in enumerate(ovl):
            ro = lambda a, img=img, lo=lo: struct.unpack_from('<I', img, a - lo)[0]; oread.append(ro)
            vscan(ro, te, fe, j)
    use = [0] * total; dfn = [0] * total; succ = [()] * total; isds = bytearray(total)
    use[FULLNODE] = 0 if os.environ.get('ARGMASK_NOFULL') else FULL
    for k in range(nslot):
        succ[SLOT0 + k] = () if os.environ.get('ARGMASK_NOINDIRECT') else tuple(ix(f) for f in slotf.get(k, ())) + tuple(sorted(slotn.get(k, ())))
    # ---- decode main text and overlay images
    dec = [('?', [], None)] * total; same = {}   # same: word -> its decode, shared (an instruction without a target
    for n in range(N):                           # does not depend on its address)
        x = w(B.BASE + 4 * n); d = same.get(x)
        if d is None:
            try: d = decode(B.BASE + 4 * n)
            except Exception: d = ('?', [], None)
            if d[2] is None: same[x] = d
        dec[n] = d
    for j, (lo, te, fe, img, sl, sh) in enumerate(ovl):
        for a in range(lo + 0x40, fe, 4):
            x = oread[j](a); d = same.get(x)
            if d is None:
                try: d = decode(a, B.rz.Instruction(x, vram=a, category=B.rz.InstrCategory.R5900))
                except Exception: continue
                if d[2] is None: same[x] = d
            dec[onode(j, a)] = d
    import bisect
    def lo_of(n): return 0 if n < N else OB[bisect.bisect_right(OB, n) - 1]
    def tgt_ok(t): return t is not None and B.BASE <= t < TEXT_END and not t & 3
    def defn(n, r, lim=16):
        for k in range(n - 1, max(lo_of(n) - 1, n - lim), -1):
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
    def jtable(n, r, rd=w, tbok=lambda tb: TEXT_END <= tb < DATA_END, tok=tgt_ok, rng=None):
        """jump table: lw r,0(x) <- addu x,idx,base <- lui/addiu base, sltiu bound -> target list or None"""
        k = defn(n, r)
        if k is None or dec[k][0] != 'lw' or not re.fullmatch(r'(0x0|0)?\(\w+\)', dec[k][1][1]): return None
        hi = lo = bound = None
        for j in range(k - 1, max(lo_of(k) - 1, k - 14), -1):
            mn, ops, t = dec[j]
            if mn == 'lui' and hi is None: hi = M.num(ops[1]) & 0xFFFF
            elif mn == 'addiu' and lo is None and len(ops) == 3 and ops[0] == ops[1]: lo = M.num(ops[2])
            elif mn == 'sltiu' and bound is None: bound = M.num(ops[2])
            if (t is not None and mn not in COND) or mn in ('jr', 'jalr'): break
        if hi is None or lo is None or not bound or bound > 4096: return None
        tb = ((hi << 16) + lo) & 0xFFFFFFFF
        if not tbok(tb) or not tbok(tb + 4 * bound - 4): return None
        ts = [rd(tb + 4 * e) for e in range(bound)]
        if rng is not None and all(tok(t) for t in ts): rng.append((tb, bound))
        return ts if all(tok(t) for t in ts) else None
    for n in range(1, N):   # code-built function addresses (lui/addiu, lui/ori) are address-taken too
        mn, ops, t = dec[n]
        if mn in ('addiu', 'ori') and len(ops) == 3:
            k = defn(n, ops[1], 6)
            if k is not None and dec[k][0] == 'lui':
                v = ((M.num(dec[k][1][1]) & 0xFFFF) << 16) + (M.num(ops[2]) if mn == 'addiu' else M.num(ops[2]) & 0xFFFF)
                if (v & 0xFFFFFFFF) in fset: taken.add(v & 0xFFFFFFFF)
                else: tnodes.update(onodes(v & 0xFFFFFFFF))
    for j, (lo, te, fe, img, sl, sh) in enumerate(ovl):   # overlay data words / code-built addresses (not jump tables)
        ro = oread[j]; rng = []
        inov = lambda t, o=ovl[j]: t is not None and o[0] + 0x40 <= t < o[2] and not t & 3
        for n in range(OB[j], OB[j] + ((fe - lo - 0x40) >> 2)):
            mn, ops, t = dec[n]
            if mn == 'jr' and ops and toks(ops[0])[0][0] != 'ra': jtable(n, toks(ops[0])[0][0], ro, lambda tb: te <= tb < fe, inov, rng)
        jtw = {tb + 4 * e for tb, b in rng for e in range(b)}   # case labels, not code pointers
        for a in range(te, fe - 3, 4):
            if a in jtw: continue
            x = ro(a)
            if x in fset: taken.add(x)
            else: tnodes.update(onodes(x, j))
        if lo <= sl <= sh <= fe: tnodes.update(n for a in range(sl, sh, 4) for n in onodes(ro(a), j, False))
        for v in hilo(ro, lo + 0x40, te):
            if v in fset: taken.add(v)
            else: tnodes.update(onodes(v, j))
    succ[CBNODE] = tuple(ix(f) for f in sorted(taken)) + tuple(sorted(tnodes))
    if os.environ.get('ARGMASK_NOINDIRECT'): succ[CBNODE] = ()
    # per code space: node range, address -> node, target resolution, word reader, jump-table checks
    def mres(t): return (ix(t),) if tgt_ok(t) else (onodes(t) or (FULLNODE,))
    spaces = [(0, N, ix, mres, w, lambda tb: TEXT_END <= tb < DATA_END, tgt_ok)]
    for j, o in enumerate(ovl):
        inov = lambda t, o=o: t is not None and o[0] + 0x40 <= t < o[2] and not t & 3
        nd = lambda t, j=j: onode(j, t)
        res = lambda t, inov=inov, nd=nd, j=j: (nd(t),) if inov(t) else (ix(t),) if tgt_ok(t) else (onodes(t, j) or (FULLNODE,))
        spaces.append((OB[j], OB[j] + ((o[2] - o[0] - 0x40) >> 2), nd, res, oread[j], lambda tb, o=o: o[1] <= tb < o[2], inov))
    nt = [0, 0, 0, 0]; rets = []; jkey = {}   # rets: (delay slot, return point, callee key); jkey: computed jumps
    for n, n1, nd, res, rd, tbok, tok in ((n, *sp[1:]) for sp in spaces for n in range(sp[0], sp[1])):
        mn, ops, t = dec[n]
        use[n], dfn[n] = use_def(mn, ops)
        # exact in every mode (was ARGMASK_CLOBBER only): mips2c hands a syscall exactly a0-a3 t0 (ps2_syscall), and an
        # ldl/ldr pair into one register is a full definition in mips2c's ULD_L / ULD_R (build-xlate review X6)
        if mn == 'syscall': use[n] = bits(ARGI[:5])
        if mn in PAIR and n + 1 < n1 and len(ops) == 2:   # first of an ldl/ldr pair: full definition with the second
            m2, o2, _ = dec[n + 1]; mo = re.fullmatch(r'(-?(?:0x[0-9A-Fa-f]+|\d+))\((\w+)\)', ops[1])
            mo2 = re.fullmatch(r'(-?(?:0x[0-9A-Fa-f]+|\d+))\((\w+)\)', o2[1]) if len(o2) == 2 else None
            if (m2 == PAIR[mn][0] and mo and mo2 and o2[0] == ops[0] and mo.group(2) == mo2.group(2) != ops[0]
                    and M.num(mo2.group(1)) - M.num(mo.group(1)) == PAIR[mn][1]):
                use[n] &= ~bits([ops[0]])
        if not (t is not None or mn in ('jr', 'jalr')):
            if not isds[n]: succ[n] = (n + 1,) if n + 1 < n1 else ()
            continue
        ds = n + 1
        if ds >= n1: succ[n] = (FULLNODE,); continue
        after = (n + 2,) if n + 2 < n1 else ()
        tn = res(t) if t is not None else ()
        if mn in COND:
            succ[n] = (ds,) + after; dss = tn + after
            if CLOBBER:   # exact delay slots: a normal branch always runs its slot, a likely one only when taken
                if mn.endswith('l') or mn.endswith('all'): dss = tn
                else: succ[n] = (ds,)
        elif mn == 'jal':
            succ[n] = (ds,); dss = tn + after
            rets.extend((ds, x, t if tgt_ok(t) else 'full') for x in after)
        elif mn in ('j', 'b'):
            succ[n] = (ds,); dss = tn
        elif mn == 'jalr':
            sl = vslot(n, toks(ops[-1])[0][0])
            succ[n] = (ds,); dss = ((SLOT0 + sl,) if sl is not None and sl < nslot else (CBNODE,)) + after
            jkey[n] = ('s', sl) if sl is not None and sl < nslot else 'cb'; rets.extend((ds, x, jkey[n]) for x in after)
            nt[0 if sl is None else 1] += 1
        else:   # jr
            r = toks(ops[0])[0][0]
            succ[n] = (ds,)
            if r == 'ra': dss = ()
            else:
                ts = jtable(n, r, rd, tbok, tok)
                if ts is not None: dss = tuple(sorted({nd(x) for x in ts})); nt[2] += 1
                else:
                    sl = vslot(n, r)
                    dss = (SLOT0 + sl,) if sl is not None and sl < nslot else (CBNODE,); nt[3] += 1
                    jkey[n] = ('s', sl) if sl is not None and sl < nslot else 'cb'
        succ[ds] = dss; isds[ds] = 1
    preds = [[] for _ in range(total)]
    for n in range(total):
        for s in succ[n]: preds[s].append(n)
    # ---- ARGMASK_CLOBBER: callee may-def summaries and own-code reads after calls (intra-procedural: a call's delay
    # slot continues at its return point, callee entries and union nodes left out), then the return-edge masks
    retmask = {}; given = None
    MDOUT = os.environ.get('ARGMASK_MAYDEF_OUT')
    if CLOBBER or MDOUT:
        # may-def: argument registers a call can write in the ORIGINAL program (the callee's own definitions, its calls,
        # jumps out of its extent; unions for vtable slots / callbacks; anything for out-of-text targets; a syscall
        # none). A return edge cuts only these.
        nf = len(addrs)
        def fk(a): return bisect.bisect_right(addrs, a) - 1
        mdl = [0] * nf; cal = [set() for _ in range(nf)]
        for k, a in enumerate(addrs):
            end = addrs[k + 1] if k + 1 < nf else TEXT_END
            for n in range(ix(a), ix(end)):
                mn, ops, t = dec[n]
                if mn != 'syscall': mdl[k] |= dfn[n] & FULL
                if t is not None and (mn == 'jal' or not a <= t < end): cal[k].add(fk(t) if tgt_ok(t) and fk(t) >= 0 else 'full')
                elif n in jkey: cal[k].add(jkey[n])
        md = mdl[:]; ch = True
        while ch:
            ch = False; ms = {'full': FULL, 'cb': FULL if tnodes else 0}
            for f in taken: ms['cb'] |= md[fk(f)]
            for k in range(nslot):
                ms[('s', k)] = FULL if k in slotn else 0
                for f in slotf.get(k, ()): ms[('s', k)] |= md[fk(f)]
            for k in range(nf):
                v = md[k]
                for c in cal[k]: v |= md[c] if isinstance(c, int) else ms[c]
                if v != md[k]: md[k] = v; ch = True
        def callmd(c): return (md[fk(c)] if fk(c) >= 0 else FULL) if isinstance(c, int) else ms[c]
        rds = {}
        for d, x, _ in rets: rds.setdefault(d, set()).add(x)
        def code(x): return not N <= x < OVB
        # own graph: code nodes only; a call's delay slot continues at its return points (across later calls too: the
        # translation keeps every register over a call); jal / syscall reads are not the function's own
        own = [0] * total; work = [n for n in range(total) if code(n)]; inw = bytearray(total)
        for n in work: inw[n] = 1
        while work:
            n = work.pop(); inw[n] = 0
            o = 0
            for s in (rds[n] if n in rds else succ[n]):
                if code(s): o |= own[s]
            v = (0 if dec[n][0] in ('jal', 'syscall') else use[n]) | (o & ~dfn[n])
            if v != own[n]:
                own[n] = v
                for p in preds[n]:
                    if code(p) and not inw[p] and (p not in rds or n in rds[p]): inw[p] = 1; work.append(p)
        if CLOBBER:
            for d, x, c in rets: retmask[(d, x)] = ~(FULL & ~own[x] & callmd(c))
        if MDOUT:   # may-def summary per function (16 bits: a0-a3 t0-t3 f12-f19), consumed by mips2c (build-xlate review X3)
            # Column 3 (ws-xlate E1): the function's entry reads, same bit order = argument registers its own code
            # (tail-jumped code included) reads before writing them on some path: own[] at the entry, plus what it
            # passes on unwritten into its calls and the callees read (forwarding, below). mips2c keeps passing a
            # register that was not written since the previous call only to a callee whose column 3 has it. Not this
            # body's reads: an ARGMASK_FIXED row (native code) reads its prototype (column 4 `f` marks such a row);
            # FULL for an SDK alias, a computed tail jump that is neither a recognised table nor a vtable slot, flow
            # to code outside the graph; a syscall adds a0-a3 t0 (own[] leaves kernel reads out).
            # `slot<N> mask` rows: the union over every vtable's slot N member, overlay members included. A member that
            # tail-jumps through a non-vtable pointer (FULL as a direct callee), and an overlay 'member' whose flow runs
            # off its image (4 data words read as entries), count with their entry reads only (own code and what it
            # forwards into calls, not the computed tail jump's target): the row is the
            # hand-written pass-through net of a C++ virtual call site, where a compiled caller has written every
            # argument after its previous call anyway.
            oin = []; odep = {}; ocb = {}   # odep: entry -> vtable slots its computed tail jumps go through; ocb: see slot rows
            def oscan(n0, key):
                """own entry reads of the code entered at node n0, over what own[] covers (its flow, tail-jumped code
                included; a call continues at its return point)"""
                v = own[n0] & FULL; seen = {n0}; st = [n0]; cb = False
                while st:
                    n = st.pop(); mn, ops, t = dec[n]
                    if mn == 'syscall': v |= bits(ARGI[:5])
                    elif mn == 'jr' and n in jkey:
                        if jkey[n] == 'cb': cb = True
                        else: odep.setdefault(key, set()).add(jkey[n][1])
                    nx = rds[n] if n in rds else succ[n]
                    if FULLNODE in nx or len(seen) > 50000:
                        if key[0] == 'o': ocb[key] = v   # runs off its image: a data word read as an overlay entry
                        return FULL
                    for x in nx:
                        if code(x) and x not in seen: seen.add(x); st.append(x)
                if cb: ocb[key] = v; return FULL
                return v
            # every function here; main() takes a native's row from its prototype
            for k, a in enumerate(addrs): oin.append(FULL if a in excl else oscan(ix(a), ('m', k)))
            ovn = {n: oscan(n, ('o', n)) for k in range(nslot) for n in slotn.get(k, ())}   # overlay members
            cnodes = {d: tuple(s for s in succ[d] if s not in xs) for d, xs in rds.items()}   # call delay slot -> callee nodes
            for cn in cnodes.values():   # overlay call targets: their entry reads, like members (forwarding, below)
                for s in cn:
                    if s >= OVB and s not in ovn: ovn[s] = oscan(s, ('o', s))
            hand = {fk(d) for d, x, _ in rets if d < N and own[x] & FULL}
            # kmd, inh: per return edge what the call can write, and whether its caller is in `hand`
            kmd = [callmd(c) & FULL for d, x, c in rets]; inh = [d < N and fk(d) in hand for d, x, c in rets]
            # given: the argument registers a function's callers hand it. (a) A register no call site holds (written since
            # its last call, or given to the caller itself and still there) is no parameter. (b) Every direct call site
            # hands over every parameter, so a register one of them does not hold is none either. (c) Arguments fill a0..
            # and f12.. in order: a gap ends them. Against (b), a caller that leaves an argument out (C without
            # prototypes): what the function, or a direct callee it forwards to, reads stays (`reads`). An address-taken
            # function also gets a0-a3 (kernel: threads, handlers), one with a pointer outside the vtables or without any
            # call site what any computed call gives. Checked against the 3,367 prototypes of natives (section 46).
            low = [next((1 << b) - 1 for b in range(9) if not m >> b & 1) for m in range(256)]   # the set bits below the first gap
            ent = {ix(a) for a in addrs}
            for n in range(total):
                if n == CBNODE or SLOT0 <= n < OVB or n in rds: ent.update(x for x in succ[n] if code(x) and x not in rds.get(n, ()))
            ent.update(n for n in range(total) if code(n) and not preds[n] and (use[n] or dfn[n]))   # code nothing reaches
            ent = sorted(ent); isent = set(ent); owner = [0] * total; k = 0
            for n in range(total):
                while k + 1 < len(ent) and ent[k + 1] <= n: k += 1
                owner[n] = k
            def tail(n, x): return isds[n] and x in isent and x != n + 1 and owner[x] != owner[n]
            # sm2[n]: bits 0-15 written on some path since the last call, 16-31 the function's own entry value still there
            # over a call only what it can write is lost: MWCC does hold a register over a leaf that leaves it alone (section 43)
            kept = {(d, x): (own[x] | ~callmd(c)) & FULL for d, x, c in rets}; sm2 = [0] * total
            for n in ent: sm2[n] = FULL << 16
            work = [n for n in range(total) if code(n) and (sm2[n] or dfn[n] & FULL)]; inw = bytearray(total)
            for n in work: inw[n] = 1
            while work:
                n = work.pop(); inw[n] = 0
                o = sm2[n] | dfn[n] & FULL; r = rds.get(n)
                for x in succ[n]:
                    if not code(x) or (x not in r if r is not None else tail(n, x)): continue
                    v = o
                    if r is not None: m = kept[(n, x)]; v &= m | m << 16
                    if owner[x] != owner[n]: v = (v | v >> 16) & FULL   # flow into the next function's extent: as if given
                    v |= sm2[x]
                    if v != sm2[x]:
                        sm2[x] = v
                        if not inw[x]: inw[x] = 1; work.append(x)
            # a call site no entry reaches (`this` thunks no list names, targets of an unread jump table) says nothing about what
            # it holds: left out, and its target counts as one any computed call may reach
            rch = bytearray(total); work = list(ent); odd = set()
            for n in work: rch[n] = 1
            while work:
                n = work.pop(); r = rds.get(n)
                for x in succ[n]:
                    if code(x) and not rch[x] and (r is None or x in r): rch[x] = 1; work.append(x)
            dsite = {}; csite = {}   # entry -> its direct sites, slot / callback node -> its sites: (caller, written, passed on)
            for n in range(total):
                if not code(n): continue
                r = rds.get(n)
                for x in succ[n]:
                    if x == FULLNODE or (x in r if r is not None else code(x) and not tail(n, x)): continue
                    if not rch[n]:
                        if code(x): odd.add(owner[x])
                        continue
                    o = sm2[n] | dfn[n] & FULL
                    (dsite if code(x) else csite).setdefault(owner[x] if code(x) else x, []).append((owner[n], o & FULL, o >> 16))
            memb = {}
            for n in [CBNODE] + list(range(SLOT0, OVB)):
                for x in succ[n]: memb.setdefault(owner[x], []).append(n)
            vword = set()
            for v in starts:
                k = 0
                while v + 8 + 4 * k < DATA_END and w(v + 8 + 4 * k) in fset: vword.add(v + 8 + 4 * k); k += 1
            plain = {w(a) for a in range(TEXT_END & ~3, DATA_END, 4) if a not in vword} & fset | (taken - {w(a) for a in vword})
            unk = {k for k in range(len(ent)) if k not in dsite and k not in memb}   # no call site
            anyp = {owner[ix(a)] for a in plain} | unk | odd
            giv = [0] * len(ent)
            def hold(site): o = site[1] | site[2] & giv[site[0]]; return low[o & 0xFF] | low[o >> 8] << 8
            for cut in (False, True):   # (a) least fixed point upwards, then (b) downwards from it
                ch = True
                while ch:
                    ch = False; un = {}; al = 0
                    for n, l in csite.items():
                        v = 0
                        for x in l: v |= hold(x)
                        un[n] = v; al |= v
                    for k in range(len(ent)):
                        ds = dsite.get(k); v = giv[k] if cut and ds else 0
                        if ds:
                            for x in ds: v = v & hold(x) if cut else v | hold(x)
                        if not (cut and ds):
                            if k in memb:
                                v |= bits(ARGI[:4])
                                for n in memb[k]: v |= un.get(n, 0)
                            if k in anyp: v |= al | bits(ARGI[:4])
                        v = v & giv[k] if cut else v | giv[k]
                        if v != giv[k]: giv[k] = v; ch = True
            owner = {n: owner[n] for n in ent}
    jds = bytearray(total)   # delay slots of direct calls / jumps
    for p in range(1, total): jds[p] = isds[p] and dec[p - 1][0] in ('jal', 'j')
    S = dict(addrs=addrs, excl=excl, N=N, total=total, nslot=nslot, slotf=slotf, slotn=slotn, use=use, dfn=dfn, succ=succ, preds=preds, jds=jds, rets=rets,
             nt=nt, nstarts=len(starts), novl=len(ovl), ntn=len(tnodes), onodes=total - OVB, own=own, rds=rds, retmask=retmask, kmd=kmd, md=md, oin=oin, odep=odep, ocb=ocb,
             ovn=ovn, cnodes=cnodes, inh=inh, nhand=len(hand), ent=ent, unk=unk, giv=giv, owner=owner, msgs=msgs)
    # ---- incoming stack args: mips2c's rule (a translation copies its incoming area only when its code reads at or
    # above its own frame). Extent: the inventory extent; when that has no `jr ra` (mid-function / tail-call entry)
    # also bin2asm's flow extent (find_end: what a bin2asm unit translates), instead of forcing 1 as before: a
    # translation never forwards its caller's area, so the callers' dc_mips_argsp store was dead for 2,635 such rows.
    # The mips2c callee guard (#error when a body copies its incoming area with column 4 = 0) keeps any remaining
    # extent mismatch a build error. build-xlate/REVIEW.md B53-A.
    def inscan(a, end):
        own = 0; ret = False
        for b in range(a, end, 4):
            mn, ops, t = dec[ix(b)]
            if mn in ('addiu', 'daddiu') and ops[:2] == ['sp', 'sp'] and M.num(ops[2]) < 0: own = max(own, -M.num(ops[2]))
            if mn == 'jr' and ops and ops[0] == 'ra': ret = True
        for b in range(a, end, 4):
            mn, ops, t = dec[ix(b)]
            if mn in ('addiu', 'daddiu'): continue
            for o in ops:
                m = re.fullmatch(r'(-?(?:0x[0-9A-Fa-f]+|\d+))\(sp\)', o)
                if m and M.num(m.group(1)) >= own: return 1, ret
        return 0, ret
    def inargs(k, a, end=None):
        if end is None: end = min(addrs[k + 1] if k + 1 < len(addrs) else TEXT_END, a + 0x10000)
        r, ret = inscan(a, end)
        if r or ret: return r
        try: fe = min(a + B.find_end(a), TEXT_END)
        except BaseException: return 1   # no flow end: as before
        return inscan(a, fe)[0] or inscan(a, max(end, fe))[0]   # bin2asm's extent; the union for a longer asm text
    # ---- 64-bit register arguments (MW passes an 8-byte struct / u64 by value in ONE 64-bit GPR; GCC SH-4 and the
    # translated ABI use two 32-bit slots). A function's argument is wide when its code reads the upper half: stored
    # with sd/sdl/sdr/sq, or dsrl32/dsra32 of it, directly or through register copies (daddu/or x, a, zero; callee-saved
    # copies survive calls), or when it is forwarded unchanged to a callee that reads it wide (least fixed point).
    # Scan: linear from the entry over the function extent (superset of paths; defs kill aliases).
    # Wider evidence (i23): any right shift (dsrl / dsra / dsrlv / dsrav: upper bits reach the low word), a right shift
    # of a dsll'ed copy (0x659DE0 takes a double: dsll a1, 1; dsrl32 = its exponent), and the code past an
    # unconditional `b` with the callee-saved copies (0x5496A0 stores its 64-bit key and value with sd there). It marks
    # only functions that are not indirect-call targets (data words, code-built addresses): an indirect call passes one
    # u32 slot per register unless src/game/wide_indirect.txt (tools/audit/jalr_wide.py) lists the target, so a new
    # wide row there would shift its arguments. Those keep the b127 rule, and so does DECOMP_NARROW (below).
    # Tail-call entries (`j` targets outside the inventory, rows below) are entries too: each is scanned over its
    # extent up to the next inventory start, so a 64-bit argument read there (0x687798, the udivmoddi4 core that
    # __udivdi3 0x687780 jumps to) makes the entry and, by forwarding, its callers wide.
    assert isinstance(taken, set)
    itaken = set(taken)   # indirect-call targets (wider evidence not applied, see above)
    tails = sorted({t for mn, ops, t in dec[:N] if mn == 'j' and t is not None and B.BASE <= t < TEXT_END
                    and t not in fset and t not in excl})
    tailset = set(tails)
    ents = [(a, min(addrs[k + 1] if k + 1 < len(addrs) else TEXT_END, a + 0x10000)) for k, a in enumerate(addrs)]
    for t in tails:
        k = bisect.bisect_right(addrs, t)
        ents.append((t, min(addrs[k] if k < len(addrs) else TEXT_END, t + 0x10000)))
    MOVE = {'daddu', 'or', 'dadd'}
    RSH = ('dsrl', 'dsra', 'dsrlv', 'dsrav', 'dsrl32', 'dsra32')
    CALLEE_SAVED = {'s0', 's1', 's2', 's3', 's4', 's5', 's6', 's7', 'fp'}
    wide = {}; fwd = {}; widex = {}; fwdx = {}; rx = {}
    STF = ('sd', 'sdl', 'sdr', 'sq'); GCC_RT = (0x00673328, 0x00688548)   # libm, libc, libgcc2 (see the 64-bit returns below)
    PROP = {'and', 'or', 'xor', 'nor', 'daddu', 'dadd', 'dsubu', 'dsub', 'daddiu', 'daddi', 'dsll', 'dsllv', 'movn', 'movz'}
    def flow64(a, end, save_lo, local, tmin):
        """may-dataflow from the entry over branches (also likely ones, whose slot is taken as run) and the return points of calls.
        A register holds a set of (origin, exact): origin 'a0'..'t3' = the argument, an int = the v0 of a call to that address;
        exact False = shifted left or computed from it. -> (arguments read wide, [(callee, {reg: argument})],
        [('own' | callee | 'ret', reg or None, call target, exact)] for the 64-bit result scan)"""
        S = {a: {r: frozenset([(r, True)]) for r in ARGI}}; work = [a]; wd = set(); fw = {}; rs = set()
        def put(x, st, br=False):   # br: x is a branch target, which may stand past a false end (the inventory cuts at `jr ra`)
            if not (br or a <= x < end or x - 4 in S or x - 8 in S and x - 8 >= end) or not B.BASE <= x < TEXT_END: return
            if x == end and not br: return   # behind a call that does not return
            o = S.get(x)
            if o is None: S[x] = dict(st); heapq.heappush(work, x); return
            ch = False
            for q, v in st.items():
                if not v <= o.get(q, frozenset()): o[q] = o.get(q, frozenset()) | v; ch = True
            if ch and x not in work: heapq.heappush(work, x)
        def one(x, st):
            mn, ops, t = dec[ix(x)]
            if not ops: return st
            hit = None; exact = True
            if mn in STF and ops[0] in st:
                k = M.num(ops[1].split('(')[0]) if len(ops) == 2 and ops[1].endswith('(sp)') else None
                for o, ex in st[ops[0]]:
                    if isinstance(o, int): rs.add(('own', None, o, ex))
                    elif ex and not (k is not None and k < save_lo and k not in local and not (tmin is not None and k >= tmin)): wd.add(o)
            elif mn in RSH and len(ops) > 1 and ops[1] in st:
                for o, ex in st[ops[1]]:
                    if isinstance(o, int): rs.add(('own', None, o, ex and mn in ('dsrl32', 'dsra32')))
                    else: wd.add(o)
            if mn in STORE or mn in COND or mn in ('b', 'j', 'jal', 'jr', 'jalr'): return st
            d, ismem = toks(ops[0])
            if ismem: return st
            d = d[0]; v = None
            if mn in MOVE and len(ops) == 3 and 'zero' in ops[1:]: v = st.get(ops[1] if ops[2] == 'zero' else ops[2])
            elif mn in PROP:
                q = ops[1:2] if mn in ('dsll', 'dsllv', 'daddiu', 'daddi', 'movn', 'movz') else ops[1:]
                sh = mn in ('dsll', 'dsllv')   # of an argument only the shifted copy is evidence (int arithmetic is not)
                v = frozenset((o, False) for z in q for o, ex in st.get(z, ()) if isinstance(o, int) or sh)
                if mn in ('movn', 'movz'): v |= st.get(d, frozenset())
            if v: st = dict(st); st[d] = v
            elif d in st: st = dict(st); del st[d]
            return st
        while work:
            x = heapq.heappop(work); st = S[x]; mn, ops, t = dec[ix(x)]   # lowest address first: near the order of the flow
            if mn in COND or mn in ('b', 'j', 'jal', 'jr', 'jalr'):
                if x + 4 >= TEXT_END: continue
                s2 = one(x + 4, st)
                if mn in ('jal', 'j') and t is not None and not (mn == 'j' and a <= t < end):
                    for q in ARGI:
                        for o, ex in s2.get(q, ()):
                            if isinstance(o, int): rs.add((t, q, o, ex))
                            elif ex: fw.setdefault((t, q), set()).add(o)
                if mn in ('jal', 'jalr'):
                    s2 = {q: frozenset((o, ex and not isinstance(o, int)) for o, ex in v) for q, v in s2.items() if q in CALLEE_SAVED}
                    if mn == 'jal' and t is not None: s2['v0'] = frozenset([(t, True)])
                    put(x + 8, s2)
                elif mn == 'jr':
                    if ops and toks(ops[0])[0][0] == 'ra': rs.update(('ret', None, o, ex) for o, ex in s2.get('v0', ()) if isinstance(o, int))
                    else:
                        for y in succ[ix(x + 4)]:
                            if y < N: put(B.BASE + 4 * y, s2, True)
                else:
                    if t is not None and (mn != 'j' or a <= t < end): put(t, s2, True)
                    if mn in COND: put(x + 8, s2)
            else: put(x + 4, one(x, st))
        fl = []
        for (g, q), os_ in fw.items(): fl += [(g, {q: o}) for o in os_]
        return wd, fl, rs
    for a, end in ents:
        # whole extent (<= 0x10000, as inargs): a 0x800 window missed 64-bit uses past +2 KiB of long functions
        al = {r: r for r in ARGI}; wd = set(); fw = []; b = a; stop = None
        hx = {}; pastb = False; wdx = set(); fwx = []   # hx: dsll'ed argument copies; pastb: past an unconditional b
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
                    and not (tmin is not None and M.num(ops[1].split('(')[0]) >= tmin)): (wdx if pastb else wd).add(al[ops[0]])
            if mn in ('dsrl32', 'dsra32') and len(ops) > 1 and ops[1] in al: (wdx if pastb else wd).add(al[ops[1]])
            if mn in RSH and len(ops) > 1 and ops[1] in al: wdx.add(al[ops[1]])
            if mn in RSH and len(ops) > 1 and ops[1] in hx: wdx.add(hx[ops[1]])
            if stop is None and mn in ('jal', 'j', 'jr', 'jalr', 'b'): stop = b + 4   # acts after its delay slot
            # defs (delay slot included before the transfer takes effect)
            if not (mn in STORE or mn in COND or mn in ('b', 'j', 'jal', 'jr', 'jalr') or not ops):
                d, ismem = toks(ops[0])
                if not ismem:
                    d = d[0]
                    c = (ops[1] if ops[2] == 'zero' else ops[2]) if mn in MOVE and len(ops) == 3 and 'zero' in ops[1:] else None
                    sh = ops[1] if mn in ('dsll', 'dsllv') and len(ops) > 1 else None
                    if c is not None and c in al: al[d] = al[c]; hx.pop(d, None)
                    elif c is not None and c in hx: hx[d] = hx[c]; al.pop(d, None)
                    elif sh is not None and (sh in al or sh in hx): hx[d] = al[sh] if sh in al else hx[sh]; al.pop(d, None)
                    else: al.pop(d, None); hx.pop(d, None)
            if b == stop:
                pm, pops, pt = dec[ix(b - 4)]
                if pm in ('jal', 'j') and pt is not None:
                    (fwx if pastb else fw).append((pt, {r: al[r] for r in ARGI if r in al}))
                if pm in ('jr', 'j'): break
                if pm == 'b': pastb = True
                if pm in ('jal', 'jalr', 'b'):   # caller-saved registers are dead after the call (and taken as
                    # unknown past an unconditional branch, where the callee-saved copies are kept)
                    al = {r: v for r, v in al.items() if r in CALLEE_SAVED}; hx = {r: v for r, v in hx.items() if r in CALLEE_SAVED}
                stop = None
            b += 4
        va = lambda x: 't3' in x and len(x) >= 3 and sorted(ARGI.index(r) for r in x) == list(range(min(ARGI.index(r) for r in x), 8))
        if va(wd): wd = set()   # varargs prologue spills a_k..t3 with sd: not wide (before propagation)
        if va(wd | wdx): wdx = set()
        # the same evidence over the function's control flow (docs/ABI_AUDIT.md section 45): the line scan ends at the first `jr`
        # and forgets a value at a `b`, so what stands behind an early return was not seen (0x678CB8, __kernel_sin of doubles:
        # its second double went in as 32 bits; sin / cos of a double were NaN or off for about half of the reduced arguments)
        # Only the GCC runtime (GCC_RT): there `long` and double live in 64-bit registers. Elsewhere the same look finds
        # ints and pointers spilled with sd / sq, and a wide row would shift the arguments of C callers
        wf, ff, rx[a] = flow64(a, end, save_lo, local, tmin) if GCC_RT[0] <= a < GCC_RT[1] else (set(), [], set())
        if va(wd | wdx | wf): wf = set()
        wide[a] = wd; fwd[a] = fw; widex[a] = (wdx | wf) - wd; fwdx[a] = fwx + ff
    for a, (regs, _, _) in DI64.items():   # libgcc2 DImode helpers: forced (DI64)
        if a in wide: wide[a] |= set(regs)
    def fixpoint(w, fw):
        changed = True
        while changed:
            changed = False
            for a, _ in ents:
                for c, m in fw[a]:
                    for cr, ours in m.items():
                        if cr in w.get(c, ()) and ours not in w[a]: w[a].add(ours); changed = True
        return w
    wide = fixpoint(wide, fwd)
    # wider evidence: the function's own code (its sinks, its arguments passed past a `b`) and forwarding to callees
    # wide by it (least fixed point), except into indirect-call targets and DECOMP_NARROW (decomp C/C++ callers that
    # declare the forwarded parameter 32-bit; tools/audit/wide_callers.py, docs/ABI_AUDIT.md section 40). The alarm
    # chain 0x6592D8 -> 0x664190 a0 -> 0x663EB8 a1 -> 0x663DA8 a1 forwards 147.456 MHz cycle counts that pass 2^31 after
    # 14.6 s; 0x311A10 -> 0x3115B0 a double; 0x6B7968 -> 0x6B81C8 -> 0x65FDD8.
    guard = itaken | set(DECOMP_NARROW)
    old = {a: set(v) for a, v in wide.items()}
    for a in wide:
        if a not in guard: wide[a] = wide[a] | widex[a]
    changed = True
    while changed:
        changed = False
        for a, _ in ents:
            if a in guard: continue
            for c, m in fwd[a] + fwdx[a]:
                for cr, ours in m.items():
                    if cr in wide.get(c, ()) and ours not in wide[a]: wide[a].add(ours); changed = True
    nwx = sum(1 for a in wide if wide[a] != old[a])
    # ---- 64-bit returns (fp-bit doubles come back in ONE 64-bit v0; the translated ABI returned u32). A function
    # returns wide when a caller reads the upper half of its v0 after the call (sd/sq/sdl/sdr, dsrl32/dsra32, or v0
    # passed on as a wide argument of the next call; GCC runtime callees also through 64-bit arithmetic, see GCC_RT), or when it returns, unchanged, the v0 of a callee whose result
    # is read wide (least fixed point over `jal g ... jr ra` with v0 intact, and over tail calls `j g`). mips2c then defines it with a u64 return
    # and keeps the full v0 at direct call sites; 32-bit callers still see the low word (GCC SH-4: u64 in r0:r1).
    wret = {a for a, (_, w, _) in DI64.items() if w and a in wide}; retfrom = {}   # DI64: DImode / DFmode v0
    # GCC runtime (newlib libm 0x673328.., libc, libgcc2; fp-bit 0x688548.. has native softfp rows): `long` / double
    # live in 64-bit registers there, so a v0 upper half that reaches a 64-bit sink through 64-bit bitwise / add / dsll
    # ops, a right shift or a callee-saved copy across later calls is a 64-bit result (__ieee754_acos 0x673328:
    # `jal __ieee754_sqrt 0x6760B0; daddu s4, v0, zero; ... and s4, s4, 0xFFFFFFFF00000000` -> fp-bit, after calls).
    # MW game code does the same arithmetic on 32-bit ints, and decomp C / native callees return 32 bits: this wider
    # evidence (wret_x) only marks callees inside the GCC runtime that sdk_map does not replace. Compares are never
    # evidence (bltz / beq test int results everywhere).
    UPROP = {'and', 'or', 'xor', 'nor', 'daddu', 'dadd', 'dsubu', 'dsub', 'daddiu', 'daddi', 'dsll', 'dsllv', 'movn', 'movz'}
    CSAVED = {'s0', 's1', 's2', 's3', 's4', 's5', 's6', 's7', 'fp', 's8'}
    wret_x = set(); retfrom_x = {}
    for a, end in ents:
        # whole extent (<= 0x10000): newlib _strtod_r reads ratio()'s double v0 at +0x950 (b16: strtod never converged)
        # V: register -> {callee: exact}; exact = an unchanged copy of that callee's v0 since its call (the b112 rule)
        b = a; V = {}; stop = None
        def mark(srcs, strict=True):
            for g, ex in srcs.items(): (wret if ex and strict else wret_x).add(g)
        while b < end:
            mn, ops, t = dec[ix(b)]
            if V:
                if mn in ('sd', 'sdl', 'sdr', 'sq') and ops and ops[0] in V: mark(V[ops[0]])
                if mn in ('dsrl32', 'dsra32') and len(ops) > 1 and ops[1] in V: mark(V[ops[1]])
                if mn in ('dsrl', 'dsra', 'dsrlv', 'dsrav') and len(ops) > 1 and ops[1] in V: mark(V[ops[1]], False)
            if stop is None and mn in ('jal', 'j', 'jr', 'jalr', 'b'): stop = b + 4
            if V and not (mn in STORE or mn in COND or mn in ('b', 'j', 'jal', 'jr', 'jalr') or not ops):
                d, ismem = toks(ops[0])
                if not ismem:
                    d = d[0]
                    if mn in MOVE and len(ops) == 3 and 'zero' in ops[1:]:
                        c = ops[1] if ops[2] == 'zero' else ops[2]
                        if c in V: V[d] = V[c]
                        else: V.pop(d, None)
                    elif mn in UPROP:
                        vals = ops[1:2] if mn in ('dsll', 'dsllv', 'daddiu', 'daddi', 'movn', 'movz') else ops[1:]
                        u = {g: False for r in vals if r in V for g in V[r]}
                        if mn in ('movn', 'movz') and d in V: u.update({g: False for g in V[d]})   # conditional write
                        if u: V[d] = u
                        else: V.pop(d, None)
                    else: V.pop(d, None)
            if b == stop:
                pm, pops, pt = dec[ix(b - 4)]
                if V and pm in ('jal', 'j') and pt is not None:
                    for r in wide.get(pt, ()):
                        if r in V: mark(V[r])
                if V and pm == 'jr' and pops and pops[0] == 'ra' and 'v0' in V:
                    for g, ex in V['v0'].items(): (retfrom if ex else retfrom_x).setdefault(a, set()).add(g)
                if pm == 'j' and pt is not None and (pt in fset or pt in tailset): retfrom.setdefault(a, set()).add(pt)   # tail call
                if pm in ('jal', 'jalr'):
                    V = {r: {g: False for g in x} for r, x in V.items() if r in CSAVED}
                    if pm == 'jal' and pt is not None: V['v0'] = {pt: True}
                elif pm in ('jr', 'j', 'b'): V = {}
                stop = None
            b += 4
    for a, rs in rx.items():   # the same over the control flow (flow64)
        for k, q, g, ex in rs:
            if k == 'ret': (retfrom if ex else retfrom_x).setdefault(a, set()).add(g)
            elif k == 'own' or q in wide.get(k, ()): (wret if ex else wret_x).add(g)
    rt_ok = lambda g: GCC_RT[0] <= g < GCC_RT[1] and g not in excl
    wret |= {g for g in wret_x if rt_ok(g)}
    changed = True
    while changed:
        changed = False
        for a in list(wret):
            for g in retfrom.get(a, ()):
                if g not in wret: wret.add(g); changed = True
            for g in retfrom_x.get(a, ()):
                if g not in wret and rt_ok(g): wret.add(g); changed = True
    # ---- v0 keepers (column 6 'k', docs/ABI_AUDIT.md section 35). The EE leaves v0 alone across a call to code that never
    # writes it (hand-written VU0 leaves such as func_005B6DE8: callers keep a pointer in v0 over the jal); the
    # translated call assigns `r_v0 = callee()` and a translated callee returns its own (zeroed) r_v0. A function keeps
    # v0 when no instruction of its extent writes v0 (syscall: its result), it has no indirect call / non-table computed
    # jump, every call or jump out of its extent (and a fall-through past its end) reaches keepers only, and no target
    # leaves the main text (overlays, unknown code). Greatest fixed point (recursion without a v0 write keeps v0).
    def wv0(mn, ops):
        if mn in ('syscall', '?'): return True
        if mn == 'mtc1' or mn in STORE or mn in COND or mn in ('b', 'j', 'jal', 'jr', 'jalr') or mn.startswith('c.') \
                or (mn.startswith('v') and mn != 'vnop') or (mn in TWO_SRC and len(ops) == 2) or not ops: return False
        d, ismem = toks(ops[0]); return not ismem and 'v0' in d
    nfn = len(addrs)
    def fkv(x): return bisect.bisect_right(addrs, x) - 1
    vown = [False] * nfn; vcal = [set() for _ in range(nfn)]
    for k, a in enumerate(addrs):
        end = addrs[k + 1] if k + 1 < nfn else TEXT_END
        for n in range(ix(a), ix(end)):
            mn, ops, t = dec[n]
            if wv0(mn, ops) or n in jkey: vown[k] = True; break
            if t is not None and (mn == 'jal' or not a <= t < end):
                if tgt_ok(t) and fkv(t) >= 0: vcal[k].add(fkv(t))
                else: vown[k] = True; break
            if mn == 'jr' and ops and toks(ops[0])[0][0] != 'ra' and n + 1 < N:   # jump table: targets outside the extent
                for x in succ[n + 1]:
                    xa = B.BASE + 4 * x
                    if x >= N or not tgt_ok(xa): vown[k] = True
                    elif not a <= xa < end: vcal[k].add(fkv(xa))
        if not vown[k] and end < TEXT_END:   # the extent does not end in an unconditional jump: falls into the next
            e2 = ix(end) - 1
            while e2 > ix(a) and dec[e2][0] == 'nop': e2 -= 1   # alignment padding after the last delay slot
            lm = dec[e2 - 1][0] if e2 - 1 >= ix(a) else '?'
            if lm not in ('j', 'jr', 'b'): vcal[k].add(k + 1)
    vkeep = {k for k in range(nfn) if not vown[k]}
    changed = True
    while changed:
        changed = False
        for k in list(vkeep):
            if any(c not in vkeep for c in vcal[k]): vkeep.discard(k); changed = True
    keepv0 = {addrs[k] for k in vkeep} - wret
    # vtable-slot call sites (ARGMASK_VSITES_OUT, build-xlate/REVIEW.md B53-A): `J <jalr address> <slot>` for every
    # main-text jalr argmask resolves to a slot union, `S <slot> <overlay members 0/1> <member addresses>` per slot. gamelink
    # unions the members' effective column 4 (linked code) and lets mips2c skip dc_mips_argsp where no member reads it.
    if os.environ.get('ARGMASK_VSITES_OUT'):
        used = set(); vl = []
        for n in range(N):
            if dec[n][0] == 'jalr' and isinstance(jkey.get(n), tuple):
                vl.append(f'J {B.BASE + 4 * n:08X} {jkey[n][1]}\n'); used.add(jkey[n][1])
        for k in sorted(used):
            vl.append(f'S {k} {1 if k in slotn else 0} ' + ' '.join(f'{f:08X}' for f in sorted(slotf.get(k, ()))) + '\n')
        # predicted targets (build-xlate/REVIEW.md B55-D): `D <jalr address> <function>` for a `this->slot k` call in a
        # virtual method F (the vptr is loaded from a0 at entry, or from the one register F copies a0 into before any
        # call) when every main-data vtable holding F has the same function at slot k. Only a prediction: mips2c calls
        # it directly when the loaded pointer equals it and keeps the resolve path otherwise.
        fvt = {}; vent = {}
        for v in starts:
            if not TEXT_END <= v < DATA_END: continue
            e = []
            while v + 8 + 4 * len(e) + 4 <= DATA_END and w(v + 8 + 4 * len(e)) in fset: e.append(w(v + 8 + 4 * len(e)))
            vent[v] = e
            for f in e: fvt.setdefault(f, set()).add(v)
        def writes(n, r):
            mn, ops, t = dec[n]
            return bool(ops) and toks(ops[0])[0] == [r] and mn not in STORE and mn not in COND and mn not in ('jr', 'j', 'b')
        def iscall(n): return dec[n][0] in ('jal', 'jalr', 'bal', 'bgezal', 'bltzal', 'syscall')
        def this_reg(fa, fe, k2, y):
            if y == 'a0': return all(not writes(n, 'a0') and not iscall(n) for n in range(ix(fa), k2))
            if y not in ('s0', 's1', 's2', 's3', 's4', 's5', 's6', 's7', 'fp'): return False
            ws = [n for n in range(ix(fa), ix(fe)) if writes(n, y)]
            if len(ws) != 1 or ws[0] >= k2: return False
            mn, ops, t = dec[ws[0]]
            src = [toks(o)[0][0] for o in ops[1:]]
            if not ((mn in ('daddu', 'addu', 'or') and sorted(src) == ['a0', 'zero']) or (mn == 'move' and src == ['a0'])): return False
            return all(not writes(n, 'a0') and not iscall(n) for n in range(ix(fa), ws[0]))
        nd = nu = nnv = 0; import collections
        for n in range(N):
            if dec[n][0] != 'jalr' or not isinstance(jkey.get(n), tuple): continue
            sl = jkey[n][1]; at = B.BASE + 4 * n
            q = bisect.bisect_right(addrs, at) - 1
            if q < 0: continue
            fa = addrs[q]; fe = addrs[q + 1] if q + 1 < len(addrs) else TEXT_END
            k1 = defn(n, toks(dec[n][1][-1])[0][0])
            if k1 is None or dec[k1][0] != 'lw': continue
            m1 = re.fullmatch(r'(-?(?:0x[0-9A-Fa-f]+|\d+))\((\w+)\)', dec[k1][1][1])
            k2 = defn(k1, m1.group(2)) if m1 else None
            if k2 is None or dec[k2][0] != 'lw': continue
            m2 = re.fullmatch(r'(-?(?:0x[0-9A-Fa-f]+|\d+))?\((\w+)\)', dec[k2][1][1])
            if not m2 or not this_reg(fa, fe, k2, m2.group(2)): continue
            if fa not in fvt: nnv += 1; continue
            # the most frequent slot-k function over the vtables holding F (a class that does not override slot k
            # shares its base's entry): exact for a single candidate, a guess otherwise (the guard keeps it exact)
            tg = collections.Counter(vent[v][sl] for v in fvt[fa] if sl < len(vent[v]))
            if tg:
                (g, c), = tg.most_common(1)
                vl.append(f'D {at:08X} {g:08X}\n'); nd += 1; nu += len(tg) == 1
        say(f'argmask: {nd} vtable call sites with a predicted target ({nu} single-candidate; {nnv} this-calls in non-virtual methods)')
        # inline candidates (build-xlate/REVIEW.md B56-L): `I <function> <tail-call target|-> <core>` for every function
        # whose flow up to its first control transfer qualifies (mips2c.inline_core; instructions as bin2asm writes
        # them); gamelink keeps the ones linked as translations of these words
        ni2 = nl2 = 0
        for a in addrs:
            seq = []; n = ix(a)
            while n < N and len(seq) < M.INL_MAX + 12:
                mn, ops, t = dec[n]
                et = (f'func_{t:08X}' if t in fset else None) if mn == 'j' else ('br' if t is not None else None)
                seq.append((mn, list(ops), et)); n += 1
                if mn in M.BRANCH or mn in ('eret', 'syscall', 'break'):
                    if n < N: mn2, ops2, t2 = dec[n]; seq.append((mn2, list(ops2), None if t2 is None else 'br'))
                    break
            q = M.inline_core(f'func_{a:08X}', seq) if seq and seq[-1] is not None and len(seq) >= 2 and seq[-2][0] in ('jr', 'j') else None
            if q:
                vl.append(f'I {a:08X} {q[0][5:] if q[0] else "-"} ' + '|'.join(f'{mn} {", ".join(o)}'.rstrip() for mn, o in q[1]) + '\n')
                ni2 += 1; nl2 += q[0] is None
        say(f'argmask: {ni2} inline candidates ({nl2} leaves, {ni2 - nl2} tail-call thunks)')
        # tail calls (build-xlate/REVIEW.md B56-S): `T <function> <target>` for every `j G` to a function entry that leaves
        # with the frame popped (no own frame, or `addiu sp, sp, +N` in the jump's block or delay slot): on MIPS G then
        # reads its stack args from the caller's outgoing area; `R <function>` for a computed `jr` (not ra) leaving the
        # same way. gamelink sets column 4 of such a function when a target reads its stack args (fixpoint), so the
        # caller's dc_mips_argsp is fresh where mips2c forwards it (a tail call at the entry sp publishes the entry value)
        ents = sorted(fset | set(tails)); nt2 = nr2 = 0
        for n in range(N):
            mn, ops, t = dec[n]
            if not (mn == 'j' and t is not None and (t in fset or t in tails) or mn == 'jr' and ops and ops[0] != 'ra'): continue
            b = B.BASE + 4 * n; f = ents[bisect.bisect_right(ents, b) - 1] if b >= ents[0] else None
            if f is None or f == t: continue
            pop = n + 1 < N and dec[n + 1][0] in ('addiu', 'daddiu') and dec[n + 1][1][:2] == ['sp', 'sp'] and M.num(dec[n + 1][1][2]) > 0
            k = n - 1
            while not pop and k >= ix(f) and dec[k][0] not in M.BRANCH and dec[k][0] not in ('jr', 'j', 'jal', 'jalr', 'eret', 'syscall', 'break'):
                if dec[k][0] in ('addiu', 'daddiu') and dec[k][1][:2] == ['sp', 'sp']:
                    pop = M.num(dec[k][1][2]) > 0; break
                k -= 1
            if not pop and not any(dec[k2][0] in ('addiu', 'daddiu') and dec[k2][1][:2] == ['sp', 'sp'] for k2 in range(ix(f), n + 2)): pop = True
            if not pop: continue
            if mn == 'j': vl.append(f'T {f:08X} {t:08X}\n'); nt2 += 1
            else: vl.append(f'R {f:08X}\n'); nr2 += 1
        say(f'argmask: {nt2} tail calls / {nr2} computed tail jumps at the entry sp')
        vsites = ''.join(vl)
    # column 4 of the rows (tail-call entries: the same rule up to the next inventory start, mips2c's callee guard checks it)
    ina = [0 if a in excl else inargs(k, a) for k, a in enumerate(addrs)]
    for t in tails:
        k = bisect.bisect_right(addrs, t); ina.append(inargs(None, t, min(addrs[k] if k < len(addrs) else TEXT_END, t + 0x10000)))
    S.update(wide=wide, wret=wret, keepv0=keepv0, nwx=nwx, tails=tails, ina=ina, vsites=vsites)
    return chains(S)

def chains(S):
    """S over runs of instructions instead of single ones: n + 1 joins n when it is its only successor and n its only predecessor,
    and nothing asks for the value at n + 1 itself. The numbering keeps the order (main text, pseudo nodes, overlays), so a call's
    delay slot, the end of its run, still stands right in front of its return point. A quarter of the nodes is left."""
    total, N, succ, preds, use, dfn, jds = (S[x] for x in ('total', 'N', 'succ', 'preds', 'use', 'dfn', 'jds'))
    def ix(a): return (a - B.BASE) >> 2
    head = bytearray(total)
    for n in range(N, N + 2 + S['nslot']): head[n] = 1
    for l in (map(ix, S['addrs']), map(ix, S['tails']), S['ent'], S['ovn'], (x for _, x, _ in S['rets']), (s for c in S['cnodes'].values() for s in c)):
        for n in l: head[n] = 1
    new = [0] * total; starts = []
    for n in range(total):
        if not n or head[n] or len(succ[n - 1]) != 1 or succ[n - 1][0] != n or len(preds[n]) != 1: starts.append(n)
        new[n] = len(starts) - 1
    m = len(starts); u2 = [0] * m; d2 = [0] * m; s2 = [()] * m; j2 = bytearray(m); starts.append(total)
    for i in range(m):
        u = d = 0
        for n in range(starts[i], starts[i + 1]): u |= use[n] & ~d; d |= dfn[n]
        u2[i] = u; d2[i] = d; s2[i] = tuple(new[x] for x in succ[n]); j2[i] = jds[n]
    p2 = [[] for _ in range(m)]
    for i in range(m):
        for x in s2[i]: p2[x].append(i)
    ky = lambda k: k if k[0] == 'm' else ('o', new[k[1]])
    S.update(total=m, N=new[N], use=u2, dfn=d2, succ=s2, preds=p2, jds=j2, own=[S['own'][n] for n in starts[:-1]] if S['own'] else [],
             pos={a: new[ix(a)] for a in S['addrs'] + S['tails']}, rds={new[d]: {new[x] for x in xs} for d, xs in S['rds'].items()},
             rets=[(new[d], new[x]) for d, x, _ in S['rets']], retmask={(new[d], new[x]): v for (d, x), v in S['retmask'].items()},
             ovn={new[n]: v for n, v in S['ovn'].items()}, cnodes={new[d]: tuple(new[x] for x in c) for d, c in S['cnodes'].items()},
             odep={ky(k): v for k, v in S['odep'].items()}, ocb={ky(k): v for k, v in S['ocb'].items()},
             slotn={k: {new[n] for n in v} for k, v in S['slotn'].items()}, ent=[new[n] for n in S['ent']], owner={new[n]: k for n, k in S['owner'].items()})
    return S

def static_cached(sdk, fa):
    import marshal, zlib
    p = os.environ.get('ARGMASK_STATIC')
    if not p: return static(sdk, fa)
    try:
        with open(p, 'rb') as f: S = marshal.loads(zlib.decompress(f.read()))
        os.utime(p); return S
    except Exception: pass   # none yet, or a damaged one
    S = static(sdk, fa); d = os.path.dirname(p); os.makedirs(d, exist_ok=True); t = f'{p}.{os.getpid()}.tmp'
    with open(t, 'wb') as f: f.write(zlib.compress(marshal.dumps(S), 1))
    os.replace(t, p)
    for x in sorted((os.path.join(d, x) for x in os.listdir(d) if x.endswith('.bin')), key=os.path.getmtime)[:-4]: os.remove(x)
    return S

def main():
    out, sdk, fa = sys.argv[1], sys.argv[2], sys.argv[3]
    import bisect, gc
    gc.disable()   # millions of small tuples and nothing cyclic: the collector would only walk them again and again
    S = static_cached(sdk, fa)
    (addrs, excl, N, total, nslot, slotf, slotn, use, dfn, succ, preds, jds, rets, nt, nstarts, novl, ntn, onodes, pos,
     own, rds, retmask, kmd, inh, nhand, md, oin, odep, ocb, ovn, cnodes, gent, unk, giv,
     owner, msgs, wide, wret, keepv0, nwx, tails, ina, vsites) = (S[x] for x in (
        'addrs excl N total nslot slotf slotn use dfn succ preds jds rets nt nstarts novl ntn onodes pos '
        'own rds retmask kmd inh nhand md oin odep ocb ovn cnodes ent unk giv '
        'owner msgs wide wret keepv0 nwx tails ina vsites').split())
    fset = set(addrs); given = None; MDOUT = os.environ.get('ARGMASK_MAYDEF_OUT')
    FULLNODE = N; CBNODE = N + 1; SLOT0 = N + 2; OVB = SLOT0 + nslot
    ix = pos.__getitem__   # address -> node
    def fk(a): return bisect.bisect_right(addrs, a) - 1
    def code(x): return not N <= x < OVB
    # ---- ARGMASK_FIXED=<file of `func_XXXXXXXX ni nf`>: functions the link defines natively (decomp C/C++ with a
    # prototype, SDK aliases; written by tools/gamelink.py, ARGMASK_FIXED_TXT). What runs when such an address is CALLED
    # reads exactly that row of the translated register file and nothing else (its own calls are native). Liveness
    # only (the worklist below): every call edge to the entry (jal / j delay slot, vtable-slot and callback unions) goes
    # to a proxy node holding the row. The entry's own node keeps the MIPS body, so its row (min'd with the prototype by
    # gamelink) and any other flow into that address (fall-through, branch, a call's return point) stay the original's
    # liveness. May-def, 64-bit and v0 analyses keep the unmodified graph.
    fixed = {}
    if os.environ.get('ARGMASK_FIXED'):
        for l in open(os.environ['ARGMASK_FIXED']):
            q = l.split()
            if len(q) >= 3 and q[0].startswith('func_') and int(q[0][5:], 16) in fset: fixed[int(q[0][5:], 16)] = (int(q[1]), int(q[2]))
    for m in msgs: print(m)
    if MDOUT:   # the may-def file (column 3, `given`): static() has the original's side, here the natives of the link come in
            nf = len(addrs)
            for k, a in enumerate(addrs):
                if a in fixed:   # native: reads its prototype
                    oin[k] = bits(ARGI[:fixed[a][0]] + ARGF[:fixed[a][1]]); odep.pop(('m', k), None); ocb.pop(('m', k), None)
            sm = dict(ocb)   # slot-union value of a member that tail-jumps through a non-vtable pointer
            sown = [0] * nslot; ch = True
            while ch:   # a this-adjusting thunk (`jr` through slot N) reads what slot N's members read: least fixed point
                ch = False
                for k in range(nslot):
                    v = 0
                    for f in slotf.get(k, ()): v |= sm.get(('m', fk(f)), oin[fk(f)]) if fk(f) >= 0 and addrs[fk(f)] == f else FULL
                    for n in slotn.get(k, ()): v |= sm.get(('o', n), ovn[n])
                    if v != sown[k]: sown[k] = v; ch = True
                for key, ks in odep.items():
                    v = 0
                    for k in ks: v |= sown[k]
                    if key in sm:
                        if sm[key] | v != sm[key]: sm[key] |= v; ch = True
                    elif key[0] == 'm' and oin[key[1]] | v != oin[key[1]]: oin[key[1]] |= v; ch = True
                    elif key[0] == 'o' and key[1] in ovn and ovn[key[1]] | v != ovn[key[1]]: ovn[key[1]] |= v; ch = True
            # Forwarding (docs/ABI_AUDIT.md section 43): own[] reads nothing at a call, so a register passed on unread
            # into a call was missing although the callee reads it. func_004CFE60 hands its entry f12 over
            # func_004CE7C0 (which leaves it alone) to func_0016F6D0 -> 0x1F9670 -> 0x517FD0 `mul.s f0, f0, f12`; E1
            # dropped it where the may-def rule passed it. Column 3 now also holds, for each call in the own flow, what
            # that call reads at its target minus what is defined on every path from the entry to it (Y: backward
            # liveness over the own graph, the call's delay slot first). Read at the target: the callee's column 3
            # (ARGMASK_FIXED: its prototype; SDK alias: FULL), an overlay entry's own column 3, a vtable-slot call the
            # slot row; FULL for any other computed call, a call out of the text or into the middle of a function. One
            # least fixed point over Y, column 3 and the slot rows (rows and slot unions only grow).
            fix0 = {k for k, a in enumerate(addrs) if a in fixed or a in excl}
            b0 = {('m', k): oin[k] for k in range(nf)}; b0.update((('o', n), v) for n, v in ovn.items())
            s0 = dict(sm); sF = list(sown); col = dict(b0); Y = [0] * total
            ent = {ix(a): ('m', k) for k, a in enumerate(addrs)}; ent.update((n, ('o', n)) for n in ovn)
            def enode(key): return ix(addrs[key[1]]) if key[0] == 'm' else key[1]
            def colv(key, memb=False):   # column 3 of an entry; memb: its slot-union value (s0: own reads only)
                if key[0] == 'm' and key[1] in fix0: return b0[key]
                v = (s0[key] if memb and key in s0 else b0[key]) | Y[enode(key)]
                for k in odep.get(key, ()): v |= sF[k]
                return v & FULL
            mslot = {}; dep = {}; cal = {}; ssite = {}
            for k in range(nslot):
                for f in slotf.get(k, ()):
                    if fk(f) >= 0 and addrs[fk(f)] == f: mslot.setdefault(('m', fk(f)), []).append(k)
                for n in slotn.get(k, ()): mslot.setdefault(('o', n), []).append(k)
            for key, ks in odep.items():
                for k in ks: dep.setdefault(k, []).append(key)
            for d, cn in cnodes.items():
                for s in cn:
                    if s in ent: cal.setdefault(s, []).append(d)
                    elif SLOT0 <= s < OVB: ssite.setdefault(s - SLOT0, []).append(d)
            def cread(d):
                v = 0
                for s in cnodes[d]:
                    if s in ent: v |= col[ent[s]]
                    elif SLOT0 <= s < OVB: v |= sF[s - SLOT0]
                    else: return FULL   # FULLNODE, CBNODE (computed non-slot call), the middle of a main function
                return v
            work = list(cnodes); inw = bytearray(total); dirty = set()
            for d in work: inw[d] = 1
            while work or dirty:
                while work:
                    n = work.pop(); inw[n] = 0
                    o = cread(n) if n in cnodes else 0
                    for s in (rds[n] if n in rds else succ[n]):
                        if code(s): o |= Y[s]
                    v = o & ~dfn[n] & FULL
                    if v != Y[n]:
                        Y[n] = v
                        if n in ent: dirty.add(ent[n])
                        for p in preds[n]:
                            if code(p) and not inw[p] and (p not in rds or n in rds[p]): inw[p] = 1; work.append(p)
                while dirty:
                    key = dirty.pop(); v = colv(key)
                    if v != col[key]:
                        col[key] = v
                        for d in cal.get(enode(key), ()):
                            if not inw[d]: inw[d] = 1; work.append(d)
                    for k in mslot.get(key, ()):
                        v = sF[k] | colv(key, True)
                        if v != sF[k]:
                            sF[k] = v; dirty.update(dep.get(k, ()))
                            for d in ssite.get(k, ()):
                                if not inw[d]: inw[d] = 1; work.append(d)
            nfw = sum(1 for k in range(nf) if col[('m', k)] != oin[k]); nsw = sum(1 for k in range(nslot) if sF[k] != sown[k])
            oin = [col[('m', k)] for k in range(nf)]; sown = sF
            print(f'argmask: column 3 forwarding: {nfw} of {nf} functions and {nsw} of {nslot} slot rows read more through their calls')
            if os.environ.get('ARGMASK_DEBUG'):
                for k in range(nslot):
                    fm = sorted(f for f in slotf.get(k, ()) if not (fk(f) >= 0 and addrs[fk(f)] == f) or oin[fk(f)] == FULL)
                    print(f'slot {k}: {sown[k]:04x}; FULL members {len(fm)} main ({" ".join(f"{f:08X}{chr(33) if f in excl else chr(64) if f in fixed else chr(32)}" for f in fm[:12])}), '
                          f'{sum(1 for n in slotn.get(k, ()) if ovn[n] == FULL)} of {len(slotn.get(k, ()))} overlay')
            # ---- the rows follow what mips2c passes on (E1, docs/ABI_AUDIT.md section 46). A value an argument register
            # holds before a call reaches a later call only when that callee reads it (Y: column 3) or the function's own
            # code reads it after the call (own); in a function with such an own read (E1X: hand-written code) all the
            # call cannot write stays. So a return edge keeps just that, for the liveness below and for `given`.
            for (d, x), m, h in zip(rets, kmd, inh):
                k = own[x] | (~m if h else Y[x] & ~m)
                retmask[(d, x)] = retmask.get((d, x), 0) | (k & FULL)
            retmask = {k: v | ~FULL for k, v in retmask.items()}
            # reads: at an entry, what the function's own code or a direct callee it hands the register on to reads
            rdn = [0] * total; ecol = {n: own[n] & FULL for n in gent}; users = {}
            for a, (ni, nf2) in fixed.items(): ecol[ix(a)] |= bits(ARGI[:ni] + ARGF[:nf2])
            for d, cn in cnodes.items():
                for x in cn:
                    if code(x): users.setdefault(x, []).append(d)
            work = list(cnodes); inw = bytearray(total)
            for n in work: inw[n] = 1
            while work:
                n = work.pop(); inw[n] = 0
                o = 0
                for x in cnodes.get(n, ()): o |= FULL if x == FULLNODE else ecol[x] | rdn[x] if code(x) else 0
                for x in (rds[n] if n in rds else succ[n]):
                    if code(x): o |= rdn[x]
                v = o & ~dfn[n] & FULL
                if v != rdn[n]:
                    rdn[n] = v
                    for q in preds[n]:
                        if code(q) and not inw[q] and (q not in rds or n in rds[q]): inw[q] = 1; work.append(q)
                    for q in users.get(n, ()):
                        if not inw[q]: inw[q] = 1; work.append(q)
            given = {n: FULL if owner[n] in unk else giv[owner[n]] | ecol[n] | rdn[n] for n in gent}
            print(f'argmask: given: {nhand} functions read an argument register after a call; {len(unk)} entries without a call site; '
                  f'{sum(1 for a in addrs if given[ix(a)] == FULL)} of {len(addrs)} functions given everything')
            with open(MDOUT, 'w') as fh:
                for k, a in enumerate(addrs): fh.write(f'func_{a:08X} {md[k]:04x} {oin[k]:04x}{" f" if a in fixed else ""} g{given[ix(a)]:04x}\n')
                for k in range(nslot): fh.write(f'slot{k} ffff {sown[k]:04x}\n')
    # ---- ARGMASK_FIXED: liveness graph with the call edges to fixed entries redirected to their proxy nodes
    lpreds, luse, ldfn, ltot, nred = preds, use, dfn, total, 0
    if fixed:
        prox = {}
        luse = list(use); ldfn = list(dfn); moved = {}
        for a, (ni, nf) in sorted(fixed.items()):
            prox[ix(a)] = len(luse); luse.append(bits(ARGI[:ni] + ARGF[:nf])); ldfn.append(0)
        for p in sorted({p for x in prox for p in preds[x]}):
            if CBNODE <= p < OVB: call = True                       # callback / vtable-slot unions: calls
            elif jds[p]: call = True   # delay slot of a direct call / jump
            else: call = False
            if not call: continue
            for x in succ[p]:   # p + 1: a jal's return point
                if x in prox and x != p + 1: nred += 1; moved.setdefault(x, set()).add(p)
        ltot = len(luse); lpreds = preds + [[] for _ in range(ltot - total)]
        for x, ps in moved.items():
            lpreds[x] = [p for p in preds[x] if p not in ps]; lpreds[prox[x]].extend(ps)
    # ---- worklist least fixed point: live[n] = use[n] | (what its successors read, less what n defines). A changed node hands its value to
    # its predecessors; asking each predecessor for all its successors again took two minutes (the slot unions have thousands)
    live = list(luse); work = [n for n in range(ltot) if live[n]]; inw = bytearray(ltot)
    for n in work: inw[n] = 1
    while work:
        n = work.pop(); inw[n] = 0; v = live[n]
        for p in lpreds[n]:
            o = v & ~ldfn[p]
            if o & ~live[p]:
                x = live[p] | o & retmask.get((p, n), -1)
                if x != live[p]:
                    live[p] = x
                    if not inw[p]: inw[p] = 1; work.append(p)
    def counts(m):
        return (max([i + 1 for i in range(8) if m >> i & 1] + [0]), max([i + 1 for i in range(8) if m >> (8 + i) & 1] + [0]))
    lines = []; si = sf = full = 0
    for k, a in enumerate(addrs):
        lv = live[ix(a)] & (given[ix(a)] if given else FULL)
        ni, nf = counts(lv); si += ni; sf += nf; full += lv == FULL
        if a in excl: continue
        wd = ','.join(r for r in ARGI[:ni] if r in wide[a]) or '-'
        lines.append(f'func_{a:08X} {ni} {nf} {ina[k]} {wd}' + (' w' if a in wret else ' k' if a in keepv0 else '') + '\n')
    # tail-call entries: bin2asm ends a function at a `j` that leaves it forward (find_end: tail call out of the
    # function) and gamelink generates func_<t> on demand, so a `j` target outside the inventory can be a separate
    # translated function. Without a row it is defined and called with 8+8. Every such target gets its node's
    # liveness as row (the callers' rows already flow through it; a target that stays a label in its function is an
    # unused name). Column 4 keeps the row-less rule (dc_mips_argsp published); columns 5-6 come from the scans above.
    for j, t in enumerate(tails):
        ni, nf = counts(live[ix(t)])
        wd = ','.join(r for r in ARGI[:ni] if r in wide[t]) or '-'   # columns 5-6: scanned like inventory entries
        lines.append(f'func_{t:08X} {ni} {nf} {ina[len(addrs) + j]} {wd}'
                     + (' w' if t in wret else '') + '\n')
    if vsites is not None:
        with open(os.environ['ARGMASK_VSITES_OUT'], 'w') as fh: fh.write(vsites)
    txt = ''.join(lines)
    if not os.path.exists(out) or open(out).read() != txt: open(out, 'w').write(txt)
    print(f'argmask: {sum(1 for a in addrs if wide[a])} functions take 64-bit register arguments ({nwx} by the wider evidence); {len(wret & set(addrs))} return 64-bit v0; '
          f'{len(keepv0 - excl)} keep v0')
    print(f'argmask: {len(addrs)} functions, avg {si / len(addrs):.2f} int + {sf / len(addrs):.2f} float args (was 8+8), '
          f'{full} all-live; jalr unknown/vtable {nt[0]}/{nt[1]}, jr table/other {nt[2]}/{nt[3]}; {nstarts} vtables; '
          f'{novl} overlays ({onodes} nodes): {len(slotn)} of {nslot} vtable slots reach overlay code, {ntn} overlay entries address-taken'
          + ('; ARGMASK_CLOBBER' if CLOBBER else '') + (f'; {len(fixed)} fixed rows, {nred} call edges to them' if fixed else '') + (f'; {len(tails)} tail-call entries' if tails else ''))

if __name__ == '__main__':
    main()
