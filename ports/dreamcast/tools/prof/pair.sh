#!/bin/bash
# pair.sh NEW BASEREF BASE [SCENE...]: timing pair on the Deck (docs/SH4_PERF.md "Before / after of the same updates"), from the port root on the laptop.
# Builds this worktree as NEW and commit BASEREF as BASE in this tree's Deck copy (PROF=1 NOSTATS=1; a build whose build-snap/TAG is there is not made again),
# runs both in the cache simulator over 300 updates of each SCENE (dr egb: tests/input/order, frame skip off) and compares them with ab.py.
# Takes two discs of 1 GB in build-snap/. e.g. tools/prof/pair.sh p4n hw-c19 p4b > build/pair.log 2>&1
set -e
N=${1:?NEW}; REF=${2:?BASEREF}; B=${3:?BASE}; shift 3; [ $# -gt 0 ] || set -- dr egb
cd "$(dirname "$0")/../.."; D=tools/deck/deck.sh; X='"PATH=$PATH:/opt/toolchains/sh-elf/bin"'
r() { local i; for i in 1 2 3 4 5; do timeout 170 ssh -o ConnectTimeout=100 -o ControlPath=none dcdeck "cd '$PWD' && { $1; }" </dev/null && return 0; [ $? = 255 ] || [ $? = 124 ] || return 1; sleep 45; done; return 1; }
job() { local rc; until rc=$(r "cat .deck-jobs/$1.rc 2>/dev/null || true") && [ -n "$rc" ]; do sleep 60; done; echo "$(date +%T) $1 rc $rc"; [ "$rc" = 0 ] || { r "tail -c 1500 .deck-jobs/$1.log"; return 1; }; }
build() { r "test -f build-snap/$1/unleashed.elf" && return; r "rm -f .deck-jobs/$1.rc"; $D build $1 PROF=1 NOSTATS=1 gdi; job $1
  r "grep -h order_check: .deck-jobs/$1.log | tail -n 1; mkdir -p build-snap/$1/gdi && cp -a build/gdi/. build-snap/$1/gdi/ && cp build/unleashed.elf build-snap/$1/ && df -h ~ | tail -1"; }
sim() { r "rm -f .deck-jobs/$1_$2.rc"; DECK_NOSYNC=1 $D run $1_$2 -- env FLYCAST_GDLAT=0 FLYCAST_MEM=2000 "$X" sh tools/prof/updrun.sh $1_$2 tests/input/order/$2.pad build-snap/$1/gdi/disc.gdi build-snap/$1/unleashed.elf "'mark=bench:run_start@0;updates=300'" "''"; }
build $N; for s in "$@"; do sim $N $s; done
( export DECK_REF=$REF; build $B ); for s in "$@"; do sim $B $s; done
for s in "$@"; do for t in $N $B; do job ${t}_$s; r "cd build-deck-run/${t}_$s; grep -h ^RESULT result.txt; echo updates \$(grep -c . cachesim_0.upd), guards / faults / hangs \$(grep -cE 'PVR-GUARD|^FAULT|HANG' serial.txt)"; done
  echo "== $s"; r "python3 tools/prof/ab.py build-deck-run/${B}_$s/cachesim_0.upd build-deck-run/${N}_$s/cachesim_0.upd"; done
