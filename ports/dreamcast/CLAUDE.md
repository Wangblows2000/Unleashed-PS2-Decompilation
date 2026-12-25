# Dreamcast port — working rules

Root instructions: `/home/wobbles/Desktop/unleashedps2/CLAUDE.md` (authoritative). This file: architecture + build only.

## Layout
- `src/main.c` — KOS entry; `src/platform/` — Dreamcast platform layer (PVR/Maple/AICA/GD-ROM/VMU). Original game code is never edited here; it is compiled from `../../src` (decomp) once headers/layouts are reconciled.
- `assets/tools/` — deterministic extraction/catalogue scripts; `assets/extracted/`, `assets/converted/` — git-ignored game data.
- `docs/COMPATIBILITY.md` — compatibility ledger. `HANDOFF.md` / `PROGRESS.md` — current state. `docs/AGENT_RULES.md` — workstream-agent rules.

## Build / run (updated 2026-12-14)
**Rules:** Dreamcast work is pushed ONLY to branch `dreamcast-port`; `main` stays the PS2 baseline (restored 2026-12-14 after an accidental merge). Stock 16 MiB only (`RAM32=1` / `--ram32` are hard errors); no new build switches (proven paths are the defaults, superseded paths are deleted); all translation/conversion at build time, nothing at runtime; stability (crashes, load times, transitions) before perf.
**Pipeline:** `. ./env.sh && tools/memguard.sh 4200 env MEMGUARD_EXCL=gamelink make -j6 gdi` -> `build/gdi/disc.gdi` (extract -> textures -> AFS -> audio -> PSDATA -> gamelink translate/compile/link -> overlays -> GDI -> `tools/validate_gdi.py`). Asset stages are stamps in `build/stamps/`; game objects are cached per unit (`tools/gamelink.py` OBJ_RECIPE: bump to force a full rebuild). The SH-4 runs AOT-compiled code only.
- Release: `make dist` (GDI, real movies) / `make dist-cdi` (CDI, dummy movies: real movies exceed a CD-R); DIST_VARS forces every debug instrument off plus NOSTATS=1 (src/pvr/dc_stats.h: stat reports/counters compiled out) and PROF=0. End-user builder: `easybuild/` (GUI, ISO or game folder in; README-EASYBUILD.md).
- Console test discs: `NOSTATS=1` always (`MOVIES=1 NOSTATS=1 gdi` game, `BENCH=1 NOSTATS=1 gdi` diagnostic; HANDOFF.md).
- `MOVIES=0` (default): dev GDIs carry dummy movies (dev only). `make MOVIES=1 gdi` = dev GDI with real movies. The GDI cap is 1 GiB; the release CDI (real movies, 684 MB) fits a 700 MB CD-R.
- `make run` launches build/gdi in flycast (no verdict); `make test-host` host test bundle (minutes); `make test_vu0` host VU0 test.
```
python3 tools/input/run_script.py tests/stage/dragon_road_a1.pad build/gdi/disc.gdi --out build/run_dr --wall 2400 --png-every 600
tools/gates.sh N
```
- `tools/gates.sh N`: the per-build gate = asset sanity (`tools/check_assets.py`) + test-host + 6 emulator runs started at once (host GPU where available): DR (title BGM, SYS create, bench + symbolize + audio verdicts), stage 0x3C run, stage 0x12 load, VMU save->reload, title BGM loop seam (no-VMU path), stock Flycast title idle. Exit = failures (a failed emulator run is retried once; pass on retry is logged in FLAKY). On the Deck: `tools/deck/deck.sh run gN -- tools/gates.sh N`. On-demand tests per changed path: docs/TESTING.md.
- Debug switches (dev instruments only, all off by default and forced off by `make dist`; the "no new switches" rule is about feature/perf paths, not these). Changing one rewrites `build/config.stamp` and rebuilds what it affects:
  - `DIAG=1` boot diagnostics (`src/platform/dc_diag_cd.c` wrappers, heap descriptor watch).
  - `TRACE=1` per-entry `dc_trace` store in translated functions, so fault reports show the call trail (costs CPU).
  - `PROF=1` SH-4 sampling profiler `src/prof/dc_prof.c`; `PROF_HZ` (default 997), `PROF_PERIOD` ms or `PROF_FRAMES` frames per window; symbolize with `tools/prof/symbolize.py` (docs/SH4_PERF.md).
  - `VU1PROF=1` per-program VU1 profile (`VU1PROF:` lines, docs/VU1.md). `GSDISP=N` logs the first N GS DISPFB writes (`GS-DISP:` lines).
  - `ADXFTRACE=1` logs every AFS file open/read (id, size) in `cri_adxf_dc.c`.
  - `HEAPLOG=1` game heap owner log (`HL` lines, `dc_heapcfg.c`) for `tests/mem/heapws.py` (which ANON pages each allocation owner keeps cycling); costs ~4.5 ANON frames, so not for gate or timing runs.
  - `WATCH=0xADDR` UBC write watch on one longword (pc/pr/value). `WDDUMP=0xADDR` dumps 512 bytes of PS2 memory around ADDR on a watchdog report.
  - `DBGRING=1` ring of the last 96 virtual calls, printed on a null computed call. `SQCHECK=1` Squirrel hash-table integrity checks around Get/NewSlot.
  - `FPUDETECT=1` EE float-semantics trap detector (docs/ABI_AUDIT.md). `PAD=bytes` shifts all game code by that many bytes (address- vs timing-dependent bugs).
  - `DEVHEAP=1` heap-scaling experiment (inert at stock 16 MiB).
