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

Any stage: `tests/stage/stage_pad.py ID [--load-only] [-o OUT.pad]` generates the same flow for stage id 0x00-0x59.
The stage number, area, night and type come from the id. The formula matches all 90 entries of the SLUS table at
`0x007A94E0`. "Loaded" means the stage BGM request: day `ADX\STG_S/<AREA>.AIX`, night `ADX\STG_E/<AREA>.ADX`.
`--load-only` (load and heap probes) does three things: ends 300 fields after the BGM request or the halt line,
writes `dump loaded` (the whole RAM to OUT/loaded.ram), and traces the heap stack and TEMP/AREA1 descriptor words.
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

### Overlay GDI (b19 + overlays + FILEIO fix, build-abi/ovl, copy in build-stage/gdi_abi_ovl) — 2026-12-08: shared halt

Load probes use `stage_pad.py ID --load-only` and are written to `build-stage/run_ovl_0x12` and `build-stage/run_ovl_0x3C`.
The Dragon Road column is the ABI run `build-abi/ovl/run_dr1`.

| | 0x18 stg041 CHN day (Dragon Road 1) | 0x12 stg031 EUC day (trial) | 0x3C stg131 EUC night (trial) |
|---|---|---|---|
| overlay | ENM_DAY resident (field 5574) | ENM_DAY (5574) | ENM_NIGH (5592) |
| heap config | 1 (TEMP 0xB1F780) | 1 | 2 (TEMP 0xC16F80) |
| AFS reads | 4659 sonic_ncp 1431424 B; 3050 space.bin 2761376 B | 4659; 2989 space.bin 2875264 B | 4658 evil_ncp 1443136 B; 3361 space.bin 2888800 B |
| ms_load reached | 5 (field 6080) | 5 (6104) | 5 (6108) |
| HEAP_ALLOC BAD (TEMP) | 0x125A300 (6105) | 0x125A680 (6129) | 0x11AA040 (6131) |
| TEMP_SMALL desc word 5 at failure | 0x0125A560 | 0x0125A8E0 | 0x011AA2A0 |

Allocations before the failure are the same in all three: the ncp and space.bin buffers (`func_000D4810`) and
`func_00222D40`, `func_000D1D70` and `func_005041B0`. The failing call comes from `func_000DD5A0+0x1E` (operator
new) in each, and the TRACE ring is identical.

**Root cause: code, not stage data.** In every run the "size" is a TEMP_SMALL heap pointer: descriptor word 5 minus
0x260. The ABI agent found the mechanism statically:
- The particle library allocates through the trampoline `0x108500` (`jr` to operator new `0xDD5A0`).
- Its decomp body takes no argument, so gamelink narrowed its argument mask to 0.
- Translated callers therefore never set r4. The first caller is `func_00100530` (NEP model chunk load), whose r4 is
  left over from a string helper.
- Fix: `tools/audit/patches/argmask_forwarder.patch` and `force_bin_fwd.patch`.

The space.bin data rules out a data cause:
- raw and DC entries (rebuilt from leaf_cache) have the same .nep chunk lists, with identical model and particle data sums;
- no u32 in either form is near the requested size;
- the aica-se-v1 .dat headers are unchanged.

### Forwarder-fix GDI (build-abi/fwd: overlay GDI + gamelink ind_forwarder force_bin, copy in build-stage/gdi_abi_fwd) — 2026-12-08

The fix holds on both trial stages: neither request reaches 18 MB any more, and both get past `ms_load` 5. Each then
stops at a different, new blocker.

- **0x12 stg031 (day)** (`build-stage/run_fwd_0x12`)
  - Progress: MActionSonic runs states 1 -> 2 -> 3 -> 5 -> 4 -> 6 -> 7 (state 7 at field 6792). Its allocations
    include AREA1 and AREA2 0xC8000 each and TEMP stage buffers up to 0x1C2000.
  - Halt at 6918: `GAME: PS2 instruction 'mtc0' in func_00661F40 needs platform replacement`.
  - `func_00661F40` is the SDK InitTLB: it prints `# TLB spad=0 kernel=1:%d ...`, then `mtc0 $zero, Wired` and the TLB
    writes. Its only static caller is `0x661F1C` in `func_00661F00`, which runs it when the memory size is 32 MB.
    `func_00661F00` has no static jal or pointer reference, so something reaches it indirectly.
- **0x3C stg131 (night)** (`build-stage/run_fwd_0x3C`)
  - Progress: state 2 reaches `ms_load` 3 (field 6348).
  - Halt at 6375: `HEAP_ALLOC BAD TEMP 0x8585916C`, caller `func_000D6BE0+0xC` (array new), which is not the 0xDD5A0
    path. The value is not a heap pointer (TEMP_SMALL word 5 is 0x0119A520).
