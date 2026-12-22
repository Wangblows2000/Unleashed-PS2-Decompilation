#!/bin/sh
# fill_check.sh FILE.tad...: estimated PVR time (tools/prof/pvr_fill.c) before and after src/pvr/ta_pass.h, and the pixels of
# every scene of the same captured picture compared (must be equal; scenes with fewer than 1000 non-black pixels, as the
# present copy whose source is not in the capture, are not counted as compared). Exit = files with a difference.
cd "$(dirname "$0")/../.."; W=${TMPDIR:-/tmp}/fill_check.$$; mkdir -p build-input "$W"; trap 'rm -rf "$W"' EXIT
gcc -O2 -Wall -o build-input/pvr_fill tools/prof/pvr_fill.c -lm && gcc -O2 -Wall -o build-input/test_ta_pass tests/pvr/test_ta_pass.c || exit 99
build-input/test_ta_pass self || exit 98
bad=0
for f in "$@"; do
  build-input/test_ta_pass "$f" "$W/b.tad" > "$W/t" || exit 99
  a=$(build-input/pvr_fill -t 0 -p "$W/A" "$f" | sed -n 's/.*picture: //p'); b=$(build-input/pvr_fill -t 0 -p "$W/B" "$W/b.tad" | sed -n 's/.*picture: //p'); r=equal; n=0
  for p in "$W"/A*.ppm; do [ "$(tail -c +16 "$p" | tr -d '\000' | wc -c)" -gt 3000 ] && n=$((n + 1)); cmp -s "$p" "$W/B${p##*/A}" || { r="DIFFERENT (scene ${p##*/A})"; bad=$((bad + 1)); }; done
  [ $n -gt 0 ] || { r="NOT COMPARED"; bad=$((bad + 1)); }
  echo "$(basename "$(dirname "$f")")/$(basename "$f" .tad): $a -> $b | pixels $r ($n scenes with a picture) | $(cat "$W/t")"; rm -f "$W"/*.ppm
done
exit $bad
