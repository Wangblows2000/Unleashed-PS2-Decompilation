#!/usr/bin/env python3
"""MOVCA.L must be the first store to its 32-byte line.

MOVCA.L allocates the line without reading memory.  A store in front of it fills the line; if an interrupt, a purge or another access
puts the line out of the cache in between, MOVCA.L starts an empty one and that store is lost.  Flycast has no operand cache: only a console shows it.

  movca_order.py [--state S] FILE.elf|FILE.o ...      exit 1 and one line for each MOVCA.L with a store to its line in front, or without any MOVCA.L
                          S keeps the contents found good: only other ones are looked at again

Every MOVCA.L in the disassembly: the ways into it (up to DEPTH instructions back, through branches, round loops) are run with symbolic
registers; a store with the same base inside [address, address + 32) and no MOVCA.L of that line before it is an error.  Not seen: a
store through a pointer that was reloaded from memory or worked out apart, one in a function called on the way, one further back than DEPTH.
The control (a vertex loop in the right and in a wrong order) runs each time."""
import concurrent.futures, hashlib, os, re, subprocess, sys

DEPTH, WAYS = 110, 20000
STOPPED = []                                                      # MOVCA.L with more ways into it than that
OBJDUMP = os.environ.get('OBJDUMP') or (os.environ.get('KOS_CC_BASE', '/opt/toolchains/dc/sh-elf') + '/bin/sh-elf-objdump')
LINE = re.compile(r'^\s*([0-9a-f]+):\t(\S+)\s*([^!]*)(?:!\s*([0-9a-f]+))?')
MEM = re.compile(r'^(.*),@(?:(-)(r\d+)|\((\w+),(r\d+)\)|(r\d+))$')
LOAD = re.compile(r'@(r\d+)\+')
AT = {'_irq_save_regs': 28, '_thd_block_now': 28}   # KOS: MOVCA.L on the last word of a line (context + 220, + 188, ...; the context is 32-byte aligned)
# read by hand, not reported: the ways the check finds there cannot be taken, or the store in front is worth nothing
READ = {'_lz_dec_sh4': 'r11 (lines allocated so far) is at or past the end of each copy before it starts; only a copy\'s overshoot, written again later, lies behind it'}
SIZE = {'b': 1, 'w': 2, 'l': 4}
NODEST = ('cmp', 'tst', 'ldc', 'lds', 'mul', 'dmul', 'div', 'mac')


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


def graph(ins, sym):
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
    # a table read as code: what follows a .word that no instruction loads and nothing else leads to
    dead, todo = set(), [a for a in ins if ins.get(a - 2, ('',))[0] == '.word' and a - 2 not in data and sym[a] == sym.get(a - 2)]
    while todo:
        a = todo.pop()
        if a in dead or a not in ins or any(x not in dead for x in pred.get(a, ())): continue
        dead.add(a); todo += [a + 2] if sym.get(a + 2) == sym[a] else []
    return data | dead, pred


def before(x, r, ins):
    """the register that holds, in front of instruction x, what r is made from behind it: '' = nothing known (the way may start at x)"""
    op, arg, val = ins[x]
    if r is None: return None                                     # (a literal's address: known anywhere)
    if int(r[1:]) < 8 and ins.get(x - 2, ('',))[0] in ('jsr', 'bsr', 'bsrf'): return ''
    if arg.split(',')[-1] != r or MEM.match(arg) or op.startswith(NODEST): return r
    if op == 'mov' and re.fullmatch(r'r\d+', arg.split(',')[0]): return arg.split(',')[0]
    if op == 'add' and arg[0] == '#': return r
    return None if op in ('mov.l', 'mova') and val else ''


def ways(at, pred, ins, data):
    out, todo = [], [((at,), MEM.match(ins[at][1])[6])]
    while todo and len(out) < WAYS:
        w, r = todo.pop()
        if len(w) > 1: r = before(w[-1], r, ins)
        p = [x for x in pred.get(w[-1], ()) if x in ins and x not in data and w.count(x) < 2] if len(w) < DEPTH and r != '' else []
        if p: todo.extend((w + (x,), r) for x in p)
        else: out.append(w[::-1])
    return out, bool(todo)


