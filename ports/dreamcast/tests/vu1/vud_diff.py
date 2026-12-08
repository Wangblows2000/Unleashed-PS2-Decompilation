#!/usr/bin/env python3
"""Diff the final-state dumps ("VUD: <record> <field> <words>") of an on-target bench run and the host replay.
  build-vu1/host/vu1bench_host <records...> > host.txt        (tests/vu1/vu1bench.c built for the host)
  python3 tests/vu1/vud_diff.py build-vu1/run_ex/serial.txt host.txt
Per record: differing fields with both values and the float ulp distance of each differing lane."""
import struct, sys


def load(path):
    D = {}
    for line in open(path, errors='replace'):
        t = line.split()
        if len(t) < 4 or t[0] != 'VUD:': continue
        D.setdefault(int(t[1]), {})[t[2]] = t[3:]
    return D


def ulp(a, b):
    def key(x):
        return x if x < 0x80000000 else -(x & 0x7FFFFFFF)
    try:
        return abs(key(int(a, 16)) - key(int(b, 16)))
    except ValueError:
        return None


def f(x):
    try:
        return struct.unpack('<f', struct.pack('<I', int(x, 16)))[0]
    except (ValueError, struct.error):
        return x


def main():
    T, H = load(sys.argv[1]), load(sys.argv[2])
    for r in sorted(T):
        if r not in H: print('record %d: no host dump' % r); continue
        t, h = T[r], H[r]
        keys = sorted(set(t) | set(h), key=lambda k: (k.rstrip('0123456789'), int(''.join(c for c in k if c.isdigit()) or 0)))
        nd = 0
        for k in keys:
            a, b = t.get(k), h.get(k)
            if a == b: continue
            nd += 1
            if nd <= 40:
                if a and b and len(a) == len(b) and k.startswith(('vf', 'mem')):
                    lanes = ['%s:%s/%s(%s ulp, %g vs %g)' % ('xyzw'[i], a[i], b[i], ulp(a[i], b[i]), f(a[i]), f(b[i])) for i in range(4) if a[i] != b[i]]
                    print('record %d %s: %s' % (r, k, ' '.join(lanes)))
                else:
                    print('record %d %s: target %s host %s' % (r, k, a, b))
        print('record %d: %d differing fields' % (r, nd))


if __name__ == '__main__':
    main()
