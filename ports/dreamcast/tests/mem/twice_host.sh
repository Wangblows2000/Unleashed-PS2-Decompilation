#!/bin/sh
# Host test, state changed between a look and its use: sh tests/mem/twice_host.sh  (DC_VMEM=, DC_DMAC=: other sources, a mutation)
set -e
cd "$(dirname "$0")/../.."; mkdir -p build-mem
V=${DC_VMEM:-src/mem/dc_vmem.c}; D=${DC_DMAC:-src/dma/dc_dma.c}
fn() { awk -v s="$2" 'index($0, s) == 1 {f=1} f{print} f && (/^}/ || (/}$/ && index($0, s) == 1)) {exit}' "$1"; }
{ awk '/^#define PIN_HELD /{print}' "$V"
  fn "$V" 'static inline int fpinned('; fn "$V" 'static void pin_put('; fn "$V" 'void dc_vm_hold('
  fn "$V" 'uint32_t dc_vm_phys(' | sed 's/__asm__ volatile("stc sr, %0" : "=r"(sr));/sr = 0;/'
  fn "$V" 'void dc_vm_note_write(' | sed 's/__asm__ volatile("stc sr, %0" : "=r"(sr));/sr = 0;/'; } > build-mem/twice_vm.inc
{ awk '/^static dc_dma_ticket next_seq\(/{print}' "$D"
  awk '/^static (int|dc_dma_ticket) enqueue\(/{f=1} f{print} f&&/^}/{exit}' "$D"; fn "$D" 'static dc_dma_ticket submit('; } > build-mem/twice_dma.inc
gcc -O1 -g -w -fsanitize=address,undefined -Ibuild-mem tests/mem/twice_host.c -o build-mem/twice_vm
gcc -DDMA -O1 -g -w -fsanitize=address,undefined -Ibuild-mem tests/mem/twice_host.c -o build-mem/twice_dma
r=0; build-mem/twice_vm || r=1; build-mem/twice_dma || r=1; exit $r
