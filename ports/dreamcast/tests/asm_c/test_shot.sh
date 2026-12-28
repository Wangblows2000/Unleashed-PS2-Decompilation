#!/bin/sh
# Host check of the short way for stored shots (src/platform/dc_island.c __wrap_func_001FBDD0, tests/asm_c/test_shot.cpp): after every call all memory of the world is
# what it is when each call goes the whole way (the translated originals of SLUS_218.46). Negative controls: conditions and words taken out must show.
# usage (from ports/dreamcast): sh tests/asm_c/test_shot.sh [SEEDS [STEPS]]
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}; N=${1:-300}; ST=${2:-300}; E=../../orig/SLUS_218.46; I=src/platform/dc_island.c
if [ ! -e $E ] || [ ! -x $PY ]; then echo "test_shot: SKIP (no $E or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TMPDIR:-build}/test_shot.XXXXXX); trap '[ -n "$KEEP" ] || rm -rf $T' EXIT
FNS="005D1680 005D1490 005D7AD0 0054EDA0 0054DC90 00636310 005DF3D0 005DF450 005CD1D0 00637C50 005DDC30 005CABB0 005CF430 005CF460 005E3A30
 00549030 005489D0 00548E80 00548DF0 006093C0 0060A860 006090A0 00609120 006091A0 00609290 0060C890 0060CB60 0060CDF0 0060CA10 0060CCC0
 005484A0 005483E0
 005488E0 00548A30 00548F70 0054CCD0 0054DA20 0054DAB0 005A9530
 001FBDD0 001F1450 001F1770 001F17A0 001F17B0 001F17E0 001F17F0 001F1800 001F1810 001F1830 001F1840 0054A410 0054A4D0 005F38B0 005F38C0 001FC070 005D7B00 005D2E30"
: > $T/shot_fns.h
CXX="g++ -O1 -w -fno-pie -no-pie -fno-strict-aliasing -Wl,-Ttext-segment=0x58000000"
for a in $FNS; do
  $PY tools/bin2asm.py $a > $T/a_$a.cpp
  MIPS2C_TRACE=0 python3 tools/mips2c.py $T/a_$a.cpp $T/m_$a.cpp
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' \
         -e '1i extern "C" unsigned char *h_frame(unsigned);' $T/m_$a.cpp
  echo "X($a)" >> $T/shot_fns.h
  $CXX -c -o $T/m_$a.o $T/m_$a.cpp
done
$CXX -I$T -c -o $T/h.o tests/asm_c/test_shot.cpp
nat() { $CXX -ffp-contract=off -x c -c -o $1.o $2 && $CXX -Wl,--unresolved-symbols=ignore-all -Wl,--wrap=func_001FBDD0,--wrap=func_005D1490 -o $1 $T/h.o $T/m_*.o $1.o && $1 $E $N $ST > $1.txt; }
sed 's/^    if (!w || W(t + 0x28) || !ki_is_left(b)/    goto whole;\n&/' $I > $T/r.c; [ $(diff $I $T/r.c | grep -c '^>') = 1 ]
nat $T/ref $T/r.c
nat $T/nat $I
cmp $T/ref.txt $T/nat.txt || { diff $T/ref.txt $T/nat.txt | head -8; echo "test_shot: FAILED"; exit 1; }
sed 's/^    const uint32_t sim = W(w + 8);$/&\n    { extern int dprintf(int, const char *, ...); dprintf(2, "s\\n"); }/' $I > $T/c.c; nat $T/cov $T/c.c 2> $T/cov.err
C=$(grep -c '^s' $T/cov.err); echo "test_shot: $(wc -l < $T/ref.txt) calls equal, $C the short way"; [ $C -gt $((N * ST / 20)) ]
for m in 's/ | W(m + 16) | W(m + 24)//' 's/ || !ki_is_left(b)//' 's/F(s + 64) = cx;//' 's/W(s + 92) = 0;//' 's/W(s + 156) = 0;//' 's/(int32_t)W(sim + 0x34) > 0 || //' 's/        func_005E3A30(w, b);\n        ki_unlock/ki_unlock/;s/ && (!is || !(B(is + 0x28) & 12))) {/) {/'; do
    sed "$m" $I > $T/m.c; cmp -s $I $T/m.c && { echo "test_shot: control not applied: $m"; exit 1; }
    nat $T/mut $T/m.c || :; cmp -s $T/ref.txt $T/mut.txt && { echo "test_shot: control passes: $m"; exit 1; }; :
done
echo "test_shot: PASS"
