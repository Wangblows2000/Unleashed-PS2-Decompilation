#!/bin/bash
# tests/vu1/stripbreak.sh NAME : a deliberately broken copy of src/platform in build-vu1/sb/src_NAME, for the tests that must show it
#   attr   the strips' v, red, green, blue and fog each off       SBSRC=... SBCMP=... tests/vu1/stripbench.sh: a count for each
#   watch  UNPACKs to 1008-1015 not watched                       make -f tests/vu1/sd.mk kgenwatch VU1_SRC=... FAIL; stripbench on *_em_ml: u, v
#   guard  a guard band qword changed without an init not seen    stripbench on *_ml: pixels (back faces drawn)
#   cap2   the second layer (404d6534) with the first one's caps and light colours    stripbench on mesh_corpus.py --state 3: another alpha and green in the second layer
#   q      every second layer refused, before the first one is drawn: stripbench on mesh_corpus.py --state 3 must PASS with SBFLAGS=-DSB_REFUSED (nothing drawn twice)
#   late   the same for the rigid ones, refused after the first one (--state 0x2001 / 0x2003)    FAIL: strips with one layer
#   part   rigid two-layer runs of one batch, the first of the mesh; the program does the rest: stripbench on mesh_corpus.py --state 0x2001 / 0x2003 must PASS with SBFLAGS=-DSB_REFUSED
#          (its registers after a native batch: with the first layer's uv matrix left in VF28-31 another u in the second layer)
#   depth  a second layer must write the depth: stripbench on mesh_corpus.py --state 1 with DarkGaia1 / 2: batches refused, FAIL
#   slice  slices of at most 60 vertices (dc_strip.c SLICE_V): stripbench on every two-layer corpus must PASS
#   early  every run of a skinned two-layer mesh ends after two batches (as at the near plane): stripbench on mesh_corpus.py --state 3 must PASS with SBFLAGS=-DSB_REFUSED
#   vcol   a skinned mesh's vertex colours (flags 0x12, 0x32) with 8 / 255 of green changed    stripbench on mesh_corpus.py --flags 0x12,0x32: green
#   nlayer a skinned batch at the near plane: another triangle dropped in the second layer      stripbench on mesh_corpus.py --state 1 --bones-seed 7 --dist 0.6: strips with one layer
#   nstart the same: its strips' starts forgotten                stripbench on mesh_corpus.py --flags 0x11,0x31 --bones-seed 7 --dist 0.6: pixels
#   nturn  the same: its odd triangles not turned                the same corpus through vmc_cull.py: pixels
#   euv    the environment map's v of a skinned mesh 0.05 off    stripbench on mesh_corpus.py --state 0x10 --flags 0x31 --bones-seed 7: v
#   escale the programs without the clip library with unit normals    the same with --state 0x2010 (0x2000) --bones-scale 3: u, v, colours
set -e
cd "$(dirname "$0")/../.."
D=build-vu1/sb/src_$1; rm -rf $D; mkdir -p $D; cp src/platform/*.[chS] $D/ 2>/dev/null || cp src/platform/*.[ch] $D/
e() { local n=$1; shift; local c=$(md5sum < $D/$n); sed -i "$@" $D/$n; [ "$c" != "$(md5sum < $D/$n)" ] || { echo "stripbreak: $n: nothing to break"; exit 1; }; }
case $1 in
attr) e dc_strip.c 's/c->vb = S.uv\[3\] \* k->va + k->vb;/c->vb = S.uv[3] * k->va + k->vb + 0.05f;/'
      e dc_strip.c 's/f24\[3\]) \* 16777216.0f - 4096.0f;/f24[3] - 20.0f) * 16777216.0f - 4096.0f;/'
      e dc_strip.c 's/(j < 3 ? 0x1p23f : 0x1p24f);/(j < 3 ? 0x1p23f : 0x1p24f) * (i == 0 ? 0.9f : i == 1 ? 0.8f : i == 2 ? 0.7f : 1.0f);/' ;;
watch) e dc_vu1.c 's/last >= 1008)/last >= 1016)/' ;;
guard) e dc_strip.c 's/ | (S.gz ^ (v)->mem\[506\].u\[2\]) | (S.gw ^ (v)->mem\[506\].u\[3\])//'
       e dc_vu1.c 's/(addr <= 511 \&\& last >= 506) || (addr <= 731/(addr <= 511 \&\& last >= 508) || (addr <= 731/' ;;   # (dc_vu1.c watches it too)
cap2) e dc_strip.c 's/m\[two ? 503 : 499\]/m[499]/g'
      e dc_strip.c 's/m\[two ? 500 : 496\]/m[496]/' ;;
q) e dc_strip.c 's/ | (uint32_t)!lights(v, 1)) { ST/ | 1u) { ST/' ;;
late) e dc_strip.c 's/    layer(v, 1);$/    if (c) { v->tpc = pc; return 0; }\n&/' ;;
part) e dc_strip.c 's/^    if (!two_ok(v, env == 0)) return 0;$/    if ((v->tpc \& 0x7FF) != 36 || !two_ok(v, env == 0)) return 0;/'
        e dc_strip.c 's/nb = slice(&b->ns, sizeof \*b \/ 4, nt - done);/nb = 1;/'
      e dc_strip.c 's/^    } while (c == nb \&\& done < nt);$/    } while (0);/' ;;
depth) e dc_vu1_ta.h 's/~(uint32_t)(zbuf\[0\] >> 32)/~(uint32_t)((zbuf[0] | zbuf[1]) >> 32)/' ;;
slice) e dc_strip.c 's/SLICE_V = (8 \* 128 - 16 - SLICE_X) \/ 2/SLICE_V = 60/'
       e dc_strip.c 's/enum { MOST = 304 };/enum { MOST = 60 };/' ;;
early) e dc_strip.c '/^NI uint32_t skin_two/,/^}/s/^        const uint32_t n = ns\[i\] >> 26, x1 = /        if (i == 2) break;\n&/' ;;
vcol) e dc_strip.c 's/\*q = (dc_nm1_sk_col(s) & cm) | cc;/*q = ((dc_nm1_sk_col(s) \& cm) | cc) ^ 0x800;/' ;;
nlayer) e dc_strip.c 's/m = skin_keep(o2, dr, /m = skin_keep(o2, dr \& (dr - 1) ? dr \& (dr - 1) : dr, /' ;;
nstart) e dc_strip.c 's/ & ~(starts >> 1 | starts >> 2);       \/\* (n <= 26/;       \/* (n <= 26/' ;;
nturn) e dc_strip.c 's/t = odd & (i - /t = 0 \& (i - /' ;;
euv) e dc_strip.c '/KE.L = SE.L;$/,/^    }$/s/uv\[3\] = k->vb/uv[3] = 0.05f + k->vb/' ;;
escale) e dc_strip.c 's/nc ? 2 : 1/1/' ;;
*) echo "stripbreak: attr, watch, guard, cap2, q, late, part, slice, depth, early, vcol, nlayer, nstart, nturn, euv or escale"; exit 1 ;;
esac
echo $D
