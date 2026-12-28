#!/bin/sh
# Host check of the noted proxy moves (src/platform/dc_proxy.c): the same random script on the translated originals of
# SLUS_218.46 and on the natives under ld --wrap, equal output line by line (tests/asm_c/test_proxy.cpp). Negative
# controls: each rule taken out must give another output.
# usage (from ports/dreamcast): sh tests/asm_c/test_proxy.sh [SEEDS [STEPS]]   (QUICK=1: one control only)
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}; N=${1:-600}; ST=${2:-60}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_proxy: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TMPDIR:-build}/test_proxy.XXXXXX); trap '[ -n "$KEEP" ] || rm -rf $T' EXIT
FNS="005DAE10 005DAD30 005D9080 005DA130 005D95D0 005D97D0 005D9420 005838C0 00583840 00583770 005E0660 005E0730 005E08B0 005E08A0 005DAA10 005DAAB0 005DAC00 005DABF0 005D84C0 005D85B0 006093C0
 0060A860 006090A0 00609120 006091A0 00609290 005484A0 005483E0 00549170 00549080 00549380 005495C0 005496A0 005491B0
 005497C0 00686360 00611EC0 00587280 00587470 001F3360 001F3260 001F32E0 001F30B0 001EF830 001FF1D0 001FF6F0 001FF5E0 001FF6B0 0060D270 0060D610 0060D930
 0060C890 0060CB60 0060CDF0 0060CA10 0060CCC0
 001FAF80 001FBF60 001EFD40 005EE5C0 005EE930 005EE440 0060D030 005D9570 005D99C0 005D8460 005A9130 0060F360
 001F2890 001F1180 0016F6D0 001F9670 001F11E0 001F12D0 000DB420 005F37A0 005DA530 005DA5A0 00587E00 00592BF0 00592350 00630DD0 00630BB0 00631CE0 00630FE0 0062F5E0 0059FF00 0059F660 001F9760 00517FD0 005A87D0"
