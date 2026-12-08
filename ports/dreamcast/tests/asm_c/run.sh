#!/bin/sh
# Host differential test of src/game/asm_c replacements vs the mips2c translation of the original asm.
# usage: tests/asm_c/run.sh   (from ports/dreamcast; needs build/game/argmask.txt + funcaddrs.txt from a gamelink run)
set -e
cd "$(dirname "$0")/../.."
O=${ASMC_OUT:-build/test_asm_c}; mkdir -p $O
export MIPS2C_MASKS=build/game/argmask.txt MIPS2C_FUNCS=build/game/funcaddrs.txt
FUNCS="func_0014B7D0 func_0014B130 func_0014AE90 func_00117E60 sq_call func_00155A60"
ren() { for f in $FUNCS; do printf -- "-D%s=%s_%s " $f $1 $f; done; }
CXX="g++ -O1 -w -fno-pie"
objs=""
for a in asm_func_0014B7D0 asm_m08_func_0014B130 asm_func_0014AE90 asm_func_00117E60 sq_call_0011AD00 asm_s12r_func_00155A60; do
  python3 tools/mips2c.py ../../src/asm/$a.cpp $O/ref_$a.cpp
  $CXX $(ren ref) -c $O/ref_$a.cpp -o $O/ref_$a.o; objs="$objs $O/ref_$a.o"
done
for f in $(ls ${ASMC_SRC:-src/game/asm_c}/*.cpp | grep -v /softfp_); do   # softfp_*: tests/asm_c/run_softfp.sh
  b=$(basename $f .cpp)
  $CXX $(ren new) -Isrc/game/include -I../../include -c $f -o $O/new_$b.o; objs="$objs $O/new_$b.o"
done
$CXX -c tests/asm_c/test_sq_asm_c.cpp -o $O/test.o
g++ -no-pie -Wl,-Ttext-segment=0x40000000 -Wl,--defsym=D_00872DC0=0x00872DC0 $O/test.o $objs -lpthread -o $O/test_sq_asm_c
$O/test_sq_asm_c
