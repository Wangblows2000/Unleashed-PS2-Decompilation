#!/bin/bash
# newblocks.sh TRACES [LAST.elf]: src/mem/blocks.txt made again for the tree as it is, from the newest traces.  Once a batch, after the merge stop and before the order search
# (a function's size changes with it).  No emulator, no build of the game; the Deck, JOBS=2: see docs/BUILD_PERF.md "Rare blocks".
# TRACES: folder with sym.elf, *.trc (tools/prof/cachesim traces of it) and SOURCE: line 1 the commit or .tgz sym.elf was built from, line 2 its make variables (NOSTATS=0 or NOSTATS=1)
# LAST.elf: the last link of this tree or a near one: translated functions get their line from it (same name and size as in sym.elf).  Without: they keep their old lines.
# ONLY=a.c,b.c: only these native files.  SCENES="k07 s18": only these traces.  A failure leaves the old list.
cd "$(dirname "$0")/../.." || exit 1
R=${1:?folder with the traces}; E=$2; L=src/mem/blocks.txt; [ -s "$R/sym.elf" ] && [ -s "$R/SOURCE" ] || { echo "newblocks: no $R/sym.elf or $R/SOURCE"; exit 1; }
{ read -r SRC; read -r VARS; } < "$R/SOURCE"; case $SRC in *.tgz) [ -f "$SRC" ] || SRC=$R/$SRC;; esac
P=(); for s in ${SCENES:-$(cd "$R" && ls *.trc | sed 's/\.trc$//')}; do [ -s "$R/$s.trc" ] && P+=("$R/$s"); done; [ ${#P[@]} -gt 0 ] || { echo "newblocks: no traces"; exit 1; }
echo "newblocks: $(date +%T) sources $SRC $VARS, ${#P[@]} traces"
nice -n 15 tools/prof/blocklist.sh "$SRC" "$R/sym.elf" "${P[@]}" --old-vars "${VARS:-NOSTATS=1}" ${ONLY:+--only "$ONLY"} || exit 1
if [ -n "$E" ]; then
  . ./env.sh > /dev/null 2>&1; T=$(mktemp) && cp $L "$T" && nice -n 15 python3 -B tools/prof/blocks.py "$E" --few 0.25 "${P[@]/#/$R/sym.elf:}" -o "$T" && cp "$T" $L; rm -f "$T"
fi
# functions that ran and have no line: open ones, so that the next link says where their blocks lie
. ./env.sh > /dev/null 2>&1; T=$(mktemp) && cp $L "$T" && python3 -B tools/prof/blocks.py --open "$R/sym.elf" "${P[@]}" -o "$T" && awk '/^#/ { next } FILENAME == ARGV[1] { have[$1] = 1; next } !($1 in have)' $L "$T" > "$T.new" \
  && { cat $L "$T.new" | LC_ALL=C sort -s -k1,1 > "$T.all"; grep '^#' $L > "$T"; grep -v '^#' "$T.all" >> "$T"; cp "$T" $L; echo "newblocks: $(date +%T) $(grep -vc '^#' $L) lines, $(wc -l < "$T.new") of them open"; }
rm -f "$T" "$T.new" "$T.all"
