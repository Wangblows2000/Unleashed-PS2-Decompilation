#!/bin/bash
# order_offline.sh DIR: DIR/text_order.txt (for src/gametext/text_order.txt) from DIR/unleashed.elf + DIR/native_secs.txt of a NOSTATS=1 build and the
# kept traces of an older ELF, on the laptop, without anybody watching. rc 0: the list is there and beats the ELF's own layout in Egg Base, which is not
# searched. Any other rc: no list, keep the present one. One process at a time, files under DIR only (deleted at the end), the traces come from the
# disk through hdd.sh, one scene after the other.
# TRACES: folder with sym.elf and SCENE.trc / .dtr of code with the two passes (dc_strip_plain, plain_go, the queue): a function that is in no trace is not
# placed (the log warns for the strip path's);  SECONDS_SEARCH: 420;  SCENES: "dr n3 m60 tut"
set -e -o pipefail
D=$(cd "${1:?DIR}" && pwd); H=$(cd "$(dirname "$0")" && pwd); R=${TRACES:-/home/wobbles/dcport/order-traces/c21pre}
W=$D/work; rm -rf "$W"; mkdir -p "$W/t"; rm -f "$D/text_order.txt"; trap 'rm -rf "$W"' EXIT
exec > "$D/order.log" 2>&1
export TMPDIR=$W PATH=$PATH:/opt/toolchains/sh-elf/bin PYTHONDONTWRITEBYTECODE=1; h=; [ ! -x /dev/shm/hdd.sh ] || h=/dev/shm/hdd.sh
date +%T; test -s "$D/unleashed.elf"; test -s "$D/native_secs.txt"
test -s "$R/sym.elf" || { echo "no traces in $R"; exit 1; }; echo "traces: $R"
sh-elf-objcopy -g --keep-file-symbols "$D/unleashed.elf" "$W/new.elf"; $h cp "$R/sym.elf" "$W/old.elf"
scene() {   # scene NAME: $W/t/NAME.trc / .dtr with the addresses of the new ELF
  $h cp "$R/$1.trc" "$R/$1.dtr" "$W/"
  python3 -c 'import os, sys; sys.path.insert(0, sys.argv[1]); import order_text as T
w, n = sys.argv[2:]; o = T.translate(w + "/" + n, w + "/old.elf", w + "/new.elf", w + "/t")
for e in (".trc", ".dtr"): os.replace(o + e, w + "/t/" + n + e)' "$H" "$W" "$1"
  rm "$W/$1.trc" "$W/$1.dtr"; echo "$(date +%T) $1, $(du -sm "$W" | cut -f1) MB"; }
S=; for s in ${SCENES:-dr n3 m60 tut}; do scene $s; S="$S $W/t/$s"; done
: > "$W/list"
python3 "$H/order_text.py" "$W/new.elf" $S --sections "$D/native_secs.txt" -o "$W/list" --seconds ${SECONDS_SEARCH:-420} --seeds 1 --scratch
rm -rf "$W"/t/*; echo "$(date +%T) searched"; scene egb
python3 "$H/order_text.py" "$W/new.elf" "$W/t/egb" --sections "$D/native_secs.txt" --check -o "$W/list" 2>&1 | tee "$W/check"
python3 -c 'import re, sys
m = re.search(r"I misses (\d+) in the ELF -> (\d+) at the start order; D cost \(.*?\) (\d+) -> (\d+)", open(sys.argv[1]).read()); a, b, c, d = map(int, m.groups())
print("Egg Base, not searched: I-misses %d -> %d (%+.1f %%), D cost %d -> %d (%+.1f %%)" % (a, b, 100 * (b - a) / a, c, d, 100 * (d - c) / c))
sys.exit(0 if b + d < 0.98 * (a + c) else "not better by 2 %: no list")' "$W/check"
n=$(grep -c '@' "$W/list"); [ "$n" -ge 400 ]
for f in dc_strip_plain plain_go gs_pvr_tp_flush dc_strip_run; do   # hot in every stage: missing = the traces are older than this code
  grep -qE "^\+?([a-z0-9_]+\.o:)?$f(\.[a-z0-9.]+)? *(@|\$)" "$W/list" || echo "WARNING: $f is not in the list"; done
mv "$W/list" "$D/text_order.txt"; echo "$(date +%T) $D/text_order.txt, $n items"
