#!/bin/bash
# neworder.sh ELF SECS "TRACES" "HELD BACK" OUT [SECONDS] [SEEDS] [START]: src/gametext/text_order.txt searched for one batch, ~25 minutes at 3 starts of 900 s, 2.5 GB of RAM: the Deck.
# Order of a batch: merge stop, tools/prof/newblocks.sh (blocks.txt: sizes change), build and link, this on that ELF, OUT copied to src/gametext/text_order.txt, link again.
# ELF, SECS: unleashed.elf and build/native_secs.txt of the link (a near older one does: items go by name, one that outgrew its place goes behind the list)
# TRACES: windows FOLDER/NAME (.trc + .dtr, FOLDER/sym.elf = the ELF they were made with); one named twice counts twice.  HELD BACK: windows that are not searched on: the honest figure,
# also for the tree's present list.
# START: an earlier batch's OUT: the search starts there (sizes changed a little: 200 SECONDS do)
# RAM: 2.5 GB with 28 windows in the search at SAMPLE 3 (every third slice), 0.4 GB for each of MOVES (3) windows moved at a time
cd "$(dirname "$0")/../.." || exit 1; . ./env.sh > /dev/null 2>&1
E=${1:?ELF}; S=${2:?native_secs.txt}; O=${5:?OUT}; W=$(mktemp -d) || exit 1; trap 'rm -rf "$W"' EXIT; export TMPDIR=$W; T=tools/prof; mkdir "$W/t"; cp src/gametext/text_order.txt "$W/now"
sh-elf-objcopy -g --keep-file-symbols "$E" "$W/new.elf" || exit 1
move() { nice -n 10 python3 -B -c 'import os, sys; sys.path.insert(0, "tools/prof"); import order_text as T
o = T.translate(sys.argv[1], os.path.dirname(sys.argv[1]) + "/sym.elf", sys.argv[2], sys.argv[3])
for e in (".trc", ".dtr"): os.replace(o + e, sys.argv[3] + "/" + os.path.basename(sys.argv[1]) + e)' "$1" "$W/new.elf" "$W/t" || echo "neworder: $1 FAILED"; }
for w in $(printf '%s\n' $3 $4 | sort -u); do while [ "$(jobs -rp | wc -l)" -ge "${MOVES:-3}" ]; do sleep .2; done; move "$w" & done; wait      # 0.4 GB each
A=(); for w in $3; do A+=("$W/t/${w##*/}"); done; : > "$W/list"
nice -n 10 python3 -B $T/order_text.py "$W/new.elf" "${A[@]}" --sections "$S" -o "$W/list" --seconds "${6:-900}" --seeds "${7:-3}" --scratch --sample "${SAMPLE:-3}" ${8:+--start "$8"} || exit 1
cp "$W/list" "$O"
for w in $4; do for l in list now; do echo "neworder: held back ${w##*/}, $l"; nice -n 10 python3 -B $T/order_text.py "$W/new.elf" "$W/t/${w##*/}" --sections "$S" --check -o "$W/$l"; done; done
echo "neworder: $(date +%T) $O, $(grep -c '@' "$O") items"
