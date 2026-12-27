#!/bin/bash
# tests/vu1/far_eq.sh OUTDIR : far_eq.elf, far_old.elf (dc_strip.c of 2cdfc4890: fewer marked) and bk_far.elf (must report bad ranges).
# Run each: tools/input/run_script.py PAD OUTDIR/far_eq.elf --until-serial "FAR_EQ DONE"  (PAD: `wait 90000`)
set -e
cd "$(dirname "$0")/../.."; O=$1; mkdir -p "$O"
F="$KOS_CFLAGS -g0 -O2 -DDC_NOSTATS -Isrc/platform -Isrc -Isrc/pvr -Itests/vu1 -isystem third_party/sh4zam/include -DNDEBUG -w"
for k in dc_strip_sh4 dc_skin_sh4 dc_strip_near_sh4; do kos-cc $F -c src/platform/$k.c -o "$O/$k.o"; done
b() { kos-cc $F $3 -DSTRIP_C="\"$2\"" -c tests/vu1/far_eq.c -o "$O/$1.o"; kos-cc -o "$O/$1.elf" "$O/$1.o" "$O/dc_strip_sh4.o" "$O/dc_skin_sh4.o" "$O/dc_strip_near_sh4.o" -lm; }
C=$PWD/src/platform/dc_strip.c
b far_eq $C
git show 2cdfc4890:./src/platform/dc_strip.c > "$O/old.c"; b far_old "$O/old.c" -DFAR_OLD
sed 's/{ S.nfe = ne; nf = S.orth; }/nf = S.orth;/' $C > "$O/bk.c"; ! cmp -s $C "$O/bk.c"; b bk_far "$O/bk.c"
