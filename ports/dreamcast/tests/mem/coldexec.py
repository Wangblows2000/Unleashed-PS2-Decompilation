#!/usr/bin/env python3
"""Cold code order from executed-code windows: the functions stage play really runs, side by side.

usage: coldexec.py ELF ORDER_IN ORDER_OUT --day STAGE=DUMP[,DUMP..] ... --night STAGE=DUMP[,DUMP..] ... [--fault [OTHER.elf:]SERIAL ...] [--head PAGES] [--report] [--keep] [--scene 'NAME:A..B=FILE.blk' ...]
  DUMP   cachesim_K.txt of tools/input/run_script.py runs with FLYCAST_CACHESIM (docs/SH4_PERF.md "Cache simulator"): the
         "P pc count .." lines name every instruction run in the window, so the function list is complete (PROF samples
         and page-in logs, the sources of the older order, name only the code that was sampled or that faulted first)
         or FILE.blk (Flycast with flycast_blocklog.patch, FLYCAST_BLOCKLOG=FILE.blk FLYCAST_DIR=...): the code run in every
         second of a long run, between the marks bench:run_start and bench:run_end of FILE/input.log (run_script.py --out FILE)
  ELF    the ELF those runs used, whatever its layout; a dump of another ELF is OTHER.elf:DUMP (functions matched by name)
A function counts for a stage when a window ran it, and as "every update" when it was entered at least 0.5 times per update in one
of them. New tiers of src/mem/cold_order.txt (dc_cold.c play_watch pins play, day or night, pt, play2 in that order, up to the pin limit):
  play    every update of day stages and of night stages, then every update of one kind and some updates of the other
  day     every update, never run in a night stage
  night   every update, never run in a day stage
  pt      as before, less what moved
  play2   run in some window but not every update, by the sum over the stages of the share of seconds (windows: 1) they ran in;
          then what the old play / day / night / play2 tiers held that no window ran, in the old order
  menu, load, warm, rare: as before, less what moved; first in warm: the functions that the page-in lines ("cold: pi") of the
          --fault serials (runs of ELF, or of OTHER.elf) name inside stage play and that no window ran. What of play2 does not fit in --head pages (dc_cold.c L2_HEAD: play..load)
  goes, last first, to the front of warm.
Scenes: code that runs without the stage pins must fit the frame pool at once, or its pages go round between VRAM and RAM. Stage init
(the update without a flip before the play start: the 12 s before "cold: play start" in FILE/serial_fields.txt of a .blk dump, a
scene per stage kind) runs 700-1100 KiB of functions, half of them never in play; --scene 'NAME:A..B=FILE.blk' adds what runs
between two marks of FILE/input.log, each time they come (talk scenes, menus, the end of a stage). Inside every tier the functions of the same scenes stand side by side,
and those outside the gameplay tiers lead the warm tier (read from the disc at the start of a load).
--keep: the tiers stay as in ORDER_IN; only this order inside them is made (the --fault functions are one more scene). Check the result with coldreplay.py before a build.
--report: only print, per stage, the bytes and the 64 KiB pages the executed cold functions take in ELF's own layout."""
import sys, os, re, bisect, subprocess, collections
NM = os.environ.get('NM', 'sh-elf-nm')
LO, HI = 0x40000000, 0x60000000

def syms(elf):
    """[(address, size)] of the sized .cold functions, address -> every name there"""
    at, names = {}, collections.defaultdict(list)
    for l in subprocess.run([NM, '-S', '--defined-only', elf], capture_output=True, text=True, check=True).stdout.splitlines():
        p = l.split(); a = int(p[0], 16)
        if not LO <= a < HI or p[-1].startswith('__cold_') and p[-1] != '__cold_game_end': continue
        names[a].append(p[-1])
        if len(p) == 4 and int(p[1], 16): at[a] = max(at.get(a, 0), int(p[1], 16))
    return sorted(at.items()), names

