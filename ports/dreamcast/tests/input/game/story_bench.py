#!/usr/bin/env python3
"""ms per game update for each scene of a story pad run (docs/STORY_PATH.md).

usage: story_bench.py RUN_DIR
Scenes are the spans between `mark scene:` / `mark story:` lines of input.log. For each span with >= 2 BENCH lines
(PROF builds: `BENCH u=<updates> t=<ms>` every 60 game updates, src/pvr/dc_gfx_policy.c) it prints updates, emulated
ms per update (delta t / delta u) and the game mode at the span start. Emulated (Flycast) time."""
import os, re, sys


def main(d):
    marks = []
    for line in open(os.path.join(d, 'input.log'), errors='replace'):
        m = re.match(r'field (\d+) mark ((?:scene|story|bench|pause|vmu)\S*:? .*)', line)
        if m: marks.append((int(m.group(1)), m.group(2).strip()))
    bench = []
    p = os.path.join(d, 'serial_fields.txt')
    for line in open(p, errors='replace'):
        m = re.match(r'(\d+)\tBENCH u=(\d+) t=(\d+)', line)
        if m: bench.append(tuple(int(x) for x in m.groups()))
    end = bench[-1][0] + 1 if bench else 0
    spans = [(f, marks[i + 1][0] if i + 1 < len(marks) else end, t) for i, (f, t) in enumerate(marks)]
    for f0, f1, t in spans:
        b = [x for x in bench if f0 <= x[0] < f1]
        if len(b) < 2: print('%7d-%-7d %-50s  -' % (f0, f1, t[:50])); continue
        du, dt = b[-1][1] - b[0][1], b[-1][2] - b[0][2]
        print('%7d-%-7d %-50s  %6d updates  %6.1f ms/update' % (f0, f1, t[:50], du, dt / du))


if __name__ == '__main__':
    main(sys.argv[1])
