#!/bin/sh
# Code-size effect of mips2c output patterns, measured on a deterministic sample of build/game/mips2c (every Kth unit),
# compiled with the gamelink flags for translated units. Variants: base (as generated), notrace (prologue dc_trace store
# removed), noargsp (dc_mips_argsp stores before calls removed), both.
# usage (from ports/dreamcast): tools/memguard.sh 1200 sh tools/prof/csz_sample.sh [K=40]
set -e
cd "$(dirname "$0")/../.."
. ./env.sh >/dev/null 2>&1
K=${1:-40}; O=build-sh4/csz; mkdir -p $O/src
ls build/game/mips2c | grep '\.cpp$' | awk -v k=$K 'NR % k == 0' > $O/list.txt
one() {
  f=$1; O=build-sh4/csz; b=$(basename $f .cpp)
  F="-c -Os -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -w -Isrc/game/include -I../../include"
  sed 's/^  dc_trace\[dc_trace_i++ & 31\] = .*$//' build/game/mips2c/$f > $O/src/${b}_nt.cpp
  sed 's/dc_mips_argsp = (u32)r_sp; //g' build/game/mips2c/$f > $O/src/${b}_na.cpp
  sed 's/^  dc_trace\[dc_trace_i++ & 31\] = .*$//; s/dc_mips_argsp = (u32)r_sp; //g' build/game/mips2c/$f > $O/src/${b}_nb.cpp
  r=""
  for v in base nt na nb; do
    s=build/game/mips2c/$f; [ $v = base ] || s=$O/src/${b}_$v.cpp
    kos-c++ $F $s -o $O/t_$$.o 2>/dev/null && r="$r $(sh-elf-size $O/t_$$.o | awk 'NR==2{print $1}')" || r="$r 0"
  done
  rm -f $O/t_$$.o $O/src/${b}_*.cpp
  echo "$f$r"
}
: > $O/sizes.txt
while read f; do one $f >> $O/sizes.txt; done < $O/list.txt
awk '$2>0 && $3>0 && $4>0 && $5>0 {n++; b+=$2; t+=$3; a+=$4; x+=$5} END {printf "csz: %d units, base %d B, notrace %d (-%.2f%%), noargsp %d (-%.2f%%), both %d (-%.2f%%)\n", n, b, t, 100*(b-t)/b, a, 100*(b-a)/b, x, 100*(b-x)/b}' $O/sizes.txt
