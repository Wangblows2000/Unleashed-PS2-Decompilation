#!/usr/bin/env python3
"""Translate a decomp asm-fallback file (MIPS R5900, src/asm/*.cpp) into C++ for the SH-4 build.
usage: mips2c.py IN.cpp OUT.cpp

Model (see ports/dreamcast/CLAUDE.md "Retained-code architecture"):
  * GPRs are 64-bit locals (EE 64-bit ops); upper 64 bits of 128-bit regs only for lq/sq/pcpy*.
  * Each translated function has its own MIPS stack frame (local array); callee-saved registers need no
    preservation across C functions, so save/restore code is kept but harmless.
  * gp = 0x00877F70 (SLUS .reginfo); data addresses are valid via the MMU data window.
  * Calls use one universal C signature: 8 integer args (a0-a3, t0-t3) + 8 float args (f12-f19).
  * 64-bit integer arguments (MW passes an 8-byte struct / u64 by value in ONE 64-bit GPR; argmask.py column 5) use
    the GCC SH-4 layout at direct calls and in the callee: two 32-bit slots (low, high), r7 skipped when only it is
    left (gcc_slots). Native decomp callees declared with the struct / u64 parameter get the same layout.
    On SH-4 GCC this matches any callee with <=8 int and <=8 float args. Return in v0 (int) or f0
    (float): float when the caller reads f0 after the call before writing it.
  * Branch delay slots are emitted in MIPS order: condition first, then delay slot, then branch.
    Likely branches execute the delay slot only when taken.
  * Computed `jr reg` (jump tables) -> switch over every label address of the function.
Known differences: EE float is not IEEE (no inf/NaN, saturating); SH-4 float is IEEE.
"""
import os, re, sys

REGS = ['zero', 'at', 'v0', 'v1', 'a0', 'a1', 'a2', 'a3', 't0', 't1', 't2', 't3', 't4', 't5', 't6', 't7',
        's0', 's1', 's2', 's3', 's4', 's5', 's6', 's7', 't8', 't9', 'k0', 'k1', 'gp', 'sp', 'fp', 'ra']
GP = 0x00877F70
FRAME = 0x1000          # bytes of MIPS stack per translated call (max addiu sp seen is checked)

class Unsupported(Exception): pass

def num(s):
    s = s.strip()
    return int(s, 0) if not s.startswith('-') else -int(s[1:], 0)

def R(r):
    r = r.strip()
    if r == 'zero': return '((u64)0)'
    if r not in REGS: raise Unsupported('reg ' + r)
    return 'r_' + r

def F(r):
    r = r.strip()
    m = re.fullmatch(r'\$?f(\d+)', r)
    if not m: raise Unsupported('freg ' + r)
    return f'f{m.group(1)}'

DSYM = re.compile(r'D_([0-9A-F]{8})(?:\s*([+-])\s*(0x[0-9A-Fa-f]+|\d+))?')   # D_XXXXXXXX[+-off]: absolute (syms.ld)

def dsym(op):
    """address of a decomp data symbol operand, or None. D_XXXXXXXX names the PS2 address itself: gamelink's syms.ld
    defines every D_ symbol absolute and weakens object definitions, and dc_psmem maps the data window there."""
    m = DSYM.fullmatch(op.strip())
    if not m: return None
    off = int(m.group(3), 0) if m.group(3) else 0
    return (int(m.group(1), 16) + (-off if m.group(2) == '-' else off)) & 0xFFFFFFFF

def mem(op):
    m = re.fullmatch(r'(-?0x[0-9A-Fa-f]+|-?\d+)?\((\w+)\)', op.strip())
    if not m and dsym(op) is not None: return f'(u32)0x{dsym(op):08X}u'   # MW `lw rt, D_X` (gp-relative or lui at)
    if not m: raise Unsupported('mem ' + op)
    off = num(m.group(1) or '0')
    return f'(u32)({R(m.group(2))} + {off})'

def s32(x): return f'(u64)(s64)(s32)({x})'

def parse(text):
    """-> list of functions: (name, [(label|None, mnemonic, ops)])"""
    funcs = []
    cur = None
    for line in text.splitlines():
        # any declared signature: registers carry the arguments (universal ABI); a float return type means f0
        m = re.match(r'extern "C" asm\s+([\w\s\*]+?)\s*\b(\w+)\s*\([^)]*\)\s*\{', line)
        if m:
            cur = (m.group(2), []); funcs.append(cur)
            if m.group(1).strip() in ('f32', 'float'): DECL_FLOAT_RET.add(m.group(2))
            continue
        if cur is None: continue
        s = line.split('#')[0].strip()
        if not s: continue
        if '@' in s:   # MW inline-asm local labels (`@L002A7534:`, `bnel v0, v1, @L40`): @L<address> keeps the address
            s = re.sub(r'@(L[0-9A-F]{8})\b', r'\1', s); s = re.sub(r'@(\w+)', r'at_\1', s)   # form (jump tables)
        if s == '}': cur = None; continue
        if s.startswith('.set') or s.startswith('nop') and False: continue
        m = re.fullmatch(r'(\w+):', s)
        if m: cur[1].append(('label', m.group(1), [])); continue
        if s.startswith('.word'): cur[1].append(('word', s.split()[1], [])); continue
        parts = s.split(None, 1)
        ops = [o.strip() for o in parts[1].split(',')] if len(parts) > 1 else []
        if parts[0] == 'move' and len(ops) == 2: parts[0] = 'or'; ops.append('zero')   # rabbitizer prints `or rd, rs, $zero` as
        cur[1].append(('ins', parts[0], ops))                                            # `move` (bin2asm: crt0 0xD01C0)
    for name, body in funcs:   # MW assembles `lw rt, D_X` gp-relative or as `lui at` + `lw rt, %lo(D_X)(at)` (which one
        # is not in the source): only the load/store is translated, so a function that also names `at` is left to bin2asm
        if any(k == 'ins' and mn != 'la' and len(o) > 1 and dsym(o[-1]) is not None for k, mn, o in body) and \
                any(k == 'ins' and 'at' in o for k, mn, o in body):
            raise Unsupported(f'mem D_ operand with at in {name}')
    return funcs

def decode_word(w):
    """A few raw .word entries are branch-likely encodings the assembler rejected; decode the ones seen."""
    w = int(w, 16); op = w >> 26; rs = REGS[(w >> 21) & 31]; rt = REGS[(w >> 16) & 31]; imm = w & 0xFFFF
    if imm & 0x8000: imm -= 0x10000
    if op == 0x15: return ('bnel', [rs, rt], imm)
    if op == 0x14: return ('beql', [rs, rt], imm)
    if op == 0x23: return ('lw', [rt, f'{imm}({rs})'], None)
    if op == 0x25: return ('lhu', [rt, f'{imm}({rs})'], None)
    raise Unsupported(f'.word {w:08X}')

SAVED = {'s0', 's1', 's2', 's3', 's4', 's5', 's6', 's7', 'fp', 'gp', 'sp'}
BRANCH = {'b', 'beq', 'bne', 'beqz', 'bnez', 'blez', 'bgtz', 'bltz', 'bgez', 'beql', 'bnel', 'blezl', 'bgtzl',
          'bltzl', 'bgezl', 'bc1t', 'bc1f', 'bc1tl', 'bc1fl', 'j', 'jal', 'jalr', 'jr', 'bc0f', 'bc0t', 'bc0fl', 'bc0tl'}

# ---------------- 32-bit compares on sign-extended registers (MIPS2C_CMP32, default on) ----------------
# Every EE 32-bit operation leaves its result sign-extended (bits 63..32 = bit 31). On two such values a 64-bit compare
# equals the 32-bit one: == / != on the low words, signed < on (s32), unsigned < on (u32) (sign-extended values order
# like their u32 low words). sx_states() runs a forward must-dataflow over the function's MIPS control flow (delay
# slots, likely annulment, delay-slot labels, jump tables, calls) and gives, per instruction, the registers that hold a
# sign-extended value on every path reaching it; compares (b*, slt*, movz/movn) whose register operands are all in it
# are emitted 32-bit, so GCC drops the upper halves that only those compares read (their sign extension, spills and
# second compare word). Behaviour-identical by construction; tests/asm_c/run_m2cdiff.sh checks it.
CMP32 = True
SX_NOW = 0         # bit set of REGS indices (+ SX_HL pseudo registers) proven sign-extended at the emitted instruction
SX_HL = {'hi': 32, 'lo': 33, 'hi1': 34, 'lo1': 35}
SX_ALL = (1 << 36) - 1
SX_ALWAYS = {'sext32', 'addiu', 'addi', 'addu', 'add', 'subu', 'sub', 'negu', 'lui', 'andi', 'slt', 'sltu', 'slti', 'sltiu',
             'sll', 'srl', 'sra', 'sllv', 'srlv', 'srav', 'lb', 'lbu', 'lh', 'lhu', 'lw', 'lwl', 'lwr', 'mfc1',
             'cfc2', 'cfc2.ni', 'dsra32', 'la'}   # destination always (u64)(s64)(s32)-shaped (or 0..0xFFFF / 0..1)
SX_SRC1 = {'ori', 'xori', 'not', 'dsra'}          # sign-extended iff operand 1 is
SX_SRC12 = {'and', 'or', 'xor', 'nor'}            # sign-extended iff operands 1 and 2 are (bitwise)
SX_MUL = {'mult': 'lo', 'multu': 'lo', 'madd': 'lo', 'maddu': 'lo', 'mult1': 'lo1', 'multu1': 'lo1', 'madd1': 'lo1',
          'maddu1': 'lo1'}                        # write lo/hi (lo1/hi1) sign-extended, 3-operand form also rd = lo
SX_DIV = {'div', 'divu', 'div1', 'divu1'}         # conditional hi/lo write of sign-extended values: no change
SX_MF = {'mfhi': 'hi', 'mflo': 'lo', 'mfhi1': 'hi1', 'mflo1': 'lo1'}
SX_MT = {'mthi': 'hi', 'mtlo': 'lo', 'mthi1': 'hi1', 'mtlo1': 'lo1'}
SX_NOWRITE = {'sb', 'sh', 'sw', 'sd', 'sq', 'swc1', 'sqc2', 'sdl', 'sdr', 'swl', 'swr', 'nop', 'sync', 'mtsab', 'mtsah',
              'mtsa', 'mtc1', 'dmtc1', 'pref', 'di', 'ei', 'cache', 'mtc0', 'break', 'eret', 'ctc2', 'ctc2.i', 'ctc2.ni',
              'qmtc2', 'qmtc2.i', 'qmtc2.ni', 'lwc1'}   # no GPR written

def sx_bit(r):
    r = r.strip()
    return 0 if r == 'zero' else 1 << REGS.index(r) if r in REGS else None

def sx_is(S, r):
    """register operand r (or 'zero') is proven sign-extended in state S"""
    b = sx_bit(r)
    return b is not None and (b == 0 or bool(S & b))

def sx_step(S, mn, o):
    """state after the non-control instruction mn o (mirrors simple() / simple_raw() / hw_access())"""
    def put(r, ok):
        b = sx_bit(r)
        if not b: return S   # $zero (write discarded) or not a GPR
        return S | b if ok else S & ~b
    def hl(n, ok): return S | (1 << SX_HL[n]) if ok else S & ~(1 << SX_HL[n])
    if mn in SX_NOWRITE or mn.startswith('sync.'): return S
    if mn == 'syscall': return S | sx_bit('v0')
    if mn in SX_ALWAYS: return put(o[0], True)
    if mn == 'mfc0' and len(o) > 1 and o[1].strip() in ('Status', '12', '$12', 'Count', '9', '$9'): return put(o[0], True)
    if mn == 'mfc0': return S   # any other COP0 register: translated as mips_trap_insn, which writes no register
    if mn in SX_SRC1 and len(o) >= 2: return put(o[0], sx_is(S, o[1]))
    if mn in SX_SRC12 and len(o) == 3: return put(o[0], sx_is(S, o[1]) and sx_is(S, o[2]))
    if mn == 'daddu' and len(o) == 3:   # move (daddu rd, rs, zero); a real 64-bit add can leave the 32-bit range
        return put(o[0], (o[2].strip() == 'zero' and sx_is(S, o[1])) or (o[1].strip() == 'zero' and sx_is(S, o[2])))
    if mn in ('movz', 'movn') and len(o) == 3: return put(o[0], sx_is(S, o[0]) and sx_is(S, o[1]))   # conditional
    if mn in SX_MF: return put(o[0], bool(S & (1 << SX_HL[SX_MF[mn]])))
    if mn in SX_MT: return hl(SX_MT[mn], sx_is(S, o[0]))
    if mn in SX_MUL:
        lo = SX_MUL[mn]; S = hl(lo, True); S = hl('hi' + lo[2:], True)
        return put(o[0], True) if len(o) == 3 else S
    if mn in SX_DIV: return S
    for r in o:   # anything else: every GPR operand may have been written with a value of unknown shape
        b = sx_bit(r)
        if b: S &= ~b
    return S

def sx_states(body, entry, call_v0, rest=None, narrow=None):
    """-> per body index: bit set of registers proven sign-extended whenever that instruction executes (as itself, as a
    branch delay slot, or re-emitted after a delay-slot label); 0 for unreached indices.
    call_v0(i) -> True (v0 sign-extended after the call at i), False (v0 of unknown shape), None (v0 unchanged: f0 call).
    rest: {body index: reg} of restores emitted as the register's entry value (x_saves: 0 / gp, sign-extended).
    narrow (a list): gets the bit set of registers sign-extended after EVERY write on every executed path and at entry
    (32-bit register images, below)."""
    n = len(body); lab = {b[1]: k for k, b in enumerate(body) if b[0] == 'label'}
    rest = rest or {}
    def step(j, S, mn, o):
        if j in rest:
            b = sx_bit(rest[j]); return S | b if b else S
        return sx_step(S, mn, o)
    jt_labels = [k for L, k in lab.items() if re.fullmatch(r'[LA]([0-9A-F]{8})', L)]
    st = [None] * n; work = [0] if n else []
    if n: st[0] = entry
    likely = ('beql', 'bnel', 'blezl', 'bgtzl', 'bltzl', 'bgezl', 'bc1tl', 'bc1fl', 'bc0tl', 'bc0fl')
    def flow(q, S, out):
        if q < n: out.append((q, S))
    def succ(i, S):
        out = []; k, mn, ops = body[i]
        if k == 'label': flow(i + 1, S, out); return out
        if mn not in BRANCH: flow(i + 1, step(i, S, mn, ops), out); return out
        d = i + 1
        if d < n and body[d][0] == 'label': d += 1
        ds = body[d] if d < n else ('ins', 'nop', [])
        Sd = step(d, S, ds[1], ds[2]) if ds[0] == 'ins' else S
        nxt = d + 1
        if mn in ('jal', 'jalr'):
            v = call_v0(i)
            if v is not None: Sd = Sd | sx_bit('v0') if v else Sd & ~sx_bit('v0')
            flow(nxt, Sd, out)
        elif mn == 'jr':
            if ops[0] != 'ra':
                for k2 in jt_labels: flow(k2, Sd, out)
        elif mn == 'j':
            if ops[0] in lab: flow(lab[ops[0]], Sd, out)
        else:
            t = ops[-1].strip() if ops else None
            if t in lab: flow(lab[t], Sd, out)
            if mn != 'b': flow(nxt, S if mn in likely else Sd, out)
        return out
    while work:
        i = work.pop()
        for q, S in succ(i, st[i]):
            m = S if st[q] is None else st[q] & S
            if m != st[q]: st[q] = m; work.append(q)
    use = [SX_ALL] * n; ran = [False] * n
    for i in range(n):
        if st[i] is None or body[i][0] != 'ins': continue
        use[i] &= st[i]; ran[i] = True
        if body[i][1] in BRANCH:   # its delay slot executes in the branch's state (also when reached via a ds label)
            d = i + 1
            if d < n and body[d][0] == 'label': d += 1
            if d < n: use[d] &= st[i]; ran[d] = True
    if narrow is not None:
        E = entry & ((1 << len(REGS)) - 1)
        for i in range(n):
            if not ran[i] or body[i][0] != 'ins': continue
            S = use[i]; mn, ops = body[i][1], body[i][2]
            if mn in ('jal', 'jalr'):
                v = call_v0(i); P = S if v is None else S | sx_bit('v0') if v else S & ~sx_bit('v0')
            elif mn in BRANCH: P = S
            else: P = step(i, S, mn, ops)
            E &= S & P
        narrow.append(E)
    return [use[i] if ran[i] else 0 for i in range(n)]

# ---------------- lui-built addresses over the control flow (docs/ABI_AUDIT.md section 33) ----------------
# A `lui r, hi` whose value hi<<16 is a function start was emitted as `&func_X` (SH-4 address) when no addiu/ori
# completed it within a straight-line window. A completing addiu behind a label (every instruction of a jump-table
# function is labelled A<addr>) or past the window then added its offset to the SH-4 address: `&func_002C0000 + 0x2570`
# (a wild dtor pointer for __register_global_object), `&func_00840000 - 0x60C0` (a data address). Rule: `&func_X` is
# emitted only for a value that IS the function address. Folding (addiu/ori -> &func_X) uses a must-dataflow of
# "register holds exactly lui hi" over the function's control flow; a lui is emitted as &func_X only when no path
# from it reaches an arithmetic / addressing use of that register (may-dataflow). Computed jumps reach the jump-table
# targets read from the original binary; when a table is not recognised, every label (as before).
CALL_KILL = [r for r in REGS if r not in SAVED]                # not preserved across a call
LUI_MAYBE_ONLY = {'movz', 'movn'}                             # conditional write: may keep the old value
LUI_NOWRITE = SX_NOWRITE | SX_DIV | set(SX_MT) | {'ctc1', 'dmtc1'}
LUI_TWO_SRC = {'mult', 'multu', 'mult1', 'multu1', 'madd', 'maddu', 'madd1', 'maddu1'}
LUI_OK_USE = SX_NOWRITE | {'beq', 'bne', 'beql', 'bnel', 'beqz', 'bnez', 'beqzl', 'bnezl', 'jalr', 'jr', 'jal', 'j'}
_SLUS = [None]
def slus_word(a):
    """word of the original main binary at address a (jump tables), None outside it"""
    if _SLUS[0] is None:
        p = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..', 'orig', 'SLUS_218.46')
        _SLUS[0] = open(p, 'rb').read() if os.path.exists(p) else b''
    o = 0x200 + a - 0xD0000
    if not _SLUS[0] or a & 3 or a < 0xD0000 or o + 4 > len(_SLUS[0]): return None
    return int.from_bytes(_SLUS[0][o:o + 4], 'little')

def jt_target_labels(body, addr_of):
    """computed `jr R` (R != ra) -> body indices of the labels its jump table can reach; None when some computed jr
    is not a recognised table: lw R,off(x) <- addu x,idx4,base <- sll idx4,idx,2 (sltiu _,idx,N bound) and
    lui/addiu base, every entry (original binary) an instruction of this function. Definitions are found by a
    backward walk in body order (the base may be built once before a loop: func_005F23E0; the bound check may sit at
    the function entry: asm_m08_func_00327F90)."""
    lab = {}
    for k, b in enumerate(body):
        if b[0] == 'label' and k + 1 < len(body):
            a = addr_of.get(k + 1)
            if a is not None: lab.setdefault(a, k)
    def writes(b, r):
        if b[0] != 'ins' or not b[2]: return False
        if b[1] in ('jal', 'jalr', 'bal', 'bgezal', 'bltzal'): return r == 'ra'
        return b[1] not in SX_NOWRITE and b[1] not in BRANCH and b[2][0].strip() == r
    def last_def(r, i):
        for j in range(i - 1, -1, -1):
            if writes(body[j], r): return j
        return None
    out = set()
    for i, b in enumerate(body):
        if b[0] != 'ins' or b[1] != 'jr' or not b[2] or b[2][0] == 'ra': continue
        k = last_def(b[2][0].strip(), i)
        if k is None or body[k][1] != 'lw' or len(body[k][2]) != 2: return None
        m = re.fullmatch(r'(-?(?:0x[0-9A-Fa-f]+|\d+))?\((\w+)\)', body[k][2][1].strip())
        if not m: return None
        off = num(m.group(1)) if m.group(1) else 0
        a = last_def(m.group(2), k)
        if a is None or body[a][1] not in ('addu', 'daddu') or len(body[a][2]) != 3: return None
        tb = bound = None
        for r in (x.strip() for x in body[a][2][1:]):
            d = last_def(r, a)
            if d is None: return None
            mn, ops = body[d][1], [x.strip() for x in body[d][2]]
            if mn == 'sll' and len(ops) == 3 and num(ops[2]) == 2:
                idx = ops[1]
                # the bound check on idx: before the sll (walking back), or scheduled between the sll and the addu
                # (func_00190900), each walk ending where idx is written
                for rng in (range(d - 1, -1, -1), range(d + 1, a)):
                    for j in rng:
                        bj = body[j]
                        if bj[0] == 'ins' and bj[1] == 'sltiu' and len(bj[2]) == 3 and bj[2][1].strip() == idx:
                            bound = num(bj[2][2]); break
                        if writes(bj, idx): break
                    if bound: break
            elif mn == 'addiu' and len(ops) == 3:
                h = last_def(ops[1], d)
                if h is None or body[h][1] != 'lui': return None
                tb = ((num(body[h][2][1]) & 0xFFFF) << 16) + num(ops[2])
        if tb is None or not bound or bound > 4096: return None
        tb = (tb + off) & 0xFFFFFFFF
        for e in range(bound):
            t = slus_word(tb + 4 * e)
            if t is None or t not in lab: return None
            out.add(lab[t])
    return out

XLIKELY = {'beql', 'bnel', 'blezl', 'bgtzl', 'bltzl', 'bgezl', 'bc1tl', 'bc1fl', 'bc0fl', 'bc0tl'}
XJT = True
def jt_per_jr(body, addr_of):
    """per computed `jr R` (R != ra), keyed by its original address: the set of label NAMES its jump table can reach
    (same recognition as jt_target_labels: lw R <- addu <- sll idx,2 with an sltiu bound, lui/addiu base, every entry an
    instruction of this function), 'tail' for a computed tail call (R = lw R, k(B) with B itself loaded by lw: vtable
    or function-pointer field, never a table address) or None (unrecognised: every label, as before).
    build-xlate/REVIEW.md X2: the switch used to list EVERY instruction address of the function (SQVM_Execute: 3,949
    cases, one per MIPS instruction), which also made every MIPS instruction a basic-block boundary for GCC."""
    lab = {}
    for k, b in enumerate(body):
        if b[0] == 'label' and k + 1 < len(body):
            a = addr_of.get(k + 1)
            if a is not None: lab.setdefault(a, b[1])
    def writes(b, r):
        if b[0] != 'ins' or not b[2]: return False
        if b[1] in ('jal', 'jalr', 'bal', 'bgezal', 'bltzal'): return r == 'ra'
        return b[1] not in SX_NOWRITE and b[1] not in BRANCH and b[2][0].strip() == r
    def last_def(r, i, straight=False):
        for j in range(i - 1, -1, -1):
            if straight and (body[j][0] == 'label' or body[j][0] == 'ins' and body[j][1] in BRANCH): return None
            if writes(body[j], r): return j
        return None
    res = {}
    for i, b in enumerate(body):
        if b[0] != 'ins' or b[1] != 'jr' or not b[2] or b[2][0] == 'ra': continue
        key = addr_of.get(i); res[key] = None
        r = b[2][0].strip()
        k = last_def(r, i)
        if k is None or body[k][1] != 'lw' or len(body[k][2]) != 2: continue
        m = re.fullmatch(r'(-?(?:0x[0-9A-Fa-f]+|\d+))?\((\w+)\)', body[k][2][1].strip())
        if not m: continue
        off = num(m.group(1)) if m.group(1) else 0
        a = last_def(m.group(2), k)
        if a is None: continue
        if body[a][1] == 'lw':   # computed tail call through a loaded pointer, both loads in straight-line code
            if last_def(r, i, True) == k and last_def(m.group(2), k, True) == a: res[key] = 'tail'
            continue
        if body[a][1] not in ('addu', 'daddu') or len(body[a][2]) != 3: continue
        tb = bound = None; bad = False
        for rr in (x.strip() for x in body[a][2][1:]):
            d = last_def(rr, a)
            if d is None: bad = True; break
            mn, ops = body[d][1], [x.strip() for x in body[d][2]]
            if mn == 'sll' and len(ops) == 3 and num(ops[2]) == 2:
                idx = ops[1]
                for rng in (range(d - 1, -1, -1), range(d + 1, a)):
                    for j in rng:
                        bj = body[j]
                        if bj[0] == 'ins' and bj[1] == 'sltiu' and len(bj[2]) == 3 and bj[2][1].strip() == idx:
                            bound = num(bj[2][2]); break
                        # the delay slot of a branch-likely runs only on its taken path, never on the fall-through
                        # that reaches the sll (func_005B71C8: beql v0,zero,L; lb v1,0(t3) loops back to the sltiu)
                        pj = j - 1
                        while pj >= 0 and body[pj][0] == 'label': pj -= 1
                        if bj[0] == 'ins' and pj >= 0 and body[pj][0] == 'ins' and body[pj][1] in XLIKELY: continue
                        if writes(bj, idx): break
                    if bound: break
            elif mn == 'addiu' and len(ops) == 3:
                h = last_def(ops[1], d)
                if h is None or body[h][1] != 'lui': bad = True; break
                tb = ((num(body[h][2][1]) & 0xFFFF) << 16) + num(ops[2])
        if bad or tb is None or not bound or bound > 4096: continue
        tb = (tb + off) & 0xFFFFFFFF; names = set(); words = []
        for e in range(bound):
            t = slus_word(tb + 4 * e)
            if t is None or t not in lab: names = None; break
            names.add(lab[t]); words.append(t)
        res[key] = names
        if names is not None and addr_of.get(k) is not None: JTINFO[key] = (addr_of[k], m.group(2), off, tb, words, [lab[t] for t in words])
    return res
