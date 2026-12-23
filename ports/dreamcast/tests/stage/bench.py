#!/usr/bin/env python3
"""Gameplay benchmark report for a tests/stage/*.pad run (docs/STAGE_BENCH.md).

usage: bench.py RUN_DIR [--json] [--elf GAME.elf] [--base PREV.json]
Frame time (run window, emulated ms): per game update (memtrace 'updates') and per presented picture: p50/p95/worst,
share <= 33.3 ms, stalls > 100 ms. Busy CPU comes from a PROF=1 run: tools/prof/symbolize.py SERIAL ELF --busy.
Reads RUN_DIR/input.log (bench:* marks), frames.csv (per-field present/changed/wall), memtrace.csv (trace words:
mode, updates = inst+0x24 game-update counter), serial_fields.txt (serial line -> field) or serial.txt, harness.txt.
Windows: load = bench:poke .. bench:loaded, run = bench:run_start .. bench:run_end (fields, 59.94 Hz).
Stat lines are cumulative (GS-PVR frames/prims/verts, HW kicks/bytes): the report uses deltas of the last line at or
before the window start and the last line inside the window.
Verdict (exit 1 = FAIL, the BENCH VERDICT line / "verdict" key says why): the run window is missing, or the game's
picture stands still in it (picture_life below, shared with render_live.py and sweep_check.py). --base PREV.json (an earlier build's --json output, tools/gates.sh) adds
regression floors: pictures changed < 50 % of PREV, picture fps or game updates/s < 80 % of PREV (only once PREV
has >= 30 changed pictures), stage load (poke -> loaded, emulated s) > 125 % of PREV. All metrics are emulated time,
so laptop and Deck runs compare.
Load report (from bench:load_start to bench:loaded or the end): MActionSonic state / sub / load-sub changes, OVL lines,
AFS opens (openafs id, size, inflated size), HEAP_ALLOC lines (>= 64 KiB, heap, size, caller), HEAP_ALLOC BAD and the
last-translated-entries TRACE line. --elf: name the SH-4 callers with sh-elf-nm of the run's ELF."""
import json, os, re, sys

HZ = 59.94

def marks(d):
    m = {}
    p = os.path.join(d, 'input.log')
    if not os.path.exists(p): return m
    for line in open(p, errors='replace'):
        r = re.match(r'field (\d+) mark (bench:\S+)', line)
        if r and r.group(2) not in m: m[r.group(2)] = int(r.group(1))
    return m

def frames(d):
    rows = []
    p = os.path.join(d, 'frames.csv')
    if not os.path.exists(p): return rows
    for line in open(p):
        if line.startswith('field'): continue
        f = line.strip().split(',')
        if len(f) >= 7: rows.append((int(f[0]), int(f[1]), int(f[2]), float(f[6])))
    return rows

def memtrace(d):
    t = {}
    p = os.path.join(d, 'memtrace.csv')
    if not os.path.exists(p): return t
    for line in open(p):
        f = line.strip().split(',')
        if len(f) == 3 and f[0].isdigit(): t.setdefault(f[1], []).append((int(f[0]), int(f[2])))
    return t

def at(series, field):   # value of a change-only trace at field
    v = None
    for f, x in series:
        if f > field: break
        v = x
    return v

HUD_GAP = 55     # fields. src/prof/dc_hud.c redraws its line once per second or slower (checked every 15th field: 60 or more)
FROZEN = 600     # fields without a picture of the game = frozen (10 s, the stall limit of sweep_check's HANG)
MIN_PICTURES = 3
LOAD_TRACES = ('mode', 'stage', 'ovl_id', 'ms_vptr', 'ms_state', 'ms_sub', 'ms_load')

