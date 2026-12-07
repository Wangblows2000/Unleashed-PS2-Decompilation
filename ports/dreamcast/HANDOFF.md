# Handoff (2026-12-07, session 5)

Repo: `/home/wobbles/Desktop/unleashedps2/repo`, branch `dreamcast-port` (pushed). Game data: `~/Desktop/game` (complete, read-only).
Tools: KOS `/opt/toolchains` (`. env.sh`), flycast-headless `~/Downloads/saturncast-linux-x64/flycast/` (`tools/run_flycast.sh <gdi|elf> [fields]`),
vgmstream-cli `~/src/vgmstream/build/cli/`, pvrtex `~/src/pvrtex/pvrtex`, minimal ffmpeg `~/src/ffmpeg/inst/bin/ffmpeg`.
Write-guard flycast (debug only): core `~/src/flycast/build-lr/flycast_libretro.so` (patch `tools/flycast/0005-write-guard.patch`),
run dir `~/src/flycast-wg`; env `FLYCAST_WGUARD=lo:hi` (below-sp / cross-stack writes), `FLYCAST_WWATCH=<phys>` (every write to a word),
PC ring dump when execution reaches pc < 0x1000. Forces the interpreter (timing differs from dynarec).

## Build / boot
```
. ./env.sh && make -j8 gdi                       # incremental; SQCHECK=1 adds the Squirrel table checker (dc_sqcheck.c)
RAM32=1 timeout 300 tools/run_flycast.sh build/gdi/disc.gdi 3000     # -> build/run/serial.txt
```
Build-stage timings are appended to `build/game/report.txt` (gamelink `stage ...` lines). No-change gamelink: 298 s -> ~105-125 s
(nm cache, discovery cache, unit-class cache, content keys). argmask.py (66 s) reruns only when its inputs change; a changed
argmask.txt re-translates every asm unit (~60 s) but recompiles only units whose output text changed.
`build/mwret.so` (GCC plugin, Makefile rule) is part of every decomp unit's key: changing it recompiles all decomp units.

## State
- Boot (RAM32 dev mode): sinit, IOP replacement, heaps, sound/pad/mc init, game main loop, texture-list setup, Squirrel VM init,
  class registration (ModeSwitch etc.) all pass. Session 5 fixed, in boot order:
  1. stale SetVSyncFlag registration writing into a popped native frame (pc=1 crash) -> dc_ps2k_intc.c ack rule;
  2. MW 64-bit register arguments (argmask col 5 + mips2c gcc_slots) -> SQClass::NewSlot hang on a data string;
  3. decomp shims without an entry symbol (SQUserData dtor 0x144870 etc.) -> gamelink bin_fallback;
  4. aggregates > 8 bytes passed by reference (mwret.cc pass_by_reference/callee_copies) -> sq_newclosure fault
     in ScriptBindings_RegisterAll (decomp passed a Vec3 by value to func_00224410);
  5. MW `long` = 64-bit storage (gamelink long64; params stay 32-bit) -> shared_ptr control-block layout;
  6. lui/addiu function addresses split across a call / delay slot (mips2c fold_addr, +44 sites) -> release hook 0x2E4220;
  7. non-void decomp functions without a final return (DECOMP_FLAGS -fsanitize=unreachable trap) -> 0x1F5A30 looped
     a failed sq_call: the (benign, also on PS2) script error "the index 'CMovie' does not exist" in attract.nut ->
     movie_list.nut recursed until the main stack overflowed. Boot reaches MAttract (attract mode) script setup.
  Compile flags for decomp units are part of rewrite.stamp (flag change re-keys units; content key has the command).
  8. MW destructors with class-specific delete (Havok pools etc., 53) -> original translated from the binary (gamelink custom_delete);
  9. constant trackers decode the written GPR (mips_dest), SQRegFunction record arrays and game-range fn-pointer tables linked.
  CURRENT fault: pc 0x40000032 pr 0x3F800000 — a 4x4 identity matrix (64 B) written over a saved-PR slot (phys 0x0DFFF840 at
  depth of the fault); writers in the trace: func_005182E0 (matrix copy) / func_00520CF0 (rotation build), dest = caller's a0.
  Find the caller via the write-guard core (FLYCAST_WGUARD= FLYCAST_WWATCH=0dfff840, OUT=build/runwg, TMO/WALL overrides).
- Flycast always runs with full framebuffer emulation (run_flycast.sh; benchmark-accurate).
- Focused rule tests: `python3 tests/translator/test_rules.py` (mips_dest, fold_addr, missing return, custom delete).
- mwabi output cached per unit (source + mwabi.py + VTCSV); flag/stamp changes no longer re-run mwabi.
- `src/game/asm_c/` (6 Squirrel functions, host differential tests `tests/asm_c/run.sh`) is linked by default; `NO_ASM_C=1`
  builds without it (A/B: identical boot behaviour through attract-mode script setup).
- SQCHECK=1 diagnostics (dc_sqcheck.c): table invariants, SquirrelPlus.Run nesting (0x30A0C0/0x30A2B0), script error text
  (_sqerrorhandler_ 0x308580 wrapper). Stack overflow report prints a code-address scan of the stack (dc_stackguard.c).
- docs/COMPATIBILITY.md has rows for all of the above.

## Next actions
1. Boot the plugin rebuild; continue fault-by-fault to the first GS frame (dc_gs_pvr, `build/run/last.png`).
2. Deterministic link order: sort set iterations in gamelink's closure walk (`nm(obj,'-u')` loop, `obj_words` intersection);
   then validate an incremental build against a clean build (objs.list + ELF hash).
3. Indirect translated calls to wide-argument functions still truncate (jalr path in mips2c.call); 232 pass-through sites
   without an owner address (tools/passthru_scan.py).
4. Demand-paged game code for stock 16 MiB (MMU ITLB miss handler, code pages from disc).
5. Audio: ADXT on native ADXF (CRI-internal ADXF entries 0x6A2E88, 0x6A14C0, 0x6A2778, 0x6A30C0, 0x6A34F8, 0x6A0048/0x6A0010, 0x6A1824).
6. Overlays via tools/overlays.py once stages load; VU1 microcode wiring (docs/VU1.md).

## Rebuild data (from `assets/`)
```
python3 -I tools/afs_extract.py ~/Desktop/game/PS2ROOT/ONEPS2.AFS extracted/oneps2
python3 -I tools/build_manifest.py ~/Desktop/game .
python3 -I tools/convert_textures.py . --jobs 2
python3 -I tools/build_dc_afs.py . converted/disc/ONEPS2.AFS
python3 -I tools/convert_audio.py ~/Desktop/game .
python3 -I tools/convert_movies.py ~/Desktop/game .
```
Memory: original boot config needs STATIC 4.3 MiB + TEMP_SMALL 2 MiB; stock 16 MiB leaves a 4.6 MiB game block (docs/MEMORY_HEAPS.md).
