#!/usr/bin/env python3
"""Replay of the code page traffic of recorded runs on a cold order that is not built yet: the 64 KiB frame clock (dc_vmem.c
pick_victim), the stage pins and their exchange (dc_cold.c play_watch / play_hot), the VRAM head and victim slots.

usage: coldreplay.py ELF ORDER[,ORDER..] LOG.blk [LOG.blk ..] [--objs TABLE] [--frames N[,N..]] [--slots N] [--stages] [--storm] [--passes N] [--pages SEG] [--scene 'NAME:A..B=LOG.blk' ..]
       coldreplay.py --table build/game/objs.list OUT      (in a build tree) which functions share an object
  ELF     any ELF of these sources (function sizes)
  ORDER   src/mem/cold_order.txt or a candidate; '-' = the layout of ELF itself
  TABLE   coldsplit.py moves whole objects; without the table each function counts as one, and the tiers start up to 0.8 pages early
  LOG.blk block log of a run (docs/SH4_PERF.md "Which code a stage runs"), or OTHER.elf:LOG.blk when another ELF ran. Its run_script.py
          directory is LOG/ (serial_fields.txt: "cold: play start" / "cold: play end"). FLYCAST_BLOCKLOG_MS sets the resolution: inside
          one step only the first run of each block is known, so a page that comes and goes twice in a step counts once.
          1000 ms shows which order is better, 20 ms comes near the counts of the serial log.
--storm: dc_cold.c play_storm too (pins looked at after 16 page-ins in 8 updates, the page unused longest goes), a step counts as an update.
--passes N: every step's pages N times in the order of their first run, for the rounds inside a step that the log does not hold.
Per stage of a log two segments: load = the LOAD_MS (12 s) before the play start (stage init, one update without a flip: the freeze the
player sees and dc_hwwatch.c times), play = the rest up to the play end.
--scene: the time between two marks of LOG/input.log (each time they come), no stage pins. Printed: copies from VRAM / pages from the disc."""
import sys, os, re, collections, itertools
import numpy as np
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from coldexec import syms, read_order, stages, between, LO, HI
HEAD, PG = 22, 65536
OVL = 0x60000000
SYMS = {}

def tiers_at(elf):
    import subprocess
    out = {}
    for l in subprocess.run([os.environ.get('NM', 'sh-elf-nm'), elf], capture_output=True, text=True, check=True).stdout.splitlines():
        p = l.split()
        if p[-1].startswith('__cold_'): out[p[-1][7:].replace('tier_', '')] = int(p[0], 16) - LO
    return out

