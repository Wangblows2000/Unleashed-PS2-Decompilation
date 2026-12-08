#!/usr/bin/env python3
"""Incoming stack-argument slot accesses of every SH-4 function in a linked ELF (docs/ABI_AUDIT.md section 15).
SH-4 GCC passes int args 5+ (r4-r7 full), float args 9+ (fr4-fr11 full), 64-bit pairs that do not fit and by-value
aggregates in the CALLER's outgoing area at [entry sp, ...); the callee owns those words and may write them. A caller
that declares fewer arguments reserves less (or no) outgoing area: a callee store there overwrites the caller's frame
(MAutoSave: func_004FDCE0 wrote 0x10 into FC550's saved PR), a callee load reads garbage where MIPS had t0-t3.
Generalises tests/vmu/stackarg/inarg_scan.py: entry-relative sp tracking through the prologue, pushes / pops, epilogue
restores, frame pointers and sp-derived registers (mov r15,Rn / add / literal constants); loads AND stores; any offset
>= 0 from the entry sp; `A` = the address of an incoming slot is computed into a register (escapes: callee may write);
`P` = pass-through store: the word stored is the one loaded from that same slot (a sibcall re-storing its incoming
arguments), so memory is unchanged even when the slot is the caller's frame.
usage: stackarg_scan.py ELF [--only NAMES_FILE] > OUT.tsv   (runs sh-elf-objdump; needs . ./env.sh)
Output rows: name  addr  frame  translated(0/1)  sp_lost(0/1)  accesses (K:off:size@insn,...)  direct callees (hex,...)"""
import re, sys

FN = re.compile(r'^([0-9a-f]+) <(\S+)>:$')
INS = re.compile(r'^\s*([0-9a-f]+):\t(\S+)\s*(.*)$')
UNCOND = ('rts', 'bra', 'braf', 'jmp', 'rte')
PUSH = re.compile(r'^(\S+),@-r15$')
POP = re.compile(r'^@r15\+,(\S+)$')


def pool_const(full):
    m = re.search(r'!\s*(?:0x)?([0-9a-f]+)\b', full)
    return int(m.group(1), 16) if m else None


def regsize(r, op):
    if r.startswith(('dr', 'xd')): return 8
    if op.endswith('.b'): return 1
    if op.endswith('.w'): return 2
    return 4


RAW = None   # addr -> bytes reader over the ELF's code sections (set by main)


def pools(ins):
    """fixed point of pools1: loop bodies entered by a `bra` to the bottom test are only known as targets once the
    backward branch below them has been seen"""
    t = set(); tables = {}
    while True:
        data, t2, und = pools1(ins, t, tables)
        if t2 <= t: return data, t2 | t, und, tables
        t |= t2


def pools1(ins, known, tables):
    """one forward pass over the instructions reachable so far -> (data addresses, branch targets, undecoded table).
    SH-4 literal loads only reach forward, so a pool is known before it is met (words decoded from a pool never mark
    real code as data). `mova` + `mov.b/.w @(r0,Rn)` + `braf`: a switch table at braf+4 relative offsets, entry count
    from the `cmp/hi #N` bound; `mova` + `fmov @r0+`: a float / double literal."""
    data = set(); targets = set(known); undecoded = False
    st = None; reach = True; c = {}; bound = None
    for n, (a, op, rest, full) in enumerate(ins):
        ai = int(a, 16)
        if st == 'next': reach = False; st = None
        if ai in targets: reach = True
        if ai in data or op.startswith('.') or not reach: continue
        ops = [o.strip() for o in re.split(r',(?![^()]*\))', rest)] if rest else []
        dst = ops[-1] if ops else ''
        m = re.match(r'([0-9a-f]+) <', rest)
        if op in ('mov.l', 'mov.w') and m:
            x = int(m.group(1), 16); data.update(range(x, x + (4 if op == 'mov.l' else 2), 2))
            v = pool_const(full)
            if v is not None: c[dst] = v - 0x10000 if op == 'mov.w' and v & 0x8000 else v
        elif op == 'mova' and m:
            x = int(m.group(1), 16); nxt = ins[n + 1:n + 6]
            br = next((k for k, q in enumerate(nxt) if q[1] == 'braf'), None)
            ld = next((q for q in nxt[:br] if re.match(r'mov\.[bw]$', q[1]) and '@(r0,' in q[2]), None) if br is not None else None
            if ld is not None:   # switch table (a mova whose r0 feeds fmov is a literal even with a braf nearby)
                base = int(nxt[br][0], 16) + 4
                if RAW is None: undecoded = True
                else:
                    sz = 1 if ld[1] == 'mov.b' else 2
                    tl = tables.setdefault(int(nxt[br][0], 16), [])
                    unsigned = any(q[1] == 'extu.b' for q in nxt[:br])
                    cnt = bound + 1 if bound is not None and 0 <= bound < 512 else None
                    k = 0; lo = None
                    while True:
                        if cnt is not None and k >= cnt: break
                        ea = x + k * sz
                        if cnt is None and lo is not None and ea >= lo: break
                        raw = RAW(ea, sz)
                        if raw is None: break
                        v = int.from_bytes(raw, 'little', signed=not (sz == 1 and unsigned))
                        t = base + v
                        if cnt is None and (t <= ea or v == 0): break
                        targets.add(t); lo = t if lo is None else min(lo, t); data.update(range(ea - ea % 2, ea + sz, 2)); k += 1
                        if t not in tl: tl.append(t)
            else:   # float / double literal
                d8 = any(re.match(r'@r0\+?,(dr|xd)', q[2]) for q in nxt[:2])
                data.update(range(x, x + (8 if d8 else 4), 2))
        elif op in ('bt', 'bf', 'bt.s', 'bf.s', 'bra', 'bsr') and m: targets.add(int(m.group(1), 16))
        elif op == 'braf' and rest in c:   # long branch: mov.w/.l #disp,Rn; braf Rn
            t = ai + 4 + c[rest]; targets.add(t); tables[ai] = [t]
        elif op == 'braf' and not any(q[1] == 'mova' for q in ins[max(0, n - 6):n]): undecoded = True
        # constants for the switch bound
        if op == 'mov' and len(ops) == 2 and ops[0].startswith('#'): c[dst] = int(ops[0][1:])
        elif op == 'cmp/hi' and len(ops) == 2: bound = c.get(ops[0])
        elif re.match(r'r\d+$', dst) and not (op in ('mov.l', 'mov.w') and m) and not op.startswith(('cmp', 'tst')): c.pop(dst, None)
        if op in UNCOND: st = 'delay'
        elif st == 'delay': st = 'next'
    return data, targets, undecoded


