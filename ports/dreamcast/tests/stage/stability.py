#!/usr/bin/env python3
"""Stability set of a game disc: 18 acts (day and night) with real play, a pause and a death each, and the nine bosses, in four chains from one title state.

usage (ports/dreamcast, after env.sh): stability.py DISC_DIR OUT [--short] [--full 0x4E,...] [--places N] [--only 0x06,0x4E,...] [--state FILE] [--read]
  DISC_DIR  holds gdi/disc.gdi and unleashed.elf          OUT  wiped first: a run a chain, table.txt, sheet*.png
  --short   20 s of play an act and a boss (else 50 and 45), pause and death in every second act (about half the fields)
  --full    these in the long form all the same       --only a,b/c,d: chains of one's own; `late` in one: 0x4E loaded at its later sections
  --state   a title state of this very disc, kept from another run (else chain 0 makes one)
  --read    only the table again, from the runs in OUT
Each stage is started from the one before (sweep_pad.py's request), so every change of stage counts too. A chain that stops goes on behind the stage that
stopped it, from the title state; a stage that did not even load is tried once more from there (then the change was at fault, not the stage).
Night enemies in flat cyan / magenta are the emulator's (docs/PVR.md, tile alpha), not a fault.
Core: FLYCAST_DIR (default ~/Downloads/saturncast-linux-x64/gate-keep: reports misaligned accesses). Exit status 0: nothing red. docs/TESTING.md."""
import argparse, bisect, math, os, re, shutil, struct, subprocess, sys, threading, time
PORT = os.getcwd(); sys.path[:0] = [PORT + '/tests/stage', PORT + '/tools/input']   # (this file itself may lie elsewhere)
import sweep_pad as sw
from stage_pad import stage, AREAS

BOSS = {0x0A: 'Beetle', 0x16: 'Raybird', 0x28: 'Lancer', 0x2E: 'Gaia 1', 0x3A: 'Moray', 0x46: 'Phoenix', 0x4C: 'Keeper', 0x57: 'Dragoon', 0x58: 'Gaia 2'}
# act 1 of every area (the bench rows) and the second act of four; a boss between acts, day and night in turn
LANES = [[0x4E, 0x06, 0x0A, 0x36, 0x12, 0x57, 0x07], [0x18, 0x3C, 0x28, 0x1E, 0x4F, 0x4C, 0x0C], [0x24, 0x30, 0x2E, 0x54, 0x16, 0x43, 0x19], [0x2A, 0x42, 0x46, 0x48, 0x3A, 0x58]]
RED = re.compile(r'^FAULT|GUARD|^HANG|PVR HANG|HEAP EXHAUSTED|^GAME: (MISSING|raw PS2|null|PS2 instruction)|DISC: read .* failed|cold: page .* wrong|is wrong \(file|OVL: .* checksum|re-read MISMATCH|FATAL|exit -> halted|kernel panic')
COUNTS = {'dc_perf_held': 'held', 'dc_perf_lost': 'lost', 'dc_perf_rtmo': 'rtmo', 'dc_holly_recs': 'holly'}   # the overlay's K, N, T, E: counted since boot
PLY = '0x00875DE4'                                          # -> the player's body; +0x54, +0xB4: its height
# the core takes 16 traces and says nothing of any more: 12 here, COUNTS on top
TRACES = [t for t in sw.TRACES if t.split()[1] in ('mode', 'updates', 'stage', 'modereq', 'ms_state', 'ms_load', 'ovl_id', 'heap_sp')] + ['0x00875E50 px', '0x00875E58 pz', '0x00873338 pauseflags', PLY + ' ply']