NOSP = set()   # MIPS2C_NOSP: hex addresses of vtable-slot jalr sites whose callees never read dc_mips_argsp
DEVIRT = {}    # MIPS2C_DEVIRT: hex address of a vtable-slot jalr site -> predicted callee (B55-D)
JTINFO = {}   # computed jr address -> (table lw address, its base register, lw offset, table address, entry words, entry labels)

def lui_move(mn, o):
    """register copy (move / addu / daddu / or with zero) -> (dst, src), else None"""
    o = [x.strip() for x in o]
    if mn == 'move' and len(o) == 2: return o[0], o[1]
    if mn in ('addu', 'daddu', 'or') and len(o) == 3 and 'zero' in o[1:] and o[1] != o[2]:
        return o[0], o[2] if o[1] == 'zero' else o[1]
    return None

def lui_states(body, jt, may):
    """-> (per body index fact bit set, {(reg, hi): bit}); fact (r, hi) = register r holds the lui value hi<<16 (set
    by a lui, carried by register copies) on every path (may=False) / on some path (may=True), as the instruction
    executes (itself or as a delay slot), and per index the state on entry to the instruction alone (a branch: the
    state its delay slot's pre-branch copy runs in). A call ends the facts of caller-saved registers (must) / of v0,
    v1 (may)."""
    facts = {}
    for b in body:
        if b[0] == 'ins' and b[1] == 'lui' and len(b[2]) == 2 and sx_bit(b[2][0]):
            facts.setdefault((b[2][0].strip(), num(b[2][1]) & 0xFFFF), len(facts))
    if not facts: return [0] * len(body), facts, [0] * len(body)
    mv = [m for b in body if b[0] == 'ins' and (m := lui_move(b[1], b[2])) and sx_bit(m[0])]
    grow = True
    while grow:   # copies of a lui value into other registers
        grow = False
        for d, r in mv:
            for (r2, h) in list(facts):
                if r2 == r and (d, h) not in facts: facts[(d, h)] = len(facts); grow = True
    rmask = {}
    for (r, h), x in facts.items(): rmask[r] = rmask.get(r, 0) | (1 << x)
    def kill(S, r, maybe):
        r = r.strip()
        return S & ~rmask.get(r, 0) if (not may or not maybe) else S
    def step(S, mn, o):
        if mn == 'lui' and len(o) == 2 and (o[0].strip(), num(o[1]) & 0xFFFF) in facts:
            return (S & ~rmask[o[0].strip()]) | (1 << facts[(o[0].strip(), num(o[1]) & 0xFFFF)])
        m = lui_move(mn, o)
        if m and m[0] in rmask:
            T = S & ~rmask[m[0]]
            for (r2, h), x in facts.items():
                if r2 == m[1] and S >> x & 1: T |= 1 << facts[(m[0], h)]
            return T
        if mn == 'syscall': return kill(kill(S, 'v0', False), 'v1', False)
        if not o or mn in LUI_NOWRITE or (mn in LUI_TWO_SRC and len(o) == 2): return S
        return kill(S, o[0], mn in LUI_MAYBE_ONLY)
    n = len(body); lab = {b[1]: k for k, b in enumerate(body) if b[0] == 'label'}
    jt_labels = sorted(jt) if jt is not None else [k for L, k in lab.items() if re.fullmatch(r'[LA]([0-9A-F]{8})', L)]
    meet = (lambda a, b: a | b) if may else (lambda a, b: a & b)
    st = [None] * n; work = [0] if n else []
    if n: st[0] = 0
    likely = ('beql', 'bnel', 'blezl', 'bgtzl', 'bltzl', 'bgezl', 'bc1tl', 'bc1fl', 'bc0tl', 'bc0fl')
    def succ(i, S):
        out = []; k, mn, ops = body[i]
        fl = lambda q, X: out.append((q, X)) if q < n else None
        if k == 'label': fl(i + 1, S); return out
        if mn not in BRANCH: fl(i + 1, step(S, mn, ops)); return out
        d = i + 1
        if d < n and body[d][0] == 'label': d += 1
        ds = body[d] if d < n else ('ins', 'nop', [])
        Sd = step(S, ds[1], ds[2]) if ds[0] == 'ins' else S
        nxt = d + 1
        if mn in ('jal', 'jalr'):
            for r in (CALL_KILL if not may else ('v0', 'v1')): Sd = kill(Sd, r, False)
            fl(nxt, Sd)
        elif mn == 'jr':
            if ops[0] != 'ra':
                for k2 in jt_labels: fl(k2, Sd)
        elif mn == 'j':
            if ops[0] in lab: fl(lab[ops[0]], Sd)
        else:
            t = ops[-1].strip() if ops else None
            if t in lab: fl(lab[t], Sd)
            if mn != 'b': fl(nxt, S if mn in likely else Sd)
        return out
    def run():
        while work:
            i = work.pop()
            for q, S in succ(i, st[i]):
                m = S if st[q] is None else meet(st[q], S)
                if m != st[q]: st[q] = m; work.append(q)
    run()
    slot = set()   # delay slots: executed in their branch's state (below), never entries of their own
    for i, b in enumerate(body):
        if b[0] == 'ins' and b[1] in BRANCH:
            d = i + 1
            if d < n and body[d][0] == 'label': d += 1
            slot.add(d)
    for i in range(n):   # code not reached from the entry (a second entry point of an inventory-merged body, dead code
        if st[i] is None and i not in slot:   # after an unconditional branch): its own entry with no facts
            st[i] = 0; work.append(i); run()
    use = [None] * n
    for i in range(n):
        if st[i] is None or body[i][0] != 'ins': continue
        use[i] = st[i] if use[i] is None else meet(use[i], st[i])
        if body[i][1] in BRANCH:
            d = i + 1
            if d < n and body[d][0] == 'label': d += 1
            if d < n: use[d] = st[i] if use[d] is None else meet(use[d], st[i])
    return [u or 0 for u in use], facts, [x or 0 for x in st]

def lui_bad_use(mn, o, r):
    """the instruction uses register r as more than a whole value (operand of arithmetic / an address base)"""
    for x in o[1:] if (o and mn not in SX_NOWRITE and mn not in LUI_OK_USE) else []:
        if x.strip() == r and not (mn in ('daddu', 'addu', 'or') and len(o) == 3 and 'zero' in (o[1].strip(), o[2].strip())):
            return True
    return any(re.fullmatch(r'(-?(?:0x[0-9A-Fa-f]+|\d+))?\(%s\)' % r, x.strip()) for x in o)

def R32(r): return '0u' if r.strip() == 'zero' else f'(u32){R(r)}'
def S32(r): return '0' if r.strip() == 'zero' else f'(s32){R(r)}'
def sx_ok(*rs): return CMP32 and all(sx_is(SX_NOW, r) for r in rs)

def cond(mn, ops):
    a = lambda i: f'(s64){R(ops[i])}'
    base = mn[:-1] if mn.endswith('l') and mn not in ('bc1fl', 'bc1tl') and mn != 'bnel' and mn != 'beql' else mn
    if mn in ('beql', 'bnel'): base = mn[:-1]
    if mn in ('bc1tl', 'bc1fl'): base = mn[:-1]
    if base == 'b': return '1'
    if base in ('beq', 'bne') and sx_ok(ops[0], ops[1]):
        return f'{R32(ops[0])} {"==" if base == "beq" else "!="} {R32(ops[1])}'
    if base in ('beqz', 'bnez', 'blez', 'bgtz', 'bltz', 'bgez') and sx_ok(ops[0]):
        return f'{(R32 if base in ("beqz", "bnez") else S32)(ops[0])} ' + {'beqz': '==', 'bnez': '!=', 'blez': '<=', 'bgtz': '>', 'bltz': '<', 'bgez': '>='}[base] + ' 0'
    if base == 'beq': return f'{R(ops[0])} == {R(ops[1])}'
    if base == 'bne': return f'{R(ops[0])} != {R(ops[1])}'
    if base == 'beqz': return f'{R(ops[0])} == 0'
    if base == 'bnez': return f'{R(ops[0])} != 0'
    if base == 'blez': return f'{a(0)} <= 0'
    if base == 'bgtz': return f'{a(0)} > 0'
    if base == 'bltz': return f'{a(0)} < 0'
    if base == 'bgez': return f'{a(0)} >= 0'
    if base == 'bc1t': return 'fcc'
    if base == 'bc1f': return '!fcc'
    # COP0 condition CPCOND0 = DMA channels selected by D_PCR.CPC have all completed (D_STAT.CIS), dc_ps2hw.c
    if base == 'bc0t': return 'ps2_cpcond0()'
    if base == 'bc0f': return '!ps2_cpcond0()'
    raise Unsupported('branch ' + mn)

def target(op):
    op = op.strip()
    m = re.fullmatch(r'\.\s*\+\s*4\s*\+\s*\(0x([0-9A-Fa-f]+) << 2\)', op)
    if m: raise Unsupported('relative branch')
    return op