def picture_life(fr, tr, a, b, floor=MIN_PICTURES):
    """Does the game's picture move in the fields [a, b)? (the one FROZEN rule of bench.py, render_live.py, sweep_check.py)
    frames.csv 'changed' also counts the perf line, which alone makes a dead picture change once a second. Two changes
    less than HUD_GAP fields apart cannot both be the line: the later one counts as a picture of the game. A live game
    has them all the time (slowest stage 3 to 4 pictures/s: gaps of 15 to 40 fields; longest gap in a live run 178).
    Frozen: fewer than `floor` such pictures in the window, or FROZEN fields in a row without one. A load that falls into
    the window (death, goal) is no freeze while it gets on: each step of the game's load state starts the count again.
    Not seen: a freeze shorter than FROZEN fields, and a game slower than ~1 picture/s counts as frozen."""
    ch = [x[0] for x in fr if a <= x[0] < b and x[2]]
    game = [y for x, y in zip(ch, ch[1:]) if y - x < HUD_GAP]
    end = min(b, fr[-1][0] + 1) if fr else a
    steps = [f for k in LOAD_TRACES for f, _ in tr.get(k, []) if a <= f < end]
    pts = sorted([a, end] + game + steps)
    gap, at_ = max(((y - x, x) for x, y in zip(pts, pts[1:])), default=(0, a))
    r = {'changed': len(ch), 'game_pictures': len(game), 'still_fields': gap, 'still_at': at_, 'frozen': None}
    if len(game) < floor: r['frozen'] = '%d pictures of the game in %d fields (floor %d; %d changes with the perf line)' % (len(game), end - a, floor, len(ch))
    elif gap >= FROZEN: r['frozen'] = 'picture stands still for %d fields from field %d' % (gap, at_)
    return r

def serial(d):
    """[(field or None, line)]"""
    p = os.path.join(d, 'serial_fields.txt')
    if os.path.exists(p):
        out = []
        for line in open(p, errors='replace'):
            f, _, s = line.rstrip('\n').partition('\t')
            out.append((int(f) if f.isdigit() else None, s))
        return out
    p = os.path.join(d, 'serial.txt')
    return [(None, s.rstrip('\n')) for s in open(p, errors='replace')] if os.path.exists(p) else []

GS = re.compile(r'GS-PVR: frames (\d+) prims (\d+) verts (\d+)')
def gsfields(s):
    """numbers of interest from a GS-PVR report line"""
    r = {}
    m = GS.search(s)
    if m: r['frames'], r['prims'], r['verts'] = map(int, m.groups())
    for k, pat in (('gif_us', r'frame: gif (\d+) us'), ('ta_wait_us', r'TA wait (\d+) us'), ('ta_submit_us', r'submit (\d+) us'),
                   ('ta_bytes', r'submit \d+ us \((\d+) B'), ('pvr_render_us', r'PVR render (\d+) us'),
                   ('ta_pool_peak', r'TA pool \d+ KiB \(frame \d+, peak (\d+)\)'), ('vram_tex', r'VRAM tex (\d+)'),
                   ('vram_free', r'free (\d+) \|'), ('upl', r'upl (\d+) \('), ('scenes', r'scenes (\d+) \('),
                   ('spills', r'stream: spills (\d+)'), ('evict', r'evict (\d+)'), ('fail', r'fail (\d+) free')):
        m = re.search(pat, s)
        if m: r[k] = int(m.group(1))
    return r

HW = re.compile(r'HW: kicks vif0 (\d+) vif1 (\d+) gif (\d+)')
HWB = re.compile(r'HW: dma bytes vif0 (\d+) vif1 (\d+) gif (\d+)(?: \| sync time us vif0 (\d+) vif1 (\d+) gif (\d+))?')   # sync time: builds before b54

def window_stats(ser, a, b):
    """deltas of cumulative stat lines between field a and field b"""
    def last(pred, lim, lo=None):
        r = None
        for f, s in ser:
            if f is None or f > lim: continue
            if lo is not None and f < lo: continue
            if pred(s): r = (f, s)
        return r
    out = {}
    g0, g1 = last(lambda s: GS.search(s), a), last(lambda s: GS.search(s), b, a)
    if g1:
        x1 = gsfields(g1[1]); x0 = gsfields(g0[1]) if g0 else {'frames': 0, 'prims': 0, 'verts': 0}
        fr = x1['frames'] - x0['frames']
        out['gs_lines'] = (g0[0] if g0 else None, g1[0])
        out['gs_frames'] = fr
        out['prims_per_frame'] = (x1['prims'] - x0['prims']) / fr if fr else None
        out['verts_per_frame'] = (x1['verts'] - x0['verts']) / fr if fr else None
        out['gs_last'] = {k: v for k, v in x1.items() if k not in ('frames', 'prims', 'verts')}
        out['gs_span_fields'] = g1[0] - (g0[0] if g0 else a)
    h0, h1 = last(lambda s: HWB.search(s), a), last(lambda s: HWB.search(s), b, a)
    if h1:
        v1 = [int(x or 0) for x in HWB.search(h1[1]).groups()]; v0 = [int(x or 0) for x in HWB.search(h0[1]).groups()] if h0 else [0] * 6
        d = [y - x for x, y in zip(v0, v1)]
        out['dma_bytes'] = {'vif0': d[0], 'vif1': d[1], 'gif': d[2]}
        out['dma_sync_us'] = {'vif0': d[3], 'vif1': d[4], 'gif': d[5]}
    k0, k1 = last(lambda s: HW.search(s), a), last(lambda s: HW.search(s), b, a)
    if k1:
        v1 = list(map(int, HW.search(k1[1]).groups())); v0 = list(map(int, HW.search(k0[1]).groups())) if k0 else [0] * 3
        out['kicks'] = {'vif0': v1[0] - v0[0], 'vif1': v1[1] - v0[1], 'gif': v1[2] - v0[2]}
    vu = [s for f, s in ser if f is not None and a <= f <= b and re.match(r'(VU1|TA)[ :A-Za-z-]*\d', s) and not s.startswith('VU1MPG')]
    if vu: out['vu1_ta_lines'] = vu[-3:]
    return out

