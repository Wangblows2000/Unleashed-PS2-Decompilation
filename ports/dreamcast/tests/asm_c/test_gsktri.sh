#!/bin/sh
# Host check of the Havok natives gsk_tri_0061E8A0, gsk_out_00620900 and ray_turned_0059FF00 (src/game/asm_c) against the originals
# (bin2asm + mips2c; what they call is recorded).   usage (from ports/dreamcast): sh tests/asm_c/test_gsktri.sh [CALLS]
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}; N=${1:-400000}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_gsktri: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TMPDIR:-build}/test_gsktri.XXXXXX); trap 'rm -rf $T' EXIT
CXX="g++ -I$T -DRMEMO_LOCK()= -DRMEMO_UNLOCK()= -ffp-contract=off -O1 -w -fno-pie -no-pie -fno-strict-aliasing -frounding-math -Wl,-Ttext-segment=0x58000000"
printf '%s\n' 'func_0061E8A0 7 0 0 -' 'func_0061E250 4 0 0 -' 'func_00634760 5 0 0 -' 'func_00620900 3 0 0 -' 'func_0059FF00 4 0 0 -' > $T/masks.txt
for a in 0061E8A0 00620900 0059FF00; do
  $PY tools/bin2asm.py $a > $T/a.cpp; MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $T/a.cpp $T/m_$a.cpp
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' -e '1i extern "C" unsigned char *h_frame(unsigned);' $T/m_$a.cpp
  sed -i -e 's/func_\(0061E8A0\|00620900\|0059FF00\)/orig_\1/g' $T/m_$a.cpp; $CXX -c -o $T/m_$a.o $T/m_$a.cpp
done
$CXX -o $T/x tests/asm_c/test_gsktri.cpp $T/m_*.o -Isrc src/game/asm_c/gsk_tri_0061E8A0.cpp src/game/asm_c/gsk_out_00620900.cpp src/game/asm_c/ray_turned_0059FF00.cpp -lm
timeout 60 $T/x $N
