#!/bin/sh
# SH-4 benchmark of the soft-float replacements against the translated original, every routine and the real callers
# 00539510 / 005395E0 / 006D9010 / 003CFDD0 called through the prototypes mips2c generates (tests/asm_c/bench_softfp.cpp).
# usage (from ports/dreamcast): tools/memguard.sh 1500 sh tests/asm_c/sh4_bench_softfp.sh
#   VARIANT=base (default: MIPS2C_TRACE=1 MIPS2C_ARGSP=all, the tree's output) | fast (TRACE=0, ARGSP=sel)
#   MASKS (default build-sh4/am/argmask_eff_fsl.txt: link-aware, float-return + struct-spill rows)
#   MIPS2C (default build-sh4/tp/all/mips2c.py: tree + float_return + argmask_struct_spill + mips2c_trace_argsp)
# One emulator run (flycast, emulator timings).
set -e
cd "$(dirname "$0")/../.."
. ./env.sh >/dev/null 2>&1
V=${VARIANT:-base}; S=build-sh4/sh4bench_$V; mkdir -p $S/gen
M=${MASKS:-build-sh4/am/argmask_eff_fsl.txt}; X=${MIPS2C:-build-sh4/tp/all/mips2c.py}
case $V in base) TR=1; AS=all;; fast) TR=0; AS=sel;; *) echo "VARIANT=base|fast"; exit 1;; esac
B=build/game/bin2asm/asm
REPL="00688A58 00688AB0 00688B18 00688D68 00688FB8 00689008 006863B0 006890B8 00688688 00689188"
LIB="$REPL 006887A0 006886C8 00688830 00688B70 00688DC0 00688EB8 00688600 00689158 00688658 00688548 0067A730"
CALLERS="00539510 005395E0 006D9010 003CFDD0"
src() { if [ -f $B/func_$1.cpp ]; then echo $B/func_$1.cpp; else ~/src/venv/bin/python tools/bin2asm.py $1 > $S/gen/func_$1.cpp; echo $S/gen/func_$1.cpp; fi; }
ren() { p=$1; shift; for f in "$@"; do printf -- "-Dfunc_%s=%s_func_%s " $f $p $f; done; }
minus() { for a in $1; do case " $2 " in *" $a "*) ;; *) printf "%s " $a;; esac; done; }
for a in $LIB $CALLERS; do
  MIPS2C_TRACE=$TR MIPS2C_ARGSP=$AS MIPS2C_MASKS=$M MIPS2C_FUNCS=build/game/funcaddrs.txt python3 tools/prof/run_patched.py $X tools/mips2c.py $(src $a) $S/ref_$a.cpp
done
# func_006D9010 loads a double constant from PS2 data 0x00837BD0 (lui 0x83 + 0x7BD0): point the load at a copy
sed -i 's|^  r_at = (u64)(s64)(s32)(131u << 16);$|  r_at = (u64)(u32)((u32)(uintptr_t)\&k837bd0 - 31696u);|' $S/ref_006D9010.cpp
grep -q 'k837bd0' $S/ref_006D9010.cpp && sed -i '1i extern "C" unsigned long long k837bd0;' $S/ref_006D9010.cpp
K=0x$(od -An -tx8 -j $((0x237BD0)) -N8 ${PSDATA:-build/disc_dev/PSDATA.BIN} | tr -d ' ')
: > $S/sig_new.h; : > $S/sig_ref.h
for a in $REPL $CALLERS; do
  d=$(grep -h "^extern \"C\" [a-z0-9]* func_$a(.*{" $S/ref_$a.cpp | sed 's/ *{.*$/;/; s/\bu64\b/unsigned long long/g; s/\bu32\b/unsigned int/g; s/\bf32\b/float/g')
  echo "$d" | sed "s/func_$a(/new_func_$a(/" >> $S/sig_new.h; echo "$d" | sed "s/func_$a(/ref_func_$a(/" >> $S/sig_ref.h
done
# the game's flags for translated / asm_c units (tools/gamelink.py), without the MW aggregate-ABI plugin
GF="-Os -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -w"
objs=""
for a in $LIB; do kos-c++ $GF $(ren ref $LIB $CALLERS) -c $S/ref_$a.cpp -o $S/ref_$a.o; objs="$objs $S/ref_$a.o"; done
for a in $CALLERS; do
  kos-c++ $GF $(ren ref $LIB $CALLERS) -c $S/ref_$a.cpp -o $S/refc_$a.o
  kos-c++ $GF $(ren new $CALLERS $REPL) $(ren ref $(minus "$LIB" "$REPL")) -c $S/ref_$a.cpp -o $S/newc_$a.o
  objs="$objs $S/refc_$a.o $S/newc_$a.o"
done
for f in src/game/asm_c/softfp/softfp_*.cpp; do
  b=$(basename $f .cpp)
  kos-c++ $GF -include $S/sig_new.h $(ren new $REPL) $(ren ref $(minus "$LIB" "$REPL")) -Isrc/game/include -I../../include -c $f -o $S/new_$b.o
  objs="$objs $S/new_$b.o"
done
kos-c++ -O2 -fno-exceptions -fno-rtti -DK837=${K}ull -include $S/sig_ref.h -include $S/sig_new.h -c tests/asm_c/bench_softfp.cpp -o $S/bench.o
kos-c++ -o $S/bench_softfp.elf $S/bench.o $objs
echo "sh4 bench softfp: VARIANT=$V (MIPS2C_TRACE=$TR MIPS2C_ARGSP=$AS), masks $M, .text of the translated library + callers: $(sh-elf-size $S/ref_*.o $S/refc_*.o | awk 'NR>1{t+=$1} END{print t}') B"
OUT=$S/run WALL=150 TMO=180 tools/run_flycast.sh $S/bench_softfp.elf 4000 "UNLEASHED-DC: exit" >/dev/null 2>&1 || true
grep -a "BENCH" $S/run/serial.txt
