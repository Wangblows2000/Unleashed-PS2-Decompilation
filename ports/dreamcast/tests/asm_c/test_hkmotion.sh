#!/bin/sh
# Host check of the step of rigid motions, src/game/asm_c/hk_motion_005D46C0.cpp and hk_motion_005D66B0.cpp, against the originals with their
# leaves (bin2asm + mips2c).   usage (from ports/dreamcast): sh tests/asm_c/test_hkmotion.sh [BATCHES]
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}; N=${1:-200000}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_hkmotion: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TMPDIR:-build}/test_hkmotion.XXXXXX); trap 'rm -rf $T' EXIT
CXX="g++ -I$T -DRMEMO_LOCK()= -DRMEMO_UNLOCK()= -ffp-contract=off -O1 -w -fno-pie -no-pie -fno-strict-aliasing -frounding-math -Wl,-Ttext-segment=0x58000000"
printf '%s\n' 'func_0054F760 3 0 0 -' 'func_0054F7E0 3 0 0 -' 'func_0054CCD0 2 0 0 -' 'func_0054F8E0 1 0 0 -' > $T/masks.txt
for a in 005D46C0 005D66B0 0054F760 0054F7E0 0054CCD0 0054F8E0; do
  $PY tools/bin2asm.py $a > $T/a.cpp; MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $T/a.cpp $T/m_$a.cpp
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' -e "s/func_\(005D46C0\|005D66B0\)/orig_\1/g" -e '1i extern "C" unsigned char *h_frame(unsigned);' $T/m_$a.cpp
  $CXX -c -o $T/m_$a.o $T/m_$a.cpp
done
$CXX -o $T/x tests/asm_c/test_hkmotion.cpp $T/m_*.o src/game/asm_c/hk_motion_005D46C0.cpp src/game/asm_c/hk_motion_005D66B0.cpp -lm
timeout 60 $T/x $N
