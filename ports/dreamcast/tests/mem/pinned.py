#!/usr/bin/env python3
"""Pinned-resident code set for COLD=1 (docs/MEMORY_FIT.md section 8): game code that must never be paged out.

A dc_cold page-in blocks the faulting thread on the dc_disc reader. That is fatal (or a deadlock) when the fault
happens with SH-4 interrupts masked (ps2_di / mtc0 Status regions: no sync fill), on the disc reader thread, or
inside an emulated interrupt handler (the intc dispatcher thread would block half-way through a handler while the
interrupted EE thread runs on). This tool computes, from the ORIGINAL MIPS code (translated and decompiled game
functions keep its call structure 1:1), the closure of:
  intc   handlers passed to AddIntcHandler / AddDmacHandler / AddSbusIntcHandler / SetCPUTimerHandler, alarm
         callbacks (SetAlarm / iSetAlarm), sceSifCallRpc end functions (run by dc_sifrpc.c), and every function
         such a handler calls;
  masked every function with code that may run with interrupts masked: contains `di` / `mtc0 $12`, or is
         called (directly or transitively) from a call site where the interrupt state may be masked (forward
         dataflow over each function's CFG with per-function summaries: a call to a function that may return
         masked, e.g. a DI wrapper or a CRI lock, masks the rest of the caller until an `ei` / unmask call).
Edges: jal / j (tail call) targets; jalr through a vtable slot (t9 = *(*(x+a)+slot)) -> every function at that
slot offset in every vtable of the original data image (conservative); jalr through a static pointer / table ->
the words there; jalr through a struct field (t9 = *(x+off)) -> every function constant stored at field offset
`off` anywhere in the code (approximate: data-initialised fields are not seen; such sites are reported).
The dc_disc reader / adxf worker / sound RPC threads run no game code (no mips_resolve calls in dc_disc.c,
cri_adxf_dc.c, dc_rpc_sound.c, dc_adx.c), so they add no roots.
Mapping to the link: game_funcs[] (PS2 address -> SH-4 entry) and nm -S of the linked ELF; functions replaced by
native platform code (src/game/sdk_map.txt dc_*) are not in game_funcs and are resident anyway.
SH-4 level supplement: every 32-bit literal inside a pinned linked function that is another game function's SH-4
entry (translated direct calls go through such literals) is added too, to a fixed point.

usage: pinned.py ELF OUT.txt [--report OUT.tsv] [--hot HOT.txt]   (run from ports/dreamcast; ELF = build-snap/unleashed.elf)
"""
import os, struct, subprocess, sys
from collections import defaultdict

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, '..', '..', '..', '..'))
ORIG = open(os.path.join(REPO, 'orig', 'SLUS_218.46'), 'rb').read()
BASE, FOFF = 0x000D0000, 0x200
TEXT_HI = 0x006FF1E0
DATA_LO, DATA_HI = 0x006FF200, 0x009A6980
SIFCALLRPC = 0x0065C330
PTMF_SCALL = 0x0053A030
GP = 0x00877F70                      # SLUS .reginfo gp (crt0: move gp, a0 = 0x877F70)
absstore = None                      # absolute address -> function constants stored there (main fills)

def word(a):
    o = FOFF + a - BASE
    if a & 3 or a < BASE or o + 4 > len(ORIG): return None
    return struct.unpack_from('<I', ORIG, o)[0]

def s16(x): return x - 0x10000 if x & 0x8000 else x

# ---------------------------------------------------------------- functions
def load_funcs():
    fs = {}
    for l in open(os.path.join(REPO, 'analysis', 'functions', 'inventory.tsv')).read().splitlines()[1:]:
        p = l.split('\t')
        if p[0] != 'SLUS_218.46': continue
        a, n = int(p[1], 16), int(p[2])
        if a < TEXT_HI and n > 0: fs[a] = (n, p[4])
    return fs

