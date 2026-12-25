#!/bin/sh
# Host check of Havok's result pass after the solver (src/game/asm_c/hk_export_005B71C8.cpp) against the original 0x005B71C8 (bin2asm +
# mips2c) on random schemas of every type.   usage (from ports/dreamcast): sh tests/asm_c/test_hkexport.sh [CALLS]
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}; N=${1:-60000}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_hkexport: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TMPDIR:-build}/test_hkexport.XXXXXX); trap 'rm -rf $T' EXIT
CXX="g++ -I$T -Isrc/platform -Itests/asm_c -ffp-contract=off -O1 -w -fno-pie -no-pie -fno-strict-aliasing -frounding-math -Wl,-Ttext-segment=0x58000000"
echo 'func_005B71C8 8 8 0 -' > $T/masks.txt
$PY tools/bin2asm.py 005B71C8 > $T/a.cpp; MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $T/a.cpp $T/m.cpp
sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' -e "s/func_005B71C8/orig_005B71C8/g" -e '1i extern "C" unsigned char *h_frame(unsigned);' $T/m.cpp
$CXX -c -o $T/m.o $T/m.cpp
$CXX -c -o $T/n.o src/game/asm_c/hk_export_005B71C8.cpp
$CXX -o $T/x tests/asm_c/test_hkexport.cpp $T/m.o $T/n.o -lm
timeout 60 $T/x $N ../../orig/SLUS_218.46
