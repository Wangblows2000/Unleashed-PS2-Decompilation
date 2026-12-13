#!/bin/bash
# mkgdi.sh SNAP ELF OUTDIR : bootable test GDI for an ELF relinked from a tools/prof/relink.sh snapshot, without touching
# build/ or assets/converted/disc. Disc tree = hard-link copy of assets/converted/disc with COLD.BIN (coldpack of ELF)
# and BIN/*.SH4 (overlays.py image against ELF, from SNAP/ovl) regenerated. Output: OUTDIR/gdi/disc.gdi (+ validate).
# Run under tools/memguard.sh 2000. Agents: OUTDIR in your build-<area>/ dir.
set -e
P=$(cd "$(dirname "$0")/../.." && pwd); cd "$P"; . ./env.sh >/dev/null 2>&1
S=$(realpath "$1"); E=$(realpath "$2"); O=$(realpath -m "$3"); D=$O/disc; mkdir -p "$O"; rm -rf "${D:?}" "$O/ovl"
cp -al assets/converted/disc "$D"; rm -f "$D/COLD.BIN"; rm -f "$D"/BIN/*.SH4
python3 src/mem/tools/coldpack.py "$E" "$D/COLD.BIN" | tail -1
# code pointers in PSDATA.BIN belong to one link (Makefile PSDATA.BIN rule); ELFs from before build-time patching
# (no .fnptr_build) still patch at boot, so any PSDATA.BIN serves them. make_psdata replaces the file (hard links kept apart).
if sh-elf-readelf -S "$E" | grep -q '\.fnptr_build'; then python3 tools/make_psdata.py --z build/psdata.bin "$D/PSDATA.BIN" --fnptr "$E" | tail -1
elif ! sh-elf-nm "$E" | grep -q ' R _game_fnptr$'; then echo "mkgdi: $E has neither .fnptr_build nor a loaded game_fnptr (link without -Wl,-u,_game_fnptr?)" >&2; exit 1; fi
cp -a "$S/ovl" "$O/ovl"; ~/src/venv/bin/python tools/overlays.py image --out "$O/ovl" --elf "$E" --disc "$D" > "$O/ovl.log" 2>&1 || { tail -5 "$O/ovl.log"; exit 1; }
X="--exclude PS2_MOV --overlay $P/assets/converted/movie_dummy/disc"
python3 tools/make_gdi.py "$E" "$D" "$O/gdi" $X | tail -1
python3 tools/validate_gdi.py "$O/gdi" "$D" $X | tail -1
