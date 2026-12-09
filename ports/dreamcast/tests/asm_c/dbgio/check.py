#!/usr/bin/env python3
"""check.py SERIAL.txt NLINES: every 'A/B NNNNN CCCCCCCC' line of tests/asm_c/dbgio/dbgio_stress.c present, in order,
with its checksum, nothing else between start and the stress marker, then the idle-flush line and the final marker;
with NTAIL (check.py SERIAL NLINES NTAIL), the abort tail written just before abort() complete."""
import re, sys
txt = open(sys.argv[1], 'rb').read().decode('latin-1').replace('\r', '')
n = int(sys.argv[2])
lines = txt.split('\n')
try:
    s = next(i for i, l in enumerate(lines) if l.startswith('DBGIO start'))
except StopIteration:
    sys.exit('dbgio: no start line')
nxt = {'A': 0, 'B': 0}; bad = []; end = None
for i in range(s + 1, len(lines)):
    l = lines[i]
    if l.startswith('DBGIO stress done'): end = i; break
    if not l: continue
    m = re.fullmatch(r'([AB]) (\d{5}) ([0-9a-f]{8})', l)
    if not m: bad.append(l); continue
    t, k, ck = m.group(1), int(m.group(2)), int(m.group(3), 16)
    if k != nxt[t] or ck != ((k * 2654435761) & 0xffffffff) ^ ord(t): bad.append(l); continue
    nxt[t] += 1
tail = lines[end + 1:] if end is not None else []
idle = [l for l in tail if l.startswith('DBGIO idle flush returned')]
done = any(l.startswith('DBGIO TEST DONE') for l in tail)
print('dbgio: %s; A %d/%d B %d/%d lines, %d damaged/out-of-order, stress marker %s, %s, final marker %s'
      % (lines[s].strip(), nxt['A'], n, nxt['B'], n, len(bad), 'yes' if end is not None else 'MISSING',
         idle[0] if idle else 'idle-flush line MISSING', 'yes' if done else 'MISSING'))
for l in bad[:5]: print('  bad: %r' % l)
ok = nxt['A'] == n and nxt['B'] == n and not bad and end is not None and idle and done
if len(sys.argv) > 3:   # NTAIL: the abort tail (dc_scif builds): T lines 0..NTAIL-1 intact, then the end marker
    nt = int(sys.argv[3]); k = 0; tend = False
    for l in tail:
        if l.startswith('DBGIO TAIL END'): tend = True; break
        m = re.fullmatch(r'T (\d{4}) ([0-9a-f]{8})', l)
        if m and int(m.group(1)) == k and int(m.group(2), 16) == ((k * 2654435761) & 0xffffffff) ^ 0x5A: k += 1
    print('dbgio: abort tail %d/%d lines, end marker %s' % (k, nt, 'yes' if tend else 'MISSING'))
    ok = ok and k == nt and tend
print('dbgio: %s' % ('PASS' if ok else 'FAIL'))
sys.exit(0 if ok else 1)
