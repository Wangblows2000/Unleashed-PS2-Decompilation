#!/usr/bin/env python3
"""src/mem/blocks.txt: which blocks of each function play runs (tools/gccplugin/blkpack.cc puts the others behind them).

usage: blocks.py --open ELF [PREFIX...] [-o src/mem/blocks.txt]
       blocks.py ELF RUN [RUN...] [-o src/mem/blocks.txt]
       blocks.py ELF --few 0.25 [OLD.elf:]PREFIX [...] [-o src/mem/blocks.txt]
       blocks.py ELF --fit PACKED.elf [-o src/mem/blocks.txt]

--open: every function of ELF that is resident or in a tier of src/mem/cold_order.txt before "rare" gets the line "name 0 0 0".
With PREFIX (windows of ELF, as below): only the names on the present list and the functions that run in them 6 times or more, so that
the other units need no new compile. A build with that list has GCC's own block order and carries the block addresses in .debug_blk (never loaded). Second form: ELF is
such a build and each RUN one of its runs:
  PREFIX      PREFIX.trc of a cache simulator window (FLYCAST_CACHESIM trace=N): every instruction run
  FILE.blk    block log of a whole run (FLYCAST_BLOCKLOG, docs/SH4_PERF.md), between bench:run_start and bench:run_end of FILE/input.log
A function no run entered gets no line and keeps GCC's order.
--few SHARE: the list stays as it is, gets the functions of the windows that it does not have, and learns from the .trc of the windows which of the blocks that ran do so in less than SHARE of the
calls of their function: those lie between the others and the ones that never ran. ELF has the addresses of all functions of its list;
OLD.elf: the program that was traced when it is another one: functions of the same name and size are taken over.
--fit: PACKED.elf is the build with the list, ELF the open one of the same sources. Lines come out of the list again where the moved
blocks save no cache line, or make a paged function longer (branches out of reach) by more than an eighth of the bytes of the lines
they save: the play tiers lie in the pinned VRAM head, which has no room to give."""
import argparse, bisect, collections, os, re, struct, subprocess, sys
PORT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '../..')
HEAD = '''# Blocks run in play, per function: name in nm, blocks, crc of the flow graph, bitmap (hex, bit n = block n of GCC's last block order), bitmap of those that few calls run.
# The others go behind them at build time (tools/gccplugin/blkpack.cc). Written by tools/prof/blocks.py, docs/BUILD_PERF.md "Rare blocks".
'''


def sections(elf):
    r = {}
    for l in subprocess.run(['sh-elf-readelf', '-SW', elf], capture_output=True, text=True, check=True).stdout.splitlines():
        m = re.match(r'\s*\[\s*\d+\]\s+(\.\S+)\s+\S+\s+(\w+)\s+(\w+)\s+(\w+)', l)
        if m: r[m[1]] = tuple(int(x, 16) for x in m.groups()[1:])     # address, offset, size
    return r


def functions(elf):
    """(address, size, name) of every function"""
    o = []
    for l in subprocess.run(['sh-elf-readelf', '-sW', elf], capture_output=True, text=True, check=True).stdout.splitlines():
        p = l.split()
        if len(p) == 8 and p[3] == 'FUNC' and p[6] not in ('UND', 'ABS') and int(p[2], 0): o.append((int(p[1], 16), int(p[2], 0), p[7]))
    return sorted(o)


def open_ran(elf, runs, lines):
    f = functions(elf); at = {a: n for a, _, n in f}; many = collections.Counter(n for _, _, n in f); c = collections.Counter()
    for r in runs:
        d = open(r + '.trc', 'rb').read(); c.update(at[a] for a, _ in struct.iter_unpack('<II', d[:len(d) & ~7]) if a in at)
    return ['%s 0 0 0' % n for n in sorted({l.split()[0] for l in lines} | {n for n, k in c.items() if k >= 6 and many[n] == 1})]


def open_list(elf):
    r = subprocess.run(['sh-elf-nm', elf], capture_output=True, text=True, check=True).stdout
    sy = {l.split()[2]: int(l.split()[0], 16) for l in r.splitlines() if len(l.split()) == 3}
    cold = [(sy['__cold_start'], sy['__cold_tier_rare']), (sy['__cold_vu1_play'], sy['__cold_vu1_play_end'])]
    t, _, z = sections(elf)['.text']; cold.append((t, t + z))
    return ['%s 0 0 0' % n for n in sorted({n for a, _, n in functions(elf) if any(lo <= a < hi for lo, hi in cold)})]


def records(elf):
    """[(function, crc, blocks, name, [(offset, block) in the order they lie])] from .debug_blk"""
    _, off, z = sections(elf)['.debug_blk']
    with open(elf, 'rb') as f: f.seek(off); d = f.read(z)
    i, out = 0, []
    def u():
        nonlocal i
        v = s = 0
        while True:
            b = d[i]; i += 1; v |= (b & 127) << s; s += 7
            if b < 128: return v
    while i < len(d):
        fn, crc = struct.unpack_from('<II', d, i); i += 8; n = u(); e = d.index(0, i); name = d[i:e].decode(); i = e + 1; at = []
        while (b := u()): at.append((u(), b - 1))
        if fn: out.append((fn, crc, n, name, at))      # 0: the link dropped the function
    return out


