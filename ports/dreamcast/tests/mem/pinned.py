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
         called from a call site where the interrupt state may be masked. Forward dataflow over each function's CFG,
         path-sensitive on the EIE bit (mfc0 Status / DIntr's returned old state / `bne x, 1` tests are tracked), with
         demand-driven per-function summaries: exit state when entered unmasked for every function, exit state when
         entered masked only for functions called masked somewhere (or that may return masked). Lock / unlock pairing:
         a function that may return masked (counted lock, DI wrapper) masks the rest of the caller until a call that
         may return unmasked when entered masked (unlock, EI wrapper). Assumption: a lock nested twice in ONE
         function is under-approximated.
Edges (each indirect site resolved by its load shape; set worklists, no per-site rescans):
  jal / j (tail call) targets;
  jalr through a static pointer / table -> the words there plus every function stored to that address by any code,
       directly or through a setter (a function storing its argument there; propagated up through wrappers);
  jalr through *(*(x+a)+slot) in MW C++ modules (GAME / HAVOK) -> every function at that slot offset in every
       MW-shaped vtable of the data image (conservative; no receiver typing);
  jalr through a struct field *(x+off), and the same double-load shape in the C libraries (SDK / CRI, inventory
       category: no vtables there) -> function constants stored at field offset `off` by code of the CALLER'S OWN
       module, plus function arguments of that module's setter functions (callers anywhere). Assumption: a struct's
       callback fields are written by its module or that module's setters; a field written directly by another
       module, or initialised in data, is missed (such sites are reported as unresolved).
The dc_disc reader / adxf worker / sound RPC threads run no game code (no mips_resolve calls in dc_disc.c,
cri_adxf_dc.c, dc_rpc_sound.c, dc_adx.c), so they add no roots.
What is not linked does not run: a handler root or a masked function outside the link gives no seed (dc_ps2k_intc.c skips
such a handler; the CRI / SDK vertical blank servers whose start is native are not in the link), and a computed call that
resolves to such a function ends there, unless src/game/sdk_map.txt names a native function for it. A DIRECT call from linked code to one means native code took its place: its PS2
edges are still followed, with all direct calls below it, because the native code may call the same functions.
Mapping to the link: game_funcs[] (PS2 address -> SH-4 entry) and nm -S of the linked ELF; functions replaced by
native platform code (src/game/sdk_map.txt dc_*) are not in game_funcs and are resident anyway.
SH-4 level supplement: every function a pinned linked function references in its SH-4 code (R_SH_DIR32 relocations
kept by -Wl,--emit-relocs: translated direct calls and function pointers go through literal-pool words) is added
too, to a fixed point. An ELF without relocations falls back to scanning every aligned word for a game function's
entry; with COLD=1 that collides with float constants and instruction pairs (.cold starts at 0x40000000 = 2.0f).

Code overlays (tools/overlays.py image, overlay_pins): their SH-4 images are demand-paged too (src/platform/dc_overlay.c),
so the same closure runs once per overlay with that overlay loaded at its region (its MIPS functions and data join the
graph: vtables of overlay classes in main and overlay data, direct calls into the region). No overlay function may be
pinned (the image build fails), and main functions pinned only through an overlay must lie outside .cold.

usage: pinned.py ELF OUT.txt [--report OUT.tsv] [--hot HOT.txt] [--cache FILE] [--verify]
  (run from ports/dreamcast; ELF = build-snap/unleashed.elf)
--cache FILE: the link-independent PS2 closure (~80 s) is stored in / loaded from FILE, keyed by this script, the
  inventory, the original binary and the set of linked PS2 functions; the link mapping then takes a few seconds.
--verify: OUT is the list the link's cold.ld used. Every function the link's own analysis pins must lie outside
  .cold; if one is in .cold, OUT is rewritten with the link's set and the exit status is 3 (regenerate cold.ld,
  relink once: the set depends only on the objects). OUT is left untouched when the link is consistent.
