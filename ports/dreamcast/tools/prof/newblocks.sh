#!/bin/bash
# newblocks.sh TRACES [LAST.elf|"" [MORE...]]: src/mem/blocks.txt made again for the tree as it is, from the newest traces.  Once a batch, before the order search (a function's size changes with it).
# No emulator, no build of the game; on the Deck, see docs/BUILD_PERF.md "Rare blocks".
# LAST.elf: a link of this very tree, with the list as it is: every function it reports as changed ("blkmiss:"), translated or native, gets its line by comparing machine code
# (blkalign.py, one to three minutes); then link again.  Without it: the native files by source line, compiled here (ten minutes), exact and the better way for native code; translated functions keep their old lines.
# MORE: further trace folders (older ones, the bosses): the blocks that run there join the lines.  Newest traces first.
# TRACES: folder with sym.elf, *.trc (tools/prof/cachesim traces of it) and, for the second way, SOURCE: line 1 the commit or .tgz sym.elf was built from, line 2 its make variables
# (NOSTATS= with statistics, NOSTATS=1 without).  ONLY=a.c,b.c: only these native files (second way).  SCENES="k07 s18": only these traces.  A failure leaves the old list.
cd "$(dirname "$0")/../.." || exit 1
R=${1:?folder with the traces}; E=$2; L=src/mem/blocks.txt; [ -s "$R/sym.elf" ] && { [ -n "$E" ] || [ -s "$R/SOURCE" ]; } || { echo "newblocks: no $R/sym.elf or $R/SOURCE"; exit 1; }
[ -n "$E" ] || { read -r SRC; read -r VARS; } < "$R/SOURCE"; case $SRC in *.tgz) [ -f "$SRC" ] || SRC=$R/$SRC;; esac
P=(); for s in ${SCENES:-$(cd "$R" && ls *.trc | sed 's/\.trc$//')}; do [ -s "$R/$s.trc" ] && P+=("$R/$s"); done; [ ${#P[@]} -gt 0 ] || { echo "newblocks: no traces"; exit 1; }
echo "newblocks: $(date +%T) sources $SRC $VARS, ${#P[@]} traces"
. ./env.sh > /dev/null 2>&1
if [ -n "$E" ]; then
  T=$(mktemp) && cp $L "$T" && nice -n 15 python3 -B tools/prof/blkalign.py "$R/sym.elf" "$E" "${P[@]}" -o "$T" && cp "$T" $L || { rm -f "$T"; exit 1; }
else
  nice -n 15 tools/prof/blocklist.sh "$SRC" "$R/sym.elf" "${P[@]}" --old-vars "${VARS:-NOSTATS=1}" ${ONLY:+--only "$ONLY"} || exit 1
  E=${DIR:-/dev/shm/blocklist}/open.elf; T=$(mktemp) && cp $L "$T" || exit 1   # the native files as they are, every function with its blocks
fi
shift; shift; for M in "$@"; do   # a folder that fails leaves the list as it was before it
  Q=(); for s in ${SCENES:-$(cd "$M" && ls *.trc | sed 's/\.trc$//')}; do [ -s "$M/$s.trc" ] && Q+=("$M/$s"); done; [ ${#Q[@]} -gt 0 ] || Q=($(ls "$M"/*.trc | sed 's/\.trc$//'))
  echo "newblocks: $(date +%T) and $M, ${#Q[@]} traces"; nice -n 15 python3 -B tools/prof/blkalign.py "$M/sym.elf" "$E" "${Q[@]}" --add -o "$T" && cp "$T" $L || cp $L "$T"
done; rm -f "$T"
# functions that ran and have no line: open ones, so that the next link says where their blocks lie
T=$(mktemp) && cp $L "$T" && python3 -B tools/prof/blocks.py --open "$R/sym.elf" "${P[@]}" -o "$T" && awk '/^#/ { next } FILENAME == ARGV[1] { have[$1] = 1; next } !($1 in have)' $L "$T" > "$T.new" \
  && { cat $L "$T.new" | LC_ALL=C sort -s -k1,1 > "$T.all"; grep '^#' $L > "$T"; grep -v '^#' "$T.all" >> "$T"; cp "$T" $L; echo "newblocks: $(date +%T) $(grep -vc '^#' $L) lines, $(wc -l < "$T.new") of them open"; }
rm -f "$T" "$T.new" "$T.all"
