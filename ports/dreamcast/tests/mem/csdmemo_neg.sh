#!/bin/sh
# Negative controls for tests/mem/csdmemo_host.c: each mutant of src/mem/dc_csdmemo.c must FAIL the host test.
# usage (from tests/mem): sh csdmemo_neg.sh BUILD_DIR
set -e
B=$1; mkdir -p $B/csdneg/m
neg() {   # neg NAME SED-EXPR
  sed "$2" ../../src/mem/dc_csdmemo.c > $B/csdneg/m/dc_csdmemo.c
  cp ../../src/mem/dc_csdarena.h $B/csdneg/m/
  if cmp -s ../../src/mem/dc_csdmemo.c $B/csdneg/m/dc_csdmemo.c; then echo "csdmemo_neg: mutant ($1) did not apply"; exit 1; fi
  sed 's|#include "../../src/mem/dc_csdmemo.c"|#include "m/dc_csdmemo.c"|' csdmemo_host.c > $B/csdneg/t.c
  if gcc -O1 -w -no-pie -o $B/csdneg/t $B/csdneg/t.c && ! $B/csdneg/t > $B/csdneg/out 2>&1; then echo "csdmemo_neg: ($1) FAILs as required"
  else echo "csdmemo_neg: mutant passed: the test cannot see a wrong $1"; exit 1; fi
}
neg "scene key byte check skipped" 's/            if (x->key\[i\] == k\[i\]) e = x;/            e = x;/'
neg "scene key count check dropped" 's/x->tree == tree \&\& x->cnt == cnt) {/x->tree == tree) {/'
neg "scene key frees ignored" 's/^    pk_freed(lo, hi);$/    (void)pk_freed;/'
neg "scene key found test on upper" 's/    if (lb != ub) CsdmRCPtr_Assign(ret, lb + 0x10u);/    if (lb != ub) CsdmRCPtr_Assign(ret, ub + 0x10u);/'
neg "CSD arena not memoised" 's/    if (a - CA_VA < CA_SIZE) return CA_SIZE - (a - CA_VA);/    (void)0;/'
neg "free filter: last piece of the range" 's/        for (; g <= e; g++) if (cg/        for (; g < e; g++) if (cg/'
neg "free filter: piece map not filled" 's/ cg\[p >> 5\] |= 1u << (p \& 31u); }/ }/'
