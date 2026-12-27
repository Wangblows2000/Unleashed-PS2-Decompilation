#!/bin/sh
# Host test: which page goes when every page is in use (src/mem/dc_vmem.c): sh tests/mem/victim_host.sh  (from the port root)
# DC_VMEM=file: another dc_vmem.c (a mutation)
set -e
cd "$(dirname "$0")/../.."
mkdir -p build-mem
V=${DC_VMEM:-src/mem/dc_vmem.c}
{ awk '/^#define (FR_[A-Z0-9]+|FAGE_DROP|FCOLD_MS|FCOLD64|FWARM_MS|FWARM64|BG_RESERVE) /{sub(/\/\*.*/, ""); print} /^#define PIN_HELD |^static inline int fpinned\(/{print}' "$V"
  awk '/^#define USE_UPD /{f=1} f{print} /^static void use_update\(void\)/{exit}' "$V"
  awk '/^static void prot_admit\(unsigned fi/{f=1} f{print} f&&/^}/{exit}' "$V"
  awk '/^static uint32_t zr_reclaim_\(unsigned \*bgv, uint32_t \*bgh\) \{/{f=1} f{print} f&&/^}/{exit}' "$V"; } > build-mem/victim_body.inc
gcc -O2 -w -Ibuild-mem tests/mem/victim_host.c -o build-mem/victim_host
build-mem/victim_host
