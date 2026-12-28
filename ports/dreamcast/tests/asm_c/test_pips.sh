#!/bin/sh
# Host check of the Werehog's gauges 0x3A3A80 / 0x3A45B0 (src/game/asm_c/pips*.cpp, casts kept by src/mem/dc_csdmemo.c) against the original
# binary: both with all they call in the CSD library translated. Negative controls must FAIL.
# usage (from ports/dreamcast): sh tests/asm_c/test_pips.sh [steps]
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python} N=${1:-6000}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_pips: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TEST_TMP:-build}/test_pips.XXXXXX); trap 'rm -rf $T' EXIT
CXX="g++ -include stdint.h -Isrc/game/asm_c -Isrc/mem -ffp-contract=off -O1 -w -fno-pie -no-pie -fno-strict-aliasing -Wl,-Ttext-segment=0x58000000"
L="003A3A80 003A45B0 00218A70 00281850 0028ACE0 0028BFA0 0067B178 0028F1D0 0028F1E0 0028ED40 002827C0 002827D0 0028BF40 00287870 00287900 002892A0 00287970 00288430 002843D0 00285930 002859A0 0067B5B0 00286410 00286430 002864C0 00286520 00286560 002865A0 00286620"
for a in $L; do
  $PY tools/bin2asm.py $a > $T/a.cpp; MIPS2C_TRACE=0 MIPS2C_MASKS=/dev/null python3 tools/mips2c.py $T/a.cpp $T/m_$a.cpp
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' -e "s/func_\($(echo $L | sed 's/ /\\|/g')\)/orig_\1/g" -e '1i extern "C" unsigned char *h_frame(unsigned);' $T/m_$a.cpp
  $CXX -c -o $T/m_$a.o $T/m_$a.cpp
done
$CXX -c -o $T/h.o tests/asm_c/test_pips.cpp
U="src/mem/dc_csdmemo.c src/game/asm_c/pips.h src/game/asm_c/pips_life_003A3A80.cpp src/game/asm_c/pips_shield_003A45B0.cpp"
build() {   # build DIR: the native side from DIR
  gcc -O1 -w -fno-pie -fno-strict-aliasing -Isrc/mem -c -o $1/c.o $1/dc_csdmemo.c
  for f in life_003A3A80 shield_003A45B0; do $CXX -DGAUGE='static Gauge' -c -o $1/$f.o $1/pips_$f.cpp; done
  $CXX -o $1/x $T/h.o $T/m_*.o $1/*.o
}
mkdir $T/n $T/k; cp $U $T/n; build $T/n; $T/n/x $N
neg() {   # neg NAME FILE SED-EXPR
  cp $U $T/k; sed -i "$3" $T/k/$2; if cmp -s $T/k/$2 $T/n/$2; then echo "test_pips: negative control ($1) did not apply"; exit 1; fi
  build $T/k; if timeout 60 $T/k/x $N > $T/k/out 2>&1; then echo "test_pips: negative control passed: the test cannot see a wrong $1"; exit 1; fi
  echo "test_pips: negative control ($1) FAILs as required"
}
neg "last mark" pips.h 's/i + 1 == n ? 2 : 1/i == n ? 2 : 1/'
neg "marks he does not have" pips_shield_003A45B0.cpp 's/life < i ? 0u : 3u/life <= i ? 0u : 3u/'
neg "number compared" pips.h 's/ \&\& F(W(o + 0x78) + 0x18) == to) {/) {/'
neg "number applied" pips.h 's/if (!own || F(o + 0x40) == to) return;/return;/'
neg "empty mark" pips.h 's/if (!own || F(o + 0x40) == to) return;/if (F(o + 0x40) == to) return;/'
neg "number in use" pips.h 's/if ((W(o + 0x74) \& 0x40) \&\& /if (W(o + 0x78) \&\& /'
neg "freed memory" dc_csdmemo.c 's/if (s >= IX_K0) { dc_csd_kept\[s - IX_K0\]\[1\] = 0; return; }/if (s >= IX_K0) return;/'
neg "project" pips.h 's/dc_csd_kept\[k\]\[0\] == m \&\& //; s/if (!m) return;//'
neg "node's keys" dc_csdmemo.c 's/x == a ? (int32_t)RD(n + 0x10u) < b : x < a/x < a/'
neg "percent" pips.h 's/percent ? 100/!percent ? 100/'
neg "gauge gone up" pips.h 's/if (was < n) func/if (was <= n) func/'
neg "switched on" pips_shield_003A45B0.cpp 's/ \&\& B(CX + 0xBA4) != on//'
echo "test_pips: PASS"
