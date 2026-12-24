#!/usr/bin/env python3
"""argslots.py [--nm-re REGEX] FILE.o|ELF ...: natives that write a new value into their caller's stack.

A translated caller stores only the argument registers it has set (func_00532F30 calls func_00532C40 with a0-a3 and no stack
argument), but a native declared with the whole list (a0-a3, t0-t3) owns the four slots at its entry r15: GCC puts the fifth
argument of a tail call there, or a spilled variable. Those words are then the caller's locals: 0x532F30 kept its node status
pointer in the first one, and it came back as the flags word 6 (hw-prep, 2026-12-24). A native may write a slot only with the
value it read from it (a tail call that passes its arguments on). Fix: declare the arguments the callers really set.
Exit 1 and one line a store. The state is followed over all branches to a fixed point (equal values only where paths meet), into
the cases of a jump table with nothing known but the stack depth; an unknown value counts as new. The link runs it over the
objects of the natives; --nm-re . on the ELF looks at every function."""
import os, re, subprocess, sys
B = os.environ.get('SH_BIN', '/opt/toolchains/sh-elf/bin/') + 'sh-elf-'
OWN = {   # stack words every caller stores (reviewed in the game's code), so they are the native's to use
    '__wrap_func_0062F5E0': 1,   # t0: set by all four callers, 0x62FC6C 0x62FEF8 0x630DAC 0x630FC8
}
a = sys.argv[1:]; pat = r'^___?wrap_'
if a and a[0] == '--nm-re': pat = a[1]; a = a[2:]
bad = n = lost = 0; blind = set()

def scan(name, ins):
    at = {}
    pool = set()                              # literal words, disassembled as code
    for ad, op, ar, lit in ins:
        if ad not in pool and op in ('mov.w', 'mov.l') and (m := re.match(r'([0-9a-f]+) <', ar)): pool |= {int(m[1], 16), int(m[1], 16) + (2 if op == 'mov.l' else 0)}
    first = ins[0][0] if ins else 0
    ins = [i for i in ins if i[0] not in pool]
    for k in range(12):                       # the last pass reports
        n0 = {t: (o, len(r)) for t, (o, r) in at.items()}
        out = walk(name, ins, at, first)
        if n0 == {t: (o, len(r)) for t, (o, r) in at.items()}: break
    global bad, lost
    lost += k == 11
    bad += len(out)
    for l in out: print(l)

def merge(at, t, off, reg):
    if off is None: return
    if t in at:
        r = at[t][1]
        for k in [k for k in r if reg.get(k) != r[k]]: del r[k]
    else: at[t] = (off, dict(reg))

