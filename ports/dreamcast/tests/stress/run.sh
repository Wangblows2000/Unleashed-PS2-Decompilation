#!/bin/sh
# Run build-pvr/stress/stress.elf in flycast (same emulator slots and options as tools/run_flycast.sh) with a PNG per
# phase: the harness logs stress_phase (phase * 1000 + frame in phase) and saves ram_<v>.png at frame PNGF (26) of each phase.
# 32 MiB RAM mode (test ELF: real blob + VU1 microcode objects exceed what a 16 MiB layout leaves for KOS).
# usage: tests/stress/run.sh [ELF] [OUT]   -> OUT/{serial.txt,ram_*.png}
# flycast refuses ELF files > 16 MiB: run a stripped copy (sh-elf-strip -o X_s.elf X.elf) with SYM_ELF=X.elf
cd "$(dirname "$0")/../.."
E=${1:-build-pvr/stress/stress.elf}; O=${2:-build-pvr/stress/run}
F=${FLYCAST_DIR:-$HOME/Downloads/saturncast-linux-x64/flycast}
P=$(for p in 0 1 2 3 4 5 6 7 8 9 10 11; do printf '%d,' $((p * 1000 + ${PNGF:-26})); done | sed 's/,$//')
rm -rf "$O"; mkdir -p "$O/system/dc"
# emulator slot: the FIFO queue of tools/run_flycast.sh (only the oldest live waiter takes a free slot)
L=${XDG_RUNTIME_DIR:-/tmp}/dcport-flycast; n=0; slot=
Q=$L.q; mkdir -p "$Q"; me="${FLYCAST_PRIO:-1}$(date +%s%N).$$"; : > "$Q/$me"
while [ -z "$slot" ]; do
  head=
  for f in $(ls "$Q" | sort); do
    if kill -0 "${f##*.}" 2>/dev/null; then head=$f; break; fi; rm -f "$Q/$f"
  done
  if [ "$head" = "$me" ]; then
    for i in $(seq 0 $(( ${FLYCAST_SLOTS:-2} - 1 ))); do
      exec 9>"$L.$i"; if flock -n 9; then slot=$i; break; fi; exec 9>&-
    done
  fi
  [ -z "$slot" ] && { [ $n = 0 ] && echo "stress run.sh: waiting for a free emulator slot" >&2; n=1; sleep 2; }
done
rm -f "$Q/$me"
A=$(${KOS_CC_BASE:-/opt/toolchains/sh-elf}/bin/sh-elf-nm "${SYM_ELF:-$E}" | awk '$3 == "_stress_phase" { print $1 }')   # after the slot wait (rebuilt meanwhile); SYM_ELF: unstripped ELF of a stripped $E
# own CWD + absolute paths: concurrent emulators in one CWD could share one guest RAM (core fallback file; tools/run_flycast.sh)
R=$(pwd); AO=$(cd "$O" && pwd); AE=$(realpath "$E")
(cd "$AO" && FLYCAST_SERIAL_CONSOLE=1 timeout ${TMO:-900} "$R/tools/memguard.sh" ${FLYCAST_MEM:-1400} "$F/flycast-headless" --core "$F/flycast_libretro.so" \
  --content "$AE" --out "$AO" --system "$AO/system" --fields ${FIELDS:-8000} --wall-limit ${WALL:-800} --ram 0x$A --png-ram $P \
  --until-serial "STRESS: done" --opt reicast_hle_bios=enabled --opt reicast_threaded_rendering=disabled \
  --opt reicast_emulate_framebuffer=enabled --opt reicast_internal_resolution=640x480 --opt reicast_dc_32mb_mod=enabled > "$AO/stdout.txt" 2> "$AO/stderr.txt")
grep -h "STRESS" "$O/serial.txt" | head -40
tail -1 "$O/stderr.txt"
