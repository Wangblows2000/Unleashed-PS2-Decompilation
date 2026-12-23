#!/bin/bash
# fastpads.sh DISC.gdi OUTDIR LABEL PAD... [-- run_script.py arguments]: any number of pads on one disc, one after the other. The
# first boots it and leaves a save state at its step LABEL (`mark` or `png`; stage pads: title_menu); the others start there
# (run_script.py --fast). Output: OUTDIR/<pad name>, .log beside it. Exit status: the number of runs that failed.
disc=$1 out=$2 label=$3; shift 3; pads=(); bad=0
while [ $# -gt 0 ] && [ "$1" != -- ]; do pads+=("$1"); shift; done; shift
mkdir -p "$out"
for p in "${pads[@]}"; do
  n=$(basename "$p" .pad)
  python3 "$(dirname "$0")/run_script.py" "$p" "$disc" --out "$out/$n" --fast "$label" "$@" > "$out/$n.log" 2>&1 || bad=$((bad + 1))
  echo "$n: $(grep -E '^RESULT|error' "$out/$n.log" | tail -1) $(grep -oE 'wall [0-9]+ s' "$out/$n.log")"
done
exit $bad
