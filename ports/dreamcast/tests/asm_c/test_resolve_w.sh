#!/bin/sh
# Host test of the generated wide_ind.c (tools/audit/gen_wide_ind.py): mips_resolve_w, its memo and the inline-cache
# miss path dc_ic_miss[_w] against a model of mips_resolve (tests/asm_c/test_resolve_w.c). From build-xlate X7's
# test_resolve_w (wide answers old vs new) and P3 (build-plan/nonrender_plan_b94.md #7).
# usage (ports/dreamcast): sh tests/asm_c/test_resolve_w.sh [GEN] [ROWS] [HEADER]
#   GEN     default tools/audit/gen_wide_ind.py (an older copy: its output must PASS too, without the budget checks)
#   ROWS    default src/game/wide_indirect.txt
#   HEADER  default src/platform/dc_resolve_memo.h
# Runs the generated file (PASS expected) and, when it has the fill budget, mutants (FAIL expected): refill without the
# memo check (caches W_ adapters and overlay answers), adapter cached in the site, no budget, inline dc_wmemo hit without the key test,
# inline dc_rmemo probe of another address, overlay answer cached (the plan's negative control).
cd "$(dirname "$0")/../.."
GEN=${1:-tools/audit/gen_wide_ind.py}; ROWS=${2:-src/game/wide_indirect.txt}; H=${3:-src/platform/dc_resolve_memo.h}
O=${TMPDIR:-/tmp}/resolve_w_test.$$; mkdir -p $O
HA="$(cd "$(dirname $H)" && pwd)/$(basename $H)"
python3 $GEN $ROWS $O/gen.c || exit 1
sed "s|^#include \"../../src/platform/dc_resolve_memo.h\".*|#define RMEMO_LOCK() do {} while (0)\n#define RMEMO_UNLOCK() do {} while (0)\n#include \"$HA\"|" $O/gen.c > $O/wide_ind.c
grep -q "#include \"$HA\"" $O/wide_ind.c || { echo "test_resolve_w: memo include not found in the generated file"; exit 1; }
# stub targets: one per wide row, recording its index (prototype mismatch is harmless: no argument is read)
names=$(sed -n 's/^extern [a-z0-9_]* \(func_[0-9A-Fa-f]*\)(.*__attribute__((weak));$/\1/p' $O/wide_ind.c)
{ echo 'volatile int t_hit;'; i=0
  for nm in $names; do echo "void $nm(void) { t_hit = $i; }"; i=$((i + 1)); done
  printf 'void *t_wide[] = {'; for nm in $names; do printf '(void *)%s, ' $nm; done; echo '0};'
  for nm in $names; do echo "extern void W_$nm(void);"; done
  printf 'void *t_adapt[] = {'; for nm in $names; do printf '(void *)W_%s, ' $nm; done; echo '0};'
  echo "int t_nwide = $i;"; } > $O/stubs.c
sed -n '/^static inline .*void \*mips_rs(u32 a) {/,/^\/\* always_inline/p' tools/mips2c.py | sed '$d' > $O/prelude.h   # mips_rs, mips_rs_w
grep -q mips_rs_w $O/prelude.h || { echo "test_resolve_w: mips_rs_w not found in the mips2c.py prelude"; exit 1; }
BUD=0; grep -q IC_FILLS $O/wide_ind.c && BUD=1
CC="cc -O2 -w -fno-pie -no-pie -Wl,-Ttext-segment=0x50000000"   # adapters lie above 0x40000000, as SH-4 code does
run() {   # $1 = generated file; prints the result line, returns the test's status
  $CC -I$O -DRMEMO_HDR="\"$HA\"" tests/asm_c/test_resolve_w.c $1 $O/stubs.c -o $O/t || { echo "test_resolve_w: compile failed"; return 2; }
  $O/t $BUD | tail -n 3 | tr '\n' ' '; echo; $O/t $BUD > /dev/null
}
rc=0
echo "test_resolve_w: $(echo $names | wc -w) wide rows, budget checks $([ $BUD = 1 ] && echo on || echo off)"
run $O/wide_ind.c || rc=1
if [ $BUD = 1 ]; then
  mut() {   # $1 = number, $2 = description, $3 = sed program (must change the file)
    sed "$3" $O/wide_ind.c > $O/m$1.c
    if cmp -s $O/wide_ind.c $O/m$1.c; then echo "test_resolve_w: mutant $1 ($2) did not apply"; rc=1; return; fi
    if run $O/m$1.c > $O/m$1.log 2>&1; then echo "test_resolve_w: mutant $1 ($2) passed: not detected"; rc=1
    elif grep -q 'compile failed' $O/m$1.log; then echo "test_resolve_w: mutant $1 ($2) did not compile"; rc=1
    else echo "test_resolve_w: mutant $1 ($2) FAILs as required: $(grep -m1 FAIL $O/m$1.log | cut -c1-90)"; fi
  }
  mut 1 "refill without the memo check" 's/if (addr \&\& p \&\& (addr >= 0x40000000u ? (uintptr_t)p == addr : dc_rmemo_get(addr) == p) \&\& dc_ic_budget(ic))/if (addr \&\& p \&\& dc_ic_budget(ic))/'
  mut 2 "W_ adapter cached in the site" '/never cached/{n;s/return (void \*)(t \& ~(uintptr_t)1u); }/dc_ic_store(ic, (void *)(t \& ~(uintptr_t)1u), addr); return (void *)(t \& ~(uintptr_t)1u); }/}'
  mut 3 "no fill budget" '/>= IC_FILLS) return 0;/d'
  mut 4 "inline dc_wmemo hit without the key test" "s/k1 == addr \&\& k2 == addr \&\& addr != 0, 1)) {   \/\* mips_resolve_w's memo hit/k1 != 0 \&\& addr != 0, 1)) {   \/* mips_resolve_w's memo hit/"
  cp $O/prelude.h $O/prelude.ok; sed -i 's/if (need \& 1)/if (!__builtin_constant_p(h1))/' $O/prelude.h
  cmp -s $O/prelude.h $O/prelude.ok && { echo "test_resolve_w: mutant 9 did not apply"; rc=1; }
  if run $O/wide_ind.c > $O/m9.log 2>&1; then echo "test_resolve_w: mutant 9 (constant half dropped at a hot site) passed: not detected"; rc=1
  else echo "test_resolve_w: mutant 9 (constant half dropped at a hot site) FAILs as required: $(grep -m1 FAIL $O/m9.log | cut -c1-90)"; fi
  mv $O/prelude.ok $O/prelude.h
  mut 7 "adapter word cached by the miss path" 's/if (k == sizeof w_tab \/ sizeof w_tab\[0\] \&\& /if (/'
  mut 8 "SH-4 word called without its halves" 's/if (__builtin_expect(SH4_CODE(addr), 1)) { dc_wide_hi\[1\] = h1;/if (__builtin_expect(SH4_CODE(addr), 1)) {/'
  mut 5 "inline dc_rmemo probe of another address" 's/(p = dc_rmemo_get(addr)) != 0/(p = dc_rmemo_get(addr ^ 0x40u)) != 0/'
  mut 6 "overlay answer cached (any answer mips_resolve gives now)" 's/if (addr \&\& p \&\& (addr >= 0x40000000u ? (uintptr_t)p == addr : dc_rmemo_get(addr) == p) \&\& dc_ic_budget(ic))/if (addr \&\& p \&\& (dc_rmemo_get(addr) == p || mips_resolve(addr) == p) \&\& dc_ic_budget(ic))/'
fi
rm -rf $O
exit $rc
