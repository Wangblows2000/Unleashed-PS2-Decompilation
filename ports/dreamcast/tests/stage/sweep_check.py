#!/usr/bin/env python3
"""Classify one tests/stage/sweep_pad.py run (docs/STAGE_SWEEP.md).

usage: sweep_check.py RUN [--elf ELF] [--json]
Verdicts (first that applies): FAULT (FAULT: / GAME: abort, null call, PS2 instruction, not-linked call), MISSING
(GAME: MISSING), HEAP (heap / ANON / zram exhausted), HANG (game update counter 0x00874524 stops for >= 600 fields
after the stage loaded, or a dc_hwwatch HANG report after it; one while loading = load note with the longest
unchanged-picture gap), NOLOAD (no bench:loaded mark: the load never reached
MActionSonic state 8), BLACK (>= 75 % of post-load periodic PNGs near-black or flat), NOMISSION (mission unit qN: the mission word
+0xC8 was not N when the stage loaded), FROZEN (the game's picture stands
still in the run window: bench.picture_life), INCOMPLETE (script did not reach its end), PASS. Also: ms/update over the run window from the PROF
build's `BENCH u= t=` lines (emulated SH-4 ms per game update), load fields, pvr_mem refusals, mode changes."""
import json, os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from bench import memtrace, picture_life, serial, symbolizer, HZ


def frames(d):   # bench.frames, tolerant of a run still writing its last line
    rows, p = [], os.path.join(d, 'frames.csv')
    if os.path.exists(p):
        for line in open(p):
            f = line.strip().split(',')
            try: rows.append((int(f[0]), int(f[1]), int(f[2]), float(f[6])))
            except (ValueError, IndexError): pass
    return rows

FAULT = re.compile(r'^(FAULT:|GAME: (abort|Exit|null virtual slot|null computed call|PS2 instruction|computed call to (PS2|bad|SH|overlay)|bad computed jump|call to overlay function))')
MISSING = re.compile(r'^GAME: MISSING')
HEAP = re.compile(r'HEAP EXHAUSTED|FATAL out of ANON frames|zram: full|is not IOP memory|psmem: static TLB map failed')
PCPR = re.compile(r'pc ([0-9a-f]{8}) pr ([0-9a-f]{8})')
BENCH = re.compile(r'^BENCH u=(\d+) t=(\d+)')
UNIT = re.compile(r'^(u[0-9A-F]{2}|[mtq]\d+)$')
os.environ['PATH'] = os.environ.get('PATH', '') + ':/opt/toolchains/dc/sh-elf/bin:/opt/toolchains/sh-elf/bin'
BGM = re.compile(r"AICA-ADXT: \w+ ADX.((?:STG_[SE]|BOSS|TWN|SYS/WORLD)\S*) go")
PVRMEM = re.compile(r'out of PVR memory|GS-PVR: VRAM \d+ B refused')


def png_stats(path):
    try:
        from PIL import Image, ImageStat
        im = Image.open(path).convert('L').resize((160, 120))
        st = ImageStat.Stat(im)
        return st.mean[0], st.stddev[0]
    except Exception:
        return None


def tagged_marks(d):
    """[(field, kind, tag)] for every bench: mark (sweep_pad.py: 'bench:poke u0A ...')"""
    out = []
    p = os.path.join(d, 'input.log')
    if os.path.exists(p):
        for line in open(p, errors='replace'):
            r = re.match(r'field (\d+) mark bench:(\S+)(?: (\S+))?', line)
            if r: out.append((int(r.group(1)), r.group(2), r.group(3) or '-'))
    return out


def run_info(d):
    res = open(os.path.join(d, 'result.txt'), errors='replace').read() if os.path.exists(os.path.join(d, 'result.txt')) else ''
    r = {'result': 'PASS' if 'RESULT: PASS' in res else ('FAIL' if 'RESULT:' in res else 'NONE')}
    m = re.search(r'input: result (\S+), steps (\d+)/(\d+), fields (\d+).*wall (\d+) s, stopped by (\S+)', res)
    if m: r.update(input=m.group(1).rstrip(','), steps='%s/%s' % (m.group(2), m.group(3)), fields=int(m.group(4)),
                   wall_s=int(m.group(5)), stopped_by=m.group(6).rstrip(','))
    return r


