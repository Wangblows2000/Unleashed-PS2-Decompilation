#!/usr/bin/env python3
"""Are the functions whose blocks were moved (tools/gccplugin/blkpack.cc) still the same program?

usage: blkcheck.py NEW.elf OLD.elf [LIST]        LIST: default src/mem/blocks.txt
Both ELFs from the same sources, OLD built with the list of blocks.py --open. Every function of src/mem/blocks.txt is walked in
both ELFs at once from its first instruction. Between two branches each side is run on symbols (registers, T, FPSCR, memory as the
chain of its stores): both must store the same values at the same places in the same order, call the same functions with the
same arguments, branch on the same condition to ways that match again, and return the same. A register may differ only while nothing
uses it (GCC's delay slot pass picks other instructions for the slots when the blocks lie in another order). For the new function alone:
every branch ends in the function, every pc-relative load reads data and not code, no delay slot holds a branch or a pc-relative load.
(A displacement out of range stops the assembler.)

       blkcheck.py --litpack NEW.elf OLD.elf    (make litcheck: the program before and after tools/litpack.py)
Symbols, sections, data and all bytes outside the functions must be equal.  All functions whose bytes differ: stretch by stretch (blockwise) where the code lies at the same places, else, or where that is too little, as
above. One kind of difference is accepted and counted: r0 / r1 at a return is the address of a function in OLD (the literal of a call that is a
near call or the callee itself now; a function returns no such thing by accident). Anything else ends with an error."""
import collections, gc, multiprocessing, os, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import blocks
RTS, RTE = 0x000B, 0x002B
R = ['r%d' % i for i in range(16)]; FR = ['f%d' % i for i in range(16)]
ALL = R + FR + ['T', 'S', 'MH', 'ML', 'PR', 'GBR', 'FPUL', 'FPSCR', 'XF', 'SYS', 'QM', 'SZ', 'KT', 'KF', 'TT', 'TF']       # SZ: the bit of FPSCR that makes fmov move pairs, as a constant; KT, KF: the last conditions found true and false; TT, TF: the last that T still held behind the branch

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
0100nnnn00101001 n>n | 0100nnnnmmmm1100 n m>n | 0100nnnnmmmm1101 n m>n | 0010nnnnmmmm0111 n m>T QM | 0000000000011001 >T QM | 0011nnnnmmmm0100 n m T QM>n T QM
0000nnnnmmmm0111 n m>ML | 0010nnnnmmmm1110 n m>ML | 0010nnnnmmmm1111 n m>ML | 0011nnnnmmmm1101 n m>MH ML | 0011nnnnmmmm0101 n m>MH ML | 0000nnnn00001010 MH>n | 0000nnnn00011010 ML>n
0000nnnn00101010 PR>n | 0000nnnn01011010 FPUL>n | 0000nnnn01101010 FPSCR>n | 0000nnnn00010010 GBR>n | 0100mmmm00001010 m>MH | 0100mmmm00011010 m>ML | 0100mmmm00101010 m>PR
0100mmmm01011010 m>FPUL | 0100mmmm01101010 m>FPSCR | 0100mmmm01100110 m ld>FPSCR m | 0000000000111000 SYS st> | 1111001111111101 >FPSCR | 0100mmmm00001110 m>SYS T S | 0000nnnn00000010 SYS S>n | 0100nnnn00011011 n ld st>T | 0100mmmm00011110 m>GBR | 0000000000101000 >MH ML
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
1111nnnn00011101 N>FPUL | 1111nnnn00001101 FPUL>N | 1111nnnn10111101 N>FPUL | 1111nnnn10101101 FPUL>N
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
        self.peer = None; self.size = {}; self.where = {}; self.few = {}; self.a_dead = {}
        for l in subprocess.run(['sh-elf-nm', '-S', path], capture_output=True, text=True).stdout.splitlines():
            p = l.split()
            if len(p) < 3: continue
            a = int(p[0], 16); self.at.setdefault(a, p[-1]); self.where[p[-1]] = a
            if len(p) == 4: self.size[a] = max(int(p[1], 16), self.size.get(a, 0))
        self.cal = {}; _, o, z = sec.get('.debug_cal', (0, 0, 0))       # blkpack.cc: what the compiler passes at each call, returns at each rts
        with open(path, 'rb') as f: f.seek(o); d = f.read(z)
        for i in range(0, len(d) - 7, 8): self.cal[int.from_bytes(d[i:i + 4], 'little')] = int.from_bytes(d[i + 4:i + 8], 'little')
        self.sorted = sorted(self.at); self.rel = {}                   # the link keeps its relocations: what each address constant names
        for l in subprocess.run(['sh-elf-readelf', '-rW', path], capture_output=True, text=True).stdout.splitlines():
            p = l.split()
            if len(p) >= 5 and p[2] == 'R_SH_DIR32' and p[4][0] not in '0123456789': self.rel[int(p[0], 16)] = ' '.join(p[4:])
    def rd(self, a, n):
        for b, d, _ in self.img:
            if b <= a <= b + len(d) - n: return int.from_bytes(d[a - b:a - b + n], 'little')
        raise Bad('read outside the program at %#x' % a)
    def bytes(self, a, n):
        for b, d, _ in self.img:
            if b <= a <= b + len(d) - n: return d[a - b:a - b + n]
        raise Bad('read outside the program at %#x' % a)
    def function(self, t):
        """the address of a function's first instruction?"""
        return t[0] == 'lit' and isinstance(t[1], tuple) and t[1][0] == 'sym' and t[1][2:] in ((), (0,)) and (t[1][1] in self.fn or self.at.get(self.where.get(t[1][1])) in self.fn)      # (or another name of its start)
    def const(self, a):
        s, v = self.rel.get(a, '.').split()[0], self.rd(a, 4)
        if s[0] != '.': return 'sym', s, signed(v - self.where.get(s, 0))
        n = self.name(v)                                                 # against a section: only the address says what is meant
        return ('sym', s, 'outside') if n == v and a in self.rel else n  # an array's address less a constant can lie outside every section
    def small(self, to):
        """(target behind callees that only pass the call on, the addresses of its instructions when they are few and have no branch or call)"""
        if self.peer: return self.peer.small(to)                          # (what callees are is read in one ELF for both sides: each callee is proven for itself)
        t = TERM[to]; a = self.where.get(t[1][1]) if t[0] == 'lit' and isinstance(t[1], tuple) and len(t[1]) == 2 and t[1][0] == 'sym' else None
        if a is None: return to, None
        for _ in range(6):
            if a not in self.few: self.few[a] = self.look(a)
            k, v = self.few[a]
            if k != 'on': break
            a = v
        return mk('lit', self.name(a)), v if k == 'leaf' else None
    def look(self, a):
        n = max([z for s, z in self.fn.get(self.at.get(a), []) if s == a], default=0) // 2; w = [self.rd(a + 2 * i, 2) for i in range(min(n, 21))]; out = []
        for i in range(len(w) - 1):
            if w[i] == RTS: return 'leaf', [p for p in out + [a + 2 * i + 2] if self.rd(p, 2) != 9]
            if w[i] >> 8 in (0x89, 0x8B, 0x8D, 0x8F) or w[i] >> 12 in (10, 11) or w[i] & 0xF0FF in (3, 0x23, 0x400B, 0x402B) or w[i] == RTE or len(out) > 5: break
            out.append(a + 2 * i)
        # only a call: load [pr saved, before or after it], jsr / jmp, nop, [pr back, rts, nop]
        c = [x for x in w if x != 9]; j = 0x4F22 in c[:2]
        if j: c.remove(0x4F22)
        if len(c) > 1 and c[0] >> 12 == 13 and c[1] == (0x400B if j else 0x402B) | c[0] & 0xF00 and (not j or c[2:4] == [0x4F26, RTS]):
            i = next(i for i, x in enumerate(w) if x >> 12 == 13); k = next(i for i, x in enumerate(w) if x == c[1])
            v = self.rd((a + 2 * i & ~3) + 4 + 4 * (w[i] & 255), 4)
            if w[k + 1] == 9 and v in self.at: return 'on', v
        return 'far', a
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
    def __init__(self, e, a, z):
        import bisect
        i = bisect.bisect_right(e.sorted, a); n = e.sorted[i] if i < len(e.sorted) else a + z
        self.e, self.a, self.z = e, a, z if n < a + z or n > a + z + 256 else n - a; self.code = set(); self.data = set(); self.table = 0; self.called = set(); self.calls = []; self.behind = []; self.sites = []; self.ret = 0; self.away = False
    def op(self, pc):
        if self.away: return self.e.rd(pc, 2)
        if not self.a <= pc < self.a + self.z: raise Bad('leaves the function at %#x' % pc)
        self.code.add(pc); return self.e.rd(pc, 2)
    def plain(self, st, pc, slot=False):
        """one instruction without a branch, on the symbolic state"""
        w = self.op(pc); h = w >> 12
        if slot and (w >> 8 in (0x89, 0x8B, 0x8D, 0x8F, 0xC3) or h in (0xA, 0xB) or w & 0xF0FF in (0x0003, 0x0023, 0x400B, 0x402B) or w in (RTS, RTE)): raise Bad('branch in the delay slot at %#x' % pc)
        if h in (9, 13) or w >> 8 == 0xC7:
            if slot: raise Bad('pc-relative load in the delay slot at %#x' % pc)
            if w >> 8 == 0xC7: self.table = (pc & ~3) + 4 + (w & 255) * 4; st['r0'] = mk('pool', self.table); return
            n = 2 if h == 9 else 4; a = pc + 4 + (w & 255) * 2 if n == 2 else (pc & ~3) + 4 + (w & 255) * 4
            if self.a <= a < self.a + self.z: self.data.update(range(a, a + n, 2))       # (tools/litpack.py puts a word into a neighbour's pool, and compares its value)
            v = self.e.rd(a, n); st[R[w >> 8 & 15]] = mk('lit', (v ^ 0x8000) - 0x8000 & 0xFFFFFFFF if n == 2 else self.e.const(a)); return
        if w == 9: return
        if h == 7: st[R[w >> 8 & 15]] = plus(st[R[w >> 8 & 15]], s8(w & 255)); return
        if w & 0xF0FF == 0x4010: v = st[R[w >> 8 & 15]] = plus(st[R[w >> 8 & 15]], -1); st['T'] = mk('of', 0, mk('op', 0x2008, 0, v, v)); return        # dt: less one, then tst of it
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
        k = R[w >> 4 & 15]; t = TERM[st[k]] if h in (6, 15) else ('',)
        if t[0] == 'pool' and TERM[st['SZ']] == ('lit', 0) and w & 0xF00F in (0x6002, 0x6006, 0xF008, 0xF009) and self.a <= t[1] < self.a + self.z - 3:       # a constant read through mova
            self.data.update((t[1], t[1] + 2)); v = mk('lit', self.e.const(t[1]))
            if w & 15 in (6, 9): st[k] = mk('pool', t[1] + 4)
            st[(R if h == 6 else FR)[w >> 8 & 15]] = v; return
        if w & 0xF00F == 0x300A and w >> 8 & 15 == w >> 4 & 15:       # subc of a register and itself: T alone, 0 or -1
            v = mk('op', 0x300A, 0, st['T']); st[R[w >> 8 & 15]] = mk('of', 0, v); return
        if w == 0xF3FD: st['SZ'] = mk('lit', 1 - TERM[st['SZ']][1]) if TERM[st['SZ']][0] == 'lit' else mk('op', w, 0, st['SZ'])
        if self.sz and w & 0xF0FF in (0x406A, 0x4066):                               # FPSCR written: as it was but for PR (GCC's change of precision), or anything
            t = TERM[st[R[w >> 8 & 15]]]; o = TERM[t[2]] if t[0] == 'of' else ('',); l = [TERM[k] for k in o[3:]]
            if not (w & 0xF0FF == 0x406A and o[0] == 'op' and o[1] in (0x200A, 0x200B) and ('lit', 0x80000) in l and any(k[0] == 'of' and TERM[k[2]][:2] == ('op', 0x006A) and TERM[k[2]][3] == st['FPSCR'] for k in l)): st['SZ'] = mk('op', 0x406A, 1, st['SZ'], st[R[w >> 8 & 15]])
        c = CONST.get(w & 0xF00F) if h == 6 or h == 3 and w >> 8 & 15 == w >> 4 & 15 else CONST.get(w & 0xF0FF) if h == 4 else None
        if c:                                                          # a constant built in two steps (blkpack.cc, two_step)
            t = TERM[st[R[w >> (4 if h == 6 else 8) & 15]]]
            if t[0] == 'lit' and isinstance(t[1], int): st[R[w >> 8 & 15]] = mk('lit', c(t[1]) & 0xFFFFFFFF); return
        d = decode(w)
        fm = h == 15 and 6 <= w & 15 <= 12; sz = TERM[st['SZ']]
        if d and h == 15 and (sz != ('lit', 0) if fm else self.load):       # a pair moved (FPSCR.SZ), or doubles where the function loads FPSCR (PR): both halves, and the step of @r+ / @-r with it
            m, op, rd, wr, imm = d; two = lambda l: [x for r in l for x in ((r, FR[FR.index(r) ^ 1]) if r in FR else (r,))]; fr = [r for r in wr if r in FR]
            odd = fm and any(FR.index(r) & 1 for r in rd + wr if r in FR)         # the other bank's pair: what is named here may stay as it is
            v = [st[r] if r not in ('ld', 'st') else st['mem'] for r in two(rd)] + [st['SZ']] * fm + [st['XF']] * odd; exact = fm and sz == ('lit', 1) and not odd
            o = [mk('op', op, w & 0x110, *v, *(st[r] for r in two(fr))) if odd else mk('op', op, w & 0x110, *v)]; o.append(o[0] if odd or exact else mk('op', op, w & 0x110 | 1, *v, *(st[FR[FR.index(r) ^ 1]] for r in fr)))       # single: the other half stays
            v = o[0]; half = [FR[FR.index(r) ^ 1] for r in fr]
            for i, r in enumerate(two(wr)): st[r] = mk('of', i, o[r in half])
            if odd: st['XF'] = mk('of', 'XF', v)
            if 'st' in rd: st['mem'] = mk('mem', v)
            return
        if d is None:                                                  # anything else: reads and writes the whole state
            v = mk('op', w, 0, *(st[r] for r in ALL), st['mem'])
            for r in FR + ['XF', 'T', 'FPUL', 'FPSCR'] if h == 15 else ALL: st[r] = mk('of', r, v)
            if h == 15 and w & 15 in (7, 10, 11) or h != 15: st['mem'] = mk('mem', v)
            if h == 15 and w & 15 in (9, 11): st[R[w >> (4 if w & 15 == 9 else 8) & 15]] = mk('adr', w & 15, st[R[w >> (4 if w & 15 == 9 else 8) & 15]], st['FPSCR'])
            return
        m, op, rd, wr, imm = d; v = [st[r] if r not in ('ld', 'st') else st['mem'] for r in rd]; a = st[R[w >> (8 if h == 2 else 4) & 15]]
        if op == 0x00C3 and TERM[v[1]][0] == 'pool': v[1] = mk('lit', 0)     # movca.l only claims the line here: r0 is whatever mova left
        if op in SWAP: v.sort()
        v = mk('op', op, imm, *v)
        for r in wr: st[r] = mk('of', wr.index(r), v)
        if op in STEP and (h == 2 or w >> 8 & 15 != w >> 4 & 15): st[R[w >> (8 if h == 2 else 4) & 15]] = plus(a, STEP[op])
        if 'st' in rd: st['mem'] = mk('mem', v)
    def segment(self, pc, st):
        """from pc to the next decision -> ('cond', way when T, way when not T) | ('stop', what) | ('table', base) | ('loop',)"""
        seen = set()
        while True:
            w = self.op(pc); h = w >> 8
            if h in (0x89, 0x8B, 0x8D, 0x8F):
                t = pc + 4 + s8(w & 255) * 2; n = pc + 2; c = st['T']
                if h >= 0x8D: self.plain(st, pc + 2, True); n = pc + 4
                if h in (0x8B, 0x8F): t, n = n, t
                yes = c in (st['KT'], st['TT']) or TERM[c][0] == 'lit' and TERM[c][1]
                if TERM[c][0] != 'lit' and not yes and c not in (st['KF'], st['TF']): return ('cond', t, n, c)
                pc = t if yes else n                                              # known from a branch before
                if pc in seen: return ('loop',)
                seen.add(pc); continue
            if w >> 12 == 0xA:
                t = pc + 4 + s12(w & 4095) * 2
                if t in self.e.at and not self.a <= t < self.a + self.z: return self.tail(st, pc, mk('lit', self.e.name(t)))    # jmp @Rn to a near function (tools/litpack.py)
                self.plain(st, pc + 2, True); pc = t
                if pc in seen: return ('loop',)
                seen.add(pc); continue
            if w >> 12 == 0xB or w & 0xF0FF in (0x400B, 0x0003):
                to = mk('lit', self.e.name(pc + 4 + s12(w & 4095) * 2)) if w >> 12 == 0xB else self.target(w & 255, st[R[w >> 8 & 15]]); self.plain(st, pc + 2, True); to, small = self.e.small(to)
                if small is not None: self.inside(st, small); pc += 4; continue
                self.sites.append(pc); self.call(st, to); pc += 4; self.behind.append(pc); k = TERM[to]
                if k[0] == 'jsr': k = TERM[k[2]]
                if k[0] == 'lit' and k[1][0] == 'sym': self.called.add(k)
                if k in NORETURN: return ('stop', 'a call that does not come back')
                continue
            if w in (RTS, RTE): self.ret = pc; self.plain(st, pc + 2, True); return ('stop', 'rts' if w == RTS else 'rte')
            if w & 0xF0FF == 0x402B: return self.tail(st, pc, self.target(0, st[R[w >> 8 & 15]]))
            if w & 0xF0FF == 0x0023:
                b = st[R[w >> 8 & 15]]; self.plain(st, pc + 2, True); t = TERM[b]
                if t[0] != 'lit' or not isinstance(t[1], int): return ('table', pc + 4, b)
                pc = pc + 4 + t[1] & 0xFFFFFFFF                          # a far bra
                if pc in seen: return ('loop',)
                seen.add(pc); continue
            t = self.far(pc, w)
            if t:
                pc = t
                if pc in seen: return ('loop',)
                seen.add(pc); continue
            self.plain(st, pc); pc += 2
    def tail(self, st, pc, to):
        self.plain(st, pc + 2, True); to, small = self.e.small(to)
        self.ret = pc
        if small is not None: self.inside(st, small); return ('stop', 'rts')
        self.sites.append(pc); self.calls.append((to, st['mem'], tuple(st[r] for r in ARGS), st['SYS'])); return ('stop', to)
    def inside(self, st, pcs):
        """a callee of a few instructions, on the caller's state: the same whether it is called or stands in the caller"""
        self.away = True; e = self.e; self.e = e.peer or e
        try:
            for p in pcs: self.plain(st, p)
        finally: self.away = False; self.e = e
    def target(self, kind, v):
        """what a call through a register calls: the function itself when the register holds the address of one, so that it equals a bsr"""
        t = TERM[v]
        if t[0] == 'lit' and not isinstance(t[1], tuple): raise Bad('a call to a number')
        if t[0] == 'lit' and t[1][0] == 'sym':
            a = t[1][1]; k = t[1][2] if len(t[1]) > 2 else 0
            if a in self.e.where and k == 0 and self.e.where[a] in self.e.at: return mk('lit', self.e.name(self.e.where[a]))
        return mk('jsr', kind, v) if kind else v
    def far(self, pc, w):
        """GCC's far jump without a free register: push Rm, Rm = distance, braf Rm, pop Rm in the slot. Nothing changes but the memory below the stack"""
        m = w >> 4 & 15
        if w & 0xFF0F != 0x2F06 or pc + 8 > self.a + self.z: return 0
        l, b, p = (self.e.rd(pc + i, 2) for i in (2, 4, 6))
        if l >> 8 not in (0x90 | m, 0xD0 | m) or b != 0x0023 | m << 8 or p != 0x60F6 | m << 8: return 0
        st = dict.fromkeys(ALL, mk('lit', 0)); self.plain(st, pc + 2); v = TERM[st[R[m]]][1]; self.code.update((pc, pc + 4, pc + 6))
        return pc + 8 + v & 0xFFFFFFFF if isinstance(v, int) else 0
    def call(self, st, to):
        """arguments that differ are noted; what a call may change is new and the same on both sides"""
        self.calls.append((to, st['mem'], tuple(st[r] for r in ARGS), st['SYS']))
        v = mk('call', len(self.calls), to, st['mem'], st['r15'])
        for r in ['r0', 'r1', 'f0', 'f1', 'T', 'MH', 'ML', 'PR', 'FPUL', 'XF', 'mem']: st[r] = mk('of', r, v)
        for r in R[2:8] + FR[2:12]: st[r] = mk('of', r, v, st[r])          # GCC keeps values there over a call that it knows leaves them alone


