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
        m = re.match(r'VUB: (\d+) (\d+) (\d+) (\d+) (\d+) ([RrMmKkSs]{3,4})(?: (\d+))?', line)
        if m:
            R.append(tuple(int(x) for x in m.groups()[:5]) + (m.group(6), int(m.group(7) or 0)))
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
            if len(t) == 4 and t[3].lstrip('_').startswith('vu1c_'):
                S[t[3].lstrip('_')[5:]] = int(t[1], 16)
    return S


def per_chunk(U, R):
    C = collections.defaultdict(lambda: [0, 0, 0, 0, 0, 0])   # cases, verts, ns, kqwc, bad, VU pairs
    for unit, entry, ns, nv, kq, ok, pr in R:
        cid = next((c for c, a, n in U.get(unit, []) if a <= entry < a + n), '?')
        e = C[cid]; e[0] += 1; e[1] += nv; e[2] += ns; e[3] += kq; e[4] += ok[:3] != 'RMK'; e[5] += pr
    return C


def vertex_loops(path):
    """chunk id -> pairs per iteration of its vertex loop (innermost backward-branch loop holding a MULAx..MADDw 4x4
    chain; body incl. delay slot), 0 if none."""
    import sys
    sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'tools'))
    from vu1dec import decode_pair
    from vu1flow import BR
    J = __import__('json').load(open(path)); out = {}
    for c in J['chunks']:
        n = c['num']; P = [decode_pair(c['words'][2 * k], c['words'][2 * k + 1]) for k in range(n)]
        chains = [i for i in range(n - 3) if P[i]['up']['op'] == 'mul' and P[i]['up'].get('acc') and P[i]['up'].get('src2') == 'bcx'
                  and P[i + 3]['up']['op'] == 'madd' and not P[i + 3]['up'].get('acc')]
        best = 0
        for j in range(n):
            l = P[j]['lo']
            if l['op'] in BR and l['op'] not in ('jr', 'jalr') and l['imm'] < 0:
                t = j + 1 + l['imm']
                if any(t <= i <= j for i in chains):
                    body = j - t + 2
                    best = body if not best else min(best, body)
        out[c['id']] = best
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--units', required=True)
    ap.add_argument('--serial', action='append', required=True)
    ap.add_argument('--objs', action='append', default=[])
    ap.add_argument('--top', type=int, default=25)
    ap.add_argument('--chunks', default=None, help='chunks.json: add the vertex-loop length and ns per vertex')
    a = ap.parse_args()
    U = units(a.units)
    runs = [serial(s) for s in a.serial]
    Cs = [per_chunk(U, r) for r, _ in runs]
    Ss = [sizes(d) for d in a.objs]
    for (r, info), s in zip(runs, a.serial):
        tot_ns = sum(x[2] for x in r); tot_v = sum(x[3] for x in r); bad = sum(x[5][:3] != 'RMK' for x in r); sbad = sum(x[5][3:] == 's' for x in r); tot_p = sum(x[6] for x in r)
        print('%s: %d cases, check failures %d (control-flow %d), total %.2f ms, %d VU pairs executed -> %.2f ns per VU pair (VU1 itself: 3.4 ns)' % (
            s, len(r), bad, sbad, tot_ns / 1e6, tot_p, tot_ns / max(tot_p, 1)))
        for l in info.get('lines', []):
            if any(k in l for k in ('calib', 'done', 'fpu', 'fmac', 'ftrv')): print('  ' + l)
    if Ss:
        for d, S in zip(a.objs, Ss): print('%s: %d chunk functions, %d bytes .text' % (d, len(S), sum(S.values())))
    C = Cs[0]
    rows = sorted(((v[2], k) for k, v in C.items()), reverse=True)
    hdr = '%-9s %5s %9s %10s %8s %5s' % ('chunk', 'cases', 'VU pairs', 'ns', 'ns/pair', 'bad')
    if len(Cs) > 1: hdr += ' %10s %6s' % ('ns(B)', 'B/A')
    for i in range(len(Ss)): hdr += ' %8s' % ('size%c' % 'AB'[i])
    VL = vertex_loops(a.chunks) if a.chunks else {}
    if VL: hdr += ' %6s %8s' % ('loopP', 'ns/vert')
    print('\nchunks by total time (top %d):' % a.top); print(hdr)
    for ns, k in rows[:a.top]:
        v = C[k]
        line = '%-9s %5d %9d %10d %8s %5d' % (k, v[0], v[5], v[2], ('%.2f' % (v[2] / v[5])) if v[5] else '-', v[4])
        if len(Cs) > 1:
            b = Cs[1].get(k, [0, 0, 0, 0, 0]); line += ' %10d %6.3f' % (b[2], b[2] / v[2] if v[2] else 0)
        for S in Ss: line += ' %8d' % S.get(k, 0)
        if VL:
            lp = VL.get(k, 0); line += ' %6d %8s' % (lp, ('%.0f' % (lp * v[2] / v[5])) if lp and v[5] else '-')
        print(line)
    if len(Cs) > 1:
        ta = sum(v[2] for v in C.values()); tb = sum(v[2] for v in Cs[1].values())
        print('\ntotal time B/A %.3f' % (tb / ta if ta else 0))
    if len(Ss) > 1:
        sa = sum(Ss[0].values()); sb = sum(Ss[1].values())
        print('total size B/A %.3f (%d -> %d bytes)' % (sb / sa if sa else 0, sa, sb))


if __name__ == '__main__':
    main()
