#!/bin/sh
# Host check of the Havok natives hk_epa_0061AB00 (with 0x61D200, 0x61D400), hk_support_0061A8C0, mopp_start_00631CE0 and
# mopp_rayq_00592BF0 (src/game/asm_c) against the originals (bin2asm + mips2c).   usage (from ports/dreamcast): sh tests/asm_c/test_hkepa.sh [CALLS]
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}; N=${1:-800000}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_hkepa: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TMPDIR:-build}/test_hkepa.XXXXXX); trap 'rm -rf $T' EXIT
CXX="g++ -I$T -DRMEMO_LOCK()= -DRMEMO_UNLOCK()= -ffp-contract=off -O1 -w -fno-pie -no-pie -fno-strict-aliasing -frounding-math -Wl,-Ttext-segment=0x58000000"
printf '%s\n' 'func_00630FE0 4 0 0 -' 'func_00630DD0 6 0 0 -' 'func_0054F7E0 3 0 0 -' 'func_0061D200 5 0 0 -' 'func_0061D400 4 0 0 -' > $T/masks.txt
for a in 0061AB00 0061D200 0061D400 0054F7E0 0061A8C0 00631CE0 00592BF0; do
  $PY tools/bin2asm.py $a > $T/a.cpp; MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $T/a.cpp $T/m_$a.cpp
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' -e "s/func_\(0061AB00\|0061D200\|0061D400\|0061A8C0\|00631CE0\|00592BF0\)/orig_\1/g" -e '1i extern "C" unsigned char *h_frame(unsigned);' $T/m_$a.cpp
  $CXX -c -o $T/m_$a.o $T/m_$a.cpp
done
$CXX -o $T/x tests/asm_c/test_hkepa.cpp $T/m_*.o src/game/asm_c/hk_epa_0061AB00.cpp src/game/asm_c/hk_support_0061A8C0.cpp src/game/asm_c/mopp_start_00631CE0.cpp src/game/asm_c/mopp_rayq_00592BF0.cpp -lm
timeout 60 $T/x $N
