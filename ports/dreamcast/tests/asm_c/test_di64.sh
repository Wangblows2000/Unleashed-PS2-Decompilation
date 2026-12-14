#!/bin/sh
# Host test of the translated libgcc2 DImode helpers (tools/argmask.py DI64: wide operands and 64-bit v0): __muldi3,
# __divdi3, __moddi3, __udivdi3, __umoddi3 and their udivmoddi4 cores, __fixunsdfdi, __fixdfdi, __floatdidf,
# __floatdisf, translated with the given argument masks (gamelink's mips2c environment) and run in the m2cdiff harness
# on fixed vectors (M2CDIFF_VEC, tests/asm_c/test_di64.py): edge and random u64 operands against Python arithmetic.
# usage (ports/dreamcast): sh tests/asm_c/test_di64.sh [MASKS]   (default build/game/argmask_eff.txt)
#   negative control: the masks of b112 (no DI64 rows) must FAIL
cd "$(dirname "$0")/../.."
MASKS=${1:-build/game/argmask_eff.txt}; MASKS=$(cd "$(dirname $MASKS)" && pwd)/$(basename $MASKS)
O=${TMPDIR:-/tmp}/di64_test.$$; mkdir -p $O
for a in 00659DE0 00686360 006863B0 00686448 00686510 00686618 00686798 006868C0 00686F88 006870B8 00687780 00687798 00687E60 00687E80; do echo func_$a.cpp; done > $O/list.txt
G=$(pwd)/build/game
ENV="MIPS2C_TRACE=0,MIPS2C_ARGSP=sel,MIPS2C_MAYDEF=$G/maydef.txt,MIPS2C_NOSP=$G/nosp.txt,MIPS2C_DEVIRT=$G/devirt.txt,MIPS2C_INLINE=$G/inline.txt,MIPS2C_HOTIND=$(pwd)/src/game/hot_indirect.txt"
CSZ_LIST=$O/list.txt python3 tools/prof/csz_m2c.py tools/mips2c.py $MASKS $O "t=$ENV" > $O/m2c.log 2>&1 || { cat $O/m2c.log; exit 1; }
python3 tests/asm_c/test_di64.py gen $O/vec.txt
M2CDIFF_ALL=1 M2CDIFF_OUT=$O/h M2CDIFF_VEC=$O/vec.txt sh tests/asm_c/run_m2cdiff.sh $O/t $O/t > $O/out.txt 2>&1
python3 tests/asm_c/test_di64.py check $O/vec.txt $O/out.txt; rc=$?
[ $rc = 0 ] || grep -v '^VEC ' $O/out.txt | tail -5
rm -rf $O
exit $rc
