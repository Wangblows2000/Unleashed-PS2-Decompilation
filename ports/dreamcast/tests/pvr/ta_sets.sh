#!/bin/sh
# ta_sets_host.c against the code as it stands: KOS's own buffer allocation, tile matrices and register writes (the installed
# source) with ta_sets, ta_set0, ta_open, ta_scene of src/pvr/pvr_ta.c. PVRSRC=<dir>: another pvr_ta.[ch]
set -e
cd "$(dirname "$0")/../.."
P=${PVRSRC:-src/pvr}; K=${KOS_BASE:-/opt/toolchains/kos}/kernel/arch/dreamcast/hardware/pvr
d=$(mktemp -d); trap 'rm -rf "$d"' EXIT
sed -n '/^\/\* Total number of OPBs/,/^extern volatile pvr_state_t/p' $K/pvr_internal.h > "$d/st.inc"
{ sed -n '/^#define BYTES_TO_WORDS/,/^#define PVR_TILE_MATRIX_HEADER/p;/^static void pvr_init_tile_matrix(/,/^}/p;/^void pvr_init_tile_matrices/,/^}/p;/^void pvr_allocate_buffers/,/^}/p' $K/pvr_buffers.c | sed 's/(uint32_t \*)PVR_RAM_BASE/vram/'
  sed -n '/^void pvr_sync_view/,/^}/p;/^void pvr_sync_reg_buffer/,/^}/p' $K/pvr_misc.c; } > "$d/buf.inc"
sed -n '/^#define TA_OPB_OP /,/^#define TA_OPB_CAP/p' $P/pvr_ta.h > "$d/ta.inc"
sed -n 's/^#define TA_OPB_\(GAP\|CAPP\)/&/p' $P/pvr_ta.h >> "$d/ta.inc"
sed -n '/^#define DC_HOLLY_RECS/,/dc_holly_rec_t;$/p' src/platform/dc_hwwatch.h >> "$d/ta.inc"
{ sed -n '/^#define TA_ENTRY0/p; /^static uint32_t ta_multi, ta_single;/,/^}/p; /^static uint32_t g_tmo;/p; /^static void render_tmo(/,/^}/p; /^static int kos_wait(/,/^}/p; /^static int wait_ready(/,/^}/p; /^uint32_t ta_wait_idle(/,/^}/p' $P/pvr_ta.c | sed 's/(PVR_RAM_BASE + pvr_state/((uintptr_t)vram + pvr_state/'
  sed -n '/^static struct .* rnd;/p; /^#define TA_ERR/p; /^uint32_t ta_tight;/,/^static void held_end/p' $P/pvr_ta.c
  sed -n '/^static uint32_t last_rtt/,/^}/p; /^static void opb_unit(/,/^}/p; /^uint32_t ta_opb_sent(/,/^}/p' $P/pvr_ta.c
  sed -n '/^#define TA_LISTS/,/^\/\* 1: scene open/p' $P/pvr_ta.c | sed '$d; s/(PVR_RAM_BASE + ta_multi)/((uintptr_t)vram + ta_multi)/; s/^\( *while (\)(pvr_state/\1(list_irq(), pvr_state/'
  sed -n '/^int ta_open(/,/^}/p; /void title_scene(/,/^}/p; /^void ta_scene(/,/^}/p' $P/pvr_ta.c; } > "$d/sets.inc"
gcc -O1 -Wall -Wno-unused -Wno-address -I"$d" -o "$d/t" tests/pvr/ta_sets_host.c && "$d/t"
