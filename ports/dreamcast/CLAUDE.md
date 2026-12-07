# Dreamcast port — working rules

Root instructions: `/home/wobbles/Desktop/unleashedps2/CLAUDE.md` (authoritative). This file: architecture + build only.

## Layout
- `src/main.c` — KOS entry; `src/platform/` — Dreamcast platform layer (PVR/Maple/AICA/GD-ROM/VMU). Original game code is never edited here; it is compiled from `../../src` (decomp) once headers/layouts are reconciled.
- `assets/tools/` — deterministic extraction/catalogue scripts; `assets/extracted/`, `assets/converted/` — git-ignored game data.
- `docs/COMPATIBILITY.md` — compatibility ledger.

## Build / run
**Pipeline (reproducible, incremental, all translation/conversion at build time):** `. ./env.sh && make gdi` (extract -> textures -> AFS -> audio -> movies -> PSDATA -> gamelink translate/compile/link -> GDI -> `tools/validate_gdi.py`), `make run` boots it in flycast. Asset stages are stamp files in `build/stamps/` (rerun when their script changes); game objects are cached per unit keyed on source + translator script mtime (`tools/gamelink.py` OBJ_RECIPE: bump to force a full rebuild when compile flags / post-processing change). No runtime translation: the SH-4 executes AOT-compiled code only. GDI cap 1 GiB (validator enforces). `make test_vu0` = host regression test for VU0 translation.
```
. ./env.sh && make -j2            # -> build/unleashed.elf (KOS, sh-elf-gcc 15.3)
F=~/Downloads/saturncast-linux-x64/flycast
FLYCAST_SERIAL_CONSOLE=1 $F/flycast-headless --core $F/flycast_libretro.so --content build/unleashed.elf \
  --out build/run --system build/run/system --fields 300 --wall-limit 40 --png-at 200 \
  --opt reicast_hle_bios=enabled --opt reicast_threaded_rendering=disabled --opt reicast_emulate_framebuffer=enabled   # serial -> build/run/serial.txt
```
Machine: i5-3210M 4 threads, 7.7 GB RAM. User allows `-j8`, gamelink 8 workers (default), unrestricted machine resources (dedicated).

## Game data source
Complete disc copy: `~/Desktop/game/` (read only). `~/Desktop/unleashedps2/PS2ROOT` is INCOMPLETE (sparse ONEPS2.AFS: entries >=2054 are zero; PS2_MOV empty) — do not use.

## Decomp facts
- `../../src`: 16,709 per-function files matched for Metrowerks mwccps2. ~1,714 are `asm` (MIPS) fallbacks that must be translated to C before SH-4 use. Class layouts are redeclared per file with padding — a shared header set must be reconstructed before whole-program builds.
- PS2 float is not IEEE (no inf/NaN/denormals, saturating). Watch for code relying on that.

## Retained-code architecture (session 3)
- **PS2 data window**: `tools/make_psdata.py` extracts SLUS [0x600000,0x9A6980) -> disc `PSDATA.BIN`; `dc_psmem.c` maps it with 4 static 1 MiB SH-4 TLB entries at the ORIGINAL virtual addresses. Decomp `D_XXXXXXXX` symbols are absolute (`build/game/syms.ld`), stored pointers stay valid.
- **Code pointers in data** (vtables, callback tables) hold MIPS addresses; `gamelink.py` emits `fnptr.c` (words equal to a linked function's PS2 address) and `dc_psmem_init` rewrites them to SH-4 addresses. Unlinked targets keep the MIPS address (call faults at an identifiable address).
- **Link closure**: `tools/gamelink.py ROOTS` compiles decomp files by address, follows undefined refs, aliases SDK functions via `src/game/sdk_map.txt` (verified by disassembly only), traps the rest (`stubs.c`). Makefile `GAME_ROOTS`.
- **MWCC C++ ABI**: vtable = {RTTI, 0, slot0, ...}, vptr at first-virtual declaration point. `tools/mwabi.py` rewrites a TU for GCC: no `virtual`, explicit `__mwvp` member, `__mw_<f>` slot dispatchers (+8+4N), call sites renamed. Verified by SH-4 disassembly (w19 family). Open: MW deleting-destructor flag wrappers, vptr stores done implicitly by MWCC ctors/dtors (`NEEDS_VTABLE`), game operator new/delete mapping.
- **MIPS->C**: `tools/mips2c.py` translates asm fallbacks (1,572/1,575 compile; 2.35x code size); `tools/bin2asm.py` disassembles functions with NO decomp source (e.g. sinit functions missed by the inventory) into the same format, so `gamelink.py` translates them from the original binary. Universal call ABI: 8 int + 8 float args.
- **Vtable addresses**: `tools/mw_vtables.py` compiles with the matched MW compiler (tools/local/mwcps2 via wibo) and resolves `__vt__*` relocations against the original instruction words -> `src/game/mw_vtables.csv`; mwabi inserts the stores into ctors/dtors.
- **Name mapping**: `tools/mwmangle.py` converts GCC-mangled member refs to MW names (config/symbols.txt); gamelink generates ctor wrappers (return this) and dtor wrappers (MW flag: >0 delete via game operator delete 0x000D6BF0).
- **Static init**: GCC .ctors/.init_array are stripped from game objects; the ORIGINAL sinit table (0x849AF0-0x84A0F0, run by func_00539FB0 from main) constructs globals. Unresolved table entries are patched to named trap stubs.
- **Run loop**: build GDI, run flycast; `GAME: MISSING <sym>` / `PS2 instruction` lines name the next function to supply (SDK -> sdk_map.txt with disassembly evidence; PS2 kernel/hardware -> platform replacement).
