#!/bin/sh
# ta_pack_host.c against the code as it stands: list streaming of src/pvr/gs_pvr.c (ta_pack .. pool_short), the pool and
# the pointer estimate of src/pvr/pvr_ta.c (without the early end of the picture: pvrtest_strm case 37)
set -e
cd "$(dirname "$0")/../.."
P=${PVRSRC:-src/pvr}
d=$(mktemp -d); trap 'rm -rf "$d"' EXIT
grep -E '^#define TA_(VRAM_(NUM|DEN)|ENTRY_VRAM) ' $P/gs_pvr.c > "$d/strm.inc"
sed -n '/^static void end_clips(/p' $P/gs_pvr.c >> "$d/strm.inc"
sed -n '/^#define TA_POOL_BYTES/,/^extern void dc_gfx_update_end(/p' $P/gs_pvr.c | sed '$d; s/^#define VB_PACKED .*/#define VB_PACKED vb_packed/; /^static void ce_miss(/,/^}/d; /^void dc_gs_pvr_chain_end(/,/^}/d' >> "$d/strm.inc"
sed -n 's/^#define VB_PACKED /#define VB_PACKED_SRC /p' $P/gs_pvr.c >> "$d/strm.inc"
sed -n '/^#define CLIP_ROOM/,/^}/p; /^static void masks_put(/,/^}/p' $P/gs_pvr.c > "$d/clip.inc"
{ sed -n '/^static void pool_reset(/,/^}/p; /^ta_hot_t ta_hot /p' $P/pvr_ta.c
  sed -n '/^static .*chunk_take(/,/^}/p; /^uint32_t \*ta_grow(/,/^}/p' $P/pvr_ta.c | sed '/^    const dc_dma_ticket t = /,/return grow_wait/d'   # (no DMA here: ta_dma.sh)
  sed -n '/^uint16_t ta_opb_tile/,/^_Static_assert(TA_OPB_OP/p; /^void ta_release(/,/^}/p' $P/pvr_ta.c; } > "$d/pool.inc"
cat > "$d/kos.h" <<'K'
#include <stdint.h>
typedef void *pvr_ptr_t;
#define PVR_CMD_VERTEX_EOL 0xF0000000u
#define PVR_LIST_TR_POLY 2
#define PVR_LIST_OP_POLY 0
#define PVR_LIST_PT_POLY 4
#define PVR_CMD_POLYHDR 0x80840000u
#define PVR_CMD_VERTEX 0xE0000000u
#define PVR_USERCLIP_INSIDE 2u
#define PVR_DEPTHCMP_NEVER 0u
#define PVR_DEPTHCMP_GREATER 4
#define PVR_BLEND_ZERO 0u
#define PVR_BLEND_ONE 1u
#define PVR_BLEND_SRCALPHA 4u
#define PVR_BLEND_INVSRCALPHA 5u
#define PVR_FOG_DISABLE 2u
K
for n in ${FORMS:-TA_PASS_MAX 1u}; do   # scenes of several passes, and the game's way for now (pvr_ta.h TA_GAME_PASSES)
    echo "== TA_GAME_PASSES $n"
    gcc -O2 -Wall -Wno-address -fno-strict-aliasing -DTA_GAME_PASSES=$n -I"$d" -I$P -o "$d/t" tests/pvr/ta_pack_host.c
    "$d/t" "$@"
done
