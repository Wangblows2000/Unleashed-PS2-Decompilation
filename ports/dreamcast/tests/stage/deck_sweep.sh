#!/bin/bash
# deck_sweep.sh [--prep] BUILD TREE [CHAIN...]: keep the stage-sweep chains (tests/stage/sweep_chains.txt) of build BUILD alive
# on the Deck in laptop worktree TREE's Deck tree: (re)submit dead jobs (no .rc, no live process: e.g. after a WSL
# restart), fetch finished ones (no PNGs / wav) into build-sweep/runs/BUILD/. Polls every 5 min (Deck sshd penalises
# fast retries). Before the first run: pads + sweep_check.py + bench.py in TREE's build-deck-run/sweep/ and a pinned
# copy of the build (build-deck-run/sweep/BUILD/{gdi,unleashed.elf}) on the Deck, so a rebuild cannot change it mid-run.
# --prep does that (pads from sweep_pad.py, play fields from the chain line's third column, default 3600; copy of
# TREE's Deck build/) and exits.
# Log lines: SUBMIT / DONE / ALL DONE / MISSING_INPUTS.
prep=; [ "$1" = --prep ] && { prep=1; shift; }
B=${1:?BUILD}; T=$(cd "${2:?TREE}" && pwd); shift 2; D=$T/ports/dreamcast
WS=$(cd "$(dirname "$0")/../.." && pwd); W=$WS/build-sweep/runs/$B; DK=$WS/tools/deck/deck.sh; G=build-deck-run/sweep/$B
SSH='ssh -o ConnectTimeout=120'; mkdir -p $W
CH=${*:-$(awk '!/^#/ {print $1}' $WS/tests/stage/sweep_chains.txt)}
if [ -n "$prep" ]; then
  P=$WS/build-sweep/pads/deck; mkdir -p $P
  for c in $CH; do read u pf < <(awk -v c=$c '$1 == c {print $2, ($3 ? $3 : 3600)}' $WS/tests/stage/sweep_chains.txt)
    python3 $WS/tests/stage/sweep_pad.py "$u" --play-fields $pf -o $P/$c.pad || exit 2; done
  cp $WS/tests/stage/sweep_check.py $WS/tests/stage/bench.py $P/
  timeout 200 $SSH dcdeck "mkdir -p $D/$G" && timeout 600 rsync -a -e "$SSH" $P/ dcdeck:$D/build-deck-run/sweep/ && \
  timeout 900 $SSH dcdeck "cd $D && [ -f .deck-jobs/$B.rc ] && [ \$(cat .deck-jobs/$B.rc) = 0 ] && { [ -f $G/gdi/disc.gdi ] || { cp -a build/gdi build/unleashed.elf $G/ && cmp build/gdi/track03.bin $G/gdi/track03.bin; }; }" && \
  { echo "prep $B ok"; exit 0; }; echo "prep $B FAILED"; exit 2
fi
while :; do
  todo=""; for c in $CH; do [ -f $W/sw_$c.done ] || todo="$todo sw_$c"; done
  [ -z "$todo" ] && { echo "$(date +%H:%M) ALL DONE"; exit 0; }
  st=$(timeout 200 $SSH dcdeck "cd $D || exit 1; [ -f $G/gdi/disc.gdi ] || echo MISSING_INPUTS; for t in $todo; do [ -f build-deck-run/sweep/\${t#sw_}.pad ] || echo MISSING_INPUTS; if [ -f .deck-jobs/$B\$t.rc ]; then echo \$t rc\$(cat .deck-jobs/$B\$t.rc); elif pgrep -f \"[.]deck-jobs/$B\$t[.]cmd\" >/dev/null; then echo \$t alive; else echo \$t dead; fi; done" 2>/dev/null)
  [ -z "$st" ] && { sleep 300; continue; }
  echo "$st" | grep -q MISSING_INPUTS && { echo "$(date +%H:%M) MISSING_INPUTS"; exit 2; }
  echo "$st" | while read t s; do tag=$B$t
    case "$s" in
      rc*) mkdir -p $W/$t
           timeout 900 ionice -c3 rsync -a --exclude '*.png' --exclude audio.wav --exclude system -e "$SSH" dcdeck:$D/build-deck-run/$tag/ $W/$t/ && \
           timeout 300 rsync -a -e "$SSH" dcdeck:$D/build-deck-run/$tag.check dcdeck:$D/.deck-jobs/$tag.log $W/ && \
           { mv $W/$tag.check $W/$t.check; touch $W/$t.done; echo "$(date +%H:%M) DONE $t $s: $(grep '^SWEEP' $W/$t.check | awk '{print $2 $3}' | tr '\n' ' ')"; } ;;
      dead) DECK_TREE=$T DECK_NOSYNC=1 timeout 400 $DK run $tag -- "python3 tools/input/run_script.py build-deck-run/sweep/${t#sw_}.pad $G/gdi/disc.gdi --out build-deck-run/$tag --wall 14000 --png-every 600; python3 build-deck-run/sweep/sweep_check.py build-deck-run/$tag --elf $G/unleashed.elf > build-deck-run/$tag.check 2>&1" >/dev/null 2>&1
           echo "$(date +%H:%M) SUBMIT $tag (rc $?)" ;;
    esac
  done
  sleep 300
done
