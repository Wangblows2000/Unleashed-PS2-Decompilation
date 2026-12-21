#!/usr/bin/env python3
"""Picture liveness of a stage run (tools/gates.sh n3c, frame skip Auto): between the pad marks bench:run_start and
bench:run_end the presented picture must change (frames.csv 'changed') and every run_*.png must be a rendered scene, not
a flat fill (b57 dist bug: skipped frames re-presented a flat clear colour and the screen froze; 12 colours per PNG).
GS-PVR reports (non-NOSTATS builds) give the skipped-frame count, printed so a gate shows that skip was exercised.
usage: render_live.py RUN_DIR [--min-changed N] [--min-colours N]   exit 0 = live"""
import csv, os, re, sys

def main(a):
    if not a or a[0] in ('-h', '--help'): print(__doc__); return 2
    d, mc, mcol = a[0], 30, 256
    if '--min-changed' in a: mc = int(a[a.index('--min-changed') + 1])
    if '--min-colours' in a: mcol = int(a[a.index('--min-colours') + 1])
    marks = {}
    for l in open(os.path.join(d, 'input.log'), errors='replace'):
        m = re.match(r'field (\d+) mark (bench:run_start|bench:run_end)', l)
        if m: marks[m.group(2)] = int(m.group(1))
    if 'bench:run_start' not in marks or 'bench:run_end' not in marks: print('RENDER FAIL: run marks missing'); return 1
    f0, f1 = marks['bench:run_start'], marks['bench:run_end']
    ch = sum(int(r['changed']) for r in csv.DictReader(open(os.path.join(d, 'frames.csv'))) if f0 <= int(r['field']) < f1)
    bad = []
    try:
        from PIL import Image
        for n in sorted(x for x in os.listdir(d) if re.fullmatch(r'run_\d+s\.png', x)):
            c = Image.open(os.path.join(d, n)).convert('RGB').getcolors(1 << 20)
            print('%s: %d colours' % (n, len(c)))
            if len(c) < mcol: bad.append('%s %d colours' % (n, len(c)))
    except ImportError: print('render_live: no PIL, PNG check skipped')
    sk = [int(x) for x in re.findall(r'empty flips \d+, skipped (\d+)', open(os.path.join(d, 'serial.txt'), errors='replace').read())]
    print('fields %d..%d: %d changed pictures; skipped game frames %s' % (f0, f1, ch, sk[-1] if sk else 'n/a (NOSTATS)'))
    if ch < mc or bad:
        print('RENDER FAIL: %d changed pictures in the run (min %d)%s' % (ch, mc, '; flat: ' + ', '.join(bad) if bad else '')); return 1
    print('RENDER OK'); return 0

if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