DIV = (('___sdivsi3_i4i',), ('___udivsi3_i4i',))       # libgcc's division, no call for GCC (nothing in .debug_cal): works in r0, r1, r4, r5, T, MACH / MACL and on the stack alone
GIVEN = ['_arch_abort', '_abort', '_exit', '__exit', '_arch_exit']      # declared so by KallistiOS and newlib
MEMO = {}; TERM = []; NORETURN = {('lit', ('sym', n, *k)) for n in GIVEN for k in ((), (0,))}; START = set(NORETURN)
def mk(*t):      # equal terms have equal numbers
    if t not in MEMO: MEMO[t] = len(TERM); TERM.append(t)
    return MEMO[t]


CONST = {0x300C: lambda v: v * 2, 0x4008: lambda v: v << 2, 0x4018: lambda v: v << 8, 0x4028: lambda v: v << 16, 0x600C: lambda v: v & 255, 0x600D: lambda v: v & 65535}
STEP = {0x2004: -1, 0x2005: -2, 0x2006: -4, 0x6004: 1, 0x6005: 2, 0x6006: 4}


def signed(k): return (k + (1 << 31) & 0xFFFFFFFF) - (1 << 31)


def plus(v, k):
    """a register and a constant: two steps are one, a step back and forth is none"""
    t = TERM[v]
    if t[0] == 'lit' and isinstance(t[1], int): return mk('lit', t[1] + k & 0xFFFFFFFF)
    if t[0] == 'of' and TERM[t[2]][:2] == ('op', 0x7000): k = signed(k + TERM[t[2]][2]); v = TERM[t[2]][3]
    return mk('of', 0, mk('op', 0x7000, k, v)) if k else v


