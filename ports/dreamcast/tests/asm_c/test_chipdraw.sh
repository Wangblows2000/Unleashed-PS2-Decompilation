#!/bin/sh
# Host check of the native chip draw (src/platform/dc_chipdraw.c) against tools/bin2asm.py + tools/mips2c.py of SLUS_218.46
# (needs ../../orig and the rabbitizer venv, as gamelink).
# Negative controls must FAIL.  usage (from ports/dreamcast): sh tests/asm_c/test_chipdraw.sh   (NEG=0: comparison only; TD=dir: work there)
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_chipdraw: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
TD=${TD:-build}; mkdir -p $TD; T=$(mktemp -d $TD/test_chipdraw.XXXXXX); trap 'rm -rf $T' EXIT
CXX="g++ -O1 -w -fno-pie -no-pie -fno-strict-aliasing -Wl,-Ttext-segment=0x58000000"
for a in 00113570 00113790 00113A20 001139B0 001142C0 000D9580 000D9530 000D9720 000F6260 000F6280 00527C90 00522DD0 00522DE0 0051E430; do
  $PY tools/bin2asm.py $a > $T/a_$a.cpp
  MIPS2C_TRACE=0 MIPS2C_MASKS=tests/asm_c/wide_rows.txt python3 tools/mips2c.py $T/a_$a.cpp $T/m_$a.cpp
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' \
         -e '1i extern "C" unsigned char *h_frame(unsigned);' $T/m_$a.cpp
  $CXX -c -o $T/m_$a.o $T/m_$a.cpp
done
$CXX -c -o $T/h.o tests/asm_c/test_chipdraw.cpp
gcc -O2 -w -fno-pie -Isrc/platform -c -o $T/occl.o tests/asm_c/occl_stub.c
build() { gcc -O2 -w -fno-pie -fstrict-aliasing -Isrc/platform -c -o $T/n.o $1 && gcc -O2 -w -fno-pie -c -o $T/s.o src/platform/dc_nnsphere.c && $CXX -o $2 $T/h.o $T/m_*.o $T/n.o $T/s.o $T/occl.o; }
build src/platform/dc_chipdraw.c $T/t
$T/t
[ "$NEG" = 0 ] && exit 0
neg() {   # neg NAME SED-EXPR: the mutant must fail
  sed "$2" src/platform/dc_chipdraw.c > $T/mut.c
  if cmp -s src/platform/dc_chipdraw.c $T/mut.c; then echo "test_chipdraw: negative control ($1) did not apply"; exit 1; fi
  if build $T/mut.c $T/m && ! CASES=8000 $T/m > $T/mut.out; then echo "test_chipdraw: negative control ($1) FAILs as required"
  else echo "test_chipdraw: negative control passed: the test cannot see a wrong $1"; exit 1; fi
}
neg "empty test: type bits" 's/(ty \& a) \&\& (ty \& b)/(ty \& a)/'
neg "empty test: flags" 's/flags \& 0x1101u/flags \& 0x1001u/'
neg "resident types" 's/a << 3 : 0/a : 0/'
neg "resident types: none" 's/if (f \& NS_EMPTY) return 0;/;/'
neg "resident radius: file read" 's/if (!sph) sph = /sph = /'
neg "empty test: repeat pass" 's/ || W(CD_REPEAT)) return 1/) return 1/'
neg "copied object: a released file's entry" 's/if (!cd_any(W(model + 4), mask/if (!cd_any(kind == 2 ? W(model + 4) : W(c + 0x110), mask/'
neg "second model" 's/kind \& 2u ? 0x70 : 0x68/0x68/'
neg "object outside" 's/if (func_005169E0(obj, m) == 1) return 1;/func_005169E0(obj, m);/'
neg "node status cleared" 's/W(st + 4 \* (uint32_t)i) = 0;/;/'
neg "draw by flags" 's/flags \& ~2u ?/flags ?/'
neg "chip outside" 's/B(c + 0x28) = 0; return 0;/return 0;/'
neg "shadow byte" 's/on = W(o + 0x120) != 0/on = 1/'
neg "material hook back" 's/        W(CD_HOOK) = hook;/        ;/'
neg "block number" 's/near) { B(CD_LIGHT + 2) = 0;/near) {/'
neg "texture list" 's/W(c + 0x108) == W(0x00815CA0u)/1/'
