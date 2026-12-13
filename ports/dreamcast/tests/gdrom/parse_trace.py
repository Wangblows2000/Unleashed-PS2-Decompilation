#!/usr/bin/env python3
"""Summarise the ADXF trace ("ADXF T <ms> ...") of a game run (an ADXFTRACE=1 build).
usage: parse_trace.py serial.txt [ids_out.txt]
Prints load bursts (events closer than GAP ms), files/sectors per burst, caller-blocked time and read latency.
old variant: 'openafs ID P sync N us', 'read P sct N -> R sync N us' (caller blocked for the whole read).
new variant: 'openafs ID P sct S bytes B', 'read P pos . sct N buf B', 'done P st S sct N T us', 'wait job|open P N us'."""
import re, sys

GAP = 1000
ev = []                       # (ms, kind, dict)
for ln in open(sys.argv[1], errors='replace'):
    ln = ln.replace('\r', '').strip()
    m = re.search(r'ADXF T (\d+) (.*)', ln)
    if not m:
        continue
    t, rest = int(m.group(1)), m.group(2)
    if rest.startswith('openafs'):
        a = rest.split()
        d = {'id': int(a[1]), 'h': a[2]}
        s = re.search(r'sync (\d+) us', rest)
        d['sync'] = int(s.group(1)) if s else 0
        ev.append((t, 'open', d))
    elif rest.startswith("open '"):
        s = re.search(r"open '([^']*)' (\S+)", rest)
        ev.append((t, 'openname', {'name': s.group(1), 'h': s.group(2)}))
    elif rest.startswith('read'):
        a = rest.split()
        d = {'h': a[1], 'z': rest.endswith(' z')}
        s = re.search(r'sync (\d+) us', rest)
        d['sync'] = int(s.group(1)) if s else 0
        n = re.search(r'sct (\d+)', rest)
        d['sct'] = int(n.group(1)) if n else 0
        ev.append((t, 'read', d))
    elif rest.startswith('done'):
        a = rest.split()
        ev.append((t, 'done', {'h': a[1], 'st': int(a[3]), 'us': int(a[6])}))
    elif rest.startswith('wait'):
        a = rest.split()
        ev.append((t, 'wait', {'what': a[1], 'h': a[2], 'us': int(a[3])}))

if not ev:
    print('no ADXF trace lines'); sys.exit(1)
ids = [d['id'] for t, k, d in ev if k == 'open']
names = [d['name'] for t, k, d in ev if k == 'openname']
if len(sys.argv) > 2:
    open(sys.argv[2], 'w').write('\n'.join(map(str, ids)) + '\n')

bursts, cur = [], [ev[0]]
for e in ev[1:]:
    if e[0] - cur[-1][0] > GAP:
        bursts.append(cur); cur = []
    cur.append(e)
bursts.append(cur)

tot = dict(files=0, sct=0, blocked=0, lat=[], err=0)
print('burst  start_ms   end_ms  dur_ms files  sectors  blocked_ms  read_lat_ms(avg/max)')
for bi, b in enumerate(bursts):
    pend, lat, blocked, sct, files, err = {}, [], 0, 0, 0, 0
    for t, k, d in b:
        if k in ('open', 'openname'):
            files += 1; blocked += d.get('sync', 0)
        elif k == 'read':
            sct += d['sct']; blocked += d['sync']
            if d['sync']:
                lat.append(d['sync'] / 1000)
            else:
                pend[d['h']] = t
        elif k == 'done':
            if d['h'] in pend:
                lat.append(t - pend.pop(d['h']))
            err += d['st'] != 3
        elif k == 'wait':
            blocked += d['us']
    end = b[-1][0]
    print('%5d %9d %8d %7d %5d %8d %11.1f  %6.1f / %6.1f' % (bi, b[0][0], end, end - b[0][0], files,
          sct, blocked / 1000, sum(lat) / len(lat) if lat else 0, max(lat) if lat else 0))
    tot['files'] += files; tot['sct'] += sct; tot['blocked'] += blocked; tot['lat'] += lat; tot['err'] += err
print('total: %d opens (%d by name), %d sectors (%.1f MiB), caller blocked %.1f ms, errors %d, reads %d' % (
    tot['files'], len(names), tot['sct'], tot['sct'] * 2048 / 1048576, tot['blocked'] / 1000, tot['err'], len(tot['lat'])))
print('first ids:', ids[:12], '... last:', ids[-4:])
print('names:', names[:8])
st = [ln for ln in open(sys.argv[1], errors='replace') if 'ADXF trace:' in ln]
if st:
    print('last stats:', st[-1].strip())