def chain(m):
    """the memory after the last stores, the newest first"""
    l = [m]
    while len(l) < 6 and TERM[l[-1]][0] == 'mem': l.append(next(w for w in TERM[TERM[l[-1]][1]][3:] if TERM[w][0] == 'mem' or TERM[w][:2] in (('in', 'mem'), ('of', 'mem'))))
    return l


def carry(sx, sy, deep, tested=None, was=0):
    """both register states as they enter the next stretch: constants, and what was computed or loaded from today's memory up to `deep`
    steps back, stay known (the slot pass leaves out a load whose value is still in a register); every other value is a name, one for both sides.
    A value only one side holds (computed in a slot before the branch, by the other side after it) is followed further, down to what both hold.
    tested, was: the condition of the branch just taken, known from here on"""
    names, done = {}, {}; both = set(sx[r] for r in ALL[:-4]) & set(sy[r] for r in ALL[:-4])
    p, q = [chain(s['mem']) for s in (sx, sy)]
    old = next((m for m in p if m in q), None)
    if old is None or p.index(old) + q.index(old) > 4: raise Bad('other stores')
    late = set(p[:p.index(old)] + q[:q.index(old)])                     # stores one side has done before the branch, the other does behind it
    def mem(m):
        if m == old: return 'M'
        o = TERM[TERM[m][1]]; return ('s', 0, o[1], o[2], *(mem(w) if w == old or w in late else go(w)[1] for w in o[3:]))
    def go(v):                            # -> (steps, form); the form depends on v alone, so equal values stay equal wherever they stand
        if v in done: return done[v]
        t = TERM[v]; r = None
        if t[0] in ('lit', 'pool'): r = 0, ('=', t)
        elif t[0] == 'of' and TERM[t[2]][0] == 'op' and len(TERM[t[2]]) < 12:
            o = TERM[t[2]]; args, d = [], 0
            for w in o[3:]:
                if w == old or w in late: args.append(mem(w)); continue
                if TERM[w][0] == 'mem' or TERM[w] == ('in', 'mem'): d = 99; break
                n, f = go(w); d = max(d, n); args.append(f)
            if d < (deep if v in both else deep + 8): r = d + 1, ('f', t[1], o[1], o[2], *args)
        done[v] = r or (0, ('n', names.setdefault(v, len(names)))); return done[v]
    if tested is not None:
        for s in (sx, sy): s['KT' if was else 'KF'] = tested
        if sx['T'] == sy['T'] == tested: sx['TT' if was else 'TF'] = sy['TT' if was else 'TF'] = tested
    return tuple(go(s[r])[1] if r != 'mem' else mem(s[r]) for s in (sx, sy) for r in ALL + ['mem'])


