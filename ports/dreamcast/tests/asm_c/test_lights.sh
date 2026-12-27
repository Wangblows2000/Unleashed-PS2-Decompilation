#!/bin/sh
# Host check of the light natives lights_005202F0 and lights_off_0051F240 (src/game/asm_c) against the originals (bin2asm + mips2c), both with
# the same translated helpers.   usage (from ports/dreamcast): sh tests/asm_c/test_lights.sh [CALLS]
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}; N=${1:-20000}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_lights: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TMPDIR:-build}/test_lights.XXXXXX); trap 'rm -rf $T' EXIT
CXX="g++ -I$T -DRMEMO_LOCK()= -DRMEMO_UNLOCK()= -ffp-contract=off -O1 -w -fno-pie -no-pie -fno-strict-aliasing -frounding-math -Wl,-Ttext-segment=0x58000000"
printf 'func_%s -\n' '005202F0 0 0 0' '0051F240 0 0 0' '0051F5D0 1 1 0' '0051F420 1 3 0' '0051F590 1 3 0' '0051F480 1 3 0' '0051F3F0 2 0 0' '00536370 0 4 0' '00536300 1 4 0' '00536330 1 3 0' \
  '00536840 2 0 0' '00536940 0 0 0' '00517F30 2 0 0' '00516E20 0 1 0' '005180C0 3 0 0' '00520E40 4 0 0' '00520F30 4 0 0' '00521020 4 0 0' '005189D0 3 0 0' > $T/masks.txt
for a in $(sed 's/func_\([0-9A-F]*\).*/\1/' $T/masks.txt | grep -v '00536[89]40'); do
  $PY tools/bin2asm.py $a > $T/a.cpp; MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $T/a.cpp $T/m_$a.cpp
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' -e 's/func_005202F0/orig_005202F0/g;s/func_0051F240/orig_0051F240/g' -e '1i extern "C" unsigned char *h_frame(unsigned);' $T/m_$a.cpp
  $CXX -c -o $T/m_$a.o $T/m_$a.cpp
done
$CXX -o $T/x tests/asm_c/test_lights.cpp $T/m_*.o src/game/asm_c/lights_005202F0.cpp src/game/asm_c/lights_off_0051F240.cpp -lm
timeout 60 $T/x ../../orig/SLUS_218.46 $N
