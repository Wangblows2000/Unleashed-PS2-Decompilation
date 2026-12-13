#!/bin/sh
# run_game_vmu.sh <image.gdi|elf> [fields] [until-serial-text] [frontend options...]  -> $OUT/{serial.txt,last.png,...}
# tools/run_flycast.sh with a VMU: same arguments, defaults, emulator slots, memguard cap and framebuffer emulation, on
# the private frontend build-vmu/flycast-headless-vmu (tests/vmu/mkfrontend.py: stock frontend.c + expansion-slot
# devices attached + zlib PNG writer; --png-every/--png-at/last.png as in the stock harness; rebuilt when missing or
# older than mkfrontend.py). Extra arguments go to the frontend (e.g. --png-at 1200,2400  --input STEPS).
# env (run_flycast.sh's): OUT=build/run TMO=120 WALL=100 RAM32=0 FLYCAST_MEM=1400 FLYCAST_SLOTS=2 FLYCAST_DIR
#     PNG=300           --png-every N (0: off; last.png is always written)
#     A1=VMU A2=Purupuru  Controller A expansion sockets 1/2 (VMU | Purupuru | None; flycast defaults); the PS2
#                       memory-card port n = A(n+1), so A2=VMU gives the game a second card
#     SYS=$OUT/system   flycast system dir (VMU image SYS/dc/vmu_save_A1.bin); default fresh (inside OUT, wiped each
#                       run). A SYS outside OUT is kept between runs (save/reload persistence); FRESH=1 wipes it first.
F=${FLYCAST_DIR:-$HOME/Downloads/saturncast-linux-x64/flycast}
D=$(cd "$(dirname "$0")/.." && pwd)
H=$D/build-vmu/flycast-headless-vmu
if [ ! -x "$H" ] || [ "$D/tests/vmu/mkfrontend.py" -nt "$H" ]; then
  mkdir -p "$D/build-vmu"
  "$D/tools/memguard.sh" 800 python3 "$D/tests/vmu/mkfrontend.py" ${FLYCAST_SRC:-$HOME/src/flycast} \
    ${FRONTEND_C:-$HOME/Downloads/saturncast-linux-x64/tools/flycast/frontend.c} "$H" || exit 1
fi
O=${OUT:-build/run}; rm -rf "$O"; mkdir -p "$O"
SYS=${SYS:-$O/system}; [ "${FRESH:-0}" = 1 ] && rm -rf "$SYS"; mkdir -p "$SYS/dc"
C=$1; N=${2:-600}; U=${3:-UNLEASHED-DC: exit}; [ $# -gt 0 ] && shift; [ $# -gt 0 ] && shift; [ $# -gt 0 ] && shift
# at most FLYCAST_SLOTS (default 2) emulators machine-wide; each capped at 1400 MiB (tools/memguard.sh)
L=${XDG_RUNTIME_DIR:-/tmp}/dcport-flycast; n=0; slot=
while [ -z "$slot" ]; do
  for i in $(seq 0 $(( ${FLYCAST_SLOTS:-2} - 1 ))); do
    exec 9>"$L.$i"; if flock -n 9; then slot=$i; break; fi; exec 9>&-
  done
  [ -z "$slot" ] && { [ $n = 0 ] && echo "run_game_vmu: waiting for a free emulator slot" >&2; n=1; sleep 2; }
done
# own CWD + absolute paths: concurrent emulators in one CWD can share one guest RAM (tools/run_flycast.sh)
C=$(realpath "$C"); AO=$(cd "$O" && pwd); SYS=$(cd "$SYS" && pwd)
(cd "$AO" && FLYCAST_FULLMMU=${FLYCAST_FULLMMU:-1} FLYCAST_SERIAL_CONSOLE=1 timeout ${TMO:-120} "$D/tools/memguard.sh" ${FLYCAST_MEM:-1400} "$H" --core "$F/flycast_libretro.so" --content "$C" \
  --out "$AO" --system "$SYS" --fields "$N" --wall-limit ${WALL:-100} --png-every ${PNG:-300} \
  --until-serial "$U" --opt reicast_hle_bios=enabled --opt reicast_threaded_rendering=disabled --opt reicast_emulate_framebuffer=enabled \
  --opt reicast_internal_resolution=640x480 --opt reicast_device_port1_slot1=${A1:-VMU} --opt reicast_device_port1_slot2=${A2:-Purupuru} \
  $( [ "${RAM32:-0}" = 1 ] && echo --opt reicast_dc_32mb_mod=enabled ) "$@" > "$AO/stdout.txt" 2> "$AO/stderr.txt")
grep -h "UNLEASHED" "$O/serial.txt" "$O/stdout.txt" 2>/dev/null | awk "!seen[\$0]++" | head -60
grep -ahE "attached devices|^  [A-D][0-3]: |^VMU:" "$O/serial.txt" 2>/dev/null | head -24
for v in "$SYS"/dc/vmu_save_*.bin; do [ -f "$v" ] && python3 "$D/tests/vmu/vmu_ls.py" "$v"; done
tail -1 "$O/stderr.txt"
