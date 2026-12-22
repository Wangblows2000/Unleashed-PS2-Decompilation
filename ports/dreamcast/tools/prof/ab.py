#!/usr/bin/env python3
"""Compare the console cost of the same game updates of two runs (docs/SH4_PERF.md "Before / after of the same updates").

usage: ab.py A/cachesim_K.upd B/cachesim_K.upd [--near PCT] [--state] [--vtx MIN MAX] [--skip N] [--max N] [--rows]

Input: the per-update log of the cache simulator (Flycast fork, branch hw-model; tools/prof/updrun.sh). Each line holds the
game's update counter, the clock, running totals of the model (instructions, issue, latency, I-, D- and uncached stall), the
busy cycles of every thread, and what identifies the update: the game's random number state, the number of vertices sent to the
TA and a hash of their x y z.
A pair counts only if both updates sent bit-equal vertices and hold the same random state. --near PCT, for two builds whose
renderers round or join differently: at the shift those pairs give, also pairs with the same random state and a vertex count
within PCT %. --state, for two builds that send other vertices by design (back faces culled by the PVR): the shift with the
most equal random states, every pair there that holds the same state; the median at the shifts beside it is printed, because
a state lasts for several updates and does not prove the shift. --vtx MIN MAX: only updates that draw so many vertices; a change can win in full scenes and lose in empty ones. The figure is busy time: waits for
the vertical blank, the PVR or the disc are not in it, so it is not rounded to whole fields. The mean comes with twice its
standard error; the median, with its 95 % interval, leaves out single updates in which only one run paged code in or had a
helper thread's burst of work: take the median of "game thread" for a code change. Interrupts and the other threads are listed
apart, their work follows the clock and not the update.
"""
import argparse, math, sys


def load(path):
    rows, prev = [], None
    for ln in open(path):
        l, _, th = ln.partition('|')
        t = l.split()
        if len(t) < 11: continue
        cur = dict(u=int(t[0]), clk=int(t[1]), ex=int(t[2]), v=[int(x) for x in t[3:8]], vtx=int(t[8]), hdr=int(t[9]), hash=t[10],
                   st=tuple(t[11:]), th={a: int(b) for a, b in (x.split(':') for x in th.split())})
        if prev:
            d = [(x - y) / 200e3 for x, y in zip(cur['v'], prev['v'])]
            rows.append(dict(u=cur['u'], ms=(cur['clk'] - prev['clk']) / 200e3, ex=cur['ex'] - prev['ex'], d=d, busy=sum(d), vtx=cur['vtx'], hdr=cur['hdr'],
                             hash=cur['hash'], st=cur['st'], th={k: (v - prev['th'].get(k, 0)) / 200e3 for k, v in cur['th'].items()}))
        prev = cur
    return rows


def stat(x):
    n = len(x); m = sum(x) / n
    return m, (math.sqrt(sum((v - m) ** 2 for v in x) / (n - 1) / n) if n > 1 else float('nan'))