CALLER_SAVED = ('r0', 'r1', 'r2', 'r3', 'r4', 'r5', 'r6', 'r7')
CONDB = ('bt', 'bf'); DELAYED = ('bt.s', 'bf.s', 'bra', 'braf', 'jmp', 'jsr', 'bsr', 'bsrf', 'rts', 'rte')


def scan(ins):
    """ins: [(addr, op, operands, full)] -> (frame, sp_lost, accesses [(K, off, size, addr)], callees).
    Forward dataflow over the CFG (delay slots, jump tables): per instruction the entry-relative sp, the registers
    holding entry-relative addresses and the registers holding constants (meet: equal values only; sp disagreement or
    an untracked sp update = lost). Accesses are evaluated with each instruction's fixpoint state."""
    data, targets, undecoded, tables = pools(ins)
    idx = {int(a, 16): k for k, (a, *_) in enumerate(ins)}
    n = len(ins)
    code = [not (int(a, 16) in data or op.startswith('.')) for a, op, _, _ in ins]
    nexts = [[k + 1] if k + 1 < n else [] for k in range(n)]; clob = [False] * n
    tgt = lambda rest: idx.get(int(m.group(1), 16)) if (m := re.match(r'([0-9a-f]+)', rest or '')) else None
    for k, (a, op, rest, full) in enumerate(ins):
        if not code[k]: continue
        t = tgt(rest) if op in CONDB + ('bt.s', 'bf.s', 'bra') else None
        if op in CONDB: nexts[k] = [k + 1] + ([t] if t is not None else [])
        elif op in DELAYED and k + 1 < n:
            nexts[k] = [k + 1]
            if op in ('bt.s', 'bf.s'): nexts[k + 1] = [k + 2] + ([t] if t is not None else [])
            elif op == 'bra': nexts[k + 1] = [t] if t is not None else []
            elif op == 'braf': nexts[k + 1] = [idx[x] for x in tables.get(int(a, 16), []) if x in idx]
            elif op in ('jsr', 'bsr', 'bsrf'): nexts[k + 1] = [k + 2]; clob[k + 1] = True
            else: nexts[k + 1] = []    # rts / rte / jmp (tail or computed jump)
    for k in range(n): nexts[k] = [x for x in nexts[k] if x is not None and x < n and code[x]]
    state = {}   # k -> (sp, lost, regs, consts)
    if not n: return 0, False, [], []
    st0 = (0, False, {}, {}, {})
    k0 = next((k for k in range(n) if code[k]), None)
    if k0 is None: return 0, False, [], []
    state[k0] = st0; work = [k0]; seen = 0
    while work and seen < 200000:
        k = work.pop(); seen += 1
        out, _, _ = step(ins[k], state[k])
        if clob[k]:
            out = (out[0], out[1], {r: v for r, v in out[2].items() if r not in CALLER_SAVED},
                   {r: v for r, v in out[3].items() if r not in CALLER_SAVED},
                   {r: v for r, v in out[4].items() if r not in CALLER_SAVED})
        for x in nexts[k]:
            old = state.get(x)
            if old is None: state[x] = out; work.append(x); continue
            sp, lost = (old[0], old[1]) if old[0] == out[0] and not out[1] else (old[0], True)
            if old[1]: lost = True
            regs = {r: v for r, v in old[2].items() if out[2].get(r) == v}
            cons = {r: v for r, v in old[3].items() if out[3].get(r) == v}
            vals = {r: v for r, v in old[4].items() if out[4].get(r) == v}
            new = (sp, lost, regs, cons, vals)
            if new[1] != old[1] or len(regs) != len(old[2]) or len(cons) != len(old[3]) or len(vals) != len(old[4]):
                state[x] = new; work.append(x)
    acc = []; callees = []; frame = 0; anylost = False
    for k in sorted(state):
        st = state[k]
        if not st[1]: frame = max(frame, -st[0])
        else: anylost = True
        _, a, c = step(ins[k], st)
        acc += a; callees += c
    return frame, anylost or undecoded, acc, callees


