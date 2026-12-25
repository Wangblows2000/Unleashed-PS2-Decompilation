#!/bin/sh
# Host check of the walks through Havok's bounding trees (src/game/asm_c/mopp_box_00630FE0.cpp, mopp_ray_0062F5E0.cpp) against the originals
# (bin2asm + mips2c) on random trees, boxes and rays.   usage (from ports/dreamcast): sh tests/asm_c/test_mopp.sh [BOXES]
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}; N=${1:-200000}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_mopp: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TMPDIR:-build}/test_mopp.XXXXXX); trap 'rm -rf $T' EXIT
CXX="g++ -DRMEMO_LOCK()= -DRMEMO_UNLOCK()= -ffp-contract=off -O1 -w -fno-pie -no-pie -fno-strict-aliasing -frounding-math -Wl,-Ttext-segment=0x58000000"
for a in 00630FE0 0062F5E0; do
  $PY tools/bin2asm.py $a > $T/a.cpp; MIPS2C_TRACE=0 python3 tools/mips2c.py $T/a.cpp $T/m_$a.cpp
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' -e "s/func_$a/orig_$a/g" -e '1i extern "C" unsigned char *h_frame(unsigned);' $T/m_$a.cpp
  $CXX -c -o $T/m_$a.o $T/m_$a.cpp
done
$CXX -o $T/x tests/asm_c/test_mopp.cpp $T/m_*.o src/game/asm_c/mopp_box_00630FE0.cpp src/game/asm_c/mopp_ray_0062F5E0.cpp -lm
timeout 60 $T/x $N
