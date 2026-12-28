# Stage benchmark: Dragon Road Act 1

The standing gameplay benchmark and the Dragon Road run of every build's gate (`tools/gates.sh N`, docs/TESTING.md). It
measures the PVR path and the translated game code together.

## Run it

```
FLYCAST_PRIO=1 python3 tools/input/run_script.py tests/stage/dragon_road_a1.pad <GDI> \
  --out build-stage/run_<build> --wall 2400 --png-every 600     # stock 16 MiB only; or tools/gates.sh N
python3 tests/stage/bench.py build-stage/run_<build> [--base PREV.json]   # --json for machine-readable output
```

The script boots with the harness's blank VMU in A1, answers the AUTO_LOAD "create system data?" dialog (asserted:
`VMU: close -> 0`), asserts `MMU check ok` and the title BGM key-on (`AICA-ADXT: ADXT ... TITLE.ADX go`), and goes
through the attract to the title. At the title menu it sets up the stage (see below) and waits for `MActionSonic` (mode 4). It then waits for the stage BGM
request (`CHN.AIX`), lets the start countdown play for 5 s, holds the left stick fully forward for 1800 fields (30 s),
and ends. PNGs: `title_menu`, `load_00/05s/10s`, `loaded`, `countdown_1..5`, `run_10s/20s/30s`, `end`, plus every
600 fields. Fault lines (`FAULT:`, `GAME: MISSING`, not-linked computed call, `GAME: PS2 instruction`, heap
exhausted, exit halt, `AICA MISS stream`) fail the run.

`bench.py` reports:
- load time: `bench:poke` mark to `bench:loaded` (fields, emulated s, wall s);
- run window (`bench:run_start` to `bench:run_end`): emulator speed, changed pictures per second, game updates per
  second and ms per update (counter `0x00874524`, +1 per mode update), GS-PVR frames and prims/verts per frame (deltas
  of the cumulative `GS-PVR: frames/prims/verts` line), the last frame's GIF/TA/PVR times, VRAM and TA-pool numbers,
  HW kicks and DMA bytes, and any VU1/TA stat lines;
- a verdict (`BENCH VERDICT`, exit 1): run window missing, FROZEN (`picture_life` in bench.py), and with `--base PREV.json`
  (an earlier build's `--json` output; gates.sh picks the newest `build/run_*/dr_bench.json`) changed pictures < 50 %
  of PREV, picture fps / updates per s < 80 % of PREV (once PREV has >= 30 changed pictures), load > 125 % of PREV.
  Tolerances get tightened once the b49+ history shows the noise.

Any stage: `tests/stage/stage_pad.py ID [--load-only [--dump]] [--run-fields N] [-o OUT.pad]` generates the same flow
(same asserts) for stage id 0x00-0x59. `stage_pad.py 0x18 --run-fields 600` is the 10 s routine-change variant of DR.
The stage number, area, night and type come from the id. The formula matches all 90 entries of the SLUS table at
`0x007A94E0`. "Loaded" means the stage BGM request: day `ADX\STG_S/<AREA>.AIX`, night `ADX\STG_E/<AREA>.ADX`.
`--load-only` (load and heap probes; the gate runs 0x12) ends 300 fields after the BGM request or the halt line and
traces the heap stack and TEMP/AREA1 descriptor words. `--dump` adds `dump loaded` (the whole RAM to OUT/loaded.ram).
Generate pads on demand; none are kept in build-stage/.
`dragon_road_a1.pad` stays the hand-written benchmark pad. `bench.py RUN [--elf GAME.elf]` also prints a load report:
- MActionSonic state, sub-state and load sub-state changes;
- OVL lines;
- AFS opens (id, inflated size);
- HEAP_ALLOC >= 64 KiB (heap, size, caller symbol);
- HEAP_ALLOC BAD;
- the TRACE line.

Harness additions (tools/input, additive): `poke ADDR[,OFF..] VALUE`, `trace ADDR[,OFF..] NAME` (OUT/memtrace.csv,
change-only), `dump NAME` (main RAM -> OUT/NAME.ram, post-mortem), and OUT/serial_fields.txt (the field each serial line arrived in). bench.py needs them.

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
Per-build emulator numbers come from `tools/gates.sh N` (`build/run_bN/dr_bench.json`, `.txt`). Current numbers and the
console figures: HANDOFF.md, docs/PERF_STUDIES.md. Emulator milliseconds are not console time.

## 28 December release (`a83a79dfd`, diagnostic disc)
boot and the first three rows on the emulator (MYKd, SNWd, EUCd: 33 ms an update on average, worst 36, 43 and 38 ms, no graphics chip errors, store queue check 0 wrong of 1,041); the other rows did not run
This disc still has the crash repaired in `26a47a108` (HANDOFF.md): build a new one from there before the next console sweep.
Console times are not measured yet; the estimates stand in `../HANDOFF.md`.
