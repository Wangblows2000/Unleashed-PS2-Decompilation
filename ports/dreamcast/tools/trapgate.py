#!/usr/bin/env python3
"""Linkage gate (docs/PERF_RESCUE.md): gamelink unresolved symbols / trap stubs + `GAME: MISSING` lines of a serial log.
usage: trapgate.py TAG [--build DIR | --log DECK_BUILD_LOG] [--serial SERIAL_LOG] [--out build-gate]
  --build DIR  port root (or its build/ dir); reads build/game/report.txt (`missing`, `fail` rows) and stubs.c (trap("X") stubs)
  --log FILE   a Deck/laptop build log: `missing X` / `fail X` rows and gamelink's `missing N` summary
  --serial F   serial log: counts `GAME: MISSING <sym>` lines (distinct symbols listed too)
Writes <out>/<TAG>.txt (sorted `trap X` / `fail X` / `serial X` lines + counts), diffs it against the previous file in
<out> (newest by mtime, other tag), prints the diff. Exit 1 if any count increased or a symbol appeared; 0 otherwise."""
import argparse, os, re, sys
ap = argparse.ArgumentParser()
ap.add_argument('tag'); ap.add_argument('--build'); ap.add_argument('--log'); ap.add_argument('--serial'); ap.add_argument('--out', default='build-gate')
a = ap.parse_args()
trap, fail, ser = set(), set(), []
def rows(lines):
    for l in lines:
        m = re.match(r'^missing (\S+)$', l.strip())
        if m: trap.add(m.group(1)); continue
        m = re.match(r'^fail (\S+)', l.strip())
        if m: fail.add(m.group(1))
if a.build:
    b = a.build
    g = os.path.join(b, 'build', 'game') if os.path.isdir(os.path.join(b, 'build', 'game')) else os.path.join(b, 'game') if os.path.isdir(os.path.join(b, 'game')) else b
    rp = os.path.join(g, 'report.txt')
    if os.path.exists(rp): rows(open(rp, errors='replace'))
    sp = os.path.join(g, 'stubs.c')
    if os.path.exists(sp):
        for m in re.finditer(r'\btrap\("([^"]+)"\)', open(sp, errors='replace').read()): trap.add(m.group(1))
if a.log: rows(open(a.log, errors='replace'))
if a.serial:
    for l in open(a.serial, errors='replace'):
        m = re.search(r'GAME: MISSING (\S+)', l)
        if m: ser.append(m.group(1))
if not (a.build or a.log): sys.exit('trapgate: need --build or --log')
out = ['trap_stubs %d' % len(trap), 'compile_fail %d' % len(fail), 'serial_missing_lines %d' % len(ser)]
out += ['trap ' + s for s in sorted(trap)] + ['fail ' + s for s in sorted(fail)] + ['serial ' + s for s in sorted(set(ser))]
os.makedirs(a.out, exist_ok=True)
prev = sorted((os.path.join(a.out, f) for f in os.listdir(a.out) if f.endswith('.txt') and f != a.tag + '.txt'), key=os.path.getmtime)
new = os.path.join(a.out, a.tag + '.txt')
open(new, 'w').write('\n'.join(out) + '\n')
print('\n'.join(out[:3]))
if not prev: print('no previous gate file'); sys.exit(0)
p = prev[-1]; old = open(p).read().split('\n'); oc = {l.split()[0]: int(l.split()[1]) for l in old[:3] if len(l.split()) == 2}
bad = False
for k, v in zip(('trap_stubs', 'compile_fail', 'serial_missing_lines'), (len(trap), len(fail), len(ser))):
    if k in oc and v > oc[k]: bad = True
oldset, newset = {l for l in old[3:] if l}, set(out[3:])
for l in sorted(newset - oldset): print('+ ' + l); bad = True
for l in sorted(oldset - newset): print('- ' + l)
print('vs %s: %s' % (os.path.basename(p), 'INCREASE' if bad else 'ok'))
sys.exit(1 if bad else 0)
