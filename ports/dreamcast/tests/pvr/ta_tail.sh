#!/bin/sh
# Lists that end without the CPU (docs/DMA.md): the whole channel 2 queue of src/dma/dc_dma.c, the send, open and close side of src/pvr/pvr_ta.c and KOS's
# PVR interrupt against a model of DMAC, Holly events and TA that moves on at every basic block of the code (-fsanitize-coverage), so an interrupt can come
# at any of them; then with ends lost, reported twice, late.   sh tests/pvr/ta_tail.sh [pvr_ta.c [dc_dma.c]]   (host, seconds; other files: broken copies)
cd "$(dirname "$0")/../.." || exit 1
P=${1:-src/pvr/pvr_ta.c}; D=${2:-src/dma/dc_dma.c}; K=/opt/toolchains/kos/kernel/arch/dreamcast/hardware/pvr
T=$(mktemp -d) || exit 1; trap 'rm -rf "$T"' EXIT
sed -n '/^#define QN 64/,$p' "$D" | sed '/^#define \(CH2_SAR\|CH2_DAR\|CH2_TCR\|CH2_CHCR\|C2DSTAT\|C2DLEN\|C2DST\|ISTNRM\|TA_FREE\) /d; s/ISTNRM = C2D_EVT;/hw_ack(C2D_EVT);/
  s/\*(volatile uint32_t \*)0xFFA00020u/CH2_SAR/; s/\*(volatile uint32_t \*)0xFFA00028u/CH2_TCR/' > "$T/dma.inc"
sed -n "/^typedef struct {/,/^} dc_dma_stats_t;/p" src/dma/dc_dma.h > "$T/st.inc"
sed -n '/^static void pvr_render_lists/,/^}/p; /^void pvr_int_handler/,/^}/p' $K/pvr_irq.c > "$T/irq.inc"
{ sed -n '/^#define TA_AT/p' "$P" | tail -1
  sed -n '/^static dc_dma_ticket ta_tks\[/,/^#endif$/p; /^static .* \*grow_wait(/,/^}/p; /^uint32_t \*ta_grow(/,/^}/p' "$P"
  sed -n '/^static uint32_t g_tmo;/p; /^static void render_tmo(/,/^}/p; /^static int kos_wait(/,/^}/p; /^static int wait_ready(/,/^}/p; /^uint32_t ta_wait_idle(/,/^}/p' "$P"
  sed -n '/^#define TA_DMA_MIN /,/^#include "ta_texchk.h"/p' "$P" | sed '$d'
  sed -n '/^uint32_t ta_end_clip/p; /^static int ta_lead;/p; /^static void none_put(/,/^uint32_t ta_send_list(/p' "$P" | sed '$d'
  sed -n '/^uint32_t ta_send_list(/,/^}/p; /^void ta_release(/,/^}/p; /^int ta_open(/,/^}/p; /^void ta_close(/,/^}/p; /^void ta_scene(/,/^}/p' "$P"; } |
  sed '/^\/\* After a scene was not rendered/,/^$/d; s/ = __builtin_expect(ta_tight.*/ = send_range;/' > "$T/ta.inc"
for f in dma irq ta; do [ -s "$T/$f.inc" ] || { echo "ta_tail: $f not found: FAIL"; exit 1; }; done
gcc -O2 -g -Wall -Wno-unused -Wno-pointer-to-int-cast -Wno-int-to-pointer-cast -DDC_NOSTATS -fsanitize-coverage=trace-pc -I"$T" -o "$T/t" tests/pvr/ta_tail_host.c && "$T/t"
