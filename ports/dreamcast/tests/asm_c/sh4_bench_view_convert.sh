#!/bin/sh
# Build tests/asm_c/bench_view_convert.c against the original src/platform/dc_gs_pvr.c and the patched copy
# (src/prof/patches/dc_gs_pvr_view_convert.patch applied to a temp copy), run both in flycast, compare checksums.
# usage (from ports/dreamcast): tools/memguard.sh 1500 sh tests/asm_c/sh4_bench_view_convert.sh
set -e
cd "$(dirname "$0")/../.."
. ./env.sh >/dev/null 2>&1
O=build-sh4/vc; mkdir -p $O
cp src/platform/dc_gs_pvr.c $O/dc_gs_pvr.orig.c
cp src/platform/dc_gs_pvr.c $O/dc_gs_pvr.new.c
patch -s $O/dc_gs_pvr.new.c < src/prof/patches/dc_gs_pvr_view_convert.patch
for v in orig new; do
  kos-cc -O2 -Wall -Wno-unused-function -Isrc -Isrc/platform -DVC_SRC="\"$PWD/$O/dc_gs_pvr.$v.c\"" -c tests/asm_c/bench_view_convert.c -o $O/bench_$v.o
  kos-cc -o $O/bench_$v.elf $O/bench_$v.o
done
for v in orig new; do
  OUT=$O/run_$v WALL=300 TMO=360 tools/run_flycast.sh $O/bench_$v.elf 30000 >/dev/null 2>&1 || true
  grep -a "^VC" $O/run_$v/serial.txt | tr -d '\r' > $O/$v.txt || true
done
sed 's/ [0-9]* us$//' $O/orig.txt | grep "^VC [0-9]" > $O/orig.sum; sed 's/ [0-9]* us$//' $O/new.txt | grep "^VC [0-9]" > $O/new.sum
echo "cases: $(wc -l < $O/orig.sum) orig, $(wc -l < $O/new.sum) new; differing: $(diff $O/orig.sum $O/new.sum | grep -c '^<' || true)"
grep "^VCT" $O/orig.txt | sed 's/^/orig /'; grep "^VCT" $O/new.txt | sed 's/^/new  /'
