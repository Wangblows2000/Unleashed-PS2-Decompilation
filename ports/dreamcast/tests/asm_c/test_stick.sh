#!/bin/sh
# Host check of the pad's sticks as numbers (src/game/asm_c/pad_stick_00503D20.cpp) against the original binary, for every position of the left stick:
# what is meant to stay is the same to the bit, the steering pair is the original's along the axes and points where the stick points elsewhere.
# usage (from ports/dreamcast): sh tests/asm_c/test_stick.sh
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}; E=../../orig/SLUS_218.46
if [ ! -e $E ] || [ ! -x $PY ]; then echo "test_stick: SKIP (no $E or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TMPDIR:-build}/test_stick.XXXXXX); trap 'rm -rf $T' EXIT
CXX="g++ -O1 -w -fno-pie -no-pie -ffp-contract=off -fno-strict-aliasing -frounding-math -Wl,-Ttext-segment=0x58000000"
for a in 00503D20 00503FA0 00504100; do
  $PY tools/bin2asm.py $a > $T/a.cpp; MIPS2C_TRACE=0 python3 tools/mips2c.py $T/a.cpp $T/m.cpp
  sed -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' -e '1i extern "C" unsigned char *h_frame(unsigned);' \
    -e 's/func_0050/ref_0050/g' $T/m.cpp > $T/r.cpp; $CXX -c -o $T/r_$a.o $T/r.cpp
done
$CXX -c -o $T/n.o src/game/asm_c/pad_stick_00503D20.cpp
$CXX -o $T/t tests/asm_c/test_stick.cpp $T/*.o; $T/t $E
