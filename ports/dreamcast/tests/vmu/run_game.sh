#!/bin/sh
# In-game VMU run: the game GDI with a VMU in A1 (private frontend build-vmu/flycast-headless-vmu, see mkfrontend.py),
# keeping the --system directory (flycast's VMU image SYS/dc/vmu_save_A1.bin) between runs, so a second boot sees
# what the first one saved. Run from ports/dreamcast.
#   sh tests/vmu/run_game.sh GDI SYS OUT [FIELDS] [extra flycast options]
#   env: FULLMMU=1 (FLYCAST_FULLMMU) RAM32=1 TMO=1500 WALL=1400 FRESH=1 (delete SYS first) A1=VMU|None
# Takes one of the machine-wide emulator slots like tools/run_flycast.sh (FIFO, FLYCAST_SLOTS, default 2) and runs under
# tools/memguard.sh. Prints the VMU:/SIFRPC mcserv lines and the VMU directory afterwards (tests/vmu/vmu_ls.py).
G=$1; SYS=$2; O=$3; N=${4:-3600}; shift 3; [ $# -gt 0 ] && shift
F=${FLYCAST_DIR:-$HOME/Downloads/saturncast-linux-x64/flycast}
H=build-vmu/flycast-headless-vmu
[ -x $H ] || python3 tests/vmu/mkfrontend.py ${FLYCAST_SRC:-$HOME/src/flycast} \
    ${FRONTEND_C:-$HOME/Downloads/saturncast-linux-x64/tools/flycast/frontend.c} $H || exit 1
[ "${FRESH:-0}" = 1 ] && rm -rf "$SYS"
rm -rf "$O"; mkdir -p "$O" "$SYS/dc"
. tests/vmu/slot.sh; vmu_slot run_game
# own CWD + absolute paths: concurrent emulators in one CWD could share one guest RAM (core fallback file; tools/run_flycast.sh)
P=$(pwd); AO=$(cd "$O" && pwd); AS=$(cd "$SYS" && pwd); AG=$(realpath "$G")
(cd "$AO" && FLYCAST_FULLMMU=${FULLMMU:-1} FLYCAST_SERIAL_CONSOLE=1 timeout ${TMO:-1500} "$P/tools/memguard.sh" ${FLYCAST_MEM:-1400} \
  "$P/$H" --core "$F/flycast_libretro.so" --content "$AG" --out "$AO" --system "$AS" --fields "$N" --wall-limit ${WALL:-1400} \
  --png-every 300 --until-serial "${UNTIL:-arch: exit return code}" \
  --opt reicast_hle_bios=enabled --opt reicast_threaded_rendering=disabled --opt reicast_emulate_framebuffer=enabled \
  --opt reicast_internal_resolution=640x480 --opt reicast_device_port1_slot1=${A1:-VMU} \
  $( [ "${RAM32:-1}" = 1 ] && echo --opt reicast_dc_32mb_mod=enabled ) "$@" > "$AO/stdout.txt" 2> "$AO/stderr.txt")
grep -ahE "^VMU:|SIFRPC 80000400|FAULT|attached devices|^  [A-D][0-3]:|MemoryCard \(" "$O/serial.txt" | head -80
grep -aE "^fields|stopped_by" "$O/harness.txt"
ls -la "$SYS/dc" 2>/dev/null
for v in "$SYS"/dc/vmu_save_*.bin; do [ -f "$v" ] && python3 tests/vmu/vmu_ls.py "$v"; done
