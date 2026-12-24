#!/usr/bin/env python3
"""Placement order of the resident frame-loop functions and .bss objects for the SH-4's direct-mapped caches (8 KiB
instruction, 16 KiB operand cache).

usage: order_text.py ELF CACHESIM_PREFIX [PREFIX...] [-o src/gametext/text_order.txt] [--seconds N] [--seeds N] [--check] [--pages src/mem/cold_order.txt]

ELF + PREFIX.trc / PREFIX.dtr of windows of that ELF (Flycast fork branch hw-cachesim, FLYCAST_CACHESIM trace=N;
docs/SH4_PERF.md "Cache simulator"), PREFIX e.g. build-cachesim/dr/cachesim_0. Every resident function the traces execute and every
.bss object they touch is placed (tests/mem/coldsplit.py --textorder makes the linker script from the list): native
functions, then the game objects between the gametext markers, and the .bss objects at the start of .bss. tools/prof/ilayout.cpp
searches the order (simulated annealing on the simulated misses of all windows; .cold code, stacks, heap and PS2
memory stay where they are and take part in the conflicts). --check: no search, costs of the ELF's layout and of the
current order file. A window of another ELF of the same sources: OTHER_ELF:PREFIX (moved by symbol name). Regenerate after a merge that changes many hot functions.
"""
import argparse, atexit, collections, os, re, shutil, struct, subprocess, sys, tempfile
import bisect
SLACK = 12                      # one free line behind every 12th item: a function that grew by a line shifts only its neighbours
COVER = (0.97, 0.97, 0.99)      # native, game, .bss
# functions without a .text.NAME section of their own (libgcc / libsupc++ and assembler sources): the linker script cannot place
# them, and one listed name that places nothing shifts every item behind it
FIXED = re.compile(r'__(?!wrap_|ctzsi2)\w*(si|di)[234]\w*$|__udiv_qrnnd_16$|_Znwj$|_ZdlPv$|__wrap_memset$|str(cmp|len|cpy)$|mem(cpy|set)$')
HERE = os.path.dirname(os.path.abspath(__file__)); PORT = os.path.join(HERE, '../..')


def sections(elf):
    r = {}
    for l in subprocess.run(['sh-elf-readelf', '-SW', elf], capture_output=True, text=True).stdout.splitlines():
        p = l.replace('[ ', '[').split()
        if len(p) > 6 and p[0][0] == '[' and p[1][0] == '.' and int(p[3], 16): r[p[1]] = (int(p[3], 16), int(p[3], 16) + int(p[5], 16))
    return r


def symbols(elf):
    """address -> [(size, name, source stem of a local symbol or '')] of functions and objects"""
    at, stem = {}, ''
    for l in subprocess.run(['sh-elf-readelf', '-sW', elf], capture_output=True, text=True).stdout.splitlines():
        p = l.split()
        if len(p) < 8 or not p[0].endswith(':'): continue
        if p[3] == 'FILE': stem = os.path.splitext(os.path.basename(p[7]))[0]; continue
        if p[3] not in ('FUNC', 'OBJECT', 'NOTYPE') or p[6] in ('UND', 'ABS'): continue
        n = p[7][1:] if p[7][0] == '_' else p[7]
        z = int(p[2], 0)
        if z or n in ('dc_gametext_begin', 'dc_gametext_end'): at.setdefault(int(p[1], 16), []).append((z, n, stem if p[4] == 'LOCAL' else ''))
    return at


def translate(win, frm, to, td):
    """traces of a window of another ELF, addresses moved to ELF `to` by symbol (same name; offsets past the end clipped)"""
    import numpy as np
    def table(elf): return {(st + '.o:' if st else '') + n: (s, z) for s, v in symbols(elf).items() for z, n, st in v if z}
    a, b = table(frm), table(to); a = sorted((s, z, n) for n, (s, z) in a.items())
    A = np.array([x[0] for x in a], np.int64); Z = np.array([x[1] for x in a], np.int64)
    D = np.array([b.get(x[2], (x[0], x[1]))[0] for x in a], np.int64); L = np.array([b.get(x[2], (x[0], x[1]))[1] for x in a], np.int64)
    out = os.path.join(td, re.sub(r'\W', '_', win))
    for e in ('.trc', '.dtr'):
        if not os.path.exists(win + e): continue
        d = np.fromfile(win + e, np.uint32); d = d[:len(d) & ~1] if e == '.trc' else d
        x = (d[0::2] if e == '.trc' else d & ~np.uint32(1)).astype(np.int64)
        i = np.searchsorted(A, x, 'right') - 1; off = x - A[i]; ok = (i >= 0) & (off < Z[i])
        y = np.where(ok, D[i] + np.minimum(off, np.maximum(L[i] - 4, 0)), x).astype(np.uint32)
        if e == '.trc': d[0::2] = y
        else: d = y | (d & 1)
        d.tofile(out + e)
    return out


