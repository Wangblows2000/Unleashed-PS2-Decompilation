#!/bin/sh
# Host check of the repeated pose of a fixed or keyframed body (src/platform/dc_proxy.c func_005D1680): random poses on the translated
# originals of SLUS_218.46 and on the native under ld --wrap, all memory of the world equal after every call
# (tests/asm_c/test_setpose.cpp). Negative controls: each condition taken out must give another output.
# Also 0x5DF450 and 0x5D1490 (src/platform/dc_island.c), which every such call goes through.
# usage (from ports/dreamcast): sh tests/asm_c/test_setpose.sh [SEEDS [STEPS]]
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}; N=${1:-400}; ST=${2:-300}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_setpose: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TMPDIR:-build}/test_setpose.XXXXXX); trap '[ -n "$KEEP" ] || rm -rf $T' EXIT
FNS="005D1680 005D1490 005D7AD0 0054EDA0 0054DC90 00636310 005DF3D0 005DF450 005CD1D0 00637C50 005DDC30 005CABB0 005CF430 005CF460 005E3A30
 00549030 005489D0 00548E80 00548DF0 006093C0 0060A860 006090A0 00609120 006091A0 00609290 0060C890 0060CB60 0060CDF0 0060CA10 0060CCC0
 005484A0 005483E0
 005488E0 00548A30 00548F70 0054CCD0 0054DA20 0054DAB0 005A9530"
: > $T/setpose_fns.h
CXX="g++ -O1 -w -fno-pie -no-pie -fno-strict-aliasing -Wl,-Ttext-segment=0x58000000"
for a in $FNS; do
  $PY tools/bin2asm.py $a > $T/a_$a.cpp
  MIPS2C_TRACE=0 python3 tools/mips2c.py $T/a_$a.cpp $T/m_$a.cpp
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' \
         -e '1i extern "C" unsigned char *h_frame(unsigned);' $T/m_$a.cpp
  echo "X($a)" >> $T/setpose_fns.h
  $CXX -c -o $T/m_$a.o $T/m_$a.cpp
done
$CXX -I$T -c -o $T/h.o tests/asm_c/test_setpose.cpp
$CXX -Wl,--unresolved-symbols=ignore-all -o $T/ref $T/h.o $T/m_*.o
nat() { $CXX -x c -c -o $1.o $2 && $CXX -Wl,--unresolved-symbols=ignore-all -Wl,--wrap=func_005D1680 -o $1 $T/h.o $T/m_*.o $1.o; }
nat $T/nat src/platform/dc_proxy.c
$T/ref ../../orig/SLUS_218.46 $N $ST > $T/ref.txt
$T/nat ../../orig/SLUS_218.46 $N $ST > $T/nat.txt
cmp $T/ref.txt $T/nat.txt || { diff $T/ref.txt $T/nat.txt | head -8; echo "test_setpose: FAILED"; exit 1; }
echo "test_setpose: $(wc -l < $T/ref.txt) calls equal"
sed 's/ if (c->still && same) {/ if (c->still \&\& same) { static int n[8]; extern int dprintf(int, const char *, ...); dprintf(2, "%u %d\\n", ty, ++n[ty]);/' src/platform/dc_proxy.c > $T/cov.c
nat $T/cov $T/cov.c
$T/cov ../../orig/SLUS_218.46 $N $ST 2> $T/cov.txt > /dev/null
for k in 7 6; do
  C=$(grep "^$k " $T/cov.txt | tail -1 | cut -d' ' -f2); echo "test_setpose: ${C:-0} calls of motion type $k left out"
  [ "${C:-0}" -gt $((N * ST / 64)) ] || { echo "test_setpose: the short way is not tested"; exit 1; }
