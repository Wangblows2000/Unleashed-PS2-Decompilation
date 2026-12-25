#!/bin/sh
# src/platform/dc_libmfast.c (libm kernels, sinf / tanf, rand) against the originals (tools/bin2asm.py + tools/mips2c.py of
# SLUS_218.46).  usage (from ports/dreamcast): sh tests/asm_c/test_libmfast.sh
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_libmfast: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
T=$(mktemp -d /dev/shm/test_libmfast.XXXXXX); trap 'rm -rf $T' EXIT
echo 'func_00686360 2 0 0 a0,a1 w' > $T/masks    # as gamelink's argmask has it: 64-bit arguments and result
for a in 00679C78 00679308 00679D70 0067B2A0 0067B358 00680488 00686360 0067B078; do
  $PY tools/bin2asm.py $a > $T/a_$a.cpp; MIPS2C_MASKS=$T/masks MIPS2C_TRACE=0 python3 tools/mips2c.py $T/a_$a.cpp $T/m_$a.cpp
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame;/' -e '1i extern "C" unsigned char h_frame[];' $T/m_$a.cpp   # below 4 GiB; none of them nests
done
g++ -O1 -w -fno-pie -no-pie -fno-strict-aliasing -ffp-contract=off -Wl,-Ttext-segment=0x58000000 -Wl,--unresolved-symbols=ignore-all \
  -o $T/t tests/asm_c/test_libmfast.cpp $T/m_*.cpp -x c src/platform/dc_libmfast.c
$T/t ../../orig/SLUS_218.46