def act(tag, night, fields, full):
    """running, boosting, jumping, turning by day; combos too at night; then a pause and a death (at night a restart), and play goes on"""
    fight = ['press X 6 20'] * 3 + ['press Y 6 40', 'press X 6 20', 'press A 6 20', 'press X 6 30', 'press B 6 30']
    run = ['press A 6 30', 'hold X', 'wait 120', 'release X', 'stick -50 -118', 'wait 30', 'press A 6 10', 'press A 6 40']
    blk = ['stick 0 -128', 'wait 90'] + (fight if night else run) + ['stick 50 -118', 'wait 30', 'stick 0 -128', 'wait 30'] + (run if night else ['press B 6 30', 'press Y 6 30', 'wait 60']) + ['hold X', 'wait 60', 'release X', 'wait 10']
    L = ['mark bench:run_start ' + tag]; n = max(1, fields // 600)
    for i in range(n):
        L += blk + (['png %s_p%d' % (tag, i)] if i in (0, n - 1) else []) + (['wait 150', 'png %s_q' % tag] if i == n - 1 else [])
        if full and i == (n - 1) // 2:
            L += ['release', 'mark stab:pause ' + tag, 'press_until START mem 0x00873338 & 4 every 120 timeout 600 soft', 'wait 90', 'png %s_pause' % tag,
                  'press_until A mem 0x00873338 !& 4 every 120 timeout 900 soft', 'wait 60', 'mark stab:death ' + tag]
            # by day a fall; at night the Werehog falls for ever: the pause menu's restart (its answers: tests/input/game/story_pause.pad). 0x0C as well: on
            # the sled the player's own body rests, its page is in zram and a script cannot write there (28 Dec, twice)
            L += ['press_until START mem 0x00873338 & 4 every 120 timeout 600 soft', 'wait 120', 'press DOWN 20 60', 'press A 20 240', 'press RIGHT 20 60', 'press A 20 0', 'wait 300'] if night or tag == 'u0C' else \
                 ['press_until B mem %s,0x54 != 0 every 60 timeout 600 soft' % PLY] + ['poke %s,0x%X 0xC53B8000' % (PLY, o) for o in (0x54, 0xB4)] + ['wait 300']
            L += ['press_until A mem 0x00872CAC,0x1C == 8 every 120 timeout 3000 soft', 'wait 100', 'mark stab:again ' + tag]
    return L + ['release', 'mark bench:run_end ' + tag, 'wait 30']


def boss(tag, fields):
    blk = ['stick 0 -128', 'wait 90', 'press A 6 30', 'hold X', 'wait 90', 'release X', 'stick -110 -90', 'wait 60', 'press A 6 40', 'stick 110 -90', 'wait 60', 'stick 0 -128',
           'press B 6 30', 'press Y 6 30', 'press X 6 20', 'press X 6 20', 'wait 30']
    L = ['mark bench:run_start ' + tag] + ['press A 6 30'] * 6; n = max(1, fields // 540)     # (Gaia 1 first explains its controls)
    for i in range(n): L += blk + (['png %s_p%d' % (tag, i)] if i in (0, n - 1) else [])
    return L + ['release', 'mark bench:run_end ' + tag, 'wait 30']


LATE = (3, 0x18, 3, 0x3C, 2, 0x2A, 3, 0x42, 1, 3)              # below 6: a section of 0x4E


def request(u, first):
    """stage u asked for, up to the end of its load; u below 6: 0x4E from that section on"""
    s = sw.segment('0x%02X' % (0x4E if u < 6 else u), first, 0); s = '\n'.join(s).split('\n'); s = s[:next(k for k, x in enumerate(s) if x.startswith('mark bench:run_start'))]
    # not into a fall, and not into the title's load after a game over (faulted there: a player cannot start a stage then): at once in play, else 40 s
    # nor while the game's file loader has a request open (its count; the game's own ways out wait for that, the request word does not)
    L = [] if first else ['press_until B mem 0x00872CAC,0x1C == 8 every 120 timeout 2400 soft'] + ['press_until B mem 0x00872C6C,0x30 == 0 every 60 timeout 600 soft', 'wait 4'] * 2
    if u < 6: s = [re.sub(r'^(poke 0x0087F7(?:BC|C0)) 0$', r'\1 %d' % u, x) for x in s]
    return L + [x for x in s if x != 'wait 600' and not (x.startswith('png') and not x.endswith('_loaded'))]


def late(syms):
    """0x4E loaded at its later sections in turn with other stages, a few steps in each (28 Dec: r15 wrong at a function's end while section 3 loaded)"""
    L = head(syms)
    for i, u in enumerate(LATE):
        L += [re.sub(r'\bu([0-9A-F]{2})(_loaded)?$', r'late%d_\1\2' % i, re.sub(r'^mark bench:(\w+) u(..)', r'mark late:\1 %d %s u\2' % (i, 'section %d' % u if u < 6 else ''), x)) for x in request(u, i == 0)]
        L += ['wait 120', 'stick 0 -128', 'wait 90', 'press A 6 30', 'press X 6 20', 'release', 'wait 60']
    return '\n'.join(L + ['mark late:end', 'end']) + '\n'


def head(syms):
    L = ['set timeout 3600', 'expect "MMU check ok"', 'expect_absent /^FAULT:/'] + ['trace ' + t for t in TRACES]
    L += ['trace 0x%08X %s' % (syms[k], n) for k, n in COUNTS.items() if k in syms]
    assert sum(x.startswith('trace ') for x in L) <= 16
    return L + [sw.BOOT, 'mark title_ready']


def pad(units, short, syms, full=()):
    L = head(syms)
    for i, sid in enumerate(units):
        tag = 'u%02X' % sid; L += request(sid, i == 0)
        sh = short and sid not in full
        L += boss(tag, 1080 if sh else 2700) if sid in BOSS else act(tag, stage(sid)[2], 1200 if sh else 3000, not sh or (sid // 6 + stage(sid)[2]) % 2 == 0)
    return '\n'.join(L + ['end']) + '\n'


def marks(d):
    """tag -> {mark: field} of a run, and its last field"""
    m = {}; last = 0
    for l in open(d + '/input.log', errors='replace'):
        p = re.match(r'field (\d+) (?:mark (?:bench|stab):(\w+) (u[0-9A-F]{2})\b)?', l)
        if p: last = int(p[1]); p[3] and m.setdefault(p[3], {}).setdefault(p[2], last)
    return m, last


def chain(a, k, units, state, out):
    """runs the units; False back: stopped"""
    n = 0; again = set()
    while units:
        lt = units[0] == 'late'
        d = '%s/%s%d_%d' % (a.out, 'late' if lt else 'lane', k, n); open(d + '.pad', 'w').write(late(a.syms) if lt else pad(units, a.short, a.syms, a.full)); st = ['--save-state', state + '@title_ready'] if k == 0 and n == 0 and not a.state else ['--load-state', state]
        with open(d + '.log', 'w') as f:
            rc = subprocess.run([sys.executable, 'tools/input/run_script.py', d + '.pad', a.disc + '/gdi/disc.gdi', '--out', d, '--wall', '3600', '--png-every', '0'] + st, stdout=f, stderr=f, stdin=subprocess.DEVNULL, cwd=PORT).returncode
        if os.path.exists(d + '/audio.wav'): os.remove(d + '/audio.wav')
        n += 1
        if lt: units = units[1:]; continue
        out.append((d, list(units), rc))
        if rc == 0 or not os.path.exists(d + '/input.log'): return
        m, _ = marks(d); seen = [u for u in units if 'poke' in m.get('u%02X' % u, {})]
        if not seen: return                                  # not even the title: nothing to go on with
        u = seen[-1]
        if 'loaded' not in m['u%02X' % u] and u != units[0] and u not in again: again.add(u); units = units[units.index(u):]
        elif 'run_end' in m['u%02X' % u] and u == units[-1]: return
        else: units = units[units.index(u) + 1:]


CAUSE = re.compile(r'^(cold: (page|pi) |OVL: pi |VU1MPG|GS-PVR|DISC: |ADXF: |AICA-ADXT: .* request)')


def play_gap(t, tr, ser, end):
    """longest time without a game update in pure play, from the end of loading on: no pause, no death or restart (MActionSonic's state is 8 all along).
    (fields, first field, what the log says of it)"""
    up = [f for f, _ in tr.get('updates', []) if t.get('loaded', end) <= f <= t.get('run_end', end)]; st = tr.get('ms_state', []); none = 1 << 30; best = (0, 0)
    sf = [f for f, _ in st]
    for x, y in zip(up, up[1:]):
        if y - x <= best[0]: continue
        if t.get('pause', none) <= y and x < t.get('again', none): continue
        i, j = bisect.bisect_right(sf, x) - 1, bisect.bisect_right(sf, y) - 1
        if i >= 0 and all(v == 8 for _, v in st[i:j + 1]): best = (y - x, x)
    if not best[0]: return best + ('',)
    x, y = best[1], best[1] + best[0]; pg = [(f, [int(v, 16) for v in s.split()[6:8]]) for f, s in ser if re.match(r'pg( [0-9a-f]+){8}', s)]   # (tools/prof/pgline.py)
    p, q = next((v for f, v in reversed(pg) if f <= x), None), next((v for f, v in pg if f >= y), None)
    back = ['%d file pages read back in %d ms' % (q[0] - p[0], (q[1] - p[1]) // 1000)] if p and q and q[0] > p[0] else []        # between the two pg lines around the gap
    return best + ('; '.join(back + [s[:60] for f, s in ser if x <= f <= y + 20 and CAUSE.match(s)])[:200],)      # (the log comes a little late)


def judge(runs, elf):
    rows = []; note = []; red = 0
    for d, units, rc in runs:
        if not os.path.exists(d + '/input.log'): rows.append('%s: no run (%s)' % (os.path.basename(d), open(d + '.log', errors='replace').read().strip().split('\n')[-1][:150])); red += 1; continue
        m, last = marks(d); tr = {}
        for l in open(d + '/memtrace.csv', errors='replace'):
            p = l.strip().split(',')
            if len(p) == 3 and p[0].isdigit(): tr.setdefault(p[1], []).append((int(p[0]), int(p[2])))
        ser = [(int(p[0]), p[1]) for p in (l.rstrip('\n').split('\t', 1) for l in open(d + '/serial_fields.txt', errors='replace')) if len(p) == 2 and p[0].isdigit()]
        ps = [f for f, s in ser if s.startswith('cold: play start')]
        note.append('%s: overlay pages before the play %d of %d times; read from the disc in the first 60 fields of play: %d' % (os.path.basename(d), sum(s.startswith('cold: before the play') for _, s in ser), len(ps),
                    sum(s.startswith('OVL: pi ') and any(p <= f < p + 60 for p in ps) for f, s in ser)))
        pf = [t['pause'] for t in m.values() if 'pause' in t]; up = [f for f, _ in tr.get('updates', [])]
        if pf: note.append('%s: opening the pause: fields without an update %s; code pages from the disc %s' % (os.path.basename(d), ' '.join(str(max([y - x for x, y in zip(up, up[1:]) if p <= x < p + 60] or [0])) for p in pf),
                                                                                                             ' '.join(str(sum(s.startswith('cold: pi ') and p <= f < p + 75 for f, s in ser)) for p in pf)))
        taken = {q[2]: int(q[1]) for q in re.finditer(r'field (\d+): wrote \S*/(\S+[.]png)', open(d + '/stderr.txt', errors='replace').read())}
        got = [u for u in units if 'poke' in m.get('u%02X' % u, {})]
        for i, u in enumerate(got):
            t = m['u%02X' % u]; b = t['poke']; e = m['u%02X' % got[i + 1]]['poke'] if i + 1 < len(got) else last; no, area, night, typ = stage(u); bad = []
            r0, r1 = t.get('run_start'), t.get('run_end', e); up = [f for f, _ in tr.get('updates', []) if r0 and r0 <= f <= r1]; wait = max((y - x for x, y in zip([r0] + up, up + [r1])), default=0) if r0 else 0
            way = 0; pos = {}                                # the farthest from where play began
            for f, a, v in sorted((f, a, struct.unpack('<f', struct.pack('<I', v & 0xFFFFFFFF))[0]) for a in ('px', 'pz') for f, v in tr.get(a, []) if r0 and f <= min(r1, t.get('death', r1))):
                if f <= r0: pos[a] = pos[a + '0'] = v
                elif len(pos) == 4 and abs(v) < 1e6: pos[a] = v; way = max(way, math.hypot(pos['px'] - pos['px0'], pos['pz'] - pos['pz0']))
            lines = [s for f, s in ser if b <= f < e]; miss = sum(s.startswith('PVRTEX MISS') for s in lines); sm = [v for f, v in tr.get('ms_state', []) if f >= t.get('death', 1 << 30) and f <= r1]
            def grown(n):
                v = [[v for f, v in tr.get(n, []) if f < x] for x in (b, e)]; return (v[1][-1] if v[1] else 0) - (v[0][-1] if v[0] else 0)
            paused = any(v & 4 for f, v in tr.get('pauseflags', []) if 'pause' in t and t['pause'] <= f <= t.get('death', e))
            left = next((k for k, v in enumerate(sm) if v != 8), None); died = 'NO' if left is None else 'back' if 8 in sm[left:] else 'NOT BACK'   # MActionSonic's state: 8 play, 10 back after a fall, 11 and 0-7 the restart
            if 'again' in t and died == 'NOT BACK': bad.append('no play after the death')
            if 'loaded' not in t: bad.append('NOT LOADED')
            elif 'run_end' not in t: bad.append('STOPPED at field %d' % last)
            gap = play_gap(t, tr, ser, e)
            if gap[0] > 30: bad.append('%d fields without an update in play at field %d (the log nearby: %s)' % gap)
            if wait > 300: bad.append('stood still %d fields' % wait)
            bad += sorted({s[:110] for s in lines if RED.search(s) and 'no FATAL' not in s})[:3]
            bad += ['%s %d' % (w, grown(n)) for n, w in (('held', 'scenes not sent (K)'), ('lost', 'draws without their texture (N)'), ('rtmo', 'render timeouts (T)'), ('holly', 'TA errors (E)')) if grown(n)]
            if miss: bad.append('%d textures missing' % miss)
            flat = []; P = sorted(x for x in os.listdir(d) if re.match('u%02X_(p[0-9]+|q)[.]png' % u, x))
            for p in P:
                from PIL import Image
                try: c = max(Image.open(d + '/' + p).convert('RGB').resize((160, 120), 0).getcolors(20000))[0] / 192
                except OSError: bad.append(p + ' unreadable'); continue
                at = next((v for f, v in reversed(tr.get('ms_state', [])) if f <= taken.get(p, last)), 8)     # not 8: a fall's or a game over's fade
                if c > 90 and at == 8: flat.append('%s: %d %% one colour' % (p, c))
            bad += flat
            red += bool(bad)
            rows.append('%-3s 0x%02X %-10s %5s %5.0f %6d %6.2f %4d %6d %5.0f  %-5s %-8s %s' % ('RED' if bad else 'ok', u, BOSS.get(u) or '%s %d %s' % (AREAS[area], typ + 1, 'night' if night else 'day'), '%.0f' % ((t['loaded'] - b) / 60) if 'loaded' in t else '-',
                        (r1 - r0) / 60 if r0 else 0, len(up), (r1 - r0) / max(1, len(up)) if r0 else 0, gap[0], wait, way, 'yes' if paused else 'NO' if 'pause' in t else '-', died if 'death' in t else '-', '; '.join(bad)))
        if rc and not any(r.startswith('RED') for r in rows[-len(got) or None:]): red += 1; rows.append('RED %s rc %d: %s' % (os.path.basename(d), rc, ' '.join(l.strip() for l in open(d + '.log', errors='replace') if 'RESULT' in l)[:250]))
    tr = subprocess.run([sys.executable, 'tools/input/traps.py', elf, '--read'] + [d for d, _, _ in runs if os.path.exists(d + '/stderr.txt')], cwd=PORT, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True).stdout.strip().split('\n')
    red += any(re.match('MISALIGN|FPMODE', x) for x in tr)
    return rows, red, note + tr


def sheets(runs, out):
    from PIL import Image, ImageDraw
    P = sorted((os.path.join(d, x) for d, _, _ in runs if os.path.isdir(d) for x in os.listdir(d) if re.match(r'u[0-9A-F]{2}_(p\d+|q|pause)[.]png', x)), key=os.path.basename)
    for k in range(0, len(P), 48):
        s = Image.new('RGB', (8 * 240, 6 * 194)); w = ImageDraw.Draw(s)
        for i, p in enumerate(P[k:k + 48]):
            x, y = i % 8 * 240, i // 8 * 194; w.text((x + 3, y + 1), os.path.basename(p)[:-4], fill='white')
            try: s.paste(Image.open(p).convert('RGB').resize((240, 180)), (x, y + 14))
            except OSError: pass
        s.save('%s/sheet%d.png' % (out, k // 48))
    return (len(P) + 47) // 48


def main():
    ap = argparse.ArgumentParser(); ap.add_argument('disc'); ap.add_argument('out'); ap.add_argument('--short', action='store_true'); ap.add_argument('--places', type=int, default=4); ap.add_argument('--only'); ap.add_argument('--state'); ap.add_argument('--full', default=''); ap.add_argument('--read', action='store_true')
    a = ap.parse_args(); a.disc = os.path.abspath(a.disc); a.out = os.path.abspath(a.out); elf = a.disc + '/unleashed.elf'; t0 = time.time()
    a.syms = {p[2].lstrip('_'): int(p[0], 16) for p in (l.split() for l in subprocess.run(['sh-elf-nm', elf], stdout=subprocess.PIPE, text=True).stdout.splitlines()) if len(p) == 3 and p[2][1:] in COUNTS}
    lanes = [list(x) for x in LANES]
    a.full = {int(x, 0) for x in a.full.split(',') if x}
    if a.only and '/' in a.only: lanes = [[x if x == 'late' else int(x, 0) for x in l.split(',')] for l in a.only.split('/')]
    elif a.only: only = [int(x, 0) for x in a.only.split(',')]; lanes = [only[i::a.places] for i in range(a.places)]
    elif a.places != 4: every = [u for l in lanes for u in l]; lanes = [every[i::a.places] for i in range(a.places)]
    lanes = [l for l in lanes if l]
    if a.read:
        runs = []
        for f in sorted(os.listdir(a.out)):
            if f.endswith('.pad') and not f.startswith('late'):
                d = a.out + '/' + f[:-4]; res = d + '/result.txt'; runs.append((d, [int(x, 16) for x in re.findall(r'mark bench:run_start u([0-9A-F]{2})', open(d + '.pad').read())], 0 if os.path.exists(res) and 'PASS' in open(res).read() else 1))
    else:
        shutil.rmtree(a.out, ignore_errors=True); os.makedirs(a.out)
        e = os.environ; g = os.path.expanduser('~/Downloads/saturncast-linux-x64/gate-keep')
        for k, v in (('FLYCAST_DIR', g), ('FLYCAST_PRIO', '1'), ('DCPORT_NICE', '0'), ('LP_NUM_THREADS', '2'), ('FLYCAST_MEM', '700')): e.setdefault(k, v)
        state = os.path.abspath(a.state) if a.state else a.out + '/title.state'; res = [[] for _ in lanes]; T = []
        for k, l in enumerate(lanes):
            if k == 1 and not a.state:
                while T[0].is_alive() and not os.path.exists(state): time.sleep(2)
                time.sleep(2)
                if not os.path.exists(state): break          # the title was not reached: chain 0 says why
            t = threading.Thread(target=chain, args=(a, k, l, state, res[k])); t.start(); T.append(t)
        for t in T: t.join()
        if os.path.exists(state) and not a.state: os.remove(state)
        runs = [r for l in res for r in l]
    rows, red, tr = judge(runs, elf); want = sum(u != 'late' for l in lanes for u in l); n = len({r.split()[1] for r in rows if ' 0x' in r}); red += n < want and not a.read
    for f in sorted(x[:-4] for x in os.listdir(a.out) if x.startswith('late') and x.endswith('.pad')):
        d = a.out + '/' + f; res = d + '/result.txt'; ok = os.path.exists(res) and 'PASS' in open(res).read(); g = [l.split('mark ')[1].strip() for l in open(d + '/input.log', errors='replace') if 'mark late:' in l] if os.path.exists(d + '/input.log') else []
        hit = [l.split('\t', 1)[-1].strip()[:150] for l in open(d + '/serial_fields.txt', errors='replace') if RED.search(l.split('\t', 1)[-1])] if os.path.exists(d + '/serial_fields.txt') else []
        ok = ok and not hit and g[-1:] == ['late:end']; red += not ok
        tr = tr + ['%s: 0x4E at its later sections, %d changes of stage: %s' % (f, len(LATE), 'clean' if ok else 'RED, last at "%s"; %s' % (g[-1] if g else 'not started', ' | '.join(hit[:3])))]
    text = ['    stage          load s  play  updates f/upd  gap  still   way  pause death         (gap, still: longest time without a game update, in fields: in pure play / with pause, death and restart; way: farthest from the start of play)'] + rows + tr + \
           ['%d sheets; %d of %d stages, %d red, %.0f min' % (sheets(runs, a.out), n, want, red, (time.time() - t0) / 60), 'STABILITY ' + ('RED' if red else 'OK (pictures still to be looked at)')]
    open(a.out + '/table.txt', 'w').write('\n'.join(text) + '\n'); print('\n'.join(text)); return 1 if red else 0


if __name__ == '__main__': sys.exit(main())