def step(insn, st):
    """transfer function: (addr, op, operands, full), state -> (state after, accesses, call targets)"""
    a, op, rest, full = insn
    sp, lost, regs, consts, vals = st
    regs = dict(regs); consts = dict(consts); vals = dict(vals)
    acc = []; callees = []
    ops = [o.strip() for o in re.split(r',(?![^()]*\))', rest)] if rest else []
    dst = ops[-1] if ops else ''
    if op in ('jsr', 'jmp', 'bsr', 'bsrf'):
        m = re.match(r'@(r\d+)$', rest)
        if m and m.group(1) in consts: callees.append(consts[m.group(1)] & 0xFFFFFFFF)
        elif op == 'bsr' and (m := re.match(r'([0-9a-f]+)', rest)): callees.append(int(m.group(1), 16))
    m = PUSH.match(rest)
    if m:
        sp -= 4 if op.startswith(('sts', 'stc')) else regsize(m.group(1), op)
        return (sp, lost, regs, consts, vals), acc, callees
    m = POP.match(rest)
    if m:
        sp += 4 if op.startswith(('lds', 'ldc')) else regsize(m.group(1), op)
        regs.pop(m.group(1), None); consts.pop(m.group(1), None); vals.pop(m.group(1), None)
        return (sp, lost, regs, consts, vals), acc, callees
    if op in ('add', 'sub') and dst == 'r15' and len(ops) == 2:
        src = ops[0]; sg = 1 if op == 'add' else -1
        if src.startswith('#'): sp += sg * int(src[1:])
        elif src in consts: sp += sg * consts[src]
        else: lost = True
        return (sp, lost, regs, consts, vals), acc, callees
    if op == 'mov' and dst == 'r15' and len(ops) == 2:
        if ops[0] in regs: sp = regs[ops[0]]; lost = False
        else: lost = True
        return (sp, lost, regs, consts, vals), acc, callees
    if dst == 'r15' and op not in ('cmp/eq', 'cmp/hs', 'cmp/ge', 'cmp/hi', 'cmp/gt', 'tst') and not dst.startswith('@'):
        lost = True
    ldv = None
    for i, o in enumerate(ops):
        if not o.startswith('@'): continue
        if (mm := re.match(r'@\((\d+),(r\d+)\)$', o)): base, disp = mm.group(2), int(mm.group(1))
        elif (mm := re.match(r'@\(r0,(r\d+)\)$', o)): base, disp = mm.group(1), consts.get('r0')
        elif (mm := re.match(r'@(r\d+)\+?$', o)): base, disp = mm.group(1), 0
        elif (mm := re.match(r'@-(r\d+)$', o)):
            base = mm.group(1); other = ops[1 - i] if len(ops) == 2 else ''
            if base in regs: regs[base] -= regsize(other, op); disp = 0
            else: continue
        else: continue
        if disp is None: continue
        ea = sp + disp if base == 'r15' and not lost else (regs[base] + disp if base in regs and base != 'r15' else None)
        other = ops[1 - i] if len(ops) == 2 else ''
        if ea is not None and ea >= 0:
            k = 'R' if i == 0 else ('P' if op == 'mov.l' and vals.get(other) == ea else 'W')
            acc.append((k, ea, regsize(other, op), a))
            if i == 0 and op == 'mov.l' and re.match(r'r\d+$', other): ldv = (other, ea)
        elif ea is not None:   # own frame: follow an incoming word through a spill slot
            mk = f'm{ea}'
            if i == 1:
                if op == 'mov.l' and other in vals: vals[mk] = vals[other]
                else: vals.pop(mk, None)
            elif op == 'mov.l' and mk in vals and re.match(r'r\d+$', other): ldv = (other, vals[mk])
        if o.endswith('+') and base in regs: regs[base] += regsize(other, op)
        if o.endswith('+'): vals.pop(base, None)
    if not re.match(r'r\d+$', dst) or op.startswith(('cmp', 'tst')) or dst == 'r15':
        return (sp, lost, regs, consts, vals), acc, callees
    v0 = vals.get(ops[0]) if op == 'mov' and len(ops) == 2 else None
    vals.pop(dst, None)
    if ldv and ldv[0] == dst: vals[dst] = ldv[1]
    elif v0 is not None: vals[dst] = v0
    if op == 'mov' and len(ops) == 2 and ops[0] == 'r15':
        if not lost: regs[dst] = sp
        else: regs.pop(dst, None)
        consts.pop(dst, None)
    elif op == 'mov' and len(ops) == 2 and re.match(r'r\d+$', ops[0]):
        if ops[0] in regs: regs[dst] = regs[ops[0]]
        else: regs.pop(dst, None)
        if ops[0] in consts: consts[dst] = consts[ops[0]]
        else: consts.pop(dst, None)
    elif op == 'mov' and len(ops) == 2 and ops[0].startswith('#'):
        consts[dst] = int(ops[0][1:]); regs.pop(dst, None)
    elif op in ('mov.w', 'mov.l') and len(ops) == 2 and re.match(r'[0-9a-f]+ <', ops[0]):   # pc-relative literal
        c = pool_const(full); regs.pop(dst, None)
        if c is not None: consts[dst] = (c - 0x10000 if op == 'mov.w' and c & 0x8000 else c)
        else: consts.pop(dst, None)
    elif op == 'add' and len(ops) == 2:
        s = ops[0]
        if s.startswith('#'):
            v = int(s[1:])
            if dst in regs: regs[dst] += v
            elif dst in consts: consts[dst] += v
        elif s == 'r15' and dst in consts and not lost: regs[dst] = sp + consts.pop(dst)
        elif s in consts and dst in regs: regs[dst] += consts[s]
        elif s in regs and dst in consts: regs[dst] = regs[s] + consts.pop(dst)
        elif s in consts and dst in consts: consts[dst] += consts[s]
        else: regs.pop(dst, None); consts.pop(dst, None)
        if dst in regs and regs[dst] >= 0: acc.append(('A', regs[dst], 0, a))
    elif op.startswith(('mov', 'fmov')) and ops and ops[-1].startswith('@'): pass
    else: regs.pop(dst, None); consts.pop(dst, None)
    return (sp, lost, regs, consts, vals), acc, callees


