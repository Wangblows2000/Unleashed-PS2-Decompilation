#!/bin/sh
# Host equality run of the particles' place 0x001025C0 (src/game/asm_c/emit_pos_001025C0.cpp) against the translation of the original with all the
# matrix functions it calls, and of an emission's memory 0x00104E30 (emit_mem_00104E30.cpp). Negative controls must FAIL.
# usage (from ports/dreamcast): sh tests/asm_c/test_emitpos.sh [cases]
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python} N=${1:-20000}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_emitpos: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TEST_TMP:-build}/test_emitpos.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT
L="001025C0 00104E30 000FF040 000FF050 000FF060 000FEF70 000FEFB0 000FEF30 000FEDE0 000FED50 000FED00 000FEDA0 000FEED0 0051CD00 0051CD20 0051CD90 005182E0 005186D0 00518650 00518750 005189D0 00518540 005180C0 00518040 005188A0 00518850 00517F30 00516E00 00516E20"
CXX="g++ -include stdint.h -Isrc/game/asm_c -ffp-contract=off -O1 -w -fno-pie -no-pie -fno-strict-aliasing -frounding-math -Wl,-Ttext-segment=0x58000000"
cat > $T/masks.txt <<'M'
func_001025C0 4 0 0 -
func_00104E30 2 0 0 -
func_00108500 1 0 0 -
func_0067ECC8 3 0 0 -
func_000FF040 0 0 0 -
func_000FF050 0 0 0 -
func_000FF060 0 0 0 -
func_000FEF70 1 0 0 -
func_000FEFB0 1 0 0 -
func_000FEF30 1 0 0 -
func_000FEDE0 0 0 0 -
func_000FED50 2 0 0 -
func_000FED00 2 0 0 -
func_000FEDA0 1 0 0 -
func_000FEED0 0 3 0 -
func_0051CD00 1 0 0 -
func_0051CD20 2 0 0 -
func_0051CD90 1 0 0 -
func_005182E0 2 0 0 -
func_005186D0 3 0 0 -
func_00518650 3 0 0 -
func_00518750 3 0 0 -
func_005189D0 3 0 0 -
func_00518540 2 0 0 -
func_005180C0 3 0 0 -
func_00518040 3 0 0 -
func_005188A0 2 3 0 -
func_00518850 2 3 0 -
func_00517F30 2 0 0 -
func_00516E00 0 1 0 -
func_00516E20 0 1 0 -
func_0067B4B8 0 2 0 -
func_00680488 0 0 0 -
func_00518920 1 0 0 - k
func_005189C0 1 0 0 - k
M
for a in $L 00518920 005189C0; do
  $PY tools/bin2asm.py $a > $T/a.cpp; MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $T/a.cpp $T/m_$a.cpp
  sed -i -e "s/func_\($(echo $L | sed 's/ /\\|/g')\)/orig_\1/g" -e 's/dummy; u8 frame/dummy; static u8 frame/' $T/m_$a.cpp
  $CXX -c -o $T/m_$a.o $T/m_$a.cpp
done
$CXX -c -o $T/h.o tests/asm_c/test_emitpos.cpp
S=src/game/asm_c/emit_pos_001025C0.cpp M=src/game/asm_c/emit_mem_00104E30.cpp
run() { $CXX -o $T/x $T/h.o $T/m_*.o $1 $2 -lm && timeout 100 $T/x $N; }
run $S $M
neg() {   # neg NAME SED-EXPR [mem]
  F=$S O=$M; [ -z "$3" ] || { F=$M O=$S; }
  sed "$2" $F > $T/n.cpp; if cmp -s $T/n.cpp $F; then echo "test_emitpos: negative control ($1) did not apply"; exit 1; fi
  if run $T/n.cpp $O > $T/out 2>&1; then echo "test_emitpos: negative control passed: the test cannot see a wrong $1"; exit 1; fi
  echo "test_emitpos: negative control ($1) FAILs as required"
}
neg "order of the random numbers" 's/const f32 sy = between(p + 0x1A0), sz = between(p + 0x198);/const f32 sz = between(p + 0x198), sy = between(p + 0x1A0);/'
neg "roll of the emission" 's/angle(-x, y)/angle(x, y)/'
neg "way" 's/way == 1 ? a2 : a3)/way == 1 ? a3 : a2)/'
neg "smallest radius" 's/if (lo <= eps) lo = eps;//'
neg "most keys" 's/++steps == 20/++steps == 21/' mem
neg "keys at one moment" 's/!(t < F(at\[c\])))/!(t <= F(at[c])))/' mem
neg "last key" 's/end\[left++\] = time + 40 \* c + 4 \* k;/end[left++] = time + 40 * c + 4 * k - 4;/' mem
echo "test_emitpos: PASS"