FIELD_MS = 1000.0 / HZ

def dist(xs):
    """frame-time distribution (emulated ms): p50/p95/worst, share at or under 33.3 ms, stalls over 100 ms"""
    if not xs: return None
    v = sorted(xs); n = len(v)
    q = lambda p: v[min(n - 1, int(p * n))]
    return {'n': n, 'p50_ms': round(q(0.50), 1), 'p95_ms': round(q(0.95), 1), 'worst_ms': round(v[-1], 1),
            'pct_le_33ms': round(100.0 * sum(1 for x in v if x <= 33.4) / n, 1), 'stalls_gt_100ms': sum(1 for x in v if x > 100.0)}

def frame_times(fr, tr, a, b):
    """per game update: emulated ms from the change-only 'updates' trace (k updates over d fields -> k frames of d/k fields);
    per presented picture: emulated ms between changed fields"""
    out = {}
    up = [(f, v) for f, v in tr.get('updates', []) if a <= f < b]
    if len(up) > 1:
        xs = []
        for (f0, v0), (f1, v1) in zip(up, up[1:]):
            k = (v1 - v0) & 0xFFFFFFFF
            if k: xs += [(f1 - f0) * FIELD_MS / k] * k
        out['update'] = dist(xs)
    ch = [f for f, p, c, w in fr if a <= f < b and c]
    out['picture'] = dist([(y - x) * FIELD_MS for x, y in zip(ch, ch[1:])])
    return out

def symbolizer(elf):
    if not elf: return lambda a: ''
    import bisect, subprocess
    out = subprocess.run(['sh-elf-nm', '-n', elf], capture_output=True, text=True).stdout
    L = sorted((int(p[0], 16), p[2]) for p in (l.split() for l in out.splitlines()) if len(p) == 3 and p[1] in 'tTwW')
    ks = [a for a, _ in L]
    def name(a):
        i = bisect.bisect_right(ks, a) - 1
        return '%s+0x%X' % (L[i][1].lstrip('_'), a - L[i][0]) if i >= 0 and a - L[i][0] < 0x10000 else '?'
    return name

OPENAFS = re.compile(r'ADXF T \d+ openafs (\d+) (0x[0-9a-f]+) sct (\d+) bytes (\d+)')
OPENDONE = re.compile(r'ADXF T \d+ open done (0x[0-9a-f]+) bytes (\d+) z (\d+)')
HALLOC = re.compile(r'HEAP_ALLOC (\w+) (0x[0-9A-F]+) -> (0x[0-9A-F]+) \(caller (0x[0-9a-f]+)\)')
HBAD = re.compile(r'HEAP_ALLOC BAD: size (0x[0-9A-F]+) .*\((\w+)\) desc base (0x[0-9A-F]+) size (0x[0-9A-F]+); caller (0x[0-9a-f]+)')

