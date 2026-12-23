#!/usr/bin/env python3
"""One cold code order for all stages: each stage, mission and boss gets the code of its updates on few 64 KiB pages.

usage: coldall.py ELF ORDER_IN ORDER_OUT --objs TABLE LOG.blk [OTHER.elf:LOG.blk ..] [--extra NAMES.tsv ..] [--core SHARE] [--lead PAGES] [--leave UNIT[,UNIT]] [--hot DIR]
  ELF, TABLE, LOG.blk   as for coldreplay.py (the log's run directory LOG/ gives the play stretches; steps of 100 ms)
  --extra   NAME=day|night:FILE, one function name per line: a scene without a block log (cache simulator window), only its every-update set
  --core    share of the stages of a kind that must need a function before it goes to a pinned tier (default 0.2)
  --lead    pages of play2 that stay before the stage groups (default 0)
  --leave   leave these play stretches (LOG#K) out: test of the order on a stage it has not seen
  --hot     writes DIR/ovl_LOG.txt with the overlay functions of every stretch as "P pc count" lines (tools/overlays.py hot)
A stage needs a function when some 5 s stretch of its play runs it in 8 of 10 windows of 500 ms (a boss phase or a fight is shorter than the play).
Tiers: needed in both kinds of stage, in enough of them (--core)  -> play; in enough stages of one kind -> day / night;
needed in fewer stages (bosses, mission objects, one stage's own objects) -> stage groups at the front of play2: the functions with the same
stages side by side, groups ordered so that every stage touches the fewest pages. VU1 microcode likewise (its groups lead the next tier,
which puts them right after the pinned microcode); what ran in a play at all but lies in warm / rare goes to the end
of next (a boss phase began with 8 pages from the disc, 1.6 s); everything else keeps its place. What of play2 then
does not fit in the VRAM head goes to the front of the next tier. A function already in play, day or night only moves when the other kind needs it."""
import sys, os, collections
import numpy as np
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from coldexec import read_order
from coldreplay import Layout, load_log, PG, HEAD, OVL
SKIP = ('__ZL3Getv', '__ZL6ParamUP4Selfi.isra.0')          # statics of several objects: the name does not say which one ran

def need(seg, win=500, span=10, least=0.8):
    """units a stretch needs; {unit: share of all windows}"""
    ms, u = seg
    if not len(ms): return set(), {}
    w = (ms - ms[0]) // win; n = int(w.max()) + 1; x = np.unique(np.stack([u, w]), axis=1); uu, ix = np.unique(x[0], return_inverse=True)
    m = np.zeros((len(uu), n + 1), np.int32); m[ix, x[1] + 1] = 1; c = m.cumsum(1); sp = min(span, n)
    best = (c[:, sp:] - c[:, :-sp]).max(1) / sp
    return set(uu[best >= least].tolist()), dict(zip(uu.tolist(), (c[:, -1] / n).tolist()))

