#!/bin/sh
# quad_eq.c against the sources, then against broken copies of them (each must fail).  usage (port root): tests/vu1/quad_eq.sh [DIR of vu1_gen_*.o, host]
set -e
cd "$(dirname "$0")/../.."
O=${1:-build-vu1/obj}; mkdir -p build; T=$(mktemp -d build/quad_eq.XXXXXX); trap 'rm -rf $T' EXIT
F="gcc -O1 -ffp-contract=off -fno-strict-aliasing -frounding-math -w -DDC_VU1_NO_TRACE -I$T -Isrc/platform -Isrc/pvr -Isrc"
{ echo '#include <stdint.h>'; echo 'enum { TA_OP = 0, TA_PT = 1, TA_TR = 2 };'; printf '#define ta_%s ta_hot.%s\n' less less cnt cnt wp wp; echo 'extern struct { uint32_t *wp[3], cnt[3], free, used, *we[3], less[3], lim, pass; } ta_hot; extern uint32_t ta_farn[3]; extern uint16_t ta_farr[3][128][2];'; sed -n '/^#define TA_FAR_/p;/^static inline void ta_far_add/,/^}/p;/^static inline void ta_far(/,/^}/p' src/pvr/pvr_ta.h; } > $T/pvr_ta.h
$F -Ddc_vu1n_run_room=no_room -Ddc_vu1n_run_open=no_open -c src/platform/dc_vu1_native.c -o $T/dc_n.o
for f in dc_vu1_native2 dc_sd; do $F -c src/platform/$f.c -o $T/dc_$f.o; done; $F -DTA_STUB_CH=9 -c tests/vu1/ta_stub.c -o $T/dc_stub.o
run() { $F "-DVU1_C=\"$1\"" tests/vu1/quad_eq.c $2 $T/dc_*.o $O/vu1_gen_*.o -lm -o $T/t && timeout 300 $T/t $3; }
run $PWD/src/platform/dc_vu1.c src/platform/dc_quad.c 6000
N=0
neg() {    # neg NAME FILE SED
  sed "$3" src/platform/$2 > $T/$2
  if cmp -s src/platform/$2 $T/$2; then echo "quad_eq: control '$1' did not apply"; exit 1; fi
  V=$PWD/src/platform/dc_vu1.c; Q=src/platform/dc_quad.c; case $2 in dc_quad.c) Q=$T/$2;; *) V=$PWD/$T/$2;; esac
  if run $V $Q 1500 > $T/log 2>&1; then echo "quad_eq: control '$1' passes: the test does not see it"; N=1; else echo "quad_eq: control '$1' fails as it must"; fi; }
neg "the depth step taken for written" dc_quad.c 's/k->npos = (uint32_t)nv;/k->own = 1; &/'
neg "cut to 1/16" dc_quad.c 's/(float)(int32_t)(x\[i\] \* 16.0f)/(x[i] * 16.0f)/'
neg "fog" dc_quad.c 's/f24\[3\] + f25\[3\] \* q\[i\]/f24[3]/'
neg "texture offset" dc_quad.c 's/s \* f25\[0\] + f24\[0\]/s * f25[0]/'
neg "back faces" dc_quad.c 's/if (b2 | b3)/if (0)/'
neg "chunk end" dc_quad.c 's/const int cross = .*;/const int cross = 0;/'
neg "outside" dc_quad.c 's/if (o) {/if (o || i0++ % 9 == 0) {/;s/uint32_t o = 15;/uint32_t o = 15; static int i0;/'
neg "cut: z a constant on the near plane" dc_quad.c 's/if (!k) { e->w = lo;/& e->z = 1.0f;/'
neg "cut: fog" dc_quad.c 's/clampf(lo < v->w ? fg\[0\] + fg\[4\]/clampf(lo < v->w ? fg[0] + 9 + fg[4]/'
neg "cut: back faces" dc_quad.c 's/(h ? -side : side)/side/'
neg "cut: the window" dc_quad.c 's/k < 5 \&\& n/k < 1 \&\& n/'
neg "cut: all beyond an edge" dc_quad.c 's/if (i == 4) return 0;/if (i >= 2) return 0;/;s/while (i < 4 \&\& !(cut_d/while (i < 2 \&\& !(cut_d/'
neg "side: any corner" dc_quad.c 's/side \&= o;/side = far;/'
neg "cut: colour" dc_quad.c 's/e->c\[l\] = f->c\[l\] + (g->c\[l\] - f->c\[l\]) \* u/e->c[l] = f->c[l]/'
neg "node packet: facing" dc_quad.c 's/if (bad | (uint32_t)(c2 >= __FLT_MIN__) | (uint32_t)(c3 >= __FLT_MIN__))/if (bad)/'
neg "node packet: chunk end" dc_quad.c 's/const int over = .*;/const int over = 0;/'
neg "node packet: texture offset" dc_quad.c 's/(uv\[4 + h\] + d\[1\])/uv[4 + h]/'
neg "node packet: outside" dc_quad.c 's/if (o) { dc_quad_stats.out++; continue; }/if (o || j % 9 == 4) { dc_quad_stats.out++; continue; }/'
neg "node packet: the last matrix" dc_vu1.c 's/put_const(508, last, 4);/put_const(508, w + DC_QUADS_HEAD, 4);/'
neg "node packet: a quad cut" dc_quad.c 's/if (!quad_one(v, o + 28, (const float \*)o + 4)) return i;$/;/'
neg "TPC" dc_quad.c 's/v->tpc = 96;/v->tpc = 24;/'
neg "TOP" dc_vu1.c '/dc_quad_draw(&dc_vu1/,/^}/s/dc_vu1.tops = vif.tops_cur; //'
exit $N
