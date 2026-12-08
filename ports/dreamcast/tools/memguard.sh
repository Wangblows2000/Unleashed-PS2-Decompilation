#!/bin/sh
# memguard.sh <max-MiB> cmd args...  -- run a port job in a memory-capped systemd user scope.
# All port jobs share dcport.slice (default 3800 MiB high / 4400 MiB max RAM, 512 MiB swap), leaving ~3 GiB for the
# desktop, the Claude processes and page cache. A runaway is OOM-killed inside its own cgroup instead of swap-thrashing
# the laptop (freezes 2026-12-07/08: 3 agents each linked the whole game at once, ~1.1 GB ld RSS each).
# Whole-game links are exclusive machine-wide: MEMGUARD_EXCL=<name> (auto-set to "gamelink" for commands that link the
# game: objs.list, game_r.o, Makefile.game, game.mk, link_game) waits for the lock $XDG_RUNTIME_DIR/dcport-<name>.
# Without systemd user scopes it runs the command unguarded (still exclusive).
max=$1; shift
# `memguard.sh N env MEMGUARD_EXCL=x cmd` (the documented whole-game-link form) sets the variable for cmd only: take the
# lock here as well (without this the env form ran unlocked)
if [ "$1" = env ]; then for a in "$@"; do case "$a" in MEMGUARD_EXCL=*) : "${MEMGUARD_EXCL:=${a#MEMGUARD_EXCL=}}";; esac; done; fi
case "$*" in *objs.list*|*game_r.o*|*Makefile.game*|*game.mk*|*link_game*|*unleashed.elf*) : ${MEMGUARD_EXCL:=gamelink};; esac
if [ -n "$MEMGUARD_EXCL" ]; then
  exec 8>"${XDG_RUNTIME_DIR:-/tmp}/dcport-$MEMGUARD_EXCL"
  flock -n 8 || { echo "memguard: waiting for exclusive '$MEMGUARD_EXCL' slot" >&2; flock 8; }
fi
if systemd-run --user --scope -q --slice=dcport.slice true 2>/dev/null; then
  systemctl --user set-property --runtime dcport.slice MemoryHigh=${DCPORT_HIGH:-3800M} MemoryMax=${DCPORT_MAX:-4400M} \
    MemorySwapMax=${DCPORT_SWAP:-512M} 2>/dev/null
  exec systemd-run --user --scope -q --slice=dcport.slice -p MemoryMax=${max}M -p MemorySwapMax=${MEMGUARD_SWAP:-256M} -- "$@"
fi
exec "$@"
