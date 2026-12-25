#!/bin/sh
# Host check of Havok's penetration depth (src/game/asm_c/hk_depth_0061BD00.cpp) against the original 0x0061BD00 and its callees (bin2asm +
# mips2c) on random pairs of convex shapes.   usage (from ports/dreamcast): sh tests/asm_c/test_hkdepth.sh [CALLS]
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}; N=${1:-20000}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_hkdepth: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TMPDIR:-build}/test_hkdepth.XXXXXX); trap 'rm -rf $T' EXIT
CXX="g++ -I$T -DRMEMO_LOCK()= -DRMEMO_UNLOCK()= -ffp-contract=off -O1 -w -fno-pie -no-pie -fno-strict-aliasing -frounding-math -Wl,-Ttext-segment=0x58000000"
O=; F="0061BD00 0061A8C0 0061AB00 0061AE40 0061BCC0 0061D200 0061D400 0061D8C0 0061DA40 0061DB60 0054F7E0 006344D0"
for a in $F; do echo "func_$a 8 8 0 -"; done > $T/masks.txt;
for a in $F; do
  $PY tools/bin2asm.py $a > $T/a.cpp; MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $T/a.cpp $T/m_$a.cpp
  sed -i -e "s/func_0061BD00/orig_0061BD00/g" $T/m_$a.cpp   # frames stay on the stack: the harness has one below 4 GB
  $CXX -c -o $T/m_$a.o $T/m_$a.cpp; O="$O $T/m_$a.o"
done
$CXX -c -o $T/n.o src/game/asm_c/hk_depth_0061BD00.cpp
$CXX -o $T/x tests/asm_c/test_hkdepth.cpp $O $T/n.o -lm
$T/x ../../orig/SLUS_218.46 $N
