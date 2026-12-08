#!/bin/sh
# run_flycast.sh <image.gdi|elf> [fields] [until-serial-text]  -> build/run/{serial.txt,last.png,...}
# Full framebuffer emulation is always on (accurate VRAM framebuffer: closest to real-hardware cost; required for benchmarking).
# RAM32=1: 32 MiB RAM-mod console (DEV ONLY: lets boot proceed while the stock 16 MiB budget is worked on;
# the shipped target is the stock 16 MiB Dreamcast, see docs/MEMORY_HEAPS.md)
# FLYCAST_FULLMMU defaults to 1: COLD=1 builds (the default since b10) page .cold through real TLB misses; without
# full MMU emulation P0 code and the PS2 data window read as garbage / zeros. FLYCAST_FULLMMU=0 for COLD=0 ELFs.
export FLYCAST_FULLMMU=${FLYCAST_FULLMMU:-1}
F=${FLYCAST_DIR:-$HOME/Downloads/saturncast-linux-x64/flycast}
O=${OUT:-build/run}; rm -rf "$O"; mkdir -p "$O/system/dc"
# at most FLYCAST_SLOTS (default 2) emulators machine-wide; each capped at 1400 MiB (tools/memguard.sh)
L=${XDG_RUNTIME_DIR:-/tmp}/dcport-flycast; n=0; slot=
while [ -z "$slot" ]; do
  for i in $(seq 0 $(( ${FLYCAST_SLOTS:-2} - 1 ))); do
    exec 9>"$L.$i"; if flock -n 9; then slot=$i; break; fi; exec 9>&-
  done
  [ -z "$slot" ] && { [ $n = 0 ] && echo "run_flycast: waiting for a free emulator slot" >&2; n=1; sleep 2; }
done
FLYCAST_SERIAL_CONSOLE=1 timeout ${TMO:-120} "$(dirname "$0")/memguard.sh" ${FLYCAST_MEM:-1400} "$F/flycast-headless" --core "$F/flycast_libretro.so" --content "$1" \
  --out "$O" --system "$O/system" --fields "${2:-600}" --wall-limit ${WALL:-100} --png-every 300 \
  --until-serial "${3:-UNLEASHED-DC: exit}" --opt reicast_hle_bios=enabled --opt reicast_threaded_rendering=disabled --opt reicast_emulate_framebuffer=enabled \
  --opt reicast_internal_resolution=640x480 \
  $( [ "${RAM32:-0}" = 1 ] && echo --opt reicast_dc_32mb_mod=enabled ) > "$O/stdout.txt" 2> "$O/stderr.txt"
grep -h "UNLEASHED" "$O/serial.txt" "$O/stdout.txt" 2>/dev/null | awk "!seen[\$0]++" | head -60
tail -1 "$O/stderr.txt"
