#!/bin/sh
# Host check of the handle natives src/game/asm_c/handle_* against the originals (bin2asm + mips2c).
# usage (from ports/dreamcast): sh tests/asm_c/test_handle.sh [CALLS]
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}; N=${1:-1000000}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_handle: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TMPDIR:-build}/test_handle.XXXXXX); trap 'rm -rf $T' EXIT
CXX="g++ -I$T -DRMEMO_LOCK()= -DRMEMO_UNLOCK()= -O1 -w -fno-pie -no-pie -fno-strict-aliasing -Wl,-Ttext-segment=0x58000000"
printf 'func_%s 0 0 -\n' '002862A0 1' '00286430 2' '002865A0 2' '00286560 2' '0028DEE0 0' '0028DF20 1' '0027F690 1' > $T/masks.txt
for a in 002862A0 00286430 002865A0 00286560; do
  $PY tools/bin2asm.py $a > $T/a.cpp; MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $T/a.cpp $T/m_$a.cpp
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' -e 's/func_00286/orig_00286/g' -e '1i extern "C" unsigned char *h_frame(unsigned);' $T/m_$a.cpp
  $CXX -c -o $T/m_$a.o $T/m_$a.cpp
done
$CXX -o $T/x tests/asm_c/test_handle.cpp $T/m_*.o src/game/asm_c/handle_*.cpp
timeout 60 $T/x $N
