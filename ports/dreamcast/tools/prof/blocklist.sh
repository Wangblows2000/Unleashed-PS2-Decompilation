#!/bin/bash
# The rare blocks of the native C files for the tree as it is: src/mem/blocks.txt made again and checked (no trace, no build of the game).
# usage (port root of a tree that was built once: generated headers): [JOBS=7] [DIR=/dev/shm/blocklist] tools/prof/blocklist.sh OLD OLD.elf PREFIX...
#   OLD: the commit of OLD.elf, or a .tgz of its port sources (a tree without git); PREFIX.trc: cache simulator traces of OLD.elf (tools/prof/blklines.py)
# A function that blkcheck.py cannot show to be the same program with its blocks moved is taken off the list (GCC's order).  Exit 0: the new list is in
# src/mem/blocks.txt.  Not 0 (a tool failed, over 40 functions not shown): the file is as before.
cd "$(dirname "$0")/../.." || exit 1
[ $# -ge 3 ] || { sed -n 2,7p "$0"; exit 1; }
. ./env.sh >/dev/null 2>&1; [ -d "$(sh-elf-g++ -print-file-name=plugin)/include" ] || export PATH=/opt/toolchains/sh-elf/bin:$PATH
D=${DIR:-/dev/shm/blocklist}; mkdir -p "$D" || exit 1; rm -f "$D"/{blocks.txt,open.elf,new.elf,check.txt}
python3 -B tools/prof/blklines.py "$@" --tmp "$D" --jobs "${JOBS:-2}" || exit 1
[ -s "$D/blocks.txt" ] && [ -s "$D/new.elf" ] && [ -s "$D/open.elf" ] || { echo "blocklist: no list"; exit 1; }
python3 -B tools/prof/blkcheck.py "$D/new.elf" "$D/open.elf" "$D/blocks.txt" > "$D/check.txt" 2>&1
grep -q '^blkcheck: taken as calls' "$D/check.txt" || { echo "blocklist: blkcheck.py failed"; tail -n 3 "$D/check.txt"; exit 1; }
grep -E '^blkcheck: +[0-9]+ ' "$D/check.txt"
sed -n 's/^blkcheck: \(_[^ :]*\): .*/\1/p' "$D/check.txt" | sort -u > "$D/off.txt"; N=$(wc -l < "$D/off.txt")
[ "$N" -le 40 ] || { echo "blocklist: $N functions not shown to be the same: nothing changed"; exit 1; }
awk 'FILENAME == ARGV[1] { off[$1] = 1; next } !($1 in off)' "$D/off.txt" "$D/blocks.txt" > "$D/list.txt" && [ -s "$D/list.txt" ] || exit 1
cp "$D/list.txt" src/mem/blocks.txt && echo "blocklist: $(grep -vc '^#' src/mem/blocks.txt) functions, left in GCC's order: $N ($(tr '\n' ' ' < "$D/off.txt"))"
