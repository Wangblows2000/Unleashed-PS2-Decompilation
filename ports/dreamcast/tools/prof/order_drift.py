#!/usr/bin/env python3
"""order_drift.py ELF [ORDER.txt]: how far the linked layout is from the offsets (@) in src/gametext/text_order.txt, and the items that pushed most.
coldsplit.py keeps an item at its offset only while the ones in front fit: a listed function that grew over the free line behind it
moves the next ones out of the cache lines the search gave them (some 50 items by 32 bytes: ~0.4 ms an update). Takes a second and no
trace: for every link after a merge. What the drift costs: order_text.py ELF TRACES --check."""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import order_text as ot

elf = sys.argv[1]; order = sys.argv[2] if len(sys.argv) > 2 else os.path.join(ot.PORT, 'src/gametext/text_order.txt')
sec = ot.sections(elf); base = {1: sec['.text'], 2: sec['.bss']}; where = {}
for s, v in ot.symbols(elf).items():
    g = next((g for g, (a, b) in base.items() if a <= s < b), 0)
    for z, n, st in v if g else (): where.setdefault(('bss:' if g == 2 else '') + (st + '.o:' if st else '') + n, (s - base[g][0], z))
items = [(l.split()[0], int(l.split('@')[1], 16)) for l in open(order) if ' @' in l and l[0] not in '#+']
gone = [n for n, _ in items if n not in where]; here = [(n, o) + where[n] for n, o in items if n in where]
off = [abs(s - o) for _, o, s, _ in here if s != o]
print('order_drift: %d of %d items off their offset, by up to %d bytes; %d not in the ELF' % (len(off), len(here), max(off, default=0), len(gone)))
push = []
for a, b in zip(here, here[1:]):
    d = (b[2] - b[1]) - (a[2] - a[1])
    if d > 0 and a[0][:4] == b[0][:4] or d > 0 and not (a[0] + b[0]).count('bss:'): push.append((d, a[0], a[3], b[1] - a[1]))
for d, n, z, room in sorted(push, reverse=True)[:12]: print('  %+5d behind %s: %d bytes, had room for %d' % (d, n, z, room))
if gone: print('  not in the ELF: ' + ' '.join(gone[:20]))
