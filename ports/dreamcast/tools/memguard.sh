#!/bin/sh
# memguard.sh <max-MiB> cmd args...  -- run a port job in a memory-capped systemd user scope.
# All port jobs share dcport.slice (default 5400 MiB high / 6144 MiB max RAM, 768 MiB swap; raised 2026-12-09, user: use more of the hardware, then "raise the shared memory cap to 6GB"), leaving ~1.5 GiB for the
# desktop, the Claude processes and page cache. A runaway is OOM-killed inside its own cgroup instead of swap-thrashing
# the laptop (freezes 2026-12-07/08: 3 agents each linked the whole game at once, ~1.1 GB ld RSS each).
# Whole-game links are limited machine-wide (MEMGUARD_SLOTS at once, default 4): MEMGUARD_EXCL=<name> (auto-set to "gamelink" for commands that link the
# game: objs.list, game_r.o, Makefile.game, game.mk, link_game) waits for the lock $XDG_RUNTIME_DIR/dcport-<name>.
# Without systemd user scopes it runs the command unguarded (still exclusive).
max=$1; shift
# `memguard.sh N env MEMGUARD_EXCL=x cmd` (the documented whole-game-link form) sets the variable for cmd only: take the
# lock here as well (without this the env form ran unlocked)
if [ "$1" = env ]; then for a in "$@"; do case "$a" in MEMGUARD_EXCL=*) : "${MEMGUARD_EXCL:=${a#MEMGUARD_EXCL=}}";; esac; done; fi
case "$*" in *objs.list*|*game_r.o*|*Makefile.game*|*game.mk*|*link_game*|*unleashed.elf*) : ${MEMGUARD_EXCL:=gamelink};; esac
# MEMGUARD_SLOTS (default 4: user 2026-12-13 "allow an extra concurrent laptop build"; was 3 since 2026-12-09) holders may run at once: slot k is the lock
# dcport-<name>.<k>; the first free slot is taken, else it polls every 5 s.
if [ -n "$MEMGUARD_EXCL" ]; then
  n=${MEMGUARD_SLOTS:-4}; d=${XDG_RUNTIME_DIR:-/tmp}; said=
  while :; do
    k=0; got=
    while [ $k -lt $n ]; do
      exec 8>"$d/dcport-$MEMGUARD_EXCL.$k"
      if flock -n 8; then got=1; break; fi
      exec 8>&-; k=$((k + 1))
    done
    [ -n "$got" ] && break
    [ -z "$said" ] && { echo "memguard: waiting for one of $n '$MEMGUARD_EXCL' slots" >&2; said=1; }
    sleep 5
  done
fi
if systemd-run --user --scope -q --slice=dcport.slice true 2>/dev/null; then
  systemctl --user set-property --runtime dcport.slice MemoryHigh=${DCPORT_HIGH:-5400M} MemoryMax=${DCPORT_MAX:-6144M} \
    MemorySwapMax=${DCPORT_SWAP:-768M} 2>/dev/null
  # Disk: the laptop disk is a 7200 rpm HDD; port jobs run in the idle I/O class (mq-deadline honours it, with 10 s
  # aging against starvation) so the desktop app's own writes are never queued behind builds/emulators (2026-12-13
  # freezes: IO pressure full 49-61%).
  # CPU: port jobs run at nice 10 with CPUWeight 50 (2026-12-09 freeze: 3 emulators + links at load ~10 on 4 threads
  # starved the desktop and the Claude app; RAM was fine). The UI keeps priority; throughput is unchanged when idle.
  systemctl --user set-property --runtime dcport.slice CPUWeight=${DCPORT_CPUW:-50} 2>/dev/null
  exec systemd-run --user --scope -q --slice=dcport.slice -p MemoryMax=${max}M -p MemorySwapMax=${MEMGUARD_SWAP:-256M} -- ionice -c3 nice -n ${DCPORT_NICE:-10} "$@"
fi
exec ionice -c3 nice -n ${DCPORT_NICE:-10} "$@"
