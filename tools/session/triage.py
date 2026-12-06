#!/usr/bin/env python3
"""Pre-triage ASM FALLBACK sources before a C-conversion worker sees them (no model tokens).

Reads the inline asm body of each source and prints one tag string per target:
  SKIP:<reason>  patterns that no compiler build reproduced in Phase 4b chunks 1-9
  hints          comma list: LIB, FLOAT, VU, PMF, O0, SPLIT, NOPBR, NM<diff> (near_miss draft, words differing)
Tags are heuristics for ordering and prompting only; they never mark a function MATCHED or BLOCKED.

usage: triage.py QUEUE_FILE [--from N --to M]   (QUEUE rows: ADDR MODULE SIZE SOURCE SYMBOL ...)
       prints: ADDR TAGS
"""
import os, re, sys

R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))

INSN = re.compile(r'^\s+([a-z][a-z0-9.]*)\b\s*(.*)$')
SREG_SAVE_A = re.compile(r'^(s[0-7]|fp|ra|sp),.*\(a[0-3]\)')


def body(path):
    out = []
    for ln in open(path, errors='replace'):
        ln = ln.split('#')[0].rstrip()
        m = INSN.match(ln)
        if m and not ln.lstrip().startswith(('extern', '#', '/*', '//', '}')):
            out.append((m.group(1), m.group(2).replace(' ', '')))
        elif re.match(r'^L[0-9A-F]+:', ln.strip()):
            out.append(('LABEL', ln.strip()))
    return out


def regs_read(op, args):
    parts = re.split(r'[,()]', args)
    if op in ('sw', 'sd', 'sq', 'sb', 'sh', 'swc1', 'sqc2', 'beq', 'bne', 'beql', 'bnel', 'jr', 'jalr'):
        return parts
    return parts[1:]


def nm_diff(addr, module):
    stem = '' if module == 'SLUS_218.46' else os.path.basename(module).split('.')[0] + '_'
    p = os.path.join(R, 'near_miss', '%sfunc_%s.cpp' % (stem, addr[2:].upper().zfill(8)))
    if not os.path.exists(p):
        return None
    m = re.search(r'near miss:\s*(\d+)\s*/\s*(\d+)', open(p).readline())
    return int(m.group(2)) - int(m.group(1)) if m else -1


def triage(addr, module, size, src):
    p = os.path.join(R, src)
    if not os.path.exists(p) or 'ASM FALLBACK' not in open(p).read(400):
        return 'DONE'
    ins = [x for x in body(p) if x[0] != 'LABEL']
    ops = [o for o, _ in ins]
    hints, skip = [], None
    a = int(addr, 16)
    if module == 'SLUS_218.46' and 0x00510000 <= a < 0x00540000:
        hints.append('LIB')
    if any(o.endswith('.s') or o in ('lwc1', 'swc1', 'mtc1', 'mfc1') for o in ops):
        hints.append('FLOAT')
    if any(o.startswith(('vadd', 'vmul', 'vsub', 'vmadd', 'vop', 'vsqrt', 'vdiv', 'vwait')) or o in ('lqc2', 'sqc2', 'qmfc2', 'qmtc2', 'ctc2', 'cfc2') for o in ops):
        hints.append('VU')
    if any('__ptmf' in x for _, x in ins):
        hints.append('PMF')
    # first use of $t9 is a read -> runtime routine taking t9 as input
    for o, x in ins:
        if 't9' in x:
            if 't9' in regs_read(o, x):
                skip = 't9-input'
            break
    if sum(1 for o, x in ins if o == 'sq' and SREG_SAVE_A.match(x)) >= 6:
        skip = skip or 'register-context-save'
    # returns / splits / filler
    ret = [i for i, (o, x) in enumerate(ins) if o == 'jr' and x == 'ra']
    if not ret and not any(o in ('j', 'jr') for o in ops):
        skip = skip or 'no-return-fragment'
    if ret:
        last = ret[-1] + 2   # past the delay slot
        tail = ops[last:]
        if tail and any(o == 'addiu' and ins[last + k][1].startswith('sp,sp,-') for k, o in enumerate(tail)):
            hints.append('SPLIT')
        elif tail and any(o != 'nop' for o in tail) and not any(o in ('j', 'b', 'beq', 'bne') for o in ops[:last]):
            skip = skip or 'unreachable-filler'
    # sqrt/rsqrt with reloaded constants: scheduling barrier no build reproduced
    if any(o in ('sqrt.s', 'rsqrt.s') for o in ops):
        consts = [x for o, x in ins if o == 'mtc1']
        if len(consts) != len(set(consts)):
            skip = skip or 'sqrt-barrier-reload'
    # every branch nop-padded, no branch-likely: old-build or hand-scheduled shape (1 of 273 converted had it)
    br = [i for i, o in enumerate(ops) if o in ('beq', 'bne', 'beqz', 'bnez', 'b', 'j', 'bgez', 'bltz', 'blez', 'bgtz')]
    likely = any(o.endswith('l') and o.startswith('b') for o in ops)
    if len(br) >= 3 and not likely and all(i + 1 < len(ops) and ops[i + 1] == 'nop' for i in br):
        hints.append('NOPBR')   # old builds (3.0b38, b119) leave these: csweep --all-flags first
    # -O0 frame: arguments spilled to the frame right after the prologue
    if len(ins) > 3 and ins[0][0] == 'addiu' and ins[0][1].startswith('sp,sp,-'):
        early = ins[1:8]
        if sum(1 for o, x in early if o in ('sw', 'sd', 'sq') and re.match(r'a[0-3],', x)) >= 2:
            hints.append('O0')
    d = nm_diff(addr, module)
    if d is not None:
        hints.append('NM%d' % d if d >= 0 else 'NM')
    if skip:
        return 'SKIP:' + skip
    return ','.join(hints) or '-'


def main():
    args = sys.argv[1:]
    fr = int(args[args.index('--from') + 1]) if '--from' in args else 0
    to = int(args[args.index('--to') + 1]) if '--to' in args else 10 ** 9
    rows = [l.split() for l in open(args[0]) if l.strip()]
    for r in rows[fr:to]:
        print(r[0], triage(r[0], r[1], r[2], r[3]))


if __name__ == '__main__':
    main()
