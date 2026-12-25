#!/bin/sh
# Host check of Havok's contact manifold natives hk_hullpair_0061C050, hk_gskpoint_006209F0, hk_manifold_00601490, hk_manifold_00615610
# (src/game/asm_c; 0x6207A0 and 0x6198B0 inside) against the originals (bin2asm + mips2c).
# usage (from ports/dreamcast): sh tests/asm_c/test_hkmanifold.sh [CALLS]
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}; N=${1:-400000}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_hkmanifold: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TMPDIR:-build}/test_hkmanifold.XXXXXX); trap 'rm -rf $T' EXIT
CXX="g++ -I$T -DRMEMO_LOCK()= -DRMEMO_UNLOCK()= -ffp-contract=off -O1 -w -fno-pie -no-pie -fno-strict-aliasing -frounding-math -Wl,-Ttext-segment=0x58000000"
O=; F="0061C050 006209F0 00601490 00615610 006198B0 006207A0"
for a in $F; do echo "func_$a 8 8 0 -"; done > $T/masks.txt
printf '%s\n' 'func_0061BD00 2 0 0 -' 'func_0061CB70 6 0 0 -' 'func_0061EFE0 5 0 0 -' 'func_006169B0 4 3 0 -' 'func_0061A670 3 0 0 -' 'func_00618610 5 0 0 -' 'func_00618550 2 0 0 -' 'func_00619B60 8 0 1 -' >> $T/masks.txt
for a in $F; do
  $PY tools/bin2asm.py $a > $T/a.cpp; MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $T/a.cpp $T/m_$a.cpp
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' -e 's/func_\(0061C050\|006209F0\|00601490\|00615610\|006198B0\|006207A0\)/orig_\1/g' -e '1i extern "C" unsigned char *h_frame(unsigned);' $T/m_$a.cpp
  $CXX -c -o $T/m_$a.o $T/m_$a.cpp; O="$O $T/m_$a.o"
done
for s in hk_hullpair_0061C050 hk_gskpoint_006209F0 hk_manifold_00601490 hk_manifold_00615610; do $CXX -c -o $T/$s.o src/game/asm_c/$s.cpp; O="$O $T/$s.o"; done
$CXX -o $T/x tests/asm_c/test_hkmanifold.cpp $O -lm
timeout 60 $T/x $N
