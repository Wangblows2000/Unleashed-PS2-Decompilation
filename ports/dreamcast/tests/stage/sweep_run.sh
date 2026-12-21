#!/bin/bash
# sweep_run.sh BUILD UNITS [PLAY_FIELDS]: one laptop stage-sweep run of build-sweep/BUILD/{gdi,unleashed.elf}
# (UNITS = sweep_pad.py unit list, or a chain letter from sweep_chains.txt) -> build-sweep/runs/BUILD/<name>/ + .check;
# one line appended to build-sweep/runs/BUILD/done.txt. run_script.py caps the emulator (memguard, emulator slots); ionice -c3.
W=$(cd "$(dirname "$0")/../.." && pwd); B=${1:?BUILD}; U=${2:?UNITS}; PLAY=${3:-3600}
read c pf < <(awk -v c="$U" '$1 == c {print $2, $3}' $W/tests/stage/sweep_chains.txt); [ -n "$c" ] && U=$c && PLAY=${3:-${pf:-3600}}
n=$(echo "$U" | tr ":," "__" | cut -c1-40); cd $W || exit 2
mkdir -p build-sweep/pads build-sweep/runs/$B
python3 tests/stage/sweep_pad.py "$U" --play-fields $PLAY -o build-sweep/pads/$n.pad || exit 2
FLYCAST_PRIO=1 ionice -c3 python3 tools/input/run_script.py build-sweep/pads/$n.pad \
  build-sweep/$B/gdi/disc.gdi --out build-sweep/runs/$B/$n --wall ${WALL:-12000} --png-every 600 > build-sweep/runs/$B/$n.log 2>&1
echo "$(date +%H:%M) $B $U rc $? $(grep -m1 RESULT build-sweep/runs/$B/$n.log)" >> build-sweep/runs/$B/done.txt
ionice -c3 python3 tests/stage/sweep_check.py build-sweep/runs/$B/$n --elf build-sweep/$B/unleashed.elf > build-sweep/runs/$B/$n.check 2>&1
grep -E '^SWEEP' build-sweep/runs/$B/$n.check
