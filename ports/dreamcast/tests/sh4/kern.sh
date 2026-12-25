#!/bin/sh
# Assembly kernels on the SH-4 interpreter tests/sh4/sh4run.c against their C form on the host (tests/sh4/kern.c); no emulator, no disc.
# Then faults put into the assembly: each must show.
# usage (from ports/dreamcast, after . ./env.sh): sh tests/sh4/kern.sh
set -e
cd "$(dirname "$0")/../.."
O=$(mktemp -d "${TMPDIR:-/tmp}/kern.XXXXXX"); trap 'rm -rf "$O"' EXIT
F="-O2 -w -ffp-contract=off -fno-strict-aliasing -Isrc -Isrc/platform"
gcc -O2 -o $O/sh4run tests/sh4/sh4run.c -lm
gcc $F -fno-pie -no-pie -Wl,-Ttext-segment=0x58000000,--unresolved-symbols=ignore-all -o $O/host tests/sh4/kern.c
$O/host > $O/h
sh4() {   # -D of a file with a fault
    sh-elf-gcc -ml -m4-single -fomit-frame-pointer -mno-ieee $F "$@" -nostdlib -nostartfiles -Wl,-Ttext=0x8C010000,-e,__start,--unresolved-symbols=ignore-all \
        -o $O/sh4.elf tests/sh4/kern.c -lgcc
    $O/sh4run $O/sh4.elf > $O/s
}
sh4
tail -1 $O/s
if cmp -s $O/h $O/s; then echo "KERN PASS: $(grep -c block $O/s) kernels, 4000 cases each"; else echo "KERN FAIL"; diff $O/h $O/s; exit 1; fi
F="$F -DCASES=60"   # enough for a fault
gcc $F -fno-pie -no-pie -Wl,-Ttext-segment=0x58000000,--unresolved-symbols=ignore-all -o $O/host tests/sh4/kern.c; $O/host > $O/h
n=0
while IFS='|' read -r v f a b; do
    A="$a" B="$b" python3 -c 'import os,sys
s=open(sys.argv[1]).read(); a,b=os.environ["A"],os.environ["B"]
assert s.count(a)==1, (s.count(a), a)
open(sys.argv[2],"w").write(s.replace(a,b))' src/platform/$f $O/$f
    if [ $f = dc_xfpoint.h ]; then cp src/platform/dc_drawsub.c $O/; set -- "-DDS_FILE=\"$O/dc_drawsub.c\"" "-DMC_FILE=\"$O/mc.c\""
        sed 's|"../pvr/dc_stats.h"|"pvr/dc_stats.h"|' src/platform/dc_meshcull.c > $O/mc.c
    else sed -i 's|"../pvr/dc_stats.h"|"pvr/dc_stats.h"|' $O/$f; set -- "-D$v=\"$O/$f\""; fi
    if sh4 "$@" 2>/dev/null && cmp -s $O/h $O/s; then echo "KERN FAIL: fault not seen: $a"; exit 1; fi
    rm -f $O/dc_xfpoint.h
    n=$((n + 1))
done <<'X'
-|dc_xfpoint.h|fmul %[z],fr3\n|fmul %[y],fr3\n
-|dc_xfpoint.h|fadd fr3,%[c]\n fadd fr8,%[a]|fadd fr3,%[c]\n fadd fr9,%[a]
DS_FILE|dc_drawsub.c|fmov.s fr9,@-%[p]\n  fmul %[z],fr2|fmov.s fr8,@-%[p]\n  fmul %[z],fr2
DS_FILE|dc_drawsub.c|add #28,%[p]|add #24,%[p]
MC_FILE|dc_meshcull.c|fcmp/gt %[y],%[e]|fcmp/gt %[x],%[e]
MC_FILE|dc_meshcull.c|fcmp/gt %[z],%[b]|fcmp/gt %[b],%[z]
MC_FILE|dc_meshcull.c|fadd %[y],%[d]|fsub %[y],%[d]
MC_FILE|dc_meshcull.c|add #8,%0\n fmov @%0+,dr6|add #0,%0\n fmov @%0+,dr6
MC_FILE|dc_meshcull.c|add #-8,%0\n fmov dr4|add #0,%0\n fmov dr4
X
echo "KERN: $n faults seen"
