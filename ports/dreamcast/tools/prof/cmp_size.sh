#!/bin/sh
# .text of the same units translated two ways (DIR_A, DIR_B: e.g. tools/prof/csz_m2c.py variant outputs), compiled
# with gamelink's flags for translated units (2 jobs), summed over the units both compile.
# usage (ports/dreamcast): tools/memguard.sh 1500 sh tools/prof/cmp_size.sh DIR_A DIR_B OUT_DIR
cd "$(dirname "$0")/../.."
. ./env.sh >/dev/null 2>&1
A=$1; B=$2; O=$3
F="-c -Os -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -w -Isrc/game/include -I../../include"
mkdir -p $O/oA $O/oB
ls $A > $O/list.txt
for v in A B; do
  d=$A; [ $v = B ] && d=$B
  xargs -P 2 -I{} sh -c "[ -s $O/o$v/{}.o ] || nice kos-c++ $F $d/{} -o $O/o$v/{}.o 2>/dev/null || echo 'cmp_size: $v compile failed: {}'" < $O/list.txt
done
: > $O/sizes.txt
while read u; do
  a=$(sh-elf-size $O/oA/$u.o 2>/dev/null | awk 'NR==2{print $1}'); b=$(sh-elf-size $O/oB/$u.o 2>/dev/null | awk 'NR==2{print $1}')
  echo "$u ${a:-0} ${b:-0}" >> $O/sizes.txt
done < $O/list.txt
awk '$2>0 && $3>0 {n++; a+=$2; b+=$3} END {printf "cmp_size: %d units, .text A %d B -> B %d B: %+d B (%+.3f%%)\n", n, a, b, b-a, 100*(b-a)/a}' $O/sizes.txt