def simple_raw(mn, o):
    """Non-control instruction -> C statement."""
    if mn == 'nop': return ''
    if mn in ('addiu', 'addi'): return f'{R(o[0])} = {s32(f"(u32){R(o[1])} + {num(o[2])}")};'
    if mn == 'daddiu': return f'{R(o[0])} = {R(o[1])} + (u64)(s64){num(o[2])};'
    if mn in ('addu', 'add'): return f'{R(o[0])} = {s32(f"(u32){R(o[1])} + (u32){R(o[2])}")};'
    if mn == 'daddu': return f'{R(o[0])} = {R(o[1])} + {R(o[2])};'
    if mn in ('subu', 'sub'): return f'{R(o[0])} = {s32(f"(u32){R(o[1])} - (u32){R(o[2])}")};'
    if mn == 'dsubu': return f'{R(o[0])} = {R(o[1])} - {R(o[2])};'
    if mn == 'negu': return f'{R(o[0])} = {s32(f"0u - (u32){R(o[1])}")};'
    if mn == 'lui': return f'{R(o[0])} = (u64)(s64)(s32)({num(o[1]) & 0xFFFF}u << 16);'
    if mn == 'ori': return f'{R(o[0])} = {R(o[1])} | {num(o[2]) & 0xFFFF}u;'
    if mn == 'andi': return f'{R(o[0])} = {R(o[1])} & {num(o[2]) & 0xFFFF}u;'
    if mn == 'xori': return f'{R(o[0])} = {R(o[1])} ^ {num(o[2]) & 0xFFFF}u;'
    if mn == 'and': return f'{R(o[0])} = {R(o[1])} & {R(o[2])};'
    if mn == 'or': return f'{R(o[0])} = {R(o[1])} | {R(o[2])};'
    if mn == 'xor': return f'{R(o[0])} = {R(o[1])} ^ {R(o[2])};'
    if mn == 'nor': return f'{R(o[0])} = ~({R(o[1])} | {R(o[2])});'
    if mn == 'not': return f'{R(o[0])} = ~{R(o[1])};'
    if mn == 'slt' and sx_ok(o[1], o[2]): return f'{R(o[0])} = {S32(o[1])} < {S32(o[2])};'
    if mn == 'sltu' and sx_ok(o[1], o[2]): return f'{R(o[0])} = {R32(o[1])} < {R32(o[2])};'
    if mn == 'slti' and sx_ok(o[1]) and -2**31 <= num(o[2]) < 2**31: return f'{R(o[0])} = {S32(o[1])} < {num(o[2])};'
    if mn == 'sltiu' and sx_ok(o[1]) and -2**31 <= num(o[2]) < 2**31:
        return f'{R(o[0])} = {R32(o[1])} < {num(o[2]) & 0xFFFFFFFF}u;'
    if mn == 'slt': return f'{R(o[0])} = (s64){R(o[1])} < (s64){R(o[2])};'
    if mn == 'sltu': return f'{R(o[0])} = {R(o[1])} < {R(o[2])};'
    if mn == 'slti': return f'{R(o[0])} = (s64){R(o[1])} < (s64){num(o[2])};'
    if mn == 'sltiu': return f'{R(o[0])} = {R(o[1])} < (u64)(s64){num(o[2])};'
    if mn == 'sll': return f'{R(o[0])} = {s32(f"(u32){R(o[1])} << {num(o[2])}")};'
    if mn == 'srl': return f'{R(o[0])} = {s32(f"(u32){R(o[1])} >> {num(o[2])}")};'
    if mn == 'sra': return f'{R(o[0])} = {s32(f"(s32){R(o[1])} >> {num(o[2])}")};'
    if mn == 'sllv': return f'{R(o[0])} = {s32(f"(u32){R(o[1])} << ({R(o[2])} & 31)")};'
    if mn == 'srlv': return f'{R(o[0])} = {s32(f"(u32){R(o[1])} >> ({R(o[2])} & 31)")};'
    if mn == 'srav': return f'{R(o[0])} = {s32(f"(s32){R(o[1])} >> ({R(o[2])} & 31)")};'
    if mn == 'dsll': return f'{R(o[0])} = {R(o[1])} << {num(o[2])};'
    if mn == 'dsrl': return f'{R(o[0])} = {R(o[1])} >> {num(o[2])};'
    if mn == 'dsll32': return f'{R(o[0])} = {R(o[1])} << {32 + num(o[2])};'
    if mn == 'sext32': return f'{R(o[0])} = (u64)(s64)(s32){R(o[1])};'   # sext32_pairs()
    if mn == 'dsrl32': return f'{R(o[0])} = {R(o[1])} >> {32 + num(o[2])};'
    if mn == 'dsra32': return f'{R(o[0])} = (u64)((s64){R(o[1])} >> {32 + num(o[2])});'
    if mn == 'dsllv': return f'{R(o[0])} = {R(o[1])} << ({R(o[2])} & 63);'
    if mn in ('mult', 'mult1'):
        d = f'{R(o[0])} = ' if len(o) == 3 and o[0] != 'zero' else ''
        src = o[1:] if len(o) == 3 else o; L, H = ('lo1', 'hi1') if mn == 'mult1' else ('lo', 'hi')
        return f'{{ s64 p = (s64)(s32){R(src[0])} * (s32){R(src[1])}; {L} = (u64)(s64)(s32)p; {H} = (u64)(s64)(s32)(p >> 32); {d + L + ";" if d else ""} }}'
    if mn in ('div', 'divu'):
        src = o[1:] if len(o) == 3 and o[0] == 'zero' else o
        t = 's32' if mn == 'div' else 'u32'
        return (f'if ((u32){R(src[1])}) {{ lo = (u64)(s64)(s32)(({t}){R(src[0])} / ({t}){R(src[1])}); '
                f'hi = (u64)(s64)(s32)(({t}){R(src[0])} % ({t}){R(src[1])}); }}')
    if mn in ('movz', 'movn') and sx_ok(o[2]): return f'if ({R32(o[2])} {"==" if mn == "movz" else "!="} 0) {R(o[0])} = {R(o[1])};'
    if mn == 'movz': return f'if ({R(o[2])} == 0) {R(o[0])} = {R(o[1])};'
    if mn == 'movn': return f'if ({R(o[2])} != 0) {R(o[0])} = {R(o[1])};'
    if mn == 'syscall':
        return 'r_v0 = (u64)(s64)(s32)ps2_syscall((s32)r_v1, (u32)r_a0, (u32)r_a1, (u32)r_a2, (u32)r_a3, (u32)r_t0);'
    # COP0 Status / interrupt enable: virtualised by the platform (dc_ps2kernel.c, KOS IRQ masking)
    if mn == 'mfc0' and o[1].strip() in ('Status', '12', '$12'): return f'{R(o[0])} = (u64)(s64)(s32)ps2_cop0_status();'
    if mn == 'mtc0' and o[1].strip() in ('Status', '12', '$12'): return f'ps2_cop0_set_status((u32){R(o[0])});'
    if mn == 'mfc0' and o[1].strip() in ('Count', '9', '$9'): return f'{R(o[0])} = (u64)(s64)(s32)ps2_cop0_count();'
    if mn == 'di': return 'ps2_di();'
    if mn == 'ei': return 'ps2_ei();'
    if mn == 'sync' or mn.startswith('sync.'): return ''   # single-core SH-4: memory barrier not needed
    if mn == 'cache' and int(o[0], 0) in (0x18, 0x1A, 0x1C):   # hit-type D-cache line op -> SH-4 purge (dc_ps2libc.c)
        return f'dc_mips_cache_line({mem(o[1])});'
    if mn in ('break', 'mfc0', 'mtc0', 'sync', 'ei', 'di', 'cache', 'eret'):
        return f'mips_trap_insn("{mn}", __func__);'   # PS2 kernel/privileged: needs a platform replacement
    if mn == 'mfhi': return f'{R(o[0])} = hi;'
    if mn == 'mflo': return f'{R(o[0])} = lo;'
    # memory
    ld = {'lb': 's8', 'lbu': 'u8', 'lh': 's16', 'lhu': 'u16', 'lw': 's32', 'lwu': 'u32', 'ld': 'u64'}
    vq = 'volatile ' if VOL_NOW else ''   # polling read (poll_loads)
    if mn in ld: return f'{R(o[0])} = (u64)(s64)*({vq}{ld[mn]}*){mem(o[1])};' if mn != 'ld' else f'{R(o[0])} = *({vq}u64*){mem(o[1])};'
    st = {'sb': 'u8', 'sh': 'u16', 'sw': 'u32', 'sd': 'u64'}
    if mn in st: return f'*({st[mn]}*){mem(o[1])} = ({st[mn]}){R(o[0])};'
    if mn == 'lq': return f'{{ u32 ea = {mem(o[1])} & ~15u; {R(o[0])} = *(u64*)ea; q_{o[0]} = *(u64*)(ea + 8); }}'
    if mn == 'sq': return f'{{ u32 ea = {mem(o[1])} & ~15u; *(u64*)ea = {R(o[0])}; *(u64*)(ea + 8) = {"0" if o[0] == "zero" else "q_" + o[0]}; }}'
    if mn in ('ldl', 'ldr'):  # unaligned 64-bit load pair (memcpy-like); ldl+ldr together = unaligned load
        return f'{{ u32 ea = {mem(o[1])}; {"ULD_L" if mn == "ldl" else "ULD_R"}({R(o[0])}, ea); }}'
    if mn == 'pcpyld': return f'{{ u64 t = {R(o[2])}; q_{o[0]} = {R(o[1])}; {R(o[0])} = t; }}'
    if mn == 'lwc1': return f'{F(o[0])} = *(f32*){mem(o[1])};'
    if mn == 'swc1': return f'*(f32*){mem(o[1])} = {F(o[0])};'
    if mn == 'mtc1': return f'{{ u32 t = (u32){R(o[0])}; memcpy(&{F(o[1])}, &t, 4); }}'
    if mn == 'mfc1': return f'{{ s32 t; memcpy(&t, &{F(o[1])}, 4); {R(o[0])} = (u64)(s64)t; }}'
    if mn == 'mov.s': return f'{F(o[0])} = {F(o[1])};'
    if mn == 'neg.s': return f'{F(o[0])} = -{F(o[1])};'
    if mn == 'abs.s': return f'{F(o[0])} = fabsf({F(o[1])});'
    if mn == 'sqrt.s': return f'{F(o[0])} = sqrtf(fabsf({F(o[1])}));'
    if mn == 'c1':   # rabbitizer leaves some EE COP1.S encodings undecoded: imm = ft<<16 | fs<<11 | fd<<6 | func
        imm = num(o[0])
        if imm & 0x3F == 4 and not (imm >> 21):   # SQRT.S fd, ft (EE: sqrt of |ft|)
            return f'f{(imm >> 6) & 31} = sqrtf(fabsf(f{(imm >> 16) & 31}));'
        raise Unsupported('c1 ' + o[0])
    if mn == 'suba.s': return f'acc = {F(o[0])} - {F(o[1])};'
    if mn == 'rsqrt.s': return f'{F(o[0])} = dc_ee_rsqrtf({F(o[1])}, {F(o[2])});'   # EE: zero divisor -> +-Fmax
    if mn == 'div.s': return f'{F(o[0])} = dc_ee_divf({F(o[1])}, {F(o[2])});'           # EE: x/0, 0/0 -> +-Fmax
    for k, op in (('add.s', '+'), ('sub.s', '-'), ('mul.s', '*')):
        if mn == k: return f'{F(o[0])} = {F(o[1])} {op} {F(o[2])};'
    if mn == 'adda.s': return f'acc = {F(o[0])} + {F(o[1])};'
    if mn == 'mula.s': return f'acc = {F(o[0])} * {F(o[1])};'
    if mn == 'madda.s': return f'acc = acc + {F(o[0])} * {F(o[1])};'
    if mn == 'msuba.s': return f'acc = acc - {F(o[0])} * {F(o[1])};'
    if mn == 'madd.s': return f'{F(o[0])} = acc + {F(o[1])} * {F(o[2])};'
    if mn == 'msub.s': return f'{F(o[0])} = acc - {F(o[1])} * {F(o[2])};'
    if mn == 'cvt.s.w': return f'{{ s32 t; memcpy(&t, &{F(o[1])}, 4); {F(o[0])} = (f32)t; }}'
    if mn == 'cvt.w.s': return f'{{ s32 t = (s32){F(o[1])}; memcpy(&{F(o[0])}, &t, 4); }}'
    if mn == 'c.lt.s': return f'fcc = {F(o[0])} < {F(o[1])};'
    if mn == 'c.le.s': return f'fcc = {F(o[0])} <= {F(o[1])};'
    if mn == 'c.eq.s': return f'fcc = {F(o[0])} == {F(o[1])};'
    if mn.startswith('v') or mn in ('lqc2', 'sqc2', 'qmtc2.ni', 'qmfc2.ni', 'qmtc2', 'qmfc2', 'qmtc2.i', 'qmfc2.i', 'cfc2.ni', 'ctc2.ni', 'cfc2', 'ctc2'):
        return vu0(mn, o)
    # EE extras
    if mn == 'pref': return ''
    if mn == 'la' and dsym(o[1]) is not None: return f'{R(o[0])} = (u64)(s64)(s32)0x{dsym(o[1]):08X}u;'
    if mn == 'la': return f'{R(o[0])} = (u64)(s64)(s32)(u32)(uintptr_t)&{o[1].strip()};'
    if mn == 'dsra': return f'{R(o[0])} = (u64)((s64){R(o[1])} >> {num(o[2])});'
    if mn == 'dsrlv': return f'{R(o[0])} = {R(o[1])} >> ({R(o[2])} & 63);'
    if mn == 'dsrav': return f'{R(o[0])} = (u64)((s64){R(o[1])} >> ({R(o[2])} & 63));'
    if mn in ('multu', 'multu1'):
        d = f'{R(o[0])} = ' if len(o) == 3 and o[0] != 'zero' else ''
        src = o[1:] if len(o) == 3 else o; L, H = ('lo1', 'hi1') if mn.endswith('1') else ('lo', 'hi')
        return f'{{ u64 p = (u64)(u32){R(src[0])} * (u32){R(src[1])}; {L} = (u64)(s64)(s32)p; {H} = (u64)(s64)(s32)(p >> 32); {d + L + ";" if d else ""} }}'
    if mn in ('madd', 'madd1', 'maddu', 'maddu1'):
        d = f'{R(o[0])} = ' if len(o) == 3 and o[0] != 'zero' else ''
        src = o[1:] if len(o) == 3 else o; L, H = ('lo1', 'hi1') if mn.endswith('1') else ('lo', 'hi')
        t = 's64' if not mn.startswith('maddu') else 'u64'; c = 's32' if t == 's64' else 'u32'
        return (f'{{ {t} p = ((({t})(u32){H} << 32) | (u32){L}) + ({t})({c}){R(src[0])} * ({c}){R(src[1])}; '
                f'{L} = (u64)(s64)(s32)p; {H} = (u64)(s64)(s32)(p >> 32); {d + L + ";" if d else ""} }}')
    if mn in ('div1', 'divu1'):
        src = o[1:] if len(o) == 3 and o[0] == 'zero' else o
        t = 's32' if mn == 'div1' else 'u32'
        return (f'if ((u32){R(src[1])}) {{ lo1 = (u64)(s64)(s32)(({t}){R(src[0])} / ({t}){R(src[1])}); '
                f'hi1 = (u64)(s64)(s32)(({t}){R(src[0])} % ({t}){R(src[1])}); }}')
    if mn == 'mflo1': return f'{R(o[0])} = lo1;'
    if mn == 'mfhi1': return f'{R(o[0])} = hi1;'
    if mn == 'mtlo': return f'lo = {R(o[0])};'
    if mn == 'mthi': return f'hi = {R(o[0])};'
    if mn == 'mtlo1': return f'lo1 = {R(o[0])};'
    if mn == 'mthi1': return f'hi1 = {R(o[0])};'
    def Q(r): return '((u64)0)' if r.strip() == 'zero' else f'q_{r.strip()}'
    if mn == 'pmfhl.lw':   # rd = {HI1.w0, LO1.w0, HI.w0, LO.w0}
        return f'{{ u64 a_ = (u32)lo | ((u64)(u32)hi << 32); u64 b_ = (u32)lo1 | ((u64)(u32)hi1 << 32); {R(o[0])} = a_; q_{o[0]} = b_; }}'
    if mn in ('por', 'pand', 'pnor', 'pxor'):
        op = {'por': '|', 'pand': '&', 'pxor': '^', 'pnor': '|'}[mn]; nt = '~' if mn == 'pnor' else ''
        return (f'{{ u64 l_ = {nt}({R(o[1])} {op} {R(o[2])}); u64 h_ = {nt}({Q(o[1])} {op} {Q(o[2])}); '
                f'{R(o[0])} = l_; q_{o[0]} = h_; }}')
    if mn == 'pcpyh':    # rd = rt halfword 0 in the 4 low halfwords, rt halfword 4 in the 4 high ones
        return (f'{{ u64 l_ = (u64)(u16){R(o[1])} * 0x0001000100010001ull, h_ = (u64)(u16){Q(o[1])} * 0x0001000100010001ull; '
                f'{R(o[0])} = l_; q_{o[0]} = h_; }}')
    if mn == 'pcpyud':   # rd.lo = rs.hi, rd.hi = rt.hi
        return f'{{ u64 l_ = {Q(o[1])}, h_ = {Q(o[2])}; {R(o[0])} = l_; q_{o[0]} = h_; }}'
    if mn == 'pextlw':   # rd = {rs.w1, rt.w1, rs.w0, rt.w0}
        return (f'{{ u64 s_ = {R(o[1])}, t_ = {R(o[2])}; {R(o[0])} = (u32)t_ | ((u64)(u32)s_ << 32); '
                f'q_{o[0]} = (t_ >> 32) | ((s_ >> 32) << 32); }}')
    if mn == 'pextuw':   # rd = {rs.w3, rt.w3, rs.w2, rt.w2}
        return (f'{{ u64 s_ = {Q(o[1])}, t_ = {Q(o[2])}; {R(o[0])} = (u32)t_ | ((u64)(u32)s_ << 32); '
                f'q_{o[0]} = (t_ >> 32) | ((s_ >> 32) << 32); }}')
    if mn == 'pexew':    # rd = {rt.w3, rt.w0, rt.w1, rt.w2} -> exchange even words: w0<->w2
        return (f'{{ u64 l_ = {R(o[1])}, h_ = {Q(o[1])}; {R(o[0])} = (u32)h_ | (l_ & 0xFFFFFFFF00000000ull); '
                f'q_{o[0]} = (u32)l_ | (h_ & 0xFFFFFFFF00000000ull); }}')
    if mn == 'prot3w':   # rotate low 3 words: rd = {rt.w3, rt.w0, rt.w2, rt.w1}
        return (f'{{ u64 l_ = {R(o[1])}, h_ = {Q(o[1])}; {R(o[0])} = (l_ >> 32) | ((u64)(u32)h_ << 32); '
                f'q_{o[0]} = (u32)l_ | (h_ & 0xFFFFFFFF00000000ull); }}')
    # lane-wise MMI (EE Core Instruction Set manual): 128-bit rs/rt as byte/halfword/word lanes, little-endian
    LANE = {  # mnemonic: (lane bits, signed, expression of a (rs lane) / b (rt lane) / s (shift amount))
        'paddb': (8, 0, 'a + b'), 'paddh': (16, 0, 'a + b'), 'psubh': (16, 0, 'a - b'),
        'paddw': (32, 0, 'a + b'), 'psubw': (32, 0, 'a - b'),
        'padduw': (32, 0, '(u32)(a + b) < a ? 0xFFFFFFFFu : a + b'),   # unsigned saturating (EE crt0 0xD0008)
        'pmaxh': (16, 1, 'a > b ? a : b'), 'pminh': (16, 1, 'a < b ? a : b'),
        'pmaxw': (32, 1, 'a > b ? a : b'), 'pminw': (32, 1, 'a < b ? a : b'),
        'pcgtb': (8, 1, 'a > b ? -1 : 0'), 'pcgth': (16, 1, 'a > b ? -1 : 0'), 'pcgtw': (32, 1, 'a > b ? -1 : 0'),
        'pceqb': (8, 0, 'a == b ? -1 : 0'), 'pceqh': (16, 0, 'a == b ? -1 : 0'), 'pceqw': (32, 0, 'a == b ? -1 : 0'),
        'psllh': (16, 0, 'b << s'), 'psrlh': (16, 0, 'b >> s'), 'psrah': (16, 1, 'b >> s'),
        'psllw': (32, 0, 'b << s'), 'psrlw': (32, 0, 'b >> s'), 'psraw': (32, 1, 'b >> s'),
    }
    if mn in LANE:
        bits, sg, ex = LANE[mn]; T = ('s' if sg else 'u') + str(bits); n = 128 // bits
        sh = mn[:3] in ('psl', 'psr')   # immediate shift: rd, rt, sa (sa uses the low 4/5 bits)
        if sh: srcs, sa = f'0, 0, {R(o[1])}, {Q(o[1])}', num(o[2]) & (bits - 1)
        else: srcs, sa = f'{R(o[1])}, {Q(o[1])}, {R(o[2])}, {Q(o[2])}', 0
        return (f'{{ u64 v_[4] = {{ {srcs} }}; {T} x_[{n}], y_[{n}], z_[{n}]; memcpy(x_, v_, 16); memcpy(y_, v_ + 2, 16); '
                f'for (int k_ = 0; k_ < {n}; k_++) {{ {T} a = x_[k_], b = y_[k_]; const int s = {sa}; (void)a; (void)s; '
                f'z_[k_] = ({T})({ex}); }} memcpy(v_, z_, 16); {R(o[0])} = v_[0]; q_{o[0]} = v_[1]; }}')
    if mn in ('pextlb', 'pextub', 'pextlh', 'pextuh', 'ppacb', 'ppach'):
        # pext[l|u][b|h]: interleave the low/high 64 bits, rt lane even, rs lane odd; ppac[b|h]: even lanes, rt low
        el = 1 if mn[-1] == 'b' else 2
        hi = mn.startswith('pextu')
        body = (f'for (int k_ = 0; k_ < {8 // el}; k_++) {{ memcpy(z_ + 2 * k_ * {el}, y_ + {8 if hi else 0} + k_ * {el}, {el}); '
                f'memcpy(z_ + (2 * k_ + 1) * {el}, x_ + {8 if hi else 0} + k_ * {el}, {el}); }}'
                if mn.startswith('pext') else
                f'for (int k_ = 0; k_ < {8 // el}; k_++) {{ memcpy(z_ + k_ * {el}, y_ + 2 * k_ * {el}, {el}); '
                f'memcpy(z_ + 8 + k_ * {el}, x_ + 2 * k_ * {el}, {el}); }}')
        return (f'{{ u64 v_[4] = {{ {R(o[1])}, {Q(o[1])}, {R(o[2])}, {Q(o[2])} }}; u8 x_[16], y_[16], z_[16]; '
                f'memcpy(x_, v_, 16); memcpy(y_, v_ + 2, 16); {body} memcpy(v_, z_, 16); {R(o[0])} = v_[0]; q_{o[0]} = v_[1]; }}')
    # SA register: mtsab rs, imm -> byte shift ((rs ^ imm) & 15) * 8; qfsrv rd, rs, rt = ({rs, rt} >> SA)[127:0]
    if mn == 'mtsab': return f'dc_ee_sa = (((u32){R(o[0])} ^ {num(o[1]) & 0xFFFF}u) & 15u) * 8u;'
    if mn == 'mtsah': return f'dc_ee_sa = (((u32){R(o[0])} ^ {num(o[1]) & 0xFFFF}u) & 7u) * 16u;'
    if mn == 'mfsa': return f'{R(o[0])} = dc_ee_sa;'
    if mn == 'mtsa': return f'dc_ee_sa = (u32){R(o[0])} & 127u;'
    if mn == 'qfsrv':
        return (f'{{ u64 v_[4] = {{ {R(o[2])}, {Q(o[2])}, {R(o[1])}, {Q(o[1])} }}; u8 b_[32]; memcpy(b_, v_, 32); '
                f'memcpy(v_, b_ + ((dc_ee_sa >> 3) & 15u), 16); {R(o[0])} = v_[0]; q_{o[0]} = v_[1]; }}')
    if mn in ('paddub', 'psubb'):
        f = ('u8', 'r = a + b; if (r > 255) r = 255;') if mn == 'paddub' else ('s8', 'r = (s8)(a - b);')
        return (f'{{ u8 x_[16], y_[16], z_[16]; u64 v_[4] = {{ {R(o[1])}, {Q(o[1])}, {R(o[2])}, {Q(o[2])} }}; '
                f'memcpy(x_, v_, 16); memcpy(y_, v_ + 2, 16); for (int k_ = 0; k_ < 16; k_++) {{ int a = ({f[0]})x_[k_], b = ({f[0]})y_[k_], r; {f[1]} z_[k_] = (u8)r; }} '
                f'memcpy(v_, z_, 16); {R(o[0])} = v_[0]; q_{o[0]} = v_[1]; }}')
    # unaligned word / doubleword (little-endian EE): byte-exact
    if mn in ('lwl', 'lwr', 'ldl', 'sdl', 'sdr', 'swl', 'swr'):
        W = 8 if mn[1] == 'd' else 4
        if mn in ('lwl', 'lwr'):
            return (f'{{ u32 ea = {mem(o[1])}; u32 n = ea & 3; u32 w = *(u32*)(ea & ~3u); u32 r = (u32){R(o[0])}; '
                    + ('r = (r & (0x00FFFFFFu >> (n * 8))) | (w << ((3 - n) * 8)); '
                       if mn == 'lwl' else 'r = n == 0 ? w : (r & ~(0xFFFFFFFFu >> (n * 8))) | (w >> (n * 8)); ')
                    + f'{R(o[0])} = (u64)(s64)(s32)r; }}')
        if mn in ('sdl', 'swl'):   # store the most-significant bytes of rt to [ea - n .. ea]
            return (f'{{ u32 ea = {mem(o[1])}; u32 n = ea & {W - 1}; u64 v = {R(o[0])}; '
                    f'for (u32 k = 0; k <= n; k++) *(u8*)(ea - n + k) = (u8)(v >> (({W - 1} - n + k) * 8)); }}')
        return (f'{{ u32 ea = {mem(o[1])}; u32 n = ea & {W - 1}; u64 v = {R(o[0])}; '   # sdr/swr: least-significant bytes to [ea .. aligned end]
                f'for (u32 k = 0; k < {W} - n; k++) *(u8*)(ea + k) = (u8)(v >> (k * 8)); }}')
    raise Unsupported(mn)

# ---------------- VU0 macro mode (COP2) ----------------
# VU0 state is CPU-global on the EE (registers persist across functions): kept in dc_mips_rt.c.
# vf0 reads as (0,0,0,1) and ignores writes. PS2 VU float arithmetic has no inf/NaN and clamps; IEEE is used
# here (docs/COMPATIBILITY.md).
VF = 'dc_vu0_vf'
def vreg(op):
    """'vf12' / 'vf12y' -> (reg, bc or None); 'Q' -> ('Q', None); 'ACC' -> ('ACC', None)"""
    op = op.strip()
    if op in ('Q', 'I', 'ACC'): return op, None
    m = re.fullmatch(r'\$?vf(\d+)([xyzw])?', op)
    if not m: raise Unsupported('vreg ' + op)
    return int(m.group(1)), m.group(2)
def vsrc(op, lane):
    r, bc = vreg(op)
    if r == 'Q': return 'dc_vu0_q'
    if r == 'I': return 'dc_vu0_i'
    if r == 'ACC': return f'dc_vu0_acc[{lane}]'
    return f'{VF}[{r}][{"xyzw".index(bc) if bc else lane}]'
def vdst(op, lane):
    r, _ = vreg(op)
    if r == 'ACC': return f'dc_vu0_acc[{lane}]'
    return f'{VF}[{r}][{lane}]' if r != 0 else f'dc_vu0_sink[{lane}]'
def vfield(op):   # 'vf3x' -> (vf index expr, lane)
    r, bc = vreg(op); return r, 'xyzw'.index(bc or 'x')
FMAC = re.compile(r'v(?:add|sub|mul|madd|msub|opmsub|opmula)a?[xyzwqi]?(?:\.[xyzw]+)?')   # the VU0 operations that set the MAC flags
def mac_marks(body):
    """`cfc2 rt, vi17` reads the MAC flags of the last FMAC operation (four instructions earlier or more in every reader: its result is
    out of the pipeline). Marks that operation ('F' after its lanes): only it computes the flags. Not in one straight line: refused."""
    body = list(body)
    for i, b in enumerate(body):
        if b[0] != 'ins' or not b[1].startswith('cfc2') or b[2][1].strip().lstrip('$') != 'vi17': continue
        j = i - 1
        while j >= 0 and body[j][0] == 'ins' and not FMAC.fullmatch(body[j][1].rstrip('F')):
            if body[j][1][0] in 'bj' or body[j][1].startswith('vcallms'): raise Unsupported('MAC flags read: ' + body[j][1])
            j -= 1
        if j < 0 or body[j][0] != 'ins': raise Unsupported('MAC flags read: no operation before it')
        n = body[j][1]
        if not n.endswith('F'): body[j] = (body[j][0], n + ('F' if '.' in n else '.xyzwF')) + tuple(body[j][2:])
    return body
def mac_flags(lanes):   # t0..t3 of the lanes written; zero: exponent 0 (denormals are flushed); the other lanes give 0
    return ('{ u32 m_ = 0, u_; ' + ' '.join(f'memcpy(&u_, &t{l}, 4); m_ |= (u_ >> 31) << {7 - l} | (u32)!(u_ & 0x7F800000u) << {3 - l};' for l in lanes)
            + ' dc_vu0_vi[17] = m_; }')
def vu0(mn, o):
    if mn == 'vnop' or mn == 'vwaitq': return ''
    # VU0 micro call: runs the translated microprogram to completion (dc_vu1.c); macro ops interlock on real HW
    if mn == 'vcallms': return f'dc_vu0_callms({num(o[0]) & 0xFFFF}u);'
    if mn == 'vcallmsr': return 'dc_vu0_callmsr();'
    if mn == 'lqc2':
        r, _ = vreg(o[0]); d = f'{VF}[{r}]' if r else 'dc_vu0_sink'
        return f'dc_vu0_lq({d}, {mem(o[1])});'   # build-zam: inline aligned 16-byte copy (a memcpy(,,16) of an unknown-alignment pointer was a libc call at -Os)
    if mn == 'sqc2':
        r, _ = vreg(o[0]); return f'dc_vu0_sq({mem(o[1])}, {VF}[{r}]);'
    if mn in ('qmtc2.ni', 'qmtc2', 'qmtc2.i'):
        r, _ = vreg(o[1]); d = f'{VF}[{r}]' if r else 'dc_vu0_sink'
        q = '((u64)0)' if o[0] == 'zero' else f'q_{o[0]}'
        return f'{{ u64 t_[2] = {{ {R(o[0])}, {q} }}; memcpy({d}, t_, 16); }}'
    if mn in ('qmfc2.ni', 'qmfc2', 'qmfc2.i'):
        r, _ = vreg(o[1]); return f'{{ u64 t_[2]; memcpy(t_, {VF}[{r}], 16); {R(o[0])} = t_[0]; q_{o[0]} = t_[1]; }}'
    if mn in ('cfc2.ni', 'cfc2'):
        m = re.fullmatch(r'\$?vi(\d+)', o[1].strip()); return f'{R(o[0])} = (u64)(s64)(s32)dc_vu0_vi[{int(m.group(1))}];'
    if mn in ('ctc2.ni', 'ctc2'):
        m = re.fullmatch(r'\$?vi(\d+)', o[1].strip()); return f'dc_vu0_vi[{int(m.group(1))}] = (u32){R(o[0])};'
    if mn == 'vdiv':
        (a, la), (b, lb) = vfield(o[1]), vfield(o[2])
        return f'dc_vu0_q = dc_ee_divf({VF}[{a}][{la}], {VF}[{b}][{lb}]);'   # VU DIV: x/0, 0/0 -> +-Fmax, sign = xor
    if mn == 'vsqrt':
        b, lb = vfield(o[1]); return f'dc_vu0_q = sqrtf(fabsf({VF}[{b}][{lb}]));'
    if mn == 'vrsqrt':
        (a, la), (b, lb) = vfield(o[1]), vfield(o[2])
        return f'dc_vu0_q = dc_ee_rsqrtf({VF}[{a}][{la}], {VF}[{b}][{lb}]);'
    base, _, dest = mn.partition('.')
    dest = dest or 'xyzw'
    mac = dest.endswith('F'); dest = dest.rstrip('F')
    lanes = ['xyzw'.index(c) for c in dest]
    def emit(expr_of):   # expr_of(lane) -> C float expression; computed into temporaries first (aliasing)
        t = ' '.join(f'f32 t{l} = {expr_of(l)};' for l in lanes)
        a = ' '.join(f'{vdst(o[0], l)} = t{l};' for l in lanes)
        return f'{{ {t} {a} {mac_flags(lanes) if mac else ""}}}'
    m = re.fullmatch(r'v(add|sub|mul|madd|msub|max|mini)(a?)([xyzwqi]?)', base)
    if m:
        op, acc, bc = m.groups()
        dst_is_acc = acc == 'a'
        srcs = o[1:] if not dst_is_acc or o[0] == 'ACC' else o
        fs, ft = srcs[0], srcs[1]
        def e(l):
            a = vsrc(fs, l); b = vsrc(ft, l)
            if op == 'add': return f'{a} + {b}'
            if op == 'sub': return f'{a} - {b}'
            if op == 'mul': return f'{a} * {b}'
            if op == 'madd': return f'dc_vu0_acc[{l}] + {a} * {b}'
            if op == 'msub': return f'dc_vu0_acc[{l}] - {a} * {b}'
            if op == 'max': return f'({a} > {b} ? {a} : {b})'
            return f'({a} < {b} ? {a} : {b})'
        if dst_is_acc:
            t = ' '.join(f'f32 t{l} = {e(l)};' for l in lanes)
            return f'{{ {t} ' + ' '.join(f'dc_vu0_acc[{l}] = t{l};' for l in lanes) + (mac_flags(lanes) if mac else '') + ' }'
        return emit(e)
    if base == 'vmove': return emit(lambda l: vsrc(o[1], l))
    if base == 'vmr32': return emit(lambda l: vsrc(o[1], (l + 1) & 3))
    if base == 'vabs': return emit(lambda l: f'fabsf({vsrc(o[1], l)})')
    mm = re.fullmatch(r'vftoi(0|4|12|15)', base)
    if mm:
        sc = 1 << int(mm.group(1))
        return emit(lambda l: f'({{ s32 i_ = (s32)({vsrc(o[1], l)} * {sc}.0f); f32 r_; memcpy(&r_, &i_, 4); r_; }})')
    mm = re.fullmatch(r'vitof(0|4|12|15)', base)
    if mm:
        sc = 1 << int(mm.group(1))
        return emit(lambda l: f'({{ s32 i_; memcpy(&i_, &{vsrc(o[1], l)}, 4); (f32)i_ / {sc}.0f; }})')
    if mac and base == 'vopmula': raise Unsupported('MAC flags of vopmula')
    if base == 'vopmula':   # ACC.xyz = fs.yzx * ft.zxy (outer product, first half)
        a, b = vreg(o[1])[0], vreg(o[2])[0]
        return (f'{{ f32 x_ = {VF}[{a}][1]*{VF}[{b}][2], y_ = {VF}[{a}][2]*{VF}[{b}][0], z_ = {VF}[{a}][0]*{VF}[{b}][1]; '
                'dc_vu0_acc[0] = x_; dc_vu0_acc[1] = y_; dc_vu0_acc[2] = z_; }')
    if base == 'vopmsub':   # fd.xyz = ACC.xyz - fs.yzx * ft.zxy
        a, b = vreg(o[1])[0], vreg(o[2])[0]
        return emit(lambda l: f'dc_vu0_acc[{l}] - {VF}[{a}][{(l + 1) % 3}] * {VF}[{b}][{(l + 2) % 3}]')
    raise Unsupported(mn)

# ---------------- PS2 hardware register access (resolved at build time) ----------------
# Within straight-line code, registers built by lui/ori/addiu hold known constants. A load/store whose effective
# address is a known PS2 hardware address (DMAC/VIF/GIF/timers 0x1000xxxx, VU memory 0x1100xxxx, GS privileged
# 0x1200xxxx) becomes a call into the native device layer (src/platform/dc_ps2hw.c). Unresolved accesses hit
# unmapped pages and fault with the trace (never silently ignored).
KNOWN = {}
HW_LO, HW_HI = 0x10000000, 0x12010000
def _sx16(v): return v - 0x10000 if v & 0x8000 else v
def hw_ea(op):
    m = re.fullmatch(r'(-?0x[0-9A-Fa-f]+|-?\d+)?\((\w+)\)', op.strip())
    if not m or m.group(2) not in KNOWN: return None
    ea = (KNOWN[m.group(2)] + num(m.group(1) or '0')) & 0xFFFFFFFF
    return ea if HW_LO <= ea < HW_HI else None
