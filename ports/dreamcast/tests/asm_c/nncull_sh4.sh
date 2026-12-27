#!/bin/sh
# The assembly kernels of src/platform/dc_nncull.c on the SH-4 (Flycast): tests/asm_c/nncull_sh4.c.
# usage (from ports/dreamcast, after . ./env.sh): sh tests/asm_c/nncull_sh4.sh [OUTDIR]     (BUILD=1: only the program)
set -e
cd "$(dirname "$0")/../.."
O=${1:-build/nncull_sh4}; mkdir -p $O
sed -n '/^NC_INLINE uint32_t nc_four/,/^}/p; /^NC_INLINE uint32_t nc_box4/,/^}/p' ${SRC:-src/platform/dc_nncull.c} > $O/k.h
kos-cc -Os -Wall -ffp-contract=off -fno-math-errno -mno-ieee -I$O -o $O/t.elf tests/asm_c/nncull_sh4.c
[ -z "$BUILD" ] || exit 0
OUT=$O/run sh tools/run_flycast.sh $O/t.elf 30000 "NNCULL_SH4 DONE" > $O/log 2>&1 || true
grep -a NNCULL_SH4 $O/run/serial.txt | grep -v DONE
grep -aq 'NNCULL_SH4 PASS' $O/run/serial.txt