class Layout:
    """coldsplit.py's placement without the link"""
    def __init__(s, elf, objs=None):
        fs, s.names = syms(elf); s.elf = tiers_at(elf)
        end = s.elf['game_end'] + LO
        s.game = [(a, z) for a, z in fs if a < end]; s.vu = [(a, z) for a, z in fs if a >= end]
        s.unit = {n: k for k, (a, _) in enumerate(s.game + s.vu) for n in s.names[a]}
        s.obj = [[k] for k in range(len(s.game))]                              # units that move together
        size, more = {}, {}
        if objs:
            s.obj, seen = [], set()
            for l in open(objs):
                z, *ns = l.split(); g = [s.unit[n] for n in ns if s.unit.get(n, 1 << 30) < len(s.game)]
                g = [k for k in dict.fromkeys(g) if k not in seen]; seen.update(g)
                if g: size[len(s.obj)] = int(z); more[len(s.obj)] = ns; s.obj.append(g)      # ranked by weak names another object defines too
            of = {k: j for j, g in enumerate(s.obj) for k in g}
            for j, g in enumerate(s.obj):                                         # helpers without a name of their own in the table, in front of the named function: up to the object's size
                left = size[j] - sum(s.game[k][1] + 3 & ~3 for k in g); k = min(g) - 1
                while k >= 0 and k not in of and s.game[k][1] <= left + 3: of[k] = j; g.insert(0, k); left -= s.game[k][1] + 3 & ~3; k -= 1
            for k in range(len(s.game)):                                          # a static whose name other objects use too: part of the object in front of it
                if k in of: continue
                of[k] = of.get(k - 1, 0); s.obj[of[k]].append(k)
        s.size = [size.get(j) or sum(s.game[k][1] + 3 & ~3 for k in g) for j, g in enumerate(s.obj)]
        s.rankby = [more.get(j) or [n for k in g for n in s.names[s.game[k][0]]] for j, g in enumerate(s.obj)]
    def own(s):
        return [(a - LO) // PG for a, _ in s.game + s.vu], s.elf
    def place(s, path):
        rank, start, k = {}, [], 0
        for t, ns in read_order(path)[1:]:
            start.append((k, t)); k += 1
            for n in ns: rank.setdefault(n, k); k += 1
        key = [min((rank[n] for n in ns if n in rank), default=1 << 30) for ns in s.rankby]
        idx = sorted(range(len(key)), key=key.__getitem__); at, page, pos = {}, [0] * len(s.game), 0
        cut = [int(np.searchsorted([key[i] for i in idx], r)) for r, _ in start] + [len(idx)]
        for (_, t), i0, i1 in zip(start, cut, cut[1:]):
            at[t] = pos; q = collections.deque(idx[i0:i1])
            while q:
                fit = lambda i: pos % PG + s.size[i] <= PG
                j = next((j for j in range(min(len(q), 512)) if fit(q[j])), None)       # an object that would straddle waits for the next page
                if j is None: pos = (pos + PG - 1) // PG * PG; j = 0
                i = q[j]; del q[j]
                for k in s.obj[i]: page[k] = pos // PG
                pos += s.size[i] + 3 & ~3
        at['game_end'] = at['vu1_play'] = pos; menu = next((r for r, t in start if t == 'menu'), 1 << 30)    # then the VU1 microcode: that of the tiers before menu first
        key = [min((rank[n] for n in s.names[a] if n in rank), default=1 << 30) for a, _ in s.vu]; page += [0] * len(s.vu); g = len(s.game)
        for part in (0, 1):
            q = collections.deque(i for i in sorted(range(len(key)), key=key.__getitem__) if (key[i] >= menu) == part)
            while q:
                fit = lambda i: (pos + 3 & ~3) % PG + s.vu[i][1] <= PG
                j = next((j for j in range(min(len(q), 512)) if fit(q[j])), None)
                if j is None: pos = (pos + PG - 1) // PG * PG; j = 0
                i = q[j]; del q[j]; pos = pos + 3 & ~3; page[g + i] = pos // PG; pos += s.vu[i][1]
            if not part: at['vu1_play_end'] = pos
        return page, at

def load_log(path, lay, scene=None):
    """[(night, load, play)], a segment = (step number, unit) of every first run in a step; overlay window page k = unit -1-k"""
    e, _, blk = path.rpartition(':')
    if e:
        if e not in SYMS: SYMS[e] = syms(e)
        fs, names = SYMS[e]; num = np.array([next((lay.unit[n] for n in names[a] if n in lay.unit), 1 << 20) for a, _ in fs])
    else: fs = lay.game + lay.vu; num = np.arange(len(fs))
    ad, sz = np.array([a for a, _ in fs]), np.array([z for _, z in fs])
    a = np.fromfile(blk, np.uint32); a = a[:len(a) & ~1].reshape(-1, 2).astype(np.int64)
    d = np.diff(a[:, 1]); step = max(int(np.median(d[d > 0])), 1) if len(a) else 1
    ms = np.unique(a[:, 1]); out = []
    def cut(t0, t1):
        b = a[(a[:, 1] >= t0) & (a[:, 1] < t1)]
        i = np.maximum(np.searchsorted(ad, b[:, 0], 'right') - 1, 0)
        u = np.where((b[:, 0] >= LO) & (b[:, 0] < ad[i] + sz[i]), num[i], 1 << 20)
        u = np.where((b[:, 0] >= OVL) & (b[:, 0] < OVL + 0x1000000), -1 - (b[:, 0] - OVL >> 16), u)
        ok = u != 1 << 20
        return b[ok, 1], u[ok]
    if scene: return [(None, cut(*w), None) for w in between(blk[:-4], scene.partition(':')[2])]
    for t0, p0, p1, night in stages(blk[:-4]): out.append((night, cut(t0, p0), cut(p0, p1)))
    return out

class Replay:
    def __init__(s, page, at, frames, slots, spare=6):
        s.page = np.array(page); s.at = {'day': at.get('night'), **at}; s.n = frames; s.slots = slots; s.spare = spare
        s.fr = [None] * frames; s.pin = [0] * frames; s.ref = [0] * frames; s.ld = [-1] * frames; s.hand = s.gen = 0
        s.where = {}; s.vic = collections.OrderedDict(); s.count()
    ps = (16, 2, 8, 4)                                                          # PS_MIN, page-ins of a page that gets a pin, flips they count for, EP_FLIPS
    def count(s):
        r = (getattr(s, 'l2', 0), getattr(s, 'disc', 0)); s.l2 = s.disc = 0; s.per = collections.Counter(); return r
    def touch(s, pg):
        i = s.where.get(pg)
        if i is not None:
            if s.ld[i] != s.gen: s.ld[i] = s.gen; s.ref[i] = 1        # a UTLB load
            return
        for k in range(4 * s.n):
            i = s.hand; s.hand = (i + 1) % s.n
            if s.pin[i]: continue
            if s.fr[i] is None: break
            if s.ref[i]: s.ref[i] = 0; continue
            if s.ld[i] == s.gen and k < 2 * s.n: continue
            break
        o = s.fr[i]
        if o is not None:
            del s.where[o]
            if s.ld[i] == s.gen: s.gen += 1
            if o >= HEAD:
                s.vic[o] = 1; s.vic.move_to_end(o)
                if len(s.vic) > s.slots: s.vic.popitem(last=False)
        if pg < HEAD or pg in s.vic: s.l2 += 1
        else: s.disc += 1
        s.per[pg] += 1; s.fr[i] = pg; s.where[pg] = i; s.ref[i] = 1; s.ld[i] = s.gen
        s.win[pg] = s.win.get(pg, 0) + 1
    def pages(s, seg):
        """(ms, page) without the repeats of one page in a row"""
        ms, u = seg; p = np.where(u < 0, 255 - u, s.page[np.maximum(u, 0)])
        k = np.ones(len(p), bool); k[1:] = p[1:] != p[:-1]
        return zip(ms[k].tolist(), p[k].tolist())
    def load(s, seg):
        s.win = {}
        for i in range(s.n): s.pin[i] = 0
        for p in range(max(s.at.get('next', s.at['warm']) // PG, HEAD), (s.at.get('event', s.at['rare']) - 1) // PG + 1):       # warm_load
            if p not in s.where and p not in s.vic: s.touch(p)
        s.count()
        for _, p in s.pages(seg): s.touch(p)
    def play(s, seg, night):
        at = s.at; q = list(s.pages(seg)); ovl = sorted({p for _, p in q if p >= 256})
        want = [w for w in (next((p for p in ovl if p < 288), None), next((p for p in ovl if p >= 288), None)) if w]   # hot prefix of each window: about a page
        want += list(range(at['vu1_play'] // PG, (at['vu1_play_end'] - 1) // PG + 1))[:3]
        for a, b in ((at['play'], at['day']), (at['night'], at['pt']) if night else (at['day'], at['night']), (at['pt'], at['menu'])):
            want += [p for p in range(a // PG, (b + PG - 1) // PG) if p not in want]
        for p in dict.fromkeys(want):
            if sum(s.pin) + s.spare >= s.n: break
            s.touch(p); s.pin[s.where[p]] = 1
        s.count(); s.win, used, t0, swaps = {}, collections.defaultdict(set), None, 0
        vu = set(range(at['vu1_play'] // PG, (at['vu1_play_end'] - 1) // PG + 1)); s.swaps = 0
        lost, born, flip, fg, ps_n, ps_gen = {}, {}, 0, [s.gen] * 2, 0, s.gen     # dc_cold.c play_storm
        def trade(hot, cand):                                                  # cand: frames, the one to give up first
            nonlocal swaps
            i = next((i for i in cand if not (s.storm and flip - born.get(s.fr[i], -99) < 8)), None)
            if i is None: return 0
            if hot not in s.where: s.touch(hot)
            if s.pin[i] and s.fr[i] != hot: s.pin[i] = 0; lost[s.fr[i]] = flip
            s.pin[s.where[hot]] = 1; born[hot] = flip; swaps += 1; s.swaps += 1; return 1
        steps = [(ms, [p for _, p in g]) for ms, g in itertools.groupby(q, key=lambda x: x[0])]
        for ms, ps in steps:
            if t0 is None: t0 = ms
            flip += 1; s.gen += s.storm and flip % s.ps[3] == 0 and s.gen == fg[0]; fg = [s.gen, fg[0]] if flip % s.ps[3] == 0 else fg                                     # a step stands for an update
            if flip % s.ps[2] == 0:
                ps_n = 0; ps_gen = s.gen                   # a storm: so many page-ins in a few updates
            if ms - t0 >= 2000:                                                # play_hot
                for n, hot in sorted(((n, h) for h, n in s.win.items() if n >= 4), reverse=True)[:6]:
                    if swaps >= 12: break
                    if 320 <= hot: continue                    # the bound of the key before play_storm
                    if hot in s.where and s.pin[s.where[hot]] or s.storm and flip - lost.get(hot, -99) < 8: continue
                    if hot not in s.where: s.touch(hot)
                    cool = sorted((len(used[s.fr[i]]), i) for i in range(s.n) if s.pin[i] and (s.fr[i] < HEAD or s.fr[i] in vu and not used[s.fr[i]]))
                    if not cool or cool[0][0] > (2 if n >= 48 else 1 if n >= 12 else 0) or not trade(hot, [i for _, i in cool[:1]]): break
                s.win, t0 = {}, ms; used.clear(); ps_n = 0; ps_gen = s.gen
            for p in ps * s.passes:
                used[p].add((ms - t0) // 250); c = s.l2 + s.disc; s.touch(p); c = s.l2 + s.disc - c; ps_n += c
                if not s.storm or ps_n < s.ps[0]: continue
                old = min(ps_gen, fg[1])
                for n, hot in sorted(((n, h) for h, n in s.win.items() if n >= s.ps[1]), reverse=True)[:6]:
                    if hot in s.where and s.pin[s.where[hot]] or flip - lost.get(hot, -99) < 8: continue
                    if not trade(hot, [i for _, i in sorted((s.ld[i], i) for i in range(s.n) if s.pin[i] and s.ld[i] < old)]): break
                    s.win.pop(hot)
                ps_n = 0; ps_gen = s.gen

def main():
    a = sys.argv[1:]
    if a[0] == '--table':
        from coldsplit import nm_defs, text_info
        fl = [f for f in open(a[1]).read().split() if f.endswith('.o')]; d, t = nm_defs(fl), text_info(fl)
        with open(a[2], 'w') as o: o.writelines('%d %s\n' % (t[f]['.text'][0], ' '.join(n for n, _ in d[f])) for f in fl if d.get(f) and t[f].get('.text', (0,))[0])
        return
    def opt(n, d):
        if n not in a: return d
        i = a.index(n); v = a[i + 1]; del a[i:i + 2]; return v
    frames = [int(x) for x in opt('--frames', '25').split(',')]; slots = int(opt('--slots', '30')); show = opt('--pages', None)
    storm, passes = '--storm' in a, int(opt('--passes', '1'))
    if storm: a.remove('--storm')
    per = '--stages' in a
    if per: a.remove('--stages')
    objs = opt('--objs', None); lay = Layout(a[0], objs); scenes = []
    while '--scene' in a:
        i = a.index('--scene'); n, _, p = a[i + 1].partition('='); del a[i:i + 2]; scenes.append((n, p))
    logs = [(p, load_log(p, lay)) for p in a[2:]] + [(n.partition(':')[0] + '.blk', load_log(p, lay, n)) for n, p in scenes]
    for o in a[1].split(','):
        page, at = lay.own() if o == '-' else lay.place(o)
        print('%s: tiers at page %s' % (o, ', '.join('%s %.2f' % (t, v / PG) for t, v in sorted(at.items(), key=lambda x: x[1]) if t not in ('start', 'end'))))
        for n in frames:
            tot = [0] * 4; k = 0
            for p, segs in logs:
                r = Replay(page, at, n, slots); r.storm, r.passes = storm, passes
                for night, ld, pl in segs:
                    r.load(ld); pages = r.per; x = r.count()
                    if pl is None:
                        print('  scene %s: %d copies / %d disc in %.0f s' % (os.path.basename(p)[:-4], *x, (ld[0][-1] - ld[0][0]) / 1000))
                        if show: print('   ', ' '.join('%d:%d' % q for q in pages.most_common(60)))
                        continue
                    r.play(pl, night); y = r.count()
                    sec = (pl[0][-1] - pl[0][0]) / 1000 if len(pl[0]) else 0
                    if per: print('  %-14s #%-2d %-5s load %5d / %3d   play %5d / %3d in %4.0f s, %d swaps' % (os.path.basename(p)[:-4], k, 'night' if night else 'day', *x, *y, sec, r.swaps))
                    if show and int(show) == k: print('   ', ' '.join('%d:%d' % q for q in pages.most_common(60)))
                    tot = [t + z for t, z in zip(tot, x + y)]; k += 1
            print('  %d frames, %d stages: load %d copies / %d disc, play %d copies / %d disc' % (n, k, *tot))

if __name__ == '__main__': main()
