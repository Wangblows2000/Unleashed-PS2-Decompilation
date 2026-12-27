#!/bin/bash
# tests/vu1/near_eq.sh OUTDIR [break] : near_eq.elf, and with `break` thirteen wrong copies of dc_strip.c / dc_near_m, each of which the test must show.
# dc_skin_sh4.c's and dc_strip_sh4.c's loops as they were at 5b081e326 come out of git.
# Run: tools/input/run_script.py PAD OUTDIR/near_eq.elf --until-serial "NEAR_EQ DONE"  (PAD: `wait 90000`)
set -e
cd "$(dirname "$0")/../.."; O=$1; mkdir -p $O
F="$KOS_CFLAGS -g0 -O2 -DDC_NOSTATS -Isrc/platform -Isrc -Isrc/pvr -Itests/vu1 -isystem third_party/sh4zam/include -DNDEBUG -w $SBFLAGS"
b() { local n=$1 c=$2 k=$3; kos-cc $F -DSTRIP_C="\"$c\"" -c tests/vu1/near_eq.c -o $O/$n.o; kos-cc $F -c $k -o $O/$n.k.o
      kos-cc -o $O/$n.elf $O/$n.o $O/$n.k.o $O/a.o $O/b.o $O/r.o $O/r2.o -lm; }
git show 5b081e326:./src/platform/dc_skin_sh4.c | sed 's/_dc_\(skin\|lit\)_/_ref_dc_\1_/g' > $O/skin_ref.c; kos-cc $F -c $O/skin_ref.c -o $O/r.o
git show 5b081e326:./src/platform/dc_strip_sh4.c | sed 's/STRIP _dc_/STRIP _ref_dc_/; s/_dc_strip_xm/_ref_dc_strip_xm/g' > $O/strip_ref.c; kos-cc $F -c $O/strip_ref.c -o $O/r2.o
kos-cc $F -c src/platform/dc_strip_sh4.c -o $O/a.o; kos-cc $F -c src/platform/dc_skin_sh4.c -o $O/b.o
C=src/platform/dc_strip.c K=src/platform/dc_strip_near_sh4.c
b near_eq $PWD/$C $K
[ "$2" = break ] || exit 0
x() { local n=$1 f=$2; shift 2; sed "$@" $f > $O/$n.c; ! cmp -s $f $O/$n.c || { echo "near_eq: $n: nothing to break"; exit 1; }; }
x bk_mid $C 's/far > 0.0f ? far \* far \* 0.999f : 0.0f/far * far * 0.999f/'; b bk_mid $O/bk_mid.c $K        # inside(): the circle with 0 outside the window
x bk_circle $C 's/far \* far \* 0.999f/far * far * 1.3f/'; b bk_circle $O/bk_circle.c $K                       # and one that reaches out of it
x bk_start $C 's/~(starts >> 1 | starts >> 2);/~(starts >> 2);/'; b bk_start $O/bk_start.c $K                  # a triangle over a strip start
x bk_swap $C 's/if (odd) {/if (0) {/'; b bk_swap $O/bk_swap.c $K               # winding
x bk_lo $C 's/NQ.iln = 1.0f \/ S.ln;/NQ.iln = 1.0005f \/ S.ln;/'; b bk_lo $O/bk_lo.c $K                                    # cut vertices
x bk_room $C 's/if (d + 8 \* 4 > dend) w = aside;//'; b bk_room $O/bk_room.c $K                    # a chunk's end
x bk_left $C 's/if (__builtin_expect(c > left, 0)) return d;//'; b bk_left $O/bk_left.c $K                                       # the batch's room
x bk_max $C 's/CUT_PTS = 19/CUT_PTS = 9/'; b bk_max $O/bk_max.c $K                                                       # no more than 9 points
x bk_edge $K 's/	or	r7,r3/	mov	r7,r3/'; b bk_edge $PWD/$C $O/bk_edge.c                                          # one edge's mask lost
sed 's/shld	r9,r2/shld	r10,r2/' src/platform/dc_skin_sh4.c > $O/bk_skin.c; kos-cc $F -c $O/bk_skin.c -o $O/b.o; b bk_skin $PWD/$C $K; kos-cc $F -c src/platform/dc_skin_sh4.c -o $O/b.o   # green
sed 's/fmul	fr15,fr7/fmul	fr12,fr7/' src/platform/dc_skin_sh4.c > $O/bk_blend.c; kos-cc $F -c $O/bk_blend.c -o $O/b.o; b bk_blend $PWD/$C $K; kos-cc $F -c src/platform/dc_skin_sh4.c -o $O/b.o   # the weight of two bones
x bk_test $C 's/P("8", "11", "4", "5", "6", "7", R) P("4", "7", "8", "9", "10", "11", R) P/P("8", "11", "4", "5", "6", "7", "") P("4", "7", "8", "9", "10", "11", R) P/'; b bk_test $O/bk_test.c $K   # a sphere test's bit
sed 's/shll16	r0/shll8	r0/; s/fadd	fr15,fr5/fadd	fr13,fr5/' src/platform/dc_strip_sh4.c > $O/bk_loop.c; kos-cc $F -c $O/bk_loop.c -o $O/a.o; b bk_loop $PWD/$C $K; kos-cc $F -c src/platform/dc_strip_sh4.c -o $O/a.o   # command word, v
# MOVCA.L behind two stores to its line: runs the same in Flycast, tools/movca_order.py must refuse it
python3 - src/platform/dc_strip_sh4.c > $O/bk_movca.c <<'EOF'
import sys
s=open(sys.argv[1]).read(); a='    "\tmovca.l\tr0,@r14\\n"\n'; e='    "\tfmov.s\tfr4,@-r7\\n"\n'; i=s.index(a); j=s.index(e,i)+len(e); print(s[:i]+s[i+len(a):j]+a+s[j:])
EOF
kos-cc $F -c $O/bk_movca.c -o $O/bk_movca.o; python3 tools/movca_order.py $O/bk_movca.o && { echo "bk_movca: not found"; exit 1; } || true