- Emulator: `tools/run_flycast.sh` always sets `reicast_emulate_framebuffer=enabled`. `FLYCAST_FULLMMU=1` is the default; `FLYCAST_FULLMMU=0` = stock Flycast 2.7 (boots via dc_mmucheck.c).
- Caps (7.7 GB laptop): every heavy job through `tools/memguard.sh <MiB> cmd` (dcport.slice 7 GiB); at most 4 emulators, 4 game links (`MEMGUARD_SLOTS`). Pad wait steps are capped at 2 emulated minutes.
- Code paging: `.cold` code is on disc as `COLD.BIN`, CLZ1 64 KiB pages decoded in place (`src/mem/dc_lzp.c`, packer `src/mem/tools/coldlz.c`; order `src/mem/cold_order.txt`); VRAM L2 code cache is adaptive; ANON paging in docs/MEMORY_FIT.md §19.3. Plan and state: HANDOFF.md, docs/HW_33MS_PLAN.md.

## Game data source
Complete disc copy: `~/Desktop/game/` (read only). `~/Desktop/unleashedps2/PS2ROOT` is INCOMPLETE (sparse ONEPS2.AFS: entries >=2054 are zero; PS2_MOV empty) — do not use.

## Decomp facts
- `../../src`: 16,709 per-function files matched for Metrowerks mwccps2. ~1,714 are `asm` (MIPS) fallbacks that must be translated to C before SH-4 use. Class layouts are redeclared per file with padding — a shared header set must be reconstructed before whole-program builds.
- PS2 float is not IEEE (no inf/NaN/denormals, saturating). Watch for code relying on that.

## Retained-code architecture (session 3)
- **PS2 data window**: `tools/make_psdata.py` extracts SLUS [0x600000,0x9A6980) -> disc `PSDATA.BIN`; `dc_psmem.c` maps it with 4 static 1 MiB SH-4 TLB entries at the ORIGINAL virtual addresses. Decomp `D_XXXXXXXX` symbols are absolute (`build/game/syms.ld`), stored pointers stay valid.
- **Code pointers in data** (vtables, callback tables) hold MIPS addresses; `gamelink.py` emits `fnptr.c` (words equal to a linked function's PS2 address); its `game_fnptr` list is linked into the non-loaded section `.fnptr_build` and `tools/make_psdata.py --fnptr ELF` writes the SH-4 addresses into PSDATA.BIN at build time (PSDATA.BIN belongs to one link: relink tools must regenerate it). Unlinked targets keep the MIPS address (call faults at an identifiable address).
- **Link closure**: `tools/gamelink.py ROOTS` compiles decomp files by address, follows undefined refs, aliases SDK functions via `src/game/sdk_map.txt` (verified by disassembly only), traps the rest (`stubs.c`). Makefile `GAME_ROOTS`.
- **MWCC C++ ABI**: vtable = {RTTI, 0, slot0, ...}, vptr at first-virtual declaration point. `tools/mwabi.py` rewrites a TU for GCC: no `virtual`, explicit `__mwvp` member, `__mw_<f>` slot dispatchers (+8+4N), call sites renamed. Verified by SH-4 disassembly (w19 family). Open: MW deleting-destructor flag wrappers, vptr stores done implicitly by MWCC ctors/dtors (`NEEDS_VTABLE`), game operator new/delete mapping.
- **MIPS->C**: `tools/mips2c.py` translates asm fallbacks (1,572/1,575 compile; 2.35x code size); `tools/bin2asm.py` disassembles functions with NO decomp source (e.g. sinit functions missed by the inventory) into the same format, so `gamelink.py` translates them from the original binary. Universal call ABI: 8 int + 8 float args.
- **Vtable addresses**: `tools/mw_vtables.py` compiles with the matched MW compiler (tools/local/mwcps2 via wibo) and resolves `__vt__*` relocations against the original instruction words -> `src/game/mw_vtables.csv`; mwabi inserts the stores into ctors/dtors.
- **Name mapping**: `tools/mwmangle.py` converts GCC-mangled member refs to MW names (config/symbols.txt); gamelink generates ctor wrappers (return this) and dtor wrappers (MW flag: >0 delete via game operator delete 0x000D6BF0).
- **Static init**: GCC .ctors/.init_array are stripped from game objects; the ORIGINAL sinit table (0x849AF0-0x84A0F0, run by func_00539FB0 from main) constructs globals. Unresolved table entries are patched to named trap stubs.
- **Run loop**: build GDI, run flycast; `GAME: MISSING <sym>` / `PS2 instruction` lines name the next function to supply (SDK -> sdk_map.txt with disassembly evidence; PS2 kernel/hardware -> platform replacement).