def med(x):
    """median and half the width of its 95 % interval (order statistics: no assumption about the outliers)"""
    x = sorted(x); n = len(x); k = max(0, int(n / 2 - 0.98 * math.sqrt(n)))
    return (x[(n - 1) // 2] + x[n // 2]) / 2, (x[n - 1 - k] - x[k]) / 2


def pairs(a, b):
    """the shift (in updates) that gives most pairs with the same vertices and random state"""
    best = None
    for s in sorted(range(1 - len(a), len(b)), key=abs):
        p = [(a[i], b[i + s]) for i in range(len(a)) if 0 <= i + s < len(b)]
        same = [(x, y) for x, y in p if x['hash'] == y['hash'] and x['vtx'] == y['vtx'] and x['st'] == y['st']]
        if best is None or len(same) > len(best[1]): best = (s, same, p)
    return best


def main():
    ap = argparse.ArgumentParser(usage=__doc__)
    ap.add_argument('a'); ap.add_argument('b'); ap.add_argument('--skip', type=int, default=1); ap.add_argument('--max', type=int, default=10 ** 9)
    ap.add_argument('--rows', action='store_true')
    ap.add_argument('--state', action='store_true')
    ap.add_argument('--near', type=float, default=0); ap.add_argument('--vtx', type=int, nargs=2, default=(0, 10 ** 9))
    o = ap.parse_args()
    a, b = load(o.a)[o.skip:], load(o.b)[o.skip:]
    s, same, p = pairs(a, b)
    eq = len(same)
    if o.state:
        at = lambda k: [(a[i], b[i + k]) for i in range(len(a)) if 0 <= i + k < len(b)]
        st = lambda q: [(x, y) for x, y in q if x['st'] == y['st']]
        s = max(sorted(range(1 - len(a), len(b)), key=abs), key=lambda k: len(st(at(k))))
        p = at(s); same = st(p)
        for k in range(s - 3, s + 4):
            q = [(x, y) for x, y in st(at(k)) if o.vtx[0] <= x['vtx'] <= o.vtx[1]]
            if len(q) > 1: print('  shift %+d: %d equal states, median busy B-A %+.2f +-%.2f' % ((k, len(q)) + med([y['busy'] - x['busy'] for x, y in q])))
    if o.near and not o.state: same = [(x, y) for x, y in p if x['st'] == y['st'] and abs(x['vtx'] - y['vtx']) <= o.near / 100 * x['vtx']]
    p = [(x, y) for x, y in p if o.vtx[0] <= x['vtx'] <= o.vtx[1]]
    same = [(x, y) for x, y in same if o.vtx[0] <= x['vtx'] <= o.vtx[1]][:o.max]
    print('%d / %d updates; shift %d (%d pairs draw bit-equal vertices from the same random state); %d of %d pairs used' % (len(a), len(b), s, eq, len(same), len(p)))
    if o.rows:
        for x, y in p:
            print('  u %d/%d  busy %7.2f %7.2f  %+6.2f  instr %+8d  vtx %6d %6d %s%s%s' % (x['u'], y['u'], x['busy'], y['busy'], y['busy'] - x['busy'], y['ex'] - x['ex'], x['vtx'], y['vtx'],
                  '=' if x['st'] == y['st'] else 'R', '=' if x['vtx'] == y['vtx'] else 'V', '=' if x['hash'] == y['hash'] else 'h'))
    if len(same) < 2: sys.exit('ab: the runs never hold the same state: nothing to compare')
    main_a, main_b = (max(same[0][k]['th'], key=lambda t: sum(z[k]['th'].get(t, 0) for z in same)) if same[0][k]['th'] else None for k in (0, 1))
    print('%-22s %8s %8s %9s %7s %9s %7s' % ('ms per update', 'A', 'B', 'mean B-A', '+-', 'median', '95 %'))
    def row(nm, f, g=None):
        g = g or f; m, e = stat([g(y) - f(x) for x, y in same])
        d, w = med([g(y) - f(x) for x, y in same])
        print('%-22s %8.2f %8.2f %+9.2f %7.2f %+9.2f %7.2f' % (nm, stat([f(x) for x, y in same])[0], stat([g(y) for x, y in same])[0], m, 2 * e, d, w))
    row('busy', lambda r: r['busy'])
    for i, nm in enumerate(('  issue', '  latency', '  I-cache', '  D-cache', '  uncached')): row(nm, lambda r, i=i: r['d'][i])
    if main_a:
        row('game thread', lambda r: r['th'].get(main_a, 0), lambda r: r['th'].get(main_b, 0))
        row('interrupts', lambda r: r['th'].get('1', 0))
        row('other threads', lambda r: sum(v for k, v in r['th'].items() if k not in (main_a, '1')), lambda r: sum(v for k, v in r['th'].items() if k not in (main_b, '1')))
    row('elapsed (with waits)', lambda r: r['ms'])


if __name__ == '__main__':
    main()