def fill(order, elf, only=None):
    """"+NAME" lines: small native functions that are not listed, into the alignment gaps behind the native items"""
    lines = [l for l in open(order).read().splitlines() if l[:1] != '+']; at = symbols(elf); lo, hi = sections(elf)['.text']
    key = lambda n, st: (st + '.o:' if st else '') + n
    gb = next(s for s, v in at.items() if any(n == 'dc_gametext_begin' for _, n, _ in v)); ge = next(s for s, v in at.items() if any(n == 'dc_gametext_end' for _, n, _ in v))
    size = {}; small = {}; listed = {l.split()[0] for l in lines if l.strip()}
    for s, v in at.items():
        if not lo + 0xE0 <= s < hi or gb <= s < ge: continue
        for z, n, st in v: size[key(n, st)] = z
        z, n, st = max(v)
        if 0 < z <= 28 and (only is not None or len(v) == 1 and s & 15) and key(n, st) not in listed and not FIXED.match(n) and (only is None or key(n, st) in only): small.setdefault((z + 3) & ~3, []).append(key(n, st))
    out = []; used = 0
    for l in lines:
        out.append(l); n = l.split()[0] if l.strip() and l[0] != '#' else ''
        if n not in size: continue
        gap = -size[n] % 32 & ~3
        while True:
            k = max((k for k, v in small.items() if v and k <= gap), default=0)
            if not k: break
            out.append('+' + small[k].pop()); gap -= k; used += k
    open(order, 'w').write('\n'.join(out) + '\n'); print('order_text: %d bytes of small functions in the alignment gaps' % used, flush=True)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('elf'); ap.add_argument('win', nargs='+'); ap.add_argument('-o', default=os.path.join(PORT, 'src/gametext/text_order.txt'))
    ap.add_argument('--seconds', type=int, default=120); ap.add_argument('--seeds', type=int, default=3); ap.add_argument('--check', action='store_true')
    ap.add_argument('--sample', type=int, default=3, help='search on every N-th slice of the traces (the result is checked on all of them)')
    ap.add_argument('--keep', action='store_true', help='ELF was linked with the order file: rearrange the same items, so that the unlisted functions stay where the traces saw them')
    ap.add_argument('--pages', metavar='COLD_ORDER', help='search the order of the paged functions inside their pages too (cold_pages.py) and write it there')
    a = ap.parse_args()
    tw = tempfile.mkdtemp(prefix="order_text"); atexit.register(shutil.rmtree, tw, True); spec = a.win
    a.win = [translate(w.split(':', 1)[1], w.split(':', 1)[0], a.elf, tw) if ':' in w else w for w in a.win]
    at = symbols(a.elf); sec = sections(a.elf); lo, hi = sec['.text']; blo, bhi = sec['.bss']
    gb = next(s for s, v in at.items() if any(n == 'dc_gametext_begin' for _, n, _ in v)); ge = next(s for s, v in at.items() if any(n == 'dc_gametext_end' for _, n, _ in v))
    starts = sorted(s for s in at if lo <= s < hi or blo <= s < bhi)
    count = collections.Counter()
    for w in a.win:
        d = open(w + '.trc', 'rb').read(); c = collections.Counter()
        for s, n in struct.iter_unpack('<II', d[:len(d) & ~7]): c[s] += n // 2
        if os.path.exists(w + '.dtr'):
            d = open(w + '.dtr', 'rb').read()
            for s, in struct.iter_unpack('<I', d[:len(d) & ~3]):
                if blo <= s < bhi: c[s & ~3] += 1
        count += c
    ex = collections.Counter()
    for s, n in count.items():
        i = bisect.bisect_right(starts, s) - 1
        if i >= 0 and s < starts[i] + max(z for z, _, _ in at[starts[i]]): ex[starts[i]] += n
    listed = {l.split()[0] for l in open(a.o) if l.strip()} if os.path.exists(a.o) else set()
    al = [not s & 31 for s, v in at.items() for _, n, st in v if (st + '.o:' if st else '') + n in listed]
    if a.check or a.keep or sum(al) < 0.8 * len(al) or not al: listed = set()                     # this ELF was not linked with the order file
    units = []
    for s in ex:
        z, n, st = max(at[s], key=lambda t: (t[0], bool(re.match(r'func_|__wrap_', t[1])), t[1]))
        g = 2 if s >= blo else 1 if gb <= s < ge else 0
        name = {0: '', 1: '', 2: 'bss:'}[g] + (st + '.o:' if st and g != 1 else '') + n
        if g == 0 and FIXED.match(n): continue
        if name in listed and s & 31: print('order_text: %s is in the order file but was not placed: left out' % name); continue
        if g != 2 or 32 <= z and n != 'text_page_data' and n[:3] != 'spr': units.append((s, z, name, g))      # small .bss variables stay packed with their object's others
    units.sort(key=lambda u: (u[3], -ex[u[0]] / u[1]))
    # every placed item costs ~16 bytes of alignment: only those behind COVER of their group's references
    keep = []
    for k in (0, 1, 2):
        us = sorted((u for u in units if u[3] == k), key=lambda u: -ex[u[0]]); tot = sum(ex[u[0]] for u in us); c = 0
        for u in us:
            if c >= tot * COVER[k]: break
            c += ex[u[0]]; keep.append(u)
    keep = {u[0] for u in keep}
    units = [u for u in units if u[0] in keep]
    if a.check or a.keep:                                                    # the items of the order file at their offsets
        off = {l.split()[0]: int(l.split('@')[1], 16) for l in open(a.o) if ' @' in l and l[0] not in '#+'}
        units = sorted((s, max(z for z, _, _ in v), nm, 2 if s >= blo else 1 if gb <= s < ge else 0) for s, v in at.items() if lo <= s < hi or blo <= s < bhi
                       for nm in [next((k for k in (p + (st + '.o:' if st else '') + n for _, n, st in v for p in (('bss:',) if s >= blo else ('',))) if k in off), None)] if nm)
        units.sort(key=lambda u: (u[3], off[u[2]]))
    r = []; x = lo + 0x100; g = 0                      # behind the startup object (0xE0 bytes)
    for i, (s, sz, n, k) in enumerate(units):
        if k != g: x = blo + 0x5000 if k == 2 else ((x + 31) & ~31) + 0x20; g = k   # 0x20: the marker object dc_gametext_begin; 0x5000: coldsplit.py's page-aligned objects
        if a.check or a.keep: x = off[n] + (blo if k == 2 else lo)
        x = (x + 31) & ~31; slack = i % SLACK == 0 if not a.keep else (off[units[i + 1][2]] - off[n] - sz) // 32 if i + 1 < len(units) and units[i + 1][3] == k else 0; r.append('%x %x %x %s %d %d' % (s, sz, x, n, k, slack)); x += sz + 32 * slack
    if a.pages and not a.check:
        import cold_pages
        run = set()
        for w in a.win: d = open(w + '.trc', 'rb').read(); run.update(s + k for s, n in set(struct.iter_unpack('<II', d[:len(d) & ~7])) if s >> 24 == 0x40 for k in range(0, n, 2))
        pages = cold_pages.Pages(a.elf, sorted(run)); r += pages.units(3)
    td = tempfile.mkdtemp(prefix="ilayout"); atexit.register(shutil.rmtree, td, True); tool = os.path.join(td, 'ilayout'); uf = os.path.join(td, 'units'); open(uf, 'w').write('\n'.join(r) + '\n')
    subprocess.run(['g++', '-O3', '-march=native', '-o', tool, os.path.join(HERE, 'ilayout.cpp')], check=True)
    print('order_text: %d units; bytes: native %d, game %d, .bss %d' % ((len(units),) + tuple(sum(u[1] for u in units if u[3] == k) for k in (0, 1, 2))), flush=True)
    tr = [w + e for w in a.win for e in ('.trc', '.dtr')]
    if a.check: sys.exit(subprocess.run([tool, uf, '0', '1'] + tr, stdout=subprocess.DEVNULL).returncode)
    was = [l.strip()[1:] for l in open(a.o) if l[0] == '+'] if a.keep else None      # --keep: the same small functions in the gaps too
    env = dict(os.environ, ILAYOUT_SAMPLE=str(a.sample))
    ps = [subprocess.Popen(['nice', '-n', '10', tool, uf, str(a.seconds), str(k + 1)] + tr, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True, env=env) for k in range(a.seeds)]
    best = None
    for p in ps:
        out, err = p.communicate(); sys.stderr.write(err); m = float(re.search(r'cost \S+ -> (\d+)', err.split('seed')[1]).group(1))
        if best is None or m < best[0]: best = (m, out)
    with open(a.o, 'w') as f:
        f.write('# Written by tools/prof/order_text.py: hot resident functions and .bss objects in cache placement order (read by\n'
                '# tests/mem/coldsplit.py --textorder). FILE.o:NAME = a static of that object,\n'
                '# @ = offset in the section (kept while the items in front fit), + = small function that fills the gap in front of the next item. Regenerate: docs/SH4_PERF.md "Cache simulator".\n')
        found = collections.defaultdict(list)
        for l in best[1].splitlines():
            k, n, x = l.split()
            if int(k) > 2: found[int(k)].append(n); continue
            f.write('%s @%x\n' % (n, int(x, 16) - (blo if k == '2' else lo)))
    fill(a.o, a.elf, was)
    if a.pages: pages.write(found, a.pages)
    print('order_text: %s written; all windows, all slices:' % a.o, flush=True)
    subprocess.run([sys.executable, os.path.abspath(__file__), a.elf] + spec + ['-o', a.o, '--check'])


if __name__ == '__main__':
    main()
