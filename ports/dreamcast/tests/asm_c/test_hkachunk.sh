#!/bin/sh
# Host check of the decoded animation blocks kept between updates (src/platform/dc_hkachunk.c): sampleTracks 0x540010 and
# its decoder = tools/bin2asm.py + tools/mips2c.py of SLUS_218.46 (needs ../../orig and the rabbitizer venv, as gamelink),
# without a cache against the same with the native one (tests/asm_c/test_hkachunk.cpp).
# Every block decoded there: the native 0x53FA20 beside the original, values (sign of zero aside) and VU0 registers.
# Negative controls must FAIL.  usage (from ports/dreamcast): sh tests/asm_c/test_hkachunk.sh   (KEEP=1 keeps the dir)
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_hkachunk: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
TD=${TD:-build}; mkdir -p $TD; T=$(mktemp -d $TD/test_hkachunk.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT   # on disk (/tmp is RAM)
CXX="g++ -O1 -w -fno-pie -no-pie -fno-strict-aliasing -ffp-contract=off -Wl,-Ttext-segment=0x58000000"
for a in 00540010 0053F1A0 0053F2A0 0053FE40 0053FD00 0053FA20 00546F70 005465C0 005469F0 00547380 005470A0; do
  $PY tools/bin2asm.py $a > $T/a_$a.cpp
  MIPS2C_TRACE=0 python3 tools/mips2c.py $T/a_$a.cpp $T/m_$a.cpp
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' \
         -e '1i extern "C" unsigned char *h_frame(unsigned);' $T/m_$a.cpp
  [ $a = 0053FD00 ] && sed -i 's/func_0053FA20/h_decoder/g' $T/m_$a.cpp   # test_hkachunk.cpp: the original, or both compared
  $CXX -c -o $T/m_$a.o $T/m_$a.cpp
done
$CXX -c -o $T/h.o tests/asm_c/test_hkachunk.cpp
W="-Wl,--wrap=func_0053FE40 -Wl,--wrap=func_0053FD00 -Wl,--defsym=__real_func_00540010=func_00540010 -Wl,--defsym=__real_func_0053FA20=h_real"
build() { $CXX $W -o $2 $T/h.o $T/m_*.o -x c $1; }   # build SOURCE OUT
build src/platform/dc_hkachunk.c $T/t
$T/t
neg() {   # neg NAME SED-EXPR: the mutant must fail
  sed "$2" src/platform/dc_hkachunk.c > $T/mut.c
  if cmp -s src/platform/dc_hkachunk.c $T/mut.c; then echo "test_hkachunk: negative control ($1) did not apply"; exit 1; fi
  if build $T/mut.c $T/m && ! $T/m > $T/mut.out; then echo "test_hkachunk: negative control ($1) FAILs as required"
  else echo "test_hkachunk: negative control passed: the test cannot see a wrong $1"; exit 1; fi
}
neg "no compare on a hit (free alone)" 's/if (hc_src(e->src, src) | kd) {/if (0) {/'
neg "animation words not compared" 's/if (hc_src(e->src, src) | kd) {/if (hc_src(e->src, src)) {/'
neg "block source not compared" 's/if (hc_src(e->src, src) | kd) {/if (kd) {/'
neg "overwritten blocks kept" 's/hc_pos < e->off + e->size) e->size = 0;/0) e->size = 0;/'
neg "VU0 registers" 's/if (e->vu) { memcpy(dc_vu0_vf\[7\]/if (0) { memcpy(dc_vu0_vf[7]/'
neg "VU0 registers untouched" 's/    if (!e->vu) memcpy(dc_vu0_vf\[7\], w0, 8);//'
neg "rotation's w" 's/qw = qw <= 0.0f ? -l : l;/qw = l;/'
neg "last frame" 's/i = (uint32_t)a - 1u; else/i = (uint32_t)a - 1u, f1 = 0.0f; else/'
neg "never kept" 's/e->size = size; dc_hkachunk_live = 1;/dc_hkachunk_live = 1;/'
neg "decoder: code of zero" 's/if (fill == 1u << m) fill--;//'
neg "decoder: padding codes" 's/all = m == 8 ? cnt : (left << 3) \/ m;/all = cnt;/'
neg "decoder: w of the 8-bit path" 's/c3 = (1.0f + c) - 1.0f;/c3 = c;/'
neg "decoder: level's first value" 's/\*q = HC_P2(\*l++, -0.5f, h); g++;/*q = HC_P2(*l++, -0.25f, h); g++;/'
neg "decoder: level's last value" 's/    q\[1\] = \*g + v;/    q[1] = *g;/'
neg "decoder: rounding of 0.625" 's/a = d0 + 0.625f \* d2;/a = __builtin_fmaf(0.625f, d2, d0);/'
neg "decoder: VU0 registers" 's/last = cnt; }/last = 4; }/'
neg "decoder: fills over the next codes" 's/if (b \&\& over) return ~0u;//'
