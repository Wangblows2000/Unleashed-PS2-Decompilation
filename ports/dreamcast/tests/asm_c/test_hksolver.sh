#!/bin/sh
# Host check of Havok's constraint solver (src/game/asm_c/hk_solver_005B3F70.cpp) against the original 0x005B3F70 (bin2asm + mips2c)
# with its VU0 micro program (tools/vu0_extract.py + tools/vu1c.py --vu0): random schemas of every type, all memory compared.
# Negative controls must FAIL (another result, not a crash or a time-out).   usage (from ports/dreamcast): sh tests/asm_c/test_hksolver.sh [CALLS]
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}; N=${1:-200000}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_hksolver: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TMPDIR:-build}/test_hksolver.XXXXXX); trap '[ -n "$KEEP" ] || rm -rf $T' EXIT
printf '%s\n' 'func_005B3F70 8 8 0 -' 'func_005B6DE8 7 0 0 - k' 'func_005B6E50 8 8 0 -' 'func_005B2000 5 0 0 -' 'func_005B2278 5 0 0 -' 'func_005B2748 5 0 0 -' > $T/masks.txt
CXX="g++ -I$T -Isrc/platform -ffp-contract=off -O1 -w -fno-pie -no-pie -fno-strict-aliasing -frounding-math -Wl,-Ttext-segment=0x58000000"
for a in 005B3F70 005B6DE8; do
  $PY tools/bin2asm.py $a > $T/a.cpp; MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $T/a.cpp $T/m_$a.cpp
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' -e "s/func_005B3F70/orig_005B3F70/g" -e '1i extern "C" unsigned char *h_frame(unsigned);' $T/m_$a.cpp
  $CXX -c -o $T/m_$a.o $T/m_$a.cpp
done
python3 tools/vu0_extract.py $T/vu0 > /dev/null 2>&1; python3 tools/vu1c.py --vu0 --files 1 --chunks $T/vu0/chunks.json --out $T/vu0/gen > /dev/null 2>&1
for f in 00 tab; do $CXX -x c -c -o $T/vu0_$f.o $T/vu0/gen/vu0_gen_$f.c; done
$CXX -c -o $T/h.o tests/asm_c/test_hksolver.cpp
S=src/game/asm_c/hk_solver_005B3F70.cpp
# its step block's address goes to the called functions: static, below 4 GB
build() { sed 's/^    step st;/    static step st;/' $1 > $T/n.cpp; $CXX $GCOV -c -o $T/n.o $T/n.cpp && $CXX $GCOV -o $2 $T/*.o -lm; }
build $S $T/x; $T/x ../../orig/SLUS_218.46 $N
neg() {   # neg NAME SED-EXPR
  sed "$2" $S > $T/mut.cpp; if cmp -s $S $T/mut.cpp; then echo "test_hksolver: control ($1) changes nothing"; exit 1; fi
  build $T/mut.cpp $T/mut; rc=0; timeout 600 $T/mut ../../orig/SLUS_218.46 $N > $T/mut.out 2>&1 || rc=$?
  if [ $rc = 0 ]; then echo "test_hksolver: negative control passed: the test cannot see a wrong $1"; exit 1; fi
  if [ $rc != 1 ]; then echo "test_hksolver: control ($1) ends with $rc: nothing shown"; exit 1; fi
  echo "test_hksolver: negative control ($1) FAILs as required"
}
[ -z "$NONEG" ] || exit 0
