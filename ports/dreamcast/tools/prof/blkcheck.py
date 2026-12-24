#!/usr/bin/env python3
"""Are the functions whose blocks were moved (tools/gccplugin/blkpack.cc) still the same program?

usage: blkcheck.py NEW.elf OLD.elf [-v]
Both ELFs from the same sources, OLD built with the list of blocks.py --open. Every function of src/mem/blocks.txt is walked in
both ELFs at once from its first instruction. Between two branches each side is run on symbols (registers, T, FPSCR, memory as the
chain of its stores): both must store the same values at the same places in the same order, call the same functions with the
same arguments, branch on the same condition to ways that match again, and return the same. A register may differ only while nothing
uses it (GCC's delay slot pass picks other instructions for the slots when the blocks lie in another order). For the new function alone:
every branch ends in the function, every pc-relative load reads data and not code, no delay slot holds a branch or a pc-relative load.
(A displacement out of range stops the assembler.)"""
import collections, os, struct, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import blocks
RTS, RTE = 0x000B, 0x002B
R = ['r%d' % i for i in range(16)]; FR = ['f%d' % i for i in range(16)]
ALL = R + FR + ['T', 'S', 'MH', 'ML', 'PR', 'GBR', 'FPUL', 'FPSCR', 'XF', 'SYS']