def main():
    global RAW
    import subprocess
    sys.path.insert(0, __import__('os').path.dirname(__import__('os').path.abspath(__file__)))
    import elfo
    elf = sys.argv[1]
    d = open(elf, 'rb').read()
    secs = [(x[4], x[5], x[6]) for x in elfo.sections(d) if x[3] & 4 and x[2] == 1]   # executable PROGBITS: (addr, off, size)
    def raw(a, n):
        for va, off, sz in secs:
            if va <= a and a + n <= va + sz: return d[off + a - va:off + a - va + n]
        return None
    RAW = raw
    p = subprocess.Popen(['sh-elf-objdump', '-d', '--no-show-raw-insn', elf], stdout=subprocess.PIPE, text=True, errors='replace')
    out = sys.stdout
    only = set(open(sys.argv[sys.argv.index('--only') + 1]).read().split()) if '--only' in sys.argv else None
    cur = None; ins = []
    def flush():
        if not cur or not ins: return
        name, addr = cur
        if only is not None and name not in only: return
        tr = any('<_dc_trace_i>' in f for _, _, _, f in ins[:24])
        frame, lost, acc, callees = scan(ins)
        out.write(f'{name}\t{addr:x}\t{frame}\t{int(tr)}\t{int(lost)}\t'
                  + ','.join(f'{k}:{o}:{s}@{a}' for k, o, s, a in acc) + '\t' + ','.join(f'{c:x}' for c in callees) + '\n')
    for l in p.stdout:
        l = l.rstrip('\n')
        m = FN.match(l)
        if m:
            flush(); cur = (m.group(2)[1:] if m.group(2).startswith('_') else m.group(2), int(m.group(1), 16)); ins = []; continue
        m = INS.match(l)
        if m and cur:
            full = m.group(3)
            ins.append((m.group(1), m.group(2), full.split('!')[0].strip(), full))
    flush()


if __name__ == '__main__':
    main()
