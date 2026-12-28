#!/usr/bin/env python3
"""src/mem/blocks.txt carried over to changed functions, translated ones too, by comparing machine code.

usage: blkalign.py OLD.elf NEW.elf PREFIX [PREFIX...] [--share 0.25] [--keep FILE] [--check] [--add] [-o src/mem/blocks.txt]
OLD.elf: the program that was traced (PREFIX.trc, tools/prof/cachesim); NEW.elf: any later link whose list named the function, with that line or another (its blocks are in .debug_blk).
A function of NEW without a valid line (blkmiss.py) is laid beside the one of the same name in OLD, registers and distances left out, what is over a second time (blocks OLD's own list
had moved): a block of NEW gets the share of the calls that ran the matching instructions, and counts as run where more than half of it is new.
Functions that ran often and have no line, hot ones of text_order.txt and new ones get an open line (name 0 0 0: GCC's order), so that the next link has their blocks.
--add: traces of other scenes (bosses) to a list that has the stages: a function with a valid line keeps it, and the blocks that run here join: often if often in either, few if they
ran in either.  A block of NEW that OLD does not have adds nothing.
--keep: OLD's counts, kept for the next call.  --check: takes the functions that did not change and those whose line is known, and prints how often the comparison says the same as the list.
Only the layout depends on it: a wrong guess costs time, never correctness."""
import argparse, bisect, collections, difflib, os, pickle, struct, sys
import numpy as np
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import blocks


def counts(elf, runs):
    """{function: (calls, {offset: calls that ran the instruction})}"""
    F = blocks.functions(elf); A = [f[0] for f in F]; ent = collections.Counter(); ran = collections.Counter()
    for r in runs:
        t = np.fromfile(r + '.trc', np.uint32); t = t[:len(t) & ~1].reshape(-1, 2).tolist(); own = {}; lead = collections.defaultdict(set)
        for a, n in set(map(tuple, t)):
            i = bisect.bisect_right(A, a) - 1
            if i >= 0 and a < A[i] + F[i][1]: own[a, n] = i; lead[i].update((a, a + n))
        lead = {i: sorted(v) for i, v in lead.items()}; cut = {}
        for (a, n), i in own.items(): L = lead[i]; k = bisect.bisect_left(L, a); cut[a, n] = i, L[k:bisect.bisect_left(L, a + n) + 1]
        inv = collections.Counter(); last = {}; cnt = collections.Counter()
        for q in t:
            c = cut.get((q[0], q[1]))
            if c is None: continue
            i, p = c
            if q[0] == A[i]: inv[i] += 1
            for k in range(len(p) - 1):
                if last.get(p[k]) != inv[i]: last[p[k]] = inv[i]; cnt[i, p[k], p[k + 1]] += 1
        ent.update(inv)
        for (i, x, y), c in cnt.items():
            for z in range(x, y, 2): ran[i, z - A[i]] += c
        print('blkalign: %s: %d functions' % (os.path.basename(r), len(inv)), flush=True)
    out = {A[i]: (c, {}) for i, c in ent.items() if c}
    for (i, z), c in ran.items():
        if A[i] in out: out[A[i]][1][z] = c
    return out


