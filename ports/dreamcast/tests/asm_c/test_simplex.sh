#!/bin/sh
# Host check of the Havok simplex solver natives simplex_005B1620 and simplex_one_005B0D58 (src/game/asm_c) against the originals
# (bin2asm + mips2c; their callees translated on both sides).   usage (from ports/dreamcast): sh tests/asm_c/test_simplex.sh [CALLS]
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}; N=${1:-400000}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_simplex: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TMPDIR:-build}/test_simplex.XXXXXX); trap 'rm -rf $T' EXIT
CXX="g++ -I$T -DRMEMO_LOCK()= -DRMEMO_UNLOCK()= -ffp-contract=off -O1 -w -fno-pie -no-pie -fno-strict-aliasing -frounding-math -Wl,-Ttext-segment=0x58000000"
printf '%s\n' 'func_005B0C28 1 0 0 -' 'func_005B0D58 4 0 0 -' 'func_005B0FF0 5 0 0 -' 'func_005B1388 7 0 0 -' 'func_005B1620 2 0 0 -' > $T/masks.txt
for a in 005B0C28 005B0D58 005B0FF0 005B1388 005B1620; do
  $PY tools/bin2asm.py $a > $T/a.cpp; MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $T/a.cpp $T/m_$a.cpp
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' -e '1i extern "C" unsigned char *h_frame(unsigned);' $T/m_$a.cpp
  case $a in 005B0D58|005B1620) ;; *) $CXX -c -o $T/n_$a.o $T/m_$a.cpp;; esac
  sed -i -e 's/func_005B/orig_005B/g' $T/m_$a.cpp; $CXX -c -o $T/m_$a.o $T/m_$a.cpp
done
$CXX -o $T/x tests/asm_c/test_simplex.cpp $T/m_*.o $T/n_*.o src/game/asm_c/simplex_005B1620.cpp src/game/asm_c/simplex_one_005B0D58.cpp -lm
timeout 60 $T/x $N
