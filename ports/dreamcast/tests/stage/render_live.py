#!/usr/bin/env python3
"""Picture liveness of a stage run (tools/gates.sh n3c, frame skip Auto): between the pad marks bench:run_start and
bench:run_end the presented picture must change (frames.csv 'changed'), every run_*.png must be a rendered scene, not
a flat fill, and they must not all be the same picture (b57 dist bug: frame skip presented only the skipped frames'
clears, a frozen flat clear colour: 12 colours per PNG). The change count alone does not separate the two (a heavy
stage at N = 8 presents ~1 picture per 1-2 s; the broken run still had ~15 changes per 1800 fields), so it is a floor
on the pictures that are surely the game's, with a limit on how long it may stand still (bench.picture_life).
GS-PVR reports (non-NOSTATS builds) give the skipped-frame count, printed so a gate shows that skip was exercised.
usage: render_live.py RUN_DIR [--min-changed N] [--min-colours N] [--window F0 F1]   exit 0 = live
  --window: these fields in place of the marks (a run without them, e.g. tests/input/game/vis_chip_tut.pad)"""
import os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from bench import memtrace, picture_life
from sweep_check import frames

def main(a):
    if not a or a[0] in ('-h', '--help'): print(__doc__); return 2
    d, mc, mcol = a[0], 8, 256
    if '--min-changed' in a: mc = int(a[a.index('--min-changed') + 1])
    if '--min-colours' in a: mcol = int(a[a.index('--min-colours') + 1])
    marks = {}
    for l in open(os.path.join(d, 'input.log'), errors='replace'):
        m = re.match(r'field (\d+) mark (bench:run_start|bench:run_end)', l)
        if m: marks[m.group(2)] = int(m.group(1))
    if '--window' in a:
        i = a.index('--window'); marks = {'bench:run_start': int(a[i + 1]), 'bench:run_end': int(a[i + 2])}
    if 'bench:run_start' not in marks: print('RENDER FAIL: no bench:run_start mark'); return 1
    rows = frames(d)
    if not rows: print('RENDER FAIL: no frames.csv rows'); return 1
    f0, f1 = marks['bench:run_start'], marks.get('bench:run_end', rows[-1][0] + 1)   # (a wall-cut run: to its end)
    life = picture_life(rows, memtrace(d), f0, f1, mc); ch = life['changed']
    bad, pics = [], set()
    try:
        from PIL import Image
        for n in sorted(x for x in os.listdir(d) if re.fullmatch(r'run_\d+s\.png', x)):
            im = Image.open(os.path.join(d, n)).convert('RGB'); c = im.getcolors(1 << 20)
            print('%s: %d colours' % (n, len(c)))
            pics.add(im.tobytes())
            if len(c) < mcol: bad.append('%s %d colours' % (n, len(c)))
        if len(pics) == 1 and len([x for x in os.listdir(d) if re.fullmatch(r'run_\d+s\.png', x)]) > 1: bad.append('all run PNGs the same picture')
    except ImportError: print('render_live: no PIL, PNG check skipped')
    sk = [int(x) for x in re.findall(r'empty flips \d+, skipped (\d+)', open(os.path.join(d, 'serial.txt'), errors='replace').read())]
    print('fields %d..%d: %d changed pictures, %d surely the game\'s, longest stand-still %d fields; skipped game frames %s' % (
        f0, f1, ch, life['game_pictures'], life['still_fields'], sk[-1] if sk else 'n/a (NOSTATS)'))
    if life['frozen'] or bad:
        print('RENDER FAIL: ' + '; '.join((['FROZEN: ' + life['frozen']] if life['frozen'] else []) + (['flat / same PNGs: ' + ', '.join(bad)] if bad else []))); return 1
    print('RENDER OK'); return 0

if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
