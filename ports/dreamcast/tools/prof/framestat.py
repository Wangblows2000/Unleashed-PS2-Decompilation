#!/usr/bin/env python3
"""Frame time per script phase of a tools/input/run_script.py run (frames.csv + input.log), for before/after numbers.

usage: framestat.py RUN_DIR [RUN_DIR2 ...] [--skip N] [--range A-B]

A phase runs from one `mark TEXT` of the pad script (not the automatic `file.pad:LINE` marks) to the next. The game
frame rate is counted from frames.csv's `changed` column (the presented picture differs from the previous field): game
frames per phase = changed fields, ms/frame = fields * 1000 / 59.94 / changed. Static pictures (dialogs, fades) count
as fewer frames, so compare the same phase across runs, not phases with each other. --skip N drops the first N fields
of each phase (load / transition). --range A-B: one extra row for fields A..B. With several RUN_DIRs the phases are
listed side by side (same script).
"""
import csv, os, re, sys

FIELD_MS = 1000.0 / 59.94


def load(run):
    ch = {}
    with open(os.path.join(run, 'frames.csv')) as f:
        for r in csv.DictReader(f):
            ch[int(r['field'])] = int(r['changed'])
    marks = []
    for ln in open(os.path.join(run, 'input.log')):
        m = re.match(r'field (\d+) mark (.*)$', ln.rstrip('\n'))
        if m and not re.search(r'\.pad:\d+$', m.group(2)):
            marks.append((int(m.group(1)), m.group(2)))
    return ch, marks


def stat(ch, a, b):
    n = sum(1 for f in range(a, b) if f in ch)
    c = sum(ch.get(f, 0) for f in range(a, b))
    return n, c, (n * FIELD_MS / c if c else 0.0)


def main():
    args = sys.argv[1:]
    skip = int(args[args.index('--skip') + 1]) if '--skip' in args else 0
    rng = args[args.index('--range') + 1] if '--range' in args else ''
    runs = [x for i, x in enumerate(args) if not x.startswith('--') and (i == 0 or args[i - 1] not in ('--skip', '--range'))]
    data = [load(r) for r in runs]
    print('%-58s' % 'phase' + ''.join('  %-30s' % os.path.basename(os.path.normpath(r))[:30] for r in runs))
    nph = max(len(m) for _, m in data)
    for i in range(nph):
        label = next((m[i][1] for _, m in data if i < len(m)), '?')
        cells = []
        for ch, m in data:
            if i >= len(m):
                cells.append('  %-30s' % '-'); continue
            a = m[i][0] + skip
            b = m[i + 1][0] if i + 1 < len(m) else max(ch) + 1
            n, c, ms = stat(ch, a, b) if b > a else (0, 0, 0.0)
            cells.append('  %-30s' % ('f%d +%d: %d fr %.1f ms' % (a, n, c, ms)))
        print('%-58s' % label[:58] + ''.join(cells))
    if rng:
        lo, hi = (int(x) for x in rng.split('-'))
        print('%-58s' % ('fields %d-%d' % (lo, hi)) + ''.join('  %-30s' % ('%d fr %.1f ms' % stat(ch, lo, hi)[1:])
                                                             for ch, _ in data))


if __name__ == '__main__':
    main()
