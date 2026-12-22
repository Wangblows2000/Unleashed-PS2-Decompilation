#!/bin/sh
# ta_pack_host.c against the function as it stands in src/pvr/gs_pvr.c
set -e
cd "$(dirname "$0")/../.."
d=$(mktemp -d)
sed -n '/^static inline uint32_t \*ta_at(/,/^static void strm_lim(/p' src/pvr/gs_pvr.c | sed '$d' > "$d/ta_pack.inc"
gcc -O1 -Wall -fno-strict-aliasing -I"$d" -o "$d/t" tests/pvr/ta_pack_host.c && "$d/t"
