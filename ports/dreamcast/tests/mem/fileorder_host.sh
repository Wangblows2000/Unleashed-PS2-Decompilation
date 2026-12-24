#!/bin/sh
# Host test of the list of file pages a play asks for (src/mem/dc_fileorder.c, tools/file_order.py): sh tests/mem/fileorder_host.sh
# The list is made from one sweep (fileorder_runs.txt), the misses come from the other; how many pages are read before the play asks.
set -e
cd "$(dirname "$0")/../.."
mkdir -p build-mem
for r in 22 25; do
    awk -v r=$r '/^0x/ && $2 == r { print "#stage", $1; for (i = 3; i <= NF; i++) { split($i, a, ":"); if (!(($1, a[2]) in s)) { s[$1, a[2]] = 1; print "0:" a[2], 0 } } }' tests/mem/fileorder_runs.txt > build-mem/fo_$r.txt
    python3 tools/file_order.py build-mem/fo_$r.txt build-mem/fo_$r.inc
    gcc -O1 -g -Wall -Werror -fsanitize=address,undefined -DFO_TABLE="\"../../build-mem/fo_$r.inc\"" tests/mem/fileorder_host.c -o build-mem/fileorder_host_$r
done
build-mem/fileorder_host_22 25
build-mem/fileorder_host_25 22