def executed(elf, runs, share=0.0):
    """addresses of all instructions the runs executed"""
    sec = sections(elf); img = {}
    with open(elf, 'rb') as f:
        for s in ('.text', '.cold'): a, o, z = sec[s]; f.seek(o); img[a] = f.read(z)
    def op(a):
        for b, d in img.items():
            if b <= a < b + len(d) - 1: return d[a - b] | d[a - b + 1] << 8
        return None
    ex = set()
    for r in runs:
        n0 = len(ex)
        if not r.endswith('.blk'):
            d = open(r + '.trc', 'rb').read()
            for a, n in set(struct.iter_unpack('<II', d[:len(d) & ~7])): ex.update(range(a, a + n, 2))
        else:
            f0 = f1 = 0
            for l in open(r[:-4] + '/input.log'):
                t = l.split()
                if t[-1] == 'bench:run_start' and not f0: f0 = int(t[1])
                if t[-1] == 'bench:run_end': f1 = int(t[1])
            if not f0: print('blocks: %s: no bench:run_start, left out' % r); continue
            d = open(r, 'rb').read(); sec = collections.defaultdict(set)
            for a, ms in struct.iter_unpack('<II', d[:len(d) & ~7]):
                if f0 * 16.6833 <= ms < (f1 or 1 << 30) * 16.6833: sec[a].add(ms // 1000)
            n = len(set().union(*sec.values())) if sec else 0; st = {a for a, v in sec.items() if len(v) >= share * n}; anyway = set(sec)
            for a in st:                                            # a block of the emulator ends at the first branch, its delay slot included
                while (w := op(a)) is not None:
                    ex.add(a); a += 2; h = w >> 8
                    if h in (0x89, 0x8B, 0xC3) or w in (0xFFFD,): break
                    if h in (0x8D, 0x8F) or w >> 12 in (0xA, 0xB) or w & 0xF0FF in (0x0003, 0x0023, 0x400B, 0x402B) or w in (0x000B, 0x002B): ex.add(a); break
                    if a in anyway: break
        print('blocks: %-60s %7d instructions, %6d new' % (r, len(ex), len(ex) - n0))
    return ex


def make(elf, runs, share):
    ex = executed(elf, runs, share); at = sorted(ex); fs = {a: z for a, z, _ in functions(elf)}; bits = {}; tot = [0, 0, 0]; have = set()
    for fn, crc, n, name, bl in records(elf):
        have.add(fn); end = fs.get(fn, 0)
        if not end or bisect.bisect_left(at, fn) == bisect.bisect_left(at, fn + end): continue
        o = [x for x, _ in bl] + [end]; m = 0; hot = 0
        for k, (x, b) in enumerate(bl):
            c = bisect.bisect_left(at, fn + o[k + 1]) - bisect.bisect_left(at, fn + x)
            if c and b < n: m |= 1 << b
            hot += c * 2
        bits[name, n, crc] = bits.get((name, n, crc), 0) | m; tot[0] += 1; tot[1] += end; tot[2] += hot
    miss = [(a, n) for a, z, n in functions(elf) if a not in have and bisect.bisect_left(at, a) != bisect.bisect_left(at, a + z)]
    print('blocks: %d functions ran, %d bytes, %d of them executed; %d ran and have no block addresses (assembler, libraries, not open): %s'
          % (*tot, len(miss), ' '.join(n for _, n in miss[:12])))
    return ['%s %d %08x %x' % (n, k, c, m) for (n, k, c), m in sorted(bits.items())]


def shares(elf, runs):
    """{(function, block): share of its calls that ran it}, over all windows together"""
    import numpy as np
    rec = {fn: (fn, bl) for fn, _, _, _, bl in records(elf)}; fs = {a: (z, n) for a, z, n in functions(elf)}; by = {(n, z): a for a, (z, n) in fs.items()}
    calls = collections.Counter(); ran = collections.Counter()
    for r in runs:
        old, pre = r.split(':', 1) if ':' in r else (None, r); at = {}; F = functions(old) if old else [(a, z, n) for a, (z, n) in fs.items()]; F.sort()
        for a, z, n in F:
            b = a if not old else by.get((n, z))
            if b in rec: at[a] = b
        A = [a for a, _, _ in F]; cut = {}; last = {}; inv = collections.Counter(); base = {}
        for f, b in at.items(): base[f] = [x for x, _ in rec[b][1]]
        t = np.fromfile(pre + '.trc', np.uint32); t = t[:len(t) & ~1].reshape(-1, 2).tolist()
        for a, n in t:
            k = cut.get((a, n))
            if k is None:
                i = bisect.bisect_right(A, a) - 1; f = A[i] if i >= 0 and a < A[i] + F[i][1] else None; k = (None, 0, 0)
                if f in at: x = base[f]; k = f, max(bisect.bisect_right(x, a - f) - 1, 0), bisect.bisect_left(x, a - f + n)
                cut[a, n] = k
            f, lo, hi = k
            if f is None: continue
            if a == f: inv[f] += 1
            for i in range(lo, hi):
                if last.get((f, i)) != inv[f]: last[f, i] = inv[f]; ran[at[f], i] += 1
        for f, c in inv.items(): calls[at[f]] += c
        print('blocks: %-60s %5d functions, %5d of them here' % (r, len({bisect.bisect_right(A, a) for a, _ in cut}), len(inv)))
    return {(f, rec[f][1][i][1]): c / calls[f] for (f, i), c in ran.items() if calls[f]}, calls


def few(elf, runs, share, lines):
    sh, calls = shares(elf, runs); out = []; at = collections.defaultdict(list); tot = [0, 0]
    for fn, crc, n, name, bl in records(elf): at[name, n, crc].append((fn, bl))
    for l in lines:
        p = l.split()[:4]; o = at.get((p[0], int(p[1]), int(p[2], 16)), []); m = 0
        if len(o) == 1 and calls[o[0][0]] >= 4:
            fn, bl = o[0]
            for x, b in bl:
                if int(p[3], 16) >> b & 1 and sh.get((fn, b), 0) < share: m |= 1 << b
        if m: tot[0] += 1; tot[1] += bin(m).count('1'); p.append('%x' % m)
        out.append(' '.join(p))
    have = {tuple(l.split()[:3]) for l in lines}; add = 0
    for (name, n, crc), o in at.items():                          # functions of these windows without a line
        if len(o) != 1 or calls[o[0][0]] < 4 or (name, str(n), '%08x' % crc) in have: continue
        fn, bl = o[0]; w = {b: sh.get((fn, b), 0) for _, b in bl if b < n}
        ran = sum(1 << b for b, c in w.items() if c); m = sum(1 << b for b, c in w.items() if 0 < c < share)
        out.append('%s %d %08x %x' % (name, n, crc, ran) + (' %x' % m if m else '')); add += 1
    out.sort(); print('blocks: %d functions new on the list (--fit and blkcheck.py next)' % add)
    print('blocks: %d functions with %d blocks that few calls run' % tuple(tot))
    return out


def fit(elf, packed, lines):
    """the lines that pay for the room they take"""
    old = {}
    for fn, crc, n, name, bl in records(elf): old.setdefault((name, n, crc), []).append((fn, bl))
    fs = {a: z for a, z, _ in functions(elf)}; new = collections.defaultdict(list); out = []; tot = collections.Counter()
    for a, z, n in functions(packed): new[n].append((a, z))
    for l in lines:
        p = l.split(); k = p[0], int(p[1]), int(p[2], 16); o, q = old.get(k, []), new.get(p[0], [])
        if len(o) != 1 or len(q) != 1: out.append(l); tot['not compared'] += 1; continue
        fn, bl = o[0]; at = [x for x, _ in bl] + [fs[fn]]; m = int(p[3], 16); hot = 0; ln = set()
        for i, (x, b) in enumerate(bl):
            if m >> b & 1 and at[i + 1] > x: hot += at[i + 1] - x; ln.update(range((fn + x) // 32, (fn + at[i + 1] - 1) // 32 + 1))
        grow = q[0][1] - fs[fn]; save = len(ln) - ((q[0][0] + max(hot, 1) - 1) // 32 - q[0][0] // 32 + 1); ok = save > 0 and (save * 4 >= grow or q[0][0] >= 0x80000000)
        for w in ('all', 'kept' if ok else 'taken out'): tot[w] += 1; tot[w + ', bytes longer'] += grow; tot[w + ', lines saved'] += save
        if ok: out.append(l)
    for k in ('all', 'kept', 'taken out'): print('blocks: %-10s %5d functions, %6d bytes longer, %6d cache lines saved' % (k, tot[k], tot[k + ', bytes longer'], tot[k + ', lines saved']))
    print('blocks: %d not compared (kept)' % tot['not compared'])
    return out


def main():
    ap = argparse.ArgumentParser(); ap.add_argument('elf'); ap.add_argument('runs', nargs='*')
    ap.add_argument('--open', action='store_true'); ap.add_argument('--share', type=float, default=0.0, help='of a block log: only what ran in this share of its seconds')
    ap.add_argument('--fit', metavar='PACKED.elf'); ap.add_argument('--few', type=float, default=0); ap.add_argument('-o', default=os.path.join(PORT, 'src/mem/blocks.txt')); a = ap.parse_args()
    have = [x.rstrip('\n') for x in open(a.o) if x[0] != '#'] if a.fit or a.few or a.open and a.runs else []
    l = open_ran(a.elf, a.runs, have) if a.open and a.runs else open_list(a.elf) if a.open else fit(a.elf, a.fit, have) if a.fit else few(a.elf, a.runs, a.few, have) if a.few else make(a.elf, a.runs, a.share)
    with open(a.o, 'w') as f: f.write(HEAD + '\n'.join(l) + '\n')
    print('blocks: %d lines -> %s' % (len(l), a.o))


if __name__ == '__main__': main()