# pattern: reads > writes. n, m: general registers; N, M: float registers; 0: r0; V, W: float vectors of n, m; ld, st: memory
TABLE = '''
0110nnnnmmmm0011 m>n | 1110nnnniiiiiiii >n | 0111nnnniiiiiiii n>n | 0011nnnnmmmm1100 n m>n | 0011nnnnmmmm1000 n m>n | 0011nnnnmmmm1110 n m T>n T
0011nnnnmmmm1010 n m T>n T | 0011nnnnmmmm1111 n m>n T | 0011nnnnmmmm1011 n m>n T | 0110nnnnmmmm1011 m>n | 0110nnnnmmmm1010 m T>n T | 0110nnnnmmmm0111 m>n
0110nnnnmmmm1000 m>n | 0110nnnnmmmm1001 m>n | 0110nnnnmmmm1100 m>n | 0110nnnnmmmm1101 m>n | 0110nnnnmmmm1110 m>n | 0110nnnnmmmm1111 m>n | 0010nnnnmmmm1101 n m>n
0010nnnnmmmm1001 n m>n | 0010nnnnmmmm1010 n m>n | 0010nnnnmmmm1011 n m>n | 11001001iiiiiiii 0>0 | 11001010iiiiiiii 0>0 | 11001011iiiiiiii 0>0 | 11001000iiiiiiii 0>T
0010nnnnmmmm1000 n m>T | 0010nnnnmmmm1100 n m>T | 0011nnnnmmmm0000 n m>T | 0011nnnnmmmm0010 n m>T | 0011nnnnmmmm0011 n m>T | 0011nnnnmmmm0110 n m>T | 0011nnnnmmmm0111 n m>T
10001000iiiiiiii 0>T | 0100nnnn00010001 n>T | 0100nnnn00010101 n>T | 0100nnnn00010000 n>n T | 0000nnnn00101001 T>n | 0000000000001000 >T | 0000000000011000 >T
0100nnnn00000000 n>n T | 0100nnnn00000001 n>n T | 0100nnnn00100000 n>n T | 0100nnnn00100001 n>n T | 0100nnnn00000100 n>n T | 0100nnnn00000101 n>n T
0100nnnn00100100 n T>n T | 0100nnnn00100101 n T>n T | 0100nnnn00001000 n>n | 0100nnnn00011000 n>n | 0100nnnn00101000 n>n | 0100nnnn00001001 n>n | 0100nnnn00011001 n>n
0100nnnn00101001 n>n | 0100nnnnmmmm1100 n m>n | 0100nnnnmmmm1101 n m>n | 0010nnnnmmmm0111 n m>T SYS | 0000000000011001 >T SYS | 0011nnnnmmmm0100 n m T SYS>n T SYS
0000nnnnmmmm0111 n m>ML | 0010nnnnmmmm1110 n m>ML | 0010nnnnmmmm1111 n m>ML | 0011nnnnmmmm1101 n m>MH ML | 0011nnnnmmmm0101 n m>MH ML | 0000nnnn00001010 MH>n | 0000nnnn00011010 ML>n
0000nnnn00101010 PR>n | 0000nnnn01011010 FPUL>n | 0000nnnn01101010 FPSCR>n | 0000nnnn00010010 GBR>n | 0100mmmm00001010 m>MH | 0100mmmm00011010 m>ML | 0100mmmm00101010 m>PR
0100mmmm01011010 m>FPUL | 0100mmmm00001110 m>SYS T S | 0000nnnn00000010 SYS T S>n | 0100nnnn00011011 n ld st>T | 0100mmmm00011110 m>GBR | 0000000000101000 >MH ML
0110nnnnmmmm0000 m ld>n | 0110nnnnmmmm0001 m ld>n | 0110nnnnmmmm0010 m ld>n | 0110nnnnmmmm0100 m ld>n m | 0110nnnnmmmm0101 m ld>n m | 0110nnnnmmmm0110 m ld>n m
10000100mmmmiiii m ld>0 | 10000101mmmmiiii m ld>0 | 0101nnnnmmmmiiii m ld>n | 0000nnnnmmmm1100 0 m ld>n | 0000nnnnmmmm1101 0 m ld>n | 0000nnnnmmmm1110 0 m ld>n
11000100iiiiiiii GBR ld>0 | 11000101iiiiiiii GBR ld>0 | 11000110iiiiiiii GBR ld>0 | 11000000iiiiiiii GBR 0 st> | 11000001iiiiiiii GBR 0 st> | 11000010iiiiiiii GBR 0 st>
0010nnnnmmmm0000 n m st> | 0010nnnnmmmm0001 n m st> | 0010nnnnmmmm0010 n m st> | 0010nnnnmmmm0100 n m st>n | 0010nnnnmmmm0101 n m st>n | 0010nnnnmmmm0110 n m st>n
10000000mmmmiiii m 0 st> | 10000001mmmmiiii m 0 st> | 0001nnnnmmmmiiii n m st> | 0000nnnnmmmm0100 0 n m st> | 0000nnnnmmmm0101 0 n m st> | 0000nnnnmmmm0110 0 n m st>
0100nnnn00100010 n PR st>n | 0100nnnn00000010 n MH st>n | 0100nnnn00010010 n ML st>n | 0100nnnn01010010 n FPUL st>n | 0100nnnn01100010 n FPSCR st>n
0100mmmm00100110 m ld>PR m | 0100mmmm00000110 m ld>MH m | 0100mmmm00010110 m ld>ML m | 0100mmmm01010110 m ld>FPUL m
0000nnnn10000011 n st> | 0000nnnn10010011 n st> | 0000nnnn10100011 n st> | 0000nnnn10110011 n st> | 0000nnnn11000011 n 0 st>
1111nnnnmmmm1100 M>N | 1111nnnnmmmm1000 m ld>N | 1111nnnnmmmm1001 m ld>N m | 1111nnnnmmmm0110 0 m ld>N | 1111nnnnmmmm1010 n M st> | 1111nnnnmmmm1011 n M st>n | 1111nnnnmmmm0111 0 n M st>
1111nnnn10001101 >N | 1111nnnn10011101 >N | 1111nnnn01011101 N>N | 1111nnnn01001101 N>N | 1111nnnn01101101 N>N | 1111nnnn01111101 N>N | 1111nnnnmmmm0000 N M>N | 1111nnnnmmmm0001 N M>N
1111nnnnmmmm0010 N M>N | 1111nnnnmmmm0011 N M>N | 1111nnnnmmmm1110 F0 N M>N | 1111nnnnmmmm0100 N M>T | 1111nnnnmmmm0101 N M>T | 1111nnnn00101101 FPUL>N | 1111nnnn00111101 N>FPUL
1111nnnn00011101 N>FPUL | 1111nnnn00001101 FPUL>N
'''


