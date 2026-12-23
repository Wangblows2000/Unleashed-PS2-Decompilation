#!/bin/bash
# reorder.sh TAG [STEP]: src/gametext/text_order.txt made again for this tree, in one go (docs/SH4_PERF.md "Placement of the hot functions").
# Run it on the laptop in the port root of the tree to order (its Deck tree is used, nothing else may build in it); 2-3 h, resumable: STEP = 1-6.
#  1 build with the present order file (PROF=1 NOSTATS=1), kept as build-snap/TAG0   2 traces of Dragon Road, night 0x3C, tutorial (tests/input/order)
#  3 search the items and their order   4 link with it   5 the same items rearranged in the relinked layout   6 build, misses before / after, the same runs, ab.py
# FLYCAST_PRIO=0 in the environment: its emulator runs go first in the queue (lead only).
# Leaves the new text_order.txt in the working tree, uncommitted; results in build-order/TAG.log and on the Deck in build-deck-run/TAG{0,2}_SCENE.
set -e
T=${1:?TAG}; S=${2:-1}; cd "$(dirname "$0")/../.."; P=$PWD; D=tools/deck/deck.sh; export DECK_TREE=$(git rev-parse --show-toplevel)
O=src/gametext/text_order.txt; mkdir -p build-order; exec > >(tee -a build-order/$T.log) 2>&1; Q="PROF=1 NOSTATS=1"
r() { local i; for i in 1 2 3 4 5; do timeout 150 ssh -o ConnectTimeout=100 -o ControlPath=none dcdeck "cd '$P' && { $1; }" </dev/null && return 0; [ $? = 255 ] || [ $? = 124 ] || return 1; sleep 60; done; return 1; }
go() {      # go build|run TAG ARGS: deck.sh, again when the link dropped before the job was there
  local c=$1 t=$2 i; shift 2; r "rm -f .deck-jobs/$t.rc .deck-jobs/$t.nonce"
  for i in 1 2 3 4 5; do $D $c $t "$@" && return 0; sleep 60; r "test -f .deck-jobs/$t.nonce" && { echo "$t is there"; return 0; }; done; return 1; }
job() {     # job TAG...: wait for all of them (a poll every 3 minutes), stop at the first that failed
  local t rc; for t in "$@"; do until rc=$(r "cat .deck-jobs/$t.rc 2>/dev/null || true") && [ -n "$rc" ]; do sleep 180; done
    echo "$(date +%T) $t rc $rc"; [ "$rc" = 0 ] || { r "tail -5 .deck-jobs/$t.log" || true; exit 1; }; done; }
runs() {    # runs BUILD GDI ELF TRACE: the three scenes at once
  local s m j=; for s in dr n3 tut; do
    case $s in dr) m='mark=bench:run_start@0;updates=300';; n3) m='mark=bench:run_start@60;updates=150';; tut) m='mark=hwm:run@60;updates=150';; esac
    j="$j $1_$s"; r "test -f .deck-jobs/$1_$s.nonce && [ \"\$(cat .deck-jobs/$1_$s.rc 2>/dev/null || echo 0)\" = 0 ]" && { echo "$1_$s runs or has run"; continue; }
    DECK_NOSYNC=1 go run $1_$s -- env FLYCAST_PRIO=${FLYCAST_PRIO:-1} FLYCAST_GDLAT=0 FLYCAST_MEM=2000 '"PATH=$PATH:/opt/toolchains/sh-elf/bin"' sh tools/prof/updrun.sh $1_$s tests/input/order/$s.pad $2 $3 "'$m$4'" "''"; done
  job $j; r "cd build-deck-run; wc -l $1_{dr,n3,tut}/cachesim_0.upd; grep -h ^RESULT $1_{dr,n3,tut}/result.txt; grep -cE 'PVR-GUARD|^FAULT|HANG' $1_{dr,n3,tut}/serial.txt || true"; }
order() {   # order TAG ELF PREFIX_OF_WINDOWS ARGS...
  local t=$1 e=$2 w=$3; shift 3
  DECK_NOSYNC=1 go run $t -- "cp $O build-order-$T.txt && env" '"PATH=$PATH:/opt/toolchains/sh-elf/bin"' python3 tools/prof/order_text.py $e ${w}build-deck-run/${T}0_{dr,n3,tut}/cachesim_0 "$@" -o build-order-$T.txt; job $t; r "cat .deck-jobs/$t.log"; }
get() { r "cat build-order-$T.txt" > build-order/$T.txt; grep -c '@' build-order/$T.txt; cp build-order/$T.txt $O; }
B=build-snap/${T}0
[ $S -gt 1 ] || { go build ${T}0 gdi $Q; job ${T}0; r "mkdir -p $B && rm -rf $B/gdi && cp -a build/gdi build/unleashed.elf $B/ && df -h /mnt/c | tail -1"; cp $O build-order/$T.old; }
[ $S -gt 2 ] || runs ${T}0 $B/gdi/disc.gdi $B/unleashed.elf ';trace=3'
[ $S -gt 3 ] || { order ${T}o1 $B/unleashed.elf '' --seconds 600 --seeds 2; get; }
[ $S -gt 4 ] || { go build ${T}1 build/unleashed.elf $Q; job ${T}1; }
[ $S -gt 5 ] || { order ${T}o2 build/unleashed.elf $B/unleashed.elf: --seconds 400 --seeds 2 --keep; get; }
go build ${T}2 gdi $Q; job ${T}2; r "grep -h 'cold_head\|cold: head' .deck-jobs/${T}2.log || true; sh-elf-size $B/unleashed.elf build/unleashed.elf || /opt/toolchains/sh-elf/bin/sh-elf-size $B/unleashed.elf build/unleashed.elf"
DECK_NOSYNC=1 go run ${T}c -- env '"PATH=$PATH:/opt/toolchains/sh-elf/bin"' python3 tools/prof/order_text.py build/unleashed.elf $B/unleashed.elf:build-deck-run/${T}0_{dr,n3,tut}/cachesim_0 --check; job ${T}c; r "cat .deck-jobs/${T}c.log"
runs ${T}2 build/gdi/disc.gdi build/unleashed.elf ''
for s in dr n3 tut; do for a in '' --state; do echo "== $s ab.py $a"; r "python3 tools/prof/ab.py build-deck-run/${T}0_$s/cachesim_0.upd build-deck-run/${T}2_$s/cachesim_0.upd $a" || true; done; done
# night never repeats a state between two runs: medians of all updates
r "python3 -c 'import sys; sys.path.insert(0, \"tools/prof\"); import ab
for s in (\"dr\", \"n3\", \"tut\"):
    a, b = ([x[\"busy\"] for x in ab.load(\"build-deck-run/${T}%d_%s/cachesim_0.upd\" % (k, s))] for k in (0, 2))
    print(s, \"median busy, all updates: %.1f -> %.1f\" % (ab.med(a)[0], ab.med(b)[0]), \"+-\", \"%.2f %.2f\" % (ab.med(a)[1], ab.med(b)[1]))'"
