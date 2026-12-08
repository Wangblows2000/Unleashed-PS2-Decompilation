#!/bin/sh
# Scripted game run with RAM watches (memory-card flow analysis). Like tools/input/run_script.py (same options,
# emulator slots, memguard), but on the private frontend build-vmu/fe/flycast-headless-watch (tests/vmu/mkwatch.py):
# extra arguments are frontend options (--watch NAME=ADDR[,OFF..], --watch-range NAME=ADDR:LEN, --ramdump-at F,..).
#   sh tests/vmu/run_watch.sh SCRIPT GDI SYS OUT [frontend options...]
#   env: FULLMMU=1 RAM32=1 FIELDS=36000 WALL=1400 TMO=1500 FRESH=1 (delete SYS first) A1=VMU|None PNG=600
# Output in OUT: watch.log, ram_*.bin, input.log, serial.txt, harness.txt (no pass/fail verdict: read the logs).
S=$1; G=$2; SYS=$3; O=$4; shift 4
F=${FLYCAST_DIR:-$HOME/Downloads/saturncast-linux-x64/flycast}
H=build-vmu/fe/flycast-headless-watch
if [ ! -x $H ] || [ tests/vmu/mkwatch.py -nt $H ] || [ build-input/flycast-headless-input.c -nt $H ]; then
  mkdir -p build-vmu/fe
  tools/memguard.sh 1200 python3 tests/vmu/mkwatch.py ${FLYCAST_SRC:-$HOME/src/flycast} build-input/flycast-headless-input.c $H || exit 1
fi
[ "${FRESH:-0}" = 1 ] && rm -rf "$SYS"
rm -rf "$O"; mkdir -p "$O" "$SYS/dc"
python3 tools/input/run_script.py "$S" "$G" --compile-only > "$O/input.steps" || exit 1
L=${XDG_RUNTIME_DIR:-/tmp}/dcport-flycast; n=0; slot=
while [ -z "$slot" ]; do
  for i in $(seq 0 $(( ${FLYCAST_SLOTS:-2} - 1 ))); do
    exec 9>"$L.$i"; if flock -n 9; then slot=$i; break; fi; exec 9>&-
  done
  [ -z "$slot" ] && { [ $n = 0 ] && echo "run_watch: waiting for a free emulator slot" >&2; n=1; sleep 2; }
done
FLYCAST_FULLMMU=${FULLMMU:-1} FLYCAST_SERIAL_CONSOLE=1 timeout ${TMO:-1500} tools/memguard.sh ${FLYCAST_MEM:-1400} \
  $H --core "$F/flycast_libretro.so" --content "$(realpath "$G")" --out "$O" --system "$SYS" --fields ${FIELDS:-36000} \
  --wall-limit ${WALL:-1400} --input "$O/input.steps" --png-every ${PNG:-600} \
  --opt reicast_hle_bios=enabled --opt reicast_threaded_rendering=disabled --opt reicast_emulate_framebuffer=enabled \
  --opt reicast_internal_resolution=640x480 --opt reicast_analog_stick_deadzone=0% --opt reicast_trigger_deadzone=0% \
  --opt reicast_device_port1_slot1=${A1:-VMU} \
  $( [ "${RAM32:-1}" = 1 ] && echo --opt reicast_dc_32mb_mod=enabled ) "$@" > "$O/stdout.txt" 2> "$O/stderr.txt"
echo "rc $?"
grep -aE "^fields|stopped_by|input_" "$O/harness.txt"
tail -3 "$O/input.log"
grep -ahE "^VMU:|SIFRPC 80000400" "$O/serial.txt" | tail -20
for v in "$SYS"/dc/vmu_save_*.bin; do [ -f "$v" ] && python3 tests/vmu/vmu_ls.py "$v"; done
