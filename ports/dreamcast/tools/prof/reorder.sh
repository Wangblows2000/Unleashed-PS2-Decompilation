#!/bin/bash
# reorder.sh TAG [STEP [OLDTAG SCENE...]]: src/gametext/text_order.txt made again for this tree (docs/SH4_PERF.md "Placement of the hot functions").
# The whole refresh, on the laptop in the port root of the tree that holds the final build (its Deck tree is used, nothing else may build in it):
#   BUILD=build PAIR=1 FLYCAST_PRIO=0 tools/prof/reorder.sh TAG
#  1 build (PROF=1 NOSTATS=1), kept as build-snap/TAG0; with BUILD=DIR (in the Deck tree: gdi/disc.gdi + unleashed.elf) a copy of that build instead. The
#    tree's objects must be that build's and FLAGS its make arguments (default "PROF=1 NOSTATS=1"; others compile everything again)
#  2 traces of 3 updates, all scenes at once: Dragon Road (dr), Egg Base (egb), night 0x3C (n3), the night fight of mission 60 (m60), tutorial (tut)
#  3 search over the scenes without $CHECK (egb: never searched, it shows whether the order carries over); the new text_order.txt is in the working tree
#    then, uncommitted ("ORDER READY")   4 ELF linked with it, its order_check: and cold_head_check: lines, misses before / after
#  5 (only STEP 5) the same items rearranged in the relinked layout, linked again (~20 min; -2.8 % of the cache-miss cost on 45c730a86)
#  6 (STEP 6, or PAIR=1 after 4) disc, full runs of $PAIRS (dr egb) with the old and the new order, ab.py; with PAIR=1 the old ones start beside the traces
# TAG alone or with STEP 1-4 goes from there to the end of 4. A scene whose run fails is left out (dr and $CHECK must be there).
# OLDTAG SCENE...: these scenes are not run, their traces come from an earlier TAG and are moved by symbol name (a function that is new since then is missing).
# Every TAG's own traces are kept with their symbols in ~/order-traces/TAG on the Deck. Results in build-order/TAG.log.
# SCENES, CHECK, PAIRS, SEARCH (search, 600), SEEDS (2, side by side) in the environment. FLYCAST_PRIO=0: its emulator runs go first in the queue (lead only).
set -e
T=${1:?TAG}; S=${2:-1}; OT=$3; OLD=" ${*:4} "; SC=${SCENES:-dr egb n3 m60 tut}; CHECK=${CHECK-egb}; PAIRS=${PAIRS:-dr egb}; SEARCH=${SEARCH:-600}; SEEDS=${SEEDS:-2}; cd "$(dirname "$0")/../.."; P=$PWD; D=tools/deck/deck.sh; export DECK_TREE=$(git rev-parse --show-toplevel)
O=src/gametext/text_order.txt; mkdir -p build-order; exec > >(tee -a build-order/$T.log) 2>&1; Q="${FLAGS:-PROF=1 NOSTATS=1}"; KEEP=order-traces; X='"PATH=$PATH:/opt/toolchains/sh-elf/bin"'; E="env $X"
r() { local i; for i in 1 2 3 4 5; do timeout 150 ssh -o ConnectTimeout=100 -o ControlPath=none dcdeck "cd '$P' && { $1; }" </dev/null && return 0; [ $? = 255 ] || [ $? = 124 ] || return 1; sleep 60; done; return 1; }
go() {      # go build|run TAG ARGS: deck.sh, again when the link dropped before the job was there
  local c=$1 t=$2 i; shift 2; r "rm -f .deck-jobs/$t.rc .deck-jobs/$t.nonce"
  for i in 1 2 3 4 5; do $D $c $t "$@" && return 0; sleep 60; r "test -f .deck-jobs/$t.nonce" && { echo "$t is there"; return 0; }; done; return 1; }
job() {     # job TAG...: wait for all of them (a poll every 3 minutes), stop at the first that failed
  local t rc; for t in "$@"; do until rc=$(r "cat .deck-jobs/$t.rc 2>/dev/null || true") && [ -n "$rc" ]; do sleep ${POLL:-45}; done
    echo "$(date +%T) $t rc $rc"; [ "$rc" = 0 ] || { r "tail -5 .deck-jobs/$t.log" || true; [ -n "$SOFT" ] || exit 1; }; done; }