def seriate(groups, size, units):
    """groups (tuple of stages -> functions) in the order that touches the fewest pages, summed over the stages"""
    z = {k: sum(size[f] for f in g) for k, g in groups.items()}
    def cost(o):
        first, last, c, pos = {}, {}, 0, 0
        seen = collections.defaultdict(set)
        for k in o:
            r = range(pos >> 13, (pos + max(z[k], 1) - 1 >> 13) + 1); pos += z[k]
            for u in k: seen[u].update(r)
        return sum(len({p + d >> 3 for p in s}) for s in seen.values() for d in (0, 2, 4, 6)) / 4 + sum((max(s) - min(s)) / 80 for s in seen.values())
    best = []                                                    # greedy start: next the group most alike, by bytes
    left = sorted(groups, key=lambda k: (-len(k), -z[k]))
    while left:
        k = left[0] if not best else max(left, key=lambda k: (len(set(k) & set(best[-1])) / len(set(k) | set(best[-1])), z[k])); left.remove(k); best.append(k)
    low, moved = cost(best), True
    rounds = 0
    while moved and rounds < 6:
        moved = False; rounds += 1
        for g in list(best):
            i = best.index(g); r = best[:i] + best[i + 1:]
            c, j = min((cost(r[:j] + [g] + r[j:]), j) for j in range(0, len(r) + 1, max(1, len(r) // 40)))
            if c < low - 1e-9: best, low, moved = r[:j] + [g] + r[j:], c, True
    return best

def main():
    a = sys.argv[1:]
    def opt(n, d=None):
        if n not in a: return d
        i = a.index(n); v = a[i + 1]; del a[i:i + 2]; return v
    objs, core, lead, leave, hot = opt('--objs'), float(opt('--core', 0.2)), float(opt('--lead', 0)), set((opt('--leave') or '').split(',')), opt('--hot')
    extra = []
    while '--extra' in a: extra.append(opt('--extra'))
    elf, src, dst, *logs = a
    lay = Layout(elf, objs); every = lay.game + lay.vu; ng = len(lay.game); U = []
    name = lambda u: lay.names[every[u][0]]
    for p in logs:
        for k, (night, _, pl) in enumerate(load_log(p, lay)):
            n = '%s#%d' % (os.path.basename(p)[:-4], k); s, share = need(pl)
            if len(pl[0]) and pl[0][-1] - pl[0][0] >= 5000 and n not in leave: U.append((n, night, {u for u in s if u >= 0}, share))
    for x in extra:
        n, _, f = x.partition('='); k, _, f = f.partition(':')
        if n not in leave: U.append((n, k == 'night', {lay.unit[l.strip()] for l in open(f) if l.strip() in lay.unit}, {}))
    old = read_order(src); tier, rank = {}, {}
    for t, ns in old:
        for n in ns: tier.setdefault(n, t); rank.setdefault(n, len(rank))
    tof = lambda u: tier.get(min((n for n in name(u) if n in rank), key=rank.get, default=None))
    D, N = [u for u in U if not u[1]], [u for u in U if u[1]]
    d = collections.Counter(f for u in D for f in u[2]); n = collections.Counter(f for u in N for f in u[2])
    in_d = collections.Counter(f for u in D for f, s in u[3].items() if s >= 0.1); in_n = collections.Counter(f for u in N for f, s in u[3].items() if s >= 0.1)
    enough = lambda c, l, x=1: c >= max(2, core * x * len(l))
    move, groups, vgroups = {}, collections.defaultdict(list), collections.defaultdict(list)
    for f in sorted(set(d) | set(n)):
        t = tof(f)
        if t == 'play' or any(x in SKIP for x in name(f)): continue
        if f >= ng: want = 'play' if enough(d[f], D, 2) or enough(n[f], N, 2) else None                 # pinned in every stage, at most 3 pages
        else: want = 'play' if enough(d[f], D) and enough(n[f], N) else 'day' if enough(d[f], D) else 'night' if enough(n[f], N) else None
        if want and {t, want} == {'day', 'night'}: want = 'play'
        if f >= ng:                                              # VU1 microcode: one range for the tiers before menu, past the game code
            if want: move[f] = 'play' if t not in ('play', 'day', 'night', 'pt', 'play2') else None
            elif t not in ('play', 'day', 'night', 'pt', 'play2'): vgroups[tuple(i for i, u in enumerate(U) if f in u[2])].append(f)
            continue
        if want: move[f] = want if want != t else None
        elif t not in ('day', 'night') : groups[tuple(i for i, u in enumerate(U) if f in u[2])].append(f)
    move = {f: t for f, t in move.items() if t}
    size = {f: every[f][1] + 3 & ~3 for f in range(len(every))}
    seq = [f for k in seriate(groups, size, U) for f in sorted(groups[k], key=lambda f: every[f][0])]
    vseq = [f for k in seriate(vgroups, size, U) for f in sorted(vgroups[k], key=lambda f: every[f][0])]
    ran = collections.Counter(f for u in U for f in u[3] if 0 <= f < ng and tof(f) in ('warm', 'rare', None))
    once = [f for f, _ in sorted(ran.items(), key=lambda x: (-x[1], every[x[0]][0])) if f not in move and f not in seq and not any(x in SKIP for x in name(f))]
    gone = {x for f in list(move) + seq + vseq + once for x in name(f)}
    new = collections.OrderedDict((t, [x for x in ns if x not in gone]) for t, ns in old if t)
    for t in ('play', 'day', 'night'): new[t] += [x for f in move if move[f] == t for x in name(f)]
    by = {x: f for f in range(ng) for x in name(f)}; b = lambda ns: sum(size[f] for f in {by[x] for x in ns if x in by})
    top, z = 0, 0
    while top < len(new['play2']) and z < lead * PG: z += b([new['play2'][top]]); top += 1
    grp = [x for f in seq for x in name(f)]; new['play2'] = new['play2'][:top] + grp + new['play2'][top:]
    fixed = sum(b(new[t]) for t in ('play', 'day', 'night', 'pt', 'menu', 'load')); room = int((HEAD - 0.2) * PG) - fixed; k = z = 0
    while k < len(new['play2']) and z + b([new['play2'][k]]) <= room: z += b([new['play2'][k]]); k += 1
    new['next'] = new['play2'][k:] + new['next']; new['play2'] = new['play2'][:k]
    new['next'] = [x for f in vseq for x in name(f)] + new['next']
    new['next'] += [x for f in once for x in name(f)]
    with open(dst, 'w') as o:
        for t, ns in new.items(): o.write('#tier %s\n' % t + ''.join(x + '\n' for x in dict.fromkeys(ns)))
    print('%d day and %d night stretches; to play / day / night: %s; stage groups %d, %d functions, %.0f KiB; VU1 groups %d, %.0f KiB; seldom in a play, from warm / rare to next %d (%.0f KiB)' % (len(D), len(N),
          ' / '.join('%d (%.0f KiB)' % (sum(t == x for t in move.values()), sum(size[f] for f in move if move[f] == x) / 1024) for x in ('play', 'day', 'night')),
          len(groups), len(seq), sum(size[f] for f in seq) / 1024, len(vgroups), sum(size[f] for f in vseq) / 1024, len(once), sum(size[f] for f in once) / 1024))
    if hot:
        os.makedirs(hot, exist_ok=True)
        for p in logs:
            raw = np.fromfile(p.rpartition(':')[2], np.uint32); raw = raw[:len(raw) & ~1].reshape(-1, 2)
            from coldexec import stages
            with open('%s/ovl_%s.txt' % (hot, os.path.basename(p)[:-4]), 'w') as o:
                for _, p0, p1, _ in stages(p.rpartition(':')[2][:-4]):
                    r = raw[(raw[:, 1] >= p0) & (raw[:, 1] < p1) & (raw[:, 0] >= OVL)]
                    if len(r) and p1 - p0 >= 5000: o.writelines('P %x 1 0\n' % x for x in sorted(need((r[:, 1].astype(np.int64), r[:, 0].astype(np.int64)))[0]))

if __name__ == '__main__': main()