"""
import bisect, hashlib, os, pickle, struct, subprocess, sys, time
T0 = time.time()
def log(m): print('pinned[%5.0fs]: %s' % (time.time() - T0, m), file=sys.stderr, flush=True)
from collections import defaultdict, deque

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
CAT = {}                             # inventory category per function start (GAME / CRI / HAVOK / SDK / ...)
WILD = ('UNKNOWN', 'STATIC_INIT')    # categories whose field calls resolve against every module
C_MODULES = ('SDK', 'CRI')           # C libraries: no MW vtables, so ld(ld(x)+off) calls are struct fields

OVL = None                           # overlay context of ps2_closure: (load, file end, MWo3 image bytes) loaded at its region

def word(a):
    if OVL is not None and OVL[0] <= a < OVL[1]:
        o = a - OVL[0]
        return None if a & 3 or o + 4 > len(OVL[2]) else struct.unpack_from('<I', OVL[2], o)[0]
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
        if a < TEXT_HI and n > 0: fs[a] = (n, p[4]); CAT[a] = p[13] if len(p) > 13 else 'UNKNOWN'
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
    __slots__ = ('a', 'n', 'ins', 'calls', 'tails', 'ind', 'di', 'ei', 'mtc0', 'succ', 'callat', 'exits', 'jrsw', 'setters', 'jrt', 'fstores', 'fsetters')

CALLER_SAVED_REGS = tuple(range(1, 16)) + (24, 25, 31)

def _meet(states):
    """constant-propagation meet: keep the registers with the same abstract value in every incoming state. NULL
    meets anything known as that value (`p = c ? *g : 0; if (p) p(...)`): a call target or base that may be 0 adds
    no target, so this only over-approximates."""
    if not states: return {}
    out = dict(states[0])
    for st in states[1:]:
        for r in list(out):
            v = st.get(r)
            if v == out[r] or v == ('c', 0): continue
            if out[r] == ('c', 0) and v is not None: out[r] = v
            else: del out[r]
    return out

def decode(a, n, fstarts, fieldstore, consts_out):
    """decode one function: calls, indirect-call shapes, switch tables, di/ei/mtc0 sites. Register contents are
    tracked by a forward constant propagation (two passes; at a branch target the incoming states are met, so a
    value set before a loop or in a delay slot stays known, one changed on any path is dropped)."""
    f = F(); f.a, f.n = a, n
    cnt = n // 4
    f.ins = [word(a + 4 * i) or 0 for i in range(cnt)]
    f.di, f.ei, f.mtc0 = set(), set(), set()
    targets = set()
    for i, w in enumerate(f.ins):
        op = w >> 26
        if is_branch(w): targets.add(i + 1 + s16(w & 0xFFFF))
        elif op == 2:
            t = ((a + 4 * i) & 0xF0000000) | ((w & 0x3FFFFFF) << 2)
            if a <= t < a + n: targets.add((t - a) // 4)
    entry = {4: ('arg', 0), 5: ('arg', 1), 6: ('arg', 2), 7: ('arg', 3),        # EE ABI: args 0-3 in a0-a3,
             8: ('arg', 4), 9: ('arg', 5), 10: ('arg', 6), 11: ('arg', 7), 28: ('c', GP)}   # 4-7 in t0-t3
    srcs = defaultdict(list)                      # target index -> register states arriving by a jump
    for final in (False, True):
        f.calls, f.tails, f.ind = [], [], []
        f.callat = {}
        f.exits, f.jrsw, f.jrt = [], False, {}
        f.setters, f.fstores, f.fsetters = [], [], []
        rf = f if final else None
        co = consts_out if final else set()
        nsrcs = defaultdict(list)
        regs = dict(entry); reach = True; pend = None   # pend: (kind, target index or table) of the transfer at i-1
        for i, w in enumerate(f.ins):
            if i in targets:
                # pass 1 (optimistic): fall-through + forward jumps seen so far; final pass: + every jump of pass 1
                ins = ([regs] if reach else []) + (srcs.get(i, []) if final else nsrcs.get(i, []))
                regs = _meet(ins) if ins else {28: ('c', GP)}
                reach = True
            def val(r): return ('c', 0) if r == 0 else regs.get(r)
            op, rs, rt, rd, fn = w >> 26, (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31, w & 63
            if final:
                if w == 0x42000039: f.di.add(i)
                elif w == 0x42000038: f.ei.add(i)
                elif op == 0x10 and rs == 4 and rd == 12: f.mtc0.add(i)
            xfer = None
            if op == 3:                                # jal: delay slot runs first
                t = ((a + 4 * i) & 0xF0000000) | ((w & 0x3FFFFFF) << 2)
                dregs = dict(regs); step(f.ins[i + 1] if i + 1 < cnt else 0, dregs, a, fstarts, fieldstore, set(), None)
                f.calls.append((i, t, dregs)); f.callat[i] = [('d', t)]
                xfer = ('call',)
            elif op == 2:
                t = ((a + 4 * i) & 0xF0000000) | ((w & 0x3FFFFFF) << 2)
                if not (a <= t < a + n): f.tails.append((i, t)); f.callat[i] = [('d', t)]; xfer = ('stop',)
                else: xfer = ('jump', (t - a) // 4)
            elif op == 0 and fn in (8, 9):             # jr / jalr
                v = val(rs)
                if fn == 8 and rs == 31: f.exits.append(i); xfer = ('stop',)
                else:
                    k = classify(v)
                    tg = []
                    if fn == 8 and k[0] == 'tab':      # MW switch: jr through a table of code addresses in this function
                        p = k[1]
                        while len(tg) < 1024:
                            x = word(p)
                            if x is None or not (a <= x < a + n) or x & 3: break
                            tg.append((x - a) // 4); p += 4
                    if tg: f.jrt[i] = tg; xfer = ('table', tg)
                    elif fn == 8 and k[0] in ('unk', 'tab'): f.jrsw = True; xfer = ('stop',)
                    else:
                        f.ind.append((i, k)); f.callat[i] = [('i',) + k]
                        if fn == 8: f.tails.append((i, None)); xfer = ('stop',)
                        else: xfer = ('call',)
            elif is_branch(w):
                xfer = ('branch', i + 1 + s16(w & 0xFFFF),
                        op == 4 and rs == 0 and rt == 0)   # b = beq zero, zero: no fall-through
            step(w, regs, a, fstarts, fieldstore, co, rf)
            if pend is not None:                       # i is the delay slot of the transfer at i-1
                kind = pend[0]
                if kind == 'call':
                    for r in CALLER_SAVED_REGS: regs.pop(r, None)
                elif kind == 'jump': nsrcs[pend[1]].append(dict(regs)); reach = False
                elif kind == 'table':
                    for j in pend[1]: nsrcs[j].append(dict(regs))
                    reach = False
                elif kind == 'branch':
                    nsrcs[pend[1]].append(dict(regs))
                    if pend[2]: reach = False
                else: reach = False                    # return / tail call / computed jump
                pend = None
            elif xfer is not None: pend = xfer
        for j, lst in nsrcs.items():
            if j not in targets: targets.add(j)
        srcs = nsrcs
    return f

def classify(v):
    if v is None: return ('unk', 0)
    if v[0] == 'c': return ('const', v[1])
    if v[0] == 'ld':
        b, off = v[1], v[2]
        if b is not None and b[0] == 'ld':
            bb = b[1]
            if (bb is not None and bb[0] == 'c') or off >= 0x800: return ('field', off)   # global struct pointer / not a vtable
            return ('vslot', off)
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
            elif f is None: pass
            elif v[0] == 'c' and v[1] in fstarts: f.fstores.append((s16(imm), v[1]))     # obj->off = fn
            elif v[0] == 'arg': f.fsetters.append((v[1], s16(imm)))                     # obj->off = argN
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
    if op in (0x09, 0x19, 0x0D) and rs == 0:                                         # li: small constant
        return (m, _set(tr, rt, ('K', s16(imm) if op != 0x0D else imm)))
    if op == 0:
        x = ('E', False) if rs == 0 else _get(tr, rs)                                  # $zero: exact 0
        y = ('E', False) if rt == 0 else _get(tr, rt)
        if fn in (0x21, 0x2D, 0x25, 0x20, 0x2C):                                     # addu/daddu/or/add/dadd
            v = x if rt == 0 else y if rs == 0 else None
            return (m, _set(tr, rd, v))
        if fn == 0x24:                                                               # and: Status & EIE
            v = ('T', x[1]) if x and x[0] == 'S' else ('T', y[1]) if y and y[0] == 'S' else None
            return (m, _set(tr, rd, v))
        if fn == 0x2B and rs == 0 and y and y[0] in ('T', 'E'): return (m, _set(tr, rd, ('E', y[1])))   # sltu rd, zero, rt: exact 0/1
    for d in dests(w): tr = _set(tr, d, None)
    return (m, tr)

def branch_dir(w, tr):
    """'T' taken only / 'F' not taken only / 'B' both, from a known truth operand ('T'/'E' vs zero, or an exact
    0/1 'E' value vs a small constant 'K': `if (old == 1) EIntr()`)"""
    op, rs, rt = w >> 26, (w >> 21) & 31, (w >> 16) & 31
    if op in (4, 5, 0x14, 0x15):
        if rs == 0 and rt == 0: return 'T' if op in (4, 0x14) else 'F'
        if rs and rt:
            x, y = _get(tr, rs), _get(tr, rt)
            if x and y and {x[0], y[0]} == {'E', 'K'}:
                b, c = (x[1], y[1]) if x[0] == 'E' else (y[1], x[1])
                eq = int(bool(b)) == c
                return 'T' if (eq if op in (4, 0x14) else not eq) else 'F'
            return 'B'
        r = rs if rt == 0 else rt
        v = _get(tr, r)
        if v and v[0] == 'K': v = ('T', v[1] != 0)
        if v and v[0] in ('T', 'E'):
            nz = v[1]
            taken = (not nz) if op in (4, 0x14) else nz
            return 'T' if taken else 'F'
    if op in (6, 7, 0x16, 0x17):
        v = _get(tr, rs)
        if v and v[0] in ('T', 'E'):
            taken = (not v[1]) if op in (6, 0x16) else v[1]
            return 'T' if taken else 'F'
    return 'B'

def skind(e):
    if not e: return '-'
    return 'lock' if e[0] else 'unlock' if not e[1] else 'ro'

def call_effect(f, i, st, summ, need=None):
    """state after the callee of the call at i (jal / jalr / tail j) returns. summ[callee] = (exit masked when
    entered unmasked, exit masked when entered masked, returns old EIE); no entry = identity. A direct callee
    reached in the masked state is recorded in need (its masked-entry summary is then computed on demand)."""
    m, tr = st
    for r in CALLER_SAVED: tr = _set(tr, r, None)
    outs = set(); old = True; known = False
    for t in f.callat.get(i, ()):
        e = None
        if t[0] == 'd':
            if m and need is not None: need.add(t[1])
            e = summ.get(t[1])
        if e is None: outs.add(m); old = False
        else: known = True; outs.add(e[1] if m else e[0]); old = old and e[2]
    if not known: return [(m, tr)]
    t2 = _set(tr, 2, ('E', not m)) if old else tr
    return [(nm, t2) for nm in outs]

def is_xfer(w):
    return is_branch(w) or (w >> 26) in (2, 3) or ((w >> 26) == 0 and (w & 63) in (8, 9))

def mask_flow(f, entry, summ, need=None):
    """forward may-masked dataflow over the function's CFG, path-sensitive on the interrupt state only: at most one
    state per (instruction, masked bit); truth facts are intersected at joins (monotone, so it terminates in a few
    passes). A state also carries the pending branch direction for a delay slot. Returns (masked indices, exits)."""
    cnt = len(f.ins)
    if not cnt: return set(), []
    S = [None] * cnt                                # per instruction: {masked: (facts frozenset, pending dir)}
    work = []; inw = set(); exits = []; masked = set()
    def add(j, m, tr, d=None):
        if j < 0 or j >= cnt: return
        sj = S[j]
        if sj is None: sj = S[j] = {}
        old = sj.get(m)
        if old is None: sj[m] = (frozenset(tr), d)
        else:
            nt = old[0] & frozenset(tr); nd = old[1] if old[1] == d else 'B'
            if nt == old[0] and nd == old[1]: return
            sj[m] = (nt, nd)
        if j not in inw: inw.add(j); work.append(j)
    add(0, entry, ())
    while work:
        i = work.pop(); inw.discard(i)
        w = f.ins[i]
        prev = f.ins[i - 1] if i > 0 else 0
        for m, (trs, d) in list(S[i].items()):
            tr = tuple(sorted(trs, key=repr))
            if m: masked.add(i)
            m2, tr2 = transfer(w, (m, tr))
            if d is None:                                          # not a delay slot
                if is_xfer(w): add(i + 1, m2, tr2, branch_dir(w, tr) if is_branch(w) else 'B')
                else: add(i + 1, m2, tr2)
                continue
            pop, pfn = prev >> 26, prev & 63
            if pop == 3 or (pop == 0 and pfn == 9):                # call: callee effect, then continue
                for m3, tr3 in call_effect(f, i - 1, (m2, tr2), summ, need): add(i + 1, m3, tr3)
            elif pop == 0 and pfn == 8:                            # jr
                if (prev >> 21) & 31 == 31: exits.append((m2, tr2))
                elif (i - 1) in f.jrt:
                    for j in f.jrt[i - 1]: add(j, m2, tr2)
                elif (i - 1) in f.callat: exits += call_effect(f, i - 1, (m2, tr2), summ, need)
                else:
                    for j in range(cnt): add(j, m2, tr2)            # unresolved computed jump: any instruction
            elif pop == 2:
                t = ((f.a + 4 * (i - 1)) & 0xF0000000) | ((prev & 0x3FFFFFF) << 2)
                if f.a <= t < f.a + f.n: add((t - f.a) // 4, m2, tr2)
                else: exits += call_effect(f, i - 1, (m2, tr2), summ, need)   # tail call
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
COLD_LO, COLD_HI = 0x40000000, 0x80000000    # .cold VMA (src/mem/dc_cold.c)
# native function -> functions whose address it only compares with a pointer in PS2 memory, never calls: no edge of the
# SH-4 supplement. __wrap_func_006A61B8: dc_critick.c cri_quiet, CRI_FN(): the CRI servers run in their threads.
COMPARED = {'___wrap_func_006A61B8': {'_func_006B0878', '_func_006A3F70', '_func_006A3F90', '_func_006BDF60', '_func_006B95A8'}}

def elf_relocs(elf):
    """sorted (r_offset, target) of the R_SH_DIR32 relocations kept by --emit-relocs (target = symbol + addend), or
    None when the ELF has no relocation sections"""
    d = open(elf, 'rb').read()
    shoff, = struct.unpack_from('<I', d, 0x20); shentsize, shnum = struct.unpack_from('<HH', d, 0x2E)
    sh = [struct.unpack_from('<10I', d, shoff + i * shentsize) for i in range(shnum)]
    rela = [x for x in sh if x[1] == 4 and x[5]]                # SHT_RELA with entries
    if not rela: return None
    out = []; vals = {}
    for x in rela:
        if x[6] not in vals:                                     # sh_link: its symbol table -> st_value per index
            st = sh[x[6]]
            vals[x[6]] = [v for (_, v, _, _, _, _) in struct.iter_unpack('<IIIBBH', d[st[4]:st[4] + st[5]])]
        val = vals[x[6]]
        for o, info, add in struct.iter_unpack('<IIi', d[x[4]:x[4] + x[5]]):
            if info & 0xFF == 1: out.append((o, (val[info >> 8] + add) & 0xFFFFFFFF))   # R_SH_DIR32
    out.sort()
    return out

def cache_key(ps2map):
    """inputs of ps2_closure: this script, the inventory, the original binary, the linked PS2 function starts"""
    h = hashlib.sha256()
    h.update(open(os.path.abspath(__file__), 'rb').read())
    h.update(open(os.path.join(REPO, 'analysis', 'functions', 'inventory.tsv'), 'rb').read())
    h.update(ORIG)
    h.update(struct.pack('<%dI' % len(ps2map), *sorted(ps2map)))
    return h.hexdigest()

def ps2_closure(ps2map, ovls=()):
    """the link-independent part: closure over the ORIGINAL MIPS code (inventory functions + every linked PS2
    function start) -> pinned PS2 addresses and the report facts. ~80 s; cached by --cache.
    ovls: code overlays (name, load, MWo3 image bytes, {start: end} from tools/overlays.py). Each gives one more context
    -> {None: main only, name: that overlay loaded at its region}: its own text and data are read from the image, its
    functions (MW C++ module GAME) join the graph, so main code and data reach them (direct calls into the region,
    vtables of overlay classes in main or overlay data) and their code reaches main code. The other region holds no
    overlay in a context (no overlay calls the other region: overlays.py dyn_call 0). The main code is decoded once,
    with every overlay's starts counted as functions (an over-approximation each context filters by its own set)."""
    global OVL, absstore
    funcs = load_funcs()
    # function starts: inventory + every linked game function (bin2asm functions the inventory missed)
    starts = sorted(set(funcs) | {p for p in ps2map if BASE <= p < TEXT_HI})
    nextof = {x: (starts[k + 1] if k + 1 < len(starts) else TEXT_HI) for k, x in enumerate(starts)}
    for x in starts:
        n = funcs[x][0] if x in funcs else 0
        funcs[x] = (min(n, nextof[x] - x) if n else nextof[x] - x, funcs[x][1] if x in funcs else 'linked_only')
    every = set(funcs)
    for o in ovls: every |= set(o[3])
    OVL = None; absstore = defaultdict(set)
    D = {}
    for fa, (n, _) in funcs.items():
        D[fa] = decode(fa, n, every, None, set())
    log('decoded %d functions' % len(D))
    abs0 = absstore
    def fresh(): return defaultdict(set, {k: set(v) for k, v in abs0.items()})
    absstore = fresh()
    out = {None: _close(funcs, D, set(funcs), ps2map)}
    for name, load, img, ext in ovls:
        OVL = (load, load + len(img), img)
        fk = dict(funcs); Dk = dict(D)
        for x, e in ext.items(): fk[x] = (e - x, '%s_%08X' % (name, x)); CAT[x] = 'GAME'
        fs = set(fk); absstore = fresh()
        for x in ext: Dk[x] = decode(x, fk[x][0], fs, None, set())
        log('%s: decoded %d overlay functions' % (name, len(ext)))
        out[name] = _close(fk, Dk, fs, set(ps2map) | set(ext))
    OVL = None
    return out if ovls else out[None]

