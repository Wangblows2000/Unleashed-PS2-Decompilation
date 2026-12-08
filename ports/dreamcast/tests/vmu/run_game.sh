#!/bin/sh
# In-game VMU run: the game GDI with a VMU in A1 (private frontend build-vmu/flycast-headless-vmu, see mkfrontend.py),
# keeping the --system directory (flycast's VMU image SYS/dc/vmu_save_A1.bin) between runs, so a second boot sees
# what the first one saved. Run from ports/dreamcast.
#   sh tests/vmu/run_game.sh GDI SYS OUT [FIELDS] [extra flycast options]
#   env: FULLMMU=1 (FLYCAST_FULLMMU) RAM32=1 TMO=1500 WALL=1400 FRESH=1 (delete SYS first) A1=VMU|None
# Takes one of the machine-wide emulator slots like tools/run_flycast.sh (FLYCAST_SLOTS, default 2) and runs under
# tools/memguard.sh. Prints the VMU:/SIFRPC mcserv lines and the VMU directory afterwards (tests/vmu/vmu_ls.py).
G=$1; SYS=$2; O=$3; N=${4:-3600}; shift 3; [ $# -gt 0 ] && shift
F=${FLYCAST_DIR:-$HOME/Downloads/saturncast-linux-x64/flycast}
H=build-vmu/flycast-headless-vmu
[ -x $H ] || python3 tests/vmu/mkfrontend.py ${FLYCAST_SRC:-$HOME/src/flycast} \
    ${FRONTEND_C:-$HOME/Downloads/saturncast-linux-x64/tools/flycast/frontend.c} $H || exit 1
[ "${FRESH:-0}" = 1 ] && rm -rf "$SYS"
rm -rf "$O"; mkdir -p "$O" "$SYS/dc"
L=${XDG_RUNTIME_DIR:-/tmp}/dcport-flycast; n=0; slot=
while [ -z "$slot" ]; do
  for i in $(seq 0 $(( ${FLYCAST_SLOTS:-2} - 1 ))); do
    exec 9>"$L.$i"; if flock -n 9; then slot=$i; break; fi; exec 9>&-
  done
  [ -z "$slot" ] && { [ $n = 0 ] && echo "run_game: waiting for a free emulator slot" >&2; n=1; sleep 2; }
done
FLYCAST_FULLMMU=${FULLMMU:-1} FLYCAST_SERIAL_CONSOLE=1 timeout ${TMO:-1500} tools/memguard.sh ${FLYCAST_MEM:-1400} \
  $H --core "$F/flycast_libretro.so" --content "$G" --out "$O" --system "$SYS" --fields "$N" --wall-limit ${WALL:-1400} \
  --png-every 300 --until-serial "${UNTIL:-arch: exit return code}" \
  --opt reicast_hle_bios=enabled --opt reicast_threaded_rendering=disabled --opt reicast_emulate_framebuffer=enabled \
  --opt reicast_internal_resolution=640x480 --opt reicast_device_port1_slot1=${A1:-VMU} \
  $( [ "${RAM32:-1}" = 1 ] && echo --opt reicast_dc_32mb_mod=enabled ) "$@" > "$O/stdout.txt" 2> "$O/stderr.txt"
grep -ahE "^VMU:|SIFRPC 80000400|FAULT|attached devices|^  [A-D][0-3]:|MemoryCard \(" "$O/serial.txt" | head -80
grep -aE "^fields|stopped_by" "$O/harness.txt"
ls -la "$SYS/dc" 2>/dev/null
for v in "$SYS"/dc/vmu_save_*.bin; do [ -f "$v" ] && python3 tests/vmu/vmu_ls.py "$v"; done