def check(d, elf=None):
    """per unit (segment between its bench:poke and the next unit's)"""
    sym = symbolizer(elf)
    fr, tr, ser, tm = frames(d), memtrace(d), serial(d), tagged_marks(d)
    ri = run_info(d)
    lf = fr[-1][0] if fr else ri.get('fields', 0)
    pokes = [(f, t) for f, k, t in tm if k == 'poke']
    def sy(s):
        mm = PCPR.search(s)
        return ' [pc %s | pr %s]' % (sym(int(mm.group(1), 16)), sym(int(mm.group(2), 16))) if mm and elf else ''
    units = []
    for n, (p0, tag) in enumerate(pokes):
        end = pokes[n + 1][0] if n + 1 < len(pokes) else lf + 1
        mk = {}
        for f, k, t in tm:   # this unit's marks; untagged (stage_pad.py style) marks belong to the segment they fall in
            if p0 <= f < end and (t == tag or not UNIT.match(t)) and k not in mk: mk[k] = f
        l1, a, b = mk.get('loaded'), mk.get('run_start'), mk.get('run_end')
        last = n + 1 == len(pokes)
        r = {'unit': tag, 'poke': p0}
        if l1 is not None: r['load_fields'] = l1 - p0
        seg = [(f, s) for f, s in ser if f is not None and p0 <= f < end]
        if last: seg += [(f, s) for f, s in ser if f is None]
        faults = [(f, s) for f, s in seg if FAULT.match(s)]
        miss = [(f, s) for f, s in seg if MISSING.match(s)]
        heap = [(f, s) for f, s in seg if HEAP.search(s)]
        hang = [(f, s) for f, s in seg if re.match(r'HANG#\d+ b\d+ ', s)]
        wdl = [(f, s) for f, s in seg if s.startswith('WD late')]
        r['pvr_mem'] = sum(1 for f, s in seg if PVRMEM.search(s))
        r['bgm'] = sorted({mm.group(1) for f, s in seg for mm in [BGM.search(s)] if mm})
        r['faults'] = ['@%s %s%s' % (f, s[:150], sy(s)) for f, s in faults[:3]]
        r['missing'] = ['@%s %s' % (f, s[:150]) for f, s in miss[:3]]
        r['heap'] = ['@%s %s' % (f, s[:150]) for f, s in heap[:2]]
        if hang: r['hang_report'] = ['@%s %s' % (f, s[:150]) for f, s in hang[:2]]
        if hang and l1 is not None and all(f < l1 for f, x in hang): r['load_busy'] = len(hang)   # main thread >= 6 s in one load step
        if l1 is not None:   # longest stretch without a changed picture while loading (loading screen animation)
            ch = [f for f, pr, c, *_ in fr if p0 <= f <= l1 and c]
            r['load_pic_gap'] = max(b - a for a, b in zip([p0] + ch, ch + [l1]))
        if wdl: r['wd_late'] = '@%s %s%s' % (wdl[-1][0], wdl[-1][1][:150], sy(wdl[-1][1]))
        stop = min(end - 1, lf)
        up = tr.get('updates', [])
        if l1 is not None and up:
            pts = [l1] + [f for f, _ in up if l1 <= f <= stop] + [stop]
            gap, at_ = 0, None
            for x, y in zip(pts, pts[1:]):
                if y - x > gap: gap, at_ = y - x, x
            r['max_update_stall'] = gap; r['stall_at'] = at_
        r['modes'] = [(f, v) for f, v in tr.get('mode', []) if p0 <= f < end]
        if tag.startswith('q') and l1 is not None:   # mission unit: the game kept the mission and loaded its stage
            def at(name):
                v = [x for f, x in tr.get(name, []) if f <= l1]
                return v[-1] if v else None
            r['mission_at_load'] = (at('mission') or 0) & 0xFFFF; r['stage_at_load'] = at('stage'); r['section_at_load'] = at('section')
            r['mission_ok'] = r['mission_at_load'] == int(tag[1:])
        st = [v for f, v in tr.get('ms_state', []) if p0 <= f < end]
        r['ms_state_last'] = st[-1] if st else None
        if a is not None:
            wb = b if b is not None else stop
            bl = [(f, int(mm.group(1)), int(mm.group(2))) for f, s in seg if a <= f <= wb for mm in [BENCH.match(s)] if mm]
            if len(bl) >= 2 and bl[-1][1] > bl[0][1]:
                r['ms_per_update'] = round((bl[-1][2] - bl[0][2]) / (bl[-1][1] - bl[0][1]), 1)
                r['bench_span_updates'] = bl[-1][1] - bl[0][1]
            if 'ms_per_update' not in r and up:   # too few BENCH lines: the update counter trace over the window
                u0 = [v for f, v in up if f <= a]; u1 = [v for f, v in up if f <= wb]
                if u0 and u1 and u1[-1] > u0[-1]:
                    r['ms_per_update'] = round(1000.0 * (wb - a) / HZ / (u1[-1] - u0[-1]), 1); r['ms_src'] = 'trace'
            win = [x for x in fr if a <= x[0] < wb]
            r['pictures_changed'] = sum(x[2] for x in win); r['run_fields'] = len(win)
            r['life'] = picture_life(fr, tr, a, wb)
        if l1 is not None:
            hi = b if b is not None else stop
            pn = sorted(q for q in os.listdir(d) if re.match(r'field_(\d+)\.png$', q) and l1 + 300 <= int(q[6:12]) <= hi)
            ps = [(q, png_stats(os.path.join(d, q))) for q in pn]
            ps = [(q, x) for q, x in ps if x]
            bad = [q for q, (mean, sd) in ps if mean < 10 or sd < 3]
            r['pngs'] = len(ps); r['pngs_black_or_flat'] = len(bad)
            if bad: r['bad_pngs'] = bad[:4]
        if faults: v = 'FAULT'
        elif miss: v = 'MISSING'
        elif heap: v = 'HEAP'
        elif [1 for f, x in hang if l1 is None or f >= l1] or r.get('max_update_stall', 0) >= 600: v = 'HANG'
        elif l1 is None: v = 'NOLOAD'
        elif r.get('pngs') and r['pngs_black_or_flat'] * 4 >= r['pngs'] * 3: v = 'BLACK'
        elif a is not None and r['life']['frozen']: v = 'FROZEN'
        elif r.get('mission_ok') is False: v = 'NOMISSION'
        elif b is None: v = 'INCOMPLETE'
        else: v = 'PASS'
        r['verdict'] = v
        units.append(r)
    return {'run': d, 'run_info': ri, 'units': units}