# syscall number per stub (addiu v1,zero,N ; syscall ; jr ra) -> name of the kernel call
SC_HANDLER_ARG = {0x10: 1, 0x12: 1, 0x0A: 1, -0x0A: 1, 0x6C: 0, -0x6C: 0,           # Add*Handler(cause, h), SetCPUTimerHandler(h)
                  0x18: 1, -0x18: 1, 0x1E: 1, 0xFC: 1, -0xFC: 1, -0xFD: 1, -0xFE: 1}   # (i)SetAlarm(ticks, cb, arg)

def stub_syscall(a, n):
    if n > 24: return None
    w0, w1 = word(a), word(a + 4)
    if w0 is None or w1 != 0x0000000C: return None
    if (w0 >> 16) == 0x2403: return s16(w0 & 0xFFFF)          # addiu v1, zero, N
    return None

# ---------------------------------------------------------------- per-function decode
BR_RS_RT = {4, 5, 0x14, 0x15}
BR_RS = {6, 7, 0x16, 0x17}
WRITE_RT = {0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x18, 0x19, 0x1A, 0x1B, 0x1E,
            0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x37}
STORES = {0x28, 0x29, 0x2B, 0x3F, 0x1F, 0x2A, 0x2E, 0x2C, 0x2D}

class F:
    __slots__ = ('a', 'n', 'ins', 'calls', 'tails', 'ind', 'di', 'ei', 'mtc0', 'succ', 'callat', 'exits', 'jrsw', 'setters', 'jrt')

