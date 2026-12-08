#!/usr/bin/env python3
"""Coverage report from a game run: executed translated functions and bytes per origin.

usage: covreport.py SERIAL.txt COV.tsv [--boot N] [--hot OUT.txt]
  SERIAL.txt: flycast serial log with "COV <seq> <addr>..." lines (tests/mem/cov.c)
  COV.tsv:    covpatch.py output (index, addr, size, origin, name) = the patched function set
  --boot N:   which boot in the log (KOS banner count, 1-based; default 1)
  --hot OUT:  write executed function names (one per line, first-execution order) = hot set for linker placement
"""
import sys, re, collections

def main():
    a = sys.argv[1:]
    boot, hot = 1, None
    if '--boot' in a: i = a.index('--boot'); boot = int(a[i + 1]); del a[i:i + 2]
    if '--hot' in a: i = a.index('--hot'); hot = a[i + 1]; del a[i:i + 2]
    serial, covtsv = a
    funcs = {}
    for l in open(covtsv):
        p = l.rstrip('\n').split('\t')
        funcs[int(p[1], 16)] = (int(p[2]), p[3], p[4])
    seen, order, b = set(), [], 0
    for l in open(serial, errors='replace'):
        if l.startswith('KallistiOS v'): b += 1; continue
        if b != boot or not l.startswith('COV '): continue
        for w in l.split()[2:]:
            if re.fullmatch(r'[0-9a-f]{8}', w):
                x = int(w, 16)
                if x not in seen: seen.add(x); order.append(x)
    tot = collections.defaultdict(lambda: [0, 0]); ex = collections.defaultdict(lambda: [0, 0])
    for addr, (sz, org, _n) in funcs.items():
        g = org.split('/')[0]
        tot[g][0] += 1; tot[g][1] += sz
    unknown = 0
    for addr in order:
        if addr not in funcs: unknown += 1; continue
        sz, org, _n = funcs[addr]
        g = org.split('/')[0]
        ex[g][0] += 1; ex[g][1] += sz
    print('%-28s %8s %11s %8s %11s %6s' % ('origin', 'funcs', 'bytes', 'exec', 'exec_bytes', 'pct_b'))
    T = [0, 0]; E = [0, 0]
    for g in sorted(tot, key=lambda g: -tot[g][1]):
        t, e = tot[g], ex[g]
        T[0] += t[0]; T[1] += t[1]; E[0] += e[0]; E[1] += e[1]
        print('%-28s %8d %11d %8d %11d %5.1f%%' % (g, t[0], t[1], e[0], e[1], 100.0 * e[1] / max(t[1], 1)))
    print('%-28s %8d %11d %8d %11d %5.1f%%' % ('TOTAL', T[0], T[1], E[0], E[1], 100.0 * E[1] / max(T[1], 1)))
    print('hits %d, not in table %d' % (len(order), unknown))
    if hot:
        with open(hot, 'w') as f:
            for addr in order:
                if addr in funcs: f.write(funcs[addr][2] + '\n')

if __name__ == '__main__':
    main()
