#!/bin/sh
# Host test of the pins of stage play: sh tests/mem/pins_host.sh  (DC_COLD=file, DC_VMEM=file: another source, a mutation)
set -e
cd "$(dirname "$0")/../.."
mkdir -p build-mem
C=${DC_COLD:-src/mem/dc_cold.c} V=${DC_VMEM:-src/mem/dc_vmem.c}
{ awk '/^static unsigned pick_victim\(/{f=1} f{print} f&&/^}/{exit}' "$V"
  awk '/^static void evict\(unsigned/{f=1} f{print} f&&/^}/{exit}' "$V"
  awk '/^static uint8_t pin_use\[256\];/{f=1} /^\/\* A frame of the PAGED pool for work of the caller/{exit} f&&!/pg_touch\(uint32_t/{print}' "$V"
  awk '/^void dc_vm_pin_sample\(/{f=1} /^\/\* Unserviceable fault/{exit} f{print}' "$V"; } > build-mem/pins_vm.inc
awk '/^unsigned dc_cold_l2_grow\(/{f=1} f&&/^    if \(!l2s\[0\]\)/{exit} f&&/^    (l2_flip|if|    )|^    }/{print}' "$C" > build-mem/pins_flip.inc
{ grep -E '^#define (PS_MIN|EP_FLIPS) |^static uint32_t ep_gen' "$C"
  awk '/^#define PH_MAX /{f=1} /^\/\* Next and warm tiers/{exit} f{print}' "$C" | sed 's/(void)\*(volatile uint32_t \*)(uintptr_t)va; /TOUCH(va);/'; } > build-mem/pins_cold.inc
grep -q dc_vm_flush build-mem/pins_flip.inc && grep -q 'TOUCH(va)' build-mem/pins_cold.inc && grep -q '^static void play_storm' build-mem/pins_cold.inc && grep -q '^uint32_t dc_vm_pin_old' build-mem/pins_vm.inc
gcc -O1 -g -Wall -Wno-unused -Wno-misleading-indentation -Wno-int-to-pointer-cast -fsanitize=address,undefined -Ibuild-mem tests/mem/pins_host.c -o build-mem/pins_host
build-mem/pins_host
