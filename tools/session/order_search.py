#!/usr/bin/env python3
"""Random order search over a block of source lines (no model tokens); escapes perm.py's local optima.

    python3 tools/session/order_search.py SRC ADDR SIZE --lines A-B [--module M] [--symbol S] [--flags F]
                                          [--iters 400] [--seed 1]

Lines A..B (1-based, inclusive) are independent statements (e.g. a run of field stores or declarations). Each
iteration applies 1-3 random swaps/moves to the best order and keeps it if the score (equal words) is not worse
(accepting ties lets it drift across plateaus). Stops on a match. Writes the best variant to SRC.best.
"""
import argparse, random, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import cdiff  # noqa: E402


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('src'); ap.add_argument('addr'); ap.add_argument('size')
    ap.add_argument('--lines', required=True); ap.add_argument('--module', default='SLUS_218.46')
    ap.add_argument('--symbol'); ap.add_argument('--flags'); ap.add_argument('--iters', type=int, default=400)
    ap.add_argument('--seed', type=int, default=1)
    a = ap.parse_args()
    lo, hi = (int(x) for x in a.lines.split('-'))
    src = Path(a.src)
    lines = src.read_text().split('\n')
    pre, blk, post = lines[:lo - 1], lines[lo - 1:hi], lines[hi:]
    work = Path('/tmp/order_search_%d_%s' % (a.seed, src.name))
    addr, size = int(a.addr, 0), int(a.size, 0)

    def score(order):
        work.write_text('\n'.join(pre + [blk[k] for k in order] + post))
        res, orig, code, _ = cdiff.run(work, addr, size, a.module, a.symbol, a.flags)
        if res is None:
            return -1
        return 10 ** 6 if res.is_match else res.words_equal - (0 if len(code) == len(orig) else 2)
    rnd = random.Random(a.seed)
    best_o = list(range(len(blk)))
    best = score(best_o)
    print('start', best, flush=True)
    for it in range(a.iters):
        c = best_o[:]
        for _ in range(rnd.choice([1, 1, 2, 3])):
            i, j = rnd.sample(range(len(c)), 2)
            if rnd.random() < 0.5:
                c[i], c[j] = c[j], c[i]
            else:
                c.insert(j, c.pop(i))
        s = score(c)
        if s >= best:
            if s > best:
                print(it, s, flush=True)
            best, best_o = s, c
        if best == 10 ** 6:
            break
    out = Path(str(src) + '.best')
    out.write_text('\n'.join(pre + [blk[k] for k in best_o] + post))
    print('%s best %s -> %s' % ('MATCH' if best == 10 ** 6 else 'no match', best, out))
    return 0 if best == 10 ** 6 else 1


if __name__ == '__main__':
    sys.exit(main())
