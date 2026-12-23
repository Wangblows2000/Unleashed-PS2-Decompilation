#!/usr/bin/env python3
"""MOVCA.L must be the first store to its 32-byte line.

MOVCA.L allocates the line without reading memory.  A store in front of it fills the line; if an interrupt, a purge or another access
puts the line out of the cache in between, MOVCA.L starts an empty one and that store is lost.  Flycast has no operand cache: only a console shows it.

  movca_order.py FILE.elf|FILE.o ...      exit 1 and one line for each MOVCA.L with a store to its line in front

Every MOVCA.L in the disassembly: the ways into it (up to DEPTH instructions back, through branches, round loops) are run with symbolic
registers; a store with the same base inside [address, address + 32) and no MOVCA.L of that line before it is an error.  Not seen: a
store through a pointer that was reloaded from memory or worked out apart, one in a function called on the way, one further back than DEPTH.
The control (a vertex loop in the right and in a wrong order) runs each time."""
import os, re, subprocess, sys

DEPTH, WAYS = 110, 400
OBJDUMP = os.environ.get('OBJDUMP') or (os.environ.get('KOS_CC_BASE', '/opt/toolchains/dc/sh-elf') + '/bin/sh-elf-objdump')
LINE = re.compile(r'^\s*([0-9a-f]+):\t(\S+)\s*([^!]*)(?:!\s*([0-9a-f]+))?')
MEM = re.compile(r'^(.*),@(?:(-)(r\d+)|\((\w+),(r\d+)\)|(r\d+))$')
LOAD = re.compile(r'@(r\d+)\+')
AT = {'_irq_save_regs': 28, '_thd_block_now': 28}   # KOS: MOVCA.L on the last word of a line (context + 220, + 188, ...; the context is 32-byte aligned)
SIZE = {'b': 1, 'w': 2, 'l': 4}


def parse(text):
    """{address: (op, operands)}, only the blocks with a MOVCA.L and their neighbours; {address: symbol}"""
    blocks, cur = [], None
    for l in text.splitlines():
        if l.endswith('>:'):
            cur = [l.split('<')[1][:-2], [], False]; blocks.append(cur); continue
        m = LINE.match(l)
        if m and cur:
            cur[1].append((int(m[1], 16), m[2].replace('/', '.'), m[3].strip(), m[4]))
            if m[2] == 'movca.l': cur[2] = True
    ins, sym = {}, {}
    for i, b in enumerate(blocks):
        if any(x[2] for x in blocks[max(0, i - 1):i + 2]):
            for a, op, arg, val in b[1]: ins[a] = (op, arg, val); sym[a] = b[0]
    return ins, sym


def graph(ins):
    data, pred = set(), {}
    for a, (op, arg, _) in ins.items():
        if op in ('mov.l', 'mov.w') and re.match(r'[0-9a-f]+ <', arg):
            t = int(arg.split()[0], 16); data.update((t, t + 2) if op == 'mov.l' else (t,))
    def edge(a, b): pred.setdefault(b, []).append(a)
    for a, (op, arg, _) in ins.items():
        if a in data or op == '.word': continue
        before = ins.get(a - 2, ('',))[0] if a - 2 not in data else ''
        t = int(arg.split()[0], 16) if re.match(r'[0-9a-f]+ <', arg) and op[0] == 'b' else None
        if op in ('bt', 'bf'):
            edge(a, a + 2)
            if t is not None: edge(a, t)
        else:
            if before in ('bra', 'bt.s', 'bf.s'):                 # a delay slot goes where its branch goes
                b = ins[a - 2][1]
                if re.match(r'[0-9a-f]+ <', b): edge(a, int(b.split()[0], 16))
            if before not in ('bra', 'braf', 'jmp', 'rts', 'rte'): edge(a, a + 2)
    return data, pred


def ways(at, pred, ins, data):
    out, todo = [], [(at,)]
    while todo and len(out) < WAYS:
        w = todo.pop()
        p = [x for x in pred.get(w[-1], ()) if x in ins and x not in data] if len(w) < DEPTH else []
        if p: todo.extend(w + (x,) for x in p)
        elif ins.get(w[-1] - 2, ('',))[0] != '.word' or w[-1] - 2 in data: out.append(w[::-1])   # else: a table read as code
    return out


