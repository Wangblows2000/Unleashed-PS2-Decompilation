#!/bin/sh
# The CPU writes on while the TA DMA of a spill runs: ta_grow, send_run, send_range, ta_send_list, ta_release of src/pvr/pvr_ta.c
# against a DMA that takes its time and reads RAM behind the cache line by line; then irq_done of src/dma/dc_dma.c (a transfer
# that lost data stops the queue).   sh tests/pvr/ta_dma.sh [pvr_ta.c [dc_dma.c]]   (host, seconds; other files: broken copies)
cd "$(dirname "$0")/../.." || exit 1
P=${1:-src/pvr/pvr_ta.c}; D=${2:-src/dma/dc_dma.c}
T=$(mktemp -d) || exit 1; trap 'rm -rf "$T"' EXIT
{ sed -n '/^static dc_dma_ticket ta_tk\[/,/^#endif$/p; /^uint32_t \*ta_grow(/,/^}/p' "$P"
  sed -n '/^#define TA_DMA_MIN /,/^#include "ta_texchk.h"/p' "$P" | sed '$d'
  sed -n '/^uint32_t ta_send_list(/,/^}/p; /^void ta_release(/,/^}/p' "$P"; } > "$T/ta.inc"
{ sed -n '/^#define STOP_AFTER /p; /^#define TA_ERR /p; /^static uint32_t dma_clean;/p; /^static volatile uint8_t dma_stop;/p; /^static void irq_done(/,/^}/p' "$D" |
  sed 's/\*(volatile uint32_t \*)0xFFA00020u/R_SAR/; s/\*(volatile uint32_t \*)0xFFA00028u/R_TCR/'; } > "$T/irq.inc"
for v in "" -DDC_NOSTATS; do
    cc -O1 -g -Wall -Wno-unused -fsanitize=address,undefined $v -I"$T" -o "$T/t" tests/pvr/ta_dma_host.c && "$T/t" || exit 1
done