def hw_access(mn, o):
    st = {'sb': 8, 'sh': 16, 'sw': 32, 'sd': 64, 'sq': 128}; ld = {'lb': ('s8', 8), 'lbu': ('u8', 8), 'lh': ('s16', 16),
          'lhu': ('u16', 16), 'lw': ('s32', 32), 'lwu': ('u32', 32), 'ld': ('u64', 64), 'lq': ('u64', 128)}
    if mn in st and len(o) == 2:
        ea = hw_ea(o[1])
        if ea is None: return None
        if mn == 'sq': return f'dc_hw_w128(0x{ea:08X}u, {R(o[0])}, {"0" if o[0] == "zero" else "q_" + o[0]});'
        return f'dc_hw_w{st[mn]}(0x{ea:08X}u, {R(o[0])});'
    if mn in ld and len(o) == 2:
        ea = hw_ea(o[1])
        if ea is None: return None
        t, w = ld[mn]
        if mn == 'lq': return f'{{ u64 h_; {R(o[0])} = dc_hw_r128(0x{ea:08X}u, &h_); q_{o[0]} = h_; }}'
        if mn == 'ld': return f'{R(o[0])} = dc_hw_r64(0x{ea:08X}u);'
        return f'{R(o[0])} = (u64)(s64)({t})dc_hw_r{w}(0x{ea:08X}u);'
    return None
NOWRITE = {'sb', 'sh', 'sw', 'sd', 'sq', 'swc1', 'sqc2', 'sdl', 'sdr', 'swl', 'swr', 'nop', 'sync', 'mtsab', 'mtsah', 'mtsa', 'mtc1', 'mtlo', 'mthi',
           'mult', 'multu', 'div', 'divu', 'mult1', 'multu1', 'div1', 'divu1', 'ctc2.ni', 'qmtc2.ni', 'pref', 'syscall', 'di', 'ei'}
def track(mn, o):
    if mn == 'lui': KNOWN[o[0]] = (num(o[1]) & 0xFFFF) << 16; return
    if mn in ('addiu', 'daddiu') and len(o) == 3 and o[1] in KNOWN:
        KNOWN[o[0]] = (KNOWN[o[1]] + _sx16(num(o[2]) & 0xFFFF)) & 0xFFFFFFFF; return
    if mn == 'ori' and len(o) == 3 and o[1] in KNOWN:
        KNOWN[o[0]] = KNOWN[o[1]] | (num(o[2]) & 0xFFFF); return
    if mn in ('daddu', 'addu', 'or') and len(o) == 3 and o[2] == 'zero' and o[1] in KNOWN:
        KNOWN[o[0]] = KNOWN[o[1]]; return
    if o and mn not in NOWRITE and not mn.startswith('v'): KNOWN.pop(o[0].strip(), None)
    if mn in ('mult', 'multu', 'mult1', 'multu1', 'madd', 'madd1') and len(o) == 3: KNOWN.pop(o[0], None)
def simple(mn, o):
    # a register write to $zero is discarded (hand-scheduled EE padding, e.g. `dsra32 zero, ra, 3` in 0x6671A8);
    # NOWRITE ops (stores, mult/div with hi/lo side effects) keep their translation
    # (qmfc2.i zero, vf0 / cfc2.i zero, viN = wait for VU0 micro: a no-op, VU0 runs synchronously at vcallms)
    if o and o[0].strip() == 'zero' and mn not in NOWRITE and not mn.startswith(('b', 'j', 'v')) \
            and mn not in ('pmfhl.lw', 'madd', 'maddu', 'madd1', 'maddu1', 'ctc2', 'ctc2.i', 'ctc2.ni', 'qmtc2',
                           'qmtc2.i', 'qmtc2.ni', 'mtc0', 'mtc1', 'dmtc1'): return ''
    r = hw_access(mn, o)
    if r is None: r = simple_raw(mn, o)
    track(mn, o)
    return r

def f0_use(mn, ops):
    """'r': the instruction reads f0; 'w': it writes f0 without reading it; None: neither."""
    if mn == 'c1' and ops:   # undecoded sqrt.s fd, ft
        imm = num(ops[0])
        if (imm >> 16) & 31 == 0: return 'r'
        if (imm >> 6) & 31 == 0: return 'w'
        return None
    fo = [o for o in ops if re.fullmatch(r'\$?f\d+', o)]
    if not fo: return None
    writes = mn not in ('swc1', 'mfc1') and not mn.startswith('c.') and not mn.endswith('a.s')
    reads = fo[1:] if writes else fo
    if mn in ('madda.s', 'mula.s', 'adda.s', 'msuba.s', 'suba.s'): reads = fo
    if 'f0' in [F(x) for x in reads]: return 'r'
    if writes and F(fo[0]) == 'f0': return 'w'
    return None

def f0_read_after(body, i):
    """True if f0 is read after the call at body[i] before being written (float return), on any path up to the next call
    or return: branches are followed both ways (docs/ABI_AUDIT.md section 11). MW keeps nothing in f0 across a call, so
    an f0 read that the call reaches is its result. The delay slot of the next call or jump runs before it takes effect:
    `jalr t9; nop; jal func_001EC4E0; mov.s $f12, $f0` hands the first call's f0 to the second (MAutoSave FAB60, the
    card-access message timer: dt read as the stale 0.0 -> timer never ran out, AUTO_LOAD hung). A branch likely runs its
    slot only when taken. Up to 2026-12-25 the scan ended at the first branch: func_001C5E50 (boost gauge: level =
    func_001D9470 () / cost, an unsigned -> float branch in between) divided a stale f0 and the bar had no length."""
    lab = {b[1]: k for k, b in enumerate(body) if b[0] == 'label'}
    n = len(body)
    def ins_at(k):   # the next instruction (labels passed), n: none
        while k < n and body[k][0] == 'label': k += 1
        return k if k < n and body[k][0] == 'ins' else n
    todo = [ins_at(i + 1) + 1]; seen = set()   # behind the call's delay slot
    while todo:
        k = todo.pop()
        while True:
            k = ins_at(k)
            if k >= n or k in seen: break
            seen.add(k); mn, ops = body[k][1:]
            if mn not in BRANCH:
                u = f0_use(mn, ops)
                if u == 'r': return True
                if u: break
                k += 1; continue
            d = ins_at(k + 1)
            u = f0_use(*body[d][1:]) if d < n and body[d][1] not in BRANCH else None
            if u == 'r': return True
            if mn in ('j', 'jal', 'jalr', 'jr'): break
            if mn in XLIKELY: todo.append(d + 1)   # not taken: the slot is skipped
            if not u:
                if ops and ops[-1] in lab: todo.append(lab[ops[-1]])
                if mn != 'b' and mn not in XLIKELY: todo.append(d + 1)
            break
    return False

def f0_pass_after(body, i):
    """The call at body[i] reaches `jr ra` with f0 untouched on the straight-line path (labels pass, unconditional
    `b` followed): the function returns the callee's f0 (MW keeps nothing in f0 across a call, so an f0 returned
    after it is the callee's result). docs/ABI_AUDIT.md section 11."""
    lab = {b[1]: k for k, b in enumerate(body) if b[0] == 'label'}
    k = i + 1
    while k < len(body) and body[k][0] == 'label': k += 1   # delay slot (labelled in a jump-table function)
    k += 1; hops = 0; n = 0
    def fw(mn, ops):
        if mn == 'c1' and ops: return (num(ops[0]) >> 6) & 31 == 0
        fo = [o for o in ops if re.fullmatch(r'\$?f\d+', o)]
        return bool(fo) and mn not in ('swc1', 'mfc1') and not mn.startswith('c.') and not mn.endswith('a.s') and F(fo[0]) == 'f0'
    while k < len(body) and n < 80:
        n += 1; kind, mn, ops = body[k]
        if kind != 'ins': k += 1; continue
        d = k + 1
        while d < len(body) and body[d][0] == 'label': d += 1
        ds = body[d] if d < len(body) and body[d][0] == 'ins' else None
        if mn == 'jr' and ops and ops[0] == 'ra': return not (ds and fw(ds[1], ds[2]))
        if mn == 'b' and ops and ops[-1] in lab and hops < 4:
            if ds and fw(ds[1], ds[2]): return False
            k = lab[ops[-1]] + 1; hops += 1; continue
        if mn in BRANCH or fw(mn, ops): return False
        k += 1
    return False

SRC_ADDR = None

# ---------------- caller-saved argument registers over calls (build-xlate/REVIEW.md X3) ----------------
# EE calling convention: a0-a3, t0-t3 and f12-f19 are undefined after a call (the callee may write them). The
# translation keeps every register over a C call, so a value the caller set before call 1 is still passed to call 2
# (universal 8+8 list): GCC must keep up to 16 values alive across every call (spills of f12-f19 / t0-t3 around
# calls, reloads at every full-arity site). A register is STALE at a call when, on every path, an earlier call may have
# written it (argmask may-def summary of the callee: MIPS2C_MAYDEF; indirect / unknown callee: all), the function's own
# code has not written it since, and its own code does not read it after that earlier call (own-liveness; call-argument
# passing is not an own read). A stale argument is passed as an unspecified value (`asm("" : "=r"(g))`: no instruction,
# no live range) and trailing stale arguments are dropped (prefix property: the callee's extra parameters read
# unspecified registers / stack words of the caller's frame, never written). Register locals are never changed, so
# own reads are identical; only what a later callee receives in a register the caller did not set since a previous
# call changes. In the original that register holds the previous callee's leftover: ARGMASK_CLOBBER's documented
# delta (exact under the EE convention, where a0-a3 t0-t3 f12-f19 are undefined after a call; checked with
# tests/asm_c/run_m2cdiff.sh M2CDIFF_S1=1).
# E1 (ws-xlate): the may-def summary left most leftovers alive (operator delete 0xD6BF0 may write a0-a3 only, so a
# destructor kept t0-t3 / f12-f19 in callee-saved registers over it and handed all 16 to the next all-live callee:
# 8 float spills and reloads for values no compiled caller ever set). The EE convention itself is the rule now: after
# ANY call a0-a3 t0-t3 f12-f19 are leftovers, whatever the callee writes. Kept alive as before (may-def rule) is
# only what could be a deliberate hand-written pass-through: a register the function's own code reads later (as
# before), and, at each later call, a register that callee reads at its entry, its own code or a call it passes the
# register on to unwritten (argmask column 3 of the may-def file, cut to the callee's row; a vtable-slot call: a0-a3
# f12 f13 plus the slot members' union; any other computed call, PTMF helper, setjmp, row-less callee or a native new
# in this link (NATNEW): every register); the may-def rule still applies to those. So a leaf asm helper pair that
# shares a register across a call still gets it, and so does a callee that forwards it to one that reads it
# (docs/ABI_AUDIT.md section 43), while a value nothing downstream reads is dropped.
ARGR = ['a0', 'a1', 'a2', 'a3', 't0', 't1', 't2', 't3'] + [f'f{n}' for n in range(12, 20)]
ABIT = {r: 1 << k for k, r in enumerate(ARGR)}
AFULL = (1 << 16) - 1
XKILL = bool(os.environ.get('MIPS2C_MAYDEF'))   # gamelink always sets it (argmask may-def summaries); never AFULL-only
XSAVE = True
MAYDEF = {}       # func -> 16-bit may-def mask of ARGR (argmask CLOBBER summaries); missing = AFULL
OWNIN = {}        # func / `slot<N>` -> ARGR bits its own code reads at entry (argmask column 3); missing = AFULL (E1)
XPAIR = {'ldr': ('ldl', 7), 'ldl': ('ldr', -7), 'lwr': ('lwl', 3), 'lwl': ('lwr', -3)}   # second op, its offset - first's
E1X = {}         # function -> [(callee, ARGR bits its own code reads after that call)]: units kept out of E1
XBASE = 0x30F     # a0-a3 f12 f13: always passed to a vtable-slot callee (register arguments, no cost)
# A native the link defines with a prototype reads that prototype (ARGMASK_FIXED); argmask cuts its column 3 to it only
# when the row was in the ARGMASK_FIXED file of its run (column 4 `f`). gamelink writes this link's natives to
# argmask_fixed.txt next to the may-def file before translating (the warm start of the next argmask run; a unit's
# cache depends on that file): one listed there without `f` (new in this link) has a column 3 from its MIPS body, so
# its call sites keep every register (AFULL). Read by load_tables (gamelink's spawned pool workers start after the write).
NATNEW = set()
GIVEN = {}        # func -> ARGR bits some caller gives it (argmask `given`, last column `g....`); missing = all
if os.environ.get('MIPS2C_MAYDEF'):   # argmask_x.py ARGMASK_MAYDEF_OUT (same bit order: a0-a3 t0-t3 f12-f19)
    MAYDEF = {l.split()[0]: int(l.split()[1], 16) for l in open(os.environ['MIPS2C_MAYDEF']) if l.strip() and not l.startswith('slot')}
    OWNIN = {p[0]: int(p[2], 16) for p in (l.split() for l in open(os.environ['MIPS2C_MAYDEF'])) if len(p) >= 3}
    GIVEN = {p[0]: int(p[-1][1:], 16) for p in (l.split() for l in open(os.environ['MIPS2C_MAYDEF'])) if p[-1][0] == 'g'}
def natnew_load():
    NATNEW.clear(); md = os.environ.get('MIPS2C_MAYDEF')
    nf = os.path.join(os.path.dirname(os.path.abspath(md)), 'argmask_fixed.txt') if md else None
    if nf and os.path.exists(nf) and os.path.exists(md):
        NATNEW.update({p[0] for p in (l.split() for l in open(nf)) if len(p) >= 3}
                      - {p[0] for p in (l.split() for l in open(md)) if len(p) >= 4 and p[3] == 'f'})
NODEF = {'sb', 'sh', 'sw', 'sd', 'sq', 'swc1', 'sqc2', 'sdl', 'sdr', 'swl', 'swr', 'nop', 'sync', 'pref', 'cache', 'mtc0',
         'mthi', 'mtlo', 'mthi1', 'mtlo1', 'mult', 'multu', 'div', 'divu', 'mult1', 'multu1', 'div1', 'divu1', 'ctc1',
         'ctc2', 'ctc2.i', 'ctc2.ni', 'qmtc2', 'qmtc2.i', 'qmtc2.ni', 'mtsab', 'mtsah', 'mtsa', 'adda.s', 'mula.s',
         'madda.s', 'msuba.s', 'suba.s', 'di', 'ei', 'break', 'syscall', 'eret', 'vcallms', 'vcallmsr', 'lqc2'}
MERGEU = {'lwl', 'lwr', 'ldl', 'ldr', 'movz', 'movn'}   # destination is also read
XMUL3 = {'mult', 'multu', 'mult1', 'multu1'}   # EE 3-operand form `mult rd, rs, rt` also writes rd

def xregs(op):
    """argument registers named by an operand (register, f-register, or off(base))"""
    op = op.strip(); m = re.fullmatch(r'(?:-?(?:0x[0-9A-Fa-f]+|\d+))?\((\w+)\)', op)
    if m: op = m.group(1)
    op = op.lstrip('$')
    return ABIT.get(op, 0)

def x_use_def(mn, ops):
    """-> (own uses, may-defs) as ARGR bit masks for one non-call instruction. Over-approximates uses (unknown
    mnemonics read every operand) and defs (operand 0 of anything not in NODEF; mtc1 / dmtc1 write operand 1)."""
    if not ops: return 0, 0
    if mn == 'syscall': return ABIT['a0'] | ABIT['a1'] | ABIT['a2'] | ABIT['a3'] | ABIT['t0'], 0
    if mn == 'c1':   # undecoded sqrt.s fd, ft
        imm = num(ops[0]); return ABIT.get(f'f{(imm >> 16) & 31}', 0), ABIT.get(f'f{(imm >> 6) & 31}', 0)
    allr = 0
    for o in ops: allr |= xregs(o)
    if mn in ('mtc1', 'dmtc1'): return xregs(ops[0]), xregs(ops[1])
    if mn in XMUL3 and len(ops) == 3: return xregs(ops[1]) | xregs(ops[2]), xregs(ops[0])
    if mn in ('pmthi', 'pmtlo'): return allr, 0
    if mn in NODEF or mn in BRANCH or mn.startswith('c.') or mn.startswith('v'): return allr, 0
    d = xregs(ops[0]) if not re.fullmatch(r'.*\(\w+\)', ops[0].strip()) else 0
    u = 0
    for k, o in enumerate(ops):
        if k == 0 and d and mn not in MERGEU: continue
        u |= xregs(o)
    return u, d

def x_cfg(body, jt):
    """successor lists over body indices (labels pass through). Delay slots: branch i -> slot d -> targets / d+1
    (likely: i -> d -> target, i -> d+1). Calls (jal/jalr): i -> d -> d+1. jr ra / tail j: d -> exit."""
    n = len(body); lab = {b[1]: k for k, b in enumerate(body) if b[0] == 'label'}
    jt_labels = sorted(jt) if jt is not None else [k for L, k in lab.items() if re.fullmatch(r'[LA]([0-9A-F]{8})', L)]
    likely = ('beql', 'bnel', 'blezl', 'bgtzl', 'bltzl', 'bgezl', 'bc1tl', 'bc1fl', 'bc0tl', 'bc0fl')
    succ = [[] for _ in range(n)]; dslot = {}
    for i, b in enumerate(body):
        if b[0] == 'label':
            if i + 1 < n: succ[i].append(i + 1)
            continue
        mn, ops = b[1], b[2]
        if mn not in BRANCH:
            if i not in dslot and i + 1 < n: succ[i].append(i + 1)
            continue
        d = i + 1
        if d < n and body[d][0] == 'label': d += 1
        if d >= n: continue
        dslot[d] = i; succ[i].append(d); nxt = d + 1
        ts = []
        if mn in ('jal', 'jalr'): ts = [nxt]
        elif mn == 'jr': ts = [] if ops[0] == 'ra' else list(jt_labels)
        elif mn == 'j': ts = [lab[ops[0]]] if ops[0] in lab else []
        else:
            t = ops[-1].strip() if ops else None
            if t in lab: ts.append(lab[t])
            if mn != 'b':
                if mn in likely: succ[i].append(nxt)
                else: ts.append(nxt)
        succ[d] += [t for t in ts if t < n]
    return succ, dslot

def x_vslot(body, i):
    """vtable slot N of the computed call / jump at body[i]: its register comes from `lw R, 8+4N(Y)` in the same
    straight-line block (MW virtual call); None otherwise"""
    reg = body[i][2][-1] if body[i][2] else None
    for j in range(i - 1, -1, -1):
        b = body[j]
        if b[0] != 'ins' or b[1] in BRANCH: break
        if b[2] and b[2][0] == reg:
            mm = re.fullmatch(r'(-?(?:0x[0-9A-Fa-f]+|\d+))\((\w+)\)', b[2][1]) if b[1] == 'lw' and len(b[2]) > 1 else None
            if mm and num(mm.group(1)) >= 8 and not (num(mm.group(1)) - 8) % 4: return (num(mm.group(1)) - 8) // 4
            break
    return None

def x_calluse(body, i, lab):
    """ARGR bits the callee's own code may read at the call / tail jump body[i] (E1); 0 for a jump inside the body"""
    mn, ops = body[i][1], body[i][2]
    if mn in ('jal', 'j'):
        tgt = ops[0] if ops else None
        if mn == 'j' and tgt in lab: return 0
        if tgt is None or tgt in PTMF or tgt in SETJMP or tgt not in MASKS or NAME2F.get(tgt, tgt) in NATNEW: return AFULL
        ni, nf = MASKS[tgt][0], MASKS[tgt][1]
        return OWNIN.get(NAME2F.get(tgt, tgt), AFULL) & (((1 << ni) - 1) | (((1 << nf) - 1) << 8))
    if mn == 'jr' and ops and ops[0] == 'ra': return 0
    sl = x_vslot(body, i)
    return AFULL if sl is None or f'slot{sl}' not in OWNIN else XBASE | OWNIN[f'slot{sl}']

def x_analyse(body, jt, ret_float, name=None):
    """-> (kill[i], stale[i]) for call instructions i (jal/jalr): kill = ARGR bits the call leaves as leftovers,
    stale = ARGR bits that hold a previous callee's leftover on every path at the call (unspecified / dropped args)."""
    n = len(body); succ, dslot = x_cfg(body, jt)
    preds = [[] for _ in range(n)]
    for i in range(n):
        for s in succ[i]: preds[s].append(i)
    use = [0] * n; dfn = [0] * n
    for i, b in enumerate(body):
        if b[0] != 'ins': continue
        mn, ops = b[1], b[2]
        if mn in ('jal', 'j'): continue                     # call / tail: argument reads are not the function's own
        if mn in ('jalr', 'jr'): use[i] = xregs(ops[-1]) if ops else 0; continue
        use[i], dfn[i] = x_use_def(mn, ops)
        # first of an adjacent ldr/ldl (lwr/lwl) pair into one register: with the second a full definition, no read
        # of the old value (argmask.py PAIR, ULD_L / ULD_R)
        if mn in XPAIR and len(ops) == 2 and i + 1 < n and body[i + 1][0] == 'ins' and i not in dslot and i + 1 not in dslot:
            m2, o2 = body[i + 1][1], body[i + 1][2]
            ma = re.fullmatch(r'(-?(?:0x[0-9A-Fa-f]+|\d+))\((\w+)\)', ops[1].strip())
            mb = re.fullmatch(r'(-?(?:0x[0-9A-Fa-f]+|\d+))\((\w+)\)', o2[1].strip()) if len(o2) == 2 else None
            if (m2 == XPAIR[mn][0] and ma and mb and o2[0].strip() == ops[0].strip() and ma.group(2) == mb.group(2) != ops[0].strip()
                    and num(mb.group(1)) - num(ma.group(1)) == XPAIR[mn][1]):
                use[i] &= ~xregs(ops[0])
    # own liveness (backward, may): calls neither read nor write (the translation keeps every register over a call)
    live = [0] * n; work = list(range(n)); inw = [True] * n
    while work:
        i = work.pop(); inw[i] = False
        o = 0
        for s in succ[i]: o |= live[s]
        v = use[i] | (o & ~dfn[i])
        if v != live[i]:
            live[i] = v
            for p in preds[i]:
                if not inw[p]: inw[p] = True; work.append(p)
    # per call: bits 0-15 = leftovers by the may-def rule, bits 16-31 = leftovers by the EE convention (E1: every
    # argument register the function's own code does not read afterwards)
    lab = {b[1] for b in body if b[0] == 'label'}
    calls = {}; held = []
    for d, i in dslot.items():
        b = body[i]
        if b[1] in ('jal', 'jalr'):
            tgt = b[2][0] if b[1] == 'jal' else None
            md = AFULL if tgt is None or tgt in PTMF else MAYDEF.get(NAME2F.get(tgt, tgt), AFULL)
            after = live[d + 1] if d + 1 < n else 0
            if after & AFULL: held.append((tgt or 'jalr', after & AFULL))
            calls[i] = (d, (md & ~after) | ((AFULL & ~after) << 16))
    # E1 guard: a body whose own code reads an argument register after a call without writing it first relies on the
    # callee leaving that register alone: not compiler output (hand-written asm). Such a unit keeps the may-def rule
    # only, at every site (E1X lists it: tools/audit/e1_held.py, docs/ABI_AUDIT.md section 42).
    if held:
        E1X[name] = held
        calls = {i: (d, k & AFULL) for i, (d, k) in calls.items()}
    # staleness (forward, must; both rules at once): set by a call's kill, cleared by any (may-)definition
    TOP = -1; st = [TOP] * n
    # a register beyond the function's own row holds nothing at its entry: no caller gives it, or nothing reads it (argmask.py
    # `given`, docs/ABI_AUDIT.md section 46); a later computed call then gets no made-up 0 for it
    ab = 0
    if name in MASKS: ab = AFULL & ~(((1 << MASKS[name][0]) - 1) | (((1 << MASKS[name][1]) - 1) << 8))
    if n: st[0] = ab | ab << 16 | (AFULL & ~GIVEN.get(NAME2F.get(name, name), AFULL)) << 32
    work = [0] if n else []
    def out(i, s):
        s &= ~(dfn[i] | dfn[i] << 16 | dfn[i] << 32)
        if i in dslot and dslot[i] in calls: k = calls[dslot[i]][1]; s |= k | (k & AFULL) << 32
        return s
    while work:
        i = work.pop(); o = out(i, st[i])
        for s in succ[i]:
            m = o if st[s] == TOP else st[s] & o
            if m != st[s]: st[s] = m; work.append(s)
    kill = {}; stale = {}
    # E2: a tail call (`j` out of the body) passes arguments like a call and leaves nothing behind
    for d, i in dslot.items():
        if body[i][1] == 'j' and body[i][2] and body[i][2][0] not in lab: calls[i] = (d, 0)
    for i, (d, k) in calls.items():
        kill[i] = k & AFULL
        sd = st[d] if st[d] != TOP else 0
        sd = sd & ~(dfn[d] | dfn[d] << 16 | dfn[d] << 32) if st[i] != TOP else 0   # at the call: after its delay slot, before its own kill
        # a convention leftover stays an argument only for a callee whose own code reads that register (x_calluse)
        stale[i] = (sd & AFULL) | (sd >> 16 & AFULL & ~x_calluse(body, i, lab))
        # a computed call: arguments fill a0.. and f12.. in order. What lies above a register that holds no argument (written by
        # an earlier call, or not given to this function: argmask.py `given`, bits 32-47) is scratch
        if not held and body[i][1] == 'jalr':
            h = sd >> 32
            for m in (0x00FF, 0xFF00): stale[i] |= m & -(h & m & -(h & m))
    return kill, stale

