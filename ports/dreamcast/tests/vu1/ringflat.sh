#!/bin/sh
# Small rings as flat strips on the host (ringflat.c), then broken copies: each must FAIL.  usage (port root): sh tests/vu1/ringflat.sh
set -e
cd "$(dirname "$0")/../.."
T=$(mktemp -d ${TEST_TMP:-/dev/shm}/ringflat.XXXXXX); trap 'rm -rf "$T"' EXIT
P=src/platform
mk() { sed -n '/^NI uint32_t rings(/,/^}/p' $1/dc_strip.c > $T/strip_rings.inc; sed -n '/^void dc_gp_rings(/,/^}/p' $1/dc_gspacket.c > $T/gp_rings.inc
  gcc -O1 -w -no-pie -fno-strict-aliasing -I$T -I$1 -I$P -Isrc/pvr -Isrc tests/vu1/ringflat.c -lm -o $T/t; }
mk $P; $T/t
neg() {   # NAME FILE SED
  mkdir -p $T/m; for f in dc_strip.c dc_gspacket.c dc_ringflat.h; do cp $P/$f $T/m/$f; done
  sed "$3" $P/$2 > $T/m/$2
  if cmp -s $P/$2 $T/m/$2; then echo "ringflat: control '$1' did not apply"; exit 1; fi
  mk $T/m
  timeout 60 $T/t > $T/log 2>&1 || true
  if ! grep -q '^ringflat: FAIL' $T/log; then echo "ringflat: control '$1': the test does not see it"; tail -3 $T/log; exit 1; fi; echo "ringflat: control '$1' fails as it must"; }
H=dc_ringflat.h
neg "own place in the picture" $H 's/s->ex\[k\] - cx \* s->ew\[k\]/s->ex[k]/'
neg "seen from behind" $H 's/< 0.0f ? -1.0f : 1.0f;    /< 0.0f ? 1.0f : 1.0f;    /'
neg "the tube's width" $H 's/s->sx = RF_TUBE/s->sx = 3.0f * RF_TUBE/'
neg "outline across the tangent" $H 's/ox\[k\] = nx/ox[k] = ny/'
neg "strip's end" $H 's/k == RF_CORNERS ? 0xF0000000u/k == 7 ? 0xF0000000u/'
neg "oval" $H 's/if (!(rf_abs(ex - ey) < 0.02f \* ex)) return 0;//'
neg "all the way round" $H 's/if (all != 255) return 0;//'
neg "another model at its place" $H 's/ \&\& m->nv == h->nv.*h->grid\[3\])/)/'
neg "colour of a side" $H 's/(k + 4 \* i) \& 7/k/'
neg "chunk's end" dc_strip.c 's/for (uint32_t j = 8 \* (RF_ENT - left); j; j--) \*o++ = \*f++;/f = NE; &/'
neg "near limit" dc_strip.c 's/if (!((w0 > S.r->lo) \& (w1 < S.r->hi))) return 0;/if (!(w1 < S.r->hi)) return 0;/'
neg "far limit" dc_strip.c 's/if (!((w0 > S.r->lo) \& (w1 < S.r->hi))) return 0;/if (!(w0 > S.r->lo)) return 0;/'
neg "side towards the eye" dc_strip.c 's/M\[11\] > 0.0f ? i + 1 : i/M[11] < 0.0f ? i + 1 : i/'
neg "culling" dc_strip.c 's/    r->cull = cull;//'
neg "ring's scale" dc_gspacket.c 's/\* r\[j\];/* r[j] * 1.001f;/'
neg "more than a tag holds" dc_gspacket.c 's/        n -= k;/        n = 0;/'
