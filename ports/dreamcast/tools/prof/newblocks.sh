#!/bin/bash
# newblocks.sh TRACES [LAST.elf|"" [MORE...]]: src/mem/blocks.txt made again for the tree as it is, from the newest traces.  Once a batch, before the order search (a function's size changes with it).
# No emulator, no build of the game; on the Deck, see docs/BUILD_PERF.md "Rare blocks".
# LAST.elf: a link of this very tree, with the list as it is: every function it reports as changed ("blkmiss:"), translated or native, gets its line by comparing machine code
# (blkalign.py, one to three minutes); then link again.  Without it: the native files by source line, compiled here (ten minutes), exact and the better way for native code; translated functions keep their old lines.
# There blkcheck.py walks every native function in both orders at the end; one it cannot show to be the same program gets an open line (GCC's order).
# MORE: further trace folders (older ones, the bosses): the blocks that run there join the lines, in the second way by source line where the folder has SOURCE, else by machine code.  Newest traces first.
# TRACES: folder with sym.elf, *.trc (tools/prof/cachesim traces of it) and, for the second way, SOURCE: line 1 the commit or .tgz sym.elf was built from, line 2 its make variables
# (NOSTATS= with statistics, NOSTATS=1 without).  ONLY=a.c,b.c: only these native files (second way).  SCENES="k07 s18": only these traces.  WEIGHT="4E=4,2E=4": calls in those traces count four times (second way).  A failure leaves the old list.
cd "$(dirname "$0")/../.." || exit 1
R=${1:?folder with the traces}; E=$2; L=src/mem/blocks.txt; [ -s "$R/sym.elf" ] && { [ -n "$E" ] || [ -s "$R/SOURCE" ]; } || { echo "newblocks: no $R/sym.elf or $R/SOURCE"; exit 1; }
[ -n "$E" ] || { read -r SRC; read -r VARS; } < "$R/SOURCE"; case $SRC in *.tgz) [ -f "$SRC" ] || SRC=$R/$SRC;; esac
P=(); for s in ${SCENES:-$(cd "$R" && ls *.trc | sed 's/\.trc$//')}; do [ -s "$R/$s.trc" ] && P+=("$R/$s"); done; [ ${#P[@]} -gt 0 ] || { echo "newblocks: no traces"; exit 1; }
echo "newblocks: $(date +%T) sources $SRC $VARS, ${#P[@]} traces"
. ./env.sh > /dev/null 2>&1
if [ -n "$E" ]; then
  T=$(mktemp) && cp $L "$T" && nice -n 15 python3 -B tools/prof/blkalign.py "$R/sym.elf" "$E" "${P[@]}" -o "$T" && cp "$T" $L || { rm -f "$T"; exit 1; }
else
  [ -d "$(sh-elf-g++ -print-file-name=plugin)/include" ] || export PATH=/opt/toolchains/sh-elf/bin:$PATH
  D=${DIR:-/dev/shm/blocklist}; mkdir -p "$D" || exit 1; rm -f "$D"/{blocks.txt,open.elf,new.elf,check.txt}; cp $L "$D/before.txt"
  ALSO=(); for M in "${@:3}"; do [ -s "$M/SOURCE" ] && ALSO+=(--also "$M"); done
  nice -n 15 python3 -B tools/prof/blklines.py "$SRC" "$R/sym.elf" "${P[@]}" --tmp "$D" --jobs "${JOBS:-2}" --old-vars "${VARS:-NOSTATS=1}" --weight "$WEIGHT" "${ALSO[@]}" ${ONLY:+--only "$ONLY"} && [ -s "$D/blocks.txt" ] && [ -s "$D/open.elf" ] || { echo "newblocks: no list"; exit 1; }
  cp "$D/blocks.txt" $L; E=$D/open.elf; T=$(mktemp) && cp $L "$T" || exit 1   # open.elf: the native files as they are, every function with its blocks
fi
shift; shift; for M in "$@"; do [ -n "$D" ] && [ -s "$M/SOURCE" ] && continue   # a folder that fails leaves the list as it was before it
  Q=(); for s in ${SCENES:-$(cd "$M" && ls *.trc | sed 's/\.trc$//')}; do [ -s "$M/$s.trc" ] && Q+=("$M/$s"); done; [ ${#Q[@]} -gt 0 ] || Q=($(ls "$M"/*.trc | sed 's/\.trc$//'))
  echo "newblocks: $(date +%T) and $M, ${#Q[@]} traces"; nice -n 15 python3 -B tools/prof/blkalign.py "$M/sym.elf" "$E" "${Q[@]}" --add -o "$T" && cp "$T" $L || cp $L "$T"
done; rm -f "$T"
# functions that ran and have no line: open ones, so that the next link says where their blocks lie (first way only: 2,000 lines, and as many units to compile again)
[ -n "$D" ] || { T=$(mktemp) && cp $L "$T" && python3 -B tools/prof/blocks.py --open "$R/sym.elf" "${P[@]}" -o "$T" && awk '/^#/ { next } FILENAME == ARGV[1] { have[$1] = 1; next } !($1 in have)' $L "$T" > "$T.new" \
  && { cat $L "$T.new" | LC_ALL=C sort -s -k1,1 > "$T.all"; grep '^#' $L > "$T"; grep -v '^#' "$T.all" >> "$T"; cp "$T" $L; echo "newblocks: $(date +%T) $(grep -vc '^#' $L) lines, $(wc -l < "$T.new") of them open"; }
rm -f "$T" "$T.new" "$T.all"; }
[ -n "$D" ] || exit 0
back() { echo "newblocks: $*: the list stays as it was"; cp "$D/before.txt" $L; exit 1; }
nice -n 15 python3 -B tools/prof/blklines.py --pack $L --tmp "$D" --jobs "${JOBS:-2}" && [ -s "$D/new.elf" ] || back "no packed link"
nice -n 15 python3 -B tools/prof/blkcheck.py "$D/new.elf" "$D/open.elf" $L > "$D/check.txt" 2>&1; grep -q '^blkcheck: taken as calls' "$D/check.txt" || { tail -n 3 "$D/check.txt"; back "blkcheck.py failed"; }
grep -E '^blkcheck: +[0-9]+ ' "$D/check.txt"; sed -n 's/^blkcheck: \(_[^ :]*\): .*/\1/p' "$D/check.txt" | sort -u > "$D/off.txt"; N=$(wc -l < "$D/off.txt"); [ "$N" -le 40 ] || back "$N functions not shown to be the same"
awk 'FILENAME == ARGV[1] { off[$1] = 1; next } !($1 in off) { print; next } !done[$1]++ { print $1, "0 0 0" }' "$D/off.txt" $L > "$D/list.txt" && [ -s "$D/list.txt" ] && cp "$D/list.txt" $L || back "no list"
echo "newblocks: $(date +%T) checked; in GCC's order: $N ($(tr '\n' ' ' < "$D/off.txt"))"
