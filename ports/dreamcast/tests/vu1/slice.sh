#!/bin/bash
# tests/vu1/slice.sh [dc_strip.c]: host test of slice() (cut out of the source): as many batches as both layers have room for without a cut of the pool, never fewer than with 8 chunks,
# all of them in the end.  Controls (must FAIL): BREAK=margin, BREAK=most.
set -e
cd "$(dirname "$0")/../.."; T=$(mktemp -d); trap 'rm -r "${T:?}"' EXIT
{ echo '#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#define NI static
#define TA_CHUNK 128u
#define DC_NM1_VMAX 26u
#define NEAR_MAX (12 * (DC_NM1_VMAX - 2))
static uint32_t fc, pair; static uint32_t ta_free_chunks(void) { return fc; }'
  sed -n '/^enum { SLICE_X = /p;/^NI uint32_t slice(/,/^}/p' "${1:-src/platform/dc_strip.c}" | case $BREAK in margin) sed 's/f - 2/f + 1/';; most) sed 's/: 16)/: 40)/';; *) cat;; esac
  echo 'int main(void) {
    unsigned long one = 0, old = 0, all = 0;
    for (int k = 0; k < 200000; k++) {
        uint32_t bl, ns[3 * 64], nb = 1 + rand() % 64, st = 1 + rand() % 3, d = 0, o = 0; for (uint32_t i = 0; i < nb; i++) ns[st * i] = (uint32_t)(3 + rand() % 24) << 26 | (rand() & 0x3FFFFFF);
        fc = rand() % 33; all++;
        while (d < nb) {
            const uint32_t c = slice(ns + st * d, st, nb - d, bl = rand() & 64); uint32_t n = 0; for (uint32_t i = 0; i < c; i++) n += ns[st * (d + i)] >> 26;
            const uint32_t need = pair + 16 + TA_CHUNK, big = pair + 16 > 8 * TA_CHUNK;      /* gs_pvr_vu_room */
            if (!c || c > nb - d || pair != 2 * n + SLICE_X || pair > 2048 || (bl && pair + 16 > 8 * TA_CHUNK) || (big && need > fc * TA_CHUNK) || (c < nb - d && n + (ns[st * (d + c)] >> 26) <= SLICE_V)) { printf("SLICE FAIL: %u chunks free, %u batches, %u vertices, pair %u\n", fc, c, n, pair); return 1; }
            d += c; one++;
        }
        for (d = 0; d < nb; old++) { uint32_t n = 0; while (d < nb && n + (ns[st * d] >> 26) <= SLICE_V) n += ns[st * d++] >> 26; }
        if (one > old) { printf("SLICE FAIL: more slices than before\n"); return 1; }
    }
    printf("SLICE PASS: %lu meshes, %lu slices, %lu with 8 chunks each\n", all, one, old); return 0; }'; } > $T/t.c
gcc -O1 -Wall -Wno-unused -o $T/t $T/t.c && $T/t
