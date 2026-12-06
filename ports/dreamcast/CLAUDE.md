# Dreamcast port — working rules

Root instructions: `/home/wobbles/Desktop/unleashedps2/CLAUDE.md` (authoritative). This file: architecture + build only.

## Layout
- `src/main.c` — KOS entry; `src/platform/` — Dreamcast platform layer (PVR/Maple/AICA/GD-ROM/VMU). Original game code is never edited here; it is compiled from `../../src` (decomp) once headers/layouts are reconciled.
- `assets/tools/` — deterministic extraction/catalogue scripts; `assets/extracted/`, `assets/converted/` — git-ignored game data.
- `docs/COMPATIBILITY.md` — compatibility ledger.

## Build / run
```
. ./env.sh && make -j2            # -> build/unleashed.elf (KOS, sh-elf-gcc 15.3)
F=~/Downloads/saturncast-linux-x64/flycast
FLYCAST_SERIAL_CONSOLE=1 $F/flycast-headless --core $F/flycast_libretro.so --content build/unleashed.elf \
  --out build/run --system build/run/system --fields 300 --wall-limit 40 --png-at 200 \
  --opt reicast_hle_bios=enabled --opt reicast_threaded_rendering=disabled   # serial -> build/run/serial.txt
```
Machine: i5-3210M 4 threads, 7.7 GB RAM -> use `-j2`, one heavy job at a time.

## Game data source
Complete disc copy: `~/Desktop/game/` (read only). `~/Desktop/unleashedps2/PS2ROOT` is INCOMPLETE (sparse ONEPS2.AFS: entries >=2054 are zero; PS2_MOV empty) — do not use.

## Decomp facts
- `../../src`: 16,709 per-function files matched for Metrowerks mwccps2. ~1,714 are `asm` (MIPS) fallbacks that must be translated to C before SH-4 use. Class layouts are redeclared per file with padding — a shared header set must be reconstructed before whole-program builds.
- PS2 float is not IEEE (no inf/NaN/denormals, saturating). Watch for code relying on that.
