#!/bin/sh
# Host check of four Havok natives (src/game/asm_c/hk_boxaabb_00594AF0, hk_boxsat_00603330, hk_boxbox_005F4700, hk_island_006372C0) against the originals
# (bin2asm + mips2c).   usage (from ports/dreamcast): sh tests/asm_c/test_hkbox.sh [CALLS]
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}; N=${1:-400000}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_hkbox: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TMPDIR:-build}/test_hkbox.XXXXXX); trap 'rm -rf $T' EXIT
CXX="g++ -I$T -DRMEMO_LOCK()= -DRMEMO_UNLOCK()= -ffp-contract=off -O1 -w -fno-pie -no-pie -fno-strict-aliasing -frounding-math -Wl,-Ttext-segment=0x58000000"
printf '%s\n' 'func_00605750 2 0 0 -' 'func_0054B770 2 0 0 -' 'func_005FFB40 3 0 0 -' 'func_00637810 3 0 0 -' > $T/masks.txt
for a in 00603330 0054B770 00594AF0 005F4700 006372C0; do
  $PY tools/bin2asm.py $a > $T/a.cpp; MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $T/a.cpp $T/m_$a.cpp
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' -e "s/func_\(0054B770\|$a\)/orig_\1/g" -e '1i extern "C" unsigned char *h_frame(unsigned);' $T/m_$a.cpp
  $CXX -c -o $T/m_$a.o $T/m_$a.cpp
done
$CXX -o $T/x tests/asm_c/test_hkbox.cpp $T/m_*.o src/game/asm_c/hk_boxaabb_00594AF0.cpp src/game/asm_c/hk_boxsat_00603330.cpp src/game/asm_c/hk_boxbox_005F4700.cpp src/game/asm_c/hk_island_006372C0.cpp -lm
timeout 60 $T/x $N
