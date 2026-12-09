#!/bin/sh
# Host test of the stack guard checks: tests/asm_c/test_stackguard.sh [dc_stackguard.c] [RR]
# Builds the given copy of dc_stackguard.c (default src/platform/) with stub KOS headers (SH-4 `mov r15` -> see below)
# and runs tests/asm_c/test_stackguard.c. RR = stacks checked per dc_stack_check call (default: the file's DC_STACK_RR,
# 0 if it has none = the original all-stacks check, which detects at the first call). A file with own_stack() (the
# caller's own stack checked on every call) must detect a breach of the caller's stack at the first call.
# Mutants of the fast checks (one XOR term of guard_dirty dropped; its short-stack tail one word short; the own-stack
# check disabled) must FAIL: the test reaches every word position and both paths.
set -e
T=$(cd "$(dirname "$0")" && pwd); PORT=$(cd "$T/../.." && pwd)
SRC=${1:-$PORT/src/platform/dc_stackguard.c}
RR=${2:-$(sed -n 's/^#define DC_STACK_RR \([0-9]*\).*/\1/p' "$SRC")}; RR=${RR:-0}
OWN=0; grep -q 'static int own_stack' "$SRC" && OWN=1
O=${TMPDIR:-/tmp}/stackguard_$$; mkdir -p $O; trap 'rm -rf $O' EXIT
# SH-4 `mov r15` (current sp) -> sg_host_sp(): the test sets it per case; outside every stack it is a stack's end, so
# the breach report's scan of the current stack (sp up to that end) is empty on the host, where the memory in between
# is not mapped (and the 32-bit sp mask `sp & ~3u` widened for 64-bit host pointers)
cat > $O/glue.c <<'G'
#include <stdint.h>
uintptr_t dc_psheap_phys_end;
uint32_t dc_psheap_end(void) { return 0; }
uint32_t *dc_stack_main_word_unused;
G
build() {   # build SRC_COPY EXE
    sed -e 's/__asm__ volatile("mov r15, %0" : "=r"(sp));/sp = sg_host_sp();/' -e 's/(sp \& ~3u)/(sp \& ~(uintptr_t)3)/' \
        "$1" > $O/sg.c
    cc -O2 -w -I$T/stackguard_stub -I"$(dirname "$SRC")" -I$PORT/src/platform $O/sg.c $O/glue.c $T/test_stackguard.c -o $2
}
build "$SRC" $O/t
r=0; $O/t $RR $OWN || r=$?
mutant() {   # mutant NAME SED_EXPR: must change the file and FAIL
    sed -e "$2" "$SRC" > $O/m.c
    if cmp -s "$SRC" $O/m.c; then echo "test_stackguard: mutant '$1' did not apply"; r=1; return; fi
    build $O/m.c $O/tm
    if $O/tm $RR $OWN > $O/m.log; then echo "test_stackguard: mutant '$1' PASSES (test too weak)"; r=1
    else echo "test_stackguard: mutant '$1' FAILs as required ($(grep -c '^FAIL' $O/m.log) failure lines shown)"; fi
}
if grep -q 'guard_dirty' "$SRC"; then
    mutant "guard word k%8==7 not tested" 's/ | (p\[k + 7\] ^ CANARY)//'
    mutant "short-stack tail one word short" 's/} else for (; k < n; k++)/} else for (; k + 1 < n; k++)/'
fi
[ $OWN = 1 ] && mutant "own-stack check off" 's/int own = own_stack();/int own = -1;/'
exit $r
