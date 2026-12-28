#!/bin/sh
# Host check of src/platform/dc_proxyrest.c (enemies that stand still keep their last ground step) against a stand-in; negative controls must FAIL.
# usage (from ports/dreamcast): sh tests/asm_c/test_proxyrest.sh
set -e
cd "$(dirname "$0")/../.."
mkdir -p build; T=$(mktemp -d ${TEST_TMP:-build}/test_proxyrest.XXXXXX); trap 'rm -rf $T' EXIT
S=src/platform/dc_proxyrest.c
CC="gcc -O1 -w -fno-pie -no-pie -fno-strict-aliasing -ffp-contract=off -Wl,-Ttext-segment=0x58000000 -include tests/asm_c/test_proxyrest.h"
$CC -o $T/t tests/asm_c/test_proxyrest.c $S -lm
$T/t
neg() {   # neg NAME SED-EXPR: the mutant must fail
  sed "$2" $S > $T/mut.c
  if cmp -s $S $T/mut.c; then echo "test_proxyrest: negative control ($1) did not apply"; exit 1; fi
  if $CC -o $T/m tests/asm_c/test_proxyrest.c $T/mut.c -lm && ! $T/m > $T/out; then echo "test_proxyrest: negative control ($1) FAILs as required"
  else echo "test_proxyrest: negative control passed: the test cannot see a wrong $1"; exit 1; fi
}
neg "caller" 's/!FROM_OVERLAY() || //'
neg "place" 's/!near(a->in, b->in, 3, NEARP) || //'
neg "velocity" 's/!near(a->in + 3, b->in + 3, 3, NEARV) || //'
neg "rotation" 's/ || !near(a->in + 6, b->in + 6, 9, NEAR)//'
neg "bodies" 's/ || !near(p->at, q->at, 3, NEAR)//'
neg "bodies' turn" 's/ || !near(p->turn, q->turn, 3, TURN)//'
neg "list" 's/p->body != q->body || //'
neg "count" 's/ || a->n != b->n//'
neg "phantom" 's/a->phantom != b->phantom || //'
neg "listeners" 's/ || W(self + 0xB4)//'
neg "period" 's/#define PERIOD 8/#define PERIOD 64/'
neg "ground" 's/ touch > 0 \&\&//'
neg "contact count" 's/ \&\& touch == s->touch//'
neg "long update" 's/ \&\& dt <= 2.0f \* s->dt//'
neg "axis" 's/near(ax, zero, 3, NEAR) \&\& near(ax + 3, zero, 3, NEAR)/1/'
neg "shape" 's/W(shape) == CAPSULE/1/'
neg "rest" 's/3, REST)/3, 1.0f)/'
neg "stagger" 's/(uint8_t)(k % (PERIOD - 1)) + 1/PERIOD - 1/'
neg "place after" 's/p\[i\] = s->out\[i\];/;/'
