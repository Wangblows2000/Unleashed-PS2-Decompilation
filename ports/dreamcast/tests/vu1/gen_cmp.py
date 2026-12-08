#!/usr/bin/env python3
"""Compare two vu1c.py outputs per chunk function: entry labels (switch cases), scalar-tail labels, C lines, and (with
object dirs) SH-4 .text bytes.
  python3 tests/vu1/gen_cmp.py GEN_A GEN_B [--objs OBJ_A OBJ_B] [--top N]"""
import argparse, collections, os, re, subprocess


def parse(d):
    F = {}
    cur = None
    for f in sorted(os.listdir(d)):
        if not re.match(r'vu[01]_gen_\d+\.c$', f): continue
        for line in open(os.path.join(d, f)):
            m = re.match(r'int vu[01]c_([0-9a-f]+)\(dc_vu1_t \*v, uint32_t pc\) \{', line)
            if m: cur = F.setdefault(m.group(1), collections.Counter()); continue
            if cur is None: continue
            if line.startswith('  case '): cur['entries'] += 1
            elif re.match(r'L\d+_x:;', line): cur['tails'] += 1
            cur['lines'] += 1
            if line.startswith('}'): cur = None
    return F


def sizes(d):
    S = {}
    if not d: return S
    for f in sorted(os.listdir(d)):
        if not f.endswith('.o'): continue
        out = subprocess.run(['sh-elf-nm', '-S', os.path.join(d, f)], capture_output=True, text=True).stdout
        for line in out.splitlines():
            t = line.split()
            if len(t) == 4 and t[3].lstrip('_').startswith(('vu1c_', 'vu0c_')): S[t[3].lstrip('_')[5:]] = int(t[1], 16)
    return S


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('a'); ap.add_argument('b')
    ap.add_argument('--objs', nargs=2, default=None)
    ap.add_argument('--top', type=int, default=12)
    a = ap.parse_args()
    A, B = parse(a.a), parse(a.b)
    SA, SB = (sizes(a.objs[0]), sizes(a.objs[1])) if a.objs else ({}, {})
    keys = sorted(set(A) | set(B))
    tot = collections.Counter()
    for k in keys:
        for f in ('entries', 'tails', 'lines'):
            tot[f + 'A'] += A.get(k, {}).get(f, 0); tot[f + 'B'] += B.get(k, {}).get(f, 0)
    print('functions A %d B %d | entries %d -> %d | scalar tails %d -> %d | C lines %d -> %d' % (
        len(A), len(B), tot['entriesA'], tot['entriesB'], tot['tailsA'], tot['tailsB'], tot['linesA'], tot['linesB']))
    if SA and SB:
        ta, tb = sum(SA.values()), sum(SB.values())
        print('.text A %d B %d (%+d, %+.1f%%)' % (ta, tb, tb - ta, 100.0 * (tb - ta) / ta))
        rows = sorted(((SB.get(k, 0) - SA.get(k, 0), k) for k in keys), reverse=True)
        print('%-9s %8s %8s %8s %6s %6s %6s %6s' % ('chunk', 'bytesA', 'bytesB', 'delta', 'entA', 'entB', 'tailA', 'tailB'))
        for d, k in rows[:a.top]:
            print('%-9s %8d %8d %+8d %6d %6d %6d %6d' % (k, SA.get(k, 0), SB.get(k, 0), d, A.get(k, {}).get('entries', 0),
                                                          B.get(k, {}).get('entries', 0), A.get(k, {}).get('tails', 0), B.get(k, {}).get('tails', 0)))
        # growth attributable to entries: least squares slope of delta bytes on delta entries
        xs = [B.get(k, {}).get('entries', 0) - A.get(k, {}).get('entries', 0) for k in keys]
        ys = [SB.get(k, 0) - SA.get(k, 0) for k in keys]
        n = len(xs); mx = sum(xs) / n; my = sum(ys) / n
        sxx = sum((x - mx) ** 2 for x in xs); sxy = sum((x - mx) * (y - my) for x, y in zip(xs, ys))
        if sxx: print('fit: %.0f bytes per added entry label (+%.0f per function)' % (sxy / sxx, my - sxy / sxx * mx))


if __name__ == '__main__':
    main()
