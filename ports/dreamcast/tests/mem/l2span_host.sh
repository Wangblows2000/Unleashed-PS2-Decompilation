#!/bin/sh
# Host test of dc_cold_l2_release_span (src/mem/dc_cold.c) and of the order in which vram_alloc asks for slots (src/pvr/gs_pvr.c): sh tests/mem/l2span_host.sh  (from the port root)
set -e
cd "$(dirname "$0")/../.."
mkdir -p build-mem
{ echo 'static uint32_t fxa[64], fxn[64]; static unsigned nfx;'
  awk '/^unsigned dc_pvrmem_span\(/{f=1} f{print} f&&/^}/{exit}' src/mem/dc_pvrmem.c
  awk '/^static inline void l2_drop\(/{f=1} f{print} f&&/^}/{exit}' src/mem/dc_cold.c
  awk '/^static void l2_held\(/{f=1} f{print} f&&/^}/{exit}' src/mem/dc_cold.c
  awk '/^static uint32_t l2_release\(uint32_t bytes, int mode\) \{/{f=1} f{print} f&&/^uint32_t dc_cold_l2_release_keep/{exit}' src/mem/dc_cold.c
  awk '/^int dc_cold_l2_release_span\(uint32_t bytes, int code\) \{/{f=1} f{print} f&&/^}/{exit}' src/mem/dc_cold.c; } > build-mem/l2span_body.inc
grep -q 'return 1;' build-mem/l2span_body.inc
# vram_alloc's second pass: from the first span request to the last slot release
awk '/if \(!p && bytes > .*dc_cold_l2_release_span\(bytes \+ 64, 0\)/{f=1} f{print} f&&/dc_cold_l2_release_keep\(bytes\)/{exit}' src/pvr/gs_pvr.c > build-mem/l2span_alloc.inc
grep -q 'release_idle' build-mem/l2span_alloc.inc && grep -q 'release_keep' build-mem/l2span_alloc.inc
gcc -O1 -Wall -Werror -Wno-address -Ibuild-mem tests/mem/l2span_host.c -o build-mem/l2span_host
build-mem/l2span_host
