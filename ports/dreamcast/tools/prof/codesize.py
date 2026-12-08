#!/usr/bin/env python3
"""Code size of a linked game ELF by class (same classes as symbolize.py), largest functions, optional hot list.

usage: codesize.py ELF [--top N] [--hot CSV]     (CSV from symbolize.py --csv: adds bytes per sample for hot functions)
Sizes are ELF symbol sizes (sh-elf-nm -S); bytes not covered by a sized text symbol are reported as 'unsized'.
"""
import argparse, bisect, collections, os, re, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import symbolize as S   # noqa: E402


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('elf'); ap.add_argument('--top', type=int, default=25); ap.add_argument('--hot')
    a = ap.parse_args()
    out = subprocess.run(['sh-elf-size', '-A', a.elf], capture_output=True, text=True).stdout
    text = sum(int(p[1]) for p in (l.split() for l in out.splitlines()) if len(p) >= 3 and p[0].startswith('.text'))
    addrs, info = S.load_syms(a.elf)
    secs = S.load_dwarf(a.elf)
    starts = [s[0] for s in secs]
    m2c = S.load_mips2c(os.path.join(HERE, '../../build/game/mips2c') + ',' + os.path.join(HERE, '../../build/game/bin2asm/asm'))
    libgcc = S.load_libgcc()
    ps2 = S.load_ps2(os.path.join(HERE, '../../../../config/symbols.txt'))

    def cls(name, st):
        i = bisect.bisect_right(starts, st) - 1
        if i >= 0 and st < secs[i][0] + secs[i][1]:
            for rx, c in S.DWARF_CLASSES:
                if re.search(rx, secs[i][2]):
                    return c
        if name.lstrip('_') in libgcc:
            return 'libgcc'
        n = re.sub(r'^__(real|wrap)_', '', name)
        m = re.match(r'func_([0-9A-Fa-f]{8})$', n)
        p2 = int(m.group(1), 16) if m else ps2.get(n)
        if p2 is not None and p2 in m2c:
            return 'mips2c'
        return 'decomp'

    by = collections.Counter(); cnt = collections.Counter(); rows = []
    for st, (sz, name) in zip(addrs, info):
        if not sz:
            continue
        c = cls(name, st)
        by[c] += sz; cnt[c] += 1; rows.append((sz, name, c, st))
    tot = sum(by.values())
    print('.text %d bytes (%.2f MiB); sized text symbols %d bytes, unsized %d' % (text, text / 1048576.0, tot, text - tot))
    for c, n in by.most_common():
        print('  %-10s %9d bytes %6.2f MiB %5.1f%%  %6d functions  avg %d' % (c, n, n / 1048576.0, 100.0 * n / text, cnt[c],
                                                                           n // max(1, cnt[c])))
    rows.sort(reverse=True)
    print('-- largest %d functions' % a.top)
    for sz, name, c, st in rows[:a.top]:
        print('  %8d  %08x  %-9s %s' % (sz, st, c, name))
    if a.hot:
        size = {n: (sz, c) for sz, n, c, st in rows}
        print('-- hot functions (symbolize CSV): bytes')
        for ln in open(a.hot).readlines()[1:]:
            f = ln.split(',')
            name = f[0].strip('"')
            print('  %-28s %-9s %7s bytes  %s%% samples' % (name, size.get(name, (0, '?'))[1], size.get(name, (0,))[0], f[-1].strip()))


if __name__ == '__main__':
    main()