class Code:
    def __init__(self, elf):
        self.img = []
        s = blocks.sections(elf)
        with open(elf, 'rb') as f:
            for n in ('.text', '.cold'):
                if n in s: a, o, z = s[n]; f.seek(o); self.img.append((a, f.read(z)))
        f = blocks.functions(elf); self.size = {a: z for a, z, _ in f}; self.rec = collections.defaultdict(list); self.at = collections.defaultdict(list)
        for a, _, n in f: self.at[n].append(a)
        for fn, crc, n, name, bl in blocks.records(elf) if '.debug_blk' in s else ():
            if fn in self.size: self.rec[name].append((fn, crc, n, bl))

    def get(self, a, n):
        for b, d in self.img:
            if b <= a and a + n <= b + len(d): return d[a - b:a - b + n]
        return b''

    def tokens(self, fn, bl):
        """[(what the instruction is, block, offset)] in the order of the block numbers; the pool behind a block's jump is left out"""
        end = [x for x, _ in bl[1:]] + [self.size[fn]]; out = []
        for (x, b), y in sorted(zip(bl, end), key=lambda q: q[0][1]):
            d = self.get(fn + x, max(y - x, 0)); w = struct.unpack('<%dH' % (len(d) // 2), d); stop = None
            for i, c in enumerate(w):
                if stop is not None and i > stop and len(bl) > 1: break
                h = c >> 12; l = c & 15; t = c & 0xF00F          # most: two registers
                if h in (0xA, 0xB): t = c & 0xF000; stop = i + 1 if h == 0xA else stop
                elif h == 8: t = c if (c >> 8 & 15) == 8 else c & 0xFF00 if (c >> 8 & 15) in (9, 0xB, 0xD, 0xF) else c & 0xFF0F
                elif h == 0xC: t = c & 0xFF00
                elif h in (7, 0xE): t = h << 12 | c & 0xFF
                elif h in (1, 5): t = c & 0xF00F
                elif h in (9, 0xD):                             # a constant of the pool: its value, unless it is an address of this program
                    p = fn + x + 2 * i; q = p + 4 + 2 * (c & 255) if h == 9 else (p & ~3) + 4 + 4 * (c & 255); v = self.get(q, 2 if h == 9 else 4)
                    v = int.from_bytes(v, 'little'); t = (h, v if v < 0x8C000000 or v >= 0x8D000000 else 'a')
                elif h in (0, 4) or (h == 0xF and l == 0xD): t = c & 0xF0FF; stop = i + 1 if c in (0x000B, 0x002B) or c & 0xF0FF == 0x402B else stop
                out.append((t, b, x + 2 * i))
        return out


def align(a, b):
    """for each token of b the index of its like in a, or None"""
    c = [None] * len(b)
    x, y = list(range(len(a))), list(range(len(b)))
    for turn in range(3):
        used = set(); done = set()
        for i, j, n in difflib.SequenceMatcher(None, [a[k][0] for k in x], [b[k][0] for k in y], autojunk=False).get_matching_blocks():
            if n < (3 if not turn else 4) and n != len(b): continue
            for k in range(n): c[y[j + k]] = x[i + k]; used.add(i + k); done.add(j + k)
        if not done: break
        x = [v for k, v in enumerate(x) if k not in used]; y = [v for k, v in enumerate(y) if k not in done]
    return c


def carry(old, new, fo, ran, w, fresh=1.0):
    """{block of NEW's function w: share of the calls that ran it}, part of its instructions that OLD's function at fo has"""
    a = old.tokens(fo, [(0, 0)]); b = new.tokens(w[0], w[3]); calls, at = ran
    c = [None if i is None else min(at.get(a[i][2], 0) / calls, 1.0) for i in align(a, b)]
    by = collections.defaultdict(list); share = {}
    for (_, k, _), v in zip(b, c): by[k].append(v)
    for k in by:
        s = sorted(v for v in by[k] if v is not None); share[k] = fresh if len(s) * 2 < len(by[k]) else s[len(s) // 2]
    return share, sum(v is not None for v in c) / max(len(c), 1)


def main():
    ap = argparse.ArgumentParser(usage=__doc__); ap.add_argument('old'); ap.add_argument('new'); ap.add_argument('runs', nargs='+'); ap.add_argument('--share', type=float, default=0.25)
    ap.add_argument('--keep'); ap.add_argument('--check', action='store_true'); ap.add_argument('--add', action='store_true'); ap.add_argument('-o', default=os.path.join(blocks.PORT, 'src/mem/blocks.txt')); o = ap.parse_args()
    if o.keep and os.path.exists(o.keep): ran = pickle.load(open(o.keep, 'rb'))
    else:
        ran = counts(o.old, o.runs)
        if o.keep: pickle.dump(ran, open(o.keep, 'wb'))
    old, new = Code(o.old), Code(o.new); lines = [l.rstrip('\n') for l in open(o.o) if l[0] != '#']; have = collections.defaultdict(list)
    for l in lines: p = l.split(); have[p[0]].append((int(p[1]), int(p[2], 16), int(p[3], 16), int(p[4], 16) if len(p) > 4 else 0))
    put = {}; stat = collections.Counter(); err = collections.Counter(); part = []
    for name, ws in sorted(new.rec.items()):
        os_ = old.at.get(name, [])
        ok = [h for h in have[name] for w in ws if (w[2], w[1]) == h[:2]]
        if o.check != bool(ok) and not o.add: continue
        if len(ws) != 1 or len(os_) != 1: stat['several of the name, or none in OLD'] += 1; continue
        w, v = ws[0], os_[0]
        if ran.get(v, (0,))[0] < 4: stat['did not run'] += 1; continue
        share, known = carry(old, new, v, ran[v], w, 0.0 if ok and o.add else 1.0); part.append(known)
        m1 = sum(1 << b for b, s in share.items() if b < w[2] and s > 0); m2 = sum(1 << b for b, s in share.items() if b < w[2] and 0 < s < o.share)
        if o.check:
            end = [x for x, _ in w[3][1:]] + [new.size[w[0]]]
            for (x, b), y in zip(w[3], end):
                cl = lambda p, q: 'few' if q >> b & 1 else 'often' if p >> b & 1 else 'never'
                err[('same size, ' if old.size[v] == new.size[w[0]] else 'other size, ') + cl(*ok[0][2:]) + ' -> ' + cl(m1, m2)] += y - x
            continue
        if ok and o.add:
            if known < 0.6 or len(set(ok)) != 1: stat['line stays: too little in common'] += 1; continue
            a1, a2 = ok[0][2:]; any_ = a1 | m1; few = any_ & ~(a1 & ~a2) & ~(m1 & ~m2); end = [x for x, _ in w[3][1:]] + [new.size[w[0]]]
            if (any_, few) == (a1, a2): stat['line stays as it is'] += 1; continue
            for (x, b), y in zip(w[3], end):
                n = ran[v][0] * share.get(b, 0) * (y - x)
                if any_ >> b & 1 and not a1 >> b & 1: err['bytes that joined, ' + ('few' if few >> b & 1 else 'often')] += y - x; err['bytes run in them'] += int(n)
                elif a2 >> b & 1 and not few >> b & 1: err['bytes from few to often'] += y - x; err['bytes run in them'] += int(n)
            stat['blocks joined'] += 1; put[name] = '%s %d %08x %x' % (name, w[2], w[1], any_) + (' %x' % few if few else ''); continue
        if known < 0.4: stat['too little in common'] += 1; continue
        stat['carried over'] += 1; stat['blocks'] += len(share); stat['never ran'] += sum(s == 0 for s in share.values())
        put[name] = '%s %d %08x %x' % (name, w[2], w[1], m1) + (' %x' % m2 if m2 else '')
    print('blkalign:', dict(stat), '| instructions found again: %.0f %%' % (100 * sum(part) / max(len(part), 1)))
    if o.add: print('blkalign: added:', dict(err), '| bytes run in all:', sum(2 * c for f, (n, d) in ran.items() for c in d.values()))
    if o.check:
        for k, v in sorted(err.items()): print('  %-32s %8d bytes' % (k, v))
        return
    # functions without a line that ran often and have a part that never ran: open ones, so that the next link gives their blocks
    more = ['%s 0 0 0' % n for n, v in sorted(old.at.items()) if n not in have and len(v) == 1 and n in new.at and '.' not in n
            and ran.get(v[0], (0,))[0] >= 100 and old.size[v[0]] - 2 * len(ran[v[0]][1]) >= 64]
    print('blkalign: %d functions that ran often are new on the list: open, their layout comes with the next list' % len(more)); lines += more; have.update({l.split()[0]: [] for l in more})
    # and those the traces cannot know: hot by the text order, or in NEW's hot part and not in OLD
    hot = {'_' + l.split()[0].lstrip('+').split(':')[-1] for l in open(os.path.join(blocks.PORT, 'src/gametext/text_order.txt')) if l.strip() and l[0] != '#'}
    lo, z = new.img[0][0], len(new.img[0][1])
    more = ['%s 0 0 0' % n for n, v in sorted(new.at.items()) if n not in have and max(new.size[a] for a in v) >= 96 and (n in hot or n not in old.at and lo <= v[0] < lo + z)]
    print('blkalign: %d hot or new functions without a trace: open' % len(more)); lines += more
    out = sorted([l for l in lines if l.split()[0] not in put] + list(put.values()))
    with open(o.o, 'w') as f: f.write(blocks.HEAD + '\n'.join(out) + '\n')
    print('blkalign: %d lines -> %s' % (len(out), o.o))


if __name__ == '__main__': main()