def table():
    d = {}
    for e in TABLE.replace('\n', '|').split('|'):
        if not e.strip(): continue
        p, s = e.split(None, 1); rd, wr = s.split('>'); assert len(p) == 16, p
        d.setdefault(int(''.join('1' if c in '01' else '0' for c in p), 2), {})[int(''.join(c if c in '01' else '0' for c in p), 2)] = (rd.split(), wr.split())
    return d
DEC = table()


def decode(w):
    for m, d in DEC.items():
        if w & m in d:
            rd, wr = d[w & m]; n, k = w >> 8 & 15, w >> 4 & 15
            if '0100' == format(w >> 12, '04b') and 'm' in rd and 'n' not in rd + wr: k = n            # 0100mmmm........
            if w >> 9 == 0b1000010 or w >> 9 == 0b1000000: k = w >> 4 & 15                             # mov.b/w @(disp,Rm)
            t = {'n': R[n], 'm': R[k], 'N': FR[n], 'M': FR[k], '0': 'r0', 'F0': 'f0'}
            f = w >> 12 == 15; r = [t.get(x, x) for x in rd] + (['FPSCR'] if f else [])
            imm = w & ~(0x0F00 if t['n'] in r + [t.get(x, x) for x in wr] and ('n' in rd + wr or 'N' in rd + wr or k == n and 'm' in rd) else 0)
            return m, w & m, r, [t.get(x, x) for x in wr], w & ~m & 0xFFFF & ~regs_mask(w & m, rd + wr)
    return None


def regs_mask(op, names):
    """the bits of an instruction that only name registers"""
    k = 0
    if 'n' in names or 'N' in names: k |= 0x0F00
    if 'm' in names or 'M' in names: k |= 0x0F00 if op >> 12 == 4 and 'n' not in names else 0x00F0
    return k


class Elf:
    def __init__(self, path):
        sec = blocks.sections(path); self.img = []; self.bss = sec.get('.bss', (0, 0, 0))
        with open(path, 'rb') as f:
            for s, (a, o, z) in sec.items():
                if a and s not in ('.bss', '.sbss', '.stack'): f.seek(o); self.img.append((a, f.read(z), s))
        self.fn = collections.defaultdict(list); self.at = {}; every = blocks.functions(path)
        for a, z, n in every: self.fn[n].append((a, z)); self.at.setdefault(a, n)
        self.size = {}
        for l in subprocess.run(['sh-elf-nm', '-S', path], capture_output=True, text=True).stdout.splitlines():
            p = l.split()
            if len(p) < 3: continue
            a = int(p[0], 16); self.at.setdefault(a, p[-1])
            if len(p) == 4: self.size[a] = max(int(p[1], 16), self.size.get(a, 0))
        self.sorted = sorted(self.at)
    def rd(self, a, n):
        for b, d, _ in self.img:
            if b <= a <= b + len(d) - n: return int.from_bytes(d[a - b:a - b + n], 'little')
        raise Bad('read outside the program at %#x' % a)
    def name(self, v):
        """a constant that is an address of the program: by symbol, or by what lies there"""
        import bisect
        if v in self.at: return 'sym', self.at[v]
        i = bisect.bisect_right(self.sorted, v) - 1; a = self.sorted[i] if i >= 0 else 0
        if a and v < a + self.size.get(a, 0): return 'sym', self.at[a], v - a
        for b, d, s in self.img:
            if b <= v < b + len(d):
                if s not in ('.text', '.cold'): return 'data', d[v - b:v - b + 16].split(b'\0')[0] or d[v - b:v - b + 8]
                break
        else:
            if not self.bss[0] <= v < self.bss[0] + self.bss[2]: return v
        return 'sym', self.at[a], v - a


class Bad(Exception): pass


def s8(x): return x - 256 if x & 128 else x
def s12(x): return x - 4096 if x & 2048 else x


