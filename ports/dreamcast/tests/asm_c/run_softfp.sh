#!/bin/sh
# Host differential test of src/game/asm_c/softfp_*.cpp (soft-float replacements) against the mips2c translation of the
# original PS2 libgcc fp-bit code (bin2asm disassembly of SLUS_218.46), all called through the prototypes and call
# sites the translator generates.
# usage (from ports/dreamcast):  tools/memguard.sh 1500 sh tests/asm_c/run_softfp.sh
#   MASKS=<argmask file>  default build/game/argmask_eff.txt, else build-sh4/am/argmask_f.txt (tools/argmask.py of the
#                         current tree + src/prof/patches/float_return.patch)
#   MIPS2C=<mips2c.py>    default: the patched copy build-sh4/tp/mips2c.py when present, else tools/mips2c.py
#   SOFTFP_N=<pairs>      random operand pairs (default 2000000)
#   SOFTFP_RM=rn          run under round to nearest instead of round toward zero (the game's FPSCR.RM, src/main.c, which the
#                         replacements rely on: rn must FAIL)
# Builds:
#   ref_   the original library translated (generated prototypes: wide (lo, hi) argument slots, u64 / f32 returns)
#   new_   src/game/asm_c/softfp_*.cpp, each compiled against the GENERATED declaration of its address (sig_new.h):
#          a replacement whose prototype differs from what mips2c emits fails to compile
#   real callers translated from the binary (00539510 u32->double, 005395E0 compare with 16.6, 006D9010
#          floatsidf/muldf3/fixdfsi, 003CFDD0 extendsfdf2/fabs/truncdfsf2), linked once against ref_ and once against
#          new_; plus 003CFDD0 and 00689188 translated by tools/mips2c.py WITHOUT the float-return patch (tree_)
set -e
cd "$(dirname "$0")/../.."
O=${ASMC_OUT:-build-sh4/test_softfp}; mkdir -p $O/gen
M=${MASKS:-build/game/argmask_eff.txt}; [ -f "$M" ] || M=build-sh4/am/argmask_f.txt
X=${MIPS2C:-build-sh4/tp/mips2c.py}; [ -f "$X" ] || X=tools/mips2c.py
B=build/game/bin2asm/asm
REPL="00688A58 00688AB0 00688B18 00688D68 00688FB8 00689008 006863B0 006890B8 00688688 00689188"
LIB="$REPL 006887A0 006886C8 00688830 00688B70 00688DC0 00688EB8 00688600 00689158 00688658 00688548 0067A730"
CALLERS="00539510 005395E0 006D9010 003CFDD0"
echo "softfp: masks $M, translator $X"
xl() {   # xl SRC DST [translator]
  if [ "${3:-$X}" = tools/mips2c.py ]; then MIPS2C_MASKS=$M MIPS2C_FUNCS=build/game/funcaddrs.txt python3 tools/mips2c.py "$1" "$2"
  else MIPS2C_MASKS=$M MIPS2C_FUNCS=build/game/funcaddrs.txt python3 tools/prof/run_patched.py "${3:-$X}" tools/mips2c.py "$1" "$2"; fi
}
src() { if [ -f $B/func_$1.cpp ]; then echo $B/func_$1.cpp; else ~/src/venv/bin/python tools/bin2asm.py $1 > $O/gen/func_$1.cpp; echo $O/gen/func_$1.cpp; fi; }
ren() { p=$1; shift; for f in "$@"; do printf -- "-Dfunc_%s=%s_func_%s " $f $p $f; done; }
minus() { for a in $1; do case " $2 " in *" $a "*) ;; *) printf "%s " $a;; esac; done; }
CXX="g++ -O1 -w -fno-pie -ffp-contract=off -frounding-math"   # -frounding-math: the rounding mode is set at run time
for a in $LIB $CALLERS; do xl $(src $a) $O/ref_$a.cpp; done
# generated declarations of the replaced addresses and the callers (ref_ and new_ names), spelled with the SH-4
# types (u64 = unsigned long long) so they compare equal to the replacements' common.h types
: > $O/sig_new.h; : > $O/sig_ref.h
for a in $REPL; do
  d=$(grep -h "^extern \"C\" [a-z0-9]* func_$a(.*{" $O/ref_$a.cpp | sed 's/ *{.*$/;/; s/\bu64\b/unsigned long long/g; s/\bu32\b/unsigned int/g; s/\bf32\b/float/g')
  echo "$d" | sed "s/func_$a(/new_func_$a(/" >> $O/sig_new.h; echo "$d" | sed "s/func_$a(/ref_func_$a(/" >> $O/sig_ref.h
done
for a in $CALLERS; do
  d=$(grep -h "^extern \"C\" [a-z0-9]* func_$a(.*{" $O/ref_$a.cpp | sed 's/ *{.*$/;/; s/\bu64\b/unsigned long long/g; s/\bu32\b/unsigned int/g; s/\bf32\b/float/g')
  echo "$d" | sed "s/func_$a(/new_func_$a(/" >> $O/sig_new.h; echo "$d" | sed "s/func_$a(/ref_func_$a(/" >> $O/sig_ref.h
done
objs=""
for a in $LIB; do $CXX $(ren ref $LIB $CALLERS) -c $O/ref_$a.cpp -o $O/ref_$a.o; objs="$objs $O/ref_$a.o"; done
for a in $CALLERS; do
  $CXX $(ren ref $LIB $CALLERS) -c $O/ref_$a.cpp -o $O/refc_$a.o
  $CXX $(ren new $CALLERS $REPL) $(ren ref $(minus "$LIB" "$REPL")) -c $O/ref_$a.cpp -o $O/newc_$a.o
  objs="$objs $O/refc_$a.o $O/newc_$a.o"
done
for f in src/game/asm_c/softfp_*.cpp; do
  b=$(basename $f .cpp)
  $CXX -include $O/sig_new.h $(ren new $REPL) $(ren ref $(minus "$LIB" "$REPL")) -Isrc/game/include -I../../include -c $f -o $O/new_$b.o
  objs="$objs $O/new_$b.o"
done
# the translator of the tree without the float-return patch (what the current build does for f0 returns)
for a in 003CFDD0 00689188 00688658 00688548; do
  xl $(src $a) $O/tree_$a.cpp tools/mips2c.py
  $CXX $(ren tree 003CFDD0 00689188 00688658 00688548) $(ren ref $(minus "$LIB" "00689188 00688658 00688548")) -c $O/tree_$a.cpp -o $O/tree_$a.o
  objs="$objs $O/tree_$a.o"
done
for a in 003CFDD0 00689188; do grep -h "^extern \"C\" [a-z0-9]* func_$a(.*{" $O/tree_$a.cpp | sed "s/ *{.*$/;/; s/func_$a(/tree_func_$a(/; s/\bu64\b/unsigned long long/g; s/\bu32\b/unsigned int/g; s/\bf32\b/float/g"; done > $O/sig_tree.h
$CXX -include $O/sig_ref.h -include $O/sig_new.h -include $O/sig_tree.h -c tests/asm_c/test_softfp.cpp -o $O/test.o
g++ -no-pie -Wl,-Ttext-segment=0x40000000 $O/test.o $objs -lpthread -o $O/test_softfp
$O/test_softfp ${SOFTFP_N:-2000000} ${PSDATA:-build/psdata.bin}