def shape(m):
    """which stores are still to come on the other side: ways that differ in it are not joined"""
    return m if m == 'M' else (m[2], m[3], *(shape(w) for w in m[4:] if w[0] in 'Ms'))


def split(u):
    if u[0] == '=' and u[1][0] == 'lit' and isinstance(u[1][1], int): return ('=', ('lit', 0)), signed(u[1][1])
    return (u[4], u[3]) if u[0] == 'f' and u[2] == 0x7000 else (u, 0)


def join(a, b):
    """what two ways into the same place have in common: equal constants and terms, and which values are equal to each other"""
    names = {}; roots = set(zip(a, b)); lit = lambda w: w[1][1] if w[0] == '=' and w[1][0] == 'lit' and isinstance(w[1][1], int) else None
    num = ({}, {})                                                     # a form on one way -> the numbers that stand in its places on the other
    for u, v in roots:
        if lit(v) is not None: num[0].setdefault(u, set()).add(lit(v))
        if lit(u) is not None: num[1].setdefault(v, set()).add(lit(u))
    def folded(v, side):
        """{number: what both have in common} for a value that is computed on one way and was a constant, folded, on the other"""
        d = {k: go(*((v, ('=', ('lit', k))) if side == 0 else (('=', ('lit', k)), v))) for k in num[side].get(v, ())}
        if lit(v) is not None: d.setdefault(lit(v), v)
        if v[0] == 'f' and len(v) in (5, 6) and v[4:] in ((v[4],), (v[4], v[4])) and (v[2] in CONST or v[2] == 0x7000) and (len(v) == 6) == (v[2] == 0x300C):
            for k, f in folded(v[4], side).items(): d.setdefault((k + v[3] if v[2] == 0x7000 else CONST[v[2]](k)) & 0xFFFFFFFF, v[:4] + (f,) * (len(v) - 4))
        return d
    def go(u, v):
        if u == v and (u[0] in '=s' or u == 'M'): return u
        if u[0] == 'f' == v[0] and u[:4] == v[:4] and len(u) == len(v):
            i, j = [((u[4], v[k]) in roots) + ((u[5], v[9 - k]) in roots) for k in (4, 5)] if u[2] in SWAP else (0, 0)
            if i < j or u[2] in SWAP and i == j and u[4] != v[4] and u[5] != v[5] and (u[4] == v[5] or u[5] == v[4] or u[4][:3] != v[4][:3]): v = v[:4] + (v[5], v[4])
            if all(w == z or w[0] not in 'Ms' and z[0] not in 'Ms' for w, z in zip(u[4:], v[4:])): return u[:4] + tuple(go(w, z) for w, z in zip(u[4:], v[4:]))
        for w, k, side in ((u, lit(v), 0), (v, lit(u), 1)):
            if k is not None and w[0] == 'f' and len(w) in (5, 6) and w[4][0] not in 'Ms':
                for q, f in folded(w[4], side).items():
                    if w[4:] in ((w[4],), (w[4], w[4])) and (w[2] in CONST or w[2] == 0x7000) and (len(w) == 6) == (w[2] == 0x300C) and (q + w[3] if w[2] == 0x7000 else CONST[w[2]](q)) & 0xFFFFFFFF == k: return w[:4] + (f,) * (len(w) - 4)
        (u, i), (v, j) = split(u), split(v)                            # what differs by a constant in both still does
        n = 'n', names.setdefault((u, v, signed(i - j)), len(names)); return ('f', 0, 0x7000, i, n) if i else n
    def mem(u, v):
        if u == 'M' == v: return u
        if u[0] != 's' or u[:4] != v[:4] or len(u) != len(v): raise Bad('other stores')
        return u[:4] + tuple(mem(w, z) if 'M' in (w, z) or 's' in (w[0], z[0]) else go(w, z) for w, z in zip(u[4:], v[4:]))
    return tuple((mem if u[0] in 'Ms' or v[0] in 'Ms' else go)(u, v) for u, v in zip(a, b))


def back(c):
    if c == 'M': return mk('in', 'mem')
    if c[0] == '=': return mk(*c[1])
    if c[0] == 'n': return mk('in', c[1])
    v = [back(x) for x in c[4:]]
    if c[2] in SWAP: v.sort()
    if c[0] == 's': return mk('mem', mk('op', c[2], c[3], *v))
    return mk('of', c[1], mk('op', c[2], c[3], *v))