def load_report(ser, tr, a, b, sym):
    """stage-load events in fields [a, b]"""
    r = {'state': [], 'afs': [], 'alloc': [], 'bad': [], 'ovl': [], 'trace': None}
    for k in ('ms_state', 'ms_sub', 'ms_load', 'ms_stageno', 'ovl_id'):
        r['state'] += [(f, k, v) for f, v in tr.get(k, []) if a <= f <= b]
    r['state'].sort()
    pend = {}
    for f, s in ser:
        if f is None or f < a or f > b: continue
        m = OPENAFS.search(s)
        if m: pend[m.group(2)] = len(r['afs']); r['afs'].append({'field': f, 'id': int(m.group(1)), 'bytes': int(m.group(4)), 'size': None}); continue
        m = OPENDONE.search(s)
        if m and m.group(1) in pend: r['afs'][pend.pop(m.group(1))]['size'] = int(m.group(2)); continue
        m = HALLOC.search(s)
        if m: r['alloc'].append({'field': f, 'heap': m.group(1), 'size': int(m.group(2), 16), 'ptr': m.group(3), 'caller': m.group(4), 'sym': sym(int(m.group(4), 16))}); continue
        m = HBAD.search(s)
        if m: r['bad'].append({'field': f, 'size': int(m.group(1), 16), 'heap': m.group(2), 'heap_size': int(m.group(4), 16), 'caller': m.group(5), 'sym': sym(int(m.group(5), 16))}); continue
        if s.startswith('OVL:'): r['ovl'].append((f, s))
        elif s.startswith('TRACE: last translated'): r['trace'] = (f, s)
    return r

FAULT = re.compile(r'^(FAULT:|GAME: MISSING|GAME: computed call|GAME: PS2 instruction|HEAP EXHAUSTED|UNLEASHED-DC: exit|STK .*overflow)')

def report(d, elf=None):
    mk, fr, tr, ser = marks(d), frames(d), memtrace(d), serial(d)
    r = {'run': d, 'marks': mk}
    if fr: r['last_field'] = fr[-1][0]
    if 'mode' in tr: r['mode_changes'] = tr['mode']
    faults = [(f, s) for f, s in ser if FAULT.match(s)]
    if faults: r['faults'] = faults[:5]
    p0 = mk.get('bench:poke'); l0 = mk.get('bench:load_start'); l1 = mk.get('bench:loaded')
    if p0 is not None and l1 is not None:
        r['load_fields'] = l1 - p0; r['load_s'] = round((l1 - p0) / HZ, 2)
        wall = sum(w for f, p, c, w in fr if p0 <= f < l1) / 1000.0
        r['load_wall_s'] = round(wall, 1)
    if l0 is not None:
        r['load'] = load_report(ser, tr, l0, l1 if l1 is not None else (fr[-1][0] if fr else 1 << 30), symbolizer(elf))
    a, b = mk.get('bench:run_start'), mk.get('bench:run_end')
    if a is None or b is None:
        r['run_window'] = None
        return r, 1
    win = [x for x in fr if a <= x[0] < b]
    n = len(win); ch = sum(x[2] for x in win); wall = sum(x[3] for x in win) / 1000.0
    r['run_window'] = {'fields': n, 'emulated_s': round(n / HZ, 2), 'wall_s': round(wall, 1),
                       'speed_x_realtime': round((n / HZ) / wall, 3) if wall else None,
                       'pictures_changed': ch, 'picture_fps': round(ch / (n / HZ), 2) if n else None}
    r['run_window'].update({k: v for k, v in picture_life(fr, tr, a, b).items() if k != 'changed'})
    if 'updates' in tr:
        u0, u1 = at(tr['updates'], a), at(tr['updates'], b)
        if u0 is not None and u1 is not None:
            du = (u1 - u0) & 0xFFFFFFFF
            r['run_window']['game_updates'] = du
            r['run_window']['updates_per_s'] = round(du / (n / HZ), 2) if n else None
            r['run_window']['frame_time_ms'] = round(1000.0 * (n / HZ) / du, 2) if du else None
    r['run_window']['frame_dist'] = frame_times(fr, tr, a, b)
    r['run_window'].update(window_stats(ser, a, b))
    return r, 0

def verdict(r, base):
    """failure reasons: missing run window, frozen picture, regressions against an earlier build's report"""
    w, f = r.get('run_window'), []
    if not w: return ['run window not reached']
    bw = (base or {}).get('run_window') or {}
    ch = w['pictures_changed']
    if w['frozen']: f.append('FROZEN: ' + w['frozen'])
    if ch < 0.5 * bw.get('pictures_changed', 0):
        f.append('pictures changed %d (base %s)' % (ch, bw.get('pictures_changed', '-')))
    # rate floors only once the base counts are large enough to be stable (b46-b49: 4-13 pictures per 30 s, where
    # one picture is 8-25 %; the 50 % pictures floor covers that range)
    for k in ('picture_fps', 'updates_per_s'):
        if bw.get('pictures_changed', 0) >= 30 and bw.get(k) and (w.get(k) or 0) < 0.8 * bw[k]:
            f.append('%s %s < 80%% of base %s' % (k, w.get(k), bw[k]))
    if base and base.get('load_s') and r.get('load_s') and r['load_s'] > 1.25 * base['load_s']:
        f.append('load %.2f s > 125%% of base %.2f s' % (r['load_s'], base['load_s']))
    return f

