#!/bin/sh
# tools/gdi_retire.sh DIR... : retire make_gdi image directories (old build-snap/bN_gdi, agent variant images) into the
# donor pool build-gdipool/ instead of `rm -rf`: the next tools/make_gdi.py whose OUT_DIR has no usable track takes the
# best matching one by rename and rewrites only what changed (docs/BUILD_PERF.md "GDI"). A rename on the same file
# system is instant; the pool keeps the newest 4 (make_gdi.py POOL_KEEP).
set -e
G=$(cd "$(dirname "$0")/.." && pwd)/build-gdipool
mkdir -p "$G"
for d in "$@"; do
  [ -f "$d/track03.bin" ] || { echo "gdi_retire: $d: no track03.bin, left in place" >&2; continue; }
  mv "$d" "$G/$(date +%s%N)_$(basename "$d")"
done
ls -1 "$G" | sort -r | tail -n +5 | while read -r x; do rm -rf "${G:?}/$x"; done
