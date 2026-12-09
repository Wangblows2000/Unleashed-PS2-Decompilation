# Handoff (2026-12-08, session 5, 09:00)

Repo: `/home/wobbles/Desktop/unleashedps2/repo`, branch `dreamcast-port` (pushed). Game data: `~/Desktop/game` (complete, read-only).
Tools: KOS `/opt/toolchains` (`. env.sh`), flycast-headless `~/Downloads/saturncast-linux-x64/flycast/` (`tools/run_flycast.sh <gdi|elf> [fields]`),
vgmstream-cli `~/src/vgmstream/build/cli/`, pvrtex `~/src/pvrtex/pvrtex`, minimal ffmpeg `~/src/ffmpeg/inst/bin/ffmpeg`.
Write-guard flycast (debug only): core `~/src/flycast/build-lr/flycast_libretro.so` (patch `tools/flycast/0005-write-guard.patch`),
run dir `~/src/flycast-wg`; env `FLYCAST_WGUARD=lo:hi` (below-sp / cross-stack writes), `FLYCAST_WWATCH=<phys>` (every write to a word),
PC ring dump when execution reaches pc < 0x1000. Forces the interpreter (timing differs from dynarec).

## Build / boot
```
. ./env.sh && tools/memguard.sh 3500 env MEMGUARD_EXCL=gamelink make -j4 gdi   # incremental; COLD=1 default; ADXFTRACE=1 logs AFS ids
OUT=build/run_mmu RAM32=1 TMO=1500 WALL=1400 tools/run_flycast.sh build/gdi/disc.gdi 3600 "arch: exit return code"   # no card
OUT=build/run_vmu RAM32=1 TMO=1500 WALL=1400 tools/run_game_vmu.sh build/gdi/disc.gdi 3600   # A1 VMU + A2 Purupuru, PNGs
# FLYCAST_FULLMMU=1 is the harness default (run_flycast.sh, run_game_vmu.sh, run_script.py): COLD=1 needs real TLB misses.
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
  CURRENT (2026-12-09 08:00, b34): stage loads reach the last MActionSonic state (7) with 0 faults on 0x18 / 0x12 / 0x3C;
  title_idle + title_bgm PASS (b34). Fixed b25-b34, all level-agnostic: fwd-def call sites (b25; trimmed to 3 verified rows
  b26, 39 functions native again); walked gimmick table 0x7BFE10 + Squirrel {name,fn} holes (gamelink walked_tables,
  b26); every linked function in multi-instance units gets its game_funcs entry (614 raw data pointers, b27); fn tables
  with NULL holes (CRI cvFs +0x60) + mips2c lui/addiu fold window 64 (b28); overlay entries from formed addresses /
  frame-opening data pointers (9 functions in 8 overlays, ENM_NIGH 0x8E6690, b30); EE preemption: native KOS waits are
  EE interrupt windows, mutex waits hand the token to the owner (CRI server threads 3/4 starved at state 7, b33,
  tests/audit/eesched); ANON demand heap with overlay images carved from the pool (b34). Audits that fail the build
  class: tests/audit/{datafn,fnaddr,ovlfn,eesched}. Watchdog keeps reporting every 30 s past 120 s (threads, ps2k
  state, cold pager). PVR/VU1: strip batching (b31) + 2-bone skin pairs (b33): vstress objects 86.7 -> 82.8 ms, exact.
  REMAINING STAGE BLOCKER: .cold paging thrash after state 7 (~100 pages cycling through 16 frames, ~20 page-ins/s,
  ~40-54 ms each; hot.txt was measured on boot/title only). SH-4 agent: union stage hot set (DR/0x12/0x3C) ->
  src/mem/hot.txt, gate = DR reaches CHN.AIX. OPEN REGRESSION: tests/vmu/game/b19_save.pad times out at step 54
  (OK on "create game data" does nothing) since b27/b28 (b26 PASS); ABI agent bisecting (addr_map / fn_table_holes /
  fold window). Emulator slot count: count distinct --out dirs of running flycast-headless (pgrep -f self-matches).
  EARLIER (2026-12-09 01:30): b20-b22 built; b22 in test. Boot tests (snapshots build-snap/unleashed_b2N.elf +
  build-snap/b2N_gdi): title_idle + title_bgm PASS on b20, b21, b22; VMU save + reload after restart PASS on b21
  (SELECT FILE shows the saved DATA:1 with portrait/date; b19_reload.pad Options exit now retries B). Stage bench
  (user standing test after the established ones, docs/STAGE_BENCH.md): `tests/stage/stage_pad.py ID` pokes CGameSetting
  (0x0087F7B0) + next mode 4 so the ORIGINAL mode change builds MActionSonic; Dragon Road Act 1 = 0x18 (stg041),
  trial stages 0x12 (stg031 day) / 0x3C (stg131 night). Run: FLYCAST_PRIO=1 tools/input/run_script.py
  tests/stage/dragon_road_a1.pad GDI --ram32 --out build-stage/run_bN --wall 4200 ...; tests/stage/bench.py RUN --elf ELF.
  Stage blockers fixed level-agnostically (same failure on all three stages): (1) argument forwarders narrowed to 0
  args -> new(heap pointer) 18 MB TEMP request (b21, gamelink ind_forwarder + force_bin); (2) AFS repack gave
  zero-size one. entries no bytes -> original walker FD750 read "space   " as a child count -> new(0x8585916C)
  (b22, build_dc_afs.py; 88 entries, tests/audit/afsone). stg031 (0x12) then called the game's abort(): b22 routes
  abort/Exit to dc_game_abort (caller + stack scan). b22 result: 0x18, 0x12 and 0x3C all get past both load failures
  (AREA1/AREA2 allocated) and then abort in the game's own "vector::at index out of range" check (func_001FF6F0 <-
  001FF1D0 <- 001EF830 <- 001F30B0 <- 001F32E0 <- 00583770 <- 005E6B40), the same chain on all three stages; ABI agent
  investigating (translator path vs converted set/collision data vs stubbed platform state).
  b23 (2026-12-09 02:00): root cause = MW vcall on `this` forwarding an untouched a1 (CPhysicsUnit_vfunc03 0x201E30 ->
  SetCollisionFilter got the vtable pointer as filter index); force_bin rows 201E30/1EFFC0 (fwd_scan section 25). Also
  async dc_dbgio (TXI ring + exit sync wraps), abort_msg, VU1/PVR fan batching, vram_precheck. b24: build_memo +
  vu_trim + vu1_ta_memo (terrain -9%, TA words identical), xargs_named (10-arg named call 0x22D450). Boots: b23 title
  PASS; b24 title_idle, title_bgm, VMU save + reload PASS. Dragon Road on b23: no abort, MActionSonic reaches state 7
  (field 6443), NOW LOADING persists (main thread busy, no STG BGM request) then FAULT evt 0040 pc func_0010C6C0 (.cold)
  tea 74e02f86 at field 12072 (ABI agent). 0x12/0x3C on b24 in test.
  b20: overlays (tools/overlays.py DCO1, ENM_DAY resident), FILEIO "3100", leaf_copy (texture garbage fixed), t4_plan
  buttons. b21: forwarders, heap BAD stack scan, scan_index (title 29.7 -> 22.7 ms/f), VU1 asm clipper + fans,
  resolve memo, own-stack guard, movie UVs/A-V sync, IOP buffers, VMU icon. b22: afs_zero_entry, game_abort,
  fwd-direct (4 rows), dc_dbgio (serial wedge), ps2kt thr_hi bound (0.49 -> 0.35 ms/f). In tree for b23: VU1+PVR fan
  batching (terrain -7%, word-exact; GS_PVR_PRIMSW stays 0: vstress gate failed).
  Open: stg031 abort cause (b22 run), white Sonic / PVR band diag (PVR), PRIM 4/5 rebuild cost (VU1+PVR, exact
  memo), ANON 64 KiB UTLB hang (DMA: miss ring; 1 MiB stays default), next SH-4 hotspot on b21 profile.
  b15-b16: mips2c f0 delay-slot fix (AUTO_LOAD), VU1 phase 2 direct TA.
  b13/b14: VU1 native kernels, GS-PVR present on every DISPFB write (first visible frame), ADC fast path, argmask
  soundness. b12: stack-arg ABI fixes.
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
   build, each with a game boot (FULLMMU). Done through b10 (+ b11 building). Pending: ABI agent reclayout
   (tools/audit/patches/mw_reclayout.patch, when reported), layout_check.patch (full decomp recompile), VU1
   vu1use hot list -> coldsplit --keep (once VU1 programs run), PVR <= PS2 leaf form, SH-4 indirect-call target sets.
   Refresh build-snap/ after each verified build.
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