def main(argv):
    if not argv: print(__doc__); return 2
    elf = argv[argv.index('--elf') + 1] if '--elf' in argv else None
    r, rc = report(argv[0], elf)
    base = None
    if '--base' in argv:
        bp = argv[argv.index('--base') + 1]
        try: base = json.load(open(bp)); r['base'] = bp
        except (OSError, ValueError) as e: print('bench: base %s unreadable (%s): floors only' % (bp, e), file=sys.stderr)
    r['verdict'] = verdict(r, base)
    rc = 1 if r['verdict'] else 0
    if '--json' in argv: print(json.dumps(r, indent=1)); return rc
    print('run:', r['run'])
    print('marks:', ' '.join('%s@%d' % (k, v) for k, v in sorted(r['marks'].items(), key=lambda kv: kv[1])) or 'none')
    if 'mode_changes' in r: print('mode word:', ' '.join('%d@%d' % (v, f) for f, v in r['mode_changes']))
    if 'last_field' in r: print('last field:', r['last_field'])
    for f, s in r.get('faults', []): print('FAULT field %s: %s' % (f, s[:160]))
    if 'load_s' in r: print('load: %d fields = %.2f s emulated (%.1f s wall)' % (r['load_fields'], r['load_s'], r['load_wall_s']))
    ld = r.get('load')
    if ld:
        print('load states:', ' '.join('%s=%d@%d' % (k, v, f) for f, k, v in ld['state']) or 'none')
        for f, x in ld['ovl']: print('field %d %s' % (f, x[:150]))
        for x in ld['afs']: print('field %d AFS open id %d: %s bytes (disc %d)' % (x['field'], x['id'], x['size'], x['bytes']))
        for x in ld['alloc']: print('field %d HEAP_ALLOC %s 0x%X (%d) caller %s %s' % (x['field'], x['heap'], x['size'], x['size'], x['caller'], x['sym']))
        for x in ld['bad']: print('field %d HEAP_ALLOC BAD %s 0x%X (%d) > heap size 0x%X, caller %s %s' % (x['field'], x['heap'], x['size'], x['size'], x['heap_size'], x['caller'], x['sym']))
        if ld['trace']: print('field %d %s' % (ld['trace'][0], ld['trace'][1][:200]))
    w = r['run_window']
    vline = 'BENCH VERDICT: %s%s%s' % ('PASS' if not r['verdict'] else 'FAIL', ' (base %s)' % r['base'] if 'base' in r else '',
                                       '' if not r['verdict'] else ' - ' + '; '.join(r['verdict']))
    if not w: print('run window: not reached'); print(vline); return rc
    print('run: %d fields = %.2f s emulated, %.1f s wall (%.3fx realtime)' % (w['fields'], w['emulated_s'], w['wall_s'], w['speed_x_realtime'] or 0))
    print('pictures: %d changed -> %.2f fps; %d surely the game\'s, longest stand-still %d fields' % (
        w['pictures_changed'], w['picture_fps'] or 0, w['game_pictures'], w['still_fields']))
    if 'game_updates' in w: print('game updates: %d -> %.2f /s, %.2f ms per update' % (w['game_updates'], w['updates_per_s'] or 0, w['frame_time_ms'] or 0))
    for k, x in (w.get('frame_dist') or {}).items():
        if x: print('frame time (%s, emulated ms, Flycast): n %d p50 %.1f p95 %.1f worst %.1f | <=33.3 ms %.1f%% | stalls >100 ms %d' % (
            k, x['n'], x['p50_ms'], x['p95_ms'], x['worst_ms'], x['pct_le_33ms'], x['stalls_gt_100ms']))
    if 'gs_frames' in w:
        print('GS-PVR: %d frames, %.0f prims/frame, %.0f verts/frame (stat lines at fields %s)' % (
            w['gs_frames'], w['prims_per_frame'] or 0, w['verts_per_frame'] or 0, w['gs_lines']))
        print('GS-PVR last frame:', ' '.join('%s=%s' % kv for kv in w['gs_last'].items()))
    if 'kicks' in w: print('HW kicks:', w['kicks'], 'dma bytes:', w.get('dma_bytes'), 'sync us:', w.get('dma_sync_us'))
    for s in w.get('vu1_ta_lines', []): print('stat:', s[:200])
    print(vline)
    return rc

if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
