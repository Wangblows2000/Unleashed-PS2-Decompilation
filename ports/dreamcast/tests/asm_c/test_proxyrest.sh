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
neg "caller" 's/!(enemy || FROM_OBJECT()) || //'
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
neg "ground" 's/s->left \&\& touch > 0/s->left/'
neg "contact count" 's/ \&\& touch == s->touch \&\& dt/ \&\& dt/'
neg "long update" 's/ \&\& dt <= 2.0f \* s->dt//'
neg "axis" 's/near(ax, zero, 3, NEAR) \&\& near(ax + 3, zero, 3, NEAR)/1/'
neg "shape" 's/W(shape) == CAPSULE/1/'
neg "rest" 's/3, REST)/3, 1.0f)/'
neg "stagger" 's/k < PERIOD - 1 ? k + 1 : 1/PERIOD - 1/'
neg "place after" 's/p\[i\] = s->out\[i\];/;/'
neg "distance" 's/#define FAR 8.0f/#define FAR 7.5f/'
neg "height" 's/x \* x + z \* z; }/x * x + z * z + (a[1] - b[1]) * (a[1] - b[1]); }/'
neg "speed" 's/#define STRIDE 0.09f/#define STRIDE 0.2f/'
neg "copy after copy" 's/s->walks = 0; //'
neg "ground of a walker" 's/known \&\& touch > 0 \&\& touch == s->touch/known/'
neg "body of a walker" 's/^        if (!near(p->at, q->at, 3, NEAR) || !near(p->turn, q->turn, 3, TURN)) return 0;$//'
neg "list of a walker" 's/ || s->in.n != now->n//'
neg "bodies of a walker" 's/^        if (p->body != q->body) return 0;$//'
neg "no player" 's/!pl || //'
neg "update length" 's/by\[i\] \* part/by[i]/'
neg "both ways together" 's/ || !(mx \* mx + mz \* mz < STRIDE \* STRIDE)//'
neg "what its code adds" 's/!near(add, s->shift, 3, STEADY) || //; s/near(add, s->shift, 3, STEADY) \&\& //'
neg "object" 's/(enemy || FROM_OBJECT())/enemy/'
neg "object as a walker" 's/if (enemy \&\& known/if (known/'
