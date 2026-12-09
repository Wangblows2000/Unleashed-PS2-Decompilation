#!/usr/bin/env python3
"""Compare two pvrtest_scan runs (tests/pvr/pvrtest_scan.c): usage check_scan.py RUN_A RUN_B (serial.txt each).
Same backend behaviour = every 'PVRSCAN: frame' digest line and the final digest identical (tables, VRAM state and
lookup results); the workload must have filled the tables (views at VIEW_MAX, DT bindings live, evictions). Prints
the time per IMAGE upload start and per view_get of both runs (emulator numbers)."""
import re, sys

def load(d):
    s = open(d + '/serial.txt', errors='replace').read()
    fr = re.findall(r'PVRSCAN: frame (\d+) digest (\w+) lookups (\w+) \| views (\d+) dt (\d+) uploads (\d+)', s)
    done = re.search(r'PVRSCAN: done digest (\w+) lookups (\w+)', s)
    tm = re.search(r'PVRSCAN: time: upload start (\d+) x (\d+) ns, view_get (\d+) x (\d+) ns', s)
    lk = re.search(r'PVRSCAN: lookups .*', s)
    return fr, done and done.groups(), tm and tuple(map(int, tm.groups())), lk and lk.group(0)

a, b = load(sys.argv[1]), load(sys.argv[2])
fail = 0
for n, (x, y) in enumerate(zip(a[0], b[0])):
    same = x[:3] == y[:3]
    fail += not same
    print('%-4s frame %3s  A %s %s  B %s %s  | views %s dt %s uploads %s' % ('ok' if same else 'DIFF', x[0], x[1], x[2], y[1], y[2],
                                                                            x[3], x[4], x[5]))
full = bool(a[0]) and max(int(x[3]) for x in a[0]) >= 384 and max(int(x[4]) for x in a[0]) > 0
ok = len(a[0]) == len(b[0]) == 12 and a[1] is not None and a[1] == b[1] and full
fail += not ok
print('%-4s final A %s B %s, %d / %d digest lines, tables full %s' % ('ok' if ok else 'FAIL', a[1], b[1], len(a[0]), len(b[0]), full))
for name, r in (('A', a), ('B', b)):
    if r[2]: print('     %s: upload start %d x %d ns, view_get %d x %d ns | %s' % ((name,) + r[2] + (r[3],)))
if a[2] and b[2]:
    print('     B / A: upload start %.2fx, view_get %.2fx' % (b[2][1] / max(a[2][1], 1), b[2][3] / max(a[2][3], 1)))
sys.exit(1 if fail else 0)
