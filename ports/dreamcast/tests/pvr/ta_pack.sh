#!/bin/sh
# ta_pack_host.c against the code as it stands: list streaming of src/pvr/gs_pvr.c (ta_pack .. pool_short), the pool and
# the pointer estimate of src/pvr/pvr_ta.c
set -e
cd "$(dirname "$0")/../.."
P=${PVRSRC:-src/pvr}
d=$(mktemp -d); trap 'rm -rf "$d"' EXIT
grep -E '^#define TA_VRAM_(NUM|DEN) ' $P/gs_pvr.c > "$d/strm.inc"
sed -n '/^#define TA_POOL_BYTES/,/^extern int dc_fskip_flip(/p' $P/gs_pvr.c | sed '$d; s/^#define VB_LOOSE .*/#define VB_LOOSE vb_loose/' >> "$d/strm.inc"
sed -n 's/^#define VB_LOOSE /#define VB_LOOSE_SRC /p' $P/gs_pvr.c >> "$d/strm.inc"
{ sed -n '/^static uint16_t ta_freec\[/p; /^static void pool_reset(/,/^}/p; /^uint32_t ta_lim = /,/^}/p' $P/pvr_ta.c
  sed -n '/^uint16_t ta_opb_tile/,/^_Static_assert(TA_OPB_OP/p; /^void ta_release(/,/^}/p' $P/pvr_ta.c; } > "$d/pool.inc"
cat > "$d/kos.h" <<'K'
#include <stdint.h>
typedef void *pvr_ptr_t;
#define PVR_CMD_VERTEX_EOL 0xF0000000u
#define PVR_LIST_TR_POLY 2
K
gcc -O2 -Wall -fno-strict-aliasing -I"$d" -I$P -o "$d/t" tests/pvr/ta_pack_host.c && "$d/t"
