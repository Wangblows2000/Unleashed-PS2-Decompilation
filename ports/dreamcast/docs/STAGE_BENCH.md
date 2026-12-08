# Stage benchmark: Dragon Road Act 1 (owner: STAGE-BENCH)

The standing gameplay benchmark. Run it on every exported build, after the existing tests. It measures the PVR path
and the translated game code together.

## Run it

```
FLYCAST_PRIO=1 python3 tools/input/run_script.py tests/stage/dragon_road_a1.pad <GDI> --ram32 \
  --out build-stage/run_<build> --wall 4200 --png-every 600 --opt reicast_device_port1_slot1=None
python3 tests/stage/bench.py build-stage/run_<build>          # --json for machine-readable output
```

The script boots without a VMU, answers the AUTO_LOAD no-card dialog, and goes through the attract to the title. At the
title menu it sets up the stage (see below) and waits for `MActionSonic` (mode 4). It then waits for the stage BGM
request (`CHN.AIX`), lets the start countdown play for 5 s, holds the left stick fully forward for 1800 fields (30 s),
and ends. PNGs: `title_menu`, `load_00/05s/10s`, `loaded`, `countdown_1..5`, `run_10s/20s/30s`, `end`, plus every
600 fields. Fault lines (`FAULT:`, `GAME: MISSING`, not-linked computed call, `GAME: PS2 instruction`, heap
exhausted, exit halt) fail the run.

`bench.py` reports:
- load time: `bench:poke` mark to `bench:loaded` (fields, emulated s, wall s);
- run window (`bench:run_start` to `bench:run_end`): emulator speed, changed pictures per second, game updates per
  second and ms per update (counter `0x00874524`, +1 per mode update), GS-PVR frames and prims/verts per frame (deltas
  of the cumulative `GS-PVR: frames/prims/verts` line), the last frame's GIF/TA/PVR times, VRAM and TA-pool numbers,
  HW kicks and DMA bytes, and any VU1/TA stat lines.

Harness additions (tools/input, additive): `poke ADDR[,OFF..] VALUE`, `trace ADDR[,OFF..] NAME` (OUT/memtrace.csv,
change-only), and OUT/serial_fields.txt (the field each serial line arrived in). bench.py needs them.

## Stage identification

- `CGameSetting` singleton at `0x0087F7B0`. `func_0010D210(gs, id)` (SetStage) writes `+0x00` id,
  `+0x04` area and `+0x08` stage number from the table at `0x007A94E0` (`{no, area}` x 90, ids 0x00-0x59),
  `+0x14` night (`no / 100 != 0`, except id 0x58), and `+0x18` type (`no % 10` through the jump table at `0x007A97B0`:
  1 -> 0, 2 -> 1, 3 -> 2, 4 -> 3, 5 -> 4, 6 -> 5).
- Stage number NN maps to the AFS file `stgNNN.one`. Day stages are 11-76 (ids 0x06-0x2F), night stages 111-176
  (ids 0x30-0x59), and test stages 1-6 (ids 0x00-0x05).
- Area 3 is Chun-nan: the textures in AFS 3051 (the stg041 stage_model.one) are `chn_na_*`. For comparison, area 0 is
  `myk_*`, 1 `snw_*`, 2 `eu_*`, 4 `pet_*`, 5 `sea_*` and 6 `egb_*`, which matches the STG_S AIX order.
- **Dragon Road Act 1 = id 0x18 = stage 41 (stg041), type 0, day.** stg042 is Act 2. Base-language assets are AFS 3050
  (space.bin), 3051 (stage_model.one), 3052 (stg041.one), 3053-3060 (stage_model_00..07) and 3061-3065 (havok_A..E).
  The start UI for type 0 day stages is `cp_so_start` + `cp_so_cd` (the countdown).

## Boot path and why