def decode(a, n, fstarts, fieldstore, consts_out):
    f = F(); f.a, f.n = a, n
    cnt = n // 4
    f.ins = [word(a + 4 * i) or 0 for i in range(cnt)]
    f.calls, f.tails, f.ind = [], [], []          # (index, target) ; (index, kind, key)
    f.di, f.ei, f.mtc0 = set(), set(), set()
    f.callat = {}                                 # index of a call (jal/jalr) -> list of targets ('d',t) / ('i',kind,key)
    f.exits, f.jrsw, f.jrt = [], False, {}
    targets = set()
    for i, w in enumerate(f.ins):
        op = w >> 26
        if op in BR_RS_RT or op in BR_RS or (op == 1 and ((w >> 16) & 31) in (0, 1, 2, 3, 0x10, 0x11, 0x12, 0x13)) \
           or (op in (0x11, 0x12) and ((w >> 21) & 31) == 8):
            targets.add(i + 1 + s16(w & 0xFFFF))
        elif op == 2:
            t = ((a + 4 * i) & 0xF0000000) | ((w & 0x3FFFFFF) << 2)
            if a <= t < a + n: targets.add((t - a) // 4)
    # constant / load-shape tracking (linear, reset at branch targets; a0-a3 known as arguments until the first label)
    f.setters = []
    regs = {4: ('arg', 0), 5: ('arg', 1), 6: ('arg', 2), 7: ('arg', 3), 28: ('c', GP)}
    def val(r): return ('c', 0) if r == 0 else regs.get(r)
    def setr(r, v):
        if r: regs[r] = v if v is not None else None
    for i, w in enumerate(f.ins):
        if i in targets: regs = {28: ('c', GP)}
        op, rs, rt, rd, fn = w >> 26, (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31, w & 63
        imm = w & 0xFFFF
        if w == 0x42000039: f.di.add(i)
        elif w == 0x42000038: f.ei.add(i)
        elif op == 0x10 and rs == 4 and rd == 12: f.mtc0.add(i)
        if op == 3:                                # jal: delay slot runs first
            t = ((a + 4 * i) & 0xF0000000) | ((w & 0x3FFFFFF) << 2)
            dregs = dict(regs); step(f.ins[i + 1] if i + 1 < cnt else 0, dregs, a, fstarts, fieldstore, consts_out, f)
            f.calls.append((i, t, dregs)); f.callat[i] = [('d', t)]
        elif op == 2:
            t = ((a + 4 * i) & 0xF0000000) | ((w & 0x3FFFFFF) << 2)
            if not (a <= t < a + n): f.tails.append((i, t)); f.callat[i] = [('d', t)]
        elif op == 0 and fn in (8, 9):             # jr / jalr
            v = val(rs)
            if fn == 8 and rs == 31: f.exits.append(i)
            else:
                k = classify(v)
                tg = []
                if fn == 8 and k[0] == 'tab':              # MW switch: jr through a table of code addresses in this function
                    p = k[1]
                    while len(tg) < 1024:
                        x = word(p)
                        if x is None or not (a <= x < a + n) or x & 3: break
                        tg.append((x - a) // 4); p += 4
                if tg: f.jrt[i] = tg
                elif fn == 8 and k[0] in ('unk', 'tab'): f.jrsw = True   # unresolved computed jump: any instruction
                else:
                    f.ind.append((i, k)); f.callat[i] = [('i',) + k]
                    if fn == 8: f.tails.append((i, None))
        step(w, regs, a, fstarts, fieldstore, consts_out, f)
    return f

def classify(v):
    if v is None: return ('unk', 0)
    if v[0] == 'c': return ('const', v[1])
    if v[0] == 'ld':
        b, off = v[1], v[2]
        if b is not None and b[0] == 'ld': return ('vslot', off)
        if b is not None and b[0] == 'c': return ('ptr', b[1] + off)
        if b is not None and b[0] == 'tab': return ('tab', b[1] + off)
        return ('field', off)
    return ('unk', 0)

def step(w, regs, a, fstarts, fieldstore, consts_out, f=None):
    op, rs, rt, rd, fn = w >> 26, (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31, w & 63
    imm = w & 0xFFFF
    def val(r): return ('c', 0) if r == 0 else regs.get(r)
    def setr(r, v):
        if r: regs[r] = v
    if op == 0x0F: setr(rt, ('c', imm << 16)); return
    if op in (0x09, 0x19, 0x08, 0x18):
        v = val(rs)
        if v and v[0] == 'c':
            c = (v[1] + s16(imm)) & 0xFFFFFFFF; setr(rt, ('c', c))
            if c in fstarts: consts_out.add(c)
        else: setr(rt, None)
        return
    if op == 0x0D:
        v = val(rs)
        if v and v[0] == 'c':
            c = v[1] | imm; setr(rt, ('c', c))
            if c in fstarts: consts_out.add(c)
        else: setr(rt, None)
        return
    if op in (0x23, 0x27):                         # lw / lwu: remember the load shape
        b = val(rs)
        setr(rt, ('ld', b, s16(imm))); return
    if op in STORES:
        v, b = val(rt), val(rs)
        if op in (0x2B, 0x3F, 0x1F) and v:
            if b and b[0] == 'c':                      # absolute (incl. gp-relative) store
                ad = (b[1] + s16(imm)) & 0xFFFFFFFF
                if v[0] == 'c' and v[1] in fstarts: absstore[ad].add(v[1])
                elif v[0] == 'arg' and f is not None: f.setters.append((v[1], ad))   # setter(fn): *ad = argN
            elif v[0] == 'c' and v[1] in fstarts: fieldstore[s16(imm)].add(v[1])
        return
    if op in WRITE_RT: setr(rt, None); return
    if op == 0:
        if fn in (0x21, 0x2D, 0x25, 0x20):         # addu / daddu / or / add
            x, y = val(rs), val(rt)
            if x == ('c', 0): setr(rd, y)
            elif y == ('c', 0): setr(rd, x)
            elif x and y and x[0] == 'c' and y[0] == 'c': setr(rd, ('c', (x[1] + y[1]) & 0xFFFFFFFF))
            elif x and x[0] == 'c': setr(rd, ('tab', x[1]))
            elif y and y[0] == 'c': setr(rd, ('tab', y[1]))
            else: setr(rd, None)
            return
        if fn in (8, 0x0C, 0x0D, 0x18, 0x19, 0x1A, 0x1B, 0x10, 0x12, 0x11, 0x13):
            if fn == 9: setr(rd, None)
            return
        setr(rd, None); return
    if op == 0x1C: setr(rd, None); return          # MMI
    if op == 0x10 and rs == 0: setr(rt, None); return   # mfc0
    if op in (0x11, 0x12) and rs in (0, 1, 2): setr(rt, None); return   # mfc1/dmfc1/cfc1, qmfc2/cfc2
    if op == 3: setr(31, None)

# ---------------------------------------------------------------- CFG + interrupt-mask dataflow
def is_branch(w):
    op = w >> 26
    return op in BR_RS_RT or op in BR_RS or (op == 1 and ((w >> 16) & 31) in (0, 1, 2, 3, 0x10, 0x11, 0x12, 0x13)) \
        or (op in (0x11, 0x12) and ((w >> 21) & 31) == 8)

def dests(w):
    """GPRs written by instruction w (over-approximation is safe: it only forgets facts)"""
    op, rs, rt, rd, fn = w >> 26, (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31, w & 63
    if op == 0:
        if fn in (8, 0x0C, 0x0D, 0x0F, 0x18, 0x19, 0x1A, 0x1B, 0x11, 0x13, 0x1C, 0x1D, 0x1E, 0x1F) or (0x30 <= fn <= 0x36): return ()
        return (rd,)
    if op == 3: return (31,)
    if op == 1: return (31,) if rt in (0x10, 0x11, 0x12, 0x13) else ()
    if op in WRITE_RT or op == 0x1E: return (rt,)
    if op == 0x1C: return (rd,)
    if op == 0x10 and rs == 0: return (rt,)
    if op in (0x11, 0x12) and rs in (0, 1, 2): return (rt,)
    return ()

CALLER_SAVED = tuple(range(1, 16)) + (24, 25, 31)
MAXST = 16

def _get(tr, loc):
    for l, v in tr:
        if l == loc: return v
    return None
def _set(tr, loc, v):
    t = tuple(x for x in tr if x[0] != loc)
    return tuple(sorted(t + ((loc, v),), key=repr)) if v is not None else t

def transfer(w, st):
    """one instruction on state (masked, truth). truth: ((loc, (kind, bool)), ...), loc = reg or ('sp', off);
    kind 'S' = Status snapshot (EIE == bool), 'T' = value nonzero iff bool."""
    m, tr = st
    op, rs, rt, rd, fn, imm = w >> 26, (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31, w & 63, w & 0xFFFF
    if w == 0x42000039: return (True, tr)
    if w == 0x42000038: return (False, tr)
    if op == 0x10 and rs == 4 and rd == 12: return (True, _set(tr, ('st',), None))   # mtc0 Status: may mask (unknown value)
    if op == 0x10 and rs == 0 and rd == 12: return (m, _set(tr, rt, ('S', not m)))  # mfc0 rt, Status
    if op in (0x2B, 0x3F, 0x1F) and rs == 29:                                        # sw/sd/sq rt, off(sp)
        return (m, _set(tr, ('sp', s16(imm)), _get(tr, rt) if rt else None))
    if op in STORES and rs == 29: return (m, _set(tr, ('sp', s16(imm)), None))
    if op in (0x23, 0x27, 0x37, 0x1E) and rs == 29: return (m, _set(tr, rt, _get(tr, ('sp', s16(imm)))))
    if op == 0:
        x = ('T', False) if rs == 0 else _get(tr, rs)                                  # $zero: known zero
        y = ('T', False) if rt == 0 else _get(tr, rt)
        if fn in (0x21, 0x2D, 0x25, 0x20, 0x2C):                                     # addu/daddu/or/add/dadd
            v = x if rt == 0 else y if rs == 0 else None
            return (m, _set(tr, rd, v))
        if fn == 0x24:                                                               # and: Status & EIE
            v = ('T', x[1]) if x and x[0] == 'S' else ('T', y[1]) if y and y[0] == 'S' else None
            return (m, _set(tr, rd, v))
        if fn == 0x2B and rs == 0 and y and y[0] == 'T': return (m, _set(tr, rd, y))   # sltu rd, zero, rt
    for d in dests(w): tr = _set(tr, d, None)
    return (m, tr)

def branch_dir(w, tr):
    """'T' taken only / 'F' not taken only / 'B' both, from a known truth operand"""
    op, rs, rt = w >> 26, (w >> 21) & 31, (w >> 16) & 31
    if op in (4, 5, 0x14, 0x15):
        if rs == 0 and rt == 0: return 'T' if op in (4, 0x14) else 'F'
        r = rs if rt == 0 else rt if rs == 0 else None
        v = _get(tr, r) if r else None
        if v and v[0] == 'T':
            nz = v[1]
            taken = (not nz) if op in (4, 0x14) else nz
            return 'T' if taken else 'F'
    if op in (6, 7, 0x16, 0x17):
        v = _get(tr, rs)
        if v and v[0] == 'T':
            taken = (not v[1]) if op in (6, 0x16) else v[1]
            return 'T' if taken else 'F'
    return 'B'

def call_effect(f, i, st, summ):
    """state after the callee of the call at i (jal / jalr / tail j) returns"""
    m, tr = st
    for r in CALLER_SAVED: tr = _set(tr, r, None)
    kinds = set(); old = True; known = False
    for t in f.callat.get(i, ()):
        if t[0] == 'd' and t[1] in summ:
            known = True; k, ro = summ[t[1]]; kinds.add(k); old = old and ro
        else: kinds.add(None); old = False
    if not known: return [(m, tr)]
    outs = set()
    for k in kinds:
        if k == 'mask': outs.add(True)
        elif k == 'unmask': outs.add(False)
        elif k == 'maybe': outs |= {True, False}
        else: outs.add(m)
    res = []
    for nm in outs:
        t2 = _set(tr, 2, ('T', not m)) if old and kinds <= {'mask'} else tr
        res.append((nm, t2))
    return res

def is_xfer(w):
    return is_branch(w) or (w >> 26) in (2, 3) or ((w >> 26) == 0 and (w & 63) in (8, 9))

def mask_flow(f, entry, summ):
    """path-sensitive (bounded state sets) may-masked dataflow over the function's CFG. A state is
    (masked, truth facts, pending branch direction for a delay slot). Returns (masked indices, exit states)."""
    cnt = len(f.ins)
    if not cnt: return set(), []
    S = [set() for _ in range(cnt)]
    work = []; exits = []; masked = set()
    def add(j, m, tr, d=None):
        if j < 0 or j >= cnt: return
        s = (m, tr, d)
        if s in S[j]: return
        if len(S[j]) >= MAXST:                       # widen to one merged state per pending direction
            ms = m or any(x[0] for x in S[j]); common = set(tr)
            for x in S[j]: common &= set(x[1])
            S[j] = set(); s = (ms, tuple(sorted(common, key=repr)), 'B' if d is not None else None)
            if s in S[j]: return
        S[j].add(s); work.append(j)
    add(0, entry, ())
    while work:
        i = work.pop()
        w = f.ins[i]
        prev = f.ins[i - 1] if i > 0 else 0
        for (m, tr, d) in list(S[i]):
            if m: masked.add(i)
            m2, tr2 = transfer(w, (m, tr))
            if d is None:                                          # not a delay slot
                if is_xfer(w): add(i + 1, m2, tr2, branch_dir(w, tr) if is_branch(w) else 'B')
                else: add(i + 1, m2, tr2)
                continue
            pop, pfn = prev >> 26, prev & 63
            if pop == 3 or (pop == 0 and pfn == 9):                # call: callee effect, then continue
                for m3, tr3 in call_effect(f, i - 1, (m2, tr2), summ): add(i + 1, m3, tr3)
            elif pop == 0 and pfn == 8:                            # jr
                if (prev >> 21) & 31 == 31: exits.append((m2, tr2))
                elif (i - 1) in f.jrt:
                    for j in f.jrt[i - 1]: add(j, m2, tr2)
                elif (i - 1) in f.callat: exits += call_effect(f, i - 1, (m2, tr2), summ)
                else:
                    for j in range(cnt): add(j, m2, tr2)            # switch table: any instruction may follow
            elif pop == 2:
                t = ((f.a + 4 * (i - 1)) & 0xF0000000) | ((prev & 0x3FFFFFF) << 2)
                if f.a <= t < f.a + f.n: add((t - f.a) // 4, m2, tr2)
                else: exits += call_effect(f, i - 1, (m2, tr2), summ)   # tail call
            else:
                tgt = i + s16(prev & 0xFFFF)
                if d in ('T', 'B'): add(tgt, m2, tr2)
                if d in ('F', 'B'): add(i + 1, m2, tr2)
    return masked, exits

# ---------------------------------------------------------------- linked ELF
def elf_info(elf):
    r = subprocess.run(['sh-elf-readelf', '-SW', elf], capture_output=True, text=True).stdout
    secs = {}
    for l in r.splitlines():
        l = l.replace('[ ', '[')
        p = l.split()
        if len(p) > 6 and p[0].startswith('[') and p[0] != '[Nr]':
            try: secs[p[1]] = (int(p[3], 16), int(p[4], 16), int(p[5], 16))
            except ValueError: pass
    data = open(elf, 'rb').read()
    def rd(addr, n):
        for name, (va, off, sz) in secs.items():
            if va <= addr and addr + n <= va + sz and name != '.bss': return data[off + addr - va: off + addr - va + n]
        return None
    syms = {}
    nm = subprocess.run(['sh-elf-nm', '-S', '--defined-only', elf], capture_output=True, text=True).stdout
    for l in nm.splitlines():
        p = l.split()
        if len(p) == 4 and p[2] in 'Tt': syms.setdefault(int(p[0], 16), (p[3], int(p[1], 16)))
        if len(p) == 4 and p[3] in ('_game_funcs', '_game_funcs_count'): syms[p[3]] = (int(p[0], 16), int(p[1], 16))
    ga, gsz = syms['_game_funcs']
    blob = rd(ga, gsz)
    ps2map = {}
    for k in range(0, gsz, 8):
        p2, fnp = struct.unpack_from('<II', blob, k)
        if fnp in syms and isinstance(syms[fnp], tuple): ps2map[p2] = fnp
    return syms, ps2map, rd

# ---------------------------------------------------------------- main
def main():
    a = sys.argv[1:]
    rep = hotf = None
    if '--report' in a:
        i = a.index('--report'); rep = a[i + 1]; del a[i:i + 2]
    if '--hot' in a:
        i = a.index('--hot'); hotf = a[i + 1]; del a[i:i + 2]
    elf, out = a
    funcs = load_funcs()
    syms, ps2map, rd = elf_info(elf)
    # function starts: inventory + every linked game function (bin2asm functions the inventory missed)
    starts = sorted(set(funcs) | {p for p in ps2map if BASE <= p < TEXT_HI})
    nextof = {x: (starts[k + 1] if k + 1 < len(starts) else TEXT_HI) for k, x in enumerate(starts)}
    for x in starts:
        n = funcs[x][0] if x in funcs else 0
        funcs[x] = (min(n, nextof[x] - x) if n else nextof[x] - x, funcs[x][1] if x in funcs else 'linked_only')
    fstarts = set(funcs)
    fieldstore = defaultdict(set); consts = set()
    global absstore
    absstore = defaultdict(set)
    D = {}
    for fa, (n, _) in funcs.items():
        D[fa] = decode(fa, n, fstarts, fieldstore, consts)
    setters = {fa: f.setters for fa, f in D.items() if f.setters}
    for fa, f in D.items():                        # setter(fn) calls with a constant function argument
        for i, t, dregs in f.calls:
            for n, ad in setters.get(t, ()):
                v = dregs.get(4 + n)
                if v and v[0] == 'c' and v[1] in fstarts: absstore[ad].add(v[1])
    # vtables (MW shape: {RTTI ptr, -vptr offset, slots...})
    vt_slot = defaultdict(set); nvt = 0
    for v in range(DATA_LO, DATA_HI - 12, 4):
        rt, adj, s0 = word(v), word(v + 4), word(v + 8)
        if rt is None or s0 is None: break
        if not (DATA_LO <= rt < DATA_HI) or not (adj == 0 or (adj >= 0xFFFFF000 and not adj & 3)) or s0 not in fstarts: continue
        nvt += 1; off = 8
        while True:
            x = word(v + off)
            if x is None or x not in fstarts: break
            vt_slot[off].add(x)
            off += 4
    # syscall stubs and root registration sites
    stubs = {fa: stub_syscall(fa, n) for fa, (n, _) in funcs.items()}
    stubs = {k: v for k, v in stubs.items() if v is not None}
    roots = defaultdict(set); unresolved_reg = []
    regname = {4: 'a0', 5: 'a1', 6: 'a2', 11: 't3'}
    for fa, f in D.items():
        for i, t, dregs in f.calls:
            argreg = None; cls = None
            if t in stubs and stubs[t] in SC_HANDLER_ARG:
                argreg = 4 + SC_HANDLER_ARG[stubs[t]]; cls = 'sc%+#x' % stubs[t]
            elif t == SIFCALLRPC:
                argreg = 11; cls = 'sifrpc_end'
            if argreg is None: continue
            v = dregs.get(argreg)
            if v and v[0] == 'c':
                if v[1] == 0: continue
                if v[1] in fstarts: roots[v[1]].add(cls)
                else: unresolved_reg.append((fa, 4 * i, cls, 'const %08x not a function' % v[1]))
            else: unresolved_reg.append((fa, 4 * i, cls, 'non-constant %s' % regname.get(argreg, argreg)))
    # interrupt-mask summaries to a fixed point: (kind, returns_old_EIE)
    summ = {}
    def v0_is(ex, val): return ex and all(_get(t, 2) == ('T', val) for _, t in ex)
    callers = defaultdict(set)
    for fa, f in D.items():
        for c in f.callat.values():
            for t in c:
                if t[0] == 'd': callers[t[1]].add(fa)
    work = sorted(fa for fa, f in D.items() if f.di or f.mtc0 or f.ei)
    inq = set(work); steps = 0
    while work and steps < 200000:                 # worklist: re-evaluate the callers of a changed summary
        fa = work.pop(); inq.discard(fa); steps += 1
        f = D[fa]
        _, xu = mask_flow(f, False, summ)
        _, xm = mask_flow(f, True, summ)
        em, eu = any(m for m, _ in xu), any(not m for m, _ in xu)
        mm, mu = any(m for m, _ in xm), any(not m for m, _ in xm)
        k = 'mask' if em and not eu else 'maybe' if em else 'unmask' if mu and not mm else None
        ro = bool(v0_is(xu, True) and v0_is(xm, False))
        e = (k, ro) if (k or ro) else None
        if summ.get(fa) != e:
            if e is None: summ.pop(fa, None)
            else: summ[fa] = e
            for c in callers.get(fa, ()):
                if c not in inq: inq.add(c); work.append(c)
    masked_funcs = {}; masked_calls = defaultdict(set)
    for fa, f in D.items():
        if not (f.di or f.mtc0 or any(t[0] == 'd' and t[1] in summ for c in f.callat.values() for t in c)): continue
        hits, _ = mask_flow(f, False, summ)
        if not hits: continue
        masked_funcs[fa] = len(hits)
        for i in hits:
            for t in f.callat.get(i, []): masked_calls[fa].add(t)
    # closure
    def edges(fa):
        f = D.get(fa)
        if f is None: return [], []
        out, unres = [], []
        for c in f.callat.values():
            for t in c:
                if t[0] == 'd':
                    if t[1] == PTMF_SCALL: unres.append(('ptmf', 0))
                    out.append(t[1])
                else: out += resolve(t[1:], unres)
        return out, unres
    def resolve(k, unres):
        kind, key = k
        if kind == 'const': return [key] if key in fstarts else []
        if kind == 'vslot': return list(vt_slot.get(key, ()))
        if kind == 'ptr':
            x = word(key)
            r = ([x] if x in fstarts else []) + sorted(absstore.get(key, ()))
            if not r: unres.append(k)
            return r
        if kind == 'tab':
            r = []; p = key
            while True:
                x = word(p)
                if x is None or x not in fstarts: break
                r.append(x); p += 4
            if not r: unres.append(k)
            return r
        if kind == 'field':
            unres.append(k); return list(fieldstore.get(key, ()))
        unres.append(k); return []
    pinned = {}                                    # ps2 addr -> reason
    unres_sites = defaultdict(set)
    def close(seeds, why):
        work = list(seeds)
        while work:
            x = work.pop()
            if x in pinned or x not in fstarts: continue
            pinned[x] = why
            es, un = edges(x)
            for u in un: unres_sites[x].add(u)
            work += es
    close(sorted(roots), 'intc')
    mseeds = set(masked_funcs)
    for fa, ts in masked_calls.items():
        for t in ts:
            if t[0] == 'd': mseeds.add(t[1])
            else: mseeds |= set(resolve(t[1:], []))
    close(sorted(mseeds), 'masked')
    # link mapping
    entry_of = {}
    for p2, sh in ps2map.items(): entry_of[p2] = sh
    starts = sorted(k for k, v in syms.items() if isinstance(k, int))
    shset = set(ps2map.values())
    lp = {}                                        # SH entry -> reason
    for p2, why in pinned.items():
        if p2 in entry_of: lp[entry_of[p2]] = why
    # SH-4 literal supplement (fixed point)
    work = list(lp); nsup = 0
    while work:
        e = work.pop()
        nm, sz = syms[e]
        b = rd(e, (sz + 3) & ~3) or b''
        for k in range(0, len(b) - 3, 4):
            x = struct.unpack_from('<I', b, k)[0]
            if x in shset and x not in lp: lp[x] = 'literal'; work.append(x); nsup += 1
    total = sum(syms[e][1] for e in lp)
    by = defaultdict(lambda: [0, 0])
    for e, why in lp.items(): by[why][0] += 1; by[why][1] += syms[e][1]
    with open(out, 'w') as fo:
        for e in sorted(lp, key=lambda e: syms[e][0]): fo.write(syms[e][0] + '\n')
    nlinked_roots = sum(1 for r in roots if r in entry_of)
    print('pinned: roots %d (%d linked), masked functions %d, mask summaries %d, vtables %d' %
          (len(roots), nlinked_roots, len(masked_funcs), len(summ), nvt))
    print('pinned: PS2 closure %d functions, linked %d (+%d by SH-4 literals), %d bytes -> %s' %
          (len(pinned), len(lp), nsup, total, out))
    for why, (c, b) in sorted(by.items()): print('  %-8s %5d functions %9d bytes' % (why, c, b))
    if hotf:
        hot = {l.strip() for l in open(hotf) if l.strip()}
        ex = [e for e in lp if syms[e][0] not in hot]
        print('pinned: %d functions / %d bytes not already in %s (extra resident with COLD=1)' % (len(ex), sum(syms[e][1] for e in ex), hotf))
    print('pinned: unresolved registration sites %d, closure functions with unresolved indirect calls %d' %
          (len(unresolved_reg), len(unres_sites)))
    if rep:
        with open(rep, 'w') as fo:
            fo.write('# roots\n')
            for r in sorted(roots): fo.write('root\t%08X\t%s\t%s\t%s\n' % (r, ','.join(sorted(roots[r])), funcs[r][1], syms[entry_of[r]][0] if r in entry_of else '-'))
            fo.write('# masked functions (instructions that may run masked)\n')
            for m in sorted(masked_funcs): fo.write('masked\t%08X\t%d\t%s\t%s\n' % (m, masked_funcs[m], summ.get(m, ('-', 0))[0], funcs[m][1]))
            fo.write('# unresolved registration sites\n')
            for x in unresolved_reg: fo.write('unreg\t%08X+%X\t%s\t%s\n' % x)
            fo.write('# pinned functions with unresolved indirect calls (kind key)\n')
            for x in sorted(unres_sites): fo.write('unind\t%08X\t%s\t%s\n' % (x, pinned.get(x), ' '.join('%s:%s' % (k, hex(v) if isinstance(v, int) else v) for k, v in sorted(unres_sites[x], key=str))))
            fo.write('# pinned linked functions\n')
            for e in sorted(lp, key=lambda e: syms[e][0]): fo.write('pin\t%s\t%d\t%s\n' % (syms[e][0], syms[e][1], lp[e]))

if __name__ == '__main__':
    main()
