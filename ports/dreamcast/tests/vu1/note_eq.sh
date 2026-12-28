#!/bin/sh
# note_eq.c against the sources, then, with `controls`, against broken copies of them (each must fail).  usage (port root): tests/vu1/note_eq.sh SLUS_218.46 [DIR of vu1_gen_*.o, host] [controls]
set -e
cd "$(dirname "$0")/../.."
E=$1; O=${2:-build-vu1/obj}; mkdir -p build; T=$(mktemp -d build/note_eq.XXXXXX); trap 'rm -rf $T' EXIT
F="gcc -O1 -ffp-contract=off -frounding-math -w -DDC_VU1_NO_TRACE -Isrc/platform"
for f in dc_vu1_native dc_vu1_native2 dc_sd; do $F -c src/platform/$f.c -o $T/$f.o; done
part() {   # part DC_STRIP_C: its state, lights(), rows()
  { echo '#include "dc_strip.h"'; echo '#include "dc_nnmesh.h"'; echo '#include "dc_strip_s.h"'; echo 'enum { PVR_CULLING_NONE, PVR_CULLING_SMALL, PVR_CULLING_CCW, PVR_CULLING_CW };'; echo '#define ST(x) ((void)0)'; echo 'void dc_strip_f(const dc_strip_k_t *k, const uint32_t *r, uint32_t *d, const uint32_t *e) { } void dc_strip_n(const dc_strip_k_t *k, const uint32_t *r, uint32_t *d, const uint32_t *e) { }'
    sed -n '/^#define AI /,/^NI void range/p' "$1" | sed '$d;s/"+f"/"+x"/g'; cat tests/vu1/note_ref.h; } > $T/strip_part.h; }
run() { $F "-DVU1_C=\"$1\"" -I$T tests/vu1/note_eq.c $T/dc_*.o $O/vu1_gen_*.o -lm -o $T/t && timeout 1800 $T/t $E $2; }
part src/platform/dc_strip.c
run $PWD/src/platform/dc_vu1.c
[ "$3" = controls ] || exit 0
neg() {    # neg NAME FILE SED
  sed "$3" src/platform/$2 > $T/$2
  if cmp -s src/platform/$2 $T/$2; then echo "note_eq: control '$1' did not apply"; exit 1; fi
  V=$PWD/src/platform/dc_vu1.c; case $2 in dc_strip.c) part $T/dc_strip.c;; dc_vu1_native.c) $F -c $T/$2 -o $T/dc_vu1_native.o;; *) V=$PWD/$T/$2;; esac
  if run $V x > $T/log 2>&1; then echo "note_eq: control '$1' passes: the test does not see it"; tail -3 $T/log; N=1; else echo "note_eq: control '$1' fails as it must"; fi
  $F -c src/platform/dc_vu1_native.c -o $T/dc_vu1_native.o; part src/platform/dc_strip.c; }
N=0
neg "a change of a constant not marked" dc_vu1.c 's/dc_vu1_kgen++; dc_vu1_cnew = 1;/dc_vu1_kgen++;/;s/dc_vu1_cnew |= g;//'
neg "506-511 not watched" dc_vu1.c 's/(addr <= 511 \&\& last >= 496 \&\& !(addr >= 504 \&\& last <= 505))/(addr <= 503 \&\& last >= 496)/;s/HIT(506, 511)/0/'
neg "496-503 not watched" dc_vu1.c 's/(addr <= 511 \&\& last >= 496 \&\& !(addr >= 504 \&\& last <= 505))/(addr <= 511 \&\& last >= 506)/;s/HIT(496, 503)/0/'
neg "no old values kept" dc_vu1.c 's/if ((dc_vu1_noted != 0) & g)/if (0)/'
neg "old values out of order" dc_vu1.c 's/for (uint32_t i = un; i--;) {/for (uint32_t i = 0; i < un; i++) {/'
neg "no registers before MSCNT" dc_vu1.c 's/if (pc) NOTE_SYNC();/if (0) NOTE_SYNC();/;s/if (pc) NOTE_SYNC(); else/if (pc) dc_vu1_noted = 0; else/'
neg "a note survives another init" dc_vu1.c 's/else dc_vu1_noted = dc_vu1_cnew = 0;/else dc_vu1_cnew = 0;/'
neg "registers after strips" dc_vu1.c 's/if (pc != note_pc\[k\] \&\& k != 3 \&\& k != 5)/if (0)/'
neg "no registers before a handler" dc_vu1.c '/^static.* int sd_run_fp/,/^}/s/^    NOTE_SYNC();//'
neg "no registers before a plain UNPACK" dc_vu1.c 's/if (kc_hit(addr, last)) NOTE_SYNC();/;/'
neg "a program's second part not loaded" dc_vu1.c 's/if (n2 \&\& ((pm_n < 2) | (pm\[1\].idx != pq\[j\].idx2)))/if (0)/'
neg "221 not watched" dc_vu1.c 's/(addr <= 221 ||/(addr <= 220 ||/;s/HIT(218, 221)/HIT(218, 220)/'
neg "the environment map's fog registers" dc_vu1_native.c 's/fog = kind == 4 ? 28 : 24/fog = 24/'
neg "word 221 of the skinned ones with colours" dc_vu1.c 's/ & (uint32_t)(kind != 6)//'
neg "their batch entry" dc_vu1.c 's/34, 36, 23 }/34, 36, 24 }/'
neg "matrix rows" dc_strip.c 's/b = f\[1\] \* sy/b = f[1] * sx/'
neg "far limit" dc_strip.c 's/hi = m\[507\].f\[3\]/hi = m[506].f[3] * 2/'
neg "colour factors" dc_strip.c 's/c0\[12\] \* fa\[0\]/c0[12] * fc[0]/'
neg "lights of other constants taken" dc_strip.c 's/ | ((LS.gen ^ dc_vu1_kgen) \& DC_KGEN_LIT)//'
neg "a change of lights counted as one of the matrix" dc_vu1.c 's/(addr >= 508) & (uint32_t)(x <= 511) ? DC_KGEN_MAT/(addr >= 496) ? DC_KGEN_MAT/'
neg "alpha cap" dc_strip.c 's/capa = m\[two ? 503 : 499\].f\[2\]/capa = m[499].f[3]/'
neg "rows of changed constants" dc_strip.c 's/if (dc_vu1_cnew \&\& !(skin \&\& (fam .*TWO)))) return 0;//'
exit $N
