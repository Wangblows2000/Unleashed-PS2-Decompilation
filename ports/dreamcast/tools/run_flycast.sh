#!/bin/sh
# run_flycast.sh <image.gdi|elf> [fields] [until-serial-text]  -> build/run/{serial.txt,last.png,...}
# Full framebuffer emulation is always on (accurate VRAM framebuffer: closest to real-hardware cost; required for benchmarking).
# Stock 16 MiB console only (2026-12-09: RAM32=1 / the 32 MiB RAM mod is refused; see docs/MEMORY_HEAPS.md)
# FLYCAST_FULLMMU defaults to 1 (forces the core's full MMU). FLYCAST_FULLMMU=0 runs stock Flycast 2.7 behaviour (the
# core only tests that the variable exists, so 0 unsets it): full MMU from the first non-store-queue LDTLB, which
# dc_mmucheck.c issues at boot together with the TTB guard. Older builds without dc_mmucheck need FLYCAST_FULLMMU=1.
[ "${RAM32:-0}" = 1 ] && { echo "run_flycast.sh: RAM32=1 is disabled: stock 16 MiB only" >&2; exit 2; }
export FLYCAST_FULLMMU=${FLYCAST_FULLMMU:-1}
# FLYCAST_GDLAT defaults to 1: the core (~/src/flycast branch hw-gdlat, reios/gdrom_hle.cpp) delays HLE GD-ROM DMA reads
# like a real drive (2 ms/command, seek+settle+rotation 70..200 ms off-sequence, 12x CAV 1.0..1.8 MB/s by radius), so
# disc waits cost what they cost on a console (docs/GDROM.md). FLYCAST_GDLAT=0: stock HLE (no seek, ~2 MB/s).
export FLYCAST_GDLAT=${FLYCAST_GDLAT:-1}
echo "run_flycast: GD-ROM latency model FLYCAST_GDLAT=$FLYCAST_GDLAT (needs a core built from hw-gdlat; other cores ignore it)" >&2
# renderer: the host GPU when it has a native DRM driver this user may open (laptop i915: tools/input/run_script.py
# gpu_env), else llvmpipe (frontend.c's default; Deck WSL2: Flycast crashes on Mesa's d3d12 driver)
case $(basename "$(readlink -f /sys/class/drm/renderD128/device/driver 2>/dev/null)") in
  i915|xe|amdgpu) [ -r /dev/dri/renderD128 ] && [ -w /dev/dri/renderD128 ] && export LIBGL_ALWAYS_SOFTWARE=${LIBGL_ALWAYS_SOFTWARE:-0};;
esac
[ "$FLYCAST_FULLMMU" = 0 ] && unset FLYCAST_FULLMMU
F=${FLYCAST_DIR:-$HOME/Downloads/saturncast-linux-x64/flycast}
O=${OUT:-build/run}; rm -rf "$O"; mkdir -p "$O/system/dc"
# at most FLYCAST_SLOTS (default 4; user 2026-12-09: less conservative, then "add an additional emulator") emulators machine-wide; each capped at 1400 MiB (tools/memguard.sh)
# Slots are granted in FIFO order (queue $L.q/<prio><ns>.<pid>; only the oldest live waiter may take a slot), so a
# waiter cannot be starved by later runs. FLYCAST_PRIO=0 (tools/gates.sh, lead integration boots) sorts before the
# default 1, and only it may take the last slot (a gate starts at once even when validation runs hold the others). A
# waiter is identified by its pid suffix, so the queue can be reordered by renaming entries.
L=${XDG_RUNTIME_DIR:-/tmp}/dcport-flycast; n=0; slot=
Q=$L.q; mkdir -p "$Q"; me="${FLYCAST_PRIO:-1}$(date +%s%N).$$"; : > "$Q/$me"
while [ -z "$slot" ]; do
  head=
  for f in $(ls "$Q" | sort); do
    if kill -0 "${f##*.}" 2>/dev/null; then head=$f; break; fi; rm -f "$Q/$f"
  done
  if [ "${head##*.}" = "$$" ]; then
    # $L.slots: live override, raises or lowers the cap without restarting waiters (as tools/input/run_script.py)
    N=${FLYCAST_SLOTS:-4}; V=; read -r V 2>/dev/null < "$L.slots" || :; case ${V:-x} in *[!0-9]*) ;; *) N=$V;; esac; case $me in 0*) ;; *) [ $N -ge 2 ] && N=$((N - 1));; esac
    for i in $(seq 0 $((N - 1))); do
      exec 9>"$L.$i"; if flock -n 9; then slot=$i; break; fi; exec 9>&-
    done
  fi
  [ -z "$slot" ] && { [ $n = 0 ] && echo "run_flycast: waiting for a free emulator slot" >&2; n=1; sleep 2; }
done
rm -f "$Q"/*."$$"
# the emulator runs in its own directory (absolute paths): the core's RAM backing falls back to a CWD-relative file when
# another emulator is starting, and two fallbacks in one CWD share one guest RAM (tools/input/run_script.py, Popen cwd)
MG=$(cd "$(dirname "$0")" && pwd)/memguard.sh; C=$(realpath "$1"); AO=$(cd "$O" && pwd)
(cd "$AO" && FLYCAST_SERIAL_CONSOLE=1 timeout ${TMO:-120} "$MG" ${FLYCAST_MEM:-1400} "$F/flycast-headless" --core "$F/flycast_libretro.so" --content "$C" \
  --out "$AO" --system "$AO/system" --fields "${2:-600}" --wall-limit ${WALL:-100} --png-every 300 \
  --until-serial "${3:-UNLEASHED-DC: exit}" --opt reicast_hle_bios=enabled --opt reicast_threaded_rendering=disabled --opt reicast_emulate_framebuffer=enabled \
  --opt reicast_internal_resolution=640x480 ${XOPT:-} \
  $( [ "${RAM32:-0}" = 1 ] && echo --opt reicast_dc_32mb_mod=enabled ) > "$AO/stdout.txt" 2> "$AO/stderr.txt")
grep -h "UNLEASHED" "$O/serial.txt" "$O/stdout.txt" 2>/dev/null | awk "!seen[\$0]++" | head -60
tail -1 "$O/stderr.txt"
