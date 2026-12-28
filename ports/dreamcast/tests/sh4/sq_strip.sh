#!/bin/sh
# tests/sh4/sq_strip.sh: the vertex loops through the store queues (dc_strip_sh4.c, dc_sqrun.h) on the interpreter with a cache and store queues, against the cached ones; then the faults,
# each must show: no OCBI, interrupts on, an entry not sent, sent too early, the first PREF on the entry before, a line too few thrown out, the holder read too early.   From ports/dreamcast, after . ./env.sh
cd "$(dirname "$0")/../.."; O=$(mktemp -d "${TMPDIR:-/tmp}/sq_strip.XXXXXX"); trap 'rm -rf "$O"' EXIT
gcc -O2 -w -o $O/sh4run tests/sh4/sh4run.c -lm || exit 1
t() { F="$KOS_CFLAGS -O2 -w -I$1 -Isrc/platform -Isrc"; kos-cc $F -c $2 -o $O/k.o && kos-cc $F $3 -c tests/sh4/sq_strip.c -o $O/t.o && kos-cc $KOS_CFLAGS -w -c tests/sh4/bare.c -o $O/b.o &&
      sh-elf-gcc -ml -m4-single -nostdlib -nostartfiles -Wl,-Ttext=0x8C010000,-e,__start,--gc-sections -o $O/t.elf $O/t.o $O/k.o $O/b.o -lm -lc -lgcc && timeout 300 $O/sh4run -a -q $O/t.elf; }
K=src/platform/dc_strip_sh4.c; H=src/platform/dc_sqrun.h; mkdir $O/n $O/h
t $O/n $K || { echo "SQ_STRIP: FAIL"; exit 1; }
no() { echo "  planted: $1"; shift; t "$@" > $O/l 2>&1; r=$?; tail -1 $O/l; if [ $r = 0 ] || ! grep -q "FAIL\|sh4run:" $O/l; then echo "SQ_STRIP: fault not seen"; exit 1; fi; }
no "no OCBI" $O/n $K -DPLANT=1
no "interrupts on, nobody asked, nobody counted" $O/n $K -DPLANT=6
echo "  with interrupts on the count alone has to see it:"; t $O/n $K -DPLANT=2 > $O/l; r=$?; cat $O/l; [ $r = 0 ] && ! grep -q "made again 0" $O/l || { echo "SQ_STRIP: FAIL"; exit 1; }
f() { sed "$2" $K > $O/f.c; ! cmp -s $K $O/f.c || { echo "nothing to break: $1"; exit 1; }; no "$1" $O/n $O/f.c; }
f "last entry not sent" 's/pref	@r14\\n	mov.l	r0,@r14/mov.l	r0,@r14/; s/pref	@r7\\n	mov.l	r2,@r7/mov.l	r2,@r7/'
f "the first half round sends the entry before" 's/mov	r15,r14\\n	add	#-28,r14/mov	r6,r14\\n	add	#-28,r14/'
f "sent in its own half round" 's/SENT	\\\\e, /SENT	\\\\d, /; s/SENT	\\\\e\\n/SENT	\\\\d\\n/'
sed 's/m = n >> 1/m = (n >> 1) - 1/' $H > $O/h/dc_sqrun.h; cp src/platform/dc_strip.h src/platform/dc_strip_s.h $O/h/; cmp -s $H $O/h/dc_sqrun.h && exit 1
no "two lines too few thrown out" $O/h $K
python3 -I - $H $O/h/dc_sqrun.h <<'P' || exit 1
import sys
s = open(sys.argv[1]).read(); i = s.index('    const kthread_t *const h = '); a = s[i:s.index('dc_sqs.gen;\n', i) + 12]; b = '    (void)r[0]; (void)r[5 * n + 4]; (void)r[0];\n    DC_SQ_TOUCHED();\n'
assert s.count(b + a) == 1; h, g = a.split('\n')[:2]
open(sys.argv[2], 'w').write(s.replace(b + a, h + '\n' + b + g + '\n'))
P
no "the holder read before the pager may wait" $O/h $K
echo "SQ_STRIP: 7 faults seen"
