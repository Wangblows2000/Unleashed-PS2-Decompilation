#!/bin/sh
# Host equality run of the player's velocity split 0x183F10 and the effect switch 0x2AFAE0 (src/game/asm_c/ground_basis_00183F10.cpp,
# effect_show_002AFAE0.cpp) against the translations of the originals. usage (from ports/dreamcast): sh tests/asm_c/test_basis.sh
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_basis: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TEST_TMP:-build}/test_basis.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT
VEC=$(sed -n 's/^Vec3_Normalize = 0x\([0-9A-F]*\).*/\1/p' ../../config/symbols.txt)
FNS="00183F10 002AFAE0 002AFD00 002AFE00 002B0830 00182E90 00182EA0 001F93A0 001F93C0 0016F6D0 00517E70 00517F30 $VEC"
for f in $FNS; do case $f in 0016F6D0) echo "func_$f 2 1 0 -";; 00517E70|001F93A0) echo "func_$f 2 0 1 -";; 002AFAE0|002AFE00|00182E?0) echo "func_$f 3 0 0 -";; *) echo "func_$f 2 0 0 -";; esac; done > $T/masks.txt
printf '%s\n' 'func_001FA620 3 0 0 -' 'func_000DB420 3 0 0 -' 'func_001F9670 2 1 0 -' 'func_001F94C0 1 0 0 -' 'func_001F9760 2 0 0 -' \
  'func_0016DF10 2 0 0 -' 'func_001FA1B0 2 0 0 -' 'func_00516E00 0 1 1 -' 'func_00516E20 0 1 1 -' >> $T/masks.txt
SRC=
for f in $FNS; do
  $PY tools/bin2asm.py $f > $T/a.cpp
  MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $T/a.cpp $T/m$f.cpp
  sed -i -E 's/func_(00183F10|002AFAE0)/orig_\1/g; s/dummy; u8 frame/dummy; static u8 frame/' $T/m$f.cpp; SRC="$SRC $T/m$f.cpp"
done
echo 'typedef unsigned u32; typedef int s32; typedef unsigned long long u64; typedef float f32;' > $T/common.h
CXX="g++ -I$T -Isrc/game/asm_c -ffp-contract=off -O1 -w -fno-pie -no-pie -fno-strict-aliasing -frounding-math -pthread -Wl,-Ttext-segment=0x58000000"
$CXX -o $T/x tests/asm_c/test_basis.cpp $SRC src/game/asm_c/ground_basis_00183F10.cpp src/game/asm_c/effect_show_002AFAE0.cpp \
  src/game/asm_c/mat_dir_001FA620.cpp src/game/asm_c/vec3_set_000DB420.cpp src/game/asm_c/vec3_scale_001F9670.cpp -lm
timeout 60 $T/x
