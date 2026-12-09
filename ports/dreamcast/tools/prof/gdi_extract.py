#!/usr/bin/env python3
"""gdi_extract.py GDI_DIR OUT_DIR: copy the files of a make_gdi.py track03 out again (layout from the incremental
state OUT_DIR/.make_gdi_state.json.track03.bin: path -> [lba_rel, size, ...]), so a snapshot GDI can be rebuilt
with another 1ST_READ.BIN (profiling) from exactly the same disc data. 1ST_READ.BIN itself is skipped."""
import json, os, sys
g, out = sys.argv[1], sys.argv[2]
st = json.load(open(os.path.join(g, '.make_gdi_state.json.track03.bin')))
n = b = 0
with open(os.path.join(g, 'track03.bin'), 'rb') as t:
    for path, v in sorted(st['items'].items()):
        if path == '1ST_READ.BIN':
            continue
        lba, size = v[0], v[1]
        dst = os.path.join(out, path)
        os.makedirs(os.path.dirname(dst) or out, exist_ok=True)
        t.seek(lba * 2048)
        with open(dst, 'wb') as o:
            left = size
            while left:
                c = t.read(min(left, 1 << 20)); o.write(c); left -= len(c)
        n += 1; b += size
print('gdi_extract: %d files, %.1f MB -> %s' % (n, b / 1e6, out))
