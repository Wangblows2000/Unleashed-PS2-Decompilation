#!/bin/sh
# The pair moves of put_const and gp_same on the SH-4 (Flycast): tests/asm_c/const_sh4.c.
# usage (from ports/dreamcast, after . ./env.sh): sh tests/asm_c/const_sh4.sh [OUTDIR]
set -e
cd "$(dirname "$0")/../.."
O=${1:-build/const_sh4}; mkdir -p $O
part() {   # part PREFIX ASM(0/1) VU GLUE NU
  { sed -n '/^static struct { uint32_t ok, w/p;/^enum { GP_MTX/p' src/platform/dc_gspacket.c; sed -n '/^static .* gp_same(/,/^}/p' src/platform/dc_gspacket.c
    echo "static void note_run(void) { dc_vu1_glue.noted = 0; dc_vu1_glue.undo_n = 0; dc_vu1_glue.kgen++; }"
    sed -n '/^static .* void put_const(/,/^}/p' src/platform/dc_vu1.c; } |
  sed -e "s/#ifdef __sh__/#if $2/" -e "s/\\b\\(gp_vu\\|gp_same\\|put_const\\|note_run\\|GP_MTX\\|GP_IN\\)\\b/$1_\\1/g" \
      -e "s/\\bdc_vu1_\\(noted\\|cnew\\|kgen\\)\\b/dc_vu1_glue.\\1/g" -e "s/\\bdc_vu1_glue\\b/$4/g" -e "s/\\bdc_vu1\\./$3./g" -e "s/\\bnu\\./$5./g"
}
{ part A 1 vua gla nua; part C 0 vuc glc nuc; } > $O/const_part.h
kos-cc -O2 -Wall -fno-strict-aliasing -I$O -o $O/t.elf tests/asm_c/const_sh4.c
[ -n "$BUILD" ] && exit 0
OUT=$O/run sh tools/run_flycast.sh $O/t.elf 6000 "CONST_SH4 DONE" > $O/log 2>&1 || true
grep -a CONST_SH4 $O/run/serial.txt | grep -v DONE
grep -aq 'CONST_SH4 PASS' $O/run/serial.txt
