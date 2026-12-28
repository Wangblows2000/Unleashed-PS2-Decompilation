# Stage sweep: every playable unit, crash / hang / black-screen classification (owner: SWEEP)

**Status (28 Dec 2026):** the port is considered finished at release 26a47a108; later releases are bug fixes. The speed goal was not met in every stage: figures (console estimates) and open points are in HANDOFF.md.

Goal (user, 2026-12-20): the whole game crash-free and stable, and 33 ms per game update in every stage (not only DR).
This file is the unit list, the method and the result table. Fixes go to the owners (root cause, whole bug class).

## Units (from the game's own data)

- Stages: CGameSetting stage table `0x007A94E0` (90 ids, `tests/stage/stage_pad.py`); a stage exists when its
  `stgNNN.one` is on the disc (assets/manifest.csv): **49** = test stg001 + 22 day + 26 night.
  `no % 10` = type: 1 act 1, 2 act 2, 3 act 3, 4 act 4 (night) / -, 5 boss, 6 entrance (night, TWN/ENT.ADX). Kind per
  unit comes from the BGM the run requests (BOSS/*, TWN/ENT, STG_S, STG_E) and is in the table.
- Missions: the game's mission table is the compiled script `mission.nut` (AFS entry 1 = ONE_PS2\STARTUP_DUMP.ONE
  entry 1), loaded at boot by StartupDump_UpdateLoad `func_0010D020` into CGameSetting `+0xD4` (`+0xD0` = pointer to it;
  entries 0x3C bytes, u16 UniqId first). `tests/stage/mission_table.py` decodes it: **109** entries (UniqId StageType
  StageNo MissionId MissionType LimitTime ClearNum StartArea EndArea StartPoint StartCamera LoadType):
  68 StageType-1 missions (= the `missionNNN` set data in set_stageXXX.one, NNN = UniqId), 32 StageType-0 act starts
  (MissionType -1; night acts once per area A..E = the night act sections), 9 bosses (UniqId 101-109).
  StartMission `func_0010D8D0`(gs, UniqId): `gs+0xC8` = UniqId, next mode `0x0087452C` = 4, request `gs+0xC4` = 1.
  Stage init (code at `0x000E7674`) clears the mission when the section word `gs+0x0C` >= 6, else `func_0010DC50`
  copies the entry to `gs+0x88`, SetStage(gs, entry stage `+0x38`) and section = entry `+0x28`.
  Sweep unit `mis:N` (sweep_pad.py) does the same pokes (`0x0087F878` = N, `0x0087F7BC` = 0, mode 4 request), taps A
  while loading (mission title card), traces `mission` / `section`; sweep_check verdict NOMISSION when `+0xC8` != N
  at load. Chains M1-M9 in `tests/stage/sweep_chains.txt`: 89 units (all StageType-1 missions, StageType-0 entries
  starting past area A or spanning areas, controls mis:5 and mis:105), 1800 play fields each (30 s < most limits).
  No mission uses the dummy stages 043 / 045 / 072 / 112.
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
  FROZEN (`picture_life` in bench.py, the same rule as bench.py and render_live.py: fewer than 3 pictures that are surely
  the game's, or none for 600 fields; the perf line's change once a second does not count), INCOMPLETE, PASS. `pvr_mem` = KOS "out of PVR memory" + `GS-PVR: VRAM .. refused` lines.
- ms/update: emulated SH-4 ms per game update over the play window, from the PROF build's `BENCH u= t=` lines
  (fallback: the update counter trace). 33 ms is the goal.

## Results

### Findings (newest first; each reported to main when found)

- **Sweep of 33 stages, those without a log and the bosses / wand stages** (hw-uv, disc c18p = hw-c18 22823d85f, Deck, 6 boots, 2,400 fields of play each, running forward; 2026-12-24): 31 load and play,
  0 FAULT / HANG / PVR-GUARD. The other two, 0x1B (stg044) and 0x31 (stg112), fault at load (`func_00115810+0x2A`, called from `func_000EB260`): no stages of the game (below), leave them out of chains.
  ms = emulated time per update; translated = VU1 program runs per update no native kernel took; lib = runs of the PS2 clipper library. a93be28a / e3417525 never ran.
  0x57's lib runs are the float-uv scenery that hw-uv took to the strips afterwards. 0x58 and 0x46 are the only two with translated runs that count.

  | stage | load f | ms/update | max stall f | translated | lib | |
  |---|---|---|---|---|---|---|
  | 0x00 | 623 | 33.4 | 3 | - | - |  |
  | 0x07 | 701 | 64.6 | 7 | 0.0 | 1.9 |  |
  | 0x0A | 800 | 73.3 | 69 | - | - |  |
  | 0x13 | 631 | 47.2 | 5 | 0.0 | 1.7 |  |
  | 0x14 | 609 | 51.1 | 6 | 0.0 | 2.5 |  |
  | 0x16 | 780 | 87.2 | 25 | 0.0 | 1.9 |  |
  | 0x19 | 611 | 55.4 | 8 | 0.0 | 0.8 |  |
  | 0x1F | 686 | 52.0 | 8 | 0.0 | 2.6 |  |
  | 0x25 | 609 | 44.0 | 110 | 0.0 | 0.3 | Sonic died, fade |
  | 0x28 | 948 | 110.9 | 42 | 0.0 | 2.0 |  |
  | 0x35 | 1039 | 73.6 | 105 | 1.5 | 17.9 |  |
  | 0x36 | 788 | 54.8 | 53 | 0.0 | 1.0 |  |
  | 0x37 | 779 | 56.6 | 19 | 0.0 | 0.2 |  |
  | 0x3A | 659 | 94.7 | 16 | 6.7 | 3.1 |  |
  | 0x3B | 938 | 67.9 | 94 | 0.8 | 12.4 |  |
  | 0x3C | 1016 | 52.6 | 40 | 0.0 | 1.1 |  |
  | 0x41 | 1213 | 72.1 | 152 | 0.0 | 21.3 |  |
  | 0x43 | 733 | 57.7 | 6 | 0.0 | 0.5 |  |
  | 0x46 | 831 | 143.5 | 19 | 107.3 | 11.0 |  |
  | 0x47 | 902 | 78.4 | 101 | 0.0 | 7.9 |  |
  | 0x49 | 774 | 89.4 | 14 | 4.5 | 24.7 |  |
  | 0x4C | 786 | 91.4 | 19 | 8.7 | 2.2 |  |
  | 0x4D | 1085 | 61.3 | 164 | 1.0 | 10.4 |  |
  | 0x4E | 885 | 113.8 | 16 | 0.2 | 0.3 |  |
  | 0x4F | 839 | 99.9 | 9 | 0.0 | 0.6 |  |
  | 0x53 | 934 | 76.0 | 106 | 0.0 | 19.7 |  |
  | 0x54 | 1090 | 50.4 | 15 | 0.0 | 0.3 |  |
  | 0x55 | 896 | 44.7 | 12 | 0.0 | 0.4 |  |
  | 0x57 | 781 | 154.0 | 20 | 0.0 | 564.8 |  |
  | 0x58 | 785 | 124.7 | 45 | 118.5 | 10.9 |  |
  | 0x59 | 1070 | 72.0 | 125 | 0.0 | 33.5 |  |
- c18m stg154 0x4B: "Now loading" for ever (MActionSonic state 1, load step 4, 1.25 s an update). **Not a stage of the game: skipped, nothing to fix.** By reading:
  (a) the loader has no case for stage number 154 in any of its three archive switches (`func_000E8DB0` step 2, `func_000E9260` steps 2 and 4),
  so it loads the default AFS 2894 (`stage_model_A.one`, 3,976 bytes) as the stage's model archive, and `func_000EAF10` walks that wrong layout;
  (b) no way in: the world map (`func_0036C110`, `func_0036BF40`), the entrances (table 0x760A00) and the mission table never give 0x4B.
  Its archives (AFS 3500 `effect_stage154_A.one`, 3508 on) are on the disc, but no code names them. stg044 0x1B: no case in `func_000E9260` and
  no way in either (same as stg043 / stg045 below; not run). stg112 and stg152 have no way in, but the loader knows them.
- Seven stages run on the game disc c18n (f8850b7ef, laptop, two chains, 1,200 fields of play each; 2026-12-24): all load, 0 FAULT / HANG / PVR-GUARD.
  Load = fields from the request; ms = emulated time per update over the first 60 updates of play (console cost model).

  | unit | what | load f | ms/update | picture in play (mean of 0-255) |
  |---|---|---|---|---|
  | 0x25 | stg062 SEA day | 680 | 58.7 | 127, later dark: Sonic died twice (state 10), fade |
  | 0x58 | stg175, last boss | 742 | 391 | 27-66 |
  | 0x59 | stg176 EGB entrance | 1107 | 52.8 | 35-41 |
  | 0x0D | stg022 SNW day | 702 | 33.6 | **3-5: black but for the HUD** |
  | 0x19 | stg042 CHN day | 627 | 73.7 | 60-71 |
  | 0x24 | stg061 SEA day | 724 | 42.3 | 98-115 |
  | 0x55 | stg172 EGB night | 706 | 48.1 | 27-48 |

  0x0D has no way in from the story either (world map, missions, entrances as above), and its archives hold next to nothing (stg022.one 360 bytes, both
  stage models 456 bytes): nothing to draw. 0x58: the VU1 program 82b9cf29 (skinned, two layers) runs translated, 139 of 361 ms an update; branch hw-boss
  makes the strips take it. Loading 0x59 after 0x58 has one update of 5.8 s (4.4 s of it drive); the HANG report comes at 60 s in a load (10 s in play).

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

- b199p (tex-b57 7641bc2f): both b197p teardown classes fixed: stage exits 0x3A->0x46, 0x14->0x16, 0x28->0x2E,
  0x3B->0x41, 0x06->0x07, 0x12->0x13 pass; 0x4C loads and plays (alignment-dependent per ws-stab2: fix e1b78cf4, b200s).
  Stage loads take 600-1120 fields from the request; the loading screen picture changes at least every 61 fields
  throughout (a dc_hwwatch report while loading = one long load step, not a visible freeze).
- b197p, stage teardown (mode 4 -> 4 request; the same MActionSonic teardown as every stage exit):
  - stg033 0x14 exit: HANG, main 93 % in ~CPhantomUnit (CPhantomUnit_Destruct_001FBA10) `while (r->h6 > 0) rel(r)` with
    `r->h4 == 0` (rel never decrements): a phantom ref object with memSizeAndFlags 0 (freed / overwritten / never set).
  - stg125 0x3A exit: FAULT evt 0040 pc func_000D57A0+0x2E pr free_block+0x1B2 tea 0x40A00010 (5.0f used as a
    pointer); stack ~CEventCollision -> func_00200760 -> free_block.
- b197p stg155 0x4C (night boss) load end, at the BOSS/NIGHT.ADX request: FAULT evt 0040 pc = pr = 0x3F800000 (1.0f
  used as a return address); stack words full of 3f800000 = stack overrun (fixer ws-stab2).
- b197p MWorld mode 14 (debug-only): SQVM::Pop loop hang (above), not reported.
- The hex-row panel seen in dev PNGs is dc_crumb (dev hang-diagnostic overlay; not in NOSTATS / release builds).

### Table (`tests/stage/sweep_table.py build-sweep/runs`; ms/update from PROF BENCH lines; INCOMPLETE = run cut by the 00:46 laptop reboot)

| unit | what | BGM | build | verdict | load f | ms/update | stall f | pvr_mem | detail | run |
|---|---|---|---|---|---|---|---|---|---|---|
| u00 | stg001 MYK day t0 | STG_S/MYK.AIX | b199p | PASS | 721 | 52.9 | 9 | 0 |  | 0x3A_0x46_0x00_0x1C |
| u06 | stg011 MYK day t0 | STG_S/MYK.AIX | b197p | PASS | 605 | 121.7 | 19 | 5 |  | 0x06_0x07_0x0C_0x0D |
| u06 | stg011 MYK day t0 | STG_S/MYK.AIX | b199p | PASS | 604 | 128.1 | 17 | 4 |  | 0x06_0x07_0x0C_0x0D |
| u07 | stg012 MYK day t1 |  | b197p | FAULT |  |  |  | 0 | @9959 FAULT: evt 0040 pc 4002aa94 pr 8c073a1a tea 00000014 [pc func_000D57A0+0x18 / pr free_block+0x1B2] | 0x06_0x07_0x0C_0x0D |
| u07 | stg012 MYK day t1 | STG_S/MYK.AIX | b199p | PASS | 926 | 157.5 | 30 | 4 |  | 0x06_0x07_0x0C_0x0D |
| u0A | stg015 MYK day t4 | BOSS/DAY.AIX | b197p | PASS | 605 | 391.0 | 90 | 5 |  | 0x0A |
| u0C | stg021 SNW day t0 | STG_S/SNW.AIX | b199p | PASS | 1033 | 93.7 | 43 | 3 | @15149 HANG beat 11445 main 8c11eabc 8c11eabc / aica-ad p9  s2 -            8c11eabc 8c11eabc / adxf    p11 s3 sem_wait_ | 0x06_0x07_0x0C_0x0D |
| u0D | stg022 SNW day t1 | STG_S/SNW.AIX | b199p | BLACK | 1054 | 69.6 | 43 | 0 | @20099 HANG beat 13163 main 8c070bc6 8c070b84 / aica-ad p9  s2 -            8c11eabc 8c11eabc / adxf    p11 s3 sem_wait_ | 0x06_0x07_0x0C_0x0D |
| u12 | stg031 EUC day t0 | STG_S/EUC.AIX | b197p | PASS | 697 | 137.6 | 28 | 16 |  | 0x12_0x13_0x18_0x19 |
| u12 | stg031 EUC day t0 | STG_S/EUC.AIX | b199p | PASS | 758 | 126.0 | 40 | 11 |  | 0x12_0x13_0x18_0x19 |
| u13 | stg032 EUC day t1 |  | b197p | HANG |  |  |  | 0 | @10382 HANG beat 10116 main 40287824 402878a2 / aica-ad p9  s3 cond_wait    8c11e898 8c11e898 / adxf    p11 s3 sem_wait_ | 0x12_0x13_0x18_0x19 |
| u13 | stg032 EUC day t1 | STG_S/EUC.AIX | b199p | PASS | 1315 | 113.8 | 21 | 48 | @10443 HANG beat 10095 main 8c070bc6 8c070b84 / aica-ad p9  s3 sem_wait_tim 8c11eabc 8c11eabc / adxf    p11 s3 sem_wait_ | 0x12_0x13_0x18_0x19 |
| u14 | stg033 EUC day t2 | STG_S/EUC.AIX | b197p | PASS | 605 | 102.7 | 14 | 7 |  | 0x14_0x16_0x1A_0x1B |
| u14 | stg033 EUC day t2 | STG_S/EUC.AIX | b199p | PASS | 604 | 105.0 | 15 | 3 |  | 0x14_0x16_0x1A_0x1B |
| u16 | stg035 EUC day t4 |  | b197p | HANG |  |  |  | 0 | @10261 HANG beat 10548 main 402877f4 402878a2 / aica-ad p9  s2 -            8c11e898 8c11e898 / adxf    p11 s3 sem_wait_ | 0x14_0x16_0x1A_0x1B |
| u16 | stg035 EUC day t4 | BOSS/DAY.AIX | b199p | PASS | 701 | 194.2 | 55 | 3 |  | 0x14_0x16_0x1A_0x1B |
| u18 | stg041 CHN day t0 | STG_S/CHN.AIX | b199p | PASS | 797 | 109.9 | 26 | 28 |  | 0x12_0x13_0x18_0x19 |
| u19 | stg042 CHN day t1 | STG_S/CHN.AIX | b199p | INCOMPLETE | 1223 | 146.1 | 16 | 15 | @20395 HANG beat 13361 main 8c070bc6 8c070b84 / aica-ad p9  s2 -            8c11eabc 8c11eabc / adxf    p11 s3 sem_wait_ | 0x12_0x13_0x18_0x19 |
| u1A | stg043 CHN day t2 |  | b199p | FAULT |  |  |  | 0 | @15147 FAULT: evt 0040 pc 4014973c pr 4013d732 tea 01fc0080 [pc func_00115810+0x2A / pr func_000EB260+0x8A] | 0x14_0x16_0x1A_0x1B |
| u1C | stg045 CHN day t4 |  | b199p | FAULT |  |  |  | 0 | @19668 FAULT: evt 0040 pc 4014973c pr 4013d732 tea 01fc0060 [pc func_00115810+0x2A / pr func_000EB260+0x8A] | 0x3A_0x46_0x00_0x1C |
| u1E | stg051 PTR day t0 | STG_S/PTR.AIX | b199p | PASS | 673 | 125.3 | 44 | 4 |  | 0x1E_0x1F_0x24_0x25_0x2A |
| u1F | stg052 PTR day t1 | STG_S/PTR.AIX | b199p | PASS | 1275 | 91.2 | 21 | 5 | @10379 HANG beat 10125 main 8c070bc8 8c070b84 / aica-ad p9  s3 sem_wait_tim 8c11eabc 8c11eabc / adxf    p11 s3 sem_wait_ | 0x1E_0x1F_0x24_0x25_0x2A |
| u24 | stg061 SEA day t0 | STG_S/SEA.AIX | b199p | INCOMPLETE | 795 | 78.4 | 44 | 0 |  | 0x1E_0x1F_0x24_0x25_0x2A |
| u28 | stg065 SEA day t4 | BOSS/DAY.AIX | b197p | PASS | 623 | 217.4 | 39 | 5 |  | 0x28_0x2E_0x2B_0x2A |
| u28 | stg065 SEA day t4 | BOSS/DAY.AIX | b199p | PASS | 604 | 206.5 | 62 | 5 |  | 0x28_0x2E_0x2B_0x2A |
| u2B | stg072 EGB day t1 |  | b199p | FAULT |  |  |  | 0 | @15258 FAULT: evt 0040 pc 40199cde pr 4015979c tea 00000008 [pc func_00115F40+0x32 / pr func_000EBA90+0x9C] | 0x28_0x2E_0x2B_0x2A |
| u2E | stg075 EGB day t4 |  | b197p | HANG |  |  |  | 0 | @10323 HANG beat 9696 main 402878a2 402878a2 / aica-ad p9  s2 -            8c11e898 8c11e898 / adxf    p11 s3 sem_wait_t | 0x28_0x2E_0x2B_0x2A |
| u2E | stg075 EGB day t4 | BOSS/LAST1.ADX | b199p | PASS | 948 | 584.5 | 76 | 1 |  | 0x28_0x2E_0x2B_0x2A |
| u35 | stg116 MYK night t5 | TWN/ENT.ADX | b197p | PASS | 770 | 125.2 | 47 | 31 |  | 0x35 |
| u3A | stg125 SNW night t4 | BOSS/NIGHT.ADX | b197p | PASS | 605 | 347.5 | 29 | 5 |  | 0x3A_0x46_0x00_0x1C |
| u3A | stg125 SNW night t4 | BOSS/NIGHT.ADX | b199p | PASS | 604 | 350.8 | 25 | 1 |  | 0x3A_0x46_0x00_0x1C |
| u3B | stg126 SNW night t5 | TWN/ENT.ADX | b197p | PASS | 771 | 132.7 | 34 | 5 |  | 0x3B_0x41_0x47_0x4D |
| u3B | stg126 SNW night t5 | TWN/ENT.ADX | b199p | PASS | 811 | 137.0 | 48 | 7 |  | 0x3B_0x41_0x47_0x4D |
| u41 | stg136 EUC night t5 |  | b197p | HANG |  |  |  | 0 | @10442 HANG beat 10052 main 40287824 402878a2 / aica-ad p9  s3 sem_wait_tim 8c11e898 8c11e898 / adxf    p11 s3 sem_wait_ | 0x3B_0x41_0x47_0x4D |
| u41 | stg136 EUC night t5 | TWN/ENT.ADX | b199p | PASS | 1121 | 144.1 | 74 | 4 | @10502 HANG beat 9979 main 8c11eade 8c11eade / aica-ad p9  s3 sem_wait_tim 8c11eabc 8c11eabc / adxf    p11 s3 sem_wait_t | 0x3B_0x41_0x47_0x4D |
| u46 | stg145 CHN night t4 |  | b197p | FAULT |  |  |  | 0 | @9953 FAULT: evt 0040 pc 4002aaaa pr 8c073a1a tea 40a00010 [pc func_000D57A0+0x2E / pr free_block+0x1B2] | 0x3A_0x46_0x00_0x1C |
| u46 | stg145 CHN night t4 | BOSS/NIGHT.ADX | b199p | PASS | 800 | 431.2 | 59 | 1 |  | 0x3A_0x46_0x00_0x1C |
| u47 | stg146 CHN night t5 | TWN/ENT.ADX | b199p | PASS | 1064 | 157.6 | 81 | 4 |  | 0x3B_0x41_0x47_0x4D |
| u4C | stg155 PTR night t4 |  | b197p | FAULT |  |  |  | 3 | @5894 FAULT: evt 0040 pc 3f800000 pr 3f800000 tea 3f800000 [pc ? / pr ?] | 0x4C_0x59_0x58_0x57 |
| u4C | stg155 PTR night t4 | BOSS/NIGHT.ADX | b199p | PASS | 604 | 294.4 | 65 | 3 |  | 0x4C |
| u4D | stg156 PTR night t5 | TWN/ENT.ADX | b199p | PASS | 1075 | 146.8 | 71 | 0 |  | 0x3B_0x41_0x47_0x4D |
| u53 | stg166 SEA night t5 | TWN/ENT.ADX | b197p | PASS | 866 | 147.1 | 66 | 7 |  | 0x53_0x55_0x54 |
| u53 | stg166 SEA night t5 | TWN/ENT.ADX | b199p | PASS | 905 | 149.2 | 110 | 7 |  | 0x53_0x55_0x54_0x0A_0x35 |
| u55 | stg172 EGB night t1 |  | b197p | FAULT |  |  |  | 0 | @10305 FAULT: evt 0040 pc 4002aa94 pr 8c073a1a tea 00000014 [pc func_000D57A0+0x18 / pr free_block+0x1B2] | 0x53_0x55_0x54 |
| u55 | stg172 EGB night t1 | STG_E/EGB.ADX | b199p | INCOMPLETE | 931 | 95.9 | 16 | 5 |  | 0x53_0x55_0x54_0x0A_0x35 |
| m14 | mode 14 |  | b197p | HANG | 1805 | 16.7 | 5353 | 0 | @9415 HANG beat 16060 main 4006fc36 400730a0 / aica-ad p9  s3 cond_wait    8c11e898 8c11e898 / adxf    p11 s3 sem_wait_t | mode_14 |

## Result, release `52676467f` (28 December, emulator only)
(`26a47a108`, the release of the evening, passed the same 27 again.)
27 of 27 stages green on c29bgame (52676467f, pk29d; 28 Dec, short form of about 20 s of play, 0x4E long with pause and restart; plain core), ms on the timing model for 0x4E, Lancer and Raybird only; ms of the other rows are from c29game (acbe5ac33)
