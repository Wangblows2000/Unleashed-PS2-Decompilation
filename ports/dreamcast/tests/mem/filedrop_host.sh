#!/bin/sh
# Host test: file pages in use against the clock and the re-read (src/mem/dc_vmem.c): sh tests/mem/filedrop_host.sh  (from the port root)
# DC_VMEM=file: another dc_vmem.c (a mutation)
set -e
cd "$(dirname "$0")/../.."
mkdir -p build-mem
V=${DC_VMEM:-src/mem/dc_vmem.c}
{ awk '/^#define (FR_[A-Z0-9]+|FAGE_DROP|FCOLD_MS|FCOLD64|FWARM_MS|FWARM64|PIN_HELD) /{sub(/\/\*.*/, ""); print}' "$V"
  awk '/^#define USE_UPD /{f=1} f{print} /^static void use_update\(void\)/{exit}' "$V"
  awk '/^static inline int fpinned\(/{print}' "$V"
  awk '/^static uint32_t zr_reclaim_\(unsigned \*bgv, uint32_t \*bgh\) \{/{f=1} f{print} f&&/^}/{exit}' "$V"
  awk '/^static int file_refill_\(region_t \*r, uint32_t pg, uint32_t pc\) \{/{f=1} f{print} f&&/^}/{exit}' "$V"; } > build-mem/filedrop_body.inc
grep -q 'dc_cold_file_get(sa' build-mem/filedrop_body.inc
gcc -O1 -g -w -fsanitize=address,undefined -Ibuild-mem tests/mem/filedrop_host.c -o build-mem/filedrop_host
build-mem/filedrop_host
