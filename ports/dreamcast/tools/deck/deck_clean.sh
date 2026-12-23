#!/bin/bash
# tools/deck/deck_clean.sh -- storage keeper that runs ON the Steam Deck from cron (installed as ~/deck_clean.sh).
# The Deck's C: holds the WSL disk image. That image only grows, and WSL dies when C: is full. Space freed inside WSL is
# reused by later writes but does not come back to C:, so this deletes early and stops new jobs before C: gets tight.
#   deck_clean.sh          hourly: old disc folders, old run outputs, retired trees
#   deck_clean.sh guard    every 5 min: one df; cleans now and queues new jobs while C: is under HOLD_GB
# It never touches a tree whose build lock is held or that a process is working in.
#   ~/.deck-keep      disc folder names that are never deleted, one per line
#   ~/.deck-retired   worktree names whose stream is finished: the whole Deck tree goes (the laptop has the source)
# Set DRY=1 to print what would be deleted.
HOLD_GB=${HOLD_GB:-6}; KEEP_DISCS=${KEEP_DISCS:-4}; RUN_AGE_MIN=${RUN_AGE_MIN:-360}
DESK=/mnt/c/Users/wobbles/Desktop
REPO=$HOME/Desktop/unleashedps2/repo; WT=$REPO/.claude/worktrees
LOG=$HOME/deck_clean.log
renice -n 19 $$ >/dev/null; ionice -c3 -p $$
free_gb() { df -BG --output=avail /mnt/c | tail -1 | tr -dc 0-9; }
say() { echo "$(date +%m-%d_%H:%M) $*" >> "$LOG"; }
del() { say "${DRY:+would }delete $1"; [ -n "$DRY" ] || rm -rf --one-file-system -- "$1"; }
in_use() { local l; for l in /proc/[0-9]*/cwd; do case "$(readlink "$l" 2>/dev/null)/" in "$1"/*) return 0;; esac; done; return 1; }

hold() {   # take the free job slots until C: recovers: running jobs go on, new ones queue
  local k
  for k in 0 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15; do
    ( exec 8>"$HOME/.deck-build-slot.$k"; flock -n 8 || exit 0
      while [ "$(free_gb)" -lt "$HOLD_GB" ]; do sleep 60; done ) </dev/null >/dev/null 2>&1 &
  done
}

if [ "$1" = guard ]; then
  f=$(free_gb); [ -n "$f" ] && [ "$f" -lt "$HOLD_GB" ] || exit 0
  say "GUARD: C: $f GB free, under $HOLD_GB: cleaning, new jobs queue"
  hold; KEEP_DISCS=1; RUN_AGE_MIN=60
fi
exec 7>"$HOME/.deck_clean.lock"; flock -n 7 || exit 0
before=$(free_gb)

# 1. Disc folders on the Windows desktop (the only deletion that gives space back to C: at once). Only folders that
#    hold nothing but disc files; one being copied right now (newer than 30 min) neither counts nor goes.
n=0
while IFS= read -r d; do
  [ -d "$d" ] || continue
  grep -qxF "$(basename "$d")" "$HOME/.deck-keep" 2>/dev/null && continue
  ls -A "$d" | grep -qvE '^(disc\.gdi|track0[0-9]\.(bin|raw)|README\.txt|SHA1SUMS?(\.txt)?)$' && continue
  [ -n "$(find "$d" -maxdepth 1 -mmin -30 -print -quit)" ] && continue
  if [ -n "$(ls -A "$d")" ]; then n=$((n+1)); [ $n -le "$KEEP_DISCS" ] && continue; fi
  del "$d"
done < <(ls -dt "$DESK"/SonicUnleashedDC*/ 2>/dev/null | sed 's|/$||')

# 1b. Worker processes a re-executed gamelink.py left behind (~400 MB per build; fixed in gamelink.py reexec(), older
#     branches still leak). Only orphans: parent is init, a multiprocessing helper by its command line, in one of our trees.
for d in /proc/[0-9]*; do
  p=${d#/proc/}; c=$(tr '\0' ' ' < "$d/cmdline" 2>/dev/null)
  case "$c" in *"from multiprocessing.spawn import spawn_main"*|*"from multiprocessing.resource_tracker import main"*) ;; *) continue;; esac
  [ "$(awk '/^PPid:/ {print $2}' "$d/status" 2>/dev/null)" = 1 ] || continue
  case "$(readlink "$d/cwd")" in "$WT"/*) say "${DRY:+would }stop orphan worker $p"; [ -n "$DRY" ] || kill "$p";; esac
done

# 2. Trees: skipped when busy. The tree's build lock is held meanwhile, so no build can start under the deletion.
for t in "$WT"/*/; do
  t=${t%/}; p=$t/ports/dreamcast; [ -d "$p/.deck-jobs" ] || continue
  (
    exec 6>>"$p/.deck-jobs/build.lock"; flock -n 6 || exit 0
    [ -d "$p/.deck-jobs/seeding" ] && exit 0
    in_use "$t" && exit 0
    if grep -qxF "$(basename "$t")" "$HOME/.deck-retired" 2>/dev/null; then del "$t"; exit 0; fi
    find "$p"/build-deck-run "$p"/build-snap -mindepth 1 -maxdepth 1 -mmin +"$RUN_AGE_MIN" 2>/dev/null |
      while IFS= read -r x; do del "$x"; done
  )
done
say "clean: C: $before -> $(free_gb) GB free, WSL $(df -BG --output=used / | tail -1 | tr -dc 0-9) GB used"
tail -n 300 "$LOG" > "$LOG.t" && mv "$LOG.t" "$LOG"
