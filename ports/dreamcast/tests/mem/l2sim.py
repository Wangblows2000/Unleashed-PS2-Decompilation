#!/usr/bin/env python3
"""l2sim.py: dc_cold L2 victim policies on a page-in stream (memory plan item 6, i15).
Model: F unpinned frames (LRU, the dc_vmem clock), L2 head pages (< HEAD) always hit, C inclusive victim slots (a hit
leaves the copy; a frame's page is filed when its frame is taken and L2 does not hold it).
  lru   b67 and before: file every evicted page in the least recently used slot
  pred  i15 (dc_cold.c l2_victim): per page the page-ins between its last two page-ins (period); the slot offered is an
        empty one, else the one whose page is expected latest (no period or overdue by half a period first, LRU among
        equals); the evicted page takes it only if expected back sooner, else it is not filed (refused)
usage: l2sim.py synth W F C [NOISE]     cycle of W pages (+ NOISE random one-shot pages per reference)
       l2sim.py trace PAGES.txt F C HEAD page-in stream, one page per line (tests/mem/faultphase.py --trace)
Prints per policy: references, disc page-ins, L2 hits, victim copies, refused filings."""
import sys, random, collections

def run(stream, F, C, head, pol):
    frames = collections.OrderedDict(); l2 = {}  # page -> last use stamp
    last = {}; per = {}; fc = 0; disc = hits = copies = refused = 0
    def due(p):                                  # page-ins until p's expected next page-in (inf: unknown / overdue)
        if p not in per: return float('inf')
        age = fc - last[p]
        return float('inf') if age > per[p] + per[p] // 2 + 8 else max(per[p] - age, 0)
    for p in stream:
        if p in frames: frames.move_to_end(p); continue
        fc += 1
        if p in last: per[p] = fc - last[p]
        last[p] = fc
        if p < head or p in l2: hits += 1
        else: disc += 1
        if p in l2: l2[p] = fc
        if len(frames) >= F:
            q, _ = frames.popitem(last=False)
            if q >= head and q not in l2:
                if len(l2) < C: l2[q] = fc; copies += 1
                elif pol == 'lru':
                    v = min(l2, key=l2.get); del l2[v]; l2[q] = fc; copies += 1
                else:
                    v = max(l2, key=lambda r: (due(r), -l2[r]))
                    far = due(v)
                    if far != float('inf') and due(q) >= far: refused += 1
                    else: del l2[v]; l2[q] = fc; copies += 1
        frames[p] = 1
    return disc, hits, copies, refused

def main():
    a = sys.argv[1:]
    if not a: print(__doc__); sys.exit(2)
    if a[0] == 'synth':
        W, F, C = map(int, a[1:4]); noise = float(a[4]) if len(a) > 4 else 0
        random.seed(1); s = []; head = 20
        for cyc in range(200):
            for p in range(W):
                s.append(100 + p)
                if random.random() < noise: s.append(100 + W + random.randrange(4 * W))
    else:
        s = [int(l.split()[0]) for l in open(a[1]) if l.strip()]; F, C, head = map(int, a[2:5])
    n = len(s)
    for pol in ('lru', 'pred'):
        d, h, c, r = run(s, F, C, head, pol)
        print('%-4s refs %d disc %d (%.1f%%) l2 hits %d copies %d refused %d' % (pol, n, d, 100.0 * d / max(n, 1), h, c, r))

if __name__ == '__main__':
    main()