def decode(op, arg, val):
    """what run() needs of an instruction, worked out once"""
    q = arg.split(','); d = q[-1]; m = MEM.match(arg); size = 0 if op.startswith('fmov') else SIZE.get(op[-1], 4)
    if op == 'movca.l': return ('M', m[6])
    if m: return ('-', m[3], size) if m[2] else ('0', m[5], size) if m[4] == 'r0' else ('S', m[5] or m[6], size, int(m[4] or 0))
    k = ('Z',) if op == 'fschg' else ('C',) if op in ('jsr', 'bsr', 'bsrf') else None
    if k is None and re.fullmatch(r'r\d+', d) and not op.startswith(NODEST):
        k = ('=', d, q[0]) if op == 'mov' and q[0][0] == 'r' else ('#', d, int(q[0][1:])) if op == 'mov' and q[0][0] == '#' else ('+', d, int(q[0][1:])) if op == 'add' and q[0][0] == '#' \
            else ('L', d, val if len(val) == 8 else 'lit' + arg.split()[0]) if op in ('mov.l', 'mova') and val else ('?', d)
    return ('A', LOAD.findall(arg), size, k)


def run(way, code, at=0):
    """the store in front of the last instruction's line, or None"""
    count, reg, stores, lines, wide, call = 0, {}, [], [], False, False
    def get(r):
        if r not in reg: reg[r] = ('i' + r, 0)
        return reg[r]
    end = len(way) - 1
    for k, a in enumerate(way):
        c = code[a]; t = c[0]; after_call, call = call, False
        if t == 'M':
            b, o = get(c[1]); o -= at
            hit = [s for s in stores if s[0] == b and s[1] < o + 32 and s[1] + s[2] > o]
            if hit and k == end: return hit[0][3]
            if hit: stores = [s for s in stores if s not in hit]
            lines.append((b, o))
        elif t == 'A':
            size = c[2] or (8 if wide else 4)
            for r in c[1]: b, o = get(r); reg[r] = (b, o + size)
            e = c[3]
            if e:
                f = e[0]
                if f == 'Z': wide = not wide
                elif f == 'C': call = True
                elif f == '=': reg[e[1]] = get(e[2])
                elif f == '#': reg[e[1]] = ('#', e[2])
                elif f == '+': b, o = get(e[1]); reg[e[1]] = (b, o + e[2])
                elif f == 'L': reg[e[1]] = (e[2], 0)
                else: count += 1; reg[e[1]] = ('s%d' % count, 0)
        else:
            size = c[2] or (8 if wide else 4); b, o = get(c[1])
            if t == '-': o -= size; reg[c[1]] = (b, o)
            elif t == '0': x = get('r0'); b, o = (b, o + x[1]) if x[0] == '#' else (None, 0)
            else: o += c[3]
            for x, y in lines:
                if x == b and y <= o < y + 32: break
            else: stores.append((b, o, size, a))
        if after_call:
            for r in range(8): count += 1; reg['r%d' % r] = ('s%d' % count, 0)
    return None


def check(text):
    n, bad = 0, []
    for sec in text.split('Disassembly of section '):                # (an object file: every section starts at 0)
        if 'movca.l' in sec: k, b = section(sec); n += k; bad += b
    return n, bad


def section(text):
    ins, sym = parse(text); data, pred = graph(ins, sym); bad, n = [], 0
    code = {a: decode(*x) for a, x in ins.items() if a not in data}
    for a in sorted(ins):
        if ins[a][0] != 'movca.l' or a in data: continue
        n += 1
        if sym[a] in READ: continue
        ws, cut = ways(a, pred, ins, data)
        if cut: STOPPED.append((sym[a], a))
        for w in ws:
            s = run(w, code, AT.get(sym[a], 0))
            if s is not None: bad.append((sym[a], a, s)); break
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
         GOOD.replace('2:	mov.l	r2,@(28,r14)', '2:	nop').replace('4:	add	#32,r14', '4:	mov.l	r2,@(60,r14)').replace('6:	mov	r14,r7', '6:	add	#32,r14').replace('8:	add	#24,r7', '8:	mov	r14,r7'),
         # a store before a call, through a register the call keeps (r10 is not r1)
         """00000000 <_g>:
   0:	mov.l	r2,@(4,r10)
   2:	jsr	@r1
   4:	nop
   6:	movca.l	r0,@r10
   8:	rts
   a:	nop
""",
         # the store at address 0
         """00000000 <_h>:
   0:	mov.l	r2,@(4,r4)
   2:	movca.l	r0,@r4
   4:	rts
   6:	nop
""")


