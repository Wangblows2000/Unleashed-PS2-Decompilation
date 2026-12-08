#!/bin/sh
# .text of the code-size sample re-translated by a patched mips2c in build-variable variants (tools/prof/csz_m2c.py),
# compiled with gamelink's flags for translated units, 2 compile jobs.
# usage (from ports/dreamcast): tools/memguard.sh 1500 sh tools/prof/csz_m2c.sh [MIPS2C.py] [MASKS]
set -e
cd "$(dirname "$0")/../.."
. ./env.sh >/dev/null 2>&1
X=${1:-build-sh4/tp/all/mips2c.py}; M=${2:-build-sh4/am/argmask_eff_fsl.txt}; O=build-sh4/csz2; V="base notrace sel both"
python3 tools/prof/csz_m2c.py $X $M $O base=MIPS2C_TRACE=1,MIPS2C_ARGSP=all notrace=MIPS2C_TRACE=0,MIPS2C_ARGSP=all \
  sel=MIPS2C_TRACE=1,MIPS2C_ARGSP=sel both=MIPS2C_TRACE=0,MIPS2C_ARGSP=sel
F="-c -Os -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -w -Isrc/game/include -I../../include"
for v in $V; do
  mkdir -p $O/o_$v
  ls $O/$v | xargs -P 2 -I{} sh -c "kos-c++ $F $O/$v/{} -o $O/o_$v/{}.o 2>/dev/null || true"
done
: > $O/sizes.txt
while read u; do
  r="$u"; for v in $V; do s=$(sh-elf-size $O/o_$v/$u.o 2>/dev/null | awk 'NR==2{print $1}'); r="$r ${s:-0}"; done
  echo "$r" >> $O/sizes.txt
done < build-sh4/csz/list.txt
awk '$2>0 && $3>0 && $4>0 && $5>0 {n++; b+=$2; t+=$3; a+=$4; x+=$5} END {printf "csz_m2c: %d units, base %d B, TRACE=0 %d (-%.2f%%), ARGSP=sel %d (-%.2f%%), both %d (-%.2f%%)\n", n, b, t, 100*(b-t)/b, a, 100*(b-a)/b, x, 100*(b-x)/b}' $O/sizes.txt
awk '$2==0 || $3==0 || $4==0 || $5==0 {print "csz_m2c: not compiled:", $0}' $O/sizes.txt | head
