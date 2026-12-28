#!/usr/bin/env python3
"""pagetouch.py WINDOW OUT: the 4 KiB parts of game memory a trace window touches, for tests/mem/sparse_host.c.
WINDOW: PREFIX of .dtr (data references of a cachesim window, 5 updates), .txt and .upd (where each update begins).
OUT: u16 page << 4 | part in the order of the touches, each once per 1/40 of an update; FFFF ends an update (whole ones only).
The place of an update in the .dtr is taken from its share of the window's time."""
import sys
import numpy as np
w, out = sys.argv[1:]
d = np.fromfile(w + '.dtr', np.uint32) & ~np.uint32(3)
f = [int(l.split()[1]) for l in open(w + '.upd') if l.strip()]
end = [int(l.split()[6]) for l in open(w + '.txt') if l.startswith('H ')][0]        # elapsed
b = [int(x * len(d) / end) for x in f]
o = []
for a, e in zip(b, b[1:]):
    n = e - a
    for k in range(40):
        s = d[a + n * k // 40:a + n * (k + 1) // 40]
        s = s[(s >= 0x100000) & (s < 0x2000000)] >> 12
        v, i = np.unique(s, return_index=True)
        o += v[np.argsort(i)].tolist()
    o.append(0xFFFF)
np.array(o, np.uint16).tofile(out)
print(out, len(b) - 1, 'updates', len(o), 'touches', len({x >> 4 for x in o if x != 0xFFFF}), 'pages')
