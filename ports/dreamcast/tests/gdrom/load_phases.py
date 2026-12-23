#!/usr/bin/env python3
"""Where the time of a stage load goes, from an ADXFTRACE=1 run of a sweep_pad.py / stage_pad.py pad.

usage: load_phases.py RUN_DIR GDI_STATE.json ONEPS2.AFS[.head] [--list UNIT]
  GDI_STATE.json  .make_gdi_state.json.track03.bin of the image that ran (file extents); ONEPS2.AFS: its first 64 KiB suffice
Trace lines (src/platform/dc_disc.c): "DISC C t us lba n" = one drive command, start ms; "DISC W t us lba n THREAD" = THREAD
waited for that read (0.5 ms and more). A load = pad mark bench:poke .. bench:loaded. Per load: seconds per MActionSonic state
(memtrace.csv ms_state), drive time per file class (seek model of docs/GDROM.md: a command that does not continue the
previous one is a seek), waits per thread and class, the part of the load with the drive idle. (model x): the same commands by the drive
model alone. The emulator's drive raises no G1 DMA interrupt, so KOS sees each command end at the next vblank (+8 ms on average).
--list UNIT: every command of that load in order: ms since the poke, file or AFS id, sectors, seek distance, ms, who waited."""
import sys, os, re, json, struct, bisect, collections
GD = 45000

def extents(state, afs):
    it = json.load(open(state))['items']
    fx = sorted((GD + v[0], GD + v[0] + (v[1] + 2047) // 2048, k) for k, v in it.items())
    base = next(a for a, b, k in fx if k == 'ONEPS2.AFS')
    h = open(afs, 'rb').read(1 << 16); n = struct.unpack_from('<I', h, 4)[0]
    ids = {}
    for i in range(n):
        o, s = struct.unpack_from('<II', h, 8 + 8 * i)
        if s: ids.setdefault(o // 2048, []).append(i)
    return fx, base, ids, sorted(ids)

def who(lba, X):
    fx, base, ids, srt = X
    i = bisect.bisect_right(fx, (lba, 1 << 40, '')) - 1
    if i < 0 or lba >= fx[i][1]: return 'dir', 'dir'
    k = fx[i][2]
    if k == 'ONEPS2.AFS':
        j = bisect.bisect_right(srt, lba - base) - 1
        return 'afs', 'afs:%d' % min(ids[srt[j]]) + ('+%d' % (lba - base - srt[j]) if lba - base != srt[j] else '')
    if k == 'COLD.BIN': return 'code', k + '+%d' % (lba - fx[i][0])
    if k.endswith('.SH4'): return 'ovl', k + '+%d' % (lba - fx[i][0])
    if k == 'SEBANK.BIN': return 'sebank', k
    if k.startswith('ADX'): return 'stream', k
    return 'file', k

def model(prev, lba, n):       # ms of a command in the drive model of the emulator core (docs/GDROM.md), without the wait for the next vblank
    r = 1.8432e6 * (33 ** 2 + (58 ** 2 - 33 ** 2) * min(1, max(0, lba - 45000) / 504150)) ** .5 / 58
    return 2 + (70 + 130 * (abs(lba - prev) / 360000) ** .5 if prev is not None and lba != prev else 0) + n * 2048e3 / r

def main(a):
    run, state, afs = a[:3]
    X = extents(state, afs)
    want = a[a.index('--list') + 1] if '--list' in a else None
    cmds, waits, fm, code = [], [], [], []
    for l in open(os.path.join(run, 'serial_fields.txt'), errors='replace'):
        f, _, t = l.partition('\t')
        if not f.isdigit(): continue
        m = re.match(r'DISC C (\d+) (\d+) (\d+) (\d+)', t)
        if m:
            c = [int(x) for x in m.groups()]; cmds.append(c); fm.append((int(f), c[0] + c[1] / 1000)); continue
        m = re.match(r'DISC W (\d+) (\d+) (\d+) (\d+) (\S*)', t)
        if m: waits.append([int(x) for x in m.groups()[:4]] + [m.group(5)])
    def ms_of(field):      # guest ms of a field, from the nearest command line
        i = min(bisect.bisect(fm, (field, 0)), len(fm) - 1); j = max(0, i - 1)
        f, t = min((fm[i], fm[j]), key=lambda x: abs(x[0] - field)); return t + (field - f) * 1001 / 60
    marks = []
    for l in open(os.path.join(run, 'input.log'), errors='replace'):
        m = re.match(r'field (\d+) mark bench:(poke|loaded) (\S+)', l)
        if m: marks.append((int(m.group(1)), m.group(2), m.group(3)))
    st = []
    p = os.path.join(run, 'memtrace.csv')
    if os.path.exists(p):
        for l in open(p):
            c = l.strip().split(',')
            if 'ms_state' in c: st.append((int(c[0]), c[-1]))
    for i, (f0, k, u) in enumerate(marks):
        if k != 'poke': continue
        f1 = next((f for f, kk, uu in marks[i + 1:] if kk == 'loaded' and uu == u), None)
        if f1 is None: print('%s: not loaded' % u); continue
        t0, t1 = ms_of(f0), ms_of(f1)
        cs = [c for c in cmds if t0 <= c[0] < t1]; ws = [w for w in waits if t0 <= w[0] < t1]
        print('== %s: %.1f s (fields %d..%d)' % (u, (t1 - t0) / 1000, f0, f1))
        ss = [(f, s) for f, s in st if f0 <= f <= f1]
        if ss: print('   states: ' + ' '.join('%s@%.1f' % (s, (f - f0) * 1001 / 60000) for f, s in ss))
        d = collections.OrderedDict((k, [0] * 6) for k in ('code', 'ovl', 'afs', 'sebank', 'stream', 'file', 'dir'))
        prev = None; pages = collections.Counter()
        for t, us, lba, n in cs:
            c, name = who(lba, X); r = d[c]; r[0] += 1; r[1] += n; r[3] += us; r[5] += model(prev, lba, n)
            if lba != prev: r[2] += 1; r[4] += abs(lba - (prev or lba))
            prev = lba + n
            if c in ('code', 'ovl'): pages[name] += 1
        busy = sum(r[3] for r in d.values()) / 1e6
        print('   drive busy %.1f s of it (model %.1f), idle %.1f s' % (busy, sum(r[5] for r in d.values()) / 1e3, (t1 - t0) / 1000 - busy))
        for k, r in d.items():
            if r[0]: print('   %-7s %4d cmd %5d sct %4d seek  mean distance %6d  %6.2f s  (model %.2f)' % (k, r[0], r[1], r[2], r[4] // max(1, r[2]), r[3] / 1e6, r[5] / 1e3))
        print('   code pages: %d reads of %d pages' % (sum(pages.values()), len(pages)))
        w = collections.Counter()
        for t, us, lba, n, th in ws: w[(th, who(lba, X)[0])] += us
        print('   waits: ' + ', '.join('%s %s %.1f s' % (a, b, v / 1e6) for (a, b), v in w.most_common(12)))
        if want == u:
            prev = None; by = collections.defaultdict(list)
            for w_ in ws: by[w_[2]].append(w_)
            for t, us, lba, n in cs:
                print('   %7d  %-28s x%-3d  %+8d  %4d ms  %s' % (t - t0, who(lba, X)[1], n, lba - prev if prev else 0, us // 1000,
                      ' '.join('%s %d' % (x[4], x[1] // 1000) for x in by.get(lba, []) if abs(x[0] - t) < 3000)))
                prev = lba + n
if __name__ == '__main__':
    if len(sys.argv) < 4: sys.exit(__doc__)
    main(sys.argv[1:])
