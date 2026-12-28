#!/bin/sh
# title_cells.sh TITLE.tad...: src/pvr/title_cells.h on captured pictures of the title: PVR time before and after (tools/prof/pvr_fill.c) and
# the largest difference of a colour (at most 8 of 255). The cells are made from each capture's own textures.
cd "$(dirname "$0")/../.."; W=$(mktemp -d) || exit 99; trap 'rm -rf "$W"' EXIT; bad=0
gcc -O2 -o "$W/fill" tools/prof/pvr_fill.c -lm || exit 99
for f in "$@"; do
  python3 tools/prof/title_masks.py "$f" > "$W/m.h" 2> "$W/n" && gcc -O2 -Wall -Wno-unused-function -DMASKS="\"$W/m.h\"" -o "$W/t" tests/pvr/test_title_cells.c || exit 99
  "$W/t" "$f" "$W/b.tad" || { echo "$f: not taken apart"; bad=1; }
  "$W/t" "$f" "$W/c.tad" two > "$W/n" && cmp "$W/b.tad" "$W/c.tad" || { echo "$f: other lists with the last run in a segment of its own"; cat "$W/n"; bad=1; }
  "$W/fill" -t 0 -p "$W/A" "$f" | grep picture:; "$W/fill" -t 0 -p "$W/B" "$W/b.tad" | grep picture:
  python3 - "$W" <<'P' || bad=1
import sys, numpy as np
r = lambda n: np.frombuffer(open(sys.argv[1] + '/' + n, 'rb').read()[15:], np.uint8).astype(int)
d = abs(r('A0.ppm') - r('B0.ppm')); print('largest difference', d.max(), 'values', (d > 1).sum()); sys.exit(int(d.max() > 8))
P
done
exit $bad
