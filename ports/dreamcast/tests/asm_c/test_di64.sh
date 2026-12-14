#!/bin/sh
# Host test of the translated libgcc2 DImode helpers (tools/argmask.py DI64: wide operands and 64-bit v0): __muldi3,
# __divdi3, __moddi3, __udivdi3, __umoddi3 and their udivmoddi4 cores, __fixunsdfdi, __fixdfdi, __floatdidf,
# __floatdisf, translated with the given argument masks (gamelink's mips2c environment) and run in the m2cdiff harness
# on fixed vectors (M2CDIFF_VEC, tests/asm_c/test_di64.py): edge and random u64 operands against Python arithmetic.
# Also the wider argument evidence (docs/ABI_AUDIT.md sections 39-40): the sce printf double helper 0x659DE0, the
# sce timer 0x663FE0 (64-bit cycles), and the forwarders 0x664190 / 0x663EB8 / 0x311A10 / 0x6B81C8 (the 64-bit argument
# must reach the callee as its (lo, hi) pair).
# usage (ports/dreamcast): sh tests/asm_c/test_di64.sh [MASKS]   (default build/game/argmask_eff.txt)
#   negative controls: the masks of b112 (no DI64 rows), b127 (0x659DE0) and b130 (forwarders, 0x663FE0) must FAIL
cd "$(dirname "$0")/../.."
MASKS=${1:-build/game/argmask_eff.txt}; MASKS=$(cd "$(dirname $MASKS)" && pwd)/$(basename $MASKS)
O=${TMPDIR:-/tmp}/di64_test.$$; mkdir -p $O
for a in 00663FE0 00664190 00663EB8 006B81C8 00659DE0 00686360 006863B0 00686448 00686510 00686618 00686798 006868C0 00686F88 006870B8 00687780 00687798 00687E60 00687E80; do echo func_$a.cpp; done > $O/list.txt
echo asm_s12s_func_00311A10.cpp >> $O/list.txt   # src/asm unit
G=$(pwd)/build/game
ENV="MIPS2C_TRACE=0,MIPS2C_ARGSP=sel,MIPS2C_MAYDEF=$G/maydef.txt,MIPS2C_NOSP=$G/nosp.txt,MIPS2C_DEVIRT=$G/devirt.txt,MIPS2C_INLINE=$G/inline.txt,MIPS2C_HOTIND=$(pwd)/src/game/hot_indirect.txt"
CSZ_LIST=$O/list.txt python3 tools/prof/csz_m2c.py tools/mips2c.py $MASKS $O "t=$ENV" > $O/m2c.log 2>&1 || { cat $O/m2c.log; exit 1; }
python3 tests/asm_c/test_di64.py gen $O/vec.txt || exit 1
M2CDIFF_POKE=78FE08=1,8AC9C0=20003000 M2CDIFF_ALL=1 M2CDIFF_OUT=$O/h M2CDIFF_VEC=$O/vec.txt sh tests/asm_c/run_m2cdiff.sh $O/t $O/t > $O/out.txt 2>&1
python3 tests/asm_c/test_di64.py check $O/vec.txt $O/out.txt; rc=$?
[ $rc = 0 ] || grep -v '^VEC ' $O/out.txt | tail -5
rm -rf $O
exit $rc
