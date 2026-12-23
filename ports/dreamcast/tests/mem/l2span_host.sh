#!/bin/sh
# Host test of dc_cold_l2_release_span (src/mem/dc_cold.c): sh tests/mem/l2span_host.sh  (from the port root)
set -e
cd "$(dirname "$0")/../.."
mkdir -p build-mem
{ echo 'static uint32_t fxa[64], fxn[64]; static unsigned nfx;'
  awk '/^unsigned dc_pvrmem_span\(/{f=1} f{print} f&&/^}/{exit}' src/mem/dc_pvrmem.c
  awk '/^static inline void l2_drop\(/{f=1} f{print} f&&/^}/{exit}' src/mem/dc_cold.c
  awk '/^static void l2_held\(/{f=1} f{print} f&&/^}/{exit}' src/mem/dc_cold.c
  awk '/^int dc_cold_l2_release_span\(uint32_t bytes, int code\) \{/{f=1} f{print} f&&/^}/{exit}' src/mem/dc_cold.c; } > build-mem/l2span_body.inc
grep -q 'return 1;' build-mem/l2span_body.inc
gcc -O1 -Wall -Werror -Wno-address -Ibuild-mem tests/mem/l2span_host.c -o build-mem/l2span_host
build-mem/l2span_host
