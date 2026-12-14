#!/bin/sh
# SH-4 decode time of the COLD.BIN page codec (src/mem/dc_lzp.c) in flycast: tests/mem/lzp/run.sh PLAIN_COLD.BIN [OUT]
# Packs PLAIN with src/mem/tools/coldlz.c, links the packed file into tests/mem/lzp/bench.c (.incbin), runs it
# (tools/input/run_script.py, one emulator) and checks every decoded page's hash against PLAIN (check.py).
set -e
T=$(cd "$(dirname "$0")" && pwd); PORT=$(cd "$T/../../.." && pwd); cd "$PORT"
PLAIN=$(realpath "$1"); O=${2:-build-sh4/lzp}; mkdir -p $O; O=$(realpath $O)
cc -O2 -o $O/coldlz src/mem/tools/coldlz.c
$O/coldlz "$PLAIN" $O/COLD.CLZ
. ./env.sh >/dev/null 2>&1
printf '\t.section .rodata\n\t.balign 32\n\t.global _lzp_blob, _lzp_blob_end\n_lzp_blob:\n\t.incbin "%s"\n_lzp_blob_end:\n' "$O/COLD.CLZ" > $O/blob.S
kos-cc $KOS_CFLAGS -Isrc -Wall -O2 -o $O/bench.elf $T/bench.c $O/blob.S
printf '# tests/mem/lzp/bench.c\nset timeout 1200\nwait_serial "LZP start" 600\nwait_serial "LZP DONE" 1200\nend\n' > $O/bench.pad
python3 tools/input/run_script.py $O/bench.pad $O/bench.elf --out $O/run --wall 600 > $O/run.log 2>&1 || true
grep -E '^RESULT' $O/run.log || true
python3 $T/check.py $O/run/serial.txt "$PLAIN"
