#!/usr/bin/env python3
"""src/mem/file_order.txt ("#stage 0xNN", then "PARTITION:INDEX OFFSET" lines; tests/mem/coldall.py --files) -> the C tables of src/mem/dc_fileorder.c.
usage: file_order.py file_order.txt out.inc"""
import sys
MAX = 64                                                   # FO_MAX
st, pages = [], []
for ln, l in enumerate(open(sys.argv[1]), 1):
    w = l.split()
    if not w: continue
    if w[0] == '#stage': st.append((int(w[1], 0), len(pages))); continue
    if w[0][0] == '#': continue
    p, i = map(int, w[0].split(':')); o = int(w[1])
    if not st or p > 7 or i > 0x1FFF: sys.exit('%s:%d: no stage yet, or a partition / index the table word cannot hold' % (sys.argv[1], ln))
    if o >> 22 or len(pages) - st[-1][1] >= MAX: print('%s:%d: left out (offset over 4 MiB, or page %d of the stage)' % (sys.argv[1], ln, MAX + 1)); continue
    pages.append(p << 29 | i << 16 | o >> 6)
if len({s for s, _ in st}) != len(st): sys.exit('%s: a stage twice' % sys.argv[1])
with open(sys.argv[2], 'w') as f:
    f.write('static const uint16_t fo_first[][2] = { %s };\n' % ', '.join('{ 0x%02X, %d }' % s for s in st + [(0xFFFF, len(pages))]))
    f.write('static const uint32_t fo_page[] = { %s };\n' % ', '.join('0x%08Xu' % p for p in pages + [0]))
