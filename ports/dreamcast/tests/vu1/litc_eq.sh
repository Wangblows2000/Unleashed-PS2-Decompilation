#!/bin/bash
# tests/vu1/litc_eq.sh OUTDIR: litc_eq.elf, and bk.elf with a wrong dc_lit_c (one clamp left out), which the test must show.  Needs env.sh.
# Run: tools/input/run_script.py PAD OUTDIR/litc_eq.elf --until-serial "LITC_EQ DONE"  (PAD: `wait 90000`)
set -e
cd "$(dirname "$0")/../.."; O=$1; mkdir -p $O; F="$KOS_CFLAGS -g0 -O2 -Isrc/platform -w"
git show 33f247f63:./src/platform/dc_skin_sh4.c | sed 's/_dc_\(skin\|lit\)_/_ref_dc_\1_/g; s/SEC(dc_/SEC(ref_dc_/; s/END(dc_/END(ref_dc_/' > $O/ref.c; kos-cc $F -c $O/ref.c -o $O/r.o
kos-cc $F -c src/platform/dc_strip_sh4.c -o $O/x.o; kos-cc $F -c tests/vu1/litc_eq.c -o $O/t.o
kos-cc $F -c src/platform/dc_skin_sh4.c -o $O/n.o; kos-cc -o $O/litc_eq.elf $O/t.o $O/n.o $O/r.o $O/x.o -lm
python3 - $O <<'P'
import sys
s = open('src/platform/dc_skin_sh4.c').read(); i = s.index('SEC(dc_lit_c)'); j = s.index('END(dc_lit_c)'); b = s[i:j].replace('fadd	fr11,fr1', 'nop'); assert b != s[i:j]; open(sys.argv[1] + '/bk.c', 'w').write(s[:i] + b + s[j:])
P
kos-cc $F -c $O/bk.c -o $O/b.o; kos-cc -o $O/bk.elf $O/t.o $O/b.o $O/r.o $O/x.o -lm
