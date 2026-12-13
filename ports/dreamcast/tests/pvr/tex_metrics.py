#!/usr/bin/env python3
"""Texture cost metrics of a tests/stage/*.pad run (texture diet A/B; docs/PVR.md "Texture diet").

usage: tex_metrics.py RUN_DIR [RUN_DIR ...]
Window = bench:run_start .. bench:run_end (input.log marks; serial_fields.txt maps serial lines to fields); the
cumulative GS-PVR counters are differenced between the last stat line at or before the window start and the last one
inside it. Per run: VRAM tex (at window end, peak), native texture loads into VRAM (dma + sq count, bytes, CPU us) per
GS frame, native-leaf identification + preload time (pvn us) per frame, reuse bytes per frame, anon store / restore
rates (mean of the 'anon: rate' lines inside the window), zram restore rate, and the stage-load allocations (HEAP_ALLOC
lines between bench:load_start and bench:loaded; the file buffers of the stage entries dominate)."""
import os, re, sys

def marks(d):
    m = {}
    for line in open(os.path.join(d, 'input.log'), errors='replace'):
        r = re.match(r'field (\d+) mark (bench:\S+)', line)
        if r and r.group(2) not in m: m[r.group(2)] = int(r.group(1))
    return m

def lines(d):
    """[(field, text)] of serial lines (serial_fields.txt: 'field<TAB>line' or 'field line')"""
    p = os.path.join(d, 'serial_fields.txt'); out = []
    if os.path.exists(p):
        for l in open(p, errors='replace'):
            r = re.match(r'(\d+)[\t ](.*)', l.rstrip('\n'))
            if r: out.append((int(r.group(1)), r.group(2)))
    return out

def num(pat, s, k=1, f=int):
    r = re.search(pat, s); return f(r.group(k)) if r else None

def report(d):
    m = marks(d); L = lines(d)
    a, b = m.get('bench:run_start'), m.get('bench:run_end')
    la, lb = m.get('bench:load_start'), m.get('bench:loaded')
    if a is None or b is None: return '%s: no run window' % d
    gs = [(f, s) for f, s in L if s.startswith('GS-PVR: frames')]
    g0 = [x for x in gs if x[0] <= a]; g1 = [x for x in gs if a < x[0] <= b]
    out = ['%s: run fields %d..%d' % (d, a, b)]
    if g0 and g1:
        s0, s1 = g0[-1][1], g1[-1][1]
        def dv(pat, k=1): return num(pat, s1, k) - num(pat, s0, k)
        fr = dv(r'frames (\d+)')
        nld = dv(r'dma (\d+) sq') + dv(r'sq (\d+) \(')
        ub, uus = dv(r'sq \d+ \((\d+) B, (\d+) us\)'), dv(r'sq \d+ \((\d+) B, (\d+) us\)', 2)
        pus = dv(r'pvn \d+ \(\d+ B, (\d+) us\)'); rb = dv(r'reuse \d+ \((\d+) B\)')
        out.append('  GS frames %d | VRAM tex end %d B (peak %d), free %d | loads %d = %.2f/frame, %d B = %.0f B/frame, %.0f us/frame'
                   % (fr, num(r'VRAM tex (\d+)', s1), num(r'VRAM tex \d+ \(peak (\d+)\)', s1), num(r'free (\d+) \|', s1),
                      nld, nld / max(fr, 1), ub, ub / max(fr, 1), uus / max(fr, 1)))
        out.append('  native-leaf path %.0f us/frame (pvn), reuse %.0f B/frame, park %s B, VRAM peak over run lines %d B'
                   % (pus / max(fr, 1), rb / max(fr, 1), num(r'park (\d+)', s1), max(num(r'VRAM tex (\d+)', s) for f, s in g1)))
    an = [s for f, s in L if a < f <= b and s.startswith('anon: rate')]
    if an:
        st = [num(r'rate st (\d+) rs', s) for s in an]; rs = [num(r'rs (\d+) drop', s) for s in an]
        cpu = [num(r'cpu (\d+) ms/s', s) for s in an]
        out.append('  anon (%d lines): store %.1f/s restore %.1f/s cpu %.0f ms/s' % (len(an), sum(st) / len(st), sum(rs) / len(rs), sum(cpu) / len(cpu)))
    zr = [s for f, s in L if a < f <= b and 'zram: rate' in s]
    if zr:
        rr = [num(r'restore (\d+)/s', s) for s in zr]; sr = [num(r'store (\d+)/s', s) for s in zr]
        out.append('  zram (%d lines): store %.1f/s restore %.1f/s' % (len(zr), sum(sr) / len(sr), sum(rr) / len(rr)))
    if la is not None:   # stage-load allocations (file buffers dominate: func_000D4810 / func_000D6690 / TextureArchive)
        hb = [(r.group(1), int(r.group(2), 16)) for f, x in L if la <= f <= (lb or b)
              for r in [re.match(r'HEAP_ALLOC (\w+) 0x([0-9A-Fa-f]+)', x)] if r and r.group(1) != 'STATIC']
        big = [x for x in hb if x[1] >= 65536]
        out.append('  load allocations: %d, %d B (>= 64 KiB: %d, %d B; by heap %s)' % (len(hb), sum(x[1] for x in hb), len(big),
                   sum(x[1] for x in big), ', '.join('%s %d' % (k, sum(x[1] for x in big if x[0] == k)) for k in sorted({x[0] for x in big}))))
    misses = sum(1 for f, s in L if 'PVRTEX MISS' in s)
    fails = [s for f, s in L if 'FAULT' in s or 'FATAL' in s]
    out.append('  PVRTEX MISS lines %d, FAULT/FATAL lines %d' % (misses, len(fails)))
    return '\n'.join(out)

if __name__ == '__main__':
    if len(sys.argv) < 2: sys.exit(__doc__)
    for d in sys.argv[1:]: print(report(d))
