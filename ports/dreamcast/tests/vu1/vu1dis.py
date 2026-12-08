#!/usr/bin/env python3
"""Disassemble VU1 chunks from chunks.json (test/debug aid).  vu1dis.py [--chunks J] <id-prefix>... | --all-ops"""
import argparse, json, os, sys
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.join(HERE, '..', '..')
sys.path.insert(0, os.path.join(ROOT, 'tools'))
from vu1dec import decode_pair

LN = 'xyzw'


def dm(d):
    return ''.join(LN[c] for c in range(4) if d & (8 >> c))


def fu(u):
    op = u['op']
    if op in ('nop', '?'): return op
    if op in ('itof', 'ftoi'): return '%s%d.%s vf%d, vf%d' % (op, u['shift'], dm(u['dest']), u['ft'], u['fs'])
    if op == 'abs': return 'abs.%s vf%d, vf%d' % (dm(u['dest']), u['ft'], u['fs'])
    if op == 'clip': return 'clipw.xyz vf%d, vf%d' % (u['fs'], u['ft'])
    k = u['src2']; a = 'a' if u.get('acc') else ''
    s2 = 'vf%d' % u['ft'] if k == 'ft' else ('vf%d.%s' % (u['ft'], k[2]) if k.startswith('bc') else k)
    d = 'ACC' if u.get('acc') and op not in ('opmsub',) and not (op in ('madd', 'msub') and not u.get('acc')) else 'vf%d' % u['fd']
    return '%s%s.%s %s, vf%d, %s' % (op, a, dm(u['dest']), d, u['fs'], s2)


def fl(l, i):
    op = l['op']
    if op == 'loi': return 'loi 0x%08x' % l['w']
    r = ' '.join('%s=%s' % (k, l[k]) for k in ('ft', 'fs', 'fd', 'imm') if k in l)
    return '%s.%s %s' % (op, dm(l.get('dest', 0)), r)


def main():
    ap = argparse.ArgumentParser(); ap.add_argument('--chunks', default=os.path.join(ROOT, 'build/vu1/chunks.json'))
    ap.add_argument('ids', nargs='*'); ap.add_argument('--all-ops', action='store_true')
    a = ap.parse_args()
    J = json.load(open(a.chunks))
    if a.all_ops:
        cnt = {}
        for c in J['chunks']:
            for k in range(c['num']):
                p = decode_pair(c['words'][2 * k], c['words'][2 * k + 1])
                cnt['U:' + p['up']['op']] = cnt.get('U:' + p['up']['op'], 0) + 1
                cnt['L:' + p['lo']['op']] = cnt.get('L:' + p['lo']['op'], 0) + 1
        for k in sorted(cnt): print(k, cnt[k])
        return
    for c in J['chunks']:
        if not any(c['id'].startswith(x) for x in a.ids): continue
        print('== %s addr %d num %d' % (c['id'], c['addr'], c['num']))
        for k in range(c['num']):
            p = decode_pair(c['words'][2 * k], c['words'][2 * k + 1])
            fl_ = ''.join(b for b, f in (('I', 'i'), ('E', 'e'), ('M', 'm'), ('D', 'd'), ('T', 't')) if p[f])
            print('%4d %-3s %-36s %s' % (c['addr'] + k, fl_, fu(p['up']), fl(p['lo'], k)))


if __name__ == '__main__':
    main()