def overlay_pins(ps2map, ovls, cache=None):
    """tools/overlays.py image: per overlay context (ps2_closure ovls) -> {name: {'ovl': {overlay function: reason},
    'main': [main functions pinned only with it loaded], 'nvt': vtables seen}}. The overlay images are demand-paged
    (src/platform/dc_overlay.c), so 'ovl' must be empty; a 'main' function must lie outside .cold. Cached in `cache`
    (keyed by this script, the inventory, the original binary, the linked function set and the overlays)."""
    h = hashlib.sha256(cache_key(ps2map).encode())
    for n, load, img, ext in ovls: h.update(n.encode() + struct.pack('<I', load) + img + repr(sorted(ext.items())).encode())
    if cache and os.path.exists(cache):
        try:
            with open(cache, 'rb') as fc: C = pickle.load(fc)
            if C.get('key') == h.hexdigest(): log('overlay contexts from %s' % cache); return C['res']
        except Exception as e: log('cache %s unreadable (%s): recomputing' % (cache, e))
    R = ps2_closure(ps2map, ovls)
    base = set(R[None]['pinned'])
    res = {}
    for n, load, img, ext in ovls:
        p = R[n]['pinned']
        res[n] = {'ovl': {x: w for x, w in p.items() if x in ext}, 'main': sorted(x for x in p if x not in base and x not in ext),
                  'nvt': R[n]['nvt']}
        log('%s: %d overlay functions pinned, %d more main functions, %d vtables (main only %d)' %
            (n, len(res[n]['ovl']), len(res[n]['main']), res[n]['nvt'], R[None]['nvt']))
    if cache:
        with open(cache + '.tmp', 'wb') as fc: pickle.dump({'key': h.hexdigest(), 'res': res}, fc)
        os.replace(cache + '.tmp', cache)
    return res

