#!/bin/bash
# tests/pvr/run_eq.sh build|run|cmp NAME [SRC] [CORPUS.vmc ...]  (pvrtest_run.c: strip runs with the real backend, one line a mesh)
#   build NAME SRC C0 [C1 C2 C3]   SRC: a directory with src/ (this tree: "."), corpora from tests/vu1/vmc_nm1.py; RUNFL="-DTA_POOL_ENTRIES=1536": a small pool
#                                  RUNFL=-DRUN_SEEN: one RW line a frame: the triangles that could be seen and their sum, how many lie outside, are turned away, have no area
#                                  RUNFL="-DRUN_SEEN -DRUN_VFOG -DRUN_FLAT=n": small rings behind lit meshes, 1 flat, 2 by the tag of a mesh that is no ring, 3 by their matrices, 0 none: 0 and 1 for seen, 2 and 3 for cmp
#   run NAME                       in Flycast (tools/run_flycast.sh)
#   brk OLD BROKEN                 run_break.sh's: every part's frames must differ, and the last two after them must not
#   cmp A B                        the same RS / RM lines, or the first other one and exit 1
#   seen A B                       both built with RUNFL="-DRUN_SEEN -DRUN_VFOG" and the same corpora: exit 1 where a frame has another number of triangles that could be seen.  Frames with the
#                                  same number and another sum are named: look what differs there (known: untextured strips' depth, 1e-6 to 1e-5 of it, the depth fit's extremes)
# The sources before gs_pvr_vu_run: git archive 377071e4d ports/dreamcast/src | tar -x -C DIR.
# Broken parts: tests/pvr/run_break.sh.
# KEEP=1 leaves the objects, REUSE=DIR takes all but gs_pvr.c's from there.
# hw-twopass against hw-c20 4a1f3f470: two RM lines differ (vq, frames 4 and 5), no RS line: docs/PVR.md "Direct mesh draw" "Two passes".
# hw-ringrow 7bc69c0e4 against hw-c28 (rings() with directions, whole batches turned away): 2 triangles more or less where a scene is cut once more or less: the full-screen quad a scene begins with.
# Flags as in Makefile (dc_strip.c -Os; fused multiply-adds allowed).
# Needs env.sh, OBJ= a directory with vu1_gen_*.o (tests/vu1/sh4.mk, build-vu1/sh4/O2).
set -e
cd "$(dirname "$0")/../.."
B=${B:-build-pvr/runeq}; W=$1; N=${2:-}; O=$B/$N
case $W in
build)
  S=$3; shift 3; rm -rf $O; mkdir -p $O; P=$S/src/platform
  F="$KOS_CFLAGS -g0 -O2 -DDC_VU1_NO_TRACE -I$P -I$S/src -I$S/src/pvr -Itests/vu1 -isystem third_party/sh4zam/include $RUNFL"
  if [ -n "$REUSE" ]; then cp $REUSE/*.o $O/; shift $#; else
  for f in dc_vu1 dc_vu1_native dc_vu1_native2 dc_vu1_native_sh4 dc_sd dc_sd_sh4 $(ls $P/dc_strip*.c $P/dc_skin*.c | xargs -rn1 basename -s .c); do kos-cc $F $([ $f != dc_strip ] || echo -Os) -c $P/$f.c -o $O/$f.o & [ $(jobs -r | wc -l) -lt ${J:-3} ] || wait -n; done
  kos-cc $F -c $S/src/pvr/pvr_ta.c -o $O/pvr_ta.o; kos-cc $F -c $S/src/dma/dc_dma.c -o $O/dma.o; kos-cc $F -DVMC_VIF1RUN -c tests/vu1/vmc.c -o $O/vmc.o
  fi
  kos-cc $F -c tests/pvr/pvrtest_run.c -o $O/t.o; wait
  [ -n "$REUSE" ] || { echo '.section .data'; for i in 0 1 2 3 4; do echo ".balign 32"; echo ".global _run_c$i"; echo "_run_c$i:"; c=${1:-}; [ $# = 0 ] || shift; [ -z "$c" ] || echo ".incbin \"$c\""; done; } > $O/c.S; [ -n "$REUSE" ] || kos-cc -c $O/c.S -o $O/c.o
  X=; grep -q gs_pvr_vu_run_open $P/dc_strip.c && X=,--wrap=gs_pvr_vu_run,--wrap=gs_pvr_vu_run_open
  ! grep -q dc_strip_go $P/dc_strip.c || X=$X,--wrap=dc_strip_go
  kos-cc -o $O/t.elf -Wl,--wrap=ta_scene,--wrap=ta_send_list,--wrap=pvr_begin_queued_render$X $O/*.o ${OBJ:-build-vu1/sh4/O2}/vu1_gen_*.o -lm; [ -n "$KEEP" ] || rm -f $O/*.o $O/c.S ;;
run)
  OUT=$O/run WALL=${WALL:-600} TMO=${TMO:-660} ionice -c3 tools/run_flycast.sh $O/t.elf ${FIELDS:-9000} 'PVRRUN: done' > $O/run.txt 2>&1 || true
  tr -d '\r' < $O/run/serial.txt > $O/serial.txt; rm -rf $O/run; grep -a "PVRRUN\|PVRNEW\|GUARD\|strips:" $O/serial.txt | sort | uniq -c | head -20 ;;
brk)
  python3 -I - $O/serial.txt $B/$3/serial.txt <<'P'
import sys
def rd(f):
    d = {}; f = open(f, errors='replace').read().split('\n'); n = 0
    for l in f:
        if l.startswith('RM '): n = int(l.split()[1]); d.setdefault(n, []).append(l)
        elif l.startswith('RS '): d.setdefault(n, []).append(l)
    return d, any(l.startswith('PVRRUN: done') for l in f), {int(l.split()[1]): l for l in f if l.startswith('RF ')}
(a, x, p_), (b, y, q_) = rd(sys.argv[1]), rd(sys.argv[2]); N = 'less clip cull cullser table lowest range window seen reads close last regs orth turn prim fog scene late order list step rows room'.split(); bad = not x
for i, n in enumerate(N):
    f = [sum(p != q for p, q in zip(a.get(k, []), b.get(k, []))) + abs(len(a.get(k, [])) - len(b.get(k, []))) for k in range(16 * i, 16 * i + 16)]
    s = [p_.get(k) != q_.get(k) for k in range(16 * i, 16 * i + 16)]     # frames as shown (RF): the counters may stay another way when a cut has moved
    ok = sum(s[:12] if n in ('late', 'order', 'list', 'step', 'rows') else f[:12]) > 0 and (not sum(s[14:]) or (n == 'room' and not y)); bad |= not ok
    print('run_eq: %-8s %5d lines and %2d of 12 frames as shown differ, as it was again: %d: %s' % (n, sum(f[:12]), sum(s[:12]), sum(s[14:]), 'fails as it must' if ok else 'STAYS' if sum(s[14:]) else 'NOT SHOWN'))
if not y: end = max(b, default=0) < 16 * (len(N) - 1); bad |= end; print('run_eq: the broken run ended in frame %d%s' % (max(b, default=0), '' if end else ': lists over the pool (room), as it must'))
sys.exit(bad)
P
  ;;
cmp)
  python3 -I - $O/serial.txt $B/$3/serial.txt <<'P'
import sys
a, b = [[l for l in open(f, errors='replace').read().split('\n') if l[:3] in ('RS ', 'RM ') or l.startswith('PVRRUN')] for f in sys.argv[1:3]]
if not a or not a[-1].startswith('PVRRUN: done') or not b[-1].startswith('PVRRUN: done'): print('run_eq: a run did not end'); sys.exit(1)
d = [i for i in range(min(len(a), len(b))) if a[i] != b[i]]
F = [{l.split()[1]: l.split() for l in open(f, errors='replace').read().split('\n') if l.startswith('RF ')} for f in sys.argv[1:3]]
fd = [k for k in F[0] if F[0][k] != F[1].get(k)]
G = [{l.split()[1]: l.split() for l in open(f, errors='replace').read().split('\n') if l.startswith('RG ')} for f in sys.argv[1:3]]
print('run_eq: %d frames as shown (vertices in order in each list, headers and clips over them, cuts left out): %d differ%s' % (len(F[0]), len(fd), ': ' + ', '.join(k + (' (the same but for list, order or depth)' if F[0][k][-2:] == F[1].get(k, [0, 0])[-2:] else ' (the same but for the fog, table or vertices)' if G[0].get(k) and G[0][k] == G[1].get(k) else ' (other vertices)') for k in fd) if fd else ''))
print('run_eq: %d and %d lines, %d differ: %s' % (len(a), len(b), len(d), 'FAIL' if d or len(a) != len(b) else 'PASS'))
for i in d[:int(3)]: print(' <', a[i]); print(' >', b[i])
sys.exit(1 if d or len(a) != len(b) else 0)
P
  ;;
seen)
  python3 -I - $O/serial.txt $B/$3/serial.txt <<'P'
import sys
a, b = [{l.split()[1]: l.split('|')[0].split()[2:] for l in open(f, errors='replace').read().split('\n') if l.startswith('RW ')} for f in sys.argv[1:3]]
e = [any(l.startswith('PVRRUN: ') for l in open(f, errors='replace')) for f in sys.argv[1:3]]
if not a or a.keys() != b.keys() or not all(e): print('run_eq: no RW lines (RUNFL=-DRUN_SEEN), or a run did not end: %d and %d frames' % (len(a), len(b))); sys.exit(1)
n = [k for k in a if a[k][0] != b[k][0] or a[k][2] != b[k][2]]; s = [k for k in a if k not in n and a[k] != b[k]]
print('run_eq: %d frames, triangles that could be seen: another number in %d%s; the same number, another sum in %d%s: %s' % (len(a), len(n), ''.join(' %s (%s, %s)' % (k, a[k][0], b[k][0]) for k in n), len(s), ''.join(' ' + k for k in s), 'FAIL' if n else 'look at them' if s else 'PASS'))
sys.exit(1 if n else 0)
P
  ;;
esac
