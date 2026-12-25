#!/bin/sh
# Host equality run of the stage's block list (src/game/asm_c/block_list_001159E0.cpp) against the translations of the original and its callees.
# usage (from ports/dreamcast): sh tests/asm_c/test_blocklist.sh   (NEG=1: with the controls)
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_blocklist: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TEST_TMP:-build}/test_blocklist.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT
cat > $T/masks.txt <<'M'
func_001159E0 2 0 0 -
func_001160F0 2 0 0 -
func_00518040 3 0 0 -
func_0010D470 1 0 0 -
func_0010D4A0 2 0 0 -
func_0010D4D0 2 0 0 -
func_0067ECC8 3 0 0 -
M
echo 'typedef unsigned u32; typedef int s32; typedef unsigned long long u64; typedef float f32;' > $T/common.h
CXX="g++ -I$T -Isrc/game/asm_c -ffp-contract=off -O1 -w -fno-pie -no-pie -fno-strict-aliasing -frounding-math -pthread -Wl,-Ttext-segment=0x58000000"
N=src/game/asm_c/block_list_001159E0.cpp
for f in 001159E0 001160F0 00518040 0010D470 0010D4A0 0010D4D0; do
  $PY tools/bin2asm.py $f > $T/a.cpp; MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $T/a.cpp $T/m$f.cpp
  sed -i 's/func_001159E0/orig_001159E0/g' $T/m$f.cpp; $CXX -c -o $T/m$f.o $T/m$f.cpp
done
$CXX -c -o $T/h.o tests/asm_c/test_blocklist.cpp; $CXX -o $T/x $T/h.o $T/m*.o $N; timeout 60 $T/x
[ -z "$NEG" ] || for s in 's/ \&\& W(l + 0xC)) continue/) continue/' 's/if (zone < last) zone/zone/' 's/ >= 32) break/ >= 33) break/' 's/W(SEC) != 0x2E/1/' 's/sec ? sec + 1 : sec - 1/sec ? sec - 1 : sec + 1/' 's/v < -h || //' 's/W(SEC + 0x20) = next;//'; do
  sed "$s" $N > $T/n.cpp; cmp -s $N $T/n.cpp && { echo "control does not apply: $s"; exit 1; }
  $CXX -o $T/n $T/h.o $T/m*.o $T/n.cpp; if timeout 60 $T/n > $T/n.out 2>&1; then echo "control passed: $s"; exit 1; else echo "control fails as required: $s"; fi
done