def dump(f):
    """the disassembly of f; '' when the bytes of no MOVCA.L (0000nnnn11000011) are in the file"""
    if not re.search(rb'\xc3[\x00-\x0f]', open(f, 'rb').read()): return ''
    try: r = subprocess.run([OBJDUMP, '-d', '--no-show-raw-insn', f], capture_output=True, text=True)
    except OSError as e: sys.exit('MOVCA-ORDER: cannot run %s (%s): set OBJDUMP to sh-elf-objdump, or load env.sh (KOS_CC_BASE)' % (OBJDUMP, e.strerror))
    if r.returncode or 'file format elf32-sh' not in r.stdout:
        sys.exit("MOVCA-ORDER: %s does not disassemble %s as SH-4 (a host tool?): %s" % (OBJDUMP, f, (r.stderr.strip() or r.stdout.strip()[:80] or 'no output').splitlines()[0]))
    return r.stdout


def one(f):
    del STOPPED[:]
    k, b = check(dump(f)); return k, b, list(STOPPED)


def main():
    if check(GOOD) != (1, []) or any(len(check(w)[1]) != 1 for w in WRONG): sys.exit('MOVCA-ORDER: the control failed: the check itself is broken')
    files, seen, state = sys.argv[1:], {}, None
    if files[:1] == ['--state']: state, files = files[1], files[2:]
    me = hashlib.sha1(open(__file__, 'rb').read()).hexdigest()    # another version of the check: everything again
    try: seen = {l.split()[0]: int(l.split()[1]) for l in open(state)} if state else {}
    except (OSError, ValueError, IndexError): pass
    good, bad, n, new = {}, 0, 0, 0
    keys = [hashlib.sha1(me.encode() + open(f, 'rb').read()).hexdigest() for f in files]   # by content: an object's age says nothing (snapshots, rsync -a)
    todo = list({k: f for f, k in zip(files, keys) if k not in seen}.values()); res = {}
    if todo:   # the ways of a large object take a minute: one process a file, the slowest (largest) first
        todo.sort(key=os.path.getsize, reverse=True)
        with concurrent.futures.ProcessPoolExecutor(min(len(todo), os.cpu_count() or 1)) as pool: res = dict(zip(todo, pool.map(one, todo)))   # (a multiprocessing.Pool waits for ever
        # when dump() ends its process or the kernel does)
    done = {k: res[f] for f, k in zip(files, keys) if f in res}
    for f, key in zip(files, keys):
        if key in seen: good[key] = seen[key]; n += seen[key]; continue
        k, b, STOPPED = done[key]; n += k; bad += len(b); new += 1
        for s, a, w in b: print('MOVCA-ORDER: %s: %s: the store at %x comes before the MOVCA.L of its line at %x' % (f, s, w, a))
        for s, a in STOPPED: print('MOVCA-ORDER: %s: %s: MOVCA.L at %x: stopped after %d ways into it, the others not seen' % (f, s, a, WAYS))
        if not b and not STOPPED: good[key] = k
    if state:
        with open(state, 'w') as o: o.writelines('%s %d\n' % x for x in good.items())
    print('MOVCA-ORDER: %d files (%d new), %d MOVCA.L, %d behind a store to their line' % (len(files), new, n, bad))
    if not n: print('MOVCA-ORDER: no MOVCA.L at all: wrong files?')
    return 1 if bad or not n else 0


if __name__ == '__main__': sys.exit(main())
