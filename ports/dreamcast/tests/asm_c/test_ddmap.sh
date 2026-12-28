#!/bin/sh
# Host check of the hash map of the body collision 0x5DF450 (src/platform/dc_island.c: table on the stack) against the original's
# (0x549030, 0x5489D0, 0x548E80, 0x548DF0, 0x548F70 with the pool behind them): the same places and answers, nothing taken from the pool.
# usage (from ports/dreamcast): sh tests/asm_c/test_ddmap.sh
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_ddmap: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TEST_TMP:-build}/test_ddmap.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT
L="00549030 005488E0 005489D0 00548A30 00548E80 00548DF0 00548F70"
CXX="g++ -include stdint.h -O1 -w -fno-pie -no-pie -fno-strict-aliasing -Wl,-Ttext-segment=0x58000000"
for a in $L; do
  $PY tools/bin2asm.py $a > $T/a.cpp; MIPS2C_TRACE=0 MIPS2C_MASKS=/dev/null python3 tools/mips2c.py $T/a.cpp $T/m_$a.cpp
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' -e "s/func_\($(echo $L | sed 's/ /\\|/g')\)/orig_\1/g" -e '1i extern "C" unsigned char *h_frame(unsigned);' $T/m_$a.cpp
  $CXX -c -o $T/m_$a.o $T/m_$a.cpp
done
$CXX -c -o $T/h.o tests/asm_c/test_ddmap.cpp
S=src/platform/dc_island.c
run() { gcc -O1 -w -fno-pie -fno-strict-aliasing -ffunction-sections -c -o $T/i.o $1; $CXX -Wl,--gc-sections -Wl,--unresolved-symbols=ignore-all -o $T/x $T/h.o $T/i.o $T/m_*.o && timeout 60 $T/x; }
run $S
neg() {
  sed "$2" $S > $T/n.c; if cmp -s $T/n.c $S; then echo "test_ddmap: negative control ($1) did not apply"; exit 1; fi
  if run $T/n.c > $T/out 2>&1; then echo "test_ddmap: negative control passed: the test cannot see a wrong $1"; exit 1; fi
  echo "test_ddmap: negative control ($1) FAILs as required"
}
neg "size" 's/n < 3 ? 7 : 15/n < 4 ? 7 : 15/'
neg "map further down" 's/^    ki_map_at = 0;   .*$//'
neg "table that is not its own" 's/W(m + 4) = 0x80000000u;/W(m + 4) = 0;/'
neg "limit" 's/ki_map_at = n > 5 ?/ki_map_at = n > 6 ?/'
echo "test_ddmap: PASS"
