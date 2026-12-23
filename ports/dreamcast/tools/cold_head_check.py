#!/usr/bin/env python3
"""cold_head_check.py ELF: fail the link when the .cold tiers play..load no longer fit the pinned VRAM head.

src/mem/dc_cold.c keeps .cold pages 0..L2_HEAD-1 in VRAM for good. A promotion (src/mem/cold_order.txt) that pushes the
start of the 'rare' tier past them would send stage-load code to the disc without any error."""
import os, re, subprocess, sys
elf = sys.argv[1]; here = os.path.dirname(os.path.abspath(__file__))
head = int(re.search(r'^#define L2_HEAD\s+(\d+)', open(os.path.join(here, '../src/mem/dc_cold.c')).read(), re.M).group(1))
nm = os.environ.get('KOS_NM', 'sh-elf-nm')
sym = {f[2]: int(f[0], 16) for f in (l.split() for l in subprocess.run([nm, elf], capture_output=True, text=True, check=True).stdout.splitlines()) if len(f) == 3}
if '__cold_tier_rare' not in sym: print('cold_head_check: no tiers in this link'); sys.exit(0)
used = sym.get('__cold_tier_next', sym.get('__cold_tier_warm', sym['__cold_tier_rare'])) - sym['__cold_start']; cap = head << 16   # the next / warm tier follows the head (dc_cold.c warm_load)
print(f'cold_head_check: play..load end at page {used / 65536:.2f} of {head} pinned VRAM head pages ({(cap - used) // 1024} KiB free)')
if used > cap: sys.exit(f'cold_head_check: {(used - cap)} B past the pinned head: demote functions in src/mem/cold_order.txt or raise L2_HEAD (src/mem/dc_cold.c)')