XGI = '({ u32 g_; __asm__("" : "=r"(g_)); g_; })'   # unspecified value: no instruction, no live range before the call
XGF = '({ f32 g_; __asm__("" : "=f"(g_)); g_; })'

# ---------------- word copies through an FPR (lwc1 fX, a; swc1 fX, b) ----------------
# SH-4 has no fmov.s with a displacement: each float load / store builds its address first (mov rA,rB; add #k,rB), a
# mov.l does not. A straight-line lwc1 whose value is only stored again is loaded as a 32-bit word and stored from that
# word. The FPR local still gets the same bits, so a reader this pass overlooked reads the same value: the tests below
# only decide where it pays (the value is dead after the last store and GCC drops the FPR copy), not whether it is
# right. Same accesses, same width, same order.
WC_WIN = 6   # emitted lines between load and store at most: a word kept longer costs a scarce integer register
WC_LD = re.compile(r'(f\d+) = \*\(f32\*\)([^;]*);')
WC_ST = re.compile(r'\*\(f32\*\)([^;{}=]*) = (f\d+);')
WC_F = re.compile(r'\bf(?:[12]?\d|3[01])\b(?!\.)')
def word_copies(out, ret):
    """rewrite such pairs in the emitted lines; -> the word locals to declare"""
    rd = []; wr = []
    for l in out:
        t = l.replace('RET', ret).replace('ARGS', 'f12 f13 f14 f15 f16 f17 f18 f19'); r = set(); w = set()
        for m in WC_F.finditer(t): (w if re.match(r' = ', t[m.end():]) else r).add(m[0])
        rd.append(r); wr.append(w)
    exposed = set(); have = set()   # FPRs some line reads without a write before it since the last label
    for l, r, w in zip(out, rd, wr):
        if ':;' in l: have = set()
        exposed |= r - have; have |= w
    names = []
    for i, l in enumerate(out):
        m = WC_LD.fullmatch(l)
        if not m: continue
        f = m[1]; st = []; ok = False
        for j in range(i + 1, len(out)):
            if ':;' in out[j]: ok = f not in exposed; break
            if f in rd[j]:
                s = WC_ST.findall(out[j])
                if j - i > WC_WIN or len(s) != 1 or s[0][1] != f or len(re.findall(rf'\b{f}\b', out[j].replace('RET', ret))) != 1: break
                st.append(j)
            if f in wr[j]: ok = True; break
            if re.search(r'\b(?:goto|RET|switch)\b', out[j]): ok = f not in exposed; break
        if not ok or not st: continue
        n = f'wc{len(names)}'; names.append(n)
        out[i] = f'{f} = dc_ee_f({n} = *(u32*){m[2]});'
        for j in st: out[j] = WC_ST.sub(lambda q: f'*(u32*){q[1]} = {n};', out[j])
    return names

LAZYP = True
LZMAX = 2   # B53-P: param loads per t-param at most (100 units: cap 1/2/3/none = -876/-900/-880/-420 B)
def jt_dense(words):
    """B53-J: dense dispatch where it is the smaller code: about 6 B per entry (jtv word + GCC's 16-bit case offset) +
    40 B fixed vs about 11 B per distinct target in GCC's compare tree (tables with many repeated entries keep the tree)"""
    return 6 * len(words) + 40 < 11 * len(set(words))
Q128 = {'lq', 'sq', 'lqc2', 'sqc2'}
MEMW = {'sb': 1, 'lb': 1, 'lbu': 1, 'sh': 2, 'lh': 2, 'lhu': 2, 'sw': 4, 'lw': 4, 'lwu': 4, 'swc1': 4, 'lwc1': 4, 'swl': 4,
        'swr': 4, 'lwl': 4, 'lwr': 4, 'sd': 8, 'ld': 8, 'sdl': 8, 'sdr': 8, 'ldl': 8, 'ldr': 8, 'sq': 16, 'lq': 16, 'sqc2': 16,
        'lqc2': 16}