def window(path, fs, ad):
    """function address -> entries per update (0 = run, but not entered: a loop the window opened in)"""
    n, out = 1, {}
    for l in open(path):
        t = l.split(None, 3)
        if t[0] == 'H': n = max(int(re.search(r'updates (\d+)', l)[1]), 1)
        elif t[0] == 'P' and t[2] != '0':
            pc = int(t[1], 16)
            if not LO <= pc < HI: continue
            i = bisect.bisect_right(ad, pc) - 1
            if i < 0 or pc >= ad[i] + fs[i][1]: continue
            out[ad[i]] = max(out.get(ad[i], 0), int(t[2]) / n if pc == ad[i] else 0)
    return out

def blocks(path, fs, ad):
    """function address -> share of the seconds of play it ran in, as a negative number"""
    import numpy as np
    d = path[:-4]; f0 = f1 = 0
    for l in open(d + '/input.log'):
        t = l.split()
        if t[-1] == 'bench:run_start' and not f0: f0 = int(t[1])
        if t[-1] == 'bench:run_end': f1 = int(t[1])
    if not f0: return {}
    a = np.fromfile(path, np.uint32); a = a[:len(a) & ~1].reshape(-1, 2); ms = a[:, 1]
    a = a[(ms >= f0 * 16.6833) & (ms < (f1 or 1 << 30) * 16.6833) & (a[:, 0] >= LO) & (a[:, 0] < HI)]
    sec = np.unique(a[:, 1] // 1000); A = np.array(ad); Z = np.array([z for _, z in fs])
    i = np.searchsorted(A, a[:, 0], 'right') - 1; ok = (i >= 0) & (a[:, 0] < A[i] + Z[i])
    u = np.unique(np.stack([i[ok], a[ok, 1] // 1000]), axis=1)[0]
    return {ad[k]: -n / len(sec) for k, n in zip(*np.unique(u, return_counts=True))}

LOAD_MS = 12000
def stages(run):
    """[(start of the load window, play start, play end, night)] of a run_script.py directory, emulated ms"""
    out, cur, last, prev = [], None, 0, 0
    for l in open(run + '/serial_fields.txt', errors='replace'):
        f, _, t = l.partition('\t')
        if not f.isdigit(): continue
        last = int(f) * 16.6833
        if t.startswith('cold: play start'): cur = [max(prev, last - LOAD_MS), last, None, 'night' in t]
        elif t.startswith('cold: play end') and cur: out.append((cur[0], cur[1], last, cur[3])); cur, prev = None, last
    if cur: out.append((cur[0], cur[1], last, cur[3]))
    return out

def between(run, span):
    """[(from, to)] emulated ms: every stretch between the marks 'A..B' (parts of the mark text in input.log) of a run"""
    out, t, (m0, m1) = [], None, span.split('..')
    for l in open(run + '/input.log', errors='replace'):
        q = l.split(None, 3)
        if len(q) < 4 or q[2] != 'mark': continue
        if t is None and m0 in q[3]: t = int(q[1]) * 16.6833
        elif t is not None and m1 in q[3]: out.append((t, int(q[1]) * 16.6833)); t = None
    if not out: sys.exit('%s: no marks %s' % (run, span))
    return out

def phases(path, fs, ad, scene=None):
    """[(kind, {functions}, {function: share of the seconds of play})] of a block log: a stage load ('day' / 'night') and its play each,
    or with scene = 'NAME:A..B' the functions run between two marks"""
    import numpy as np
    a = np.fromfile(path, np.uint32); a = a[:len(a) & ~1].reshape(-1, 2); a = a[(a[:, 0] >= LO) & (a[:, 0] < HI)]
    A = np.array(ad); Z = np.array([z for _, z in fs]); i = np.searchsorted(A, a[:, 0], 'right') - 1; ok = (i >= 0) & (a[:, 0] < A[i] + Z[i])
    i, ms, out = i[ok], a[ok, 1], []
    ran = lambda t0, t1: {ad[x] for x in np.unique(i[(ms >= t0) & (ms < t1)])}
    if scene:
        name, _, span = scene.partition(':')
        return [(name, set().union(*(ran(*w) for w in between(path[:-4], span))), {})]
    for t0, p0, p1, night in stages(path[:-4]):
        k = (ms >= p0) & (ms < p1); sec = ms[k] // 1000; n = max(len(np.unique(sec)), 1)
        u, c = np.unique(np.unique(i[k] * 1000000 + sec) // 1000000, return_counts=True)
        out.append(('night' if night else 'day', ran(t0, p0), {ad[x]: y / n for x, y in zip(u, c)}))
    return out

def arrange(new, names, size, runs):
    """the order inside the tiers (docstring: scenes); runs: phases() of all logs"""
    sets, share, n = collections.defaultdict(set), collections.Counter(), 0
    for kind, ran, pl in runs:
        sets[kind] |= ran; n += bool(pl)
        for f, r in pl.items(): share[f] += r
    scenes = sorted(sets); at = {x: f for f, ns in names.items() for x in ns}
    held = {x for ns in new.values() for x in ns}
    known = lambda ns: list(dict.fromkeys(at[x] for x in ns if x in at))
    def groups(fl, play):
        """functions with the same scenes side by side, the groups in the order that touches the fewest pages per scene"""
        g = collections.defaultdict(list)
        for f in fl: g[tuple(f in sets[s] for s in scenes) + ((share[f] >= 0.005 * n,) if play else ())].append(f)
        key, wt = list(g), [1] * len(scenes) + [3]
        z = {k: sum(size.get(f, 0) + 3 & ~3 for f in g[k]) for k in key}
        def cost(o):
            c = 0
            for s in range(len(o[0])):
                pos, pg = 0, set()
                for k in o:
                    if k[s] and z[k]: pg.update(range(pos >> 13, (pos + z[k] - 1 >> 13) + 1))   # 8 KiB steps: the tier start moves
                    pos += z[k]
                c += wt[s] * (len({p >> 3 for p in pg}) + 0.2 * (max(pg) - min(pg) >> 3 if pg else 0))
            return c
        best = sorted(key, key=lambda k: [not x for x in k]); low = cost(best) if best else 0
        moved = True
        while moved:                                                          # one group to another place, while that helps
            moved = False
            for i in range(len(best)):
                for j in range(len(best)):
                    o = best[:i] + best[i + 1:]; o.insert(j, best[i]); c = cost(o)
                    if c < low - 1e-9: best, low, moved = o, c, True
        return [f for k in best for f in (sorted(g[k], key=lambda f: -share[f]) if play else g[k])]
    ln = lambda fl: [x for f in fl for x in names[f]]
    for t in ('play', 'day', 'night', 'pt', 'play2'): new[t] = ln(groups(known(new[t]), False)) + [x for x in new[t] if x not in at]
    some = set().union(*sets.values()) | set(share)
    lead = known(new['warm']); lead += [f for f in known(new['rare']) if f in some]
    lead += [f for f in sorted(some) if not held & set(names[f])]
    s = {f for f in lead if f in some}
    new['warm'] = ln(groups([f for f in lead if f in s], True)) + [x for x in new['warm'] if at.get(x) not in s]
    s = set(new['warm']); new['rare'] = [x for x in new['rare'] if x not in s]

def read_order(path):
    tiers = [(None, [])]
    for l in open(path):
        l = l.strip()
        if l.startswith('#tier '): tiers.append((l[6:].strip(), []))
        elif l and not l.startswith('#'): tiers[-1][1].append(l)
    return tiers

def write(dst, new, names, size, runs):
    if runs: arrange(new, names, size, runs)
    seen = set()                                                              # a name of several objects (statics): its first place counts
    with open(dst, 'w') as o:
        for t, ns in new.items():
            new[t] = [n for n in dict.fromkeys(ns) if n not in seen]; seen.update(new[t])
            o.write('#tier %s\n' % t + ''.join(n + '\n' for n in new[t]))

def main():
    a = sys.argv[1:]
    head = 22
    if '--head' in a: i = a.index('--head'); head = float(a[i + 1]); del a[i:i + 2]
    report, same = '--report' in a, '--keep' in a
    for x in ('--report', '--keep'):
        if x in a: a.remove(x)
    elf, src, dst, *rest = a
    fs, names = syms(elf); ad = [x[0] for x in fs]; size = dict(fs)
    vu = next((x for x, ns in names.items() if '__cold_game_end' in ns), HI)   # VU1 microcode: ranked by the same tiers, placed past the game code
    stages, runs, kind, other = [], [], None, {}
    at = {n: x for x, ns in names.items() for n in ns}
    fault = {}
    for x in rest:
        if x in ('--day', '--night', '--fault', '--scene'): kind = x[2:]; continue
        if kind == 'fault':
            on = 0; e, _, x = x.rpartition(':')
            if e and e not in other: other[e] = syms(e)
            f2, n2 = other[e] if e else (fs, names); a2 = [f[0] for f in f2]
            for l in open(x, errors='replace'):
                if re.match('cold: play (start|end)', l): on = l.startswith('cold: play start')
                m = re.match(r'cold: pi \d+ (\w+)', l) if on else None
                if m:
                    pc = int(m[1], 16); i = bisect.bisect_right(a2, pc) - 1
                    f = next((at[n] for n in n2[a2[i]] if n in at), None) if i >= 0 and pc < a2[i] + f2[i][1] else None
                    if f is not None: fault[f] = 1
            continue
        s, _, d = x.partition('='); run, share = {}, {}
        scene = s if kind == 'scene' else None
        for p in d.split(','):
            e, _, q = p.rpartition(':')
            rd = blocks if q.endswith('.blk') else window
            if rd is blocks:                                                         # the loads and plays of the log, all stages of it
                if e and e not in other: other[e] = syms(e)
                f2, n2 = other[e] if e else (fs, names)
                own = lambda f: f if not e else next((at[n] for n in n2[f] if n in at), None)
                runs += [(n, {own(f) for f in ld} - {None}, {own(f): r for f, r in pl.items() if own(f) is not None}) for n, ld, pl in phases(q, f2, [x[0] for x in f2], scene)]
                if same or scene: continue
            if not e: w = rd(q, fs, ad)
            else:
                if e not in other: other[e] = syms(e)
                f2, n2 = other[e]; w = {}
                for f, r in rd(q, f2, [x[0] for x in f2]).items():
                    f = next((at[n] for n in n2[f] if n in at), None)
                    if f is not None: w[f] = r if r < 0 else max(w.get(f, 0), r)
            for f, r in w.items():
                if r < 0: share[f] = max(share.get(f, 0), -r); run.setdefault(f, 0)
                else: run[f] = max(run.get(f, 0), r); share[f] = 1
        if same or scene: continue
        stages.append((s, kind, run, share))
        ev = [f for f, r in run.items() if r >= 0.5]
        print('%-8s %-5s ran %4d functions, %4d KiB, on %2d pages; every update %4d, %4d KiB, on %2d pages' % (s, kind, len(run),
              sum(size[f] for f in run) >> 10, len({f >> 16 for f in run}), len(ev), sum(size[f] for f in ev) >> 10, len({f >> 16 for f in ev})))
    if report: return
    old = read_order(src)
    if same:
        new = collections.OrderedDict((t, ns) for t, ns in old if t)
        runs.append(('fault', {f for f in fault if not any(set(new.get(t, ())) & set(names[f]) for t in ('play', 'day', 'night', 'pt', 'play2', 'menu', 'load'))}, {}))
        return write(dst, new, names, size, runs)
    day, night, some = collections.Counter(), collections.Counter(), collections.Counter()
    kinds = collections.defaultdict(set)
    for _, k, run, share in stages:
        for f, r in run.items():
            some[f] += share[f]
            if share[f] >= 0.1: kinds[f].add(k)
            if r >= 0.5: (day if k == 'day' else night)[f] += 1
    rank = {}
    for i, n in enumerate(n for _, ns in old for n in ns): rank.setdefault(n, i)
    rk = lambda f: min((rank[n] for n in names[f] if n in rank), default=1 << 30)
    ev = set(day) | set(night)
    both = sorted((f for f in ev if len(kinds[f]) > 1), key=lambda f: (-min(day[f], night[f]), -day[f] - night[f], rk(f), f))
    dayo = sorted((f for f in day if len(kinds[f]) < 2), key=lambda f: (-day[f], rk(f), f))
    nito = sorted((f for f in night if len(kinds[f]) < 2), key=lambda f: (-night[f], rk(f), f))
    rare = sorted((f for f in some if f not in day and f not in night), key=lambda f: (-some[f], rk(f), f))
    T = {t: ns for t, ns in old}
    base = {n for t in ('pt', 'menu', 'load') for n in T.get(t, ())}   # what the menus and stage loads run stays with them unless play runs it often
    rare = [f for f in rare if some[f] >= 1 or not any(n in base for n in names[f])]
    some = {f: r for f, r in some.items() if f in ev} | {f: some[f] for f in rare}
    head_t = {n for t in ('play', 'day', 'night', 'pt', 'play2', 'menu', 'load') for n in T.get(t, ())}
    fault = [f for f in fault if f not in some and not any(n in head_t for n in names[f])]
    moved = {n for f in list(some) + fault for n in names[f]}
    by = {n: f for f, ns in names.items() for n in ns}
    ln = lambda fl: [n for f in fl for n in names[f] if n != '__cold_game_end']        # every alias: coldsplit.py ranks an object by any of its names
    keep = lambda ns: [n for n in ns if n not in moved]
    new = collections.OrderedDict()
    new['play'] = ln(both)
    new['day'] = ln(dayo)
    new['night'] = ln(nito)
    new['pt'] = keep(T['pt'])
    run2, rest2 = ln(rare), keep(T['play']) + keep(T.get('day', [])) + keep(T['night']) + keep(T['play2'])
    b = lambda ns: sum(size.get(f, 0) * (f < vu) for f in {by[n] for n in ns if n in by})
    fixed = b(new['play']) + b(new['day']) + b(new['night']) + b(new['pt']) + b(keep(T['menu'])) + b(keep(T['load']))
    room = int((head - 0.15) * 65536) - fixed                # 0.15: alignment and page-end gaps
    fit, k = 0, 0
    rest2 = run2 + rest2
    while k < len(rest2):
        z = b([rest2[k]])
        if fit + z > room: break
        fit += z; k += 1
    new['play2'] = rest2[:k]
    if k < len(rest2): print('play2 ends at a share sum of %.2f stages' % some.get(by.get(rest2[k]), 0))
    new['menu'], new['load'] = keep(T['menu']), keep(T['load'])
    new['warm'] = rest2[k:] + ln(fault) + keep(T.get('next', [])) + keep(T['warm'])   # tests/mem/coldnext.py makes the next tier again
    new['rare'] = keep(T['rare'])
    write(dst, new, names, size, runs)
    pos = 0
    for t, ns in new.items():
        print('%-6s %5d names %5d KiB, starts at page %5.2f (was %d names, %d KiB)' % (t, len(ns), b(ns) >> 10, pos / 65536, len(T.get(t, ())), b(T.get(t, ())) >> 10)); pos += b(ns)
    print('common %d KiB, day only %d KiB, night only %d KiB, some updates %d KiB; from the old gameplay tiers to warm %d KiB' % (sum(map(size.get, both)) >> 10,
          sum(map(size.get, dayo)) >> 10, sum(map(size.get, nito)) >> 10, sum(map(size.get, rare)) >> 10, b(rest2[k:]) >> 10))

if __name__ == '__main__': main()
