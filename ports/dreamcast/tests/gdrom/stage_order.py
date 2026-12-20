#!/usr/bin/env python3
"""Per-load AFS access order from ADXFTRACE=1 game runs (serial.txt), for the stage-load read-ahead table.

usage: stage_order.py SERIAL [SERIAL...] [--tsv OUT.tsv] [--gap MS]
Trace lines (src/platform/cri_adxf_dc.c TRACE, "ADXF T <ms> ..."):
  openafs <id> <handle> sct <entry sector in the AFS> bytes <stored bytes>   open of AFS entry <id>
  open '<name>' <handle> bytes <n>                                          open by name (streams, other files)
  open done <handle> bytes <raw bytes> z <zsize>   header parsed: z 0 stored, 1 DCZ2/4 segment list, else DCZ1/3
  read <handle> pos <sector> sct <n> buf <p>[ z]   ReadNw;  done <handle> st <3 = READEND> sct <n> <us> us
  ra issue <id> lba <lba> x<n> / ra hit <handle>[ (in flight)] / ra done ...      boot read-ahead (table g_ra_def)
  wait open|job <handle> <us> us   caller blocked;  close <handle>
dc_disc "[io] load t=<a>..<b> ms (...): <n> cmd ... <k> seek, projected HW <ms> ms" lines (every build) give each load's
drive totals; they are attached to the load whose ADXF events overlap that window.
A load = ADXF events closer than --gap ms (default 1000, = dc_disc IO_GAP_MS). Output per load: the AFS ids in open
order with entry sector, raw size, kind, read latency, read-ahead hit, and the seek distance from the previous entry;
then the successor table over all loads and runs (id -> next id, with counts; ids followed by different ids are
listed as conflicts) and a C initialiser in the form of g_ra_def ({after, next} pairs, -1 = first id of a run) for
ADXF_DcSetReadAhead. --tsv writes one row per AFS open (run, load, order, ms, id, sct, bytes, raw, kind, read_ms, ra)."""
import re, sys, collections

def parse(path):
    ev, io = [], []
    for ln in open(path, errors='replace'):
        ln = ln.replace('\r', '').strip()
        m = re.search(r'\[io\] load t=(\d+)\.\.(\d+) ms \((\d+) ms\): (\d+) cmd (\d+) sct .*? (\d+) seek, projected HW (\d+) ms', ln)
        if m:
            io.append(tuple(int(x) for x in m.groups())); continue
        if 'ADXF: LoadPartition' in ln:
            ev.append((ev[-1][0] if ev else 0, 'part', {})); continue
        m = re.search(r'ADXF T (\d+) (.*)', ln)
        if not m: continue
        t, rest = int(m.group(1)), m.group(2); a = rest.split()
        if rest.startswith('openafs'):
            s = re.search(r'sct (\d+) bytes (\d+)', rest)
            ev.append((t, 'open', {'id': int(a[1]), 'h': a[2], 'sct': int(s.group(1)) if s else -1, 'bytes': int(s.group(2)) if s else 0}))
        elif rest.startswith("open '"):
            s = re.search(r"open '([^']*)' (\S+)", rest)
            ev.append((t, 'name', {'name': s.group(1), 'h': s.group(2)}))
        elif rest.startswith('open done'):
            s = re.search(r'open done (\S+) bytes (\d+) z (\d+)', rest)
            if s: ev.append((t, 'hdr', {'h': s.group(1), 'raw': int(s.group(2)), 'z': int(s.group(3))}))
        elif rest.startswith('read'):
            s = re.search(r'read (\S+) pos (\d+) sct (\d+)', rest)
            if s: ev.append((t, 'read', {'h': s.group(1), 'pos': int(s.group(2)), 'n': int(s.group(3))}))
        elif rest.startswith('done'):
            ev.append((t, 'done', {'h': a[1], 'st': int(a[3])}))
        elif rest.startswith('ra hit'):
            ev.append((t, 'rahit', {'h': a[2]}))
        elif rest.startswith('close'):
            ev.append((t, 'close', {'h': a[1]}))
    return ev, io

def loads(ev, gap):
    """-> [(boot, events)]: a load ends after gap ms without an event; a partition load or a clock that runs backwards
    (the next boot in the same serial) starts a new boot (successor key -1)."""
    out, cur, boot = [], [], 0
    for e in ev:
        if e[1] == 'part' or (cur and e[0] < cur[-1][0] - gap):
            if cur: out.append((boot, cur)); cur = []
            boot += 1
            if e[1] == 'part': continue
        if cur and e[0] - cur[-1][0] > gap: out.append((boot, cur)); cur = []
        cur.append(e)
    if cur: out.append((boot, cur))
    return out