def index(v):
    """what a switch's table is indexed with (its entries may be bytes in one ELF and words in the other)"""
    t = TERM[v]
    if t[0] == 'of' and TERM[t[2]][0] == 'op':
        o = TERM[t[2]]
        if o[1] in (0x000C, 0x000D, 0x000E):
            i = next(w for w in o[3:5] if TERM[w][0] != 'pool'); u = TERM[i]
            if u[0] == 'of' and TERM[u[2]][1] == 0x300C and TERM[u[2]][3] == TERM[u[2]][4]: i = TERM[u[2]][3]
            return i
        if o[1] in (0x600C, 0x600D, 0x300C, 0x4000): return index(o[3])
    return v


def limit(x, base, load):
    """number of ways, from the test in front of the table: mov #k,Rm / .. / cmp/hi Rm,Rn / bt, or bf over a bra and its slot / [add Rn,Rn for a table
    of words] / mova / mov.b @(r0,Rn), with nothing but plain code between; 0: not that form"""
    n = load >> 4 & 15; w = [x.e.rd(p, 2) for p in range(max(x.a, base - 48), base - 4, 2)]; i = len(w) - 1; twice = load & 3 == 1; over = False
    while i >= 0:
        v = w[i]
        if v & 0xF00F == 0x3006 and v >> 8 & 15 == n and i + 1 < len(w) and (w[i + 1] >> 8 in (0x89, 0x8D) or over):
            for u in reversed(w[:i]):
                if u >> 8 == 0xE0 | v >> 4 & 15: return (u & 255) + 1 if u & 255 < 128 else 0
                d = decode(u)
                if d is None or R[v >> 4 & 15] in d[3]: return 0             # (a branch, a call, a constant: decode knows none of them)
            return 0
        over = False
        if i > 2 and w[i - 1] >> 12 == 0xA and w[i - 2] == 0x8B01: i -= 3; over = True; continue       # w[i]: the slot of the bra that leaves for the other values
        i -= 1
        if v >> 12 in (9, 13) and v >> 8 & 15 != n or v == 9 or v >> 8 in (0x89, 0x8D, 0xC7): continue
        if twice and v == 0x300C | n << 8 | n << 4: twice = False; continue
        d = decode(v)                                                        # behind the test Rn may only become the table's entry
        if d is None or R[n] in d[3] and v & 0xF00F not in (0x000C, 0x000D, 0x600C, 0x600D): return 0
    return 0


def cases(x, base):
    """ways of a switch: the table at mova's address up to the first way behind it"""
    t = x.table; w = [x.e.rd(p, 2) for p in range(base - 4 - 24, base, 2)]; ld = [i for i, v in enumerate(w) if v & 0xF00F in (0x000C, 0x000D, 0x000E)]
    if not ld or not x.a < t < x.a + x.z: raise Bad('a computed jump without a table')
    n = 1 << (w[ld[-1]] & 3); out = []; end = x.a + x.z; us = any(v & 0xF00F == (0x600C if n == 1 else 0x600D) for v in w[ld[-1]:])
    k = limit(x, base, w[ld[-1]])
    if k: end = min(end, t + n * k)
    while t + n <= end:
        v = x.e.rd(t, n); v = v if us or v < 1 << 8 * n - 1 else v - (1 << 8 * n); c = base + v
        if not x.a <= c < x.a + x.z or c & 1 or base <= c < x.table or x.table <= c < t + n: break         # padding behind the last entry (a way inside the table is none)
        if c >= t: end = min(end, c)
        out.append(c); x.data.update(range(t & ~1, t + n, 2)); t += n
    return out


SWAP = {0x300C, 0x2009, 0x200A, 0x200B, 0x2008, 0x3000, 0x0007, 0x200E, 0x200F, 0x300D, 0x3005}     # both operands alike
SAVED = R[8:16] + FR[12:16] + ['FPSCR', 'SYS', 'GBR', 'SZ', 'mem']


def blockwise(x, y, fast=False):
    """the same code at the same places but for a few instructions: every stretch between two branches, from a state nothing is known of, must do
    the same and leave the same in all registers"""
    if x.z != y.z: raise Bad('another size')
    todo, seen = [0], set()
    for s in (x, y):
        w = [s.e.rd(p, 2) for p in range(s.a, s.a + s.z - 1, 2)]; s.sz = s.load = 0xF3FD in w or 0xFBFD in w or any(k & 0xF0FF in (0x406A, 0x4066) for k in w)
    while todo:
        p = todo.pop()
        if p in seen: continue
        seen.add(p); q = quick(x, y, p) if fast else None
        if q is not None:
            if any(not 0 <= i < x.z for i in q): raise Bad('leaves the function')
            todo += q; continue
        MEMO.clear(); TERM.clear(); end = []; st = []
        for s in (x, y):
            f = {r: mk('entry', r) for r in ALL}; f['mem'] = mk('in', 'mem'); s.calls, s.behind, s.table = [], [], 0; st.append(f)
            if not s.sz: f['SZ'] = mk('lit', 0)
            try: t = s.segment(s.a + p, f)
            except Bad as e:                                                 # runs out of the function behind a call that does not come back
                if not ran_out(e) or not s.calls: raise
                t = 'out', int(str(e).rsplit(' ', 1)[1], 16) - s.a
            if s.table and t[0] != 'table': raise Bad('constants read through mova')
            end.append(t)
        (a, b), (u, v) = end, st
        if x.calls != y.calls: raise Bad('another call from %#x' % (x.a + p))
        if a[0] != b[0] or u != v: raise Bad('other registers or stores from %#x' % (x.a + p))
        if a[0] == 'cond':
            if a[3] != b[3]: raise Bad('another condition')
            c, d = a[1:3], b[1:3]
        elif a[0] == 'table': c, d = cases(x, a[1]), cases(y, b[1])
        elif a[1:] != b[1:]: raise Bad('another end')
        else: continue
        c, d = [i - x.a for i in c], [i - y.a for i in d]
        if c != d: raise Bad('other ways')
        todo += c


def quick(x, y, p):
    """a stretch at the same place in both that differs in nothing but where equal constants are read: its ways, () at an end, None: not that simple"""
    e, f, d, end = x.e, y.e, y.a - x.a, x.a + x.z; pc = x.a + p; n = 0
    def same(pc):                                                        # one plain instruction
        v = e.rd(pc, 2); h = v >> 12
        if h == 13 or h == 9:
            w = f.rd(pc + d, 2)
            if v >> 8 != w >> 8: return False
            k = 4 if h == 13 else 2; a = (pc & -k if k == 4 else pc) + 4 + (v & 255) * k; b = (pc + d & -k if k == 4 else pc + d) + 4 + (w & 255) * k
            return e.rd(a, k) == f.rd(b, k) and not (x.a <= a < end and a in x.code)
        return v == f.rd(pc + d, 2) and v >> 8 != 0xC7
    while x.a <= pc < end and n < 4000:
        v = e.rd(pc, 2); h = v >> 8; n += 1
        if h in (0x89, 0x8B, 0x8D, 0x8F) or h >> 4 in (0xA, 0xB) or v & 0xF0FF in (0x400B, 0x402B) or v in (RTS, RTE):
            if v != f.rd(pc + d, 2): return None
            slot = h not in (0x89, 0x8B)
            if slot and (e.rd(pc + 2, 2) >> 12 in (9, 13) or not same(pc + 2)): return None
            x.code.add(pc)
            if h in (0x89, 0x8B, 0x8D, 0x8F): return pc + 4 + s8(v & 255) * 2 - x.a, pc + (4 if slot else 2) - x.a
            if h >> 4 == 0xA:
                pc += 4 + s12(v & 4095) * 2
                if not x.a <= pc < end: return () if not d else None      # to another function: the same one, as nothing has moved
                continue
            if h >> 4 == 0xB or v & 0xF0FF == 0x400B:
                if d and h >> 4 == 0xB: return None
                pc += 4; continue
            return ()
        if v & 0xF0FF in (0x0003, 0x0023) or not same(pc): return None
        x.code.add(pc); pc += 2
    return None