def frame_plan(body, jt, drop, rest, base, size):
    """B55-R: (16-byte alignment needed, bytes of frame[] to allocate) for the MIPS frame. r_sp starts at frame + base
    (the caller's sp) and moves only by `addiu sp, sp, k` (forward sp-offset dataflow, x_cfg).
      alignment: lq / sq / lqc2 / sqc2 ignore the low 4 address bits, so a 128-bit access to sp+k (not an X4-dropped
        save / restore) or any sp-derived address leaving the function (sp copied, stored, combined) keeps 16;
        otherwise 4 (the SH-4 stack boundary: no realignment code, and the register holding the realigned base is free).
      size: with sp never escaping and every sp-relative access at a known sp offset, frame[] ends after the highest
        byte accessed (X4-dropped saves and the unused 64-byte incoming area no longer occupy stack); else `size`.
    A callee's incoming-area copy (memcpy from dc_mips_argsp) may read past the end: stack memory, as before
    unused bytes (its arguments 9+ are the words this function stored)."""
    n = len(body); a16 = False; esc = False
    UNK = object(); TOP = None
    succ, _ = x_cfg(body, jt)
    sp = [TOP] * n
    if n: sp[0] = 0
    work = [0] if n else []
    def step(i, v):
        b = body[i]
        if v is UNK or b[0] != 'ins' or not b[2]: return v
        ops = [o.strip().lstrip('$') for o in b[2]]
        if ops[0] != 'sp' or b[1] in BRANCH or b[1] in MEMW and b[1].startswith('s'): return v   # stores do not write sp
        if b[1] in ('addiu', 'daddiu') and len(ops) == 3 and ops[1] == 'sp': return v + num(ops[2])
        return UNK
    while work:
        i = work.pop(); o = step(i, sp[i])
        for s2 in succ[i]:
            m = o if sp[s2] is TOP else (sp[s2] if sp[s2] == o else UNK)
            if m is not sp[s2] and m != sp[s2]: sp[s2] = m; work.append(s2)
    end = 0; lo = 0
    for j, b in enumerate(body):
        if b[0] != 'ins' or not b[2]: continue
        ops = [o.strip().lstrip('$') for o in b[2]]
        if not any(t == 'sp' for o in ops for t in re.findall(r'\w+', o)): continue
        if b[1] in ('addiu', 'daddiu') and ops[:2] == ['sp', 'sp']: continue
        m = re.fullmatch(r'(-?(?:0x[0-9A-Fa-f]+|\d+))?\((\w+)\)', ops[-1])
        if m and m.group(2) == 'sp' and ops[0] != 'sp' and b[1] in MEMW \
                and not any(t == 'sp' for o in ops[1:-1] for t in re.findall(r'\w+', o)):
            if j in drop or j in rest: continue
            if b[1] in Q128: a16 = True
            if sp[j] is TOP: continue   # unreachable
            if sp[j] is UNK: esc = True; continue
            w = MEMW[b[1]]; ab = base + sp[j] + (num(m.group(1)) if m.group(1) else 0)
            lo = min(lo, (ab // w) * w); end = max(end, (ab // w) * w + w)
            continue
        a16 = True; esc = True
    if esc or lo < 0: return a16, size
    return a16, max(4, min(size, (end + 3) // 4 * 4))

# ---------------- incoming stack-argument copy: the words read (i27) ----------------
# A function that reads its incoming stack arguments (EE EABI args 9+, at entry sp + 0..) copied the whole area from
# dc_mips_argsp at entry: memcpy(frame + base, argsp, inarg >= 64) through the memcpy wrap and newlib on every call
# (g67 DR: func_00289BA0, a recursive CSD node walk, 55 samples = 0.37 ms per frame in that copy). Here only the words
# its own loads can read are copied, when nothing else can read the area:
#   - sp is only moved by `addiu sp, sp, k` and only used as the base of loads / stores at a known sp offset (the
#     frame_plan dataflow): no sp-derived pointer leaves the function, so only its own loads reach frame[];
#   - every call that publishes dc_mips_argsp (its callee may read stack args at the sp it is called with) is made
#     with sp at least R below the entry sp: R = this function's inarg for a direct self call, else INARG_RMAX (every
#     translation's inarg is checked against it below; native readers take arg 9 (dc_sifrpc) or their dc_xargs slots).
# Words written before they are read need no copy either, but are copied (the read set is a superset). The bytes of
# the area this function never reads are never read by anyone, so their (uncopied) contents change nothing.
INARG_RMAX = 256
SP_UNK = object()
def sp_states(body, jt):
    """sp offset from the entry sp before each body index (frame_plan's dataflow): int, None (unreachable), SP_UNK"""
    n = len(body); succ, _ = x_cfg(body, jt)
    sp = [None] * n
    if n: sp[0] = 0
    work = [0] if n else []
    while work:
        i = work.pop(); o = sp_step(body, i, sp[i])
        for s2 in succ[i]:
            m = o if sp[s2] is None else (sp[s2] if sp[s2] == o else SP_UNK)
            if m is not sp[s2] and m != sp[s2]: sp[s2] = m; work.append(s2)
    return sp
def sp_step(body, i, v):
    b = body[i]
    if v is None or v is SP_UNK or b[0] != 'ins' or not b[2]: return v
    ops = [o.strip().lstrip('$') for o in b[2]]
    if ops[0] != 'sp' or b[1] in BRANCH or b[1] in MEMW and b[1].startswith('s'): return v
    if b[1] in ('addiu', 'daddiu') and len(ops) == 3 and ops[1] == 'sp': return v + num(ops[2])
    return SP_UNK
def inarg_words(body, jt, inarg, pubs, name):
    """-> sorted byte offsets (multiples of 4, in [0, inarg)) of the incoming-area words this function's loads can
    read; None: copy the whole area (rules above). pubs: (body index, direct target or None) of each call that
    publishes dc_mips_argsp."""
    sp = sp_states(body, jt); words = set()
    for j, b in enumerate(body):
        if b[0] != 'ins' or not b[2]: continue
        ops = [o.strip().lstrip('$') for o in b[2]]
        if not any(t == 'sp' for o in ops for t in re.findall(r'\w+', o)): continue
        if b[1] in ('addiu', 'daddiu') and len(ops) == 3 and ops[:2] == ['sp', 'sp']: continue
        m = re.fullmatch(r'(-?(?:0x[0-9A-Fa-f]+|\d+))?\((\w+)\)', ops[-1])
        if not (m and m.group(2) == 'sp' and ops[0] != 'sp' and b[1] in MEMW
                and not any(t == 'sp' for o in ops[1:-1] for t in re.findall(r'\w+', o))):
            return None   # sp copied, combined, stored, loaded into: a pointer into frame[] may leave
        if sp[j] is None: continue   # unreachable
        if sp[j] is SP_UNK: return None
        if b[1].startswith('s'): continue   # a store only changes this function's copy
        a = sp[j] + (num(m.group(1)) if m.group(1) else 0); w = MEMW[b[1]]
        if b[1] in Q128: lo = a & ~15; hi = lo + 16              # lq / lqc2 ignore the low 4 address bits
        elif b[1] in ('lwl', 'lwr'): lo = a & ~3; hi = lo + 4
        elif b[1] in ('ldl', 'ldr'): lo = a & ~7; hi = lo + 8
        else: lo = a & ~3; hi = a + w
        for k in range(max(lo, 0) & ~3, min(hi, inarg), 4): words.add(k)
    n = len(body)
    for i, tgt in pubs:
        if i is None: return None
        if sp[i] is None: continue
        d = i + 1
        while d < n and body[d][0] == 'label': d += 1
        s = sp_step(body, d, sp_step(body, i, sp[i])) if d < n else sp[i]   # after the delay slot
        if s is None: continue
        if s is SP_UNK: return None
        if s + (inarg if tgt == name else INARG_RMAX) > 0: return None
    return sorted(words)

def x_lazy(body, jt, tm):
    """-> (in[i], def[i]): ARGR bits of tm (t-params) that hold their entry value on every path reaching body[i]
    (forward must; a may-definition kills; calls and jumps write no t-register in the translation), and the may-defs"""
    n = len(body); succ, dslot = x_cfg(body, jt); dfn = [0] * n
    for i, b in enumerate(body):
        if b[0] == 'ins' and b[1] not in ('jal', 'j', 'jalr', 'jr'): dfn[i] = x_use_def(b[1], b[2])[1]
    TOP = -1; st = [TOP] * n
    if n: st[0] = tm
    work = [0] if n else []
    while work:
        i = work.pop(); o = st[i] & ~dfn[i]
        for s2 in succ[i]:
            m = o if st[s2] == TOP else st[s2] & o
            if m != st[s2]: st[s2] = m; work.append(s2)
    cyc = set(); idx = {}; low = {}; stk = []; ons = set(); c = 0
    for root in range(n):
        if root in idx: continue
        it = [(root, iter(succ[root]))]; idx[root] = low[root] = c; c += 1; stk.append(root); ons.add(root)
        while it:
            v, ws = it[-1]; adv = False
            for w in ws:
                if w not in idx:
                    idx[w] = low[w] = c; c += 1; stk.append(w); ons.add(w); it.append((w, iter(succ[w]))); adv = True; break
                if w in ons: low[v] = min(low[v], idx[w])
            if adv: continue
            it.pop()
            if it: low[it[-1][0]] = min(low[it[-1][0]], low[v])
            if low[v] == idx[v]:
                comp = []
                while True:
                    w = stk.pop(); ons.discard(w); comp.append(w)
                    if w == v: break
                if len(comp) > 1 or v in succ[v]: cyc.update(comp)
    return [x if x != TOP else 0 for x in st], dfn, cyc

def x_trunc(ni, nf, stale, wide):
    """drop trailing arguments that are leftovers on every path (prefix property); wide (64-bit) registers keep both slots"""
    while ni > 0 and stale & ABIT[ARGR[ni - 1]] and ARGR[ni - 1] not in wide: ni -= 1
    while nf > 0 and stale & ABIT[f'f{11 + nf}']: nf -= 1
    return ni, nf

# ---------------- entry-valued callee-saved saves (build-xlate/REVIEW.md X4) ----------------
# A translated function starts with s0-s7 / fp / ra = 0, gp = GP, f20-f31 = 0, q_* = 0 (C locals), so the MW prologue's
# `sq s0, 16(sp)` / `sd ra, 8(sp)` / `swc1 f20, 0(sp)` store constants into the local MIPS frame and the epilogue reloads
# them into registers that are dead after `return`. GCC must keep the stores (the frame escapes through dc_mips_argsp and
# sp-derived arguments). A save whose register still holds its entry value on every path, at a statically known sp
# offset, whose slot no other access touches, is dropped; its restores become the entry-value assignment (register state
# identical to now; only the frame slot holds an unspecified value instead of the constant).
XCS = {'s0', 's1', 's2', 's3', 's4', 's5', 's6', 's7', 'fp', 'ra', 'gp'} | {f'f{n}' for n in range(20, 32)}
def x_entry_val(r): return '0x00877F70u' if r == 'gp' else '0'

def x_saves(body, jt):
    """-> (drop: set of body indices of dropped saves, restore: {body index: reg}) """
    n = len(body); succ, dslot = x_cfg(body, jt)
    # sp offset (forward, must): int or None (unknown)
    UNV = object(); sp = [UNV] * n
    if not n: return set(), {}
    sp[0] = 0; work = [0]
    def spstep(i, s):
        b = body[i]
        if b[0] != 'ins' or s is None: return s
        mn, ops = b[1], b[2]
        if mn in ('addiu', 'daddiu') and len(ops) == 3 and ops[0].strip() == 'sp' and ops[1].strip() == 'sp': return s + num(ops[2])
        if ops and ops[0].strip() == 'sp' and mn not in NODEF and mn not in BRANCH: return None
        return s
    while work:
        i = work.pop(); o = spstep(i, sp[i])
        for s in succ[i]:
            if sp[s] is UNV: sp[s] = o; work.append(s)
            elif sp[s] is not None and sp[s] != o: sp[s] = None; work.append(s)
    # written callee-saved registers since entry (forward, may)
    W = [None] * n; W[0] = frozenset(); work = [0]
    def wstep(i, s):
        b = body[i]
        if b[0] != 'ins' or not b[2]: return s
        mn, ops = b[1], b[2]
        if mn in ('jal', 'jalr', 'j', 'jr') or mn in BRANCH: return s
        if mn in ('mtc1', 'dmtc1') and len(ops) > 1: r = ops[1].strip().lstrip('$')
        elif mn in XMUL3 and len(ops) == 3: r = ops[0].strip().lstrip('$')
        elif mn in NODEF or mn.startswith('c.') or mn in ('pmthi', 'pmtlo'): return s
        else: r = ops[0].strip().lstrip('$')
        return s | {r} if r in XCS else s
    while work:
        i = work.pop(); o = wstep(i, W[i])
        for s in succ[i]:
            m = o if W[s] is None else W[s] | o
            if m != W[s]: W[s] = m; work.append(s)
    def acc(i):   # sp-relative memory access -> (kind, reg, slot lo, width) or None; 'esc' for any other sp use
        b = body[i]
        if b[0] != 'ins': return None
        mn, ops = b[1], b[2]
        if mn in ('addiu', 'daddiu') and len(ops) == 3 and ops[0].strip() == 'sp' and ops[1].strip() == 'sp': return None
        wd = {'sd': 8, 'ld': 8, 'sq': 16, 'lq': 16, 'swc1': 4, 'lwc1': 4, 'sw': 4, 'lw': 4, 'sh': 2, 'lh': 2, 'lhu': 2,
              'sb': 1, 'lb': 1, 'lbu': 1, 'lwu': 4, 'sqc2': 16, 'lqc2': 16, 'sdl': 8, 'sdr': 8, 'ldl': 8, 'ldr': 8,
              'swl': 4, 'swr': 4, 'lwl': 4, 'lwr': 4}
        for o in ops[1:] if len(ops) > 1 else []:
            m = re.fullmatch(r'(-?(?:0x[0-9A-Fa-f]+|\d+))?\(sp\)', o.strip())
            if m and mn in wd:
                if sp[i] is None or sp[i] is UNV: return ('unk', None, 0, 0)
                lo = sp[i] + (num(m.group(1)) if m.group(1) else 0)
                if wd[mn] == 16: lo &= ~15
                return ('st' if mn.startswith('s') else 'ld', ops[0].strip().lstrip('$'), lo, wd[mn], mn)
        return None
    A = {i: a for i in range(n) if (a := acc(i))}
    if any(a[0] == 'unk' for a in A.values()): return set(), {}
    for b in body:   # sp copied into another register (frame pointer `addu fp, sp, zero`): slot accesses through the
        if b[0] != 'ins' or len(b[2]) < 2: continue   # alias are not tracked -> keep every save
        o = [x.strip() for x in b[2]]
        if o[0] != 'sp' and ((b[1] in ('daddu', 'addu', 'or', 'dsubu', 'subu') and 'sp' in o[1:] and 'zero' in o[1:])
                             or (b[1] == 'move' and o[1] == 'sp')
                             or (b[1] in ('addiu', 'daddiu') and o[1] == 'sp' and num(o[2]) == 0)): return set(), {}
    cand = {}
    for i, a in A.items():
        if a[0] == 'st' and a[1] in XCS and a[4] in ('sd', 'sq', 'swc1') and W[i] is not None and a[1] not in W[i]:
            cand[i] = a
    if not cand: return set(), {}
    drop = set(); rest = {}
    for i, a in cand.items():
        lo, hi = a[2], a[2] + a[3]; ok = True; rs = []
        for j, b in A.items():
            if j == i or b[2] + b[3] <= lo or b[2] >= hi: continue
            if b[0] == 'st' and j in cand and cand[j][1] == a[1] and cand[j][2:4] == a[2:4]: continue   # same save on another path
            if b[0] == 'ld' and b[1] == a[1] and b[2:4] == a[2:4] and b[4] == {'sd': 'ld', 'sq': 'lq', 'swc1': 'lwc1'}[a[4]]:
                rs.append(j); continue
            ok = False; break
        if ok: drop.add(i); rest.update({j: a[1] for j in rs})
    return drop, rest

def bzero_loop(body, i):
    """MWCC's inline byte clear (112 sites in the asm fallbacks / bin2asm functions):
           L: sb zero, 0x0(P) ; addiu C, C, -0x1 ; addiu P, P, 0x1 ; nop... ; bnez C, L ; nop
       (the C decrement anywhere in the body, the P increment after the store; no label inside, nop delay slot).
       From register state (P, C) at L it stores zero to bytes (u32)P .. (u32)P + n - 1 for n = (u32)C iterations
       (C is decremented with a 32-bit addiu, so the 64-bit bnez sees 0 exactly after (u32)C steps; (u32)C == 0
       would wrap 2^32 times and is left to the loop) and leaves P = sext32((u32)P + n), C = 0.
       -> (P, C, index of the bnez) or None."""
    if body[i][0] != 'label': return None
    L = body[i][1]; ins = []; j = i + 1
    while j < len(body) and body[j][0] == 'ins' and body[j][1] not in BRANCH:
        if body[j][1] != 'nop': ins.append(body[j])
        j += 1
    if j + 1 >= len(body) or body[j][0] != 'ins' or body[j][1] != 'bnez' or len(body[j][2]) != 2 or body[j][2][1] != L:
        return None
    if body[j + 1] != ('ins', 'nop', []) or len(ins) != 3: return None
    C = body[j][2][0]
    st = [k for k, b in enumerate(ins) if b[1] == 'sb' and len(b[2]) == 2 and b[2][0] == 'zero']
    if len(st) != 1: return None
    m = re.fullmatch(r'(?:0x0|0)?\((\w+)\)', ins[st[0]][2][1].strip())
    if not m: return None
    P = m.group(1)
    if P == C or P in ('zero', 'sp', 'gp', 'ra') or C in ('zero', 'sp', 'gp', 'ra'): return None
    inc = [k for k, b in enumerate(ins) if b[1] == 'addiu' and b[2][:2] == [P, P] and num(b[2][2]) == 1]
    dec = [k for k, b in enumerate(ins) if b[1] == 'addiu' and b[2][:2] == [C, C] and num(b[2][2]) == -1]
    if len(inc) != 1 or len(dec) != 1 or inc[0] < st[0]: return None
    return P, C, j

# Polling loops (docs/COMPATIBILITY.md "MW semantics: polling loops"; tools/audit/mwsem.py poll): a backward branch
# whose loop has no store, call or jump out of it and whose condition depends only on loads from addresses the loop
# does not change waits for another agent (interrupt handler, thread, hardware) to write that memory. The EE performs
# the load every iteration; a plain C load there is loop-invariant to GCC, which hoists it (the loop spins forever or
# is deleted). Those loads are emitted volatile. Linked instances: SDK 0x659B30, 0x659CC0, 0x6A5EA8.
POLL_ALU = {'nop', 'addiu', 'addu', 'daddu', 'daddiu', 'subu', 'dsubu', 'andi', 'ori', 'xori', 'and', 'or', 'xor', 'nor',
            'sll', 'srl', 'sra', 'dsll', 'dsrl', 'dsra', 'dsll32', 'dsrl32', 'dsra32', 'slt', 'sltu', 'slti', 'sltiu',
            'lui', 'move', 'sllv', 'srlv', 'srav'}
POLL_LD = {'lb', 'lbu', 'lh', 'lhu', 'lw', 'lwu', 'ld'}
VOL_NOW = False    # the load being emitted is a polling read (poll_loads)
def poll_loads(body):
    """-> body indices of the loads that decide a polling loop (see above)."""
    labs = {b[1]: k for k, b in enumerate(body) if b[0] == 'label'}
    def reg(o): o = o.strip().lstrip('$'); return None if o in ('zero', '0') else o
    out = set()
    for i, b in enumerate(body):
        if b[0] != 'ins' or b[1] not in BRANCH or b[1] in ('b', 'j', 'jal', 'jalr', 'jr') or not b[2]: continue
        j = labs.get(b[2][-1].strip())
        if j is None or j >= i or i + 1 >= len(body): continue
        rng = [(k, x) for k, x in enumerate(body[j:i + 2], j) if x[0] == 'ins']
        ok = True; wr = set()
        for k, x in rng:
            if k == i: continue
            mn, ops = x[1], x[2]
            if mn in BRANCH:
                t = labs.get(ops[-1].strip()) if ops else None
                if mn in ('b', 'j', 'jal', 'jalr', 'jr') or t is None or t < j: ok = False; break
                continue
            if mn not in POLL_ALU and mn not in POLL_LD: ok = False; break
            if mn != 'nop' and ops and reg(ops[0]): wr.add(reg(ops[0]))
        if not ok: continue
        carried = {}   # register -> its last write in the loop is a polled load (its value is read back next time)
        for _ in range(2):
            st = {}; dn = set(); lds = set(); bst = set()   # register -> 'c' loop-constant, 't' from a polled load, 'v' varies
            def rs_(r): return st[r] if r in dn else 'c' if r not in wr else 't' if carried.get(r) else 'v'
            for k, x in rng:
                mn, ops = x[1], x[2]
                if k == i: bst = {rs_(r) for r in {reg(o) for o in b[2][:-1]} - {None}}; continue   # before the delay slot
                if mn == 'nop' or mn in BRANCH or not ops or not reg(ops[0]): continue
                d = reg(ops[0]); ld_ = mn in POLL_LD
                if ld_:
                    m = re.fullmatch(r'.*\((\$?\w+)\)', ops[1].strip()); base = reg(m.group(1)) if m else None
                    v = 'v' if base and rs_(base) == 'v' else 't'
                    if v == 't': lds.add(k)
                else:
                    ss = {rs_(r) for r in {reg(o) for o in ops[1:] if re.fullmatch(r'\$?[a-z][a-z0-9]*', o.strip())} - {None}}
                    v = 'v' if 'v' in ss else 't' if 't' in ss else 'c'
                st[d] = v; dn.add(d); carried[d] = ld_ and v == 't'
        if 't' in bst and 'v' not in bst: out |= lds
    return out

def translate_func(name, body, decls, ret_float):
    global SX_NOW, VOL_NOW
    body = mac_marks(body)
    POLL = poll_loads(body)
    # computed jumps (jump tables): any instruction may be a target -> label every instruction address
    m0 = re.fullmatch(r'func_([0-9A-F]{8})', name) or (SRC_ADDR and re.fullmatch(r'([0-9A-F]{8})', SRC_ADDR))
    # named functions (e.g. SQVM_Execute) take their address from the source file name (single-function files)
    addr_of = None   # body index -> original address (jump-table functions: jt_target_labels)
    if m0 and any(b[0] == 'ins' and b[1] == 'jr' and b[2] and b[2][0] != 'ra' for b in body):
        addr = int(m0.group(1), 16); nb2 = []; have = {b[1] for b in body if b[0] == 'label'}; addr_of = {}
        for b in body:
            if b[0] in ('ins', 'word'):
                if f'L{addr:08X}' not in have and (not nb2 or nb2[-1] != ('label', f'L{addr:08X}', [])):
                    nb2.append(('label', f'A{addr:08X}', []))
                addr_of[len(nb2)] = addr; addr += 4
            nb2.append(b)
        body = nb2
    JTX = None   # build-xlate/REVIEW.md X2: per computed jump, its real targets; unreferenced A-labels removed
    JTINFO.clear()
    if XJT and addr_of is not None:
        JTX = jt_per_jr(body, addr_of)
        if all(v is not None for v in JTX.values()):
            keep = set().union(*[v for v in JTX.values() if v != 'tail'])
            nb2 = []; ao = {}
            for k, b in enumerate(body):
                if b[0] == 'label' and re.fullmatch(r'A[0-9A-F]{8}', b[1]) and b[1] not in keep: continue
                if k in addr_of: ao[len(nb2)] = addr_of[k]
                nb2.append(b)
            body = nb2; addr_of = ao
    out = []; labels = [b[1] for b in body if b[0] == 'label']; KNOWN.clear()
    used_q = set()
    # dense dispatch: the table lw records its address (jea<jr>, one register to the jr; the lw may overwrite its base)
    JTLW = {v[0]: (key, v[1], v[2]) for key, v in JTINFO.items() if jt_dense(v[4])}; JEA = set()
    # pre-decode raw words
    nb = []
    for k, mn, ops in body:
        if k == 'word':
            dmn, dops, imm = decode_word(mn)
            if imm is not None: raise Unsupported('.word branch')
            nb.append(('ins', dmn, dops))
        else: nb.append((k, mn, ops))
    body = nb
    # vtable-slot jalr sites whose slot members never read dc_mips_argsp (gamelink MIPS2C_NOSP, build-xlate/REVIEW.md
    # B53-A): body index -> original address (function start + 4 per instruction), trusted only where the original word
    # there is that very jalr (same rs), so an asm text that is not 1:1 with the binary keeps publishing
    NOSPI = set(); DVI = {}
    if (NOSP or DEVIRT) and m0:
        a = int(m0.group(1), 16)
        for k2, b2 in enumerate(body):
            if b2[0] != 'ins': continue
            if b2[1] == 'jalr' and b2[2] and (f'{a:08X}' in NOSP or f'{a:08X}' in DEVIRT):
                w2 = slus_word(a); rs = b2[2][-1].strip().lstrip('$')
                if w2 is not None and w2 >> 26 == 0 and w2 & 0x3F == 9 and rs in REGS and (w2 >> 21) & 31 == REGS.index(rs):
                    if f'{a:08X}' in NOSP: NOSPI.add(k2)
                    g = DEVIRT.get(f'{a:08X}')
                    if g and g in MASKS and g not in PTMF and g != name: DVI[k2] = g
            a += 4
    # B56-L: inline tiny translated leaves / tail-call thunks (not in computed-jump functions: their A-labels and jump
    # tables are address-ordered); the NOSP / DEVIRT site maps follow their jalr entries
    if INLINE and addr_of is None:
        ns_ = {id(body[k]) for k in NOSPI}; dv_ = {id(body[k]): g for k, g in DVI.items()}
        body = inline_calls(name, body)
        NOSPI = {k for k, b in enumerate(body) if id(b) in ns_}; DVI = {k: dv_[id(b)] for k, b in enumerate(body) if id(b) in dv_}
        labels = [b[1] for b in body if b[0] == 'label']
    body = sext32_pairs(body)
    calls = set()
    fs = [num(o[2]) for k2, m2, o in body if k2 == 'ins' and m2 in ('addiu', 'daddiu') and o[:2] == ['sp', 'sp'] and num(o[2]) < 0]
    own = max([-x for x in fs] + [0])
    # reads/writes at or above the own frame = the caller's outgoing argument area (stack args in 8-byte EABI slots,
    # varargs spill). Copied from the caller's frame at entry: at least 64 bytes, more when the function reaches
    # further (e.g. func_005388B0 reads its 17th argument at incoming +64; a fixed 64-byte copy read SH stack garbage).
    inoffs = [num(mm.group(1)) for k2, m2, o in body if k2 == 'ins' and m2 not in ('addiu', 'daddiu') for o2 in o
              if (mm := re.fullmatch(r'(-?(?:0x[0-9A-Fa-f]+|\d+))\(sp\)', o2)) and num(mm.group(1)) >= own]
    uses_inargs = bool(inoffs)
    inarg = max(64, ((max(inoffs, default=0) - own + 16 + 15) // 16) * 16)
    frame = ((own + inarg + 15) // 16) * 16   # own frame + caller arg area
    def call_v0(i):   # v0 after the call at body[i] (sx_states): mirrors call() below
        indirect = body[i][1] == 'jalr'; tgt = None if indirect else body[i][2][0]
        if f0_read_after(body, i) or (ret_float and f0_pass_after(body, i)): return None   # f0 result, v0 unchanged
        if not indirect and tgt in KEEPV0 and tgt not in PTMF: return None   # callee never writes v0: unchanged
        return True if not indirect and tgt in PTMF else not (not indirect and tgt in WRET)
    FWD = []   # B56-S: this function forwards its entry dc_mips_argsp at a tail call
    PUBS = []; PUBAT = [None, None]   # i27: (body index, direct target) of each call that publishes dc_mips_argsp
    def pubsp(tail):
        """dc_mips_argsp store before a call. EE EABI: a callee reads its stack args 9+ at the sp it is entered with. A
        tail call (`j G` / computed `jr`) leaving at this function's entry sp hands G the caller's outgoing area: the
        caller's own dc_mips_argsp, unless this function copied that area (uses_inargs: its copy at r_sp, which also
        holds its stores there). Leaving with the frame still allocated (split function, G = a tail entry) hands G this
        frame, as before (build-xlate/REVIEW.md B56-S)."""
        PUBS.append(tuple(PUBAT))
        if tail and not uses_inargs:
            FWD.append(1); return 'dc_mips_argsp = (u32)r_sp == sp0_ ? argsp_in_ : (u32)r_sp; '
        return 'dc_mips_argsp = (u32)r_sp; '
    def call(tgt, i, indirect=False, devirt=False):
        c = call_(tgt, i, indirect, devirt); q = None if indirect else QARG.get(tgt)
        return f'dc_mips_qarg[0] = r_{q}; dc_mips_qarg[1] = q_{q}; {c}' if q else c
    def call_(tgt, i, indirect, devirt):
        PUBAT[:] = [i, None if indirect else tgt]
        # f0 result: read after the call, or handed back by an f32 function (tail `j`, `jal .. jr ra` with f0 intact)
        tail = body[i][1] == 'j'
        fl = (ret_float if tail else f0_read_after(body, i)) or (ret_float and f0_pass_after(body, i))
        rt = 'f32' if fl else 'u32'
        if not indirect and tgt in SETJMP: return setjmp_call()
        if not indirect and tgt in PTMF:   # MW pmf-call helper: $t9 = &pmf is a hidden input -> explicit arg
            fn = PTMF[tgt] + ('_f' if fl else '')
            if fl: return f'{pubsp(tail)}f0 = {fn}((u32)r_t9, ARGS);'
            return f'{pubsp(tail)}r_v0 = (u64)(s64)(s32){fn}((u32)r_t9, ARGS);'
        mk = None if indirect else MASKS.get(tgt)
        # devirt: the predicted callee of an indirect site returns into r_v0 exactly as the resolve path does
        wr = not indirect and not devirt and not fl and tgt in WRET   # 64-bit v0 (argmask column 6): keep the upper half
        kv = not indirect and not devirt and not fl and tgt in KEEPV0   # callee never writes v0 (column 6 'k'): r_v0 stays the caller's
        if wr: rt = 'u64'
        stl = XST.get(i, 0) if body[i][1] in ('jal', 'jalr', 'j') else 0
        if mk or (not indirect and tgt in WIDE) or (stl and not (not indirect and tgt in PTMF)):
            ni, nf = (mk[0], mk[1]) if mk else (8, 8)
            ni, nf = x_trunc(ni, nf, stl, WIDE.get(tgt, ()) if not indirect else ())
            sl = gcc_slots(ARGI[:ni], WIDE.get(tgt, ()))
            ty = ', '.join(['u32'] * len(sl) + ['f32'] * nf) or 'void'
            fn = f'(({rt} (*)({ty}))&{tgt})' if not indirect else f'(({rt} (*)({ty}))({resolver(i)}))'
            if not indirect: calls.add(tgt)
            args = ', '.join([(XGI if k == 'one' and stl & ABIT[r] else {'one': f'(u32)r_{r}', 'lo': f'(u32)r_{r}', 'hi': f'(u32)(r_{r} >> 32)', 'pad': '0u'}[k])
                              for k, r in sl] + [XGF if stl & ABIT[f'f{12 + k}'] else f'f{12 + k}' for k in range(nf)])
            # caller sp for the callee's incoming stack args (EE EABI args 9+ at sp+0..). Skipped (MIPS2C_ARGSP=sel) only
            # when the callee provably reads none: mask column 4 = 0, which gamelink's argmask_eff keeps only for callees
            # linked as translations (argmask column 4 = this file's inoffs rule over the callee's extent; SDK-aliased,
            # decomp C/C++ and asm_c callees carry 1), and not an xargs.h GCC-ABI entry. Indirect calls, PTMF helpers,
            # unknown callees (no mask row) and computed tail calls always publish (the other emitters below).
            sp = '' if ARGSP_SEL and (mk and mk[2] == 0 and not indirect and NAME2F.get(tgt, tgt) not in XARGS or indirect and i in NOSPI) else pubsp(tail)
            if fl: return f'{sp}f0 = {fn}({args});'
            if wr: return f'{sp}r_v0 = {fn}({args});'
            if kv: return f'{sp}{fn}({args});'
            return f'{sp}r_v0 = (u64)(s64)(s32){fn}({args});'
        fn = f'((MIPS_FN_{"F" if fl else "I"})({resolver(i) if indirect else "&" + tgt}))'
        if not indirect: calls.add(tgt)
        if wr: return f'{pubsp(tail)}r_v0 = ((u64 (*)(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32))&{tgt})(ARGS);'
        args = 'ARGS'
        # EE EABI: arguments 9+ live at the caller's sp+0.. ; publish the caller sp so a callee that reads its
        # incoming argument area (translated: copies it at entry; native: reads it) sees the real values
        sp = '' if ARGSP_SEL and indirect and i in NOSPI else pubsp(tail)
        if fl: return f'{sp}f0 = {fn}({args});'
        if kv: return f'{sp}{fn}({args});'
        return f'{sp}r_v0 = (u64)(s64)(s32){fn}({args});'
    def resolver(i):
        """Resolve expression for the indirect call at body[i] (jalr / jr). Slot = `lw R, 8+4N(Y)` defining the jump
        register in the same straight-line block (MW virtual call); other definitions (callback, label between)
        can reach any wide_indirect row."""
        if WIDE_ROWS and i is not None:
            reg = body[i][2][-1] if body[i][2] else None; slot = None
            for j in range(i - 1, -1, -1):
                b = body[j]
                if b[0] != 'ins' or b[1] in BRANCH: break
                if b[2] and b[2][0] == reg:
                    mm = re.fullmatch(r'(-?(?:0x[0-9A-Fa-f]+|\d+))\((\w+)\)', b[2][1]) if b[1] == 'lw' and len(b[2]) > 1 else None
                    if mm and num(mm.group(1)) >= 8 and not (num(mm.group(1)) - 8) % 4: slot = (num(mm.group(1)) - 8) // 4
                    break
            need = set().union(*[w for sl, w in WIDE_ROWS if slot is None or sl is None or slot in sl])
            if need:   # only the upper halves a reachable row uses (others 0: one mov each)
                hs = ', '.join(f'(u32)(r_{r} >> 32)' if r in need else '0u' for r in ('a1', 'a2', 'a3'))
                if name in HOTIND: return f'mips_rs_w({sum({"a1": 1, "a2": 2, "a3": 4}[r] for r in need)}, (u32)r_jt, {hs})'
                return f'mips_resolve_w((u32)r_jt, {hs})'
        return f'{"mips_rs" if name in HOTIND else "mips_resolve"}((u32)r_jt)'
    def tailcall(i=None):
        PUBAT[:] = [i, None]
        fn = f'((MIPS_FN_{"F" if ret_float else "I"})({resolver(i)}))'
        if ret_float: return f'{pubsp(True)}f0 = {fn}(ARGS);'
        return f'{pubsp(True)}r_v0 = (u64)(s64)(s32){fn}(ARGS);'
    def fold_addr(i, slot=False, S=None):
        """addiu/ori completing a lui-built function address -> `&func_X` (SH-4 address, not the MIPS one): the base
        register holds the same lui value on every path reaching body[i] (lui_states, must). S: the state to use
        instead (the pre-branch copy of a delay slot runs in its branch's state, also when another branch targets
        the slot). Not a function start (data / mid-function address): stays the raw value."""
        k, mn, ops = body[i]
        if mn not in ('addiu', 'ori') or not FUNCS or len(ops) != 3: return None
        S = LUI_MUST[i] if S is None else S
        base = ops[1].strip(); his = [h for (r, h), x in LUI_FACTS.items() if r == base and S >> x & 1]
        if len(his) != 1: return None
        v = (his[0] << 16) + (num(ops[2]) if mn == 'addiu' else num(ops[2]) & 0xFFFF)
        v &= 0xFFFFFFFF
        if v not in FUNCS: return None
        wide_addr(v); f = f'func_{v:08X}'; calls.add(f)
        return f'{R(ops[0])} = (u64)(s64)(s32)(u32)(uintptr_t)&{f};'
    jt = jt_target_labels(body, addr_of) if addr_of is not None else None
    XDROP, XREST = x_saves(body, jt) if XSAVE else (set(), {})
    NARROW = []
    sxs = sx_states(body, SX_ALL & ~sum(sx_bit(r) for r in {*WIDE.get(name, ()), *([QARG[name]] if name in QARG else [])}), call_v0, XREST, NARROW) if CMP32 \
        else [0] * len(body)
    NARROW = NARROW[0] if NARROW else 0
    if name in WRET: NARROW &= ~sx_bit('v0')   # a tail call (`j G`, computed `jr`) returns G's u64 v0 through r_v0
    LUI_MUST, LUI_FACTS, LUI_AT = lui_states(body, jt, False) if FUNCS else ([0] * len(body), {}, [0] * len(body))
    XK, XST = x_analyse(body, jt, ret_float, name) if XKILL else ({}, {})
    def xsimple(j, mn, ops):   # entry-valued save dropped / its restore = the entry value (REVIEW.md X4)
        if j in XDROP: return ''
        if j in XREST:
            r = XREST[j]
            if re.fullmatch(r'f\d+', r): return f'{r} = 0;'
            return f'r_{r} = {x_entry_val(r)};' + (f' q_{r} = 0;' if mn == 'lq' else '')
        return simple(mn, ops)
    # lazy stack parameters (build-xlate/REVIEW.md B53-P): t0-t3 arrive in the caller's stack slots (volatile params,
    # never written). A read of t0-t3 that sees the entry value on every path (forward must; calls write no register
    # in the translation, X3) reads the param itself (one load at the use) instead of the local copied at entry, so
    # GCC no longer keeps that copy live across the body (a callee-saved register, its push / pop). Reads inside a
    # loop keep the local. The entry copy is dropped only when the finished body never reads r_tN at all.
    ni0 = MASKS[name][0] if name in MASKS else 8; wset0 = WIDE.get(name, set())
    LZP = {r: f'LZM_{r}_' for r in ARGI[4:ni0] if r not in wset0 and r != QARG.get(name)} if LAZYP else {}   # marker, resolved at the end
    LZIN, LZDF, LZCYC = x_lazy(body, jt, sum(ABIT[r] for r in LZP)) if LZP else ([0] * len(body), [0] * len(body), set())
    def lz(t, m, df=0, i=None):
        """substitute entry-valued t-param reads (mask m) in the C text t of instruction i (defs df). Inside a loop
        (i in a CFG cycle) own reads keep the local (no load per iteration); call arguments are always substituted."""
        if not m or not t: return t
        for r, e in LZP.items():
            if not m & ABIT[r]: continue
            pat = re.compile(r'\br_' + r + r'\b')
            if not pat.search(t): continue
            if i is not None and i in LZCYC: continue
            if df & ABIT[r]:   # the instruction writes r: only a single `r_X = expr;` statement is rewritten
                pre = f'r_{r} = '
                if t.startswith(pre) and t.endswith(';') and t.count(';') == 1: t = pre + pat.sub(e, t[len(pre):])
            else: t = pat.sub(e, t)
        return t
    def lzc(t, m):   # call text: universal argument list expanded, then the entry-valued t-params substituted
        return lz(t.replace('ARGS', '(u32)r_a0, (u32)r_a1, (u32)r_a2, (u32)r_a3, (u32)r_t0, (u32)r_t1, (u32)r_t2, (u32)r_t3, f12, f13, f14, f15, f16, f17, f18, f19'), m)
    LUI_MAY, _, _ = lui_states(body, jt, True) if FUNCS else ([0] * len(body), {}, [0] * len(body))
    LUI_BAD = set()   # lui values some path carries (in any register) into an arithmetic / addressing use: a lui of
    for j, b in enumerate(body):   # such a value is never emitted as &func_X
        if b[0] == 'ins' and LUI_MAY[j]:
            for (r, h), x in LUI_FACTS.items():
                if LUI_MAY[j] >> x & 1 and lui_bad_use(b[1], b[2], r): LUI_BAD.add(h)
    i = 0; bz_end = {}   # body index -> label closing a byte-clear loop (bzero_loop)
    while i < len(body):
        if i in bz_end: out.append(f'{bz_end.pop(i)}:;')
        k, mn, ops = body[i]
        if k == 'label':
            out.append(f'{mn}:;'); KNOWN.clear()
            bz = BZERO and bzero_loop(body, i)
            if bz:   # whole loop as one memset (newlib: aligned word stores); same final P / C; else the loop
                P, C, j = bz; n = f'(u32){R(C)}'; p0 = f'(u32){R(P)}'
                out.append(f'if ({n} != 0 && {p0} + {n} > {p0}) {{ memset((void *)(uintptr_t){p0}, 0, {n}); '
                           f'{R(P)} = {s32(f"{p0} + {n}")}; {R(C)} = 0; goto {mn}_bz; }}')
                bz_end[j + 2] = f'{mn}_bz'
            i += 1; continue
        SX_NOW = sxs[i]
        if mn in BRANCH:
            ds = body[i + 1] if i + 1 < len(body) else ('ins', 'nop', [])
            ds_label = None
            if ds[0] == 'label':   # another branch targets this delay slot: emit it again after the label
                ds_label = ds[1]; ds = body[i + 2] if i + 2 < len(body) else ('ins', 'nop', [])
            if ds[0] != 'ins' or ds[1] in BRANCH: raise Unsupported('delay slot')
            dpos = i + 2 if ds_label else i + 1; SX_NOW = sxs[dpos] if dpos < len(body) else 0
            VOL_NOW = dpos in POLL
            dss = fold_addr(dpos, True, LUI_AT[i]) or xsimple(dpos, ds[1], ds[2])   # this copy runs in the branch's state
            VOL_NOW = False
            dss = lz(dss, LZIN[dpos], LZDF[dpos], dpos) if dpos < len(body) else dss
            mafter = (LZIN[dpos] & ~LZDF[dpos]) if dpos < len(body) else 0   # after the delay slot (call / jump)
            SX_NOW = sxs[i]
            likely = mn in ('beql', 'bnel', 'blezl', 'bgtzl', 'bltzl', 'bgezl', 'bc1tl', 'bc1fl', 'bc0tl', 'bc0fl')
            if mn == 'jal':
                out.append(dss); out.append(lzc(call(ops[0], i), mafter))
            elif mn == 'jalr':
                tgt = ops[-1]
                out.append(f'{{ u64 jt = {lz(R(tgt), LZIN[i], 0, i)}; {dss} r_jt = jt; }}')
                if i in DVI:   # predicted target (B55-D): direct call with its own argument mask when the slot holds it
                    g = DVI[i]
                    out.append(f'if ((u32)r_jt == (u32)(uintptr_t)&{g}) {{ {lzc(call(g, i, devirt=True), mafter)} }}'
                               f' else {{ {lzc(call("jt", i, True), mafter)} }}')
                else: out.append(lzc(call('jt', i, True), mafter))
            elif mn == 'jr':
                if ops[0] == 'ra':
                    out.append(dss); out.append('return RET;')
                else:
                    ji = JTINFO.get(addr_of.get(i)) if JTX is not None and addr_of is not None else None
                    if ji is not None and jt_dense(ji[4]):   # otherwise GCC's compare tree is smaller
                        # dense dispatch (build-xlate/REVIEW.md B53-J): index from the table address register, checked
                        # against the table's original words (a mismatch searches them); target = the label of jt
                        _, _, _, tb, words, labs = ji; nw = len(words); vn = f'jtv{i}'; kk = addr_of.get(i)
                        out.append(f'{{ static const u32 {vn}[{nw}] = {{' + ', '.join(f'0x{w:08X}u' for w in words) + '};')
                        je0 = f'(jea{kk:08X} - 0x{tb:08X}u) >> 2' if kk in JEA else f'{nw}u'   # lw in a delay slot: search
                        out.append(f'u32 jt = (u32){lz(R(ops[0]), LZIN[i], 0, i)}; u32 je = {je0}; {dss}')
                        out.append(f'if (je >= {nw}u || {vn}[je] != jt) for (je = 0; je < {nw}u && {vn}[je] != jt; je++);')
                        out.append('switch (je) {')
                        for e, L in enumerate(labs): out.append(f'case {e}u: goto {L};')
                        out.append(f'default: r_jt = jt; {lzc(tailcall(i), mafter)} return RET; }} }}')
                    else:
                        out.append(f'{{ u32 jt = (u32){lz(R(ops[0]), LZIN[i], 0, i)}; {dss} switch (jt) {{')
                        tset = JTX.get(addr_of.get(i)) if JTX is not None and addr_of is not None else None
                        for L in (labels if tset is None else sorted(tset) if tset != 'tail' else ()):
                            m = re.fullmatch(r'[LA]([0-9A-F]{8})', L)
                            if m: out.append(f'case 0x{m.group(1)}u: goto {L};')
                        # not one of this function's instruction addresses: indirect tail call (vtable/callback
                        # pointer, already SH-4 after fnptr patching or a PS2 address resolved at run time)
                        out.append(f'default: r_jt = jt; {lzc(tailcall(i), mafter)} return RET; }} }}')
            elif mn == 'j':
                t = ops[0]
                if t in labels: out.append(dss); out.append(f'goto {t};')
                else: out.append(dss); out.append(lzc(call(t, i), mafter)); out.append('return RET;')
            else:
                t = target(ops[-1]); c = lz(cond(mn, ops[:-1]), LZIN[i], 0, i)
                if t not in labels: raise Unsupported('branch target ' + t)
                if likely: out.append(f'if ({c}) {{ {dss} goto {t}; }}')
                else: out.append(f'{{ int bc = ({c}); {dss} if (bc) goto {t}; }}')
            if ds_label:
                skip = f'{ds_label}_ds'
                # fall-through never re-executes the slot: a normal branch / jal already ran it, a likely branch
                # annuls it when not taken (MIPS semantics); only the jump INTO the delay slot runs it
                out.append(f'goto {skip};')
                out.append(f'{ds_label}:;'); out.append(dss); out.append(f'{skip}:;')
                KNOWN.clear(); i += 3; continue
            KNOWN.clear(); i += 2; continue   # control flow: constants no longer known
        if mn == 'lui' and FUNCS and ((num(ops[1]) & 0xFFFF) << 16) in FUNCS:
            # a lone lui can build a 64 KiB-aligned function address: valid if no addiu/ori completes it
            v = (num(ops[1]) & 0xFFFF) << 16
            if (ops[0].strip(), num(ops[1]) & 0xFFFF) in LUI_FACTS and num(ops[1]) & 0xFFFF not in LUI_BAD:
                wide_addr(v); f = f'func_{v:08X}'; calls.add(f)
                out.append(f'{R(ops[0])} = (u64)(s64)(s32)(u32)(uintptr_t)&{f};'); KNOWN.pop(ops[0], None); i += 1; continue
        if JTLW and addr_of is not None and addr_of.get(i) in JTLW:
            kk, xr, off = JTLW[addr_of[i]]; JEA.add(kk)
            out.append(lz(f'jea{kk:08X} = (u32){R(xr)} + 0x{off & 0xFFFFFFFF:X}u;', LZIN[i], 0, i))
        fa = fold_addr(i)
        if fa: out.append(lz(fa, LZIN[i], LZDF[i], i)); KNOWN.pop(ops[0], None); i += 1; continue
        VOL_NOW = i in POLL; st_ = xsimple(i, mn, ops); VOL_NOW = False
        out.append(lz(st_, LZIN[i], LZDF[i], i)); i += 1
    for lb in bz_end.values(): out.append(f'{lb}:;')
    for m in re.finditer(r'\bq_(\w+)', '\n'.join(out)): used_q.add(m.group(1))
    if name in QARG: used_q.add(QARG[name])
    ret = 'f0' if ret_float else 'r_v0' if name in WRET else '(u32)r_v0'
    wcs = word_copies(out, ret)
    rtype = 'f32' if ret_float else 'u64' if name in WRET else 'u32'
    regs = ', '.join(['r_' + r for r in REGS[1:] if not NARROW >> REGS.index(r) & 1] + ['r_jt'])
    regs32 = ', '.join('r_' + r for r in REGS[1:] if NARROW >> REGS.index(r) & 1)
    if regs32: regs += f'; dc_sx {regs32}'
    if wcs: regs += '; u32 ' + ', '.join(wcs)
    qs = ''.join(f' u64 q_{q} = 0;' for q in sorted(used_q) if q != 'zero') + ''.join(f' u32 jea{k:08X} = 0;' for k in sorted(JEA))
    ni, nf = (MASKS[name][0], MASKS[name][1]) if name in MASKS else (8, 8)
    sl = gcc_slots(ARGI[:ni], WIDE.get(name, ()))
    # int slots 4+ arrive on the stack, in the CALLER's outgoing area (SH-4 GCC: args 5-8 at entry sp+0..15). The
    # callee owns those words, and GCC may reuse a parameter's slot as the home of a variable it coalesces with
    # (out-of-SSA: r_t0 = (s32)t0_ -> r_t0 lives in t0_'s slot). A decomp caller that declares fewer args reserves no
    # such area: the store overwrites the caller's frame (func_004FDCE0 wrote 0x10 into FC550's saved PR -> pc 0x10,
    # docs/COMPATIBILITY.md). volatile keeps every stack parameter a read-only memory object: no coalescing, no stores.
    params = ', '.join([('volatile ' if i >= 4 else '') + {'one': f'u32 {r}_', 'lo': f'u32 {r}_lo', 'hi': f'u32 {r}_hi',
                                                           'pad': f'u32 pad{i}_'}[k]
                        for i, (k, r) in enumerate(sl)] + [f'f32 f{12 + k}_' for k in range(nf)]) or 'void'
    wset = WIDE.get(name, set())
    fa16, fsize = frame_plan(body, jt, XDROP, XREST, frame - inarg, frame)
    if uses_inargs: fsize = frame   # the incoming-area copy fills frame[frame - inarg, frame)
    inarg_copy = ''
    if uses_inargs:
        rw = inarg_words(body, jt, inarg, PUBS, name)
        full = f'memcpy(frame + {frame - inarg}, (const void *)(uintptr_t)dc_mips_argsp, {inarg});'
        if rw is None: inarg_copy = f' {full}   /* incoming stack args */'
        elif not rw: inarg_copy = '   /* incoming stack args: none read before written (i27) */'
        else:   # 4-byte words (EE sp is 8-aligned; any other argsp takes the old byte copy)
            cp = ' '.join(f'f_[{k // 4}] = a_[{k // 4}];' for k in rw)
            inarg_copy = (f' {{ const u32 s_ = dc_mips_argsp; if (__builtin_expect(s_ & 3u, 0)) memcpy(frame + {frame - inarg}, '
                          f'(const void *)(uintptr_t)s_, {inarg}); else {{ u32 *f_ = '
                          f'(u32 *)(void *)(frame + {frame - inarg}); const u32 *a_ = (const u32 *)(uintptr_t)s_; {cp} }} }}'
                          f'   /* incoming stack args: the words read (i27) */')
    body_txt = '\n'.join('  ' + l for l in out if l)
    body_txt = body_txt.replace('RET', ret).replace('ARGS', '(u32)r_a0, (u32)r_a1, (u32)r_a2, (u32)r_a3, (u32)r_t0, (u32)r_t1, (u32)r_t2, (u32)r_t3, f12, f13, f14, f15, f16, f17, f18, f19')
    # per t-param, all or nothing: the reads become param loads only if no read of the local is left (its entry copy
    # then dies) and there are at most LZMAX of them (each costs a load; a register copy costs a push / pop + 1 move
    # per use); otherwise the markers go back to the local (the base translation)
    LZDROP = set()
    for r in LZP:
        k = body_txt.count(f'LZM_{r}_'); rd = re.search(r'\br_' + r + r'\b(?!\s*=[^=])', body_txt)
        if not rd and k <= LZMAX: LZDROP.add(r); body_txt = body_txt.replace(f'LZM_{r}_', f'((u64)(s64)(s32){r}_)')
        else: body_txt = body_txt.replace(f'LZM_{r}_', f'r_{r}')
    head = [f'extern "C" {rtype} {name}({params}) {{',
            f'  u64 {regs};{qs} u64 hi = 0, lo = 0, hi1 = 0, lo1 = 0; int fcc = 0; f32 acc = 0;',
            '  f32 f0=0,f1=0,f2=0,f3=0,f4=0,f5=0,f6=0,f7=0,f8=0,f9=0,f10=0,f11=0,'
            + ','.join(f'f{12 + k}=' + (f'f{12 + k}_' if k < nf else '0') for k in range(8))
            + ',f20=0,f21=0,f22=0,f23=0,f24=0,f25=0,f26=0,f27=0,f28=0,f29=0,f30=0,f31=0;',
            f'  static u8 __attribute__((aligned(16))) dummy; (void)dummy; u8 frame[{fsize}] __attribute__((aligned({16 if fa16 else 4})));',
            '  r_at=r_v0=r_v1=r_t4=r_t5=r_t6=r_t7=r_s0=r_s1=r_s2=r_s3=r_s4=r_s5=r_s6=r_s7=r_t8=r_t9=r_k0=r_k1=r_fp=r_ra=r_jt=0;',
            '  ' + ' '.join(f'r_{r}=' + ((f'(u64){r}_lo | ((u64){r}_hi << 32);' if r in wset else f'(u64)(s64)(s32){r}_;')
                                         if k < ni and r not in LZDROP else '0;') for k, r in enumerate(ARGI)),
            f'  r_gp = 0x{GP:08X}u; r_sp = (u64)(s64)(s32)(u32)(uintptr_t)(frame + {frame - inarg});' + inarg_copy,
            ] + ([f'  r_{QARG[name]} = dc_mips_qarg[0]; q_{QARG[name]} = dc_mips_qarg[1];'] if name in QARG else []) + (['  const u32 sp0_ = (u32)r_sp, argsp_in_ = dc_mips_argsp;   /* caller\'s area for tail calls (B56-S) */'] if FWD else []) + ([f'  dc_trace[dc_trace_i++ & 31] = 0x{(int(m0.group(1), 16) if m0 else 0):08X}u;'] if TRACE else [])
    # callee half of the selective dc_mips_argsp contract: a body that copies incoming stack args while its own row says
    # column 4 = 0 would read a stale area (its callers skip the store): fail the unit loudly instead
    if uses_inargs and inarg > INARG_RMAX:   # i27: callers' partial copies assume a callee reads at most this far
        head.insert(0, f'#error "mips2c: {name} reads incoming stack args up to +{inarg} > INARG_RMAX {INARG_RMAX}"')
    if ARGSP_SEL and uses_inargs and MASKS.get(NAME2F.get(name, name), (0, 0, 1))[2] == 0:
        head.insert(0, f'#error "mips2c: {name} reads incoming stack args (+{min(inoffs) - own}..+{max(inoffs) - own}) but its argmask column 4 is 0: callers skip dc_mips_argsp"')
    return '\n'.join(head) + '\n' + body_txt + '\n  return ' + ret + ';\n}\n', calls

# MW runtime pointer-to-member call helpers take $t9 (= &pmf) as a hidden input that the universal 8+8 call ABI
# drops; call sites pass it explicitly to the native equivalents in src/platform/dc_ptmf.c
PTMF = {'func_0053A030': 'dc_ptmf_scall', '__ptmf_scall': 'dc_ptmf_scall',
        'func_0053A070': 'dc_ptmf_scall4', '__ptmf_scall4': 'dc_ptmf_scall4'}
# EE newlib setjmp (0x00680CC0): translated as a function it saved its own zeroed register locals, and the paired
# longjmp (0x00680D18, src/game/sdk_map.txt -> dc_mips_longjmp) returned to its caller instead of unwinding. Each call
# site gets a native setjmp in the translated caller's own frame instead (C jmp_buf in the original's buffer, which
# nothing else reads); the registers the EE setjmp saves are kept in a volatile local and restored on the second
# return, as the EE longjmp restores them (src/platform/dc_mips_rt.c).
SETJMP = {'func_00680CC0', 'setjmp'}
SJ_REGS = ('s0', 's1', 's2', 's3', 's4', 's5', 's6', 's7', 'fp', 'sp', 'ra')
def setjmp_call():
    sv = ' '.join(f'sj_r[{2 * k}] = r_{r}; sj_r[{2 * k + 1}] = q_{r};' for k, r in enumerate(SJ_REGS))
    sv += ' ' + ' '.join(f'sj_f[{k}] = f{24 + k};' for k in range(8))
    ld = ' '.join(f'r_{r} = sj_r[{2 * k}]; q_{r} = sj_r[{2 * k + 1}];' for k, r in enumerate(SJ_REGS))
    ld += ' ' + ' '.join(f'f{24 + k} = sj_f[{k}];' for k in range(8))
    return (f'{{ volatile u64 sj_r[{2 * len(SJ_REGS)}]; volatile f32 sj_f[8]; {sv} '
            f'if (setjmp(*(jmp_buf *)(uintptr_t)(u32)r_a0) == 0) r_v0 = 0; '
            f'else {{ {ld} r_v0 = (u64)(s64)(s32)dc_mips_ljval; }} }}')
PTMF_DECL = ''.join(f'extern "C" {r} {n}{x}(u32, u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);\n'
                    for n in ('dc_ptmf_scall', 'dc_ptmf_scall4') for r, x in (('u32', ''), ('f32', '_f')))
PRELUDE = '''/* generated by ports/dreamcast/tools/mips2c.py from a decomp asm fallback -- do not edit */
#include <stdint.h>
#include <string.h>
#include <math.h>
typedef uint8_t u8; typedef int8_t s8; typedef uint16_t u16; typedef int16_t s16;
typedef uint32_t u32; typedef int32_t s32; typedef uint64_t u64; typedef int64_t s64; typedef float f32;
/* 32-bit register image (mips2c sx_states narrow): a register that holds a sign-extended 32-bit value after every write is stored in
 * 32 bits and read sign-extended, which is exact for every read; GCC then keeps one SH-4 register, not two */
struct dc_sx {
    u32 w;
    __attribute__((always_inline)) operator u64() const { return (u64)(s64)(s32)w; }
    __attribute__((always_inline)) dc_sx &operator=(u64 x) { w = (u32)x; return *this; }
};
typedef u32 (*MIPS_FN_I)(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
typedef f32 (*MIPS_FN_F)(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
extern "C" void mips_bad_jump(const char *fn, u32 target);
extern "C" void mips_trap_insn(const char *insn, const char *fn);
extern "C" void dc_mips_cache_line(u32 ea);
extern "C" u32 ps2_cop0_status(void); extern "C" void ps2_cop0_set_status(u32); extern "C" u32 ps2_cop0_count(void);
extern "C" void ps2_di(void); extern "C" void ps2_ei(void); extern "C" int ps2_cpcond0(void); extern "C" u32 dc_ee_sa; extern "C" void dc_vu0_callms(u32); extern "C" void dc_vu0_callmsr(void);
extern "C" u32 ps2_syscall(s32 num, u32 a0, u32 a1, u32 a2, u32 a3, u32 t0);
extern "C" void *mips_resolve(u32 addr);
extern "C" void *mips_resolve_w(u32 addr, u32 hi_a1, u32 hi_a2, u32 hi_a3);
/* hot computed call (src/game/hot_indirect.txt): a word >= 0x40000000 is the code itself (make_psdata --fnptr puts linked addresses,
 * or a wide function's W_ adapter, into the vtables at build time): no lookup. mips_rs_w publishes the upper halves a
 * reachable adapter reads: need = 1 a1 | 2 a2 | 4 a3, a literal of the translator (a half may be a constant and needed all the same). Anything else goes to the resolver (dc_mips_rt.c, wide_ind.c). */
extern "C" volatile u32 dc_wide_hi[4];
static inline __attribute__((always_inline)) void *mips_rs(u32 a) {
    return __builtin_expect((s32)(a << 1 | a) < 0, 1) ? (void *)a : mips_resolve(a);
}
static inline __attribute__((always_inline)) void *mips_rs_w(int need, u32 a, u32 h1, u32 h2, u32 h3) {
    if (__builtin_expect((s32)(a << 1 | a) >= 0, 0)) return mips_resolve_w(a, h1, h2, h3);
    if (need & 1) dc_wide_hi[1] = h1;
    if (need & 2) dc_wide_hi[2] = h2;
    if (need & 4) dc_wide_hi[3] = h3;
    return (void *)a;
}
/* always_inline: at -Os GCC kept an out-of-line copy of dc_ee_divf / dc_ee_rsqrtf in 215 units (b17), so a division
 * cost a call and the spills of every live caller-saved register around it (build-sh4/perf/eeinline, docs/SH4_PERF.md).
 * EE / VU division semantics (docs/ABI_AUDIT.md class 8; PCSX2 FPU.cpp checkDivideByZero, VUops.cpp _vuDIV/_vuRSQRT):
 * a zero or denormal divisor gives +-Fmax (div: sign = sign(a) ^ sign(b); rsqrt: sign(a)), never inf/NaN; an
 * overflowing quotient saturates to +-Fmax. SH-4 IEEE would give inf / NaN, which then poisons every later result. */
static inline __attribute__((always_inline)) f32 dc_ee_f(u32 u) { f32 f; memcpy(&f, &u, 4); return f; }
static inline __attribute__((always_inline)) u32 dc_ee_u(f32 f) { u32 u; memcpy(&u, &f, 4); return u; }
static inline __attribute__((always_inline)) f32 dc_ee_sat(f32 q) { u32 u = dc_ee_u(q); return __builtin_expect((u & 0x7F800000u) == 0x7F800000u, 0) ? dc_ee_f((u & 0x80000000u) | 0x7F7FFFFFu) : q; }
static inline __attribute__((always_inline)) f32 dc_ee_divf(f32 a, f32 b) {
    u32 ub = dc_ee_u(b);
    if (__builtin_expect(!(ub & 0x7F800000u), 0)) return dc_ee_f(((dc_ee_u(a) ^ ub) & 0x80000000u) | 0x7F7FFFFFu);
    return dc_ee_sat(a / b);
}
static inline __attribute__((always_inline)) f32 dc_ee_rsqrtf(f32 a, f32 b) {
    if (__builtin_expect(!(dc_ee_u(b) & 0x7F800000u), 0)) return dc_ee_f((dc_ee_u(a) & 0x80000000u) | 0x7F7FFFFFu);
    return dc_ee_sat(a / sqrtf(fabsf(b)));
}
extern "C" f32 dc_vu0_vf[32][4]; extern "C" f32 dc_vu0_acc[4]; extern "C" f32 dc_vu0_q, dc_vu0_i; extern "C" u32 dc_vu0_vi[32]; extern "C" f32 dc_vu0_sink[4];
static inline __attribute__((always_inline)) void dc_vu0_lq(f32 *d, u32 ea) { const f32 *s = (const f32*)(ea & ~15u); f32 a = s[0], b = s[1], c = s[2], e = s[3]; d[0] = a; d[1] = b; d[2] = c; d[3] = e; }
static inline __attribute__((always_inline)) void dc_vu0_sq(u32 ea, const f32 *s) { f32 *d = (f32*)(ea & ~15u); f32 a = s[0], b = s[1], c = s[2], e = s[3]; d[0] = a; d[1] = b; d[2] = c; d[3] = e; }
extern "C" void dc_hw_w8(u32, u64); extern "C" void dc_hw_w16(u32, u64); extern "C" void dc_hw_w32(u32, u64); extern "C" void dc_hw_w64(u32, u64);
extern "C" void dc_hw_w128(u32, u64, u64); extern "C" u32 dc_hw_r8(u32); extern "C" u32 dc_hw_r16(u32); extern "C" u32 dc_hw_r32(u32);
extern "C" u64 dc_hw_r64(u32); extern "C" u64 dc_hw_r128(u32, u64 *);   /* PS2 hardware registers (dc_ps2hw.c) */
extern "C" u64 dc_mips_qarg[2];   /* a 128-bit argument (QARG) */
extern "C" volatile u32 dc_mips_argsp;   /* caller sp at the last translated call (stack args, dc_mips_rt.c) */
extern "C" volatile u32 dc_trace[32]; extern "C" volatile u32 dc_trace_i;   /* debug entry trace */   /* PS2 code address -> SH-4 function (dc_mips_rt.c) */
/* ldl (little-endian EE): memory [ea & ~7 .. ea] -> the n + 1 most-significant bytes of r, the 7 - n low bytes kept (PCSX2
 * LDL_MASK); ldr: [ea .. (ea | 7)] -> the 8 - n low bytes, the n high bytes kept. An ldl 7(x) / ldr 0(x) pair defines all
 * 8 bytes (argmask PAIR). ULD_L kept the n + 1 low bytes until 2026-12-20: a pair at x & 7 = 5..7 ORed old bytes in. */
#define ULD_L(r, ea) do { u32 b_ = (ea) & ~7u; u32 n_ = (ea) & 7u; u64 w_ = *(u64*)b_; \\
    r = n_ == 7 ? w_ : (r & ((1ull << ((7 - n_) * 8)) - 1)) | (w_ << ((7 - n_) * 8)); } while (0)
#define ULD_R(r, ea) do { u32 b_ = (ea) & ~7u; u32 n_ = (ea) & 7u; u64 w_ = *(u64*)b_; \\
    r = n_ == 0 ? w_ : (r & ~((~0ull) >> (n_ * 8))) | (w_ >> (n_ * 8)); } while (0)
''' + PTMF_DECL

FUNCS = set()
ARGI = ['a0', 'a1', 'a2', 'a3', 't0', 't1', 't2', 't3']
MASKS = {}   # func -> (n_int, n_float, reads stack args) from tools/argmask.py (env MIPS2C_MASKS)
WIDE = {}    # func -> set of 64-bit int argument registers (argmask.py column 5); also keyed by config/symbols.txt name
# Callee -> the argument register it reads as a 128-bit vector: a call passes one 32-bit slot per register, so the caller stores the
# whole register in dc_mips_qarg (dc_mips_rt.c) and the callee takes it from there. A scan of the sourceless functions for reads of
# the upper half of an argument register found this one only (a vector added to the three floats at t2; 005B2E90, 005B3F70).
QARG = {'func_005B6DE8': 't0'}
# Indirect-call targets whose linked signature is not the universal one-u32-slot-per-register form
# (src/game/wide_indirect.txt, generated by tools/audit/jalr_wide.py; docs/ABI_AUDIT.md class 2). A jalr / computed
# tail call whose vtable slot can reach one resolves through mips_resolve_w(addr, hi(a1), hi(a2), hi(a3)): for those
# targets it returns a universal-signature adapter (tools/audit/gen_wide_ind.py -> wide_ind.c) that re-inserts the
# upper halves the universal call drops; any other target resolves exactly as mips_resolve. (The vtable words hold the
# adapters since 27 Dec 2026: a word >= 0x40000000 is called as it is, with the halves published.)
WIDE_ROWS = []   # (vtable slots or None = any, wide registers) per wide_indirect.txt row
WIDEFN = set()   # their PS2 addresses. A pointer to one must be its W_ adapter: gamelink puts that into the vtable words, the only
                 # places that hold such a pointer in the PS2 code and data; code that builds one stops the build here
def wide_addr(v):
    if v in WIDEFN: raise SystemExit(f'mips2c: code builds the address of the wide function {v:08X} (src/game/wide_indirect.txt): use its W_ adapter')
TRACE = True     # per-function entry store dc_trace[dc_trace_i++ & 31] = addr (fault reports: dc_trace_dump); MIPS2C_TRACE=0 omits it
ARGSP_SEL = False   # MIPS2C_ARGSP=sel (gamelink default): publish dc_mips_argsp only where the callee may read stack args
XARGS = set()    # src/game/include/xargs.h names (translated callees with stack args called through GCC-ABI entries)
NAME2F = {}      # config/symbols.txt name -> func_XXXXXXXX (mask rows are keyed by address names)
WRET = set()     # functions returning a 64-bit v0 (argmask.py column 6 'w'; fp-bit doubles, src/prof/patches/softfp_abi.md)
KEEPV0 = set()   # functions that never write v0 in the original (argmask.py column 6 'k', docs/ABI_AUDIT.md section 35):
                 # a direct call / tail jump to one leaves the caller's r_v0 as it is (the EE keeps v0 over such a call)
BZERO = True     # MWCC byte-clear loops -> memset (bzero_loop); MIPS2C_BZERO=0 keeps the loops
FRET = set()     # functions returning float in f0 (src/game/fret.txt, tools/audit/ret_abi.py): defined with an f32 return
INLINE = {}      # B56-L (gamelink MIPS2C_INLINE): func -> (tail-call target or None, core [(mn, ops)]) of a tiny translated
                 # leaf / tail-call thunk; a direct call to it is replaced by its core (+ the call to the target)
HOTIND = set()   # B56-I (gamelink MIPS2C_HOTIND, src/game/hot_indirect.txt): functions whose computed calls
                 # test the word inline (mips_rs[_w]) instead of calling the resolver
SYM2F = {}       # config/symbols.txt name -> func_XXXXXXXX (named `jal` operands of src/asm units, B56-L)
INL_MAX = 8      # B56-L: at most this many core instructions (besides own frame / ra save-restore and nops); 4 until
                 # ws-cg (2026-12-21): with the matched decomp C/C++ callees (gamelink) most sites are 1-4 instructions
INL_OPS = {'addiu', 'daddiu', 'addu', 'daddu', 'subu', 'dsubu', 'or', 'ori', 'and', 'andi', 'xor', 'xori', 'nor', 'lui',
           'sll', 'srl', 'sra', 'dsll', 'dsrl', 'dsra', 'dsll32', 'dsrl32', 'dsra32', 'sllv', 'srlv', 'srav', 'slt',
           'sltu', 'slti', 'sltiu', 'movz', 'movn', 'move', 'nop', 'lw', 'lh', 'lhu', 'lb', 'lbu', 'ld', 'sw', 'sh',
           'sb', 'sd', 'lwc1', 'swc1', 'mov.s', 'mtc1', 'mfc1',
           'add.s', 'sub.s', 'mul.s', 'div.s', 'neg.s', 'abs.s', 'cvt.s.w', 'cvt.w.s'}   # FPU: translated as in any body
INL_TWO = {'lui', 'move', 'mov.s', 'mtc1', 'mfc1', 'neg.s', 'abs.s', 'cvt.s.w', 'cvt.w.s'}   # two-operand forms
INL_MEM = {'lw', 'lh', 'lhu', 'lb', 'lbu', 'ld', 'sw', 'sh', 'sb', 'sd', 'lwc1', 'swc1'}

def inline_core(name, seq):
    """B56-L. seq: [(mnemonic, ops, jump target name or None)] from a function's entry through the delay slot of its
    first control transfer (the whole flow of a straight-line function). -> (tail-call target or None, core) when it
    ends in `jr ra` (leaf) or `j G` (tail-call thunk, G != name) and does nothing else than at most INL_MAX plain
    ALU / load / store / FPR-move / FPU-arithmetic instructions (no sp, ra, at, k0, k1 operand, gp only as the base of
    a load / store: the callee reads the caller's gp on the EE as well; numeric offsets) besides its own
    balanced frame (`addiu sp, sp, +-K`) and ra saves with matching restores (same slot, same width): the frame lies
    below the caller's sp (dead memory once it returns) and ra keeps its value, so a call to it behaves exactly as
    its core followed by the call to G (thunk) or nothing (leaf). None otherwise."""
    if len(seq) < 2 or len(seq) > INL_MAX + 12: return None
    (emn, eops, et), d = seq[-2], seq[-1]
    if emn == 'jr' and eops == ['ra']: tgt = None
    elif emn == 'j' and et and et != name: tgt = et
    else: return None
    fr = 0; saved = {}; core = []
    W = {'sd': 8, 'ld': 8, 'sq': 16, 'lq': 16, 'sw': 4, 'lw': 4}
    for mn, ops, t in seq[:-2] + [d]:
        if mn in BRANCH or t is not None: return None
        if mn in ('addiu', 'daddiu') and ops[:2] == ['sp', 'sp'] and len(ops) == 3:
            fr += num(ops[2]); continue
        m = re.fullmatch(r'(-?(?:0x[0-9A-Fa-f]+|\d+))\(sp\)', ops[1]) if len(ops) == 2 and ops[0] == 'ra' else None
        if m and mn in W:
            k = fr + num(m.group(1))
            if mn[0] == 's': saved[k] = W[mn]
            elif saved.get(k) != W[mn]: return None
            continue
        if mn not in INL_OPS: return None
        if mn != 'nop' and len(ops) != (2 if mn in INL_MEM or mn in INL_TWO else 3): return None
        if any(re.search(r'\b(sp|ra|at|k0|k1)\b', o) for o in ops): return None
        if any(re.search(r'\bgp\b', o) for o in ops) and not (mn in INL_MEM and re.fullmatch(r'-?(?:0x[0-9A-Fa-f]+|\d+)\(gp\)', ops[1])
                                                              and 'gp' not in ops[0]): return None
        if mn in INL_MEM and (len(ops) != 2 or not re.fullmatch(r'-?(?:0x[0-9A-Fa-f]+|\d+)\(\w+\)', ops[1])): return None
        if mn == 'lui' and (len(ops) != 2 or not re.fullmatch(r'-?(?:0x[0-9A-Fa-f]+|\d+)', ops[1])): return None
        if mn == 'nop': continue
        if mn == 'move':
            if len(ops) != 2: return None
            mn, ops = 'or', ops + ['zero']
        core.append((mn, list(ops)))
    if fr != 0 or len(core) > INL_MAX: return None
    return tgt, core

_INL_OK = {}
# callees inlined in this file (their names as the jal operands spell them): each keeps an undefined symbol reference
# in the object (`.globl`, no relocation, no code), so the gamelink closure -- what it links, the code pointers in data
# it patches (fnptr), what mips_resolve can reach, what native code calls by name -- is the one without inlining
# (tex-b57: thunk func_005363B0, called by name from dc_nnmat.c, had dropped out of the link)
INL_KEEP = set()
def inline_row_ok(f, core):
    """The argument registers F's core reads before writing them lie inside F's mask row (MASKS, positional prefixes):
    the caller's own row was computed through this call with that row, so a register outside it may not be passed in
    (an ARGMASK_FIXED row of a native callee is its declared prototype, which an inlined core of the original words can
    exceed, e.g. an uninitialised MW local). Translated callees' rows come from the same words: always inside."""
    r = _INL_OK.get(f)
    if r is None:
        rd = df = 0
        for mn, ops in core:
            u, dd = x_use_def(mn, ops); rd |= u & ~df; df |= dd
        ni, nf = (MASKS[f][0], MASKS[f][1]) if f in MASKS else (8, 8)
        row = sum(ABIT[x] for x in ARGR[:ni]) | sum(ABIT[x] for x in ARGR[8:8 + nf])
        r = _INL_OK[f] = not rd & ~row
    return r

def inline_calls(name, body):
    """B56-L: `jal F; d` -> `d; <F's core>; [jal G; nop]` and `j F; d` -> `d; <F's core>; j G; nop` (thunk) or
    `d; <core>; jr ra; nop` (leaf) for F in INLINE, repeated for a thunk's target. MIPS semantics are unchanged (the
    delay slot runs before the callee); the call to G is then emitted with G's own mask row, WRET / KEEPV0 flags,
    stale-argument and dc_mips_argsp rules, i.e. as F's translation calls it, from the caller's sp. Entries other than
    the moved delay slots keep their identity (the NOSP / DEVIRT site maps)."""
    for _ in range(4):
        nb = []; ch = False; i = 0
        while i < len(body):
            b = body[i]
            if b[0] == 'ins' and b[1] in ('jal', 'j') and b[2] and i + 1 < len(body) and body[i + 1][0] == 'ins' \
                    and body[i + 1][1] not in BRANCH:
                f = b[2][0]; f = f if f in INLINE else SYM2F.get(f, f)
                q = INLINE.get(f)
                if q and f != name and b[2][0] != name and inline_row_ok(f, q[1]):
                    tgt, core = q; INL_KEEP.add(b[2][0])
                    nb.append(body[i + 1]); nb += [('ins', mn, list(o)) for mn, o in core]
                    if tgt: nb += [('ins', b[1], [tgt]), ('ins', 'nop', [])]
                    elif b[1] == 'j': nb += [('ins', 'jr', ['ra']), ('ins', 'nop', [])]
                    i += 2; ch = True; continue
            nb.append(b); i += 1
        body = nb
        if not ch: break
    return body

def sext32_pairs(body):
    """`dsll32 d, s, 0; dsra32 d, d, 0` (the EE sign-extension idiom) -> `sext32 d, s; nop`, same length (the body index
    maps stay valid). Only adjacent pairs with no label between and the dsll32 not in a delay slot: nothing else can
    observe the shifted intermediate, whose upper word would keep d from being a 32-bit register image (sx_states)."""
    out = list(body)
    for i in range(len(out) - 1):
        a, b = out[i], out[i + 1]
        if a[0] != 'ins' or b[0] != 'ins' or a[1] != 'dsll32' or b[1] != 'dsra32' or len(a[2]) != 3 or len(b[2]) != 3: continue
        if i and out[i - 1][0] == 'ins' and out[i - 1][1] in BRANCH: continue
        d = a[2][0].strip()
        if a[2][2].strip() not in ('0', '0x0') or b[2][2].strip() not in ('0', '0x0') or b[2][0].strip() != d or b[2][1].strip() != d: continue
        out[i] = ('ins', 'sext32', [d, a[2][1].strip()]); out[i + 1] = ('ins', 'nop', [])
    return out

def gcc_slots(regs, wide):
    """GCC SH-4 argument slots for MW integer argument registers `regs`: a 64-bit argument (MW: one GPR) takes two
    consecutive 32-bit slots (low, high); when only r7 is left it goes to the stack whole and r7 stays unused (pad).
    -> list of (kind, reg): kind 'one' | 'lo' | 'hi' | 'pad'"""
    out = []
    for r in regs:
        if r in wide:
            if len(out) == 3: out.append(('pad', None))
            out += [('lo', r), ('hi', r)]
        else: out.append(('one', r))
    return out
DECL_FLOAT_RET = set()   # functions declared with a float return type

def load_tables():
    """Function-start set and argument masks (gamelink.py env); loaded once per process."""
    global FUNCS, TRACE, ARGSP_SEL, CMP32, BZERO
    natnew_load()
    TRACE = os.environ.get('MIPS2C_TRACE', '1') != '0'
    BZERO = os.environ.get('MIPS2C_BZERO', '1') != '0'
    CMP32 = os.environ.get('MIPS2C_CMP32', '1') != '0'
    ARGSP_SEL = os.environ.get('MIPS2C_ARGSP', 'all') == 'sel'   # standalone default: always publish
    NOSP.clear(); ns = os.environ.get('MIPS2C_NOSP')   # gamelink: vtable-slot jalr sites no slot member reads argsp at
    if ARGSP_SEL and ns and os.path.exists(ns): NOSP.update(l.strip().upper() for l in open(ns) if l.strip())
    DEVIRT.clear(); dvf = os.environ.get('MIPS2C_DEVIRT')   # gamelink: vtable-slot jalr sites -> predicted target
    if dvf and os.path.exists(dvf):
        DEVIRT.update((p[0].upper(), p[1]) for p in (l.split() for l in open(dvf)) if len(p) == 2)
    here = os.path.dirname(os.path.abspath(__file__))
    xh = os.path.join(here, '..', 'src', 'game', 'include', 'xargs.h'); XARGS.clear(); NAME2F.clear()
    if ARGSP_SEL and os.path.exists(xh): XARGS.update(re.findall(r'^#define (func_[0-9A-F]{8}) ', open(xh).read(), re.M))
    sy = os.path.join(here, '..', '..', '..', 'config', 'symbols.txt')
    if ARGSP_SEL and os.path.exists(sy):
        for l in open(sy):
            m = re.match(r'\s*(\w+)\s*=\s*0x([0-9A-Fa-f]+)\s*;', l)
            if m: NAME2F[m.group(1)] = f'func_{int(m.group(2), 16):08X}'
    INLINE.clear(); _INL_OK.clear(); fi = os.environ.get('MIPS2C_INLINE')   # gamelink: tiny translated leaves / thunks (B56-L)
    if fi and os.path.exists(fi):
        for l in open(fi):
            p = l.rstrip('\n').split('\t')
            if len(p) != 3: continue
            core = []
            for x in (p[2].split('|') if p[2] else []):
                q = x.split(None, 1); core.append((q[0], [o.strip() for o in q[1].split(',')] if len(q) > 1 else []))
            INLINE[p[0]] = (None if p[1] == '-' else p[1], core)
    HOTIND.clear(); fh = os.environ.get('MIPS2C_HOTIND')   # gamelink: src/game/hot_indirect.txt (B56-I)
    if fh and os.path.exists(fh): HOTIND.update(p[0] for p in (l.split('#')[0].split() for l in open(fh)) if p)
    SYM2F.clear()
    if INLINE:
        sy = os.path.join(here, '..', '..', '..', 'config', 'symbols.txt')
        if os.path.exists(sy):
            for l in open(sy):
                m = re.match(r'\s*(\w+)\s*=\s*0x([0-9A-Fa-f]+)\s*;', l)
                if m: SYM2F[m.group(1)] = f'func_{int(m.group(2), 16):08X}'
    fa = os.environ.get('MIPS2C_FUNCS')   # file of PS2 function start addresses (written by gamelink.py)
    if fa and os.path.exists(fa): FUNCS = {int(l, 16) for l in open(fa) if l.strip()}
    WIDE_ROWS.clear(); WIDEFN.clear()
    wi = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'src', 'game', 'wide_indirect.txt')
    if os.path.exists(wi):
        for l in open(wi):
            p = l.split('#')[0].split()
            if len(p) >= 5:
                WIDEFN.add(int(p[0][5:], 16))
                WIDE_ROWS.append((None if p[4] == '-' else {int(x) for x in p[4].split(',')},
                                  set() if p[3] == '-' else set(p[3].split(','))))
    FRET.clear()
    fr = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'src', 'game', 'fret.txt')
    if os.path.exists(fr):   # original callers read f0 after the call / the return block leaves f0 (docs/ABI_AUDIT.md 11)
        FRET.update(p[0] for p in (l.split('#')[0].split() for l in open(fr)) if p)
        sy = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..', 'config', 'symbols.txt')
        if os.path.exists(sy):
            for l in open(sy):
                m = re.match(r'\s*(\w+)\s*=\s*0x([0-9A-Fa-f]+)\s*;', l)
                if m and f'func_{int(m.group(2), 16):08X}' in FRET: FRET.add(m.group(1))
    mf = os.environ.get('MIPS2C_MASKS')
    if mf and os.path.exists(mf):
        MASKS.clear(); WIDE.clear(); WRET.clear(); KEEPV0.clear()
        for l in open(mf):
            p = l.split()
            if len(p) >= 4: MASKS[p[0]] = (int(p[1]), int(p[2]), int(p[3]))
            if len(p) >= 5 and p[4] != '-': WIDE[p[0]] = set(p[4].split(','))
            if len(p) >= 6 and p[5] == 'w': WRET.add(p[0])
            if len(p) >= 6 and p[5] == 'k': KEEPV0.add(p[0])
        # named functions (asm refers to config/symbols.txt names, e.g. `jal sq_pushobject` = func_0011AAD0): the row
        # of the address applies to the name (MIPS2C_NAMED=0: only WIDE / WRET, i.e. named callees and named definitions
        # keep the universal 8+8 list and always publish dc_mips_argsp)
        sy = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..', 'config', 'symbols.txt')
        named = os.environ.get('MIPS2C_NAMED', '1') != '0'
        if (WIDE or WRET or KEEPV0 or named) and os.path.exists(sy):
            for l in open(sy):
                m = re.match(r'\s*(\w+)\s*=\s*0x([0-9A-Fa-f]+)\s*;', l)
                if named and m and f'func_{int(m.group(2), 16):08X}' in MASKS and m.group(1) not in MASKS:
                    MASKS[m.group(1)] = MASKS[f'func_{int(m.group(2), 16):08X}']
                if m and f'func_{int(m.group(2), 16):08X}' in WIDE: WIDE[m.group(1)] = WIDE[f'func_{int(m.group(2), 16):08X}']
                if m and f'func_{int(m.group(2), 16):08X}' in WRET: WRET.add(m.group(1))
                if m and f'func_{int(m.group(2), 16):08X}' in KEEPV0: KEEPV0.add(m.group(1))

def translate_file(src, dst, float_ret=frozenset()):
    """One source file -> one generated C++ unit. Per-file state is reset, so in-process use (gamelink worker pool)
    produces byte-identical output to a fresh `python3 mips2c.py src dst` process."""
    global SRC_ADDR
    KNOWN.clear(); DECL_FLOAT_RET.clear(); INL_KEEP.clear()
    text = open(src, errors='replace').read()
    funcs = parse(text)
    if not funcs: raise SystemExit('mips2c: no asm function')
    ma = re.search(r'_([0-9A-F]{8})\.(?:cpp|c|s)$', src)
    SRC_ADDR = ma.group(1) if ma and len(funcs) == 1 and not funcs[0][0].startswith('func_') else None
    out = [PRELUDE]; allcalls = set(); defs = set()
    bodies = []
    for name, body in funcs:
        b, calls = translate_func(name, body, None, name in float_ret or name in DECL_FLOAT_RET or name in FRET)
        bodies.append(b); allcalls |= calls; defs.add(name)
    for c in sorted(allcalls - defs): out.append(f'extern "C" void {c}(void);')
    keep = sorted(INL_KEEP - allcalls - defs)   # inlined callees: undefined references only (INL_KEEP)
    if keep:
        out.append('#define M2C_KEEP_S(x) #x\n#define M2C_KEEP(x) M2C_KEEP_S(x)   /* the C symbol prefix (SH ELF: _) */')
        out += [f'__asm__(".globl " M2C_KEEP(__USER_LABEL_PREFIX__) "{c}");' for c in keep]
    if any('setjmp(*(jmp_buf' in b for b in bodies):
        out.append('#include <setjmp.h>\nextern "C" volatile u32 dc_mips_ljval;   /* SETJMP above */')
    out += bodies
    open(dst, 'w').write('\n'.join(out))

def pool_init(): load_tables()   # gamelink.py worker-pool initializer
# What a translation read from the link's tables: gamelink.py keeps it per unit and translates again only when one of these
# rows, the source or the translator changed (a new native changes the tables; hardly any unit reads a changed row).
TABLES = ('MASKS', 'WIDE', 'WRET', 'KEEPV0', 'MAYDEF', 'OWNIN', 'GIVEN', 'NATNEW', 'NOSP', 'DEVIRT', 'INLINE', 'HOTIND', 'FUNCS')
_READS = set()   # 'TABLE key' of every look-up since track_job cleared it; 'TABLE ' = whether the table is empty, 'TABLE *' = all of it
def _whole(op):   # an operation that sees every row: 'TABLE *'
    def f(self, *a): _READS.add(self.tag + ' *'); return getattr(self.__class__.__base__, op)(self, *a)
    return f
class _TDict(dict):
    def get(self, k, d=None): _READS.add(f'{self.tag} {k}'); return dict.get(self, k, d)
    def __getitem__(self, k): _READS.add(f'{self.tag} {k}'); return dict.__getitem__(self, k)
    def __contains__(self, k): _READS.add(f'{self.tag} {k}'); return dict.__contains__(self, k)
    def __len__(self): _READS.add(self.tag + ' '); return dict.__len__(self)
    __iter__, keys, values, items, copy, __or__, __ror__, __eq__ = map(_whole, ('__iter__', 'keys', 'values', 'items', 'copy', '__or__', '__ror__', '__eq__'))
class _TSet(set):
    def __contains__(self, k): _READS.add(f'{self.tag} {k}'); return set.__contains__(self, k)
    def __len__(self): _READS.add(self.tag + ' '); return set.__len__(self)
    __iter__, copy, union, __or__, __ror__, __and__, __rand__, __sub__, __rsub__, __eq__ = map(_whole, (
        '__iter__', 'copy', 'union', '__or__', '__ror__', '__and__', '__rand__', '__sub__', '__rsub__', '__eq__'))
def plain_tables(): return {t: globals()[t] for t in TABLES}
_TABS = {}        # the tables without the recording, for the values
def track_begin():
    g = globals(); _TABS.update(plain_tables())
    for t in TABLES: g[t] = (_TDict if isinstance(g[t], dict) else _TSet)(g[t]); g[t].tag = t
def row_text(tabs, r):
    """the value behind one record of _READS, as text (a set by its sorted members)"""
    t, k = r.split(' ', 1); T = tabs[t]
    if not k: return '1' if len(T) else '0'
    if k == '*': return repr(sorted(T.items() if isinstance(T, dict) else T))
    if t == 'FUNCS': k = int(k)
    if isinstance(T, set) or k not in T: return '1' if k in T else '-'
    v = T[k]; return repr(sorted(v) if isinstance(v, set) else v)
def reads_digest(reads, value):
    """sha1 over the records (text, one a line) and value(record)"""
    import hashlib
    return hashlib.sha1('\n'.join(r + '=' + value(r) for r in reads.split('\n')).encode()).hexdigest() if reads else ''
def track_job(src, dst):
    """pool_job after track_begin() -> (rc, message, records as text, their digest)"""
    _READS.clear(); _INL_OK.clear()   # _INL_OK: a value kept from another unit would hide its row
    rc, msg = pool_job(src, dst); reads = '\n'.join(sorted(_READS))
    return rc, msg, reads, reads_digest(reads, lambda r: row_text(_TABS, r))
def pool_job(src, dst):          # gamelink.py worker-pool task: (rc, message) like the CLI's exit status / stderr
    try: translate_file(src, dst); return 0, ''
    except Unsupported as e: return 3, f'mips2c: unsupported {e}'
    except SystemExit as e: return 1, str(e)
    except Exception as e: return 1, f'{type(e).__name__}: {e}'

def main():
    load_tables()
    float_ret = set(sys.argv[3].split(',')) if len(sys.argv) > 3 and sys.argv[3] else set()
    translate_file(sys.argv[1], sys.argv[2], float_ret)

if __name__ == '__main__':
    try: main()
    except Unsupported as e:
        print('mips2c: unsupported', e, file=sys.stderr); sys.exit(3)