: > $T/proxy_fns.h
# the pair hash of func_005838C0 passes 64-bit keys (tools/argmask.py columns 5 and 6)
printf '%s\n' 'func_005495C0 2 0 0 a1' 'func_005496A0 8 8 0 a1,a2' 'func_00686360 2 0 0 a0,a1 w' > $T/masks.txt; export MIPS2C_MASKS=$PWD/$T/masks.txt; case $T in /*) export MIPS2C_MASKS=$T/masks.txt;; esac
CXX="g++ -O1 -w -fno-pie -no-pie -fno-strict-aliasing -Wl,-Ttext-segment=0x58000000"
for a in $FNS; do
  $PY tools/bin2asm.py $a > $T/a_$a.cpp
  MIPS2C_TRACE=0 python3 tools/mips2c.py $T/a_$a.cpp $T/m_$a.cpp
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' \
         -e '1i extern "C" unsigned char *h_frame(unsigned);' $T/m_$a.cpp
  echo "X($a)" >> $T/proxy_fns.h
  $CXX -c -o $T/m_$a.o $T/m_$a.cpp
done
$CXX -I$T -c -o $T/h.o tests/asm_c/test_proxy.cpp
$CXX -o $T/ref $T/h.o $T/m_*.o
W=""; for f in $(grep -oE "PX_(ANY|EDIT|BODY|HEAR)\(func_\w+\)" src/platform/dc_proxy.c | grep -oE "func_\w+") func_005DA130 func_005DAE10 func_005DAD30 \
  func_006093C0 func_0060A860 func_00611EC0 func_00587280 func_001EF830 func_001FF1D0 func_001F3260 func_001F2890 func_00630FE0 func_0062F5E0 func_0060C890 func_0060CB60; do W="$W -Wl,--wrap=$f"; done
$CXX -x c -ffunction-sections -fdata-sections -c -o $T/gf.o src/platform/dc_gamefast.c
# the native tree walks stand in for the translated ones, like the rest, through --wrap
mkdir $T/w; for f in 00630FE0 0062F5E0; do $CXX "-DRMEMO_LOCK()=" "-DRMEMO_UNLOCK()=" -Dfunc_$f=__wrap_func_$f -c -o $T/w/$f.o src/game/asm_c/mopp_*_$f.cpp; done
new() { $CXX -x c -c -o $1.o $2 && $CXX -Wl,--gc-sections -Wl,--unresolved-symbols=ignore-all $W -o $1 $T/h.o $T/m_*.o $T/w/*.o $1.o ${3:-$T/gf.o}; }
new $T/nat src/platform/dc_proxy.c
$T/ref ../../orig/SLUS_218.46 $N $ST > $T/ref.txt
$T/nat ../../orig/SLUS_218.46 $N $ST > $T/nat.txt
cmp $T/ref.txt $T/nat.txt || { diff $T/ref.txt $T/nat.txt | head -8; echo "test_proxy: FAILED"; exit 1; }
echo "test_proxy: $(wc -l < $T/ref.txt) casts and rays of $N worlds equal"
# how often each way was taken: the short way, the trips after all, the way back to W, moves made for another access
sed -e 's/^static uint32_t px_set;.*/&\nunsigned long px_c[5]; __attribute__((destructor)) static void px_say(void) { extern int dprintf(int, const char *, ...); dprintf(2, "short %lu trips %lu back %lu forced %lu still %lu\\n", px_c[0], px_c[1], px_c[2], px_c[3], px_c[4]); }/' \
    -e 's/^        px.n = 0;$/        px.n = 0; px_c[0]++;/' -e 's/^trips:$/trips: px_c[1]++;/' -e 's/^    px_move(ph, wb);/    px_c[2]++; px_move(ph, wb);/' \
    -e 's/^        if (px_at(a0, sap, &k)) { /& px_c[4]++; /' -e 's/^    if (!ph) return;/    if (!ph) return; px_c[3]++;/' src/platform/dc_proxy.c > $T/cov.c
new $T/cov $T/cov.c
$T/cov ../../orig/SLUS_218.46 $N $ST 2> $T/cov.txt > /dev/null; echo "test_proxy: $(tail -1 $T/cov.txt)"
awk '/^short/ { exit !($2 > 1000 && $4 > 100 && $6 > 20 && $8 > 100 && $10 > 1000) }' $T/cov.txt || { echo "test_proxy: a way is not tested"; exit 1; }
$T/ref ../../orig/SLUS_218.46 $((N / 8)) $ST > $T/ref8.txt
neg() {   # neg NAME SED-EXPR [FILE]
  f=${3:-dc_proxy}; sed "$2" src/platform/$f.c > $T/mut.c
  if cmp -s $T/mut.c src/platform/$f.c; then echo "test_proxy: control ($1) changes nothing"; exit 1; fi
  if [ $f = dc_proxy ]; then new $T/mut $T/mut.c; else $CXX -x c -ffunction-sections -fdata-sections -c -o $T/gfm.o $T/mut.c; new $T/mut src/platform/dc_proxy.c $T/gfm.o; fi
  for n in $((N / 8)) $N; do   # most show in the first worlds
    [ $n = $N ] && r=$T/ref.txt || r=$T/ref8.txt; rc=0; timeout 1200 $T/mut ../../orig/SLUS_218.46 $n $ST > $T/mut.txt 2>/dev/null || rc=$?
    if [ $rc = 124 ]; then echo "test_proxy: control ($1) ran out of time: nothing shown"; exit 1; fi
    if [ $rc = 0 ] && cmp -s $r $T/mut.txt; then [ $n != $N ] || { echo "test_proxy: negative control passed: the test cannot see a wrong $1"; exit 1; }; else break; fi
  done
  if [ $rc = 0 ]; then echo "test_proxy: negative control ($1) FAILs as required"; else echo "test_proxy: negative control ($1) FAILs as required (ends with rc $rc)"; fi
}
neg "triangle in the ray box" 's/ \&\& !rb_tri_miss(rb.t + rb.m\[m\].first + k, p, q)) return 0;/ \&\& 0) return 0;/' dc_gamefast
[ -z "$QUICK" ] || { echo "test_proxy: QUICK: no more controls"; exit 0; }
neg "ray that sees the proxy between move and cast" 's/^    dc_px_flush();$/    ;/'
neg "moved body that collides with the proxy" 's/ px_layers(S32(c + 0x1C)) || / /'
neg "order of the pairs made" 's/^        const uint32_t r = px_made(.*$/        const uint32_t r = 1;/'
neg "direction below" 's/0xFFFFu - e->sh\[i\]/(uint32_t)e->sh[i]/'
neg "last axis" 's/for (int32_t i = 2; i >= 0; i--)/for (int32_t i = 0; i < 3; i++)/'
neg "order of the pairs ended" 's/ : px_ended(&e\[i\], &px.k\[0\]);/ : i;/'
neg "pair met by some places only" 's/return c == 0 ? 0 : c == px.n ? 1 : -1;/return c != 0;/'
neg "new pair that a noted place meets" 's/if (px_in(q) != 0) { bad = 1; break; }//'
neg "kept pair not at the new place" 's/ || (in \&\& !px_meets(&e\[i\], &nk))//'
neg "agent that keeps a state" 's/ || !PX_IS(S32(S32(S32(l)) + 0x1C), func_0055F450, 0x0055F450u)) return 0;/) return 0;/'
neg "phantom with listeners on the way" 's/if (px_meets(&e, k)) return 1;//'
neg "pair with another phantom" 's/(S32(S32(l + 4) + 0x18) \& 0xFFu) != 1 || //'
neg "place of the proxy after another phantom's move" 's/ == PX_VT \&\& !dc_px_on) {/ == PX_VT) {/'
neg "still phantom by its lower edges alone" 's/ | (uint32_t)(e.k.hi\[i\] ^ k->hi\[i\])//'
neg "still phantom with trips noted" 's/ || dc_px_on == ph || (S32/ || (S32/'
neg "side of equal keys" 's/^        px_ties(sap, ph, &wk, &nk);//'
neg "body that comes to a key of the parked proxy" 's/^    if (t) dc_px_flush();//'
neg "other access" 's/{ if (dc_px_on) dc_px_flush(); return __real_/{ return __real_/'
THRU='#define PX_THRU(f) uint32_t __real_##f(GF_ARGS); uint32_t __wrap_##f(GF_ARGS) { return __real_##f(GF_PASS); }\n'
neg "layer set between move and cast" "s/^PX_ANY(func_001FAF80)\$/${THRU}PX_THRU(func_001FAF80)/; s/^PX_BODY(func_001FBF60) PX_BODY(func_001EFD40)\$/PX_THRU(func_001FBF60) PX_THRU(func_001EFD40)/"
neg "layer set by func_001EFD40 alone" "s/^PX_BODY(func_001FBF60) PX_BODY(func_001EFD40)\$/${THRU}PX_BODY(func_001FBF60) PX_THRU(func_001EFD40)/"
neg "world gone under the noted moves" 's/^    if (S32(ph) != PX_VT .*$//'
neg "marks kept over an added or removed handle" 's/^#define PX_EDIT(f) .*/#define PX_EDIT(f) PX_ZERO(f, dc_px_sap2)/; s/^uint32_t dc_px_lw;/uint32_t dc_px_sap2, dc_px_lw;/'
neg "phantom that gets a listener later" 's/^PX_HEAR(func_005DA530)$/PX_ANY(func_005DA530)/'
neg "phantom that lost its listener" 's/if (S32(px.ls\[i\] + 0x84)) px.ls/if (i) px.ls/'
neg "marks kept over a moved handle" 's/^    dc_sw_key = 0;   .*$//' dc_gamefast
