#!/usr/bin/env python3
"""HEAPLOG serial -> op stream for the heap-shadow proof (u32 triples). Per period in serial order: HL F frees, HL A
allocations (alive at the period end), HL S churn (count allocations of the mean size, then freed newest first); HL R
re-lays the heaps out (all 12 the first time, then 2..11 as func_000D61D0). Not the exact event order (the log is
per period), but the game's sizes, heaps, lifetimes and layouts.  usage: mktrace.py SERIAL OUT"""
import struct, sys
O_LAY, O_ALLOC, O_FREE = 1, 2, 3
own, ids, out, nid, first = {}, {}, [], 0, True
def alloc(h, sz):
    global nid
    out.append((O_ALLOC | h << 8, sz, nid)); nid += 1
    return nid - 1
for l in open(sys.argv[1], errors='replace'):
    if not l.startswith('HL '): continue
    f = l.split()
    try:
        if f[1] == 'O': own[int(f[2], 16)] = int(f[3], 16)
        elif f[1] == 'R':
            lay = [tuple(int(x, 16) for x in t.split(',')) for t in f[3:15]]
            for i in range(0 if first else 2, 12): out.append((O_LAY | i << 8, lay[i][0], lay[i][1]))
            first = False; ids.clear()
        elif f[1] == 'F':
            for t in f[2:]:
                k = ids.pop(int(t, 16), None)
                if k is not None: out.append((O_FREE, k, 0))
        elif f[1] == 'A':
            for t in f[2:]:
                a, s, o = (int(x, 16) for x in t.split(','))
                ids[a] = alloc(own.get(o, 11) & 15, s)
        elif f[1] == 'S':
            for t in f[2:]:
                p = t.split(',')
                o, c, b = int(p[0], 16), int(p[1], 16), int(p[2], 16)
                ks = [alloc(own.get(o, 11) & 15, b // max(c, 1)) for _ in range(min(c, 4096))]
                out += [(O_FREE, k, 0) for k in reversed(ks)]
    except (ValueError, IndexError):
        continue
out = [o for o in out if (o[0] & 0xFF) != O_ALLOC or (o[0] >> 8) < 12]
open(sys.argv[2], 'wb').write(b''.join(struct.pack('<III', *o) for o in out))
print('%s: %d ops (%d allocs, %d frees, %d layouts)' % (sys.argv[2], len(out), sum((o[0] & 0xFF) == O_ALLOC for o in out),
      sum(o[0] == O_FREE for o in out), sum((o[0] & 0xFF) == O_LAY for o in out)))
