#!/bin/bash
# tests/pvr/runopen_eq.sh COMMIT [faults]: gs_pvr_vu_run_open of this tree against COMMIT's, on the SH-4 interpreter (runopen_eq.c); faults: broken ones, each must be seen
set -e
cd "$(dirname "$0")/../.."; O=$(mktemp -d "${TMPDIR:-/tmp}/runopen.XXXXXX"); trap 'rm -r "${O:?}"' EXIT
F="$KOS_CFLAGS -g0 -Os -DDC_NOSTATS -Isrc/platform -Isrc -Itests/pvr -w $XF"
gcc -O2 -w -o $O/sh4run tests/sh4/sh4run.c -lm
git show "$1:./src/pvr/gs_pvr.c" | python3 -I -c 'import sys
s=sys.stdin.read(); a=s.index("__attribute__((noinline)) void gs_pvr_vu_run_open("); b=s.index("\n}\n",a)+3
sys.stdout.write(s[a:b].replace("gs_pvr_vu_run_open(","old_open(",1))' > $O/old.h
kos-cc $F -c src/pvr/pvr_ta.c -o $O/pvr_ta.o; kos-cc $F -c tests/sh4/bare.c -o $O/bare.o
run() { mkdir -p $O/s; cp "$1" $O/s/gs_pvr.c; kos-cc -iquote $O/s $F -iquote src/pvr -Isrc/pvr -DRO_OLD="\"$O/old.h\"" -c tests/pvr/runopen_eq.c -o $O/t.o || { echo 'does not compile'; exit 1; }
    sh-elf-gcc -ml -m4-single -nostdlib -nostartfiles -Wl,-Ttext=0x8C010000,-e,__start,--gc-sections,--unresolved-symbols=ignore-all,--no-warnings -o $O/t.elf $O/t.o $O/pvr_ta.o $O/bare.o -lm -lc -lgcc 2> $O/ld || { head -5 $O/ld; exit 1; }
    $O/sh4run -a $O/t.elf; }
run src/pvr/gs_pvr.c | tee $O/r; grep -q '; bad 0$' $O/r && echo "RUNOPEN PASS"
[ "$2" = faults ] || exit 0
XF="$XF -DCASES=3000"; F="$F -DCASES=3000"
while IFS='|' read -r a b; do
    A="$a" B="$b" python3 -I -c 'import os,sys
s=open("src/pvr/gs_pvr.c").read(); a,b=os.environ["A"],os.environ["B"]; assert s.count(a)==1,(s.count(a),a); open(sys.argv[1],"w").write(s.replace(a,b))' $O/f.c
    if run $O/f.c > $O/r && grep -q '; bad 0$' $O/r; then echo "NOT SEEN: $a"; exit 1; else echo "seen: $a"; fi
done <<'X'
fmov dr0,@-%1\n\tfschg|fmov dr2,@-%1\n\tfschg
d[1] = (h[1] &|d[1] = (h[2] &
if (__builtin_expect(rz != 1.0f, 0)) { zi|if (0) { zi
fmac fr0,%8,fr6|fmac fr0,%6,fr6
if (q) { const u32a *const i|if (0) { const u32a *const i
fmac fr0,fr6,fr7|fmac fr0,fr4,fr7
H[H_CNT]++;|H[H_CNT] += 2;
X
echo "RUNOPEN faults seen"
