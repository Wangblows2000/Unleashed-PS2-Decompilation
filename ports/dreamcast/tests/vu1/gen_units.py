#!/usr/bin/env python3
"""Write the unit list for the VU1 differential test (tests/vu1/vu1diff.c).
  gen_units.py <chunks.json> <out units.txt>
Format (text):  U <nchunks> <nentries> <npost> <unit index>
                C <id> <addr> <num> <2*num hex words>
                E <abs pc> ...                 (entries: 0 if loaded, chunk starts, E-bit+2 continuations)
                P <code hex> <n> <data hex>... (static VIF codes following the unit in its packet)
Entries come straight from the instruction words (E bits) and the unit layout, not from tools/vu1c.py."""
import json, sys


def main(src, dst):
    J = json.load(open(src))
    byid = {c['id']: c for c in J['chunks']}
    post = J.get('post', {})
    seen = set(); units = []
    for u in J['units']:
        units.append(u); seen.update(u)
    for cid in sorted(byid):                     # chunks never heading/inside a unit (should not happen)
        if cid not in seen: units.append([cid])
    out = []
    for ui, u in enumerate(units):
        loaded = set(); ents = set()
        for cid in u:
            c = byid[cid]
            loaded.update(range(c['addr'], c['addr'] + c['num']))
            ents.add(c['addr'])
        for cid in u:
            c = byid[cid]
            for k in range(c['num']):
                if (c['words'][2 * k + 1] >> 30) & 1 and c['addr'] + k + 2 in loaded: ents.add(c['addr'] + k + 2)
        if 0 in loaded: ents.add(0)
        ps = post.get(u[0], [])
        out.append('U %d %d %d %d' % (len(u), len(ents), len(ps), ui))
        for cid in u:
            c = byid[cid]
            out.append('C %s %d %d %s' % (cid, c['addr'], c['num'], ' '.join('%x' % w for w in c['words'])))
        out.append('E ' + ' '.join(str(e) for e in sorted(ents)))
        for code, data in ps:
            out.append('P %x %d %s' % (code, len(data), ' '.join('%x' % w for w in data)))
    open(dst, 'w').write('\n'.join(out) + '\n')
    sys.stderr.write('units %d chunks %d entries %d\n' % (len(units), len(byid), sum(int(l.split()[2]) for l in out if l[0] == 'U')))


if __name__ == '__main__':
    main(sys.argv[1], sys.argv[2])
