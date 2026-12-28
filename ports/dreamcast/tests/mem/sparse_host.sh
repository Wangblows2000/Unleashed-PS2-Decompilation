#!/bin/sh
# Host test: pages in use that the game touches in few parts leave by parts (src/mem/dc_vmem.c lk_step, lk_take), on recorded touches of 0x4E and 0x18
# (tests/mem/touches, made by pagetouch.py): sh tests/mem/sparse_host.sh  (from the port root).  DC_VMEM=file: another dc_vmem.c (a mutation)
set -e
cd "$(dirname "$0")/../.."
mkdir -p build-mem
V=${DC_VMEM:-src/mem/dc_vmem.c}
{ awk '/^#define (FR_[A-Z0-9]+|FAGE_DROP|FCOLD_MS|FCOLD64|FWARM_MS|FWARM64|BG_RESERVE|SP_PROMOTE|SP_DENSE|SPI_IDLE|LK_[A-Z]+) /{sub(/\/\*.*/, ""); print} /^#define PIN_HELD |^static inline int fpinned\(/{print}' "$V"
  awk '/^static struct .* lk;$/{print} /^static uint32_t \*lkm;/{print}' "$V"
  awk '/^#define USE_UPD /{f=1} f{print} /^static void use_update\(void\)/{exit}' "$V"
  awk '/^static void prot_admit\(unsigned fi/{f=1} f{print} f&&/^}/{exit}' "$V"
  for n in 'static int lk_may' 'static void lk_step' 'static int lk_take' 'static uint32_t zr_reclaim_'; do
    awk -v n="$n(" 'index($0, n) == 1 && /\{/{f=1} f{print} f&&/^}/{exit}' "$V"; done; } > build-mem/sparse_body.inc
for z in ${FRAMES:-116 124 132 140 148 156}; do
  gcc -O2 -w -DLK_ZN -DZN=${z}u -Ibuild-mem -Itests/mem tests/mem/sparse_host.c -o build-mem/sparse_host
  build-mem/sparse_host
done
