#!/bin/sh
# Host check of the occlusion test (src/platform/dc_occl.c) against rays (tests/asm_c/test_occl.c); then one fault for each of its rules: every one must show.
# usage (from ports/dreamcast): sh tests/asm_c/test_occl.sh   (NEG=0: without the faults)
set -e; ulimit -c 0
cd "$(dirname "$0")/../.."
T=$(mktemp -d "${TMPDIR:-/tmp}/occl.XXXXXX"); trap 'rm -rf $T' EXIT
mkdir -p $T/a/platform $T/a/pvr; cp src/pvr/dc_stats.h $T/a/pvr/
fresh() { cp src/platform/dc_occl.c src/platform/dc_occl.h $T/a/platform/; }
build() {   # build OUT
    gcc -O2 -w -ffp-contract=off -fno-strict-aliasing -fno-pie -no-pie -Wl,-Ttext-segment=0x58000000 -I$T/a/platform -o $1 tests/asm_c/test_occl.c $T/a/platform/dc_occl.c -lm
}
fresh; build $T/t; $T/t
[ "$NEG" = 0 ] && exit 0
n=0
while IFS='@' read -r name f a b; do
    fresh
    A="$a" B="$b" python3 -c 'import os,sys
s=open(sys.argv[1]).read(); a,b=os.environ["A"],os.environ["B"]
assert s.count(a)==1, (s.count(a), a)
open(sys.argv[1],"w").write(s.replace(a,b))' $T/a/platform/$f
    build $T/m
    r=0; $T/m > $T/out 2>&1 || r=$?
    if [ $r = 0 ]; then echo "test_occl: fault not seen: $name"; bad=1; continue; fi
    grep -q FAIL $T/out || [ $r -ge 128 ] || { echo "test_occl: $name: no verdict"; exit 1; }   # 128 and up: it crashed
    echo "test_occl: seen: $name"; n=$((n + 1))
done <<'X'
margin of depth@dc_occl.h@#define OC_BACK 0.1f@#define OC_BACK -0.1f
plane behind the whole patch@dc_occl.c@    D = away ? D1 + OC_BACK : D - OC_BACK;@    D = near;
farthest point of the cell@dc_occl.c@ - (oc_abs(gx) + oc_abs(gy)) * 0.5f@ + (oc_abs(gx) + oc_abs(gy)) * 0.5f
nearest corner of the box@dc_occl.c@wn = w - oc_abs(e[0][2]) - oc_abs(e[1][2]) - oc_abs(e[2][2]) - OC_BACK@wn = w - OC_BACK
box across the near plane@dc_occl.c@    if (!(wn > OC_NEAR)) return 0;@    if (!(wn > OC_NEAR)) return 1;
whole cells only@dc_occl.c@ & ~cut[y][w]@
edge over the whole row@dc_occl.c@hs = (0.5f + E) * oc_abs(sl) + E@hs = -0.5f * oc_abs(sl)
holes and hollows@dc_occl.c@in2[e][k2] ^= t & (in[e][k2] ^ up); in[e][k2] ^= t;@in[e][k2] |= t;
the back of a patch, by its outline@dc_occl.c@ & ~(in2[y][w] ^ away)@
the back of a patch, by its plane@dc_occl.c@    if (away && !f->two) return 0;@
every cell of the outline@dc_occl.c@if (dc_occl_buf[i][j] <= d0) return 0;@if (i == c && j == a && dc_occl_buf[i][j] <= d0) return 0;
face cut at the near plane@dc_occl.c@if (w >= OC_NEAR) { const float q@if (w != 0.0f) { const float q
curve at the near plane@dc_occl.c@const float top = clip ?@const float top = 0 ?
this picture's camera@dc_occl.c@        func_005184C0(ma, OC_VIEW, c + 0x120);@        static float old[16] __attribute__((aligned(16))), now[16]; static uint32_t at; if (at != oc_pic) { at = oc_pic; memcpy(old, now, 64); memcpy(now, (void *)(uintptr_t)OC_VIEW, 64); } func_005184C0(ma, (uint32_t)(uintptr_t)old, c + 0x120);
chip not in the list@dc_occl.c@if (!(come >> i & 1) || (done >> i & 1)) continue;@if (done >> i & 1) continue;
chip outside or too far@dc_occl.c@        if (out) continue;@
hidden, posed or fading chip@dc_occl.c@if (k < 0 || !oc_plain(c, obj)) continue;@if (k < 0) continue;
stretched chip@dc_occl.c@        if (!oc_unit(m)) continue;@
file given back@dc_occl.c@if (oc_next[i].at - from >= size && oc_next[i].obj - from >= size) @
rest@dc_occl.c@else if (++oc_poor > OC_POOR)@else if (0)
X
[ -z "$bad" ] || exit 1
echo "OCCL: $n faults seen"