The candidates were checked in the order the task gave:
- (a) Retail code path: there is none for this stage. `MDebugSelect` (mode 1, table `0x007546C0`) is a mode menu, not
  a stage select. Its 'Sonic Action' entry requests mode 0x2D, which the factory does not have (ids < 0x21). The
  TGS trial menu (mode 22, `func_00422B10` / `func_00423490`) starts only stage 0x12 or 0x3C.
- (b) Crafted save plus world-map navigation: this needs a progress save that reaches Chun-nan and a world-map / town /
  gate route. No such save exists yet, and that route is not running on the port yet.
- (c) **Chosen: a test-only poke at a well-defined point.** The pokes run at the title menu (MTitle state 3, 1500
  fields after title entry). In one field they write exactly what the original menu code writes:
  `SetStage(0x18)`; `func_0010D4E0(gs, 0)` (Sonic, `+0x24`); `func_0010D4A0(gs, 0)` (section, `+0x0C`/`+0x10`), as the
  trial menu does; next mode 4 at `0x0087452C` (`func_000D0320(inst, 0x1F, 4)`); and the mode-change request
  `gs+0xC4 = 1`, as `func_0010D8D0` StartMission does. The original main loop `func_000D08A0` then takes over: request
  -> `func_000D1470(4)` -> factory `func_000D8640` tears down MTitle and builds MActionSonic.
- Behavioural impact: none on game code. The values are the ones the original setters store. The differences are
  that the stage is entered from the title rather than from the world map, the save profile is the default no-card
  one, and the mission entry (`+0x88`, `+0xC8`) stays in its reset state (`-1`), as on the trial-menu path.

## Results

### b19 (build-snap/unleashed_b19.elf, copy in build-stage/gdi_b19) — 2026-12-08: BLOCKED, no stage load

Run: `build-stage/run_b19_3` (RAM32, flycast ~0.1x realtime on a loaded T430; stopped at field 8768).

- Title entered field 3947 (mode 9). Poke field 5447 (stage 0x18 = 24 in CGameSetting+0 at 5448).
- Mode word 4 (MActionSonic) at field 5533, 86 fields after the request. `DC heapcfg 1` printed. No fault lines.
- MActionSonic stayed in state 0 (+0x1C = 0, sub +0x20 = 0) from field 5554 to 8768 (3200+ fields).
  Mode updates kept running (+0x24: 5320 at 8768). The screen stayed black.
  No new ADXF/AFS opens. `CHN.AIX` never started. No countdown, so no run window.
- GS-PVR during the hang: about 208 prims/frame cumulative average. Every flip was empty (`empty flips 5339`).
  PVR render was 3.6 ms/frame. VIF1 DMA was about 441 MB over about 4000 fields on a black screen (PVR/DMA note).

**First blocker.** State 0 (`func_000E8C10`) returns every frame until this call returns 1:
`func_0053B870(D_008709D8[0] = "cdrom0:\PS2ROOT\BIN\ENM_DAY.BIN", 0x8CEA00)`.
This is the enemy code overlay; night stages use ENM_NIGH.BIN and bosses load to 0x983B00. It never succeeds on b19, for two reasons:

1. The b19 disc (`assets/converted/disc`: ADX, COLD.BIN, ICONS, ONEPS2.AFS, PS2_MOV, PSDATA.BIN) has no `BIN/` directory.
2. Overlay support is not linked. `src/platform/dc_overlay.c` is not in b19. `func_0053B870` is the mips2c copy.
   The fix path is the ABI agent's `tools/audit/patches/ovl_*.patch`. It adds the BIN files to the disc and routes `func_0053B870` to `dc_overlay_load`.

**Secondary.** No `FIO:` line was printed in this run, or in any of the 226 earlier serial logs. So `sceOpen` (0x65D770) fails before the IOP RPC (path copy to 0x8A7714, init flag 0x77C00C) or is never reached.
After the overlay lands, trace `0x008A7714` and `0x0077C00C` if state 0 still hangs.

**Rerun after the overlay patch lands.** Use the same pad unchanged. bench.py then reports load time and the 30 s run window.
