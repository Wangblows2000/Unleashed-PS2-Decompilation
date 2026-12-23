#!/bin/sh
# What the PVR may still read is not written or freed: vfree (queue full), pal_bind (palette units), dcmv_destroy, and the
# order pin -> write-back of a DMA source (dc_dma.c submit), taken from the sources and run against a model of the chip.
#   sh tests/pvr/inflight.sh [gs_pvr.c [dc_dma.c [dc_movie.c]]]   (host, seconds; other files: broken copies)
cd "$(dirname "$0")/../.." || exit 1
G=${1:-src/pvr/gs_pvr.c}; D=${2:-src/dma/dc_dma.c}; M=${3:-src/movie/dc_movie.c}
T=$(mktemp -d) || exit 1; trap 'rm -rf "$T"' EXIT
sed -n '/^static void zq_reap(void) {/,/^}/p;/^static void vfree(/,/^}/p;/^void gs_pvr_vfree(/p' "$G" > "$T/vfree.h"
sed -n '/^    int best = -1; uint32_t best_age/,/^    S.pal_new++;$/p' "$G" > "$T/pal.h"
sed -n '/^static dc_dma_ticket submit(/,/^}/p' "$D" > "$T/submit.h"
sed -n '/^static uint32_t tex_bytes(/p;/^void dcmv_destroy(/,/^}/p' "$M" > "$T/destroy.h"
for f in vfree pal submit destroy; do [ -s "$T/$f.h" ] || { echo "inflight: $f not found: FAIL"; exit 1; }; done
cc -O1 -g -Wall -Wno-unused -Wno-address -DDC_NOSTATS -I"$T" -o "$T/t" tests/pvr/inflight_host.c && "$T/t"
