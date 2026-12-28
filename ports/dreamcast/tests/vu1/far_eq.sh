#!/bin/bash
# tests/vu1/far_eq.sh: far_eq.c on the SH-4 interpreter tests/sh4/sh4run.c (no emulator, no disc); then dc_strip.c with faults: each must report bad ranges.
# usage (from anywhere, after . ./env.sh): far_eq.sh [faults]   (the faults only when asked for: a compile each)
set -e
cd "$(dirname "$0")/../.."; O=$(mktemp -d "${TMPDIR:-/tmp}/far_eq.XXXXXX"); trap 'rm -r "${O:?}"' EXIT
F="$KOS_CFLAGS -g0 -O2 -mdiv=call-div1 -DDC_NOSTATS -Isrc/platform -Isrc -Isrc/pvr -Itests/vu1 -isystem third_party/sh4zam/include -DNDEBUG -w $XF"
gcc -O2 -w -o $O/sh4run tests/sh4/sh4run.c -lm
for k in src/platform/dc_strip_sh4 src/platform/dc_skin_sh4 src/platform/dc_strip_near_sh4 tests/sh4/bare; do kos-cc $F -c $k.c -o $O/$(basename $k).o; done
run() { kos-cc $F -DSTRIP_C="\"$1\"" -c tests/vu1/far_eq.c -o $O/t.o
    sh-elf-gcc -ml -m4-single -nostdlib -nostartfiles -Wl,-Ttext=0x8C010000,-e,__start,--gc-sections -o $O/t.elf $O/t.o $O/dc_*.o $O/bare.o -lm -lc -lgcc; $O/sh4run -a $O/t.elf; }
C=$O/c.c; cp src/platform/dc_strip.c $C                    # (the tree may go on changing)
run $C | tee $O/r; grep -q 'pool faults 0; bad 0$' $O/r && grep -q 'than strip_run 0$' $O/r && grep -q 'second layer.* else 0$' $O/r && grep -q 'in one call 0$' $O/r && grep -q 'directions.* triangles 0$' $O/r && grep -q 'boxes:.* wrongly 0; .* ones 0$' $O/r && grep -q 'FAR_EQ DONE' $O/r || { echo "FAR_EQ FAIL"; exit 1; }
[ "$1" = faults ] || { echo "FAR_EQ PASS"; exit 0; }
n=0; F="$F -DCASES=1000"   # enough for a fault
while IFS='|' read -r a b; do
    A="$a" B="$b" python3 -c 'import os,sys
s=open(sys.argv[1]).read(); a,b=os.environ["A"],os.environ["B"]
assert a in s, a
open(sys.argv[2],"w").write(s.replace(a,b))' $C $O/f.c
    run $O/f.c > $O/r; ! { grep -q 'bad 0$' $O/r && grep -q 'than strip_run 0$' $O/r && grep -q 'second layer.* else 0$' $O/r && grep -q 'in one call 0$' $O/r && grep -q 'directions.* triangles 0$' $O/r && grep -q 'boxes:.* wrongly 0; .* ones 0$' $O/r; } || { echo "FAR_EQ FAIL: fault not seen: $a"; exit 1; }
    n=$((n + 1))
done <<'X'
if (q > S.nq) S.nq = q;|
near_q(wn)|near_q(w0 * 1.01f)
(uint32_t)(w0 * S.qhi > 1.000001f)|1
ta_far(k->less, d, ne,|ta_far(k->less, d, ne + 1,
if (m && !(ss >> m & 1)) dend[-8]|if (0) dend[-8]
rest = ss >> m >> 1;|rest = ss >> m;
    const uint32_t deep = (uint32_t)(b > TA_FAR_W)|    const uint32_t deep = (uint32_t)(b > 0.0f)
p[3] = len3(a, b, c) * s * -1.0001f;|p[3] = len3(a, b, c) * s * -0.8f;
ks = k * s;|ks = -k * s;
!(q > lq)|!(q > -lq)
 << 1) << i;| << 1);
S.qlo <= L1.lo && S.qhi >= L1.hi|1
if (f && *f++) {|if (f && *f) {
fb ? fb + (t - t0) : NULL|fb
if (fb && fb[t - t0]) {|if (fb && fb[0]) {
((r->gz << 1) == 0)|(r->cull == PVR_CULLING_SMALL)
((r->gz << 1) == 0)|0
if (l) near = a = 0;|if (1) near = a = 0;
boxed(t, grid, xm != NULL);|boxed(t + 1, grid, xm != NULL);
c = GSW * 0.999f - a * GSC;|c = 1.3f * GSW - a * GSC;
(uint32_t)(w0 > S.r->lo) & (uint32_t)(w1 * S.qlo < 0.999999f) & (uint32_t)(w0 * S.qhi > 1.000001f)|1
bx = (float)b[0] * s,|bx = (float)b[0] * s * 0.6f,
grid, sw, &xe) == 2|grid, sw, &xe) != 9
if (!nc && f < K->lo) return W_OUT;|if (!nc && b < K->lo) return W_OUT;
L.ne = L.nv = n;|L.ne = L.nv = n - 1;
if (f && !(ss & 1)) d[-8]|if (0) d[-8]
m += f; ss >>= f;|m += f;
if (lit) dc_strip_xm(S.M);                        /* (light|if (0) dc_strip_xm(S.M);                        /* (light
near_look(u, q + sw * m,|near_look(u, q,
X
echo "FAR_EQ PASS, $n faults seen"
