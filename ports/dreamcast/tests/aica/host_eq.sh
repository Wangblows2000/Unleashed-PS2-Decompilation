#!/bin/bash
# Audio data-path identity on the host: tests/aica/host_eq.sh OLD_DIR NEW_DIR [SEEDS]
#   OLD_DIR / NEW_DIR: two ports/dreamcast trees (e.g. a `git archive` of the base and the working tree).
#   1. host_upload_eq.c: the AICA sound-RAM write stream of sceSdVoiceTrans (src/aica/aica_sd.c) -- every G2 write and
#      spu_memload in order, sound RAM, wave records, stats.
#   2. host_sifcopy_eq.c: the EE mirror after every SNDFI status-block SIF copy (src/aica/iop_env.c sif_copy).
#   Each built from both trees; outputs must be identical per seed. One mutant per harness must differ.
set -e
T=$(cd "$(dirname "$0")" && pwd); A=$(realpath "$1"); B=$(realpath "$2"); SEEDS=${3:-"1 2 3"}
O=$(mktemp -d); trap 'rm -rf $O' EXIT
up() { cc -O1 -w -I$T/hoststub -I$2/src/aica -DAICA_SD_SRC="\"$1\"" $T/host_upload_eq.c -lm -o $3; }
sx() { awk '/^#define SH_MIN/{p=1} /^IMP\(sifman_7\)/{p=0} p' "$1" > $2.c
       grep -q 'static void sif_copy(' $2.c || { echo "sif_copy not found in $1"; exit 1; }
       cc -O1 -w -DSIFCOPY_SRC="\"$2.c\"" $T/host_sifcopy_eq.c -o $2; }
up $A/src/aica/aica_sd.c $A $O/ua; up $B/src/aica/aica_sd.c $B $O/ub
sx $A/src/aica/iop_env.c $O/sa; sx $B/src/aica/iop_env.c $O/sb
r=0
for s in $SEEDS; do
  if d=$(cmp <($O/ua 3000 $s 2>/dev/null) <($O/ub 3000 $s 2> $O/e) 2>&1); then echo "voice_trans seed $s: identical ($(cat $O/e | sed 's/^host_upload_eq: //'))"
  else echo "voice_trans seed $s: DIFFER: $d"; r=1; fi
  if d=$(cmp <($O/sa 20000 $s 2>/dev/null) <($O/sb 20000 $s 2> $O/e) 2>&1); then echo "sif_copy seed $s: identical ($(cat $O/e | sed 's/^host_sifcopy_eq: //'))"
  else echo "sif_copy seed $s: DIFFER: $d"; r=1; fi
done
# mutants of B: the block copy shifted by one byte; the changed-group test dropping the second group of a pair
mkdir -p $O/m/src/aica
sed 's/memcpy(o + j \* 14, blk + 2, 14)/memcpy(o + j * 14, blk + 1, 14)/; s/u16a \*)(blk + 2)/u16a *)(blk + 1)/' $B/src/aica/aica_sd.c > $O/m/src/aica/aica_sd.c
cp $B/src/aica/*.h $O/m/src/aica/
cmp -s $O/m/src/aica/aica_sd.c $B/src/aica/aica_sd.c && { echo "mutant 1 anchor not found"; exit 1; }
up $O/m/src/aica/aica_sd.c $O/m $O/um
if cmp -s <($O/ua 3000 1 2>/dev/null) <($O/um 3000 1 2>/dev/null); then echo "mutant 1 IDENTICAL: test too weak"; r=1; else echo "mutant 1 differs as required"; fi
sed 's/if (__builtin_expect((x0 | x1) != 0, 0))/if (__builtin_expect(x0 != 0, 0))/; s/if (x) { memcpy(d + g, s + g, 32); memcpy(h + g, s + g, 32); }/if (x \&\& k > 2) { memcpy(d + g, s + g, 32); memcpy(h + g, s + g, 32); }/' $B/src/aica/iop_env.c > $O/m/iop_env.c
cmp -s $O/m/iop_env.c $B/src/aica/iop_env.c && { echo "mutant 2 anchor not found"; exit 1; }
sx $O/m/iop_env.c $O/sm
if cmp -s <($O/sa 20000 1 2>/dev/null) <($O/sm 20000 1 2>/dev/null); then echo "mutant 2 IDENTICAL: test too weak"; r=1; else echo "mutant 2 differs as required"; fi
[ $r = 0 ] && echo "host_eq: PASS" || echo "host_eq: FAIL"
exit $r
