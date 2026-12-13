#!/usr/bin/env python3
"""Per-boot load timeline from a DC_ADXF_TRACE game serial log (ADXFTRACE=1 builds; the former
tests/gdrom/game.mk VARIANT=new|pio|bounce A/B links are gone).

usage: boot_timeline.py serial.txt [more.txt ...]
A boot starts at 'entering original main' (selftest loads before it are skipped); a soft restart starts the next.
Per file: id, open time, ReadNw issue, READEND, Close (ms since KOS start), the caller's open wait and job wait,
and whether the read-ahead served it. Summary per boot: files, sum of open->READEND, sum of ReadNw->READEND,
caller blocked, time of the last Close (boot-to-last-load; the game stops at the TEMP heap exhaustion today)."""
import re, sys

def boots(path):
    cur, out, h = None, [], {}
    for ln in open(path, errors='replace'):
        if 'entering original main' in ln:
            cur = []; out.append(cur); h = {}
            continue
        m = re.search(r'ADXF T (\d+) (\S+)(?: (\S+))?(.*)', ln)
        if not m or cur is None: continue
        t, k, a, rest = int(m.group(1)), m.group(2), m.group(3), m.group(4)
        if cur and t + 1000 < max(e['open'] for e in cur): cur = None; continue   # clock restarted: soft reboot
        if k == 'openafs':
            p = rest.split()[0]; e = {'id': int(a), 'open': t, 'read': None, 'done': None, 'close': None, 'wo': 0, 'wj': 0, 'ra': ''}
            h[p] = e; cur.append(e)
        elif k == 'ra' and a == 'hit':
            p = rest.split()[0]
            if p in h: h[p]['ra'] = 'flight' if 'flight' in rest else 'ready'
        elif k == 'read' and a in h: h[a]['read'] = t
        elif k == 'done' and a in h: h[a]['done'] = t
        elif k == 'close' and a in h: h[a]['close'] = t; h.pop(a)
        elif k == 'wait':
            w = rest.split()
            if len(w) >= 2 and w[0] in h:
                h[w[0]]['wo' if a == 'open' else 'wj'] += int(w[1]) // 1000
    return out

for path in sys.argv[1:]:
    print('==', path)
    for i, b in enumerate(boots(path)):
        if not b: continue
        print('boot %d' % i)
        print('     id   open   read   done  close  open->end  read->end  wait_open  wait_job  ra')
        so = sr = bl = 0
        for e in b:
            if e['done'] is None or e['read'] is None: continue
            oe, re_ = e['done'] - e['open'], e['done'] - e['read']
            so += oe; sr += re_; bl += e['wo'] + e['wj']
            print('%7d %6d %6d %6d %6s %10d %10d %10d %9d  %s' % (e['id'], e['open'], e['read'], e['done'],
                  e['close'] if e['close'] is not None else '-', oe, re_, e['wo'], e['wj'], e['ra']))
        last = max([e['close'] or e['done'] or 0 for e in b])
        print('  files %d  sum open->READEND %d ms  sum ReadNw->READEND %d ms  caller blocked %d ms  last load end %d ms'
              % (len(b), so, sr, bl, last))