class Side:
    """one function of one ELF"""
    def __init__(self, e, a, z): self.e, self.a, self.z = e, a, z; self.code = set(); self.data = set(); self.table = 0
    def op(self, pc):
        if not self.a <= pc < self.a + self.z: raise Bad('leaves the function at %#x' % pc)
        self.code.add(pc); return self.e.rd(pc, 2)
    def plain(self, st, pc, slot=False):
        """one instruction without a branch, on the symbolic state"""
        w = self.op(pc); h = w >> 12
        if slot and (w >> 8 in (0x89, 0x8B, 0x8D, 0x8F, 0xC3) or h in (0xA, 0xB) or w & 0xF0FF in (0x0003, 0x0023, 0x400B, 0x402B) or w in (RTS, RTE)): raise Bad('branch in the delay slot at %#x' % pc)
        if h in (9, 13) or w >> 8 == 0xC7:
            if slot: raise Bad('pc-relative load in the delay slot at %#x' % pc)
            if w >> 8 == 0xC7: self.table = (pc & ~3) + 4 + (w & 255) * 4; st['r0'] = mk('mova'); return
            n = 2 if h == 9 else 4; a = pc + 4 + (w & 255) * 2 if n == 2 else (pc & ~3) + 4 + (w & 255) * 4
            if not self.a <= a < self.a + self.z: raise Bad('literal outside the function at %#x' % pc)
            self.data.update(range(a, a + n, 2)); v = self.e.rd(a, n); st[R[w >> 8 & 15]] = mk('lit', (v ^ 0x8000) - 0x8000 & 0xFFFFFFFF if n == 2 else self.e.name(v)); return
        if w == 9: return
        if w >> 12 == 6 and w & 15 == 3: st[R[w >> 8 & 15]] = st[R[w >> 4 & 15]]; return                # mov: the same value
        if w >> 12 == 14: st[R[w >> 8 & 15]] = mk('lit', s8(w & 255) & 0xFFFFFFFF); return
        if h == 15 and w & 0xF0FF in (0xF0ED, 0xF0FD) or h == 15 and w & 0xFF in (0xED, 0xFD) and w != 0xF3FD and w != 0xFBFD:       # fipr, ftrv, fsca, fsrra apart
            n = w >> 8 & 12; k = (w >> 8 & 3) * 4
            if w & 0xFF == 0xED: st[FR[n + 3]] = mk('op', 0xF0ED, 0, st['FPSCR'], *(st[r] for r in FR[n:n + 4]), *(st[r] for r in FR[k:k + 4])); return
            if w & 0x3FF == 0x1FD: rd, wr = FR[n:n + 4] + ['XF'], FR[n:n + 4]
            else: rd, wr = ['FPUL'], FR[w >> 8 & 14:(w >> 8 & 14) + 2]
            v = mk('op', 0xF0FD, w >> 8 & 3, st['FPSCR'], *(st[r] for r in rd))
            for i, r in enumerate(wr): st[r] = mk('of', i, v)
            return
        d = decode(w)
        if d and self.pairs and h == 15:                              # fmov may move pairs here (FPSCR.SZ): both halves, and the step of @r+ / @-r with it
            m, op, rd, wr, imm = d; two = lambda l: [x for r in l for x in ((r, FR[FR.index(r) ^ 1]) if r in FR else (r,))]
            v = mk('op', op, w & 0x110, *(st[r] if r not in ('ld', 'st') else st['mem'] for r in two(rd)), *(st[r] for r in two([r for r in wr if r in FR])))
            for i, r in enumerate(two(wr)): st[r] = mk('of', i, v)
            if 'st' in rd: st['mem'] = mk('mem', v)
            return
        if d is None:                                                  # anything else: reads and writes the whole state
            v = mk('op', w, 0, *(st[r] for r in ALL), st['mem'])
            for r in FR + ['XF', 'T', 'FPUL', 'FPSCR'] if h == 15 else ALL: st[r] = mk('of', r, v)
            if h == 15 and w & 15 in (7, 10, 11) or h != 15: st['mem'] = mk('mem', v)
            if h == 15 and w & 15 in (9, 11): st[R[w >> (4 if w & 15 == 9 else 8) & 15]] = mk('adr', w & 15, st[R[w >> (4 if w & 15 == 9 else 8) & 15]], st['FPSCR'])
            return
        m, op, rd, wr, imm = d; v = [st[r] if r not in ('ld', 'st') else st['mem'] for r in rd]
        if op in SWAP: v.sort()
        v = mk('op', op, imm, *v)
        for r in wr: st[r] = mk('of', wr.index(r), v)
        if 'st' in rd: st['mem'] = mk('mem', v)
    def segment(self, pc, st):
        """from pc to the next decision -> ('cond', way when T, way when not T) | ('stop', what) | ('table', base) | ('loop',)"""
        seen = set()
        while True:
            if pc == self.a + self.z and self.calls: return ('stop', 'the call does not come back')
            w = self.op(pc); h = w >> 8
            if h in (0x89, 0x8B, 0x8D, 0x8F):
                t = pc + 4 + s8(w & 255) * 2; n = pc + 2; c = st['T']
                if h >= 0x8D: self.plain(st, pc + 2, True); n = pc + 4
                return ('cond', t, n, c) if h in (0x89, 0x8D) else ('cond', n, t, c)
            if w >> 12 == 0xA:
                self.plain(st, pc + 2, True); pc += 4 + s12(w & 4095) * 2
                if pc in seen: return ('loop',)
                seen.add(pc); continue
            if w >> 12 == 0xB or w & 0xF0FF in (0x400B, 0x0003):
                to = mk('lit', self.e.name(pc + 4 + s12(w & 4095) * 2)) if w >> 12 == 0xB else mk('jsr', w & 255, st[R[w >> 8 & 15]]); self.plain(st, pc + 2, True); self.call(st, to); pc += 4; continue
            if w in (RTS, RTE): self.plain(st, pc + 2, True); return ('stop', 'rts')
            if w & 0xF0FF == 0x402B: to = st[R[w >> 8 & 15]]; self.plain(st, pc + 2, True); return ('stop', to)
            if w & 0xF0FF == 0x0023:
                b = st[R[w >> 8 & 15]]; self.plain(st, pc + 2, True); t = TERM[b]
                if t[0] != 'lit' or not isinstance(t[1], int): return ('table', pc + 4, b)
                pc = pc + 4 + t[1] & 0xFFFFFFFF                          # a far bra
                if pc in seen: return ('loop',)
                seen.add(pc); continue
            self.plain(st, pc); pc += 2
    def call(self, st, to):
        """arguments that differ are noted; what a call may change is new and the same on both sides"""
        self.calls.append((to, st['mem'], tuple(st[r] for r in R[4:8] + FR[4:12] + ['r15', 'FPSCR'])))
        v = mk('call', len(self.calls), to, st['mem'], st['r15'])
        for r in R[:8] + FR[:12] + ['T', 'MH', 'ML', 'PR', 'FPUL', 'XF', 'mem']: st[r] = mk('of', r, v)


