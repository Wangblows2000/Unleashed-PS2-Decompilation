# Stage sweep: every playable unit, crash / hang / black-screen classification (owner: SWEEP)

Goal (user, 2026-12-20): the whole game crash-free and stable, and 33 ms per game update in every stage (not only DR).
This file is the unit list, the method and the result table. Fixes go to the owners (root cause, whole bug class).

## Units (from the game's own data)

- Stages: CGameSetting stage table `0x007A94E0` (90 ids, `tests/stage/stage_pad.py`); a stage exists when its
  `stgNNN.one` is on the disc (assets/manifest.csv): **49** = test stg001 + 22 day + 26 night.
  `no % 10` = type: 1 act 1, 2 act 2, 3 act 3, 4 act 4 (night) / -, 5 boss, 6 entrance (night, TWN/ENT.ADX). Kind per
  unit comes from the BGM the run requests (BOSS/*, TWN/ENT, STG_S, STG_E) and is in the table.
- Missions (sce_list.nut DAY_ACT1_M1..M3, MISSION_EX) reuse the act stage files with a mission entry: not swept yet.
- Hubs: MWorld (mode 14, world map), MAdventure (mode 6): towns = capital screens. The adventure start place is the
  save's "default start" (save object `func_00420340()` = `0x008922F0`, `+0x3EA0`, read by world.nut CheckDefaultStart
  through CScenarioManager::GetDefaultStart `func_0036F600`; range 0..18 checked by the save reader against
  `D_007605C0..C4`) = sce_list.nut `ar_def_start_`: world, title, then 8 places x day/night (myk, eu, afr, tun, chi,
  pet, bea, egg), none. Unit `town:K` pokes it before the mode 6 request. Result (b197p): with a fresh profile the
  scenario sequence wins (world.nut CheckScenarioSequence -> CScenarioManager func_00370D80 -> func_0036F910): mode 6
  -> MScenario 15 -> MMovie 13 (opening) with K = 2 (myk_day), i.e. the story start path (covered by the story tests,
  tests/input/game/opening_*.pad / tutorial.pad). Towns past Apotos need a mid-story scenario state: open.
- MWorld (mode 14) has no MOBJECT_MODULE_* name (the script ChangeMode table) and no native request: debug-only. From
  the title it shows the world map, then hangs ~30 s into input (b197p run mode_14: main thread 92 % in
  func_001575E0 = SQVM::Pop with a huge count, called from sq_pop func_00119B60). Not a retail path: not reported.

## Method

```
python3 tests/stage/sweep_pad.py UNIT[,UNIT...] --play-fields 3600 -o X.pad      # UNIT: 0xID | mode:N | town:K
python3 tools/input/run_script.py X.pad <GDI> --out RUN --wall 9000 --png-every 600
python3 tests/stage/sweep_check.py RUN --elf <ELF>      # per-unit verdict + sweep.json
python3 tests/stage/sweep_table.py build-sweep/runs    # the table below
```
- Boot, AUTO_LOAD SYS create and title exactly as tests/stage/stage_pad.py; then per unit the same pokes as
  SetStage + mode request 4 (or mode 6 / 14). "Loaded" = MActionSonic state word (`*0x00872CAC + 0x1C`) >= 8, so no
  per-stage BGM table. A comma list is a chain (one boot, each unit started from the previous one: mode 4 -> 4
  teardown + rebuild); a fault in a later unit of a chain is re-run alone before it is reported.
- Play: 600-field blocks of forward stick, jump, X held (boost / attack), turns, double jump, B, Y, short back-pull;
  towns: cursor moves, A picks, B backs out. Pass 1 = 3600 fields (1 emulated minute) per unit.
- Verdicts (sweep_check.py): FAULT (`FAULT:`, GAME: abort / null call / PS2 instruction / not-linked call; pc and pr
  symbolized with the build's ELF), MISSING, HEAP, HANG (game update counter `0x00874524` still for >= 600 fields
  after load, or dc_hwwatch `HANG beat`), NOLOAD, BLACK (>= 75 % of post-load periodic PNGs near-black or flat),
  FROZEN, INCOMPLETE, PASS. `pvr_mem` = KOS "out of PVR memory" + `GS-PVR: VRAM .. refused` lines.
- ms/update: emulated SH-4 ms per game update over the play window, from the PROF build's `BENCH u= t=` lines
  (fallback: the update counter trace). 33 ms is the goal.

## Results

### Findings (newest first; each reported to main when found)

- b199p stg043 0x1A / stg045 0x1C: FAULT at load (MActionSonic state 2): pc func_00115810+0x2A pr func_000EB260+0x8A, tea
  0x01FC00x0; func_00115810 parses entry 1 of entry 5 of the stage archive as a 0xA0-record table, gets a nested
  `one.` (havok plane_collision) container, count word "plan" -> runs off memory. **Original data, unreachable: skipped.**
  (a) bytes: original AFS vs the b199p GDI's ONEPS2.AFS (decoded DCZ3/DCZ4) for ids 3096 and 3109-3112 (stg044/045
  archives, set_stage045, gimmick, havok_A): identical .one structure (entry count, order, names, nesting); every
  leaf byte-identical except the converted .svr / .nep / .dat textures (scratch tool: afscmp.py + onecmp.py).
  (b) reachability: set_stage043 / 045 hold 8 empty 16-byte area sets (128 B, no objects, no goal; same for
  stg072 / stg112), no missionNNN sets (every reachable act has some), no chip-talk file; sce_list.nut stage kinds per
  area are DAY_ACT1 / DAY_ACT2 (+ missions) / NIG_ACT_A..D / BOSS / entrance, and the day BOSS (x5, BOSS/DAY.AIX) exists
  for MYK / EUC / SEA / EGB only (stg045 would be a Chun-nan day boss; it reuses stg041 models).
  stg072 0x2B (the other empty-set day stage) faults at load too, one step later: pc func_00115F40+0x32 pr
  func_000EBA90+0x9C tea 8 (func_00115810 set t->a = 0 for a < 0x20 entry, then a null record table is read): same
  class, skipped. stg112 0x31 (empty set) is run last in its chain.

- b197p, stage teardown (mode 4 -> 4 request; the same MActionSonic teardown as every stage exit):
  - stg033 0x14 exit: HANG, main 93 % in ~CPhantomUnit (CPhantomUnit_Destruct_001FBA10) `while (r->h6 > 0) rel(r)` with
    `r->h4 == 0` (rel never decrements): a phantom ref object with memSizeAndFlags 0 (freed / overwritten / never set).
  - stg125 0x3A exit: FAULT evt 0040 pc func_000D57A0+0x2E pr free_block+0x1B2 tea 0x40A00010 (5.0f used as a
    pointer); stack ~CEventCollision -> func_00200760 -> free_block.
- b197p stg155 0x4C (night boss) load end, at the BOSS/NIGHT.ADX request: FAULT evt 0040 pc = pr = 0x3F800000 (1.0f
  used as a return address); stack words full of 3f800000 = stack overrun (fixer ws-stab2).
- b197p MWorld mode 14 (debug-only): SQVM::Pop loop hang (above), not reported.
- The hex-row panel seen in dev PNGs is dc_crumb (dev hang-diagnostic overlay; not in NOSTATS / release builds).
