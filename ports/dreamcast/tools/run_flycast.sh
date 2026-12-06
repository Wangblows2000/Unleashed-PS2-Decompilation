#!/bin/sh
# run_flycast.sh <image.gdi|elf> [fields] [until-serial-text]  -> build/run/{serial.txt,last.png,...}
F=${FLYCAST_DIR:-$HOME/Downloads/saturncast-linux-x64/flycast}
O=${OUT:-build/run}; rm -rf "$O"; mkdir -p "$O/system/dc"
FLYCAST_SERIAL_CONSOLE=1 timeout 120 "$F/flycast-headless" --core "$F/flycast_libretro.so" --content "$1" \
  --out "$O" --system "$O/system" --fields "${2:-600}" --wall-limit 100 --png-every 300 \
  --until-serial "${3:-UNLEASHED-DC: exit}" --opt reicast_hle_bios=enabled --opt reicast_threaded_rendering=disabled \
  --opt reicast_internal_resolution=640x480 > "$O/stdout.txt" 2> "$O/stderr.txt"
grep -h "UNLEASHED" "$O/serial.txt" "$O/stdout.txt" 2>/dev/null | awk "!seen[\$0]++" | head -60
tail -1 "$O/stderr.txt"
