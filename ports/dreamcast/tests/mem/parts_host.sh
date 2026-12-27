#!/bin/sh
# Host test of partly filled code frames: sh tests/mem/parts_host.sh  (DC_VMEM=file: another source, a mutation)
set -e
cd "$(dirname "$0")/../.."
mkdir -p build-mem
V=${DC_VMEM:-src/mem/dc_vmem.c}
{ awk '/^#define MX_N/{f=1} /^\/\* clock replacement/{exit} f{print}' "$V"
  awk '/^static unsigned pick_victim\(/{f=1} f{print} f&&/^}/{exit}' "$V"
  awk '/^static void evict\(unsigned/{f=1} f{print} f&&/^}/{exit}' "$V"
  awk '/^static void frame_map\(/{f=1} f{print} f&&/^}/{exit}' "$V"
  awk '/^static int pg_has\(/{f=1} /^int \(\*dc_vm_fatal_hook\)/{exit} f{print}' "$V"
  awk '/^int dc_vm_resident\(/{f=1} f{print} f&&/^}/{exit}' "$V"
  awk '/^static uint8_t pin_use\[256\];/{f=1} /^\/\* A frame of the PAGED pool for work of the caller/{exit} f{print}' "$V"
  awk '/^void \*dc_vm_frame_take\(/{f=1} f{print} f&&/^}/{exit}' "$V"
  awk '/^void dc_vm_frame_give/{f=1} f{print} f&&/^}/{exit}' "$V"
  awk '/^void dc_vm_mix\(/{f=1} f{print} f&&/^}/{exit}' "$V"
  echo 'static void pager_fill(region_t *r, uint32_t page, uint32_t va) { struct { uint32_t va; int ctx; } f_ = { va, 0 }, *f = &f_;'
  awk '/^static void pager_entry\(/{g=1} g&&/^    for \(;;\) \{/{f=1} f&&/mutex_unlock/{exit} f{print}' "$V"
  echo '}'
  echo 'static void page_miss(region_t *r, uint32_t page, uint32_t va) {'
  awk '/^static void miss\(irq_t/{g=1} g&&/^    uint16_t i = r->pt\[page\];/{f=1} f&&/a page-in is needed/{exit} f{print}' "$V"
  echo '    irq_off = 0; pager_fill(r, page, va); irq_off = 1; page_miss(r, page, va); }'; } > build-mem/parts_vm.inc
grep -q 'thread_fill(' build-mem/parts_vm.inc && grep -q 'part_miss(r, page, va)' build-mem/parts_vm.inc && grep -q '^int dc_vm_pin' build-mem/parts_vm.inc
gcc -O1 -g -Wall -Wno-unused -Wno-int-to-pointer-cast -Wno-pointer-to-int-cast -fsanitize=address,undefined -Ibuild-mem tests/mem/parts_host.c -o build-mem/parts_host
build-mem/parts_host
