#!/bin/sh
# Host test of the stack guard checks: tests/asm_c/test_stackguard.sh [dc_stackguard.c] [RR]
# Builds the given copy of dc_stackguard.c (default src/platform/) with stub KOS headers (SH-4 `mov r15` -> see below) and runs tests/asm_c/test_stackguard.c. RR = stacks checked per dc_stack_check call (0 = the original
# all-stacks check, which detects at the first call; pass the file's DC_STACK_RR for the round-robin version).
set -e
T=$(cd "$(dirname "$0")" && pwd); PORT=$(cd "$T/../.." && pwd)
SRC=${1:-$PORT/src/platform/dc_stackguard.c}; RR=${2:-0}
O=${TMPDIR:-/tmp}/stackguard_$$; mkdir -p $O
# SH-4 `mov r15` (current sp) -> sg_host_sp(): the test returns the breached stack's end, so the breach report's scan
# of the current stack (sp up to that end) is empty on the host, where the memory in between is not mapped
# (and the 32-bit sp mask `sp & ~3u` widened for 64-bit host pointers)
sed -e 's/__asm__ volatile("mov r15, %0" : "=r"(sp));/sp = sg_host_sp();/' -e 's/(sp \& ~3u)/(sp \& ~(uintptr_t)3)/' "$SRC" > $O/sg.c
cat > $O/glue.c <<'G'
#include <stdint.h>
uintptr_t dc_psheap_phys_end;
uint32_t dc_psheap_end(void) { return 0; }
uint32_t *dc_stack_main_word_unused;
G
cc -O2 -w -I$T/stackguard_stub -I"$(dirname "$SRC")" -I$PORT/src/platform $O/sg.c $O/glue.c $T/test_stackguard.c -o $O/t
$O/t $RR; r=$?
rm -rf $O; exit $r