MEMO = {}; TERM = []
def mk(*t):      # equal terms have equal numbers
    if t not in MEMO: MEMO[t] = len(TERM); TERM.append(t)
    return MEMO[t]


def carry(sx, sy, deep):
    """both register states as they enter the next stretch: constants, and what was computed or loaded from today's memory up to `deep`
    steps back, stay known (the slot pass leaves out a load whose value is still in a register); every other value is a name, one for both sides"""
    names, done = {}, {}
    def go(v, mem):                       # -> (steps, form); the form depends on v alone, so equal values stay equal wherever they stand
        k = (v, mem)
        if k in done: return done[k]
        t = TERM[v]; r = None
        if t[0] in ('lit', 'mova'): r = 0, ('=', t)
        elif t[0] == 'of' and TERM[t[2]][0] == 'op' and len(TERM[t[2]]) < 12:
            o = TERM[t[2]]; args, d = [], 0
            for w in o[3:]:
                if w == mem: args.append('M'); continue
                if TERM[w][0] == 'mem' or TERM[w] == ('in', 'mem'): d = 99; break
                n, f = go(w, mem); d = max(d, n); args.append(f)
            if d < deep: r = d + 1, ('f', t[1], o[1], o[2], *args)
        done[k] = r or (0, ('n', names.setdefault(v, len(names)))); return done[k]
    return tuple(go(s[r], s['mem'])[1] for s in (sx, sy) for r in ALL)


