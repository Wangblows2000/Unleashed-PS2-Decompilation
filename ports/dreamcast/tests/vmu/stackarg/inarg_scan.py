#!/usr/bin/env python3
"""Find SH-4 functions that STORE into their own incoming stack-argument slots (int args 5-8 = [entry sp, +16)).
SH-4 GCC lets a callee write those words (they belong to the callee), but a decomp caller that declares fewer than
5 int args reserves no outgoing area there: the store overwrites the caller's frame. The MAutoSave fault was this
bug: translated func_004FDCE0 wrote 0x10 into FC550's saved PR, so execution continued at pc 0x10
(docs/COMPATIBILITY.md, mips2c volatile stack parameters).
usage: sh-elf-objdump -d X | inarg_scan.py - [--all] [--names FILE]
  default: translated functions only (dc_trace_i literal in the first 24 instructions: MIPS2C_TRACE=1 builds);
  --names FILE: only these function names (one per line, no leading underscore); --all: every function.
Output: one line per offending function; last line on stderr `# N functions ...`. Exit status 1 when N > 0.
Static heuristic: the prologue (pushes, add #-N / sub Rn,r15 before the first branch) gives the frame size; body
stores via r15, @(r0,r15) and registers derived from r15 (mov r15,Rn / add r15,Rn with a known constant)."""
import re, sys
INS = re.compile(r'^\s*([0-9a-f]+):\s+(?:[0-9a-f]{2} ){2}\s*\t(\S+)\s*(.*)$')
FN = re.compile(r'^([0-9a-f]+) <(\S+)>:$')
BR = ('jsr', 'bsr', 'bra', 'braf', 'bsrf', 'bt', 'bf', 'bt.s', 'bf.s', 'rts', 'jmp')
CMP = ('cmp/eq', 'cmp/hi', 'cmp/gt', 'cmp/ge', 'cmp/hs', 'cmp/pl', 'cmp/pz', 'tst')
def pool_const(rest):
    m = re.search(r'!\s*(?:0x)?([0-9a-f]+)\b', rest)
    return int(m.group(1), 16) if m else None