def run(way, ins, at=0):
    """the store in front of the last instruction's line, or None"""
    count, reg, stores, lines, wide, call = 0, {}, [], [], False, False
    def new():
        nonlocal count
        count += 1; return ('s%d' % count, 0)
    def get(r): return reg.setdefault(r, ('i' + r, 0))
    for k, a in enumerate(way):
        op, arg, val = ins[a]; after_call, call = call, op in ('jsr', 'bsr', 'bsrf')
        size = (8 if wide else 4) if op.startswith('fmov') else SIZE.get(op[-1], 4)
        m = MEM.match(arg); q = arg.split(','); d = q[-1]
        if op == 'movca.l':
            b, o = get(m[6]); o -= at
            hit = [s for s in stores if s[0] == b and s[1] < o + 32 and s[1] + s[2] > o]
            if hit and k == len(way) - 1: return hit[0][3]
            stores = [s for s in stores if s not in hit]; lines.append((b, o))
        elif m:
            if m[2]: b, o = get(m[3]); o -= size; reg[m[3]] = (b, o)
            elif m[4] == 'r0':
                b, o = get(m[5]); c = get('r0'); b, o = (b, o + c[1]) if c[0] == '#' else (None, 0)
            elif m[4]: b, o = get(m[5]); o += int(m[4])
            else: b, o = get(m[6])
            if not any(x == b and y <= o < y + 32 for x, y in lines): stores.append((b, o, size, a))
        else:
            for r in LOAD.findall(arg): b, o = get(r); reg[r] = (b, o + size)
            if op == 'fschg': wide = not wide
            elif re.fullmatch(r'r\d+', d) and not op.startswith(('cmp', 'tst', 'ldc', 'lds', 'mul', 'dmul', 'div', 'mac')):
                if op == 'mov' and q[0][0] == 'r': reg[d] = get(q[0])
                elif op == 'mov' and q[0][0] == '#': reg[d] = ('#', int(q[0][1:]))
                elif op == 'add' and q[0][0] == '#': b, o = get(d); reg[d] = (b, o + int(q[0][1:]))
                elif op in ('mov.l', 'mova') and val: reg[d] = (val if len(val) == 8 else 'lit' + arg.split()[0], 0)
                else: reg[d] = new()
        if after_call:
            for r in range(8): reg['r%d' % r] = new()
    return None


def check(text):
    n, bad = 0, []
    for sec in text.split('Disassembly of section '):                # (an object file: every section starts at 0)
        if 'movca.l' in sec: k, b = section(sec); n += k; bad += b
    return n, bad


def section(text):
    ins, sym = parse(text); data, pred = graph(ins); bad, n = [], 0
    for a in sorted(ins):
        if ins[a][0] != 'movca.l' or a in data: continue
        n += 1
        for w in ways(a, pred, ins, data):
            s = run(w, ins, AT.get(sym[a], 0))
            if s: bad.append((sym[a], a, s)); break
    return n, bad


# dc_strip_n's shape: the entry's last word belongs to the entry before while r14 is not yet moved on
GOOD = """00000000 <_f>:
   0:	fmov.s	@r4+,fr0
   2:	mov.l	r2,@(28,r14)
   4:	add	#32,r14
   6:	mov	r14,r7
   8:	add	#24,r7
   a:	movca.l	r0,@r14
   c:	mov.l	r3,@(24,r14)
   e:	fmov.s	fr5,@-r7
  10:	bf.s	0 <_f>
  12:	fmov.s	fr4,@-r7
"""
WRONG = (GOOD.replace('a:	movca.l	r0,@r14', 'a:	mov.l	r3,@(24,r14)').replace('c:	mov.l	r3,@(24,r14)', 'c:	movca.l	r0,@r14'),
         GOOD.replace('a:	movca.l	r0,@r14', 'a:	fmov.s	fr5,@-r7').replace('e:	fmov.s	fr5,@-r7', 'e:	movca.l	r0,@r14').replace('c:	mov.l	r3,@(24,r14)', 'c:	nop'),
         GOOD.replace('2:	mov.l	r2,@(28,r14)', '2:	nop').replace('4:	add	#32,r14', '4:	mov.l	r2,@(60,r14)').replace('6:	mov	r14,r7', '6:	add	#32,r14').replace('8:	add	#24,r7', '8:	mov	r14,r7'))


def main():
    if check(GOOD) != (1, []) or any(len(check(w)[1]) != 1 for w in WRONG): sys.exit('MOVCA-ORDER: the control failed: the check itself is broken')
    bad = n = 0
    for f in sys.argv[1:]:
        k, b = check(subprocess.run([OBJDUMP, '-d', '--no-show-raw-insn', f], capture_output=True, text=True, check=True).stdout); n += k; bad += len(b)
        for s, a, w in b: print('MOVCA-ORDER: %s: %s: the store at %x comes before the MOVCA.L of its line at %x' % (f, s, w, a))
    print('MOVCA-ORDER: %d MOVCA.L, %d behind a store to their line' % (n, bad))
    return 1 if bad or not n else 0


if __name__ == '__main__': sys.exit(main())
