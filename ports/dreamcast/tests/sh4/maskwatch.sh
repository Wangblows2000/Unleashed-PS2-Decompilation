#!/bin/sh
# The stats discs' entry stubs (tools/maskwatch.py) on the SH-4 interpreter; then faults in them: each must show. usage (from ports/dreamcast, after . ./env.sh): sh tests/sh4/maskwatch.sh
set -e
cd "$(dirname "$0")/../.."
O=$(mktemp -d "${TMPDIR:-/tmp}/maskw.XXXXXX"); trap 'rm -rf "$O"' EXIT
gcc -O2 -w -o $O/sh4run tests/sh4/sh4run.c -lm
python3 tools/maskwatch.py $O/m.S $O/m.wraps - f0 f1 f2
run() { sh-elf-gcc -ml -m4-single -O2 -w -nostdlib -nostartfiles -Wl,-Ttext=0x8C010000,-e,__start -o $O/t.elf tests/sh4/maskwatch.c tests/sh4/bare.c $1 -lgcc && timeout 10 $O/sh4run $O/t.elf; }
run $O/m.S | tee $O/o; grep -q PASS $O/o
for e in 's/tst	#0xF0,r0/tst	#0xE0,r0/' 's/lds	r1,pr/nop/' 's/mov.l	r2,@-r15/mov.l	r1,@-r15/' 's/fmov.s	@r15+,fr9/fmov.s	@r15+,fr3/' 's/	shlr	r0/	nop/' 's/bt	mw_hit/nop/' '/shll	r0/d'; do
    sed "$e" $O/m.S > $O/f.S; ! cmp -s $O/m.S $O/f.S || { echo "no change: $e"; exit 1; }
    if run $O/f.S 2>/dev/null | grep -q PASS; then echo "fault not seen: $e"; exit 1; fi
done
echo "MASKWATCH PASS, 7 faults seen"
