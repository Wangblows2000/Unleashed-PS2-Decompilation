#!/bin/sh
# Host equality run of the material animation 0x00530E80 (src/game/asm_c/mat_anim_00530E80.cpp) against the translated originals 0x530E80,
# 0x530AB0, 0x518EE0, 0x51A7E0, 0x51CC00. usage (from ports/dreamcast): sh tests/asm_c/test_matanim.sh [cases]
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python} N=${1:-20000}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_matanim: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TEST_TMP:-build}/test_matanim.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT
L="00530E80 00530AB0 00518EE0 0051A7E0 0051CC00"; S=src/game/asm_c/mat_anim_00530E80.cpp
CXX="g++ -include stdint.h -Isrc/game/asm_c -ffp-contract=off -O1 -w -fno-pie -no-pie -fno-strict-aliasing -frounding-math -Wl,-Ttext-segment=0x58000000"
{ for a in 5300E0 530400 530520 530600 5308A0 530960 530AB0; do echo "func_00$a 2 1 0 -"; done
  for a in 51CAF0 51CB80 51A4F0 51B010 51C500 51A7E0 51CC00; do echo "func_00$a 3 1 0 -"; done
  echo "func_00530030 3 0 0 -"; echo "func_00530E80 4 1 0 -"; echo "func_00518EE0 2 3 0 -"; } > $T/masks.txt
for a in $L; do
  $PY tools/bin2asm.py $a > $T/a.cpp; MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $T/a.cpp $T/m_$a.cpp
  sed -i -e "s/func_\($(echo $L | sed 's/ /\\|/g')\)/orig_\1/g" -e 's/dummy; u8 frame/dummy; static u8 frame/' $T/m_$a.cpp
  $CXX -c -o $T/m_$a.o $T/m_$a.cpp
done
$CXX -c -o $T/h.o tests/asm_c/test_matanim.cpp
run() { $CXX -o $T/x $T/h.o $T/m_*.o $1 -lm && timeout 100 $T/x $N; }
sed 's/u32 on = 0;/static u32 on; on = 0;/' $S > $T/s.cpp; run $T/s.cpp   # an address of 32 bits for the host
neg() {
  sed "$2" $T/s.cpp > $T/n.cpp; if cmp -s $T/n.cpp $T/s.cpp; then echo "test_matanim: negative control ($1) did not apply"; exit 1; fi
  if run $T/n.cpp > $T/out 2>&1; then echo "test_matanim: negative control passed: the test cannot see a wrong $1"; exit 1; fi
  echo "test_matanim: negative control ($1) FAILs as required"
}
neg "way back" 's/(lo - p) + d/(hi - p) + d/'
neg "end of the hold" 's/hold \&\& t == to ?/0 ?/'
neg "end of a span" 's/if (t <= to)/if (t < to)/'
neg "side of a place" 's/== 0x1000000 ? 0x5C : 0x58/== 0x1000000 ? 0x58 : 0x5C/'
neg "last key" 's/(s32)(count - 1)/(s32)count/'
neg "rest of the light" 's/a == 128.0f/a != 128.0f/'
neg "next track" 's/if (i < of) { tr = q; break; }/if (i <= of) { tr = q; break; }/'
echo "test_matanim: PASS"
