#!/usr/bin/env python3
"""src/mem/cold_order.txt brought up to date with what recorded runs did, and code no run has touched laid out by the program's structure.

usage: cold_order.py ELF ORDER_IN ORDER_OUT --objs TABLE [--holdout RUN ..] RUN [RUN ..]
  ELF     any build of these sources (function sizes, calls, tables of methods)
  TABLE   tests/mem/coldreplay.py --table build/game/objs.list TABLE, in the build tree of an ELF
  RUN     [OTHER.elf:]FILE.blk     block log, its run_script.py directory beside it (tests/mem/coldreplay.py): every function that ran, or
          [OTHER.elf:]SERIAL.txt   serial log (serial.txt, serial_fields.txt): the lines "cold: pi N ADDRESS disc", one function a page-in
          OTHER.elf = the ELF that ran, when it is not ELF; functions are matched by name
play, day, night, pt, play2, menu and load stay as they are, and so do warm and next apart from what is added: most logs those were learned from
are gone, a new fit would lose the stages nobody records again. What moves goes to whole new pages in front of the last page of next:
  often  what runs all the time on a page that holds little else of the kind: such a page is thrown out and comes back update after update, one page for
         a function of 80 bytes. A block log shows them: run in OFTEN of the half seconds of a play, their page holds less than LONE bytes of such
         code in it; so do the lines "cold: pl" of a serial (pages that came back, function, count): BACK and more in one print (2 s). Those that run most,
         over all runs, first. Of next, warm, rare or no tier: one of play2, day or night stays, other stages have it in a pinned page
  next   objects of rare or no tier that stage play ran. What is in warm stays: its pages are in VRAM, and moving what one stage runs out of them
         gave the stages without a log 20 % more page copies (runs held out, replay)
  warm   objects of rare or no tier that ran outside play again and again: in two loads or two stretches between plays, or in two page-ins and more
         of one run; then others that ran outside play, as far as the last new page has room
Idle objects (no run, no list names them) fill the places that become free, so every other page keeps what it holds.
Printed: what runs all the time but is in one of the tiers that stay (another kind of stage has it in a pinned page). The small ones of these
belong into src/mem/hot.txt (resident).
rare:    first the other objects that ran, those of the same runs side by side; then the untouched ones, page by page (structure()): objects tied by
         calls, by standing side by side in a table of methods (vtable) and by their address in the PS2 program share a page.
Functions that src/mem/hot.txt names are resident: left out, also where ELF still has them in .cold.
VU1 programs that ran in play and stand in no list go to the end of play2 (dc_cold.c pins the microcode of the tiers before menu).
Printed: pages of the tiers (next + warm past the VRAM head: at most LIMIT, dc_cold.c next_try), then per run, old order against new, for a serial
the page-ins left when the recorded sequence of functions goes through FRAMES page frames (LRU, the head from VRAM), for a block log the
pages past the head that the loads and the plays touch. A serial names only the function that faulted, not what else ran on that page: its
counts compare two orders, they are no forecast. --holdout RUN: counted, not learned from.
Then compare block logs with tests/mem/coldreplay.py --storm --stages."""
import sys, os, re, bisect, collections, heapq, struct
import numpy as np
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '../tests/mem'))
from coldexec import syms, read_order, stages, LO, HI
from coldreplay import Layout, HEAD, PG
BIG = ('play', 'day', 'night', 'pt', 'play2', 'menu', 'load')
LIMIT, FRAMES, OFTEN, LONE, BACK, MOVES = 20, 10, .25, 4096, 15, ('often', 'next', 'warm', 'rare')

def serial(path, at):
    """[(in play, unit)] of the page-ins from the disc, in order, {unit: the most returns of its page in one print of play}; at(address) -> unit or None"""
    out, play, most, now = [], 0, {}, collections.Counter()
    for l in open(path, errors='replace'):
        l = re.sub(r'^\d+\t', '', l)
        if l.startswith('cold: pl '):
            if play: now.update({at(int(v, 16)): int(n) for v, n in re.findall(r'\d+:([0-9a-f]{8}):(\d+)', l)})
        elif now and l.startswith('cold: '):                                     # a print is some lines "pl" in a row
            for u, n in now.items(): most[u] = max(n, most.get(u, 0))
            now.clear()
        if l.startswith('cold: play start'): play = 1
        elif l.startswith('cold: play end'): play = 0
        m = re.match(r'cold: pi \d+ ([0-9a-f]{8}) disc', l); u = at(int(m[1], 16)) if m else None
        if u is not None: out.append((play, u))
    most.pop(None, 0); return out, most

