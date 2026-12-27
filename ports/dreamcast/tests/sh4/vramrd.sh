#!/bin/sh
# tests/sh4/vramrd.c on the interpreter sh4run; then each xor / or of the assembly taken out: it must show.
# usage (from ports/dreamcast, after . ./env.sh): sh tests/sh4/vramrd.sh
set -e
cd "$(dirname "$0")/../.."
O=$(mktemp -d "${TMPDIR:-/tmp}/vramrd.XXXXXX"); trap 'rm -rf "$O"' EXIT
gcc -O2 -w -o $O/sh4run tests/sh4/sh4run.c -lm
t() { sh-elf-gcc -ml -m4-single -O2 -w -Isrc -Itests/sh4 "$@" -nostdlib -nostartfiles -Wl,-Ttext=0x8C010000,-e,__start -o $O/t.elf tests/sh4/vramrd.c -lgcc; $O/sh4run $O/t.elf; }
t | tee $O/out; grep -q PASS $O/out
n=0
for k in $(seq 0 14); do
    python3 - $k $O/f.h <<'P'
import re,sys
s=open('src/mem/dc_vramrd.h').read(); i=s.index('dc_vram_eq_lines(const'); h,s=s[:i],s[i:]
m=list(re.finditer(r'"(xor|or) %\[\w\],%\[\w\]\\n\\t"',s)); assert len(m)==15,len(m)
assert s.rindex('"ocbi @%[d]')<s.index('@%[s]+') and s.rindex('@%[d]')==s.index('ocbi @%[d]')+5,'VRAM and source loads mixed'
q=m[int(sys.argv[1])]; open(sys.argv[2],'w').write(h+s[:q.start()]+'"nop\\n\\t"'+s[q.end():])
P
    if t "-DVR_FILE=\"$O/f.h\"" 2>/dev/null | grep -q PASS; then echo "VRAMRD FAIL: fault $k not seen"; exit 1; fi
    n=$((n + 1))
done
echo "VRAMRD: $n faults seen"
