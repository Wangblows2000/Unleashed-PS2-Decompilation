#!/bin/bash
# Lending the unused SPU2 mirror on the host: tests/aica/host_aram.sh TREE [SEEDS]
#   host_aram_lend.c (src/aica/aica_sd.c dc_aica_ram_alloc / _free, the reclaim before a VoiceTrans): no sound write
#   into a lent block; blocks inside the mirror, above the SE data, never overlapping, bytes kept until freed. Then
#   mutants that must fail: no reclaim before a VoiceTrans; blocks lent below the SE data; blocks lent over each other.
#   The SE upload stream itself is compared with the base by tests/aica/host_eq.sh (host_upload_eq.c).
set -e
T=$(cd "$(dirname "$0")" && pwd); B=$(realpath "$1"); SEEDS=${2:-"1 2 3"}
O=$(mktemp -d); trap 'rm -rf $O' EXIT
al() { cc -O1 -w -I$T/hoststub -I$(dirname "$1") -DAICA_SD_SRC="\"$1\"" $T/host_aram_lend.c -lm -o $2; }
mu() { python3 -c 'import sys; s = open(sys.argv[1]).read(); a, b = sys.argv[2], sys.argv[3]
if s.count(a) != 1: sys.exit("mutant anchor not found: " + a[:60])
open(sys.argv[4], "w").write(s.replace(a, b))' "$@"; }
r=0
al $B/src/aica/aica_sd.c $O/al
for s in $SEEDS; do
  if $O/al 4000 $s > /dev/null 2> $O/e; then echo "aram_lend seed $s: $(tail -1 $O/e | sed 's/^host_aram_lend: //')"
  else echo "aram_lend seed $s: $(cat $O/e)"; r=1; fi
done
mkdir -p $O/m; cp $B/src/aica/*.h $O/m/
for m in 1 2 3; do
  case $m in
  1) mu $B/src/aica/aica_sd.c '    lend_claim(map(spu + size));' '' $O/m/aica_sd.c ;;
  2) mu $B/src/aica/aica_sd.c 'if (a < se_hi || a < spu_aica || !a) return 0;' 'if (a < spu_aica || !a) return 0;' $O/m/aica_sd.c ;;
  3) mu $B/src/aica/aica_sd.c '        if (!hit) return a;' '        return a;' $O/m/aica_sd.c ;;
  esac
  al $O/m/aica_sd.c $O/am
  if $O/am 4000 1 > /dev/null 2>&1 && $O/am 4000 2 > /dev/null 2>&1; then echo "mutant $m PASSES the lending checks: test too weak"; r=1
  else echo "mutant $m fails as required"; fi
done
[ $r = 0 ] && echo "host_aram: PASS" || echo "host_aram: FAIL"
exit $r
