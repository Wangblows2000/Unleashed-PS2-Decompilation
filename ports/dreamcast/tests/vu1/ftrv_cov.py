#!/usr/bin/env python3
"""FTRV coverage of the VU1 translation: every MULAx/MADDAy/MADDAz/MADDw (dest xyzw) 4x4 chain in the microcode,
whether tools/vu1c.py emits it as SH-4 FTRV, and why not.  Also counts the vertex-loop chains (chain inside a
backward-branch loop) since those dominate run time.
  ftrv_cov.py [--chunks build-vu1/chunks.json] [--acc-cfg] [--ftrv-ext]"""
import argparse, collections, json, os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'tools'))
import vu1c                                                    # noqa: E402
from vu1c import decode_pair, NOPP                             # noqa: E402


def reason(g, i):
    """Mirror of vu1c.Gen.ftrv_at with the rejection reason."""
    U = [g.P[i + k]['up'] for k in range(4)]                   # g.P has n+3 entries
    want = [('mul', True, 'bcx'), ('madd', True, 'bcy'), ('madd', True, 'bcz'), ('madd', False, 'bcw')]
    for u, w in zip(U, want):
        if (u['op'], bool(u.get('acc')), u.get('src2')) != w or u['dest'] != 15: return None   # not a chain
    if i + 3 >= g.n: return 'crosses chunk end'
    V = U[0]['ft']; w1 = U[3]['ft'] == 0 and V != 0
    if any(u['ft'] != V for u in U[:3]) or (U[3]['ft'] != V and not w1): return 'mixed vector'
    M = [u['fs'] for u in U]; D = U[3]['fd']
    if D == 0: return 'dest vf0'
    for k in range(4):
        p = g.P[i + k]
        if p['e'] or p['i'] or p['lo']['op'] in vu1c.BR or p['lo']['op'] == 'xgkick': return 'E/I/branch/xgkick in chain'
        if (i + k) in g.macw: return 'MAC flag read'
        lr, lw = vu1c.lo_rw(p['lo']) if p['lo']['op'] != 'loi' else (set(), set())
        if lw & set(M + [V, D]) and not (vu1c.FTRV_EXT and k == 3 and D not in lr and D not in lw): return 'lower writes operand'
        if k < 3 and D in lr: return 'lower reads dest early'
        if (p['lo']['op'] in vu1c.QW or p['lo']['op'] == 'waitq') and (not vu1c.FTRV_EXT or g.dynq): return 'Q op in chain'
    if not g.acc_dead_after(i + 4) and not (vu1c.ACC_CFG and i + 4 < g.n and not g.acc_live().get((i + 4, -2), 15)): return 'ACC live after'
    return 'ok'


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--chunks', default=os.path.join(HERE, '..', '..', 'build-vu1', 'chunks.json'))
    ap.add_argument('--acc-cfg', action='store_true', help='as vu1c.py --acc-cfg')
    ap.add_argument('--ftrv-ext', action='store_true', help='as vu1c.py --ftrv-ext')
    a = ap.parse_args()
    vu1c.ACC_CFG = a.acc_cfg; vu1c.FTRV_EXT = a.ftrv_ext
    J = json.load(open(a.chunks))
    byid = {c['id']: c for c in J['chunks']}
    ctx = {}
    for u in J['units']:
        for cid in u: ctx.setdefault(cid, u)
    stat, _ = vu1c.static_entries(J['chunks'])
    R = collections.Counter(); RL = collections.Counter(); emitted = 0
    for cid in sorted(byid):
        c = byid[cid]; base = c['addr']; n = c['num']
        mem = {}
        for oc in ctx.get(cid, [cid]):
            d = byid[oc]
            for k in range(d['num']): mem[d['addr'] + k] = (d['words'][2 * k], d['words'][2 * k + 1])
        for k in range(n): mem[base + k] = (c['words'][2 * k], c['words'][2 * k + 1])
        pairs = [decode_pair(*mem[base + k]) if base + k in mem else NOPP for k in range(n + 3)]
        g = vu1c.Gen(cid, base, pairs, n, {base + x for x in stat.get(cid, ())})
        loops = []                                             # backward branches: (target, branch index)
        for j in range(n):
            l = pairs[j]['lo']
            if l['op'] in vu1c.BR and l['op'] not in ('jr', 'jalr') and l['imm'] < 0: loops.append((j + 1 + l['imm'], j))
        g.ftrv_plan(); emitted += len(g.fsites)
        i = 0
        while i < n:
            r = reason(g, i)
            if r is None: i += 1; continue
            inloop = any(t <= i <= b for t, b in loops)
            R[r] += 1
            if inloop: RL[r] += 1
            i += 4 if r == 'ok' else 1
    tot = sum(R.values()); totl = sum(RL.values())
    print('4x4 MULA/MADDA chains: %d (in loops %d); emitted as FTRV: %d (vu1c plan %d)' % (tot, totl, R['ok'], emitted))
    for r, k in R.most_common(): print('  %-28s %4d  (in loops %d)' % (r, k, RL[r]))


if __name__ == '__main__':
    main()
