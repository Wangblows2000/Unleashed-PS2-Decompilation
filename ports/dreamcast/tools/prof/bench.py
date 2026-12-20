#!/usr/bin/env python3
r"""ms per game update by fixed update range, from the `BENCH u=<updates since boot> t=<emulated ms> fs=<N>` serial lines
that PROF builds print every 60 game updates (src/pvr/dc_gfx_policy.c; docs/PERF_RESCUE.md metric).
usage: bench.py SERIAL [SERIAL2] [--input-log input.log] [--origin-field F | --origin-t MS | --origin-u U] [--step 300] [--countdown-fields 300]
Origin (u = 0): the first sample at or after emulated time T0, where T0 = --origin-t, or (default) the serial line
`AICA-ADXT: AIXP ADX\STG_S/<stage>.AIX go t=<ms> ms` (stage music start = stage loaded) + --countdown-ms (5000), or with
--origin-field / --input-log the harness mark `bench:loaded` field + --countdown-fields at 59.94 fields/s (the KOS timer runs
~9 s ahead of the harness field clock, so this is only approximate), or --origin-u.
Output: per range [k*step, (k+1)*step) the mean ms/update (wall of emulated time / updates); with two serials also the
per-range delta B-A and the ratio. Prints `fs!=1` if frame skip was ever not 1 (the metric requires fs=1)."""
import argparse, re, sys
ap = argparse.ArgumentParser()
ap.add_argument('serial', nargs='+')
ap.add_argument('--input-log'); ap.add_argument('--origin-field', type=float); ap.add_argument('--origin-t', type=float); ap.add_argument('--origin-u', type=int)
ap.add_argument('--countdown-ms', type=float, default=5000); ap.add_argument('--step', type=int, default=300); ap.add_argument('--countdown-fields', type=float, default=300)
a = ap.parse_args()
def load(path):
    pts = []; fsbad = 0
    for l in open(path, errors='replace'):
        m = re.search(r'BENCH u=(\d+) t=(\d+) fs=(\d+)', l)
        if m:
            u, t, fs = map(int, m.groups()); pts.append((u, t))
            if fs != 1: fsbad += 1
    return pts, fsbad
def origin_t(path):
    if a.origin_t is not None: return a.origin_t
    f = a.origin_field
    if f is None and not a.input_log:
        for l in open(path, errors='replace'):
            m = re.search(r'AIXP ADX\\STG_S/\S+\.AIX go t=(\d+) ms', l)
            if m: return float(m.group(1)) + a.countdown_ms
        sys.exit('bench: no stage "AIXP ... go" line; give --origin-t / --origin-u / --input-log')
    if f is None:
        log = a.input_log or (path.rsplit('/', 1)[0] + '/input.log')
        for l in open(log, errors='replace'):
            m = re.match(r'field (\d+) mark bench:loaded', l)
            if m: f = float(m.group(1)); break
        if f is None: sys.exit('bench: no bench:loaded mark; give --origin-field / --origin-t / --origin-u')
    return (f + a.countdown_fields) * 1000.0 / 59.94
def ranges(path):
    pts, fsbad = load(path)
    if not pts: sys.exit('bench: no BENCH lines in ' + path)
    if a.origin_u is not None: o = min(pts, key=lambda p: abs(p[0] - a.origin_u))
    else:
        t0 = origin_t(path); o = next((p for p in pts if p[1] >= t0), None)
        if o is None: sys.exit('bench: run ends before the origin (t=%.0f ms; last sample t=%d)' % (t0, pts[-1][1]))
    rel = [(u - o[0], t - o[1]) for u, t in pts if u >= o[0]]
    res = {}
    k = 0
    while True:
        lo, hi = k * a.step, (k + 1) * a.step
        a0 = next((p for p in rel if p[0] >= lo), None); a1 = next((p for p in rel if p[0] >= hi), None)
        if not a0 or not a1: break
        res[k] = (a1[1] - a0[1]) / float(a1[0] - a0[0]); k += 1
    return res, fsbad, o
out = [ranges(p) for p in a.serial]
for (r, fsbad, o), p in zip(out, a.serial): print('%s: origin u=%d t=%d ms; %d ranges of %d updates; %s' % (p, o[0], o[1], len(r), a.step, 'fs=1 throughout' if not fsbad else 'fs!=1 in %d samples' % fsbad))
n = max(len(r) for r, _, _ in out)
print('range(updates)   ' + '   '.join('%10s' % ('A' if i == 0 else 'B') for i in range(len(out))) + ('     B-A   B/A' if len(out) == 2 else ''))
for k in range(n):
    vs = [r.get(k) for r, _, _ in out]
    line = '[%5d,%5d)  ' % (k * a.step, (k + 1) * a.step) + '   '.join('%8.1f ms' % v if v is not None else '%10s' % '-' for v in vs)
    if len(vs) == 2 and None not in vs: line += '   %+7.1f  %.2f' % (vs[1] - vs[0], vs[1] / vs[0])
    print(line)
for (r, _, _), p in zip(out, a.serial):
    if r: print('mean(all ranges) %s: %.1f ms/update' % (p, sum(r.values()) / len(r)))
