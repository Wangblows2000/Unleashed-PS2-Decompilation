#!/bin/sh
# Host check of Havok's contact dispatch (src/game/asm_c/hk_bvquery_005F4ED0, hk_moppbox_005924C0, hk_pair_005FFB40, hk_agents_005FC650, hk_closest_00620D10)
# against the originals (bin2asm + mips2c): random lists and inputs, stand-in callees that log their arguments.
# usage (from ports/dreamcast): sh tests/asm_c/test_hkagents.sh [CALLS]
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}; N=${1:-60000}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_hkagents: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TMPDIR:-build}/test_hkagents.XXXXXX); trap 'rm -rf $T' EXIT
CXX="g++ -I$T -DRMEMO_LOCK()= -DRMEMO_UNLOCK()= -ffp-contract=off -O1 -w -fno-pie -no-pie -fno-strict-aliasing -frounding-math -Wl,-Ttext-segment=0x58000000"
O=; F="005F4ED0 005924C0 005FFB40 005FC650 00620D10"
for a in $F; do echo "func_$a 8 8 0 -"; done > $T/masks.txt; printf '%s\n' 'func_0054DD50 2 1 0 -' 'func_0061C050 8 1 0 -' >> $T/masks.txt
for a in $F; do
  $PY tools/bin2asm.py $a > $T/a.cpp; MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $T/a.cpp $T/m_$a.cpp
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' -e "s/func_$a/orig_$a/g" -e '1i extern "C" unsigned char *h_frame(unsigned);' $T/m_$a.cpp
  $CXX -c -o $T/m_$a.o $T/m_$a.cpp; O="$O $T/m_$a.o"
done
for s in hk_bvquery_005F4ED0 hk_moppbox_005924C0 hk_pair_005FFB40 hk_agents_005FC650 hk_closest_00620D10; do $CXX -c -o $T/$s.o src/game/asm_c/$s.cpp; O="$O $T/$s.o"; done
$CXX -o $T/x tests/asm_c/test_hkagents.cpp $O -lm
$T/x ../../orig/SLUS_218.46 $N