def kind(z):
    return '-' if z is None else 'stored' if z == 0 else 'seg' if z == 1 else 'one'

def main(a):
    gap = int(a[a.index('--gap') + 1]) if '--gap' in a else 1000
    tsv = a[a.index('--tsv') + 1] if '--tsv' in a else None
    paths = [x for i, x in enumerate(a) if not x.startswith('--') and (i == 0 or a[i - 1] not in ('--gap', '--tsv'))]
    succ = collections.defaultdict(collections.Counter)
    rows = []
    for run, path in enumerate(paths):
        ev, io = parse(path)
        print('== %s: %d ADXF events, %d [io] load lines' % (path, len(ev), len(io)))
        if not ev: continue
        prev_id, pboot = -1, None
        for li, (boot, ld) in enumerate(loads(ev, gap)):
            if boot != pboot: prev_id, pboot = -1, boot
            t0, t1 = ld[0][0], ld[-1][0]
            byh, seq = {}, []                    # handle -> open record (the open in progress on that handle)
            for t, k, d in ld:
                if k == 'open':
                    r = dict(d, t=t, raw=None, z=None, rd=None, done=None, ra=False, whole=None); byh[d['h']] = r; seq.append(r)
                elif k == 'name':
                    byh[d['h']] = None; seq.append({'name': d['name'], 't': t})
                elif d.get('h') in byh and byh[d['h']] is not None:
                    r = byh[d['h']]
                    if k == 'hdr': r['raw'], r['z'] = d['raw'], d['z']
                    elif k == 'rahit': r['ra'] = True
                    elif k == 'read' and r['rd'] is None:
                        r['rd'] = t; r['whole'] = d['pos'] == 0 and r['raw'] is not None and d['n'] * 2048 >= r['raw']
                    elif k == 'done' and r['done'] is None: r['done'] = t
                    elif k == 'close': byh[d['h']] = None
            drv = [x for x in io if x[0] <= t1 + gap and x[1] >= t0 - gap]
            ids = [r for r in seq if 'id' in r]
            seek = sum(abs(r['sct'] - p['sct']) for p, r in zip(ids, ids[1:]) if r['sct'] >= 0 and p['sct'] >= 0)
            srt = sorted(r['sct'] for r in ids if r['sct'] >= 0)
            print('-- boot %d load %d: t=%d..%d ms, %d AFS opens, %d by name; AFS sector distance in open order %d, sorted %d%s' % (
                boot, li, t0, t1, len(ids), len(seq) - len(ids), seek, sum(b - a for a, b in zip(srt, srt[1:])),
                ''.join('; [io] %d cmd %d seek, projected HW %d ms' % (x[3], x[5], x[6]) for x in drv)))
            last = None
            for o, r in enumerate(seq):
                if 'name' in r:
                    print('   %6d  name %s' % (r['t'], r['name'])); continue
                lat = r['done'] - r['rd'] if r['done'] is not None and r['rd'] is not None else -1
                dist = r['sct'] - last['sct'] if last is not None else 0
                print('   %6d  id %5d  sct %7d (%+8d)  raw %8s  %-6s  read %s%s' % (
                    r['t'], r['id'], r['sct'], dist, r['raw'] if r['raw'] is not None else '?', kind(r['z']),
                    '%d ms' % lat if lat >= 0 else '-', '' if r['whole'] in (None, True) else ' partial') + ('  ra-hit' if r['ra'] else ''))
                succ[prev_id][r['id']] += 1; prev_id = r['id']; last = r
                rows.append((run, li, o, r['t'], r['id'], r['sct'], r['bytes'], r['raw'], kind(r['z']), lat, int(r['ra'])))
    if tsv:
        with open(tsv, 'w') as f:
            f.write('run\tload\torder\tms\tid\tsct\tbytes\traw\tkind\tread_ms\tra\n')
            for r in rows: f.write('\t'.join('' if x is None else str(x) for x in r) + '\n')
    print('== successors (all loads, all runs): %d ids' % len(succ))
    conf = {k: v for k, v in succ.items() if len(v) > 1}
    for k in sorted(conf): print('   conflict: after %d -> %s' % (k, ', '.join('%d x%d' % kv for kv in conf[k].most_common())))
    pairs = [(k, v.most_common(1)[0][0]) for k, v in sorted(succ.items()) if v.most_common(1)[0][0] != k]
    print('static const int32_t g_ra_def[] = { ' + ',  '.join('%d, %d' % p for p in pairs) + ' };')

if __name__ == '__main__':
    if len(sys.argv) < 2: sys.exit(__doc__)
    main(sys.argv[1:])
