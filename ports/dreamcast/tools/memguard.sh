#!/bin/sh
# memguard.sh <max-MiB> cmd args...  -- run a port job in a memory-capped systemd user scope.
# All port jobs share dcport.slice (default cap 5600 MiB RAM, 1 GiB swap), so the machine keeps ~2 GiB for the desktop
# and the agents themselves. A runaway compile/emulator is OOM-killed inside its own cgroup instead of swap-thrashing
# the whole laptop (2026-12-07 freeze: 4.5 GB swapped out, 0 OOM kills, 51 min wall for 5 min CPU build).
# Without systemd user scopes it runs the command unguarded.
max=$1; shift
if systemd-run --user --scope -q --slice=dcport.slice true 2>/dev/null; then
  systemctl --user set-property --runtime dcport.slice MemoryHigh=${DCPORT_HIGH:-5000M} MemoryMax=${DCPORT_MAX:-5600M} \
    MemorySwapMax=${DCPORT_SWAP:-1024M} 2>/dev/null
  exec systemd-run --user --scope -q --slice=dcport.slice -p MemoryMax=${max}M -p MemorySwapMax=${MEMGUARD_SWAP:-256M} -- "$@"
fi
exec "$@"
