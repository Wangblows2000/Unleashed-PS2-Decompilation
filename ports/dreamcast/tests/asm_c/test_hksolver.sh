#!/bin/sh
# Host check of Havok's constraint solver (src/game/asm_c/hk_solver_005B3F70.cpp) against the original 0x005B3F70 (bin2asm + mips2c)
# with its VU0 micro program (tools/vu0_extract.py + tools/vu1c.py --vu0): random schemas of every type, all memory compared.
# Negative controls must FAIL (another result, not a crash or a time-out).   usage (from ports/dreamcast): sh tests/asm_c/test_hksolver.sh [CALLS]
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}; N=${1:-60000}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_hksolver: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TMPDIR:-build}/test_hksolver.XXXXXX); trap '[ -n "$KEEP" ] || rm -rf $T' EXIT
printf '%s\n' 'func_005B3F70 8 8 0 -' 'func_005B6DE8 7 0 0 - k' 'func_005B6E50 8 8 0 -' 'func_005B2000 5 0 0 -' 'func_005B2278 5 0 0 -' 'func_005B2748 5 0 0 -' > $T/masks.txt
CXX="g++ -I$T -Isrc/platform -ffp-contract=off -O1 -w -fno-pie -no-pie -fno-strict-aliasing -frounding-math -Wl,-Ttext-segment=0x58000000"
for a in 005B3F70 005B6DE8; do
  $PY tools/bin2asm.py $a > $T/a.cpp; MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $T/a.cpp $T/m_$a.cpp
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' -e "s/func_005B3F70/orig_005B3F70/g" -e '1i extern "C" unsigned char *h_frame(unsigned);' $T/m_$a.cpp
  $CXX -c -o $T/m_$a.o $T/m_$a.cpp
done
python3 tools/vu0_extract.py $T/vu0 > /dev/null 2>&1; python3 tools/vu1c.py --vu0 --files 1 --chunks $T/vu0/chunks.json --out $T/vu0/gen > /dev/null 2>&1
for f in 00 tab; do $CXX -x c -c -o $T/vu0_$f.o $T/vu0/gen/vu0_gen_$f.c; done
$CXX -c -o $T/h.o tests/asm_c/test_hksolver.cpp
S=src/game/asm_c/hk_solver_005B3F70.cpp
# its step block's address goes to the called functions: static, below 4 GB
build() { sed 's/^    step st;/    static step st;/' $1 > $T/n.cpp; $CXX $GCOV -c -o $T/n.o $T/n.cpp && $CXX $GCOV -o $2 $T/*.o -lm; }
build $S $T/x; $T/x ../../orig/SLUS_218.46 $N
[ -z "$CALLS" ] || for f in $CALLS; do $T/x ../../orig/SLUS_218.46 $f; done   # recorded ones (absolute paths)
[ -z "$NONEG" ] || exit 0
neg() {   # neg NAME SED-EXPR
  sed "$2" $S > $T/mut.cpp; if cmp -s $S $T/mut.cpp; then echo "test_hksolver: control ($1) changes nothing"; exit 1; fi
  build $T/mut.cpp $T/mut || { echo "test_hksolver: control ($1) does not compile"; exit 1; }; rc=0; timeout 600 $T/mut ../../orig/SLUS_218.46 $N > $T/mut.out 2>&1 || rc=$?
  if [ $rc = 0 ]; then echo "test_hksolver: negative control passed: the test cannot see a wrong $1"; exit 1; fi
  if [ $rc != 1 ]; then echo "test_hksolver: control ($1) ends with $rc: nothing shown"; exit 1; fi
  echo "test_hksolver: negative control ($1) FAILs as required"
}
neg "contact that pulls" 's/^        if (!neg(r0)) pushm/        if (1) pushm/'
neg "end of a contact run" 's/while (ty == 0xF)/while (ty == 0xF || ty == 5)/'
neg "impulse left for the next micro start" 's/t\[0\] = t\[0\] + r0; /t[0] = r0; /'
neg "vf15 kept between two steps" 's/^    pend pd; memcpy(pd.r, dc_vu0_vf\[15\], 16);/    pend pd; memset(pd.r, 0, 16);/'
neg "vf15 after the angular row" 's/pd.r\[1\] = pd.r\[3\]; //'
neg "body that is its own partner" 's/if (__builtin_expect(A == B, 0)) { memcpy(one, A, sizeof one); A = one; }/if (0) { memcpy(one, A, sizeof one); A = one; }/'
neg "order of two factors" 's/add(w, (ld(v) \* ld(s)) \* i); add(w, (ld(v) \* ld(s)) \* i); add(w, (ld(v) \* ld(s)) \* i); skip/add(w, ld(v) * (ld(s) * i)); add(w, ld(v) * (ld(s) * i)); add(w, ld(v) * (ld(s) * i)); skip/'
neg "sum order of a rest" 's/return ((rhs - v.x) - v.y) - v.z;/return ((rhs - v.z) - v.y) - v.x;/'
neg "off-diagonal mass" 's/return (0.0f + p \* o) + s\[23\] \* q;/return (0.0f + p * s[23]) + o * q;/'
neg "second of two contacts alone" 's/else if (!neg(q1)) { push/else if (0) { push/'
neg "first of two contacts after the second" 's/else if (!neg(p1)) { push/else if (0) { push/'
neg "friction circle" 's/if (!neg(l - m \* m)) {/if (l > m) {/'
neg "0 / 0 of a still body" 's/if (__builtin_expect(zero(b), 0)) return/if (0) return/'
neg "scale left in the element" 's/^    e\[0\] = m;$/    e[0] = 1.0f;/'
neg "turning friction outside the square sum" 's/z = z \* s\[34\];/;/'
neg "second limit" 's/< 0.0f) { const f32 i = d \* s\[7\]/> 0.0f) { const f32 i = d * s[7]/'
neg "first pass of a motor" 's/^            st.first = 0.0f;$//'
neg "largest impulse of a contact" 's/if (m < h + i) i = m - h;//'
neg "surface velocity" 's/st.acc\[1\] = P(B);/st.acc[1] = st.acc[0];/'
neg "B read again after the surface velocity" 's/SAME(); s += 8; break;/s += 8; break;/'
neg "ones for the chain functions" 's/v\[2\] = v\[3\] = 1.0f;/v[2] = v[3] = 2.0f;/'
neg "speed limit" 's/fabsf(ly) < lim\[1\]/1/'
neg "rest of a body" 's/l\[k\] = w\[k\] = 0.0f;/l[k] = 0.0f;/'
neg "gravity of the next step" 's/t == 0 ? grav :/t == 2 ? grav :/'
neg "scale of the last step" 's/ \* scale\[k\]; sw/; sw/'
