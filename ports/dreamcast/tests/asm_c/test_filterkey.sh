#!/bin/sh
# Host equality run of the shape filter keys 0x1FEE70 / 0x1FEF90, the filter's virtual functions 0x1F3100 / 3200 / 3320 / 3350, the
# body list test 0x1EFF10 and the matrix copy 0x1F1450 (src/game/asm_c/key_*.cpp, filter_*.cpp, body_listed_*.cpp, mat_affine_*.cpp) against the translations of the originals. usage (from ports/dreamcast): sh tests/asm_c/test_filterkey.sh
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_filterkey: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TEST_TMP:-build}/test_filterkey.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT
FNS="001FEE70 001FEF90 001F1450 001FF760 001FF820 001FF9A0 001FF930 001FF940 001E8710 002003A0 001FF6F0 001FF620 001FFF90 00193BA0
 001F3100 001F3200 001F3320 001F3350 001EFF10 001EF830 001FF1D0 001FF5E0 001FF6B0 005F4430
 001F1770 001F17A0 001F17B0 001F17E0 001F17F0 001F1800 001F1810 001F1830 001F1840"
for f in $FNS; do case $f in 001F1810) echo "func_$f 1 4 0 -";; 001F3???) echo "func_$f 8 0 0 -";; 001EF830) echo "func_$f 3 0 0 -";; 001FEF90|001FF760|001FF820) echo "func_$f 3 0 0 -";; *) echo "func_$f 2 0 0 -";; esac; done > $T/masks.txt
printf '%s\n' 'func_001FF9B0 4 0 0 -' 'func_00200220 3 0 0 -' 'func_0067D008 2 0 0 -' 'func_0067B560 0 0 0 -' >> $T/masks.txt
SRC=
for f in $FNS; do
  $PY tools/bin2asm.py $f > $T/a.cpp
  MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $T/a.cpp $T/m$f.cpp
  sed -i -E 's/func_(001FEE70|001FEF90|001F1450|001FF6F0|001F3100|001F3200|001F3320|001F3350|001EFF10)/orig_\1/g; s/dummy; u8 frame/dummy; static u8 frame/' $T/m$f.cpp; SRC="$SRC $T/m$f.cpp"
done
echo 'typedef unsigned u32; typedef int s32; typedef unsigned long long u64; typedef float f32;' > $T/common.h
CXX="g++ -I$T -Isrc/game/asm_c -ffp-contract=off -O1 -w -fno-pie -no-pie -fno-strict-aliasing -pthread -Wl,-Ttext-segment=0x58000000"
N="filter_nested_001F3100 filter_nested_c_001F3320 filter_input_001F3200 filter_input_10_001F3350 body_listed_001EFF10"
$CXX -o $T/x tests/asm_c/test_filterkey.cpp $SRC src/game/asm_c/key_index_001FEE70.cpp src/game/asm_c/key_with_001FEF90.cpp src/game/asm_c/mat_affine_001F1450.cpp $(for n in $N; do echo src/game/asm_c/$n.cpp; done)
timeout 60 $T/x