done
# 0x5DF450 without a map when no body has a contact entry (src/platform/dc_island.c): the same calls, then one with an entry
isl() { $CXX -x c -c -o $1.o $2 && $CXX -Wl,--unresolved-symbols=ignore-all -Wl,--wrap=func_005DF450 -o $1 $T/h.o $T/m_*.o $1.o; }
isl $T/isl src/platform/dc_island.c
$T/isl ../../orig/SLUS_218.46 $N $ST | cmp - $T/ref.txt || { echo "test_setpose: 0x5DF450 FAILED"; exit 1; }
CONTACT=1 $T/ref ../../orig/SLUS_218.46 1 1 > $T/c_ref.txt || true; grep -q "TRAP contact" $T/c_ref.txt || { echo "test_setpose: the contact entry is not seen"; exit 1; }
CONTACT=1 $T/isl ../../orig/SLUS_218.46 1 1 | cmp - $T/c_ref.txt || { echo "test_setpose: 0x5DF450 with an entry FAILED"; exit 1; }
sed 's/ + 0x60) > 0) return/ + 0x60) > 1) return/' src/platform/dc_island.c > $T/imut.c; cmp -s $T/imut.c src/platform/dc_island.c && { echo "test_setpose: control changes nothing"; exit 1; }
isl $T/imut $T/imut.c
if CONTACT=1 $T/imut ../../orig/SLUS_218.46 1 1 | cmp -s - $T/c_ref.txt; then echo "test_setpose: negative control passed: contact entry"; exit 1; fi
echo "test_setpose: 0x5DF450 equal, negative control (contact entry) FAILs as required"
# 0x5D1490 in one piece
isl() { $CXX -x c -c -o $1.o $2 && $CXX -Wl,--unresolved-symbols=ignore-all -Wl,--wrap=func_005D1490 -o $1 $T/h.o $T/m_*.o $1.o; }
isl $T/isl src/platform/dc_island.c
$T/isl ../../orig/SLUS_218.46 $N $ST | cmp - $T/ref.txt || { echo "test_setpose: 0x5D1490 FAILED"; exit 1; }
for e in CONTACT LOCKED QUEUE; do
  env $e=1 $T/ref ../../orig/SLUS_218.46 1 2 > $T/c_ref.txt || true; grep -q TRAP $T/c_ref.txt || { echo "test_setpose: $e is not seen"; exit 1; }
  { env $e=1 $T/isl ../../orig/SLUS_218.46 1 2 || true; } | cmp - $T/c_ref.txt || { echo "test_setpose: 0x5D1490 $e FAILED"; exit 1; }
done
for m in 's/ \& 12)) {$/ \& 4)) {/' 's/B(w + 0xC6) \&\& //' 's/if ((int32_t)W(w + 0x138) > 0) func_005E3A30/if (0) func_005E3A30/' 's/if ((int32_t)W(sim + 0x34) > 0) func_00637C50/if (0) func_00637C50/' 's/    if (W(b + 0x10) && !left) {/    if (!left) {/'; do
  sed "$m" src/platform/dc_island.c > $T/imut.c; cmp -s $T/imut.c src/platform/dc_island.c && { echo "test_setpose: control changes nothing: $m"; exit 1; }
  isl $T/imut $T/imut.c
  if timeout 300 $T/imut ../../orig/SLUS_218.46 $N $ST 2> /dev/null | cmp -s - $T/ref.txt; then echo "test_setpose: 0x5D1490 negative control passed: $m"; exit 1; fi
done
echo "test_setpose: 0x5D1490 equal, 5 negative controls FAIL as required"
neg() {   # neg NAME SED-EXPR
  sed "$2" src/platform/dc_proxy.c > $T/mut.c
  if cmp -s $T/mut.c src/platform/dc_proxy.c; then echo "test_setpose: control ($1) changes nothing"; exit 1; fi
  nat $T/mut $T/mut.c
  if timeout 300 $T/mut ../../orig/SLUS_218.46 $N $ST > $T/mut.txt && cmp -s $T/ref.txt $T/mut.txt; then echo "test_setpose: negative control passed: the test cannot see a wrong $1"; exit 1; fi
  echo "test_setpose: negative control ($1) FAILs as required"
}
neg "pose" 's/ || !ST_EQ(c->m, m)) {/) {/'
neg "state of the body" 's/ & ST_EQ(c->s, s) & / \& /'
neg "shape" 's/ & ST_EQ(c->sh, h);/;/'
neg "place in the broadphase" 's/const int same = st_keys(sap, a0, &c->k) & /const int same = /'
neg "world listener" 's/ | S32(w + 0x138)//'
neg "contact event" 's/ | S32(sim + 0x34)$//'
neg "island asleep" 's/^        || (ty == 6 && .*$//'
neg "type of motion" 's/if (ty - 6u > 1u || /if (/'
neg "place's fourth word" 's/ S32(a0 + 0x11C) = S32(a1 + 0x3C);//'
neg "centre's fourth word" 's/ S32(a0 + 0x13C) = 0; return 0;/ return 0;/'