def scan(ins):
    total = 0; regs = {}; consts = {}; prol_end = len(ins)
    for k, (a, op, full) in enumerate(ins[:80]):   # frame size
        rest = full.split('!')[0].strip()
        if op in BR: prol_end = k; break
        m = re.match(r'(r\d+|fr\d+|dr\d+|xd\d+|pr|macl|mach|gbr),@-r15$', rest)
        if m and op in ('mov.l', 'sts.l', 'fmov', 'fmov.s', 'fmov.d', 'stc.l'):
            total += 8 if m.group(1).startswith(('dr', 'xd')) else 4; continue
        m = re.match(r'#(-?\d+),r15$', rest)
        if op == 'add' and m and int(m.group(1)) < 0: total += -int(m.group(1)); continue
        if op in ('mov.w', 'mov.l', 'mov'):
            c = pool_const(full); mm = re.match(r'.*,(r\d+)$', rest)
            if mm and c is not None: consts[mm.group(1)] = (c - 0x10000 if op == 'mov.w' and c & 0x8000 else c)
            mm = re.match(r'#(-?\d+),(r\d+)$', rest)
            if op == 'mov' and mm: consts[mm.group(2)] = int(mm.group(1))
        m = re.match(r'(r\d+),r15$', rest)
        if op == 'sub' and m and m.group(1) in consts: total += consts[m.group(1)]; continue
        if op == 'add' and m and consts.get(m.group(1), 0) < 0: total += -consts[m.group(1)]; continue
    hits = []
    pool = set()   # literal-pool words (targets of pc-relative loads): data, not instructions
    for a, op, full in ins:
        m = re.match(r'([0-9a-f]+) <', full.split('!')[0].strip())
        if m and op in ('mov.l', 'mov.w', 'mova'):
            t = int(m.group(1), 16); pool.add(t)
            if op == 'mov.l': pool.add(t + 2)
    for k, (a, op, full) in enumerate(ins):
        if int(a, 16) in pool: continue
        rest = full.split('!')[0].strip()
        if k < prol_end and '@-r15' in rest: continue
        m = re.match(r'#(-?\d+),(r\d+)$', rest)
        if op == 'mov' and m: consts[m.group(2)] = int(m.group(1)); regs.pop(m.group(2), None); continue
        if op in ('mov.w', 'mov.l') and re.match(r'[0-9a-f]+ <', rest):   # pc-relative literal load
            c = pool_const(full); mm = re.match(r'.*,(r\d+)$', rest)
            if mm:
                d = mm.group(1); regs.pop(d, None)
                if c is not None: consts[d] = (c - 0x10000 if op == 'mov.w' and c & 0x8000 else c)
                else: consts.pop(d, None)
            continue
        m = re.match(r'r15,(r\d+)$', rest)
        if op == 'mov' and m: regs[m.group(1)] = 0; consts.pop(m.group(1), None); continue
        if op == 'add' and m:
            d = m.group(1)
            if d in consts: regs[d] = consts.pop(d)
            else: regs.pop(d, None)
            continue
        m = re.match(r'#(-?\d+),(r\d+)$', rest)
        if op == 'add' and m:
            d = m.group(2)
            if d in regs: regs[d] += int(m.group(1))
            elif d in consts: consts[d] += int(m.group(1))
            continue
        ea = None
        if op.startswith(('mov', 'fmov')):
            src = r'(?:r\d+|fr\d+|dr\d+|xd\d+)'
            if (m := re.match(src + r',@\((\d+),r15\)$', rest)): ea = int(m.group(1))
            elif re.match(src + r',@r15$', rest): ea = 0
            elif re.match(src + r',@\(r0,r15\)$', rest): ea = consts.get('r0')
            elif (m := re.match(src + r',@\((\d+),(r\d+)\)$', rest)) and m.group(2) in regs: ea = regs[m.group(2)] + int(m.group(1))
            elif (m := re.match(src + r',@(r\d+)$', rest)) and m.group(1) in regs: ea = regs[m.group(1)]
            elif (m := re.match(src + r',@\(r0,(r\d+)\)$', rest)) and m.group(1) in regs and 'r0' in consts: ea = regs[m.group(1)] + consts['r0']
        if ea is not None and total and total <= ea < total + 16: hits.append((a, op, rest, ea - total))
        mm = re.match(r'.*,(r\d+)$', rest)   # any other write to a tracked register invalidates it
        if mm and op not in CMP and not rest.startswith('r15,'):
            d = mm.group(1)
            if not (op == 'add' and rest.startswith('#')): regs.pop(d, None)
            if not (op in ('mov', 'mov.w', 'mov.l') and (rest.startswith('#') or re.match(r'[0-9a-f]+ <', rest))): consts.pop(d, None)
    return total, hits
def main():
    args = sys.argv[1:]
    allf = '--all' in args
    names = None
    if '--names' in args: names = {l.strip() for l in open(args[args.index('--names') + 1]) if l.strip()}
    path = next((a for a in args if not a.startswith('--') and (names is None or a != args[args.index('--names') + 1])), '-')
    fh = sys.stdin if path == '-' else open(path)
    cur = None; ins = []; n = 0
    def flush():
        nonlocal n
        if not (cur and ins): return
        nm = cur[1:] if cur.startswith('_') else cur
        if names is not None: ok = nm in names
        else: ok = allf or any('dc_trace_i' in r for _, _, r in ins[:24])
        if not ok: return
        t, h = scan(ins)
        if h:
            n += 1
            print(f'{cur} frame {t}: ' + '; '.join(f'{a} {op} {r} -> in+{o}' for a, op, r, o in h[:4]), flush=True)
    for l in fh:
        l = l.rstrip('\n')
        m = FN.match(l)
        if m: flush(); cur = m.group(2); ins = []; continue
        m = INS.match(l)
        if m and cur: ins.append((m.group(1), m.group(2), m.group(3).strip()))   # rest keeps the `! const` comment
    flush()
    print(f'# {n} functions store into incoming stack-arg slots', file=sys.stderr)
    sys.exit(1 if n else 0)
main()