def join(a, b):
    """what two ways into the same place have in common: equal constants and terms, and which values are equal to each other"""
    names = {}
    def go(u, v):
        if u == v and u[0] == '=': return u
        if u == 'M' == v: return u
        if u[0] == 'f' == v[0] and u[:4] == v[:4] and len(u) == len(v):
            if u[2] in SWAP and u[4] != v[4] and u[5] != v[5] and (u[4] == v[5] or u[5] == v[4] or u[4][:3] != v[4][:3]): v = v[:4] + (v[5], v[4])
            if [w == 'M' for w in u[4:]] == [w == 'M' for w in v[4:]]: return u[:4] + tuple(go(w, z) for w, z in zip(u[4:], v[4:]))
        return ('n', names.setdefault((u, v), len(names)))
    return tuple(go(u, v) for u, v in zip(a, b))


def back(c):
    if c == 'M': return mk('in', 'mem')
    if c[0] == '=': return mk(*c[1])
    if c[0] == 'n': return mk('in', c[1])
    v = [back(x) for x in c[4:]]
    if c[2] in SWAP: v.sort()
    return mk('of', c[1], mk('op', c[2], c[3], *v))


def index(v):
    """what a switch's table is indexed with (its entries may be bytes in one ELF and words in the other)"""
    t = TERM[v]
    if t[0] == 'of' and TERM[t[2]][0] == 'op':
        o = TERM[t[2]]
        if o[1] in (0x000C, 0x000D, 0x000E):
            i = next(w for w in o[3:5] if TERM[w] != ('mova',)); u = TERM[i]
            if u[0] == 'of' and TERM[u[2]][1] == 0x300C and TERM[u[2]][3] == TERM[u[2]][4]: i = TERM[u[2]][3]
            return i
        if o[1] in (0x600C, 0x600D, 0x300C, 0x4000): return index(o[3])
    return v


def cases(x, base):
    """ways of a switch: the table at mova's address up to the first way behind it"""
    t = x.table; w = [x.e.rd(p, 2) for p in range(base - 4 - 24, base, 2)]; ld = [i for i, v in enumerate(w) if v & 0xF00F in (0x000C, 0x000D, 0x000E)]
    if not ld or not x.a < t < x.a + x.z: raise Bad('a computed jump without a table')
    n = 1 << (w[ld[-1]] & 3); out = []; end = x.a + x.z; us = any(v & 0xF00F == (0x600C if n == 1 else 0x600D) for v in w[ld[-1]:])
    while t + n <= end:
        v = x.e.rd(t, n); v = v if us or v < 1 << 8 * n - 1 else v - (1 << 8 * n); c = base + v
        if not x.a <= c < x.a + x.z or c & 1: break                                      # padding behind the last entry
        if c >= t: end = min(end, c)
        out.append(c); x.data.update(range(t & ~1, t + n, 2)); t += n
    return out


SWAP = {0x300C, 0x2009, 0x200A, 0x200B, 0x2008, 0x3000, 0x0007, 0x200E, 0x200F, 0x300D, 0x3005}     # both operands alike
SAVED = R[8:16] + FR[12:16] + ['FPSCR', 'mem']


def compare(x, y):
    """first with what all ways into a place have in common; where that is too little, every way for itself"""
    e0 = None
    for deep, paths in ((5, 0), (3, 3000), (1, 6000)):
        try: return walk(x, y, deep, paths)
        except Bad as e: e0 = e0 or e
    raise e0


