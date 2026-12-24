#!/usr/bin/env python3
"""Are the functions whose blocks were moved (tools/gccplugin/blkpack.cc) still the same program?

usage: blkcheck.py NEW.elf OLD.elf [-v]
Both ELFs from the same sources, OLD built with the list of blocks.py --open. Every function of src/mem/blocks.txt is walked in
both ELFs at once from its first instruction: each step must be the same instruction, the same constant (loaded value, not its
place) and the same condition with the same two ways on; `bra` is followed, bt / bf may be swapped with their ways, an
instruction may stand in a delay slot in one and in front of the branch in the other. Also, for the new function alone: every
branch ends on an instruction of the function, every pc-relative load reads its own data (never code), and no delay slot holds a
branch or a pc-relative load. (Out of range displacements stop the assembler.)"""
import collections, os, struct, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import blocks
RTS, RTE = 0x000B, 0x002B


class Elf:
    def __init__(self, path):
        sec = blocks.sections(path); self.img = []
        with open(path, 'rb') as f:
            for s in ('.text', '.cold', '.rodata', '.data'):
                if s in sec: a, o, z = sec[s]; f.seek(o); self.img.append((a, f.read(z)))
        self.fn = collections.defaultdict(list); self.at = {}
        for a, z, n in blocks.functions(path): self.fn[n].append((a, z)); self.at.setdefault(a, n)
        self.sorted = blocks.functions(path)
        for l in subprocess.run(['sh-elf-nm', path], capture_output=True, text=True).stdout.splitlines():
            p = l.split()
            if len(p) == 3: self.at.setdefault(int(p[0], 16), p[2])
    def rd(self, a, n):
        for b, d in self.img:
            if b <= a <= b + len(d) - n: return int.from_bytes(d[a - b:a - b + n], 'little')
        raise Bad('read outside the program at %#x' % a)


class Bad(Exception): pass


def s8(x): return x - 256 if x & 128 else x
def s12(x): return x - 4096 if x & 2048 else x


class Side:
    """one function of one ELF"""
    def __init__(self, e, a, z): self.e, self.a, self.z = e, a, z; self.code = set(); self.data = set()
    def op(self, pc):
        if not self.a <= pc < self.a + self.z: raise Bad('leaves the function at %#x' % pc)
        self.code.add(pc); return self.e.rd(pc, 2)
    def value(self, v):   # an address inside the function or of a symbol: by name
        if self.a < v < self.a + self.z: return ('own',)
        return ('sym', self.e.at[v]) if v in self.e.at else v
    def plain(self, pc, w, slot):
        """an instruction without a branch, as something that can be compared"""
        h = w >> 12
        if h == 9 or h == 13:
            if slot: raise Bad('pc-relative load in the delay slot at %#x' % pc)
            n = 2 if h == 9 else 4; a = pc + 4 + (w & 255) * n if n == 2 else (pc & ~3) + 4 + (w & 255) * 4
            if not self.a <= a < self.a + self.z: raise Bad('literal outside the function at %#x' % pc)
            self.data.update(range(a, a + n, 2)); return ('lit', n, w >> 8 & 15, self.value(self.e.rd(a, n)))
        if w >> 8 == 0xC7:
            if slot: raise Bad('mova in the delay slot at %#x' % pc)
            self.table = (pc & ~3) + 4 + (w & 255) * 4; return ('mova',)
        return w
    def step(self, pc):
        """-> (list of events, end): end = ('cond', way when T, way when not T), ('go', pc) or ('stop',); a slot comes before its branch"""
        ev = []
        while True:
            w = self.op(pc); h = w >> 8
            if h in (0x89, 0x8B, 0x8D, 0x8F):
                t = pc + 4 + s8(w & 255) * 2; n = pc + 2
                if h >= 0x8D: ev.append(self.slot(pc + 2)); n = pc + 4
                return ev, ('cond', t, n) if h in (0x89, 0x8D) else ('cond', n, t)
            if w >> 12 == 0xA:
                ev.append(self.slot(pc + 2)); return ev, ('go', pc + 4 + s12(w & 4095) * 2)
            if w >> 12 == 0xB:
                t = pc + 4 + s12(w & 4095) * 2; ev += [self.slot(pc + 2), ('bsr', self.value(t))]; pc += 4; continue
            if w & 0xF0FF in (0x400B, 0x0003): ev += [self.slot(pc + 2), w]; pc += 4; continue
            if w in (RTS, RTE) or w & 0xF0FF in (0x402B, 0x0023):
                ev += [self.slot(pc + 2), w]; return ev, ('stop',) if w & 0xF0FF != 0x0023 else ('table', pc + 4)
            ev.append(self.plain(pc, w, False)); pc += 2
            if len(ev) > 200000: raise Bad('no end')
    def slot(self, pc):
        w = self.op(pc); h = w >> 8
        if h in (0x89, 0x8B, 0x8D, 0x8F, 0xC3) or w >> 12 in (0xA, 0xB) or w & 0xF0FF in (0x0003, 0x0023, 0x400B, 0x402B) or w in (RTS, RTE): raise Bad('branch in the delay slot at %#x' % pc)
        return self.plain(pc, w, True)
    def leaders(self, pc):
        """events until something other than a followed bra ends them"""
        out, seen = [], set()
        while True:
            e, end = self.step(pc); out += e
            if end[0] != 'go' or end[1] in seen: return [x for x in out if x != 9], end if end[0] != 'go' else ('loop',)      # 9: nop
            seen.add(end[1]); pc = end[1]