def walk(name, ins, at, first):
    """ins: (address, op, operands, literal); at: branch target -> state"""
    off, reg, dead, pend, call, tab, out = 0, {}, 0, 0, 0, None, []   # off: bytes pushed since entry; reg (and own frame words, by offset): number, ('sp', entry offset), ('arg', slot)
    for i, (ad, op, ar, lit) in enumerate(ins):
        if ad in at:
            if dead != 1: merge(at, ad, off, reg)
            off, reg = at[ad][0], dict(at[ad][1])
        elif dead == 1: off, reg = tab, {}    # tab: the stack depth at the last jump table
        if dead: dead -= 1
        if off is None: continue              # not reached by a forward branch
        val = lambda r: ('sp', -off) if r == 'r15' else reg.get(r)
        dst = None
        def addr(t):
            if m := re.fullmatch(r'@\((-?\d+),(r\d+)\)', t): b, d = val(m[2]), int(m[1])
            elif m := re.fullmatch(r'@\(r0,(r\d+)\)', t):
                b, d = val(m[1]), reg.get('r0')
                if isinstance(b, int): b, d = d, b
            elif m := re.fullmatch(r'@(r\d+)', t): b, d = val(m[1]), 0
            else: return None
            return b[1] + d if isinstance(b, tuple) and b[0] == 'sp' and isinstance(d, int) else None
        s, _, t = ar.rpartition(',') if not ar.endswith(')') else (lambda k: (ar[:k], ',', ar[k + 1:]))(ar.rfind(',@') if ',@' in ar else 0)
        if op.startswith('mov') or op.startswith('fmov'):
            if t.startswith('@') and '-r' not in t:
                w = addr(t)
                if w is not None and w < 0: reg[w] = val(s)
                if w is not None and w < 256 and w >= 4 * OWN.get(name[name.startswith('___'):], 0) and reg.get(s) != ('arg', w):
                    out.append('%s+0x%x: %s %s writes the caller\'s stack word %d' % (name, ad - first, op, ar, w // 4))
            elif t.startswith('@-r15'): off += 8 if op == 'fmov.d' else 4; reg[-off] = val(s)
            elif s.startswith('@r15+'): dst = (t, reg.get(-off)); off -= 4
            elif s.startswith('@'):
                w = addr(s); dst = (t, ('arg', w) if w is not None and w >= 0 else reg.get(w))
            elif s.startswith('#'): dst = (t, int(s[1:]))
            elif lit is not None and op in ('mov.w', 'mov.l'): dst = (t, lit - 0x10000 if op == 'mov.w' and lit & 0x8000 else lit)
            elif t == 'r15': b = val(s); off = -b[1] if isinstance(b, tuple) and b[0] == 'sp' else off
            else: dst = (t, val(s))
        elif op in ('add', 'sub'):
            v = int(s[1:]) if s.startswith('#') else val(s); u = val(t)
            if op == 'sub' and isinstance(v, int): v = -v
            if isinstance(v, tuple) and isinstance(u, int): v, u = u, v
            r = u + v if isinstance(u, int) and isinstance(v, int) else ('sp', u[1] + v) if isinstance(u, tuple) and u[0] == 'sp' and isinstance(v, int) else None
            if t == 'r15':
                off = -r[1] if r else None
                if not r: blind.add(name)
            else: dst = (t, r)
        elif op in ('sts.l', 'stc.l') and t.startswith('@-r15'): off += 4
        elif op in ('lds.l', 'ldc.l') and s.startswith('@r15+'): off -= 4
        elif op in ('shll', 'shll2', 'shlr2', 'shll8') and isinstance(reg.get(ar), int):
            dst = (ar, reg[ar] >> 2 if op == 'shlr2' else reg[ar] << {'shll': 1, 'shll2': 2, 'shll8': 8}[op])
        elif not op.startswith(('tst', 'cmp', 'b', 'j', 'rts', 'nop', 'pref')): dst = (t or ar, None)
        if dst:
            if dst[1] is None: reg.pop(dst[0], None)
            else: reg[dst[0]] = dst[1]
        if pend: merge(at, pend, off, reg); pend = 0          # behind the delay slot
        if call: call = 0; [reg.pop(r, None) for r in ('r0', 'r1', 'r2', 'r3', 'r4', 'r5', 'r6', 'r7')]
        if op.startswith(('jsr', 'bsr')): call = 1
        if op in ('bra', 'bt', 'bf', 'bt.s', 'bf.s') and (m := re.match(r'([0-9a-f]+)', ar)):
            if op in ('bt', 'bf'): merge(at, int(m[1], 16), off, reg)
            else: pend = int(m[1], 16)
        if op == 'braf':
            if isinstance(reg.get(ar), int): pend = ad + 4 + reg[ar]    # a far bra
            else: tab = off
        if op in ('bra', 'rts', 'jmp', 'braf', 'rte'): dead = 2
    return out

for f in a:
    if f.endswith('.o') and pat.startswith('^___?wrap_') and b'__wrap_' not in open(f, 'rb').read(): continue
    cur, ins = None, []
    for l in subprocess.run([B + 'objdump', '-d', '--no-show-raw-insn', f], capture_output=True, text=True, check=True).stdout.splitlines():
        if m := re.match(r'([0-9a-f]{8}) <(.*)>:', l):
            if cur: scan(cur, ins)
            cur = m[2] if re.search(pat, m[2]) else None; ins = []; n += cur is not None
        elif cur and (m := re.match(r'\s*([0-9a-f]+):\s+(\S+)\s*([^!]*)(?:! ([0-9a-f]+))?', l)):
            ins.append((int(m[1], 16), m[2], m[3].strip(), int(m[4], 16) if m[4] else None))
    if cur: scan(cur, ins)
print('argslots: %d natives, %d stores of a new value into the caller\'s stack' % (n, bad)
      + (', %d functions without a fixed point' % lost if lost else '') + (', stack depth unknown in part of: ' + '%d: ' % len(blind) + ' '.join(sorted(blind)[:20]) if blind else ''))
sys.exit(1 if bad else 0)