def _close(funcs, D, fstarts, linked):
    """linked: the functions in the link (an overlay's own included).
    roots, interrupt-mask summaries and the closure over decoded functions D (absstore: the decode's stores)"""
    # module of each function (inventory category; functions only the linked ELF knows inherit the preceding one)
    cat = {}; last = 'UNKNOWN'
    for x in sorted(D):
        last = CAT.get(x, last); cat[x] = last
    # function-pointer stores. absolute: *ad = fn. field: obj->off = fn, keyed by (module of the storing function,
    # off): a struct's callback fields are written by its own module, or by that module's setter functions on behalf
    # of callers (setter facts below), so a field call resolves only against stores of the caller's own module.
    fieldstore = defaultdict(set)
    for fa, f in D.items():
        for off, fn in f.fstores: fieldstore[(cat[fa], off)].add(fn)
    # setter facts: fa stores its argument n to key (('abs', ad) or ('fld', module, off)); propagated up through
    # wrappers that pass their own argument on (fixed point over a set worklist), then every call that passes a
    # constant function as that argument adds the function to the key's store set.
    sfact = defaultdict(set)
    for fa, f in D.items():
        for n, ad in f.setters: sfact[fa].add((n, ('abs', ad)))
        for n, off in f.fsetters: sfact[fa].add((n, ('fld', cat[fa], off)))
    callsof = defaultdict(list)
    for g, f in D.items():
        for i, t, dregs in f.calls: callsof[t].append((g, dregs))
    work = list(sfact); inq = set(work)
    while work:
        h = work.pop(); inq.discard(h)
        for g, dregs in callsof.get(h, ()):
            for m, key in list(sfact[h]):
                v = dregs.get(4 + m)
                if v and v[0] == 'arg' and (v[1], key) not in sfact[g]:
                    sfact[g].add((v[1], key))
                    if g not in inq: inq.add(g); work.append(g)
    for h, facts in sfact.items():
        for g, dregs in callsof.get(h, ()):
            for m, key in facts:
                v = dregs.get(4 + m)
                if v and v[0] == 'c' and v[1] in fstarts:
                    if key[0] == 'abs': absstore[key[1]].add(v[1])
                    else: fieldstore[key[1:]].add(v[1])
    log('setter functions %d, field store keys %d' % (len(sfact), len(fieldstore)))
    # vtables (MW shape: {RTTI ptr, -vptr offset, slots...})
    vt_slot = defaultdict(set); nvt = 0
    for v in range(DATA_LO, DATA_HI - 12, 4):
        rt, adj, s0 = word(v), word(v + 4), word(v + 8)
        if rt is None or s0 is None: continue          # gaps: end of the SLUS data, around an overlay image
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
    roots = defaultdict(set); unresolved_reg = []; regwrap = defaultdict(set); reg_loads = []
    regname = {0: 'a0', 1: 'a1', 2: 'a2', 3: 'a3', 4: 't0', 5: 't1', 6: 't2', 7: 't3'}
    callsites = defaultdict(lambda: defaultdict(list))   # callee -> caller -> [(call index, regs at the call)]
    for fa, f in D.items():
        for i, t, dregs in f.calls: callsites[t][fa].append((i, dregs))
    callsites = {t: list(d.items()) for t, d in callsites.items()}
    def reg_arg(fa, i, dregs, n, cls):
        """handler argument n of a registration call at fa+4i: root, wrapper fact (True if new) or unresolved"""
        v = dregs.get(4 + n)
        if v and v[0] == 'c':
            if v[1] == 0: return False
            if v[1] in fstarts: roots[v[1]].add(cls)
            else: unresolved_reg.append((fa, 4 * i, cls, 'const %08x not a function' % v[1]))
        elif v and v[0] == 'arg':
            if (v[1], cls) not in regwrap[fa]: regwrap[fa].add((v[1], cls)); return True
        elif v and v[0] == 'ld': reg_loads.append((fa, i, cls, classify(v), regname.get(n, n)))   # resolved below
        else: unresolved_reg.append((fa, 4 * i, cls, 'non-constant %s' % regname.get(n, n)))
        return False
    for fa, f in D.items():
        for i, t, dregs in f.calls:
            argreg = None; cls = None
            if t in stubs and stubs[t] in SC_HANDLER_ARG:
                argreg = 4 + SC_HANDLER_ARG[stubs[t]]; cls = 'sc%+#x' % stubs[t]
            elif t == SIFCALLRPC:
                argreg = 11; cls = 'sifrpc_end'
            if argreg is None: continue
            reg_arg(fa, i, dregs, argreg - 4, cls)
    # registration wrappers: a function passing its own argument n as the handler is itself a registration call
    # for argument n (fixed point over a set worklist up the callers)
    work = list(regwrap); inq = set(work)
    while work:
        h = work.pop(); inq.discard(h)
        for g, f in callsites.get(h, ()):
            for i, dregs in f:
                for n, cls in list(regwrap[h]):
                    if reg_arg(g, i, dregs, n, cls) and g not in inq: inq.add(g); work.append(g)
    log('registration roots %d, wrappers %d, unresolved sites %d' % (len(roots), len(regwrap), len(unresolved_reg)))
    # interrupt-mask summaries to a fixed point: (kind, returns_old_EIE)
    summ = {}
    def v0_is(ex, val): return ex and all((_get(t, 2) or ('', None))[0] in ('T', 'E') and _get(t, 2)[1] == val for _, t in ex)
    callers = defaultdict(set)
    for fa, f in D.items():
        for c in f.callat.values():
            for t in c:
                if t[0] == 'd': callers[t[1]].add(fa)
    # Demand-driven: every function's unmasked-entry exit is computed; the masked-entry exit only for functions
    # that are called in the masked state somewhere (need) or that may return masked (locks, for returns-old-EIE).
    # Lock / unlock pairing: a function that may return masked when entered unmasked is a lock (counted locks
    # return masked on the first entry only); one that may return unmasked when entered masked is an unlock.
    # Assumption: an unlock call ends the masked region (a lock nested twice in ONE function is under-approximated).
    need = set()
    work = sorted(fa for fa, f in D.items() if f.di or f.mtc0 or f.ei)
    inq = set(work); steps = 0
    while work and steps < 200000:                 # worklist (set-deduplicated): callers of a changed summary
        fa = work.pop(); inq.discard(fa); steps += 1
        if steps % 500 == 0: log('summary step %d, queue %d, summaries %d, need %d' % (steps, len(work), len(summ), len(need)))
        f = D[fa]; nd = set()
        t1 = time.time()
        _, xu = mask_flow(f, False, summ, nd)
        em = any(m for m, _ in xu)
        xm = mask_flow(f, True, summ, nd)[1] if (em or fa in need) else None
        if time.time() - t1 > 1: log('slow mask_flow %08X (%d bytes, jrsw %d): %.1fs' % (fa, f.n, f.jrsw, time.time() - t1))
        m_out = not any(not m for m, _ in xm) if xm is not None else True
        ro = bool(xm is not None and v0_is(xu, True) and v0_is(xm, False))
        e = (em, m_out, ro) if (em or not m_out or ro) else None
        if summ.get(fa) != e:
            if e is None: summ.pop(fa, None)
            else: summ[fa] = e
            for c in callers.get(fa, ()):
                if c not in inq: inq.add(c); work.append(c)
        for t in nd - need:
            need.add(t)
            if t in D and t not in inq: inq.add(t); work.append(t)
    if work: log('WARNING: summary step cap reached, %d queued' % len(work))
    log('summaries %d after %d steps' % (len(summ), steps))
    masked_funcs = {}; masked_calls = defaultdict(set)
    for fa, f in D.items():
        if not (f.di or f.mtc0 or any(t[0] == 'd' and t[1] in summ for c in f.callat.values() for t in c)): continue
        hits, _ = mask_flow(f, False, summ)
        if not hits: continue
        masked_funcs[fa] = len(hits)
        for i in hits:
            for t in f.callat.get(i, []): masked_calls[fa].add(t)
    log('masked functions %d' % len(masked_funcs))
    # closure
    def edges(fa):
        """(target, edge kind) pairs of fa's calls; kind = 'd' for direct, else the resolved (kind, key)"""
        f = D.get(fa)
        if f is None: return [], []
        out, unres = [], []
        for c in f.callat.values():
            for t in c:
                if t[0] == 'd':
                    if t[1] == PTMF_SCALL: unres.append(('ptmf', 0))
                    out.append((t[1], 'd'))
                else:
                    k = t[1:]
                    if k[0] == 'vslot' and cat.get(fa) in C_MODULES: k = ('field', k[1])   # C code: struct field
                    out += [(x, k) for x in resolve(k, unres, cat.get(fa))]
        return out, unres
    def resolve(k, unres, c=None):
        kind, key = k
        if kind == 'const': return [key] if key in fstarts else []
        if kind == 'vslot':
            if c in C_MODULES:                     # C code (ee-gcc SDK, CRI): p->ops->fn is a struct field, not a vtable
                unres.append(('field', key)); return list(fieldstore.get((c, key), ()))
            return list(vt_slot.get(key, ()))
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
            unres.append(k)
            if c is None or c in WILD: return sorted({x for (cc, o), xs in fieldstore.items() if o == key for x in xs})
            return list(fieldstore.get((c, key), ()))
        unres.append(k); return []
    pinned = {}                                    # ps2 addr -> reason
    unres_sites = defaultdict(set)
    via = {}                                       # ps2 addr -> edge kind it was first reached by (BFS)
    parent = {}                                    # ps2 addr -> the function whose call first reached it
    native = {int(l.split()[0], 16) for l in open(os.path.join(HERE, '..', '..', 'src', 'game', 'sdk_map.txt')) if l.startswith('0x')}
    ended = defaultdict(set)                       # function outside the link with a native one in its place -> who gets to it by a computed call
    def close(seeds, why):                         # seeds: (function, 'root' or 'd': called directly)
        q = deque((x, k, None) for x, k in seeds)
        while q:
            x, k, frm = q.popleft()
            if x in pinned or x not in fstarts: continue
            if x not in linked and k != 'd':
                if x not in native: continue
                ended[x].add(frm)
            pinned[x] = why; via[x] = k; parent[x] = frm
            es, un = edges(x)
            for u in un: unres_sites[x].add(u)
            q.extend((t, kk, x) for t, kk in es)
    for fa, i, cls, k, rn in reg_loads:            # handler loaded from memory: the functions stored there
        ts = [x for x in resolve(k, [], cat.get(fa)) if x in fstarts]
        for x in ts: roots[x].add(cls)
        if not ts: unresolved_reg.append((fa, 4 * i, cls, 'loaded %s (%s %s) unresolved' % (rn, k[0], k[1] if isinstance(k[1], str) else '%X' % k[1])))
    close([(x, 'root') for x in sorted(roots)], 'intc')
    mseeds = {(x, 'root') for x in masked_funcs if x in linked}
    for fa, ts in masked_calls.items():
        for t in ts:
            if t[0] == 'd': mseeds.add((t[1], 'd' if fa in linked else 'root'))
            else: mseeds |= {(x, 'root') for x in resolve(t[1:], [], cat.get(fa))}
    close(sorted(mseeds), 'masked')
    log('computed calls to natively replaced functions: %d %s' % (len(ended), ' '.join('%08X<-%s' % (x, '/'.join('%08X' % y if y else 'seed' for y in sorted(ended[x], key=str))) for x in sorted(ended))))
    vk = defaultdict(int); vkey = defaultdict(int)
    for x, k in via.items():
        vk[k if k in ('d', 'root') else k[0]] += 1
        if k not in ('d', 'root'): vkey[k] += 1
    log('closure first reached by: ' + ', '.join('%s %d' % kv for kv in sorted(vk.items(), key=lambda kv: -kv[1])))
    for k, n in sorted(vkey.items(), key=lambda kv: -kv[1])[:12]:
        log('  %-6s %-10s first-reached %5d' % (k[0], k[1] if isinstance(k[1], str) else '%X' % k[1], n))
        sites = sorted({parent[x] for x, kk in via.items() if kk == k})
        def chain(x):
            c = []
            while x is not None and len(c) < 12: c.append('%08X' % x); x = parent.get(x)
            return ' <- '.join(c)
        log('         %d calling functions; shallowest: %s' % (len(sites), chain(min(sites, key=lambda y: len(chain(y))))))
    return {'pinned': dict(pinned), 'roots': {k: set(v) for k, v in roots.items()}, 'masked_funcs': dict(masked_funcs),
            'unresolved_reg': list(unresolved_reg), 'regwrap': {k: set(v) for k, v in regwrap.items()},
            'unres_sites': {k: set(v) for k, v in unres_sites.items()}, 'nsumm': len(summ), 'nvt': nvt,
            'summ_kind': {m: skind(summ.get(m)) for m in masked_funcs},
            'fname': {x: funcs[x][1] for x in set(roots) | set(masked_funcs) | set(regwrap) if x in funcs}}


