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
  pet, bea, egg), none. Unit `town:K` pokes it before the mode 6 request.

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
