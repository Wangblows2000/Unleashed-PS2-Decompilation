#!/bin/sh
# Focused test of selective dc_mips_argsp publication (src/prof/patches/mips2c_trace_argsp.patch).
# usage (from ports/dreamcast): tools/memguard.sh 1000 sh tests/asm_c/run_argsp.sh
#   MASKS=<link-aware argmask_eff> (default build-sh4/am/argmask_eff_fsl.txt: tools/prof/eff_linkaware.py output)
#   MIPS2C=<patched mips2c.py>     (default build-sh4/tp/all/mips2c.py: tree + float_return + struct_spill + trace_argsp)
# Checks: (0) TRACE=0 removes exactly the dc_trace entry store; (1) the callee guard: translating func_00553B30 (reads arg 9 at incoming +0) with a mask row claiming column 4
# = 0 emits #error; (2) static: the selective caller publishes before `jal func_00553B30` and skips the store only
# before callees with column 4 = 0; (3) runtime (test_argsp.cpp): real translated caller + callee give the right args
# with selective publication, and a forced wrong omission is detected.
set -e
cd "$(dirname "$0")/../.."
O=${ASMC_OUT:-build-sh4/test_argsp}; mkdir -p $O
M=${MASKS:-build-sh4/am/argmask_eff_fsl.txt}; X=${MIPS2C:-build-sh4/tp/all/mips2c.py}
B=build/game/bin2asm/asm
xl() { MIPS2C_MASKS=$1 MIPS2C_ARGSP=$2 MIPS2C_FUNCS=build/game/funcaddrs.txt python3 tools/prof/run_patched.py $X tools/mips2c.py $3 $4; }
sed 's/^func_00553B30 8 0 1 -$/func_00553B30 8 0 0 -/' $M > $O/masks_bad.txt
grep -q '^func_00553B30 8 0 1 ' $M && grep -q '^func_00553B30 8 0 0 ' $O/masks_bad.txt
# (0) TRACE build variable: MIPS2C_TRACE=0 drops the per-function dc_trace store, default keeps it
MIPS2C_MASKS=$M MIPS2C_FUNCS=build/game/funcaddrs.txt python3 tools/prof/run_patched.py $X tools/mips2c.py $B/func_00553B30.cpp $O/tr1.cpp
MIPS2C_TRACE=0 MIPS2C_MASKS=$M MIPS2C_FUNCS=build/game/funcaddrs.txt python3 tools/prof/run_patched.py $X tools/mips2c.py $B/func_00553B30.cpp $O/tr0.cpp
t1=$(grep -c '^  dc_trace\[dc_trace_i++ & 31\] = 0x00553B30u;' $O/tr1.cpp || true); t0=$(grep -c 'dc_trace\[dc_trace_i++' $O/tr0.cpp || true)
echo "argsp: TRACE: default $t1 entry store, MIPS2C_TRACE=0 $t0 (diff: $(diff $O/tr1.cpp $O/tr0.cpp | grep -c '^[<>]') line)"
{ [ "$t1" = 1 ] && [ "$t0" = 0 ] && [ "$(diff $O/tr1.cpp $O/tr0.cpp | grep -c '^[<>]')" = 1 ]; } || { echo "argsp: TRACE: FAIL"; exit 1; }
# (1) callee guard
xl $O/masks_bad.txt sel $B/func_00553B30.cpp $O/guard_00553B30.cpp
if grep -q '^#error "mips2c: func_00553B30 reads incoming stack args (+0\.\.+32)' $O/guard_00553B30.cpp; then echo "argsp: guard: lying mask row -> #error (PASS)"; else echo "argsp: guard: FAIL"; exit 1; fi
# (2) translations
xl $M sel $B/func_008424B0.cpp $O/sel_008424B0.cpp; xl $M sel $B/func_00553B30.cpp $O/sel_00553B30.cpp
xl $M all $B/func_008424B0.cpp $O/all_008424B0.cpp; xl $M all $B/func_00553B30.cpp $O/all_00553B30.cpp
xl $O/masks_bad.txt sel $B/func_008424B0.cpp $O/bad_008424B0.cpp; xl $O/masks_bad.txt all $B/func_00553B30.cpp $O/bad_00553B30.cpp
pub() { grep -c "dc_mips_argsp = (u32)r_sp; [^;]*$2" $1 || true; }
s1=$(pub $O/sel_008424B0.cpp func_00553B30); s2=$(pub $O/sel_008424B0.cpp func_005A69D0); b1=$(pub $O/bad_008424B0.cpp func_00553B30)
echo "argsp: static: selective caller publishes before func_00553B30 (column 4 = 1): $s1, before func_005A69D0 (column 4 = 0): $s2; negative control before func_00553B30: $b1"
{ [ "$s1" = 1 ] && [ "$s2" = 0 ] && [ "$b1" = 0 ]; } || { echo "argsp: static: FAIL"; exit 1; }
CXX="g++ -O1 -w -fno-pie"
for v in sel all bad; do
  $CXX -Dfunc_008424B0=${v}_func_008424B0 -Dfunc_00553B30=${v}_func_00553B30 -c $O/${v}_008424B0.cpp -o $O/${v}_c.o
  $CXX -Dfunc_00553B30=${v}_func_00553B30 -c $O/${v}_00553B30.cpp -o $O/${v}_e.o
done
$CXX -c tests/asm_c/test_argsp.cpp -o $O/test.o
g++ -no-pie -Wl,-Ttext-segment=0x40000000 $O/test.o $O/sel_c.o $O/sel_e.o $O/all_c.o $O/all_e.o $O/bad_c.o $O/bad_e.o -lpthread -o $O/test_argsp
$O/test_argsp