old() { [[ $OLD == *" $1 "* ]]; }
mark() { case $1 in dr|egb) echo bench:run_start 0;; n3) echo bench:run_start 60;; m60) echo bench:run_start 400;; tut) echo hwm:run 60;; esac; }   # where the window starts: text of input.log, fields after it
runs() {    # runs OUT GDI ELF PADS N MORE SCENE...: the scenes at once, N updates each (0: 300 / 150); PADS: suffix of the pad names
  local o=$1 g=$2 e=$3 p=$4 n=$5 x=$6 s m u j=; shift 6; for s in "$@"; do
    set -- $(mark $s); u=$n; [ $u != 0 ] || { case $s in dr|egb) u=300;; *) u=150;; esac; }; m="mark=$1@$2;updates=$u$x"; j="$j ${o}_$s"
    r "test -f .deck-jobs/${o}_$s.nonce && [ \"\$(cat .deck-jobs/${o}_$s.rc 2>/dev/null || echo 0)\" = 0 ]" && { echo "${o}_$s runs or has run"; continue; }
    DECK_NOSYNC=1 go run ${o}_$s -- env FLYCAST_PRIO=${FLYCAST_PRIO:-1} FLYCAST_GDLAT=0 FLYCAST_MEM=2000 "$X" sh tools/prof/updrun.sh ${o}_$s tests/input/order/$s$p.pad $g $e "'$m'" "''"; done
  [ -z "$QONLY" ] || return 0
  SOFT=1; job $j; SOFT=; for s in $j; do r "cd build-deck-run/$s; grep -h ^RESULT result.txt; echo $s \$(grep -c . cachesim_0.upd) updates, \$(grep -cE 'PVR-GUARD|^FAULT|HANG' serial.txt || true) guards / faults / hangs" || true; done; }
wins() {    # wins PREFIX [SCENE]: the windows for order_text.py, of SCENE or of all but $CHECK; PREFIX = ELF: when the program searched is not the one that was traced
  local s; for s in ${2:-$SC}; do [ -n "$2" ] || [ $s != "$CHECK" ] || continue; if old $s; then echo -n "\$HOME/$KEEP/$OT/sym.elf:\$HOME/$KEEP/$OT/$s "; else echo -n "$1build-deck-run/${T}0_$s/cachesim_0 "; fi; done; }
order() {   # order TAG ELF PREFIX_OF_WINDOWS ARGS...: the search, then $CHECK with the present and the new order
  local t=$1 e=$2 w c= o; w=$(wins "$3"); [ -z "$CHECK" ] || for o in $O build-order-$T.txt; do c="$c && echo '== $CHECK, not searched: $o' && $E python3 tools/prof/order_text.py $e $(wins "$3" $CHECK) --check -o $o"; done; shift 3
  DECK_NOSYNC=1 go run $t -- "cp $O build-order-$T.txt && $E" python3 tools/prof/order_text.py $e $w "$@" -o build-order-$T.txt "$c"; job $t; r "cat .deck-jobs/$t.log"; }
get() { r "cat build-order-$T.txt" > build-order/$T.txt; grep -q '@' build-order/$T.txt; cp build-order/$T.txt $O; echo "$(date +%T) ORDER READY: $O, $(grep -c '@' $O) items"; }
link() {    # the present order file linked; its misses against the layout before
  go build ${T}2 build/unleashed.elf $Q; job ${T}2; r "grep -h order_check: .deck-jobs/${T}2.log | tail -n 1 | grep . && { grep -h cold_head_check: .deck-jobs/${T}2.log | tail -n 1; true; }" || { echo "no order_check: line in the link's log"; exit 1; }
  local c="$E python3 tools/prof/order_text.py build/unleashed.elf $(wins $B/unleashed.elf:) --check"; [ -z "$CHECK" ] || c="$c && echo '== $CHECK, not searched' && $E python3 tools/prof/order_text.py build/unleashed.elf $(wins $B/unleashed.elf: $CHECK) --check"
  DECK_NOSYNC=1 go run ${T}c -- "$c"; job ${T}c; r "cat .deck-jobs/${T}c.log"; }
