#!/bin/sh
# Host check of Havok's box manifold (src/game/asm_c/hk_boxman_00605750) against the original (bin2asm + mips2c), both with the same
# translated helpers.   usage (from ports/dreamcast): sh tests/asm_c/test_hkboxman.sh [STEPS]
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}; N=${1:-1000000}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_hkboxman: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TMPDIR:-build}/test_hkboxman.XXXXXX); trap 'rm -rf $T' EXIT
CXX="g++ -I$T -DRMEMO_LOCK()= -DRMEMO_UNLOCK()= -ffp-contract=off -O1 -w -fno-pie -no-pie -fno-strict-aliasing -frounding-math -Wl,-Ttext-segment=0x58000000"
printf 'func_%s 0 0 -\n' '00605750 2' '00603330 2' '0054F7E0 3' '0054F8E0 1' '0054F760 3' '0054B770 2' '00564A20 2' '00564940 4' '00604E30 3' '00603F50 4' '00602EB0 4' '001F17E0 2' '001F1830 2' > $T/masks.txt
for a in $(sed 's/func_\([0-9A-F]*\).*/\1/' $T/masks.txt); do
  $PY tools/bin2asm.py $a > $T/a.cpp; MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $T/a.cpp $T/m_$a.cpp
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' -e 's/func_00605750/orig_00605750/g' -e '1i extern "C" unsigned char *h_frame(unsigned);' $T/m_$a.cpp
  $CXX -c -o $T/m_$a.o $T/m_$a.cpp
done
$CXX -o $T/x tests/asm_c/test_hkboxman.cpp $T/m_*.o src/game/asm_c/hk_boxman_00605750.cpp -lm
timeout 60 $T/x ../../orig/SLUS_218.46 $N
