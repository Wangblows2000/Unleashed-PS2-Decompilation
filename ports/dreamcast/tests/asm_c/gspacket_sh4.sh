#!/bin/sh
# The assembly copy of src/platform/dc_gspacket.c on the SH-4 (Flycast): tests/asm_c/gspacket_sh4.c.
# usage (from ports/dreamcast, after . ./env.sh): sh tests/asm_c/gspacket_sh4.sh [OUTDIR]
set -e
cd "$(dirname "$0")/../.."
O=${1:-build/gspacket_sh4}; mkdir -p $O
kos-cc -O2 -Wall -fno-strict-aliasing -Isrc -Isrc/platform -o $O/t.elf tests/asm_c/gspacket_sh4.c
OUT=$O/run sh tools/run_flycast.sh $O/t.elf 30000 "GSPACKET_SH4 DONE" > $O/log 2>&1 || true
grep -a GSPACKET_SH4 $O/run/serial.txt | grep -v DONE
grep -aq 'GSPACKET_SH4 PASS' $O/run/serial.txt