def ran_out(e): return 'leaves the function' in str(e) or 'literal outside' in str(e)


def compare(x, y):
    """first with what all ways into a place have in common; where that is too little, every way for itself"""
    e0 = None
    for deep, paths in ((5, 0), (3, 3000), (1, 6000)):
        try: return walk(x, y, deep, paths)
        except Bad as e: e0 = e0 or e
        while deep == 5 and learn(y):
            try: return walk(x, y, deep, paths)
            except Bad as e: e0 = e
    raise e0


ARGS = R[4:8] + FR[4:12] + ['r15', 'FPSCR', 'r2', 'r3']; READS = {}
BIT = {r: 1 << i + k for k, l in ((0, R), (16, FR[:12])) for i, r in enumerate(l)}      # .debug_cal; r2: where a structure goes, r3: a nested function's frame
def told(x, y, p, q):
    """the registers the compiler itself holds for in use at this call / return, None: not written down in both ELFs"""
    m, n = x.e.cal.get(p), y.e.cal.get(q)
    if m is None or n is None: return None
    if m != n: raise Bad('other registers at a call or return, %#x / %#x' % (p, q))
    return m



def reads(e, a, z, r, level=0):
    """does the function at a read register r before it writes it? 0 no, 1 yes, 2 not known"""
    if r not in R[4:8] + FR[4:12]: return 1
    if (e, a, r) in READS: return READS[e, a, r]
    READS[e, a, r] = 2; two = {r, FR[FR.index(r) ^ 1]} if r in FR else {r}; s = Side(e, a, z); todo, seen, res = [a], set(), 0
    w = {e.rd(p, 2) for p in range(a, a + z - 1, 2)}; load = any(k & 0xF0FF in (0x406A, 0x4066) for k in w); whole = r in R or not (0xFBFD in w or FR.index(r) & 1 and (0xF3FD in w or load))       # an fmov to an odd register may mean the other bank's pair
    def step(pc):                                                        # 1 read, 2 not known, 3 written, 0 neither
        w = s.op(pc)
        if w >> 12 in (9, 13, 14): return 3 if R[w >> 8 & 15] == r else 0
        if w >> 8 == 0xC7 or w == 9: return 0
        d = decode(w)
        if d is None: return 2 if r in FR or w >> 12 != 15 else 0
        return 1 if r in d[2] else 2 if two & set(d[2]) else 3 if r in d[3] and whole else 0
    try:
        while todo and res != 1:
            pc = todo.pop()
            while pc not in seen:
                seen.add(pc); w = s.op(pc); h = w >> 8; slot = h in (0x8D, 0x8F) or h >> 4 in (0xA, 0xB) or w & 0xF0FF in (0x400B, 0x402B, 0x0003, 0x0023) or w in (RTS, RTE)
                k = step(pc + 2) if slot else 0
                if w & 0xF0FF in (0x400B, 0x402B, 0x0003, 0x0023) and R[w >> 8 & 15] == r: k = 1
                if not slot and h not in (0x89, 0x8B): k = step(pc)
                if k == 3: break
                if k: res = 1 if k == 1 else res or 2; break
                if h in (0x89, 0x8B, 0x8D, 0x8F): todo.append(pc + 4 + s8(w & 255) * 2); pc += 4 if slot else 2; continue
                if h >> 4 == 0xA: pc += 4 + s12(w & 4095) * 2; continue
                if w in (RTS, RTE): break
                if slot: res = res or 2; break                           # a call or a computed jump: what comes there may read it
                pc += 2
    except Bad: res = res or 2
    READS[e, a, r] = res; return res


def learn(y):
    """calls that do not come back: in the old function constants lie right behind them, or the called function has no way back"""
    z = Side(y.e, y.a, y.z); k = len(NORETURN); target = lambda c: TERM[TERM[c][2]] if TERM[c][0] == 'jsr' else TERM[c]
    try: walk(z, Side(y.e, y.a, y.z), 5, 0)
    except Bad: pass
    todo = y.called | z.called
    for c, pc in zip(z.calls, z.behind):
        t = target(c[0])
        if t[0] == 'lit' and (pc in z.data or pc == z.a + z.z): NORETURN.add(t); break
    for t in todo:
        f = y.e.fn.get(t[1][1], []) if t[0] == 'lit' and t[1][0] == 'sym' and t[1][2:] in ((), (0,)) else []
        if t in NORETURN or len(f) != 1: continue
        q = y.e.a_dead.get(t)
        if q is None: q = y.e.a_dead[t] = no_way_back(Side(y.e, *f[0]))
        if q: NORETURN.add(t)
    return len(NORETURN) > k


def no_way_back(z, level=0):
    todo, seen = [z.a], set(); z.sz = z.load = False
    while todo:
        pc = todo.pop()
        if pc in seen: continue
        seen.add(pc); MEMO.clear(); TERM.clear(); z.calls = []; z.behind = []
        try: r = z.segment(pc, dict({r: mk('entry', r) for r in ALL + ['mem']}, SZ=mk('lit', 0)))
        except Bad as e:                                                 # ran into its constants: behind a call that has no way back either?
            if not ran_out(e) or not z.calls or level > 3: return False
            t = TERM[z.calls[-1][0]]; t = TERM[t[2]] if t[0] == 'jsr' else t
            if t in NORETURN: continue
            f = z.e.fn.get(t[1][1], []) if t[0] == 'lit' and t[1][0] == 'sym' else []
            if len(f) != 1 or not no_way_back(Side(z.e, *f[0]), level + 1): return False
            continue
        if r[0] == 'cond': todo += r[1:3]
        elif r[0] != 'loop' and r[1] != 'rte' and not str(r[1]).startswith('a call'): return False      # rte: on to another thread
    return True