def walk(x, y, deep, paths):
    MEMO.clear(); TERM.clear(); notes = set(); met = {}; times = collections.Counter(); seen = set(); steps = 0
    x.code.clear(); x.data.clear()
    first = {r: mk('entry', r) for r in ALL}; first['mem'] = mk('in', 'mem'); todo = [((x.a, y.a), carry(first, first, 5))]
    for s in (x, y): s.pairs = any(s.e.rd(p, 2) in (0xF3FD, 0xFBFD) or s.e.rd(p, 2) & 0xF0FF in (0x406A, 0x4066) for p in range(s.a, s.a + s.z - 1, 2))
    while todo:
        p, c = todo.pop()
        steps += 1
        if steps > (paths or 3000): raise Bad('too many ways through it')
        if not paths and met.get(p, c) != c: continue                          # a later join is in the list too
        k = len(ALL); sx = {r: back(v) for r, v in zip(ALL, c)}; sy = {r: back(v) for r, v in zip(ALL, c[k:])}
        sx['mem'] = sy['mem'] = mk('in', 'mem'); x.calls, y.calls = [], []; a, b = x.segment(p[0], sx), y.segment(p[1], sy); at = ' from %#x / %#x' % p
        if len(x.calls) != len(y.calls): raise Bad('%d and %d calls' % (len(x.calls), len(y.calls)) + at)
        for c, d in zip(x.calls, y.calls):
            if c[:2] != d[:2]: raise Bad('another call or other stores before it' + at)
            if c[2] != d[2]: notes.add('an argument register differs at a call (unused there?)')
        if a[0] != b[0]: raise Bad('other end: %s / %s' % (a[0], b[0]) + at)
        if sx['mem'] != sy['mem']: raise Bad('other stores' + at)
        if a[0] == 'loop': continue
        if a[0] == 'stop':
            if a[1] != b[1] or any(sx[r] != sy[r] for r in SAVED): raise Bad('another return or saved register' + at)
            if any(sx[r] != sy[r] for r in ('r0', 'r1', 'f0')): notes.add('r0 / r1 / fr0 differs at a return (no result?)')
            continue
        if a[0] == 'cond' and a[-1] != b[-1] or a[0] == 'table' and index(a[-1]) != index(b[-1]): raise Bad('another condition' + at)
        if a[0] == 'cond': ways = [(a[1], b[1]), (a[2], b[2])]
        else:
            c, d = cases(x, a[1]), cases(y, b[1])
            if abs(len(c) - len(d)) > 3 or not c: raise Bad('a switch of %d and of %d ways' % (len(c), len(d)))
            ways = list(zip(c, d))
        for q in ways:
            if paths:
                n = q, carry(sx, sy, deep)
                if n not in seen: seen.add(n); todo.append(n)
                continue
            n = carry(sx, sy, max(0, deep - times[q] // 4)); o = met.get(q)
            if o is not None: n = join(o, n)
            if n != o: met[q] = n; times[q] += 1; todo.append((q, n))
        if len(TERM) > 3000000: raise Bad('too many ways through it')
    if x.code & x.data: raise Bad('a load reads code at %#x' % min(x.code & x.data))
    return notes


def main():
    v = '-v' in sys.argv; new, old = [Elf(p) for p in sys.argv[1:] if p != '-v']
    res = collections.Counter(); bad = []; soft = []
    for l in open(blocks.PORT + '/src/mem/blocks.txt'):
        if l[0] == '#' or not l.strip(): continue
        n = l.split()[0]; p, q = new.fn.get(n, []), old.fn.get(n, [])
        if not p or len(p) != len(q): res['not in both'] += 1; continue
        for (a, z), (b, y) in zip(p, q):
            moved = z != y or any(new.rd(a + k, 2) != old.rd(b + k, 2) for k in range(0, z, 2))
            try: t = compare(Side(new, a, z), Side(old, b, y)); res['the same program' + ('' if moved else ' (bytes unchanged)')] += 1; soft += [(n, x) for x in t if moved]
            except Bad as e:
                res['DIFFERENT' if moved else 'not to be walked (bytes unchanged)'] += 1
                if moved: bad.append((n, str(e)))
    for k, c in sorted(res.items()): print('blkcheck: %6d %s' % (c, k))
    for k, c in collections.Counter(x for _, x in soft).items(): print('blkcheck: %6d of them: %s: %s' % (c, k, ' '.join(n for n, x in soft if x == k)[:200 if not v else None]))
    for n, e in bad[:None if v else 20]: print('blkcheck: %s: %s' % (n, e))
    sys.exit(bool(bad))


if __name__ == '__main__': main()