def main():
    a = sys.argv[1:]
    rep = hotf = cache = None; verify = '--verify' in a
    if verify: a.remove('--verify')
    if '--cache' in a:
        i = a.index('--cache'); cache = a[i + 1]; del a[i:i + 2]
    if '--report' in a:
        i = a.index('--report'); rep = a[i + 1]; del a[i:i + 2]
    if '--hot' in a:
        i = a.index('--hot'); hotf = a[i + 1]; del a[i:i + 2]
    elf, out = a
    syms, ps2map, rd = elf_info(elf)
    R = None
    key = cache_key(ps2map)
    if cache and os.path.exists(cache):
        try:
            with open(cache, 'rb') as fc: C = pickle.load(fc)
            if C.get('key') == key: R = C; log('PS2 closure from %s' % cache)
        except Exception as e: log('cache %s unreadable (%s): recomputing' % (cache, e))
    if R is None:
        R = ps2_closure(ps2map)
        R['key'] = key
        if cache:
            with open(cache + '.tmp', 'wb') as fc: pickle.dump(R, fc)
            os.replace(cache + '.tmp', cache)
    pinned, roots, masked_funcs, unresolved_reg = R['pinned'], R['roots'], R['masked_funcs'], R['unresolved_reg']
    regwrap, unres_sites, fname, summ_kind = R['regwrap'], R['unres_sites'], R['fname'], R['summ_kind']
    # link mapping
    entry_of = {}
    for p2, sh in ps2map.items(): entry_of[p2] = sh
    starts = sorted(k for k, v in syms.items() if isinstance(k, int))
    shset = set(ps2map.values())
    lp = {}                                        # SH entry -> reason
    for p2, why in pinned.items():
        if p2 in entry_of: lp[entry_of[p2]] = why
    # --wrap (Makefile GAME_WRAPS): game_funcs maps the PS2 address to the platform's __wrap_X, which calls the
    # translated original through __real_X = X. X is no game_funcs entry, so neither the mapping nor the literal
    # supplement below reaches it: pin X with its wrapper (its PS2 callees are already in the closure); the same for a
    # wrapper the supplement finds (a stats disc's maskwatch stub has no literal of its own to its original).
    byname = {v[0]: k for k, v in syms.items() if isinstance(k, int) and isinstance(v, tuple)}
    nwrap = 0
    def original(e):
        nm = syms[e][0]
        if nm.startswith('___wrap_') and '_' + nm[len('___wrap_'):] in byname:
            r = byname['_' + nm[len('___wrap_'):]]
            if r not in lp: return r
        return None
    for e in list(lp):
        r = original(e)
        if r is not None: lp[r] = 'wrapped'; nwrap += 1
    if nwrap: log('wrapped originals of pinned __wrap_ functions: %d' % nwrap)
    # SH-4 supplement (fixed point): functions a pinned function references in its SH-4 code (translated direct
    # calls and function pointers go through literal-pool words). With relocations in the ELF (link with
    # -Wl,--emit-relocs) these are exactly the R_SH_DIR32 targets that are function starts. Without them the old
    # scan takes every aligned word that equals a game function's entry; with COLD=1 that collides with float
    # constants and instruction pairs (.cold at 0x40000000 = 2.0f..), so its set changes from link to link.
    rel = elf_relocs(elf)
    fstart_sh = {k for k, v in syms.items() if isinstance(k, int) and isinstance(v, tuple)}
    work = list(lp); nsup = 0
    if rel is not None:
        roff = [o for o, _ in rel]
        while work:
            e = work.pop()
            nm, sz = syms[e]
            r = original(e)
            if r is not None: lp[r] = 'wrapped'; work.append(r); nsup += 1
            for k in range(bisect.bisect_left(roff, e), bisect.bisect_left(roff, e + sz)):
                x = rel[k][1]
                if (x in shset or COLD_LO <= x < COLD_HI) and x in fstart_sh and x not in lp and syms[x][0] not in COMPARED.get(nm, ()):
                    lp[x] = 'literal'; work.append(x); nsup += 1
    else:
        log('WARNING: %s has no relocations (link with -Wl,--emit-relocs): word scan, link-dependent' % elf)
        while work:
            e = work.pop()
            nm, sz = syms[e]
            r = original(e)
            if r is not None: lp[r] = 'wrapped'; work.append(r); nsup += 1
            b = rd(e, (sz + 3) & ~3) or b''
            for k in range(0, len(b) - 3, 4):
                x = struct.unpack_from('<I', b, k)[0]
                if x in shset and x not in lp: lp[x] = 'literal'; work.append(x); nsup += 1
    total = sum(syms[e][1] for e in lp)
    by = defaultdict(lambda: [0, 0])
    for e, why in lp.items(): by[why][0] += 1; by[why][1] += syms[e][1]
    cold = sorted((e for e in lp if COLD_LO <= e < COLD_HI), key=lambda e: syms[e][0])
    if verify:
        # the link's own set against the list its cold.ld used (OUT): every function it needs resident must be
        # outside .cold. A miss rewrites OUT with the link's set (exit 3: regenerate cold.ld and relink once; the set
        # depends only on the objects, so the second link converges). Otherwise OUT is left untouched.
        if cold:
            print('pinned: STALE %s: %d functions that must stay resident are in .cold (%d bytes):' %
                  (out, len(cold), sum(syms[e][1] for e in cold)))
            for e in cold[:24]: print('  %s %08x %s' % (syms[e][0], e, lp[e]))
    if not verify or cold:
        with open(out, 'w') as fo:
            for e in sorted(lp, key=lambda e: syms[e][0]): fo.write(syms[e][0] + '\n')
    nlinked_roots = sum(1 for r in roots if r in entry_of)
    print('pinned: roots %d (%d linked), masked functions %d, mask summaries %d, vtables %d' %
          (len(roots), nlinked_roots, len(masked_funcs), R['nsumm'], R['nvt']))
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
            for r in sorted(roots): fo.write('root\t%08X\t%s\t%s\t%s\n' % (r, ','.join(sorted(roots[r])), fname.get(r, '?'), syms[entry_of[r]][0] if r in entry_of else '-'))
            fo.write('# masked functions (instructions that may run masked)\n')
            for m in sorted(masked_funcs): fo.write('masked\t%08X\t%d\t%s\t%s\n' % (m, masked_funcs[m], summ_kind[m], fname.get(m, '?')))
            fo.write('# unresolved registration sites\n')
            for x in unresolved_reg: fo.write('unreg\t%08X+%X\t%s\t%s\n' % x)
            fo.write('# registration wrappers (function, handler argument, kind)\n')
            for w in sorted(regwrap):
                for n, cls in sorted(regwrap[w]): fo.write('regwrap\t%08X\targ%d\t%s\t%s\n' % (w, n, cls, fname.get(w, '?')))
            fo.write('# pinned functions with unresolved indirect calls (kind key)\n')
            for x in sorted(unres_sites): fo.write('unind\t%08X\t%s\t%s\n' % (x, pinned.get(x), ' '.join('%s:%s' % (k, hex(v) if isinstance(v, int) else v) for k, v in sorted(unres_sites[x], key=str))))
            fo.write('# pinned linked functions\n')
            for e in sorted(lp, key=lambda e: syms[e][0]): fo.write('pin\t%s\t%d\t%s\n' % (syms[e][0], syms[e][1], lp[e]))
    if verify:
        if cold: return 3
        print('pinned: verify OK: all %d functions resident (%s used by the link)' % (len(lp), out))
    return 0

if __name__ == '__main__':
    sys.exit(main())
