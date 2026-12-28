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
neg "scene key byte check skipped" 's/if (i == x->nw \&\& .*) e = x;/e = x;/'
neg "scene key count check dropped" 's/x->tree == tree \&\& x->cnt == cnt) {/x->tree == tree) {/'
neg "scene key frees ignored" 's/ps.inval += e->valid; e->valid = 0; return;/return;/'
neg "scene key found test on upper" 's/ref = RD(lb + 0x14u);/ref = RD(ub + 0x14u);/'
neg "CSD arena not memoised" 's/    if (a - CA_VA < CA_SIZE) return CA_SIZE - (a - CA_VA);/    (void)0;/'
neg "frees: last piece of the range" 's/^    for (; g <= e; g++)$/    for (; g < e; g++)/'
neg "frees: slot not taken out of its old chain" 's/^    ix_off(s);$/    (void)0;/'
neg "frees: end of the range" 's/if (ix_at\[s\] - lo < hi - lo) { const uint32_t a = ix_at\[s\]; \*p/if (ix_at[s] - lo <= hi - lo) { const uint32_t a = ix_at[s]; *p/'
neg "frees: a layout keeps the bsearch entries" 's/for (uint32_t s = 0; s < IX_S; s++)/for (uint32_t s = 0; s < IX_T0 - CSDM_N; s++)/'
neg "frees: a tree put out keeps its entries" 's/^    if (o) tr_drop(o);$/    (void)o;/'
neg "frees: a freed tree keeps its entries" 's/^    if (s >= IX_T0) { tr_drop(a); return; }/    if (s >= IX_T0) return;/'
neg "scene key last word not compared" 's/ \&\& !((a\[i\] ^ b\[i\]) \& x->last)//'
neg "scene key of a text buffer kept by its pointer" 's/if (key - CSDM_LIT >= CSDM_LITN) for/if (0) for/'
