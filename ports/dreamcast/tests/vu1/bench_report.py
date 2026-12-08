#!/usr/bin/env python3
"""VU1 SH-4 benchmark report (tests/vu1/vu1bench.c serial output).
  bench_report.py --units build-vu1/units.txt --serial A.txt [--serial B.txt] [--objs DIR_A [--objs DIR_B]] [--top N]
Per chunk (the chunk containing the entry pc): cases, vertices, ns total (min of reps, emulator time), ns/vertex,
on-target check failures; with two serial files a per-chunk A/B time ratio; with object dirs the per-chunk .text size
(sh-elf-nm -S, function vu1c_<id>)."""
import argparse, collections, os, re, subprocess


def units(path):
    U = {}; cur = None
    for line in open(path):
        t = line.split()
        if not t: continue
        if t[0] == 'U': cur = int(t[4]); U[cur] = []
        elif t[0] == 'C': U[cur].append((t[1], int(t[2]), int(t[3])))
    return U


def serial(path):
    R = []; info = {}
    for line in open(path, errors='replace'):
        m = re.match(r'VUB: (\d+) (\d+) (\d+) (\d+) (\d+) ([RrMmKk]{3})', line)
        if m:
            R.append(tuple(int(x) for x in m.groups()[:5]) + (m.group(6),))
        elif line.startswith('VUB: '):
            info.setdefault('lines', []).append(line.strip())
    return R, info


def sizes(d):
    S = {}
    if not d: return S
    for f in sorted(os.listdir(d)):
        if not f.endswith('.o'): continue
        out = subprocess.run(['sh-elf-nm', '-S', os.path.join(d, f)], capture_output=True, text=True).stdout
        for line in out.splitlines():
            t = line.split()
            if len(t) == 4 and t[3].startswith('vu1c_'):
                S[t[3][5:]] = int(t[1], 16)
    return S


def per_chunk(U, R):
    C = collections.defaultdict(lambda: [0, 0, 0, 0, 0])   # cases, verts, ns, kqwc, bad
    for unit, entry, ns, nv, kq, ok in R:
        cid = next((c for c, a, n in U.get(unit, []) if a <= entry < a + n), '?')
        e = C[cid]; e[0] += 1; e[1] += nv; e[2] += ns; e[3] += kq; e[4] += ok != 'RMK'
    return C


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--units', required=True)
    ap.add_argument('--serial', action='append', required=True)
    ap.add_argument('--objs', action='append', default=[])
    ap.add_argument('--top', type=int, default=25)
    a = ap.parse_args()
    U = units(a.units)
    runs = [serial(s) for s in a.serial]
    Cs = [per_chunk(U, r) for r, _ in runs]
    Ss = [sizes(d) for d in a.objs]
    for (r, info), s in zip(runs, a.serial):
        tot_ns = sum(x[2] for x in r); tot_v = sum(x[3] for x in r); bad = sum(x[5] != 'RMK' for x in r)
        print('%s: %d cases, check failures %d, total %.1f ms, %d vertices, %.0f ns/vertex overall' % (s, len(r), bad, tot_ns / 1e6, tot_v, tot_ns / max(tot_v, 1)))
        for l in info.get('lines', []):
            if 'calib' in l or 'done' in l: print('  ' + l)
    if Ss:
        for d, S in zip(a.objs, Ss): print('%s: %d chunk functions, %d bytes .text' % (d, len(S), sum(S.values())))
    C = Cs[0]
    rows = sorted(((v[2], k) for k, v in C.items()), reverse=True)
    hdr = '%-9s %5s %7s %10s %8s %5s' % ('chunk', 'cases', 'verts', 'ns', 'ns/vert', 'bad')
    if len(Cs) > 1: hdr += ' %10s %6s' % ('ns(B)', 'B/A')
    for i in range(len(Ss)): hdr += ' %8s' % ('size%c' % 'AB'[i])
    print('\nchunks by total time (top %d):' % a.top); print(hdr)
    for ns, k in rows[:a.top]:
        v = C[k]
        line = '%-9s %5d %7d %10d %8s %5d' % (k, v[0], v[1], v[2], ('%.0f' % (v[2] / v[1])) if v[1] else '-', v[4])
        if len(Cs) > 1:
            b = Cs[1].get(k, [0, 0, 0, 0, 0]); line += ' %10d %6.3f' % (b[2], b[2] / v[2] if v[2] else 0)
        for S in Ss: line += ' %8d' % S.get(k, 0)
        print(line)
    if len(Cs) > 1:
        ta = sum(v[2] for v in C.values()); tb = sum(v[2] for v in Cs[1].values())
        print('\ntotal time B/A %.3f' % (tb / ta if ta else 0))
    if len(Ss) > 1:
        sa = sum(Ss[0].values()); sb = sum(Ss[1].values())
        print('total size B/A %.3f (%d -> %d bytes)' % (sb / sa if sa else 0, sa, sb))


if __name__ == '__main__':
    main()
