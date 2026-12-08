#!/usr/bin/env python3
"""Count VU1 broadcast multiply-accumulate chains by shape (FTRV / FIPR candidates), static over all chunks.
  python3 tests/vu1/chain_scan.py build-vu1/chunks.json
4-term: MULAx ACC,M0,v.x / MADDAy / MADDAz / MADD(A)w  -> 4x4 FTRV (vu1c ftrv_at; tests/vu1/ftrv_cov.py coverage)
3-term: MULAx / MADDAy / MADDz (no w term)           -> FTRV with a zero 4th column (3x3 rotation, e.g. normals)
1-lane dest chains are dot products (FIPR shape: the 4 lanes come from 4 different registers, so a FIPR needs a gather)."""
import collections, json, os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'tools'))
from vu1dec import decode_pair


def main():
    J = json.load(open(sys.argv[1]))
    C = collections.Counter(); D = collections.Counter()
    for c in J['chunks']:
        n = c['num']; U = [decode_pair(c['words'][2 * k], c['words'][2 * k + 1])['up'] for k in range(n)]
        for i in range(n - 2):
            a = U[i]
            if not (a['op'] == 'mul' and a.get('acc') and a.get('src2') == 'bcx'): continue
            b, d = U[i + 1], U[i + 2]
            if not (b['op'] == 'madd' and b.get('acc') and b.get('src2') == 'bcy' and b['ft'] == a['ft'] and b['dest'] == a['dest']): continue
            if not (d['op'] == 'madd' and d.get('src2') == 'bcz' and d['ft'] == a['ft'] and d['dest'] == a['dest']): continue
            lanes = bin(a['dest']).count('1')
            if d.get('acc') and i + 3 < n and U[i + 3]['op'] == 'madd' and U[i + 3].get('src2') == 'bcw' and not U[i + 3].get('acc'):
                kind = '4-term'
            elif not d.get('acc'):
                kind = '3-term'
            else:
                kind = 'other'
            C[kind] += 1; D[(kind, lanes)] += 1
    print('chains by shape:', dict(C))
    print('by shape and dest lanes:', {'%s/%d' % k: v for k, v in sorted(D.items())})


if __name__ == '__main__':
    main()