def cases(x, ev, base):
    """ways of a switch: the table read at mova's address up to the first way behind it"""
    ld = [w for w in ev if isinstance(w, int) and w & 0xF00F in (0x000C, 0x000D, 0x000E)]; t = getattr(x, 'table', 0)
    if not ld or not x.a < t < x.a + x.z: raise Bad('a computed jump without a table')
    n = 1 << (ld[-1] & 3); out = []; end = x.a + x.z; us = any(isinstance(w, int) and w & 0xF00F == (0x600C if n == 1 else 0x600D) for w in ev[ev.index(ld[-1]):])
    while t + n <= end:
        v = x.e.rd(t, n); v = v if us or v < 1 << 8 * n - 1 else v - (1 << 8 * n); c = base + v
        if not x.a <= c < x.a + x.z or c & 1: break                                      # padding behind the last entry
        if c >= t: end = min(end, c)
        out.append(c); x.data.update(range(t & ~1, t + n, 2)); t += n
    return out


def compare(x, y):
    todo, seen, soft = [(x.a, y.a)], set(), 0
    while todo:
        p = todo.pop()
        if p in seen: continue
        seen.add(p); a, ea = x.leaders(p[0]); b, eb = y.leaders(p[1])
        if a != b: raise Bad('other instructions from %#x / %#x: %s' % (p[0], p[1], next(('%s, %s' % (hexs(i), hexs(j)) for i, j in zip(a, b) if i != j), 'one is longer')))
        if ea[0] != eb[0]: raise Bad('other end from %#x / %#x: %s / %s' % (*p, ea[0], eb[0]))
        if ea[0] == 'cond': todo += [(ea[1], eb[1]), (ea[2], eb[2])]
        if ea[0] == 'table':
            c, d = cases(x, a, ea[1]), cases(y, b, eb[1]); soft = 1; todo += list(zip(c, d))
            if abs(len(c) - len(d)) > 3 or not c: raise Bad('a switch of %d and of %d ways' % (len(c), len(d)))
    if x.code & x.data: raise Bad('a load reads code at %#x' % min(x.code & x.data))
    return soft


def hexs(v): return '%04x' % v if isinstance(v, int) else str(v)


def main():
    v = '-v' in sys.argv; new, old = [Elf(p) for p in sys.argv[1:] if p != '-v']
    res = collections.Counter(); bad = []
    for l in open(blocks.PORT + '/src/mem/blocks.txt'):
        if l[0] == '#' or not l.strip(): continue
        n = l.split()[0]; p, q = new.fn.get(n, []), old.fn.get(n, [])
        if not p or len(p) != len(q): res['not in both'] += 1; continue
        for (a, z), (b, y) in zip(p, q):
            s, t = Side(new, a, z), Side(old, b, y); d1 = [new.rd(a + k, 2) for k in range(0, z, 2)]; moved = z != y or d1 != [old.rd(b + k, 2) for k in range(0, y, 2)]
            try: soft = compare(s, t); res['same' + (', with a switch' if soft else '') + ('' if moved else ' (bytes unchanged)')] += 1
            except Bad as e:
                res['DIFFERENT' if moved else 'not to be walked (bytes unchanged)'] += 1
                if moved: bad.append((n, str(e)))
    for k, c in sorted(res.items()): print('blkcheck: %6d %s' % (c, k))
    for n, e in bad[:None if v else 20]: print('blkcheck: %s: %s' % (n, e))
    sys.exit(bool(bad))


if __name__ == '__main__': main()
