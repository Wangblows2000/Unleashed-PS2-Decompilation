#!/bin/bash
# tests/vu1/front_eq.sh: front_eq.c on the SH-4 interpreter tests/sh4/sh4run.c (no emulator, no disc); then dc_strip.c with faults: each must be seen.
# usage (from anywhere, after . ./env.sh): front_eq.sh [another dc_strip.c]
set -e
cd "$(dirname "$0")/../.."; O=$(mktemp -d "${TMPDIR:-/tmp}/front_eq.XXXXXX"); trap 'rm -r "${O:?}"' EXIT
F="$KOS_CFLAGS -g0 -O2 -mdiv=call-div1 -DDC_NOSTATS -Isrc/platform -Isrc -Isrc/pvr -Itests/vu1 -isystem third_party/sh4zam/include -DNDEBUG -w $XF"
gcc -O2 -w -o $O/sh4run tests/sh4/sh4run.c -lm
for k in src/platform/dc_strip_sh4 src/platform/dc_skin_sh4 src/platform/dc_strip_near_sh4 tests/sh4/bare; do kos-cc $F -c $k.c -o $O/$(basename $k).o; done
run() { kos-cc $F $2 -DSTRIP_C="\"$1\"" -c tests/vu1/front_eq.c -o $O/t.o
    sh-elf-gcc -ml -m4-single -nostdlib -nostartfiles -Wl,-Ttext=0x8C010000,-e,__start,--gc-sections -o $O/t.elf $O/t.o $O/dc_*.o $O/bare.o -lm -lc -lgcc; $O/sh4run -a $O/t.elf; }
cp "${1:-src/platform/dc_strip.c}" $O/c.c
run $O/c.c | tee $O/r; grep -q 'pool faults 0; bad 0$' $O/r || { echo "FRONT_EQ FAIL"; exit 1; }
n=0
while IFS='|' read -r a b; do
    A="$a" B="$b" python3 -c 'import os,sys
s=open(sys.argv[1]).read(); a,b=os.environ["A"],os.environ["B"]
assert a in s, a
open(sys.argv[2],"w").write(s.replace(a,b))' $O/c.c $O/f.c
    run $O/f.c -DFCASES=300 > $O/r; grep -q 'FRONT_EQ 300 meshes' $O/r && ! grep -q 'bad 0$' $O/r || { echo "FRONT_EQ FAIL: fault not seen: $a"; exit 1; }
    n=$((n + 1))
done <<'X'
if (!(lo > S.r->lo)) return 0;|
if (w < lo) lo = w;|lo = w;
*w0 = lo; *w1 = hi + e;|*w0 = hi; *w1 = hi + e;
*w1 = hi + e;|*w1 = lo;
in_front(pos, n, 5, &w0, &w1)|0
in_front(pos, n, sw, &w0, &w1)|0
X
echo "FRONT_EQ PASS, $n faults seen"