def walk(x, y, deep, paths):
    MEMO.clear(); TERM.clear(); notes = set(); met = {}; times = collections.Counter(); seen = set(); steps = 0
    x.code.clear(); x.data.clear()
    first = {r: mk('entry', r) for r in ALL}; first['mem'] = mk('in', 'mem'); first['SZ'] = mk('lit', 0); todo = [((x.a, y.a), carry(first, first, 5))]
    for s in (x, y):
        w = [s.e.rd(p, 2) for p in range(s.a, s.a + s.z - 1, 2)]; s.sz = 0xF3FD in w or 0xFBFD in w; s.load = any(k & 0xF0FF in (0x406A, 0x4066) for k in w)     # pairs moved; doubles
    while todo:
        p, c = todo.pop()
        steps += 1
        if steps > (paths or 3000): raise Bad('too many ways through it')
        if not paths and met.get(p, c) != c: continue                          # a later join is in the list too
        k = len(ALL) + 1; sx, sy = ({r: back(v) for r, v in zip(ALL + ['mem'], c[i:i + k])} for i in (0, k)); x.calls, y.calls, x.behind, y.behind, x.sites, y.sites = [], [], [], [], [], []; a = x.segment(p[0], sx); b = y.segment(p[1], sy); at = ' from %#x / %#x' % p[:2]
        if len(x.calls) != len(y.calls): raise Bad('%d and %d calls' % (len(x.calls), len(y.calls)) + at)
        for c, d, p1, q1 in zip(x.calls, y.calls, x.sites, y.sites):
            use = told(x, y, p1, q1)
            if c[3] != d[3]: raise Bad('another SR at a call' + at)
            if c[:2] != d[:2]: raise Bad('another call or other stores before it' + at)
            for r, u, v in zip(ARGS, c[2], d[2]):
                if u == v or (r in ('r2', 'r3') if use is None else r in BIT and r != 'r15' and not use & BIT[r]): continue
                if use is not None: raise Bad('another argument %s' % r + at)
                t = TERM[c[0]]; t = TERM[t[2]] if t[0] == 'jsr' else t; f = y.e.fn.get(t[1][1], []) if t[0] == 'lit' and t[1][0] == 'sym' and t[1][2:] in ((), (0,)) else []
                k = 0 if t[0] == 'lit' and t[1][1:2] in DIV and r not in ('r4', 'r5') else reads(y.e, *f[0], r) if len(f) == 1 else 2
                if k == 1: raise Bad('another argument %s for %s' % (r, t[1][1] if t[0] == 'lit' and t[1][0] == 'sym' else '?') + at)
                if k: notes.add('argument %s for %s %s' % (r, t[1][1] if t[0] == 'lit' and t[1][0] == 'sym' else '?', ARGD))
        if sx['SYS'] != sy['SYS']: raise Bad('another SR' + at)
        if a[0] != b[0]: raise Bad('other end: %s / %s' % (a[0], b[0]) + at)
        if a[0] in ('loop', 'stop') and sx['mem'] != sy['mem']: raise Bad('other stores' + at)
        if a[0] == 'loop': continue
        if a[0] == 'stop':
            if a[1] == b[1] and isinstance(a[1], str) and a[1][0] == 'a': continue
            if a[1] != b[1] or any(sx[r] != sy[r] for r in SAVED): raise Bad('another return or saved register' + at)
            use = told(x, y, x.ret, y.ret) if a[1] == 'rts' else None
            if use is not None and use >> 31:
                if any(use & BIT[r] and sx[r] != sy[r] for r in R[:4] + FR[:4]): raise Bad('another result' + at)
                continue
            for r in ('r0', 'r1', 'f0'):
                if sx[r] != sy[r]: notes.add(r + (' ' + CALLEE if y.e.function(TERM[sy[r]]) else '') + ' ' + NOTE)
            continue
        if a[0] == 'cond' and a[-1] != b[-1] or a[0] == 'table' and index(a[-1]) != index(b[-1]): raise Bad('another condition' + at)
        if a[0] == 'cond': ways = [(a[1], b[1]), (a[2], b[2])]
        else:
            c, d = cases(x, a[1]), cases(y, b[1])
            if abs(len(c) - len(d)) > 3 or not c: raise Bad('a switch of %d and of %d ways' % (len(c), len(d)))
            ways = list(zip(c, d))
        for i, q in enumerate(ways):
            known = (a[-1], 1 - i) if a[0] == 'cond' else ()
            if paths:
                n = q, carry(sx, sy, deep, *known)
                if n not in seen: seen.add(n); todo.append(n)
                continue
            n = carry(sx, sy, max(0, deep - times[q] // 4), *known); q = *q, shape(n[len(ALL)]), shape(n[-1]); o = met.get(q)
            if o is not None: n = join(o, n)
            if n != o: met[q] = n; times[q] += 1; todo.append((q, n))
        if len(TERM) > 3000000: raise Bad('too many ways through it')
    if any(t[0] == 'lit' and t[1][-1:] == ('outside',) for t in TERM if t[0] == 'lit' and isinstance(t[1], tuple)): notes.add('an address outside its section, only the section compared')
    if x.code & x.data: raise Bad('a load reads code at %#x' % min(x.code & x.data))
    return notes


def one(t):
    n, a, z, b, y = t; new, old = ELFS; moved = z != y or any(new.rd(a + k, 2) != old.rd(b + k, 2) for k in range(0, z, 2))
    err = ''
    if LIT:
        try: blockwise(Side(new, a, z), Side(old, b, y), True); return n, moved, (), '', ()
        except Bad: pass
        try: blockwise(Side(new, a, z), Side(old, b, y)); return n, moved, (), '', ()
        except Bad as e: err = 'by stretches: %s; as a whole: ' % e
    try: return n, moved, compare(Side(new, a, z), Side(old, b, y)), '', NORETURN
    except Bad as e: return n, moved, (), err + str(e), ()


CALLEE = 'called address'
ARGD = 'differs at a call that may read it'
NOTE = 'differs at a return (no result?)'
LIT = False
def rest(new, old):
    """what no function's bytes cover (data, tables, symbols) must be equal; an unchanged function must read equal words where it reads a neighbour's pool -> errors"""
    e = [('symbol ' + n, 'elsewhere') for n in sorted(new.where.keys() | old.where.keys()) if new.where.get(n) != old.where.get(n)][:20]
    if [(a, len(d), s) for a, d, s in new.img] != [(a, len(d), s) for a, d, s in old.img]: return e + [('sections', 'other addresses or sizes')]
    own = sorted((a, a + z, n) for n, p in new.fn.items() for a, z in p)
    for (a, d, s), (_, f, _) in zip(new.img, old.img):
        if d == f: continue
        at = a
        for b, c, _ in own + [(a + len(d), 0, '')]:
            if b > at and at < a + len(d):
                b = min(b, a + len(d)); u, v = d[at - a:b - a], f[at - a:b - a]
                if u != v: k = next(i for i in range(len(u)) if u[i] != v[i]); e.append(('%s at %#x' % (s, at + k), 'differs outside every function'))
            at = max(at, c)
    def other(q, m):
        try: return new.bytes(q, m) != old.bytes(q, m)
        except Bad: return True                                          # between two sections
    for n, p in new.fn.items():
        for a, z in p:
            if (a, z) not in old.fn.get(n, []): continue
            w = new.bytes(a, z)
            if w != old.bytes(a, z): continue
            for k in range(0, z - 1, 2):
                h = w[k + 1] >> 4
                if h in (9, 13):
                    q = (a + k & ~3) + 4 + w[k] * 4 if h == 13 else a + k + 4 + w[k] * 2; m = 4 if h == 13 else 2
                    if q >= a + z and other(q, m):                      # (a word of its pool can look like such a load: the walk tells)
                        r = one((n, a, z, a, z))
                        if r[2] or r[3]: e.append((n, 'unchanged, but reads another constant behind its end: %s' % '; '.join([*r[2], r[3]])))
                        break
    return e


def planted(todo):
    """one fault of each kind put into a few functions: they must be refused"""
    new, old = ELFS; got = collections.Counter(); n = collections.Counter()
    for t in todo[::max(1, len(todo) // 150)]:
        s = Side(new, t[1], t[2])
        try: blockwise(s, Side(old, *t[3:]), True)
        except Bad: continue
        c = sorted(s.code); lit = lambda p: (p & ~3) + 4 + (new.rd(p, 2) & 255) * 4
        for kind, ps, put in (('instruction (a store of another register)', [p for p in c if new.rd(p, 2) & 0xF00F == 0x2002 and new.rd(p, 2) & 0xF0 not in (0xE0, 0xF0)], lambda p: (p, 2, new.rd(p, 2) ^ 0x10)),
                              ('constant (one bit of the word)', [p for p in c if new.rd(p, 2) >> 12 == 13], lambda p: (lit(p), 4, new.rd(lit(p), 4) ^ 0x40)),
                              ('branch or call (another way)', [p for p in c if new.rd(p, 2) >> 8 in (0x89, 0x8B) or new.rd(p, 2) >> 12 == 0xB], lambda p: (p, 2, new.rd(p, 2) ^ 2))):
            if n[kind] >= 5 or not ps: continue
            a, k, v = put(ps[len(ps) // 2]); keep = new.img; n[kind] += 1
            new.img = [(b, d[:a - b] + v.to_bytes(k, 'little') + d[a - b + k:], x) if b <= a < b + len(d) else (b, d, x) for b, d, x in keep]
            try: r = one(t); got[kind] += bool(r[3] or r[2])
            finally: new.img = keep
    for k in n: print('blkcheck: planted %s: %d of %d refused' % (k, got[k], n[k]))
    return [('planted fault', 'none refused: ' + k) for k in n if not got[k]] + [('planted fault', 'no place found')] * (len(n) < 3)


def results(elf):
    """name of a C function -> registers its result may be in (none, r0, or all three), those its arguments are in; over all its declarations (DWARF)"""
    fn = []; typ = {}; d = {}; cur = None
    def put():
        nonlocal cur
        if d.get('tag') == 'subprogram': cur = [d.get('name'), d.get('type'), [], 'proto' in d, d['depth']]; fn.append(cur)
        elif cur and d.get('depth', 0) <= cur[4]: cur = None
        elif cur and d['depth'] == cur[4] + 1 and d['tag'] in ('formal_parameter', 'unspecified_parameters'): cur[2].append(d.get('type', -1))
        if d.get('tag', '').endswith('type') or d.get('tag') == 'typedef': typ[d['off']] = d['tag'], d.get('size'), d.get('enc'), d.get('type')
    with subprocess.Popen(['sh-elf-objdump', '--dwarf=info', elf], stdout=subprocess.PIPE, stderr=subprocess.DEVNULL, text=True, errors='replace') as q:
        for l in q.stdout:
            if 'Abbrev Number' in l: put(); d = {'depth': int(l.split('><')[0].strip(' <')) if '><' in l else 0, 'off': int(l.split('><')[1].split('>')[0], 16) if '><' in l else -1, 'tag': l.rsplit('DW_TAG_', 1)[1].strip(') \n') if 'DW_TAG_' in l else ''}
            elif ' DW_AT_prototyped ' in l: d['proto'] = 1
            elif ' DW_AT_name ' in l: d['name'] = l.rsplit(':', 1)[1].strip()
            elif ' DW_AT_type ' in l: d['type'] = int(l.split('<0x')[1].split('>')[0], 16)
            elif ' DW_AT_byte_size ' in l: d['size'] = int(l.rsplit(':', 1)[1].split()[0], 0)
            elif ' DW_AT_encoding ' in l: d['enc'] = int(l.rsplit(':', 1)[1].split()[0], 0)
    put()
    def single(t):
        for _ in range(20):
            tag, size, enc, to = typ.get(t, ('?', None, None, None))
            if tag not in ('typedef', 'const_type', 'volatile_type'): break
            t = to
        return tag == 'base_type' and size == 4 and enc == 4
    def regs(t):
        for _ in range(20):
            if t is None: return set()
            tag, size, enc, to = typ.get(t, ('?', None, None, None))
            if tag in ('pointer_type', 'enumeration_type') or tag == 'base_type' and size and size <= 4 and enc != 4: return {'r0'}
            if tag not in ('typedef', 'const_type', 'volatile_type'): break
            t = to
        return {'r0', 'r1', 'f0'}
    res = {}; arg = {}
    for n, t, q, proto, _ in fn:
        if not n: continue
        res.setdefault(n, set()).update(regs(t)); u = set(); k = 4
        for t in q:                                                       # whole numbers and pointers in r4 to r7, float in fr4 to fr11, others anywhere
            if regs(t) == {'r0'}: u.add('r%d' % k); k += 1
            else: u |= set(FR[4:12]) if single(t) else set(ARGS)
        arg.setdefault(n, set()).update(u if proto else ARGS)
    return res, arg


def main():
    global ELFS, LIT
    v = '-v' in sys.argv; LIT = '--litpack' in sys.argv; arg = [p for p in sys.argv[1:] if p not in ('-v', '--litpack')] + [blocks.PORT + '/src/mem/blocks.txt']; ELFS = new, old = [Elf(p) for p in arg[:2]]; new.peer = old if LIT else None; res = collections.Counter(); bad = []; todo = []; never = set()
    if LIT:
        for n, p in new.fn.items():
            q = old.fn.get(n, [])
            if len(p) != len(q): res['not in both'] += 1; bad.append((n, 'not in both')); continue
            todo += [(n, *i, *j) for i, j in zip(p, q) if i != j or new.bytes(*i) != old.bytes(*j)]
        bad += rest(new, old); res['functions, tables and data without a change (all bytes equal)'] = sum(map(len, new.fn.values())) - len(todo); res['differences outside the changed functions'] = len(bad)
    for l in () if LIT else open(arg[2]):
        if l[0] == '#' or not l.strip(): continue
        n = l.split()[0]; p, q = new.fn.get(n, []), old.fn.get(n, [])
        if not p or len(p) != len(q): res['not in both'] += 1; continue
        todo += [(n, *i, *j) for i, j in zip(p, q)]
    soft = []
    gc.collect(); gc.freeze()                                             # the two workers share what is read; each needs up to 350 MB, so no more of them
    with multiprocessing.get_context('fork').Pool(int(os.environ.get('JOBS', 2))) as pool:
        for n, moved, t, e, k in pool.imap_unordered(one, todo, 4):
            never |= {i[1][1] for i in k if len(i[1]) < 3 or not i[1][2]}
            if not e and t: e = '; '.join(sorted(t))                     # what the walk could only note is not proven
            q = e.split('; ') if e and moved else []
            if LIT and t:
                for i in list(q):
                    if i.split(' ', 1)[0] in ('r0', 'r1') and CALLEE in i: q.remove(i); res['  of these: r0 / r1 at a return: the address of a function called before'] += 1
                e = '; '.join(q)
            if q and all(i.endswith((NOTE, ARGD)) for i in q): soft.append((n, e, q)); continue
            if e and moved: bad.append((n, e))
            res[('NOT SHOWN TO BE THE SAME' if e else 'the same program') if moved else 'bytes unchanged'] += 1
    known, args = results(arg[1]) if soft else ({}, {})
    for n, e, q in soft:                                                  # what differs: is it a result, an argument of that function?
        ok = True
        for i in q:
            w = i.split(); ok &= w[0] not in known.get(n[1:].split('.')[0], w) if i.endswith(NOTE) else '.' not in w[3] and w[1] not in args.get(w[3][1:], w)
        res['the same program' if ok else 'NOT SHOWN TO BE THE SAME'] += 1
        if not ok: bad.append((n, e))
    for k, c in sorted(res.items()): print('blkcheck: %6d %s' % (c, k))
    if LIT: bad += planted(sorted(todo))
    never -= set(GIVEN)
    print('blkcheck: taken as calls that do not come back:', ' '.join(sorted(never)))
    for n, e in sorted(bad): print('blkcheck: %s: %s' % (n, e))
    sys.exit(bool(bad))


if __name__ == '__main__': main()
