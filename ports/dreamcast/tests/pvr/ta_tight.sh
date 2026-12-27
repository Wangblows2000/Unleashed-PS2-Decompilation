#!/bin/sh
# ta_tight_host.c against the code as it stands: send_tight of src/pvr/pvr_ta.c (scenes that need more object pointers than there is room)
set -e
cd "$(dirname "$0")/../.."
P=${PVRSRC:-src/pvr}; d=$(mktemp -d); trap 'rm -rf "$d"' EXIT
sed -n '/^uint16_t ta_opb_tile/,/^_Static_assert(TA_OPB_OP/p; /^static uint32_t tight_words(/,/^\/\* .*ta_texchk\|^#include "ta_texchk/p' $P/pvr_ta.c | sed '/ta_texchk/d' > "$d/t.inc"
sed -n "/^cat > .*kos.h/,/^K$/p" tests/pvr/ta_pack.sh | sed '1d;$d' > "$d/kos.h"      # the constants
gcc -O2 -Wall -Wno-unused -fno-strict-aliasing -I"$d" -I$P -o "$d/t" tests/pvr/ta_tight_host.c && "$d/t"