B=build-snap/${T}0
if [ $S -le 4 ]; then
  for s in $OLD; do r "test -s ~/$KEEP/$OT/sym.elf && test -s ~/$KEEP/$OT/$s.trc && test -s ~/$KEEP/$OT/$s.dtr" || { echo "no kept traces of $s under tag $OT"; exit 1; }; done
  if [ -n "$BUILD" ] && [ $S = 1 ]; then      # a copy: the link of step 4 replaces the ELF, step 6 the disc
    r "test -s $BUILD/gdi/disc.gdi && test -s $BUILD/unleashed.elf" || { echo "no build in $BUILD"; exit 1; }
    [ $BUILD = $B ] || r "rm -rf $B && mkdir -p $B && cp -a $BUILD/gdi $BUILD/unleashed.elf $B/ && df -h / | tail -1"; cp $O build-order/$T.old; S=2; fi
  [ $S -gt 1 ] || { go build ${T}0 gdi $Q; job ${T}0; r "mkdir -p $B && rm -rf $B/gdi && cp -a build/gdi build/unleashed.elf $B/ && df -h /mnt/c | tail -1"; cp $O build-order/$T.old; }
  new=; for s in $SC; do old $s || new="$new $s"; done
  if [ $S -le 2 ] && [ -n "$new" ]; then
    for s in $new; do set -- $(mark $s)
      # the fight's own moves up to the window; the others run ahead
      [ $s != m60 ] || { r "cd tests/input/order && awk '{ print } /^press Y/ && ++n == 2 { print \"release\\nwait 60\\nend\"; exit }' m60.pad > m60_trace.pad"; continue; }
      r "cd tests/input/order && sed '/^mark $1\$/q' $s.pad > ${s}_trace.pad && grep -q '^mark $1\$' ${s}_trace.pad && printf 'stick 0 -128\nwait $(($2 + 90))\nend\n' >> ${s}_trace.pad"; done
    QONLY=1 runs ${T}0 $B/gdi/disc.gdi $B/unleashed.elf _trace 4 ';trace=3' $new
    [ -z "$PAIR" ] || QONLY=1 runs ${T}A $B/gdi/disc.gdi $B/unleashed.elf '' 0 '' $PAIRS
    runs ${T}0 $B/gdi/disc.gdi $B/unleashed.elf _trace 4 ';trace=3' $new
    for s in $new; do r "test -s build-deck-run/${T}0_$s/cachesim_0.trc && test -s build-deck-run/${T}0_$s/cachesim_0.dtr && [ \"\$(cat .deck-jobs/${T}0_$s.rc)\" = 0 ]" && continue
      case $s in dr|$CHECK) echo "no traces of $s"; exit 1;; esac; echo "WITHOUT $s: its run failed"; SC=" $SC "; SC=${SC/ $s / }; new=" $new "; new=${new/ $s / }; done
    r "k=\$HOME/$KEEP/$T; mkdir -p \$k && /opt/toolchains/sh-elf/bin/sh-elf-objcopy -g --keep-file-symbols $B/unleashed.elf \$k/sym.elf && for s in $new; do for e in trc dtr; do test -s build-deck-run/${T}0_\$s/cachesim_0.\$e && cp build-deck-run/${T}0_\$s/cachesim_0.\$e \$k/\$s.\$e || exit 1; done; done; ls -l \$k"
  fi
  [ $S -gt 3 ] || { order ${T}o1 $B/unleashed.elf '' --seconds $SEARCH --seeds $SEEDS; get; }
  link
elif [ $S = 5 ]; then order ${T}o2 build/unleashed.elf $B/unleashed.elf: --seconds 400 --seeds $SEEDS --keep; get; link; fi
if [ $S = 6 ] || { [ -n "$PAIR" ] && [ $S -le 4 ]; }; then
  go build ${T}3 gdi $Q; job ${T}3
  QONLY=1 runs ${T}A $B/gdi/disc.gdi $B/unleashed.elf '' 0 '' $PAIRS
  runs ${T}B build/gdi/disc.gdi build/unleashed.elf '' 0 '' $PAIRS
  runs ${T}A $B/gdi/disc.gdi $B/unleashed.elf '' 0 '' $PAIRS
  for s in $PAIRS; do echo "== $s"; r "python3 tools/prof/ab.py build-deck-run/${T}A_$s/cachesim_0.upd build-deck-run/${T}B_$s/cachesim_0.upd --state" || true; done
  # night and tutorial seldom repeat a state between two runs: medians of all updates
  r "python3 -c 'import sys; sys.path.insert(0, \"tools/prof\"); import ab
for s in \"$PAIRS\".split():
    a, b = ([x[\"busy\"] for x in ab.load(\"build-deck-run/${T}%s_%s/cachesim_0.upd\" % (k, s))] for k in \"AB\")
    print(s, \"median busy, all updates: %.1f -> %.1f\" % (ab.med(a)[0], ab.med(b)[0]), \"+-\", \"%.2f %.2f\" % (ab.med(a)[1], ab.med(b)[1]))'"
fi
