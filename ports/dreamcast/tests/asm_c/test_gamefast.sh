#!/bin/sh
# Host check of the native game-function replacements in src/platform/dc_gamefast.c against the original binary:
# each original (and its callees) = tools/bin2asm.py + tools/mips2c.py of SLUS_218.46 (needs ../../orig and the
# rabbitizer venv, as gamelink), or mips2c of the decomp asm fallback, run side by side with the native code on random,
# structured and exhaustive inputs (tests/asm_c/test_gamefast.cpp, test_gamefast_task.cpp). Negative controls
# (comparator returning b's bit, tint off by one in a lane, task walk destroying 0x20-protected tasks) must FAIL.
# usage (from ports/dreamcast): sh tests/asm_c/test_gamefast.sh
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_gamefast: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
T=$(mktemp -d); trap 'rm -rf $T' EXIT
for a in 001FF820 001FF930 001FF940 001FF9A0 001E8710 002003A0 0028A8B0 001EF830 001FF1D0 001FF6F0 001FF5E0 001FF6B0; do
  $PY tools/bin2asm.py $a > $T/a_$a.cpp
done
cp ../../src/asm/asm_func_000E48A0.cpp $T/a_000E48A0.cpp
for f in $T/a_*.cpp; do
  o=$T/m_${f##*/a_}
  MIPS2C_TRACE=0 python3 tools/mips2c.py $f $o
  # MIPS stack frames from the harness' low-memory stack (the translated code keeps sp as a u32)
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' \
         -e '1i extern "C" unsigned char *h_frame(unsigned);' $o
done
# binary above the PS2 window (test_gamefast_task.cpp maps 0x00800000-0x01100000 at its own address)
CXX="g++ -O1 -w -fno-pie -no-pie -fno-strict-aliasing -Wl,-Ttext-segment=0x58000000"
H="tests/asm_c/test_gamefast.cpp tests/asm_c/test_gamefast_task.cpp $T/m_*.cpp -x c"
$CXX -o $T/t $H src/platform/dc_gamefast.c
$T/t
neg() {   # neg NAME SED-EXPR: the mutant must fail
  sed "$2" src/platform/dc_gamefast.c > $T/mut.c
  if $CXX -o $T/m $H $T/mut.c && ! $T/m > $T/mut.out; then echo "test_gamefast: negative control ($1) FAILs as required"
  else echo "test_gamefast: negative control passed: the test cannot see a wrong $1"; exit 1; fi
}
neg "comparator reads b" 's/return (a\[\([0-3]\)\] & (x\([0-3]\) & -x[0-3])) != 0;/return (b[\1] \& (x\2 \& -x\2)) != 0;/'
neg "tint lane rounding" 's/0x00010001u/0x00000001u/'
neg "task walk ignores 0x20" 's/if (!(fl \& 0x20) \&\& s1) {/if (s1) {/'
neg "pair filter one-way" 's/if (__wrap_func_001FF1D0(a, b)) return 1;/return __wrap_func_001FF1D0(a, b);/'
