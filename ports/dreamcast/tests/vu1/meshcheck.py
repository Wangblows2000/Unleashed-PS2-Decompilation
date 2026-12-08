#!/usr/bin/env python3
"""Real-mesh corpus: SH-4 run vs host translation, and the per-mesh table.  TEST ONLY.

  meshcheck.py GIF.bin SERIAL [--md] [--native exact|tol]
GIF.bin  host GIF output of the translation (meshrun -g; equal to the reference interpreter's, meshrun exit 0)
SERIAL   flycast serial of meshview_<n>.elf ("MESHVIEW: mesh ..." lines: FNV-1a of the GIF words of one kick)
Exit 1 when any mesh's SH-4 GIF hash or qword count differs from the host's, or a mesh line is missing.
--md prints the per-mesh table (docs/VU1.md "Mesh corpus") grouped by model.
--native: the line's native-kernel fields (dc_vu1_native.c).  exact: native GIF hash must equal the host's (scalar
build); tol: report only (FTRV build: the GIF compare totals line gives the error bounds).  Prints ns/vertex per
VU1 program, translated vs native (--md: as a table).
"""
import argparse, re, struct, sys, collections

LINE = re.compile(r'MESHVIEW: mesh (\d+) (\S+) chunk (\w+) k (\w+) nv (\d+) nb (\d+) \| kick (\d+) us (\d+) ns/v calls (\d+) '
                  r'miss (\d+) unk (\d+) gif (\d+) qw (\d+) kicks hash (\w+)'
                  r'(?: \| native (\d+) us (\d+) ns/v batches (\d+) fallback (\d+) hash (\w+) \| diff words (\d+) struct (\d+))?')


def host(gif):
    b = open(gif, 'rb').read(); o = 0
    h = collections.defaultdict(lambda: 2166136261); q = collections.Counter()
    while o + 8 <= len(b):
        mi, qwc = struct.unpack_from('<2I', b, o); o += 8
        x = h[mi]
        for w in struct.unpack_from('<%dI' % (4 * qwc), b, o): x = ((x ^ w) * 16777619) & 0xFFFFFFFF
        h[mi] = x; q[mi] += qwc; o += 16 * qwc
    return h, q


def main():
    ap = argparse.ArgumentParser(); ap.add_argument('gif'); ap.add_argument('serial'); ap.add_argument('--md', action='store_true')
    ap.add_argument('--native', choices=('exact', 'tol'))
    a = ap.parse_args()
    h, q = host(a.gif)
    rows = [LINE.search(l) for l in open(a.serial, errors='replace')]
    rows = [r for r in rows if r]
    bad = 0; seen = set()
    for r in rows:
        mi = int(r.group(1)); seen.add(mi)
        sh, sq = int(r.group(14), 16), int(r.group(12))
        if sh != h[mi] or sq != q[mi]:
            bad += 1; print('MISMATCH mesh %d %s: sh4 %08x/%d qw host %08x/%d qw' % (mi, r.group(2), sh, sq, h[mi], q[mi]))
        if a.native and r.group(15) is None:
            bad += 1; print('NO NATIVE FIELDS mesh %d' % mi)
        elif a.native == 'exact' and int(r.group(19), 16) != h[mi]:
            bad += 1; print('NATIVE MISMATCH mesh %d %s: native %s host %08x' % (mi, r.group(2), r.group(19), h[mi]))
        elif a.native and int(r.group(21)):
            bad += 1; print('NATIVE STRUCTURAL mesh %d %s: %s' % (mi, r.group(2), r.group(21)))
    missing = sorted(set(h) - seen)
    for mi in missing: print('MISSING mesh %d' % mi)
    tot = collections.OrderedDict()
    for r in rows:
        model = r.group(2).split('#')[0]
        t = tot.setdefault(model, [0, 0, 0, 0, 0, set(), 0])
        t[0] += 1; t[1] += int(r.group(5)); t[2] += int(r.group(7)); t[3] += int(r.group(9)); t[4] += int(r.group(10))
        t[5].add(r.group(3)); t[6] += int(r.group(6))
    if a.md:
        print('| model | meshes | vertices | batches | VU1 programs (chunk) | kick us | ns/vertex | chunk calls | dispatch miss |')
        print('|---|---|---|---|---|---|---|---|---|')
        for m, t in tot.items():
            print('| %s | %d | %d | %d | %s | %d | %d | %d | %d |' % (m, t[0], t[1], t[6], ' '.join(sorted(t[5])), t[2],
                                                                    t[2] * 1000 // max(1, t[1]), t[3], t[4]))
        nv = sum(t[1] for t in tot.values()); us = sum(t[2] for t in tot.values())
        print('| **all** | %d | %d | %d | %d | %d | %d | %d | %d |' % (len(rows), nv, sum(t[6] for t in tot.values()),
              len(set().union(*[t[5] for t in tot.values()])), us, us * 1000 // max(1, nv), sum(t[3] for t in tot.values()),
              sum(t[4] for t in tot.values())))
    if a.native:
        pk = collections.OrderedDict()   # program key -> [vertices, translated us, native us, batches, fallbacks, meshes]
        for r in rows:
            if r.group(15) is None: continue
            t = pk.setdefault(r.group(3), [0, 0, 0, 0, 0, 0])
            t[0] += int(r.group(5)); t[1] += int(r.group(7)); t[2] += int(r.group(15)); t[3] += int(r.group(17))
            t[4] += int(r.group(18)); t[5] += 1
        if a.md:
            print('| program (chunk) | meshes | vertices | translated ns/v | native ns/v | speed-up | native batches | fallbacks |')
            print('|---|---|---|---|---|---|---|---|')
        for k, t in pk.items():
            f = (k, t[5], t[0], t[1] * 1000 // max(1, t[0]), t[2] * 1000 // max(1, t[0]), t[1] / max(1, t[2]), t[3], t[4])
            print(('| %s | %d | %d | %d | %d | x%.1f | %d | %d |' if a.md else
                   'program %s: %d meshes %d vertices translated %d ns/v native %d ns/v x%.1f batches %d fallback %d') % f)
    print('meshcheck: %d meshes on SH-4, %d GIF hash/qword mismatches vs host translation, %d missing' % (len(rows), bad, len(missing)))
    return 1 if bad or missing else 0


if __name__ == '__main__':
    sys.exit(main())