def main(argv):
    d = argv[1]; elf = None; js = '--json' in argv
    if '--elf' in argv: elf = argv[argv.index('--elf') + 1]
    R = check(d, elf)
    json.dump(R, open(os.path.join(d, 'sweep.json'), 'w'), indent=1)
    if js: print(json.dumps(R, indent=1)); return 0
    ri = R['run_info']
    print('RUN %s: %s steps %s fields %s wall %s s stop %s' % (os.path.basename(d.rstrip('/')), ri['result'], ri.get('steps'),
          ri.get('fields'), ri.get('wall_s'), ri.get('stopped_by')))
    for r in R['units']:
        print('SWEEP %s: %s | load %s f | ms/update %s | max stall %s f @%s | pics %s/%s f | pngs bad %s/%s | pvr_mem %s | ms_state %s | %s' % (
            r['unit'], r['verdict'], r.get('load_fields'), r.get('ms_per_update'), r.get('max_update_stall'), r.get('stall_at'),
            r.get('pictures_changed'), r.get('run_fields'), r.get('pngs_black_or_flat'), r.get('pngs'), r['pvr_mem'], r.get('ms_state_last'),
            ' '.join(r.get('bgm') or [])))
        if r.get('load_busy'): print('  load: %d dc_hwwatch report(s) while loading (game main loop >= 6 s in one step); longest unchanged picture %s f' % (r['load_busy'], r.get('load_pic_gap')))
        for k in ('faults', 'missing', 'heap', 'hang_report'):
            for s in r.get(k) or []: print('  %s: %s' % (k, s))
        if r['verdict'] == 'FROZEN': print('  frozen:', r['life']['frozen'])
        if r.get('wd_late') and r['verdict'] != 'PASS': print('  wd_late:', r['wd_late'])
        if len(r.get('modes') or []) > 1: print('  modes:', r['modes'][:8])
        if r.get('bad_pngs'): print('  bad pngs:', r['bad_pngs'])
        if 'mission_ok' in r: print('  mission at load %s (ok %s), stage 0x%02X, section %s' % (r['mission_at_load'], r['mission_ok'], r['stage_at_load'] or 0, r['section_at_load']))
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv))