def blocks(path, fs, unit):
    """[(kind, {unit: ms of its first run}, {unit: share of the half seconds it ran in}, night)] of a block log; kind: 'other' (boot, menus, between
    plays), 'load', 'play' (only this one has shares)"""
    ad, z = np.array([a for a, _ in fs]), np.array([z for _, z in fs]); cut, kind = [], []; half = set()
    for t0, p0, p1, night in stages(path[:-4]): cut += [t0, p0, p1]; kind += [('other', 0), ('load', 0), ('play', night)]
    cut = np.array(cut); out = [(k, {}, {}, night) for k, night in kind + [('other', 0)]]
    with open(path, 'rb') as f:                                                  # in pieces: a log of ten minutes of play has 470 MB
        while len(a := np.fromfile(f, np.uint32, 1 << 21)):
            a = a[:len(a) & ~1].reshape(-1, 2); a = a[(a[:, 0] >= LO) & (a[:, 0] < HI)]; i = np.searchsorted(ad, a[:, 0], 'right') - 1
            ok = (i >= 0) & (a[:, 0] < ad[i] + z[i]); i, ms = i[ok], a[ok, 1]; w = np.searchsorted(cut, ms, 'right')
            _, n = np.unique(w * len(ad) + i, return_index=True)
            for k in n:
                u = unit[ad[i[k]]]
                if u is not None: out[w[k]][1].setdefault(u, int(ms[k]))
            half.update(np.unique((w * (1 << 12) + ms // 500).astype(np.int64) * len(ad) + i).tolist())
    n = collections.Counter(); span = collections.defaultdict(set)
    for x in half:
        t, i = divmod(x, len(ad)); w = t >> 12; n[w, i] += 1; span[w].add(t)
    for (w, i), k in n.items():
        if out[w][0] == 'play' and len(span[w]) >= 10 and unit[ad[i]] is not None: out[w][2][unit[ad[i]]] = k / len(span[w])
    return out

def misses(seq, page):
    lru, n = collections.OrderedDict(), [0, 0]
    for play, u in seq:
        p = page[u]
        if p < HEAD: continue
        if p not in lru: n[play] += 1
        lru[p] = 1; lru.move_to_end(p)
        if len(lru) > FRAMES: lru.popitem(last=False)
    return n

def ties(elf, lay, of, U):
    """{(object, object): strength} among the objects U. A call counts 1 / sqrt(callers): what everybody calls ties nobody. Two objects that
    one function calls 3 / what it calls, neighbours in a table of methods .3, neighbours by PS2 address .1 and less with the distance (8 KiB).
    Weights from eight tried on runs held out: docs/MEMORY_FIT.md"""
    d = open(elf, 'rb').read(); n, ix = struct.unpack_from('<HH', d, 0x30); sh = struct.unpack_from('<I', d, 0x20)[0]
    sec = [struct.unpack_from('<10I', d, sh + 40 * i) for i in range(n)]; name = lambda s: d[sec[ix][4] + s[0]:d.index(b'\0', sec[ix][4] + s[0])]
    S = {name(s): s for s in sec}; at = {a: of[k] for k, (a, _) in enumerate(lay.game)}; w = collections.Counter(); calls = set()
    def add(a, b, x):
        if a != b and a in U and b in U: w[(a, b) if a < b else (b, a)] += x
    c = S[b'.cold']
    for k, (a, z) in enumerate(lay.game):                                        # a call = the address in the literal pool of the caller
        b, e = c[4] + a - c[3] + 3 & ~3, c[4] + a - c[3] + z + 3 & ~3
        calls.update((of[k], at[x]) for x in struct.unpack_from('<%dI' % ((e - b) // 4), d, b) if x in at)
    callers = collections.Counter(b for a, b in calls if a != b)
    for a, b in sorted(calls):
        if a != b and callers[b] <= 40: add(a, b, callers[b] ** -.5)
    g = collections.defaultdict(list)
    for a, b in sorted(calls):
        if a != b and b in U and callers[b] <= 8: g[a].append(b)
    for q in g.values():
        for i, x in enumerate(q if len(q) <= 30 else ()):
            for y in q[i + 1:]: add(x, y, 3 / len(q))
    s = S[b'.fnptr_build']; table, last = [[]], 0
    for a, f in sorted(struct.unpack_from('<II', d, s[4] + i) for i in range(0, s[5], 8)):     # (place in the PS2 data, function there)
        if a - last > 8: table.append([])
        if f in at: table[-1].append(at[f])
        last = a
    for t in table:
        t = [o for o in dict.fromkeys(t) if o in U] if len(t) <= 400 else []
        for i, a in enumerate(t):
            for b in t[i + 1:i + 4]: add(a, b, .3)
    ps2 = {}
    for k, (a, _) in enumerate(lay.game):
        m = next(filter(None, (re.search(r'func_([0-9A-F]{8})', x) for x in lay.names[a])), None)
        if m and of[k] in U: ps2.setdefault(of[k], int(m[1], 16))
    q = sorted((x, o) for o, x in ps2.items())
    for i, (x, o) in enumerate(q):
        for j in (1, 2, 3):
            if i + j < len(q): add(o, q[i + j][1], .1 / j * max(.05, 1 - (q[i + j][0] - x) / 8192))
    return w

def structure(U, size, w, room):
    """the objects U as a list of pages, the first with room bytes: groups grow by the strongest tie for their size while they fit a page, then every
    page takes the group most tied to what it holds"""
    z, mem, nb = {o: size(o) for o in U}, {o: [o] for o in U}, {o: collections.Counter() for o in U}
    for (a, b), x in w.items(): nb[a][b] += x; nb[b][a] += x
    key = lambda a, b: -nb[a][b] / (min(z[a], z[b]) + 64) ** .5 / (z[a] + z[b]) ** .25
    h = [(key(a, b), a, b) for a, b in w]; heapq.heapify(h)
    while h:
        k, a, b = heapq.heappop(h)
        if a not in nb or b not in nb[a]: continue
        q = key(a, b)
        if q > k + 1e-12: heapq.heappush(h, (q, a, b)); continue
        if z[a] + z[b] > PG - 512: continue
        if len(nb[a]) < len(nb[b]): a, b = b, a
        mem[a] += mem.pop(b); z[a] += z.pop(b)
        for c, x in nb.pop(b).items():
            del nb[c][b]
            if c != a: nb[a][c] += x; nb[c][a] += x; heapq.heappush(h, (key(a, c), a, c))
    order = sorted(mem, key=lambda c: (-z[c], c)); left, pages = dict.fromkeys(order), []
    while left:
        page, tie = [], collections.Counter()
        while True:
            q = max((c for c in tie if c in left and z[c] <= room), key=lambda c: (tie[c] / (z[c] + 64) ** .5, -c), default=None)
            if q is None: q = next((c for c in left if z[c] <= room), None)
            if q is None: break
            del left[q]; page += mem[q]; room -= z[q]; tie.update(nb[q])
        pages.append(page); room = PG
    return pages

def main(a):
    def opt(n, d=None):
        if n not in a: return d
        i = a.index(n); v = a[i + 1]; del a[i:i + 2]; return v
    objs, held = opt('--objs'), []
    while '--holdout' in a: held.append(opt('--holdout'))
    if len(a) < 4 or not objs: sys.exit(__doc__)
    elf, src, dst, *runs = a; lay = Layout(elf, objs); S = {}; ng = len(lay.game)
    def of_elf(e):
        if e not in S:
            fs, names = syms(e); ad = [x for x, _ in fs]; unit = {x: next((lay.unit[n] for n in names[x] if n in lay.unit), None) for x in ad}
            def at(pc):
                i = bisect.bisect_right(ad, pc) - 1
                return unit[ad[i]] if i >= 0 and pc < ad[i] + fs[i][1] else None
            S[e] = fs, unit, at
        return S[e]
    order = [(t, list(ns)) for t, ns in read_order(src) if t]; ev = next((ns for t, ns in order if t == 'event'), []); tier, rank = {}, {}
    order = [(t, ev + ns if t == 'rare' else ns) for t, ns in order if t != 'event']       # the tier event is made afresh from the result: cold_event.py
    for t, ns in order:
        for n in ns: tier.setdefault(n, t); rank.setdefault(n, len(rank))
    of = {k: j for j, g in enumerate(lay.obj) for k in g}; count = collections.Counter(n for l in lay.rankby for n in set(l))
    hot = {l.strip() for l in open(os.path.join(os.path.dirname(os.path.abspath(__file__)), '../src/mem/hot.txt'))}; resident = {o for o, l in enumerate(lay.rankby) if hot.intersection(l)}
    for o in resident: lay.size[o] = 0
    place = lambda path: (lambda pg, at: ([0 if k < ng and of[k] in resident else x for k, x in enumerate(pg)], at))(*lay.place(path))
    home = lambda o: min(((rank[n], tier[n]) for n in lay.rankby[o] if n in rank), default=(1 << 30, None))
    size = lambda o: lay.size[o] + 3 & ~3
    p0, a0 = place(src); heat = collections.defaultdict(dict)                    # object -> {run: how often}
    # what ran: objects (coldsplit.py moves whole objects); VU1 programs by unit
    ran, start, played, back, vu, show = collections.defaultdict(set), {}, set(), set(), [], []
    for k, r in enumerate(runs + held):
        e, _, p = r.rpartition(':'); fs, unit, at = of_elf(e or elf); learn = k < len(runs)
        if p.endswith('.blk'):
            seg = blocks(p, fs, unit); show.append((p, learn, seg)); play = [s for w, s, _, _ in seg if w == 'play']; idle = [s for w, s, _, _ in seg if w != 'play']; times = collections.Counter()
            for s in idle[2:] if len(play) > 1 else (): times.update({of[u] for u in s if u < ng})         # without boot and the first load
            again = {o for o, n in times.items() if n >= 2}; loaded = [{of[u] for u in s if u < ng} for w, s, _, _ in seg if w == 'load']
            if not learn: continue
            busy = [(x, 'night' if night else 'day') for w, _, x, night in seg if w == 'play']
            first = {}
            for s in play + idle:
                for u, t in s.items(): first[u] = min(t, first.get(u, t))
        else:
            q, most = serial(p, at); show.append((p, learn, q)); c = collections.Counter(of[u] for pl, u in q if not pl and u < ng); again = {o for o, n in c.items() if n >= 2}
            if not learn: continue
            first, loaded = {}, []; play = [{u: 0 for pl, u in q if pl}]
            for i, (_, u) in enumerate(q): first.setdefault(u, i)
            for u, n in most.items():
                if n >= BACK and u < ng: heat[of[u]][k] = min(n / 40, 1)
            busy = []
        for x, kind in busy:                                                     # lone ones of a play, by the pages of ORDER_IN
            page = collections.Counter()
            for u, n in x.items():
                if n >= OFTEN: page[p0[u]] += (lay.game + lay.vu)[u][1]
            for u, n in x.items():
                if n >= OFTEN and u < ng and page[p0[u]] < LONE and home(of[u])[1] not in ('play', 'pt', kind): heat[of[u]][k] = max(n, heat[of[u]].get(k, 0))
        vu += [u for s in play for u in s if u >= ng]; back |= again
        for s in loaded: start.setdefault('loads', collections.Counter()).update(s)
        for u, t in first.items():
            if u < ng: o = of[u]; ran[o].add(k); start[o] = min(start.get(o, (k, t)), (k, t))
        played |= {of[u] for s in play for u in s if u < ng}
    back |= {o for o, n in start.pop('loads', {}).items() if n >= 2}
    new = {t: [] for t in MOVES}
    for o in ran:
        h = home(o)[1]
        if o in resident or o in heat or h not in (None, 'rare'): continue
        t = 'next' if o in played else 'warm' if o in back else 'rare'
        if t: new[t].append(o)
    warmth = lambda o: sum(heat[o].values()); new['often'] = sorted((o for o in heat if o not in resident and home(o)[1] in (None, 'next', 'warm', 'rare')), key=lambda o: (-warmth(o), o))
    for t in MOVES[1:]: new[t].sort(key=lambda o: (-len(ran[o]), sorted(ran[o]), start[o]))
    gone = {o for l in new.values() for o in l}; used = set()
    free = [o for o in range(len(lay.obj)) if home(o)[1] in ('rare', None) and o not in ran and o not in heat and o not in resident]             # untouched
    idle = sorted((o for o in free if all(count[n] == 1 for n in lay.rankby[o])), key=lambda o: (-size(o), o))
    def fill(room):
        out = []
        for o in idle:
            if room < 16: break
            if o not in used and size(o) <= room: used.add(o); out.append(o); room -= size(o)
        return out
    names = lambda o: sorted((n for n in lay.rankby[o] if n in rank), key=rank.get) or lay.rankby[o][:1]
    z = sum(map(size, new['often'] + new['next'] + new['warm'])); room = -z % PG; part = []
    for o in list(new['rare']):
        if size(o) <= room: part.append(o); new['rare'].remove(o); room -= size(o)
    new['warm'] += part; new['idle'] = fill(room) if z else []; put = {}        # put: name in whose place idle ones stand
    for o in sorted((o for o in gone if home(o)[1] not in (None, 'rare')), key=home): put[names(o)[0]] = [n for x in fill(size(o)) for n in names(x)]
    last = a0['warm'] // PG; spot = min((home(o) for o in range(len(lay.obj)) if p0[lay.obj[o][0]] == last and home(o)[1] == 'next'), default=(None,))[0]
    block = [n for o in new['often'] + new['next'] + new['warm'] + new['idle'] for n in names(o)]; free = {o for o in free if o not in used}
    vname = [next((n for n in lay.names[lay.vu[u - ng][0]] if n in rank), lay.names[lay.vu[u - ng][0]][0]) for u in dict.fromkeys(vu)]
    vname = [n for n in vname if tier.get(n) in (None, 'menu', 'load', 'next', 'warm', 'rare')]
    taken = {n for o in gone | used | free | resident for n in lay.rankby[o]} | set(vname)
    def write(tail):
        seen = set()
        with open(dst, 'w') as w:
            for t, ns in order:
                out = [n for o in new['rare'] for n in names(o)] if t == 'rare' else []
                for n in ns:
                    if rank[n] == spot: out += block
                    if n in put: out += put[n]
                    elif n not in taken: out.append(n)
                if t == 'next' and spot is None: out += block
                if t == 'play2': out += vname
                if t == 'rare': out += [n for o in tail for n in names(o)]
                out = [n for n in dict.fromkeys(out) if n not in seen]; seen.update(out); w.writelines(n + '\n' for n in ['#tier ' + t] + out)
        return place(dst)
    p1, a1 = write([]); room = -(a1['rare'] + sum(map(size, new['rare']))) % PG                  # of the page where the untouched begin
    pages = structure(free, size, ties(elf, lay, of, free), room)
    p1, a1 = write([o for q in pages for o in q])
    for w, x in (('old', a0), ('new', a1)): print('%s: tiers at page %s; next + warm: %d pages past the head' % (w, ', '.join('%s %.2f' % (t, x[t] / PG) for t, _ in order), (x['rare'] - 1) // PG + 1 - HEAD))
    print('moved: %s; %d VU1 programs; %d untouched objects, %d KiB, by structure' % (', '.join('%d objects, %.1f KiB %s' % (len(l), sum(map(size, l)) / 1024, {'idle': 'as filler'}.get(t, 'to ' + t)) for t, l in new.items()),
          len(vname), len(free), sum(map(size, free)) >> 10))
    for o in sorted((o for o in heat if o not in resident and home(o)[1] in BIG), key=lambda o: (-warmth(o), o)): print('  often %5.2f in %d runs, %5d bytes, now %-6s %s' % (warmth(o), len(heat[o]), size(o), home(o)[1], names(o)[0]))
    for p, learn, q in show:
        what = '/'.join(p.split('/')[-2:])[-40:], 'learned ' if learn else 'held out'
        if p.endswith('.blk'):
            n = [[len({pg[u] for u in s if pg[u] >= HEAD}) for _, s, _, _ in q] for pg in (p0, p1)]; r = [[len({pg[u] for u in s if pg[u] * PG >= at['rare'] and u < ng}) for _, s, _, _ in q] for pg, at in ((p0, a0), (p1, a1))]
            print('  %-40s %s pages (rare) %s' % (*what, ', '.join('%s %d (%d) -> %d (%d)' % (w, n[0][i], r[0][i], n[1][i], r[1][i]) for i, (w, *_) in enumerate(q))))
        else:
            m, n = misses(q, p0), misses(q, p1); print('  %-40s %s page-ins outside play %4d -> %3d, in play %3d -> %3d' % (*what, m[0], n[0], m[1], n[1]))
    if a1['next'] > HEAD * PG: sys.exit('the tiers before next do not fit the VRAM head')
    if (a1['rare'] - 1) // PG + 1 - HEAD > LIMIT: sys.exit('next + warm take more than %d pages past the head' % LIMIT)

if __name__ == '__main__': main(sys.argv[1:])
