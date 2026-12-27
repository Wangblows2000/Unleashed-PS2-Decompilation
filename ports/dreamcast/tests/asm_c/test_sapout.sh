#!/bin/sh
# Host check of the broadphase removal natives sap_out_0060CA10 and sap_out_0060CCC0 (src/game/asm_c) against the originals (bin2asm + mips2c).
# usage (from ports/dreamcast): sh tests/asm_c/test_sapout.sh [CASES]
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}; N=${1:-20000}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_sapout: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TMPDIR:-build}/test_sapout.XXXXXX); trap 'rm -rf $T' EXIT
CXX="g++ -I$T -DRMEMO_LOCK()= -DRMEMO_UNLOCK()= -O1 -w -fno-pie -no-pie -fno-strict-aliasing -Wl,-Ttext-segment=0x58000000"
printf 'func_%s 0 0 -\n' '0060CA10 3' '0060CCC0 4' > $T/masks.txt
for a in 0060CA10 0060CCC0; do
  $PY tools/bin2asm.py $a > $T/a.cpp; MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $T/a.cpp $T/m_$a.cpp
  sed -i "s/func_$a/orig_$a/g" $T/m_$a.cpp; $CXX -c -o $T/m_$a.o $T/m_$a.cpp
done
$CXX -o $T/x tests/asm_c/test_sapout.cpp $T/m_*.o src/game/asm_c/sap_out_0060CA10.cpp src/game/asm_c/sap_out_0060CCC0.cpp
timeout 60 $T/x $N
