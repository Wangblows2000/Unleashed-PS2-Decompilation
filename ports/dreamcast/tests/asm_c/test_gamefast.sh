#!/bin/sh
# Host check of the native game-function replacements in src/platform/dc_gamefast.c against the original binary:
# each original (and its callees) = tools/bin2asm.py + tools/mips2c.py of SLUS_218.46 (needs ../../orig and the
# rabbitizer venv, as gamelink), run side by side with the native code on random, structured and exhaustive inputs
# (tests/asm_c/test_gamefast.cpp). Negative controls (comparator returning b's bit, tint off by one in a lane) must FAIL.
# usage (from ports/dreamcast): sh tests/asm_c/test_gamefast.sh
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_gamefast: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
T=$(mktemp -d); trap 'rm -rf $T' EXIT
for a in 001FF820 001FF930 001FF940 001FF9A0 001E8710 002003A0 0028A8B0; do
  $PY tools/bin2asm.py $a > $T/a_$a.cpp
  MIPS2C_TRACE=0 python3 tools/mips2c.py $T/a_$a.cpp $T/m_$a.cpp
  # MIPS stack frames from the harness' low-memory stack (the translated code keeps sp as a u32)
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' \
         -e '1i extern "C" unsigned char *h_frame(unsigned);' $T/m_$a.cpp
done
CXX="g++ -O1 -w -fno-pie -no-pie -fno-strict-aliasing"
$CXX -o $T/t tests/asm_c/test_gamefast.cpp $T/m_*.cpp -x c src/platform/dc_gamefast.c
$T/t
sed 's/return (a\[\([0-3]\)\] & (x\([0-3]\) & -x[0-3])) != 0;/return (b[\1] \& (x\2 \& -x\2)) != 0;/' src/platform/dc_gamefast.c > $T/mut.c
if $CXX -o $T/m tests/asm_c/test_gamefast.cpp $T/m_*.cpp -x c $T/mut.c && ! $T/m > $T/mut.out; then
  echo "test_gamefast: negative control (comparator reads b) FAILs as required"
else
  echo "test_gamefast: negative control passed: the test cannot see a wrong comparator"; exit 1
fi
sed 's/0x00010001u/0x00000001u/' src/platform/dc_gamefast.c > $T/mut2.c   # tint: the +1 dropped in one lane
if $CXX -o $T/m2 tests/asm_c/test_gamefast.cpp $T/m_*.cpp -x c $T/mut2.c && ! $T/m2 > $T/mut2.out; then
  echo "test_gamefast: negative control (tint lane rounding) FAILs as required"
else
  echo "test_gamefast: negative control passed: the test cannot see a wrong tint"; exit 1
fi
