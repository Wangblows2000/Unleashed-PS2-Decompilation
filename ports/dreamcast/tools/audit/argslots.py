#!/usr/bin/env python3
"""argslots.py [--nm-re REGEX] FILE.o|ELF ...: natives that write a new value into their caller's stack.

A translated caller stores only the argument registers it has set (func_00532F30 calls func_00532C40 with a0-a3 and no stack
argument), but a native declared with the whole list (a0-a3, t0-t3) owns the four slots at its entry r15: GCC puts the fifth
argument of a tail call there, or a spilled variable. Those words are then the caller's locals: 0x532F30 kept its node status
pointer in the first one, and it came back as the flags word 6 (hw-prep, 2026-12-24). A native may write a slot only with the
value it read from it (a tail call that passes its arguments on). Fix: declare the arguments the callers really set.
Exit 1 and one line a store. Straight-line model: state follows forward branches, unknown values count as new."""
import os, re, subprocess, sys
B = os.environ.get('SH_BIN', '/opt/toolchains/sh-elf/bin/') + 'sh-elf-'
a = sys.argv[1:]; pat = r'^_?__wrap_func_[0-9A-F]{8}$|^___wrap_func_[0-9A-F]{8}$'
if a and a[0] == '--nm-re': pat = a[1]; a = a[2:]
bad = n = 0

def scan(name, ins):
    """ins: (address, op, operands, literal)"""
    global bad
    off, reg, at, dead, pend = 0, {}, {}, 0, 0   # off: bytes pushed since entry; reg (and own frame words, by offset): number, ('sp', entry offset), ('arg', slot)
    for i, (ad, op, ar, lit) in enumerate(ins):
        if ad in at: off, reg = at[ad][0], dict(at[ad][1])
        elif dead == 1: off, reg = None, {}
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
                if w is not None and w >= 0 and reg.get(s) != ('arg', w):
                    bad += 1
                    print('%s+0x%x: %s %s writes the caller\'s stack word %d' % (name, ad - ins[0][0], op, ar, w // 4))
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
            if t == 'r15': off = -r[1] if r else None
            else: dst = (t, r)
        elif op in ('sts.l', 'stc.l') and t.startswith('@-r15'): off += 4
        elif op in ('lds.l', 'ldc.l') and s.startswith('@r15+'): off -= 4
        elif op in ('shll', 'shll2', 'shlr2', 'shll8') and isinstance(reg.get(ar), int):
            dst = (ar, reg[ar] >> 2 if op == 'shlr2' else reg[ar] << {'shll': 1, 'shll2': 2, 'shll8': 8}[op])
        elif not op.startswith(('tst', 'cmp', 'b', 'j', 'rts', 'nop', 'pref')): dst = (t or ar, None)
        if op.startswith(('jsr', 'bsr')):
            for r in list(reg):
                if r in ('r0', 'r1', 'r2', 'r3', 'r4', 'r5', 'r6', 'r7'): del reg[r]
        if dst:
            if dst[1] is None: reg.pop(dst[0], None)
            else: reg[dst[0]] = dst[1]
        if pend: at.setdefault(pend, (off, dict(reg))); pend = 0          # behind the delay slot
        if op in ('bra', 'bt', 'bf', 'bt.s', 'bf.s') and (m := re.match(r'([0-9a-f]+)', ar)):
            if op in ('bt', 'bf'): at.setdefault(int(m[1], 16), (off, dict(reg)))
            else: pend = int(m[1], 16)
        if op in ('bra', 'rts', 'jmp', 'braf', 'rte'): dead = 2

for f in a:
    cur, ins = None, []
    for l in subprocess.run([B + 'objdump', '-d', '--no-show-raw-insn', f], capture_output=True, text=True, check=True).stdout.splitlines():
        if m := re.match(r'([0-9a-f]{8}) <(.*)>:', l):
            if cur: scan(cur, ins)
            cur = m[2] if re.search(pat, m[2]) else None; ins = []; n += cur is not None
        elif cur and (m := re.match(r'\s*([0-9a-f]+):\s+(\S+)\s*([^!]*)(?:! ([0-9a-f]+))?', l)):
            ins.append((int(m[1], 16), m[2], m[3].strip(), int(m[4], 16) if m[4] else None))
    if cur: scan(cur, ins)
print('argslots: %d natives, %d stores of a new value into the caller\'s stack' % (n, bad))
sys.exit(1 if bad else 0)
