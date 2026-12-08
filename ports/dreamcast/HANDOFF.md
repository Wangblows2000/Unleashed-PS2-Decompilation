# Handoff (2026-12-08, session 5)

Repo: `/home/wobbles/Desktop/unleashedps2/repo`, branch `dreamcast-port` (pushed). Game data: `~/Desktop/game` (complete, read-only).
Tools: KOS `/opt/toolchains` (`. env.sh`), flycast-headless `~/Downloads/saturncast-linux-x64/flycast/` (`tools/run_flycast.sh <gdi|elf> [fields]`),
vgmstream-cli `~/src/vgmstream/build/cli/`, pvrtex `~/src/pvrtex/pvrtex`, minimal ffmpeg `~/src/ffmpeg/inst/bin/ffmpeg`.
Write-guard flycast (debug only): core `~/src/flycast/build-lr/flycast_libretro.so` (patch `tools/flycast/0005-write-guard.patch`),
run dir `~/src/flycast-wg`; env `FLYCAST_WGUARD=lo:hi` (below-sp / cross-stack writes), `FLYCAST_WWATCH=<phys>` (every write to a word),
PC ring dump when execution reaches pc < 0x1000. Forces the interpreter (timing differs from dynarec).

## Build / boot
```
. ./env.sh && tools/memguard.sh 3500 env MEMGUARD_EXCL=gamelink make -j8 gdi   # incremental; SQCHECK=1 adds dc_sqcheck.c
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
  10. 16-byte alignment of aggregate locals (mwret.cc mw_align) -> identity matrix over a saved PR (pc 0x40000032);
  11. mw_vtables.py preprocessed only instance 0 of family files: 449 vtables missing, derived vptr stores not inserted
      (sp_counted_impl_p ctor 0xEA120 left the abstract base vtable -> null dispose); per-instance compile + shape filter
      (RTTI in data window, word1 = -vptr offset) -> 1,866 classes, 0 conflicts;
  12. weak/COMDAT linkage merged same-named inline helpers across decomp TUs (8 different inline `inst()` singletons:
      0xD8640 wrote its mode id 0xC into TMainTask root[0] 0x877148 -> task walk 0xE48A0 ran through low memory)
      -> DECOMP_FLAGS += -fno-weak (66 multiply-defined weak symbols become TU-local).
  CURRENT (2026-12-08 06:50): b7 committed (39511dd9): soft-float 64-bit ABI, f32 returns (fret.txt), EE division, family
  index, wide indirect, 16 layout force_bin rows, GD-ROM DMA + DCZ1 PSDATA (build/psdata.bin stays raw), per-thread SIF RPC
  + VMU, VU1 EE window = dc_vu1.mem, gamelink unit cache/object store. Boot (RAM32, default and FULLMMU): HEAP EXHAUSTED
  TEMP 0x9AC0 (cfg 1 TEMP 0x30F780) -- budget stop, same as b4/b5. Heaps 0-10 must keep PS2 positions (b6 finding,
  COMPATIBILITY.md): the way past the stop is COLD=1 (src/mem, DMA agent D step), not heap shrinking. b8 building:
  src/pvr GS backend (PVRTEX=1) + AFS full (PVN1 native textures, DC button prompts, leaf-share, English language set).
  Diagnostics: computed calls to SH-4 return addresses / bad addresses -> stub reports object, vtables (+0, +0x1C) and the
  TMainTask task tree (dc_mips_rt.c). Write-watch: write-guard core FLYCAST_WWATCH=<phys>; PS2 data window phys =
  0x0CF00000 + (addr - 0x600000); heap page i (addr >= 0xA00000) = 0x0D300000 + (i-1) MiB (page 0 = 0x0CF00000).
  The in-game WATCH= build (UBC / read-only page) does NOT work in flycast (neither is emulated).
- Flycast always runs with full framebuffer emulation (run_flycast.sh; benchmark-accurate).
- Focused rule tests: `python3 tests/translator/test_rules.py` (mips_dest, fold_addr, missing return, -fno-weak, alignment,
  custom delete, family vtables + shape filter, vtable slice cache).
- mwabi output cached per unit (source + mwabi.py + the unit's vtable-row slice, `<out>.vtkey`): a CSV change re-runs mwabi
  only where the unit's classes changed.
- `src/game/asm_c/` (6 Squirrel functions, host differential tests `tests/asm_c/run.sh`: 0 mismatches) is opt-in (`ASM_C=1`);
  build variables are stamped (build/config.stamp) so changing them reruns what they affect.
- SQCHECK=1 diagnostics (dc_sqcheck.c): table invariants, SquirrelPlus.Run nesting (0x30A0C0/0x30A2B0), script error text
  (_sqerrorhandler_ 0x308580 wrapper). Stack overflow report prints a code-address scan of the stack (dc_stackguard.c).
- docs/COMPATIBILITY.md has rows for all of the above.

## Next actions
0. Machine limits (two swap-thrash freezes 2026-12-07/08): heavy jobs via tools/memguard.sh (dcport.slice 4.4 GB), whole-game
   links exclusive (auto lock), 2 emulators max. After a freeze: kill orphan scopes under dcport.slice, then resume agents.
1. Workstreams: docs/WORKSTREAMS.md (register), docs/AGENT_RULES.md, docs/PERF.md. Integrate agent patches one batch per
   build, each with a game boot (RAM32 default + FLYCAST_FULLMMU=1). Done through b7. Remaining order:
   b8 src/pvr/integration.patch + assets/tools/integration_afs_full.patch (+ seed assets/converted/pvrtex/vq) ->
   b9 src/aica/integration.patch, then src/movie/integration.patch, tools/input/integration.patch ->
   b10 src/mem/integration.patch (COLD=1 + src/mem/pinned.txt; boot FULLMMU) + src/prof/patches/argsp_native.patch + VU1
   translator (agent confirms tools/vu1c.py) + DMA memcpy sdk_map (0x67EB10/0x67EBC0) + src/mem/bss_trim.patch ->
   later: tools/audit/patches/layout_check.patch (full decomp recompile; take with the next mwret.cc change),
   assets/tools/release_profile.patch (make dist), assets/tools/gamelink_nm_memo.patch. Refresh build-snap/ after each
   verified build.
2. Continue fault-by-fault to the first GS frame (`build/run/last.png`).
3. ABI classes still open (ABI agent quantifies): pass-through args lost by decomp/family signatures (e.g. w3_call1_return_arg
   0xE9C00 forwards a1), indirect jalr calls to wide-arg functions, decomp D_ data definitions shadowing original data.
4. Stock 16 MiB fit (DMA agent: census, heap profile, cold-code paging prototype in src/mem/).
5. Assets build-time only (user 2026-12-08): PVR-native textures (PVR agent), AICA-native audio (AICA agent), models/stage
   data + coverage reports (build agent), DC button prompts (VMU agent). No runtime conversion; misses = coverage bugs.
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
