#!/bin/sh
# Host check of the native NN texture packet part (src/platform/dc_nntex.c) against the original binary: func_005242A0
# and func_0052AAC0 with their leaves = tools/bin2asm.py + tools/mips2c.py of SLUS_218.46 (needs ../../orig and the
# rabbitizer venv, as gamelink; game argmask rows). Negative controls must FAIL.
# usage (from ports/dreamcast): sh tests/asm_c/test_nntex.sh   (KEEP=1 keeps the dir)
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_nntex: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d build/test_nntex.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT   # on disk (/tmp is RAM)
# build/game/argmask_eff.txt rows of the closure (0x538270 takes a2 / a3 as 64-bit)
printf 'func_005242A0 8 8 0 -\nfunc_005245F0 2 0 0 -\nfunc_0052AAC0 8 8 0 -\nfunc_0052AE70 2 0 0 -\nfunc_00536CA0 0 4 0 - k\nfunc_00536CE0 0 0 1 -\nfunc_00537D40 4 0 1 -\nfunc_00538270 4 0 0 a2,a3 k\n' > $T/masks.txt
for a in 005242A0 0052AAC0 005245F0 0052AE70 00536CA0 00536CE0 00538270; do
  $PY tools/bin2asm.py $a > $T/a_$a.cpp
  MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $T/a_$a.cpp $T/m_$a.cpp
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' \
         -e '1i extern "C" unsigned char *h_frame(unsigned);' $T/m_$a.cpp
done
CF="-DGP_NO_REC -Isrc/platform -O1 -w -fno-pie -fno-strict-aliasing -ffp-contract=off"
H=""
for f in tests/asm_c/test_nntex.cpp $T/m_*.cpp; do o=$T/${f##*/}.o; g++ $CF -c -o $o $f; H="$H $o"; done
CXX="g++ $CF -no-pie -Wl,-Ttext-segment=0x58000000"
$CXX -o $T/t $H -x c src/platform/dc_nntex.c
$T/t
[ "$NEG" = 0 ] && exit 0
neg() {   # neg NAME SED-EXPR: the mutant must fail
  sed "$2" src/platform/dc_nntex.c > $T/mut.c
  if cmp -s src/platform/dc_nntex.c $T/mut.c; then echo "test_nntex: negative control ($1) did not apply"; exit 1; fi
  if $CXX -o $T/m $H -x c $T/mut.c && ! $T/m > $T/mut.out; then echo "test_nntex: negative control ($1) FAILs as required"
  else echo "test_nntex: negative control passed: the test cannot see a wrong $1"; exit 1; fi
}
neg "registers after a changed slot" 's/            if (!b) r = e;/            r = e;/'
neg "mip flag of the changed slot" 's/NX_W(e + 0x4C)/NX_W(t + id * 80u + 0x4C)/'
neg "fixed registers" 's/== 9 ? /== 10 ? /'
neg "upload condition" 's/if (cb \&\& NX_W(0x0089C964u) != id) {/if (cb) {/'
neg "failed upload" 's/if ((int32_t)v < 0) return v;/if ((int32_t)v < 0) return (uint32_t)-1;/'
neg "texture flush" 's/flush = v == 2;/flush = 0;/'
neg "packet index after the upload" 's/const uint32_t i0 = NX_W(NX_I), p0/const uint32_t i0 = NX_W(NX_I) \& 3, p0/'
neg "clamp shadow" 's/if ((c \& 0xA) || c != NX_W(0x0089C96Cu)) {/if (c != NX_W(0x0089C96Cu)) {/'
neg "clamp region high word" 's/hi = u >> 8 | /hi = /'
neg "TEX0 function bit" 's/if (f \& 0x10) x1h/if (f \& 0x20) x1h/'
neg "filter from the flags" 's/m == 4 ? 2u : m == 2 ? 1u : 3u/m == 4 ? 2u : 3u/'
neg "mip words kept" 's/if ((x0l \& 0x1C) \&\& /if (/'
neg "offset shadow" 's/if (!(u == NX_F(0x0089C974u) \&\& v == NX_F(0x0089C978u))) {/if (!(u == NX_F(0x0089C974u))) {/'
neg "environment matrix" 's/b ? 0x0076B9C0u : 0x0076B560u/0x0076B9C0u/'
neg "offset flag" 's/    if (!zero) NX_W(NX_D24) = 1;/    NX_W(NX_D24) = 1;/'
