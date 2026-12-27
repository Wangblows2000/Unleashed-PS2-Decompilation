# Scripted controller + regression harness (tools/input, tests/input)

Lets runs drive the original game past the title and menus with no human at the pad. The input goes through the
same path as a player's: flycast's Maple bus, then the KOS maple driver, then `src/platform/dc_rpc_pad.c` (native
padman), then the game's unchanged libpad `scePadRead`. No game code changes.

## Parts

| file | role |
|---|---|
| `tools/input/input_engine.c` | step engine, compiled into a private flycast frontend copy. It answers the libretro input queries, logs vibration, reads emulated RAM and writes PNGs |
| `tools/input/mkfrontend.py` | patches the stock `frontend.c` into `build-input/flycast-headless-state`. Adds `--input`, the rumble interface and runtime option changes. Attaches A1 VMU and A2 Puru Puru: ports 1-3 are set to NONE, so flycast's defaults apply |
| `tools/input/run_script.py` | compiles a script, runs one emulator and checks the result. Save states skip the boot (`--fast`, `state.c`, `fastpads.sh`). Exit status: 0 pass, 1 fail, 2 error |
| `tools/input/traps.py` | runs pads on the core `flycast-traps` and lists every place the console would trap and Flycast does not (docs/TESTING.md); core change: `tools/flycast/0009-console-traps.patch`; known-bad program: `tests/input/traps_self.c` |
| `tests/input/padtest.c` + `padtest.pad`, `padtest_full.pad` | DS2 semantics proof on a test ELF: stock pad, and full controller for Z/C/D (below) |
| `tests/input/game/*.pad` | original game flow scripts |

```
. ./env.sh && tools/memguard.sh 1200 make -C tests/input -j2          # padtest.elf + the frontend
python3 tools/input/run_script.py tests/input/padtest.pad build-input/padtest.elf
python3 tools/input/run_script.py tests/input/game/options.pad build/gdi/disc.gdi [--system DIR]   # stock 16 MiB only (--ram32 is an error)
```

How the runner works:
- It builds nothing of the game.
- It takes one emulator slot, using the same flock slots as `tools/run_flycast.sh` (FLYCAST_SLOTS).
- It runs under `tools/memguard.sh` (FLYCAST_MEM, default 1400 MiB) and `timeout`.
- Emulator options:
  - framebuffer emulation always on;
  - HLE BIOS;
  - 640x480;
  - stick and trigger deadzones 0%.
- Output goes to `build-input/run_<script>/`: `serial.txt`, `input.log` (step and field trace, vibration),
  `input.steps` (compiled script), `harness.txt`, PNGs, `result.txt`.
- `--system DIR` keeps the VMU image (`vmu_save_A1.bin`) between runs. The default is a fresh, empty VMU.

## Script format

One command per line. `#` starts a comment. Times are in fields (1/59.94 s). Each line becomes an `L file:line`
mark, so a timeout names the script line.

| command | meaning |
|---|---|
| `wait N` | let N fields pass |
| `press NAMES [HOLD [GAP]]` | hold for HOLD fields, release, wait GAP (defaults 6 / 8). Menus read PRESS edges and need at least 3 fields down and 3 up |
| `hold NAMES` / `release [NAMES]` | keep pressed / release. Bare `release` also centres the stick and zeroes the triggers |
| `stick X Y` / `trigger L\|R V` | left stick in Dreamcast units -128..127 / analogue trigger 0..255 |
| `press_until NAMES mode M\|serial T\|mem A OP V [every N] [timeout T]` | tap until the condition holds (menu driving) |
| `wait_serial TEXT\|"TEXT"\|/RE/ [T]` | serial line after the previous match |
| `wait_mode NAME\|ID[\|...] [T]` | game mode word 0x0087099C. Names: attract title option savemain adventure world actionsonic autoload autosave optionsave movie scenario ... |
| `wait_mem ADDR[,OFF..] OP V [T]` | 32-bit RAM word; `A,o1,o2` follows pointers. OP is one of `== != >= <= & !& in`. Takes a PS2 address (data window 0x600000.., malloc heap 0xA00000..; EE uncached views 0x2xxxxxxx / 0x3xxxxxxx read as cached) or a DC address. The heap map comes from the `psmem: heap` + `psmem: mapped` serial lines (heap page 0 = the window's first MiB, pages 1.. follow the window backing; logged as `psmem heap:` in input.log) |
| `wait_rumble PORT LO HI [T]` | vibration strength (65535 * level / 7) |
| `png NAME`, `option KEY=VALUE`, `mark TEXT`, `include FILE`, `set hold\|gap\|timeout N`, `end` | capture, flycast option at runtime (e.g. `reicast_device_port1_slot1=None` pulls the VMU), label, include, defaults, stop |
| `expect TEXT\|/RE/`, `expect_absent ...` | checked after the run against the whole serial log |

Button names:
- Dreamcast names: `A B X Y START UP DOWN LEFT RIGHT LT RT` (LT/RT = trigger 255).
- PS2 aliases following the `dc_rpc_pad.c` map: `CROSS=A CIRCLE=B SQUARE=X TRIANGLE=Y L1=LT R1=RT`.
- `C Z D` (aliases `SELECT L2 R2`) exist only on other devices: `set device full` (flycast "Full Controller")
  puts one in port A for the run. Other values: `stock` (default), `arcade`, `twin`. See "Select/L2/R2" below.

How a PS2 address is read:
1. It is translated through the port's own serial lines: `psmem: mapped ... (phys ...)` and the boot UTLB dump
   (`UTLB n va .. pa ..`, printed by `dc_stackguard.c`).
2. The result is read from flycast's system RAM.
3. If a pointer is not mapped, the step waits, and a timeout reports "unmapped".

## Pad-path proof (test ELF): PASS

`tests/input/padtest.c` drives `dc_rpc_pad.c` the way the game's libpad does: padman RPC commands, a 2-frame
buffer read by the newer counter, and the scePadSetActDirect buffer. It prints every change of the frame.
`padtest.pad` waits for the exact expected bytes. Result (emulator): 248/248 steps, 296 fields, 29 s wall, PASS.

**Devices**
- A0 controller, A1 VMU, A2 Puru Puru are attached.
- padman version 0x0403, 2 ports, 1 slot.
- Port 0 is stable after 5 vblanks.
- Mode requests complete after 1 busy report.

**Phase 1: analog + pressure (id 0x79)**
- Released: btn ffff, all 12 pressure bytes 0, sticks 80,80.
- Each of Cross / Circle / Square / Triangle / Start / D-pad sets exactly its DS2 bit. Its pressure byte reads ff
  (Start has none). A 3-button chord works.
- Left stick, axis by axis: 127 → ff, -128 → 00. 64/-64 → c0/40.
- The right stick stays 80,80.
- Triggers:

  | trigger value | L1/R1 bit | pressure |
  |---|---|---|
  | 63 | off | 0 |
  | 64 | on | 01 |
  | 128 | on | 56 |
  | 255 | on | ff |
  | R 200 | on (R1) | b5 |
  | R 200, then 63 | still on (released below 48) | 01 |
  | R 47 | off | 0 |

- Z/C/D never appear: the stock pad masks them, which is checked.

**Phase 2: analog, no pressure (id 0x73)**
- Cross arrives through `press_until` (1 press needed); pressure reads `-` (none in this mode).
- Left stick 127,0 → l=ff,80.

**Phase 3: digital (id 0x41)**
- Buttons only.

**Phase 4: vibration (scePadSetActDirect after align {0,1})**

| pattern | flycast strength |
|---|---|
| small = 1 | 65535 (level 7) |
| large = 128 | 37448 (4/7) |
| large = 32 | 9362 (1/7) |
| large = 255 | 65535 |
| 0 | 0 |

**Phase 5: port 2 without a controller**
- Reads state 0.

Emulator findings:
- flycast's stick has a circular gate: a full diagonal reads about 0.7 per axis (da,25).
- Phase changes use Start with both triggers pulled, because the stock controller has no Select.

## Game flow (decomp facts the scripts rely on)

**Mode ids** (current id at 0x0087099C, previous at 0x00870998; mode object at *0x00872CAC):

| id | mode |
|---|---|
| 1 | debugselect |
| 4 | actionsonic |
| 6 | adventure |
| 8 | option |
| 9 | title |
| 10 | load |
| 11 | save |
| 12 | attract |
| 13 | movie |
| 14 | world |
| 15 | scenario |
| 17 | savemain |
| 18 | autoload |
| 19 | autosave |
| 20 | optionsave |
| 23 | gallery |
| 31 | screenmode |

The mode word starts at 4 (the PSDATA value). The scripts check that value to prove address translation works.

**Boot sequence**
1. MAttract pass 1: the caution strap. It runs on timers. Holding Cross+Triangle here opens the screen-mode menu
   (mode 31), so scripts never use that chord.
2. AUTO_LOAD (18).
3. MAttract pass 2: SEGA logo, Sonic Team logo, then the opening movie. Start skips the movie.
4. MTitle (9).

**MTitle**
- The state word is at +0x40 (from func_00216440); 3 = menu loop. func_00216330 copies the next state (+0x44) into it.
- The object is on the PS2 heap (b18: `*0x00872CAC` = 0x00B0E580): `wait_mem 0x00872CAC,0x40 == 3` reads it through the
  harness heap map.
- +0x80 counts game updates in state 3 (not while D_00873330 is set); the idle timeout is +0x80 > 34.5 x +0x84 (60.0).
  The intro runs on game updates: logo by 300, Sonic/Werehog slide in at 540, menu drawn from 600
  (b18 run, captures every 60 updates). Scripts wait for `wait_mem 0x00872CAC,0x80 >= 660` (field waits depend on
  the frame rate: ~39 updates/s on b18 = 15-16 s, 10 s on PS2). `tests/input/title_state.pad` checks it
  (b19 `build-aica/run_mv19d`: state 3 at field 5456, +0x80 >= 660 at 6614, one START -> mode 15 at 6837).
- Two items: Start Game (index_01) → MScenario → MSaveMain 17, or MAdventure 6 when there is no save (flag 0x14);
  Options (index_02) → MOption 8.
- Up/Down move the cursor. Cross/Start confirm. There is no cancel.
- After 34.5 s idle it goes back to attract.

**Options**
- Rows: 0 language (6 values), 2 sound (3), 3 vibration (2). The cursor skips row 1.
- Cross opens a row. Up/Down change the value. Cross applies. Circle cancels or leaves the list.
- Leaving with a change goes through MAutoSave 20, which writes BASLUS-21846SYS.

**File select**
- Cross confirms, Circle cancels.
- Left/Right answer Yes/No windows. Up/Down move between slots, with no wrap.

**Pad reading**
- The game reads the pad once per frame. Menus use PRESS edges.
- In analog mode the left stick beyond ±0x40 also sets D-pad bits, so scripts keep the stick centred in menus.
- The soft-reset chord is not decoded: scripts avoid unusual chords.

## Game scripts (tests/input/game) (updated 2026-12-13: `make play` (default tests/stage/dragon_road_a1.pad) / `make input-regress` (options -> vmu_save_load on one card); pad wait steps are capped at 2 emulated minutes)

The per-build gate is `tools/gates.sh N`: CLAUDE.md build/run section and
docs/TESTING.md. The scripts below are on-demand tests for input / menu / save changes.

Historical first run: the 93fa61db snapshot stopped at HEAP EXHAUSTED TEMP. Partial run of `common/boot_to_title.pad` on
`build-snap/gdi/disc.gdi` (2026-12-08, RAM32 then; emulator, 50 s wall, `build-input/run_boot_snap/`):
- `psmem: mapped` at field 267; the mode word reads its PSDATA value 4 (translation OK).
- MAttract (12) at field 660; AUTO_LOAD (18) at field 723, with a VMU GetInfo that returns -1 (new card).
- HEAP EXHAUSTED during AUTO_LOAD at field ~840. Step 19/32 is the autoload press_until.
- The screen is still blank (clear colour) at both captures. Every game script has
`expect_absent "HEAP EXHAUSTED"`, so it fails there with a clear reason. Run them as soon as boot reaches the title.

| script | covers |
|---|---|
| `common/boot_to_title.pad` | boot → attract → autoload: Cross through any "no data" prompt → Start through the logos/movie → title state 3 |
| `title_menu.pad` | cursor Down/Up/Down, confirm Options → MOption. Manual only (covered by b19_reload + options) |
| `options.pad` | the language row (change, cancel), sound row (change, apply), vibration row (change, apply). Exit → MAutoSave → VMU close -> 0 (commit) → title |
| `new_game.pad` | Start Game on a fresh VMU → savemain\|adventure → cutscenes skipped → first playable mode → first VMU save. Parked until gameplay runs at speed (cannot reach playable within the 2-minute step cap) |
| `vmu_save_load.pad` | after options/new_game with the same `--system DIR`: autoload finds the save (`VMU: getdir icon.sys -> 1`), Start Game → savemain (game data) or scenario SELECT FILE (SYS only) |
| `opening_chip.pad` / `opening_skip.pad` / `tutorial.pad` (+ `common/new_game_to_movie.pad`) | story path after Start Game: opening movie M0_06 -> Chip dialogue (MAdventure) -> first stage; played through with A, skipped with Start (src/platform/dc_cutskip.c), and on into the first tutorial prompts |
| `gameplay_smoke.pad` | in the first stage: stick run, Cross jump, Square boost, L1/R1 quick step, Start pause/resume (PNGs + rumble log; unverified) |

Assumptions to confirm on the first full run:
- MTitle +0x40 really is the state word: confirmed (b18, state 3 at title + 97 fields).
- The time the title intro takes before the menu accepts the cursor: menu drawn at +0x80 = 600 game updates; the scripts
  wait for 660 instead of `wait 240`.
- The prompt and default choice on a fresh VMU during AUTO_LOAD.
- The cutscene skip key: Start (original CheckSkipMovie; first viewing and talk scenes added by dc_cutskip.c).

Each run leaves PNGs at every stage for checking the button prompts (Dreamcast icons; root CLAUDE.md).

## Select/L2/R2 audit (stock pad has no Select, L2, R2, L3, R3)

**How the game reads the pad.**
- CAnalysisPad (0x00503AA0, checked against the disassembly) keeps the DS2 word byte-swapped, with no remapping:

  | bit | button | bit | button |
  |---|---|---|---|
  | 0x0001 | L2 | 0x0100 | Select |
  | 0x0002 | R2 | 0x0200 | L3 |
  | 0x0004 | L1 | 0x0400 | R3 |
  | 0x0008 | R1 | 0x0800 | Start |
  | 0x0010 | Triangle | 0x1000 | Up |
  | 0x0020 | Circle | 0x2000 | Right |
  | 0x0040 | Cross | 0x4000 | Down |
  | 0x0080 | Square | 0x8000 | Left |

- CPadControl (4 x 0x300 at 0x00874C40) feeds four CPadAttach layers. Each layer is a table of
  {logical bit, type, raw masks}.
- Game code reads one of the layers (`func_000E19A0` = layer 0, `func_000E18A0(pad, i, layer)`). It reaches the raw
  word only through `func_000E1830` (CPadControl vtable slots 5/6 = this+0xC) or through layer -1.

**Layer tables** (dumped from SLUS_218.46):

| layer (ctor, table, n) | raw sources used |
|---|---|
| 0 (0x000E2BC0, 0x007540B0, 19): general / menus | Cross Circle Start **Select→0x8** D-pad Triangle Square L1 R1, **L3→0x20000000**; soft reset 0x80000000 = Square+Triangle held 60 frames (0x000E2C90) |
| 1 (0x000E2DF0, 0x007542D0, 22): gameplay actions | Cross Circle Square Triangle L1 R1 |
| 2 (0x004DD6D0, 0x00767810, 3) | Cross Circle, L1+R1 |
| 3 (0x004E19E0, 0x00767990, 11): Werehog | Square Circle Triangle Cross R1 L1 D-pad; 0x10 = L1+R1 together (0x004E1A90) |

**L2, R2 and R3 appear in no table.**

**Who reads what.**

Raw readers: all 13 `func_000E1830` call sites in the main executable, the layer -1 call, and all 11 boss/enemy
overlays. Only one overlay calls it (DRAGOON), and it discards the result.

| reader | buttons | class |
|---|---|---|
| 0x000D6920 heap viewer, **controller 2** | R1, Up/Down, R3 | debug |
| 0x000F2490 MDebugSelect | Up/Down, Circle | debug |
| 0x000E5CB0 TESTACTION | Up | debug |
| 0x001EF530 CSonicTestCamera (vtable 0x00851A50) | Start, **Select**, Square, Triangle | debug |
| 0x0025AB00 / 0x0025BE10 / 0x0025BFF0 ModeSonicMotionViewer | Cross, Up/Down, Start, **Select**, L1 | debug |
| 0x000E7110 | Up/Down/Circle/Cross | menu-type |
| 0x006FE6xx | Up/Down/Circle/Cross | menu-type |
| 0x0024E890 PlayerEvil | Cross, Circle, Square, Triangle, L1, R1 | gameplay |
| 0x00346470 CConverse | Circle | gameplay |
| 0x003DF230 | L1, R1 | gameplay |
| 0x004746D0 (layer -1) | stick floats only | gameplay |

None of these tests L2 or R2.

Layer readers:
- 104 functions call layer 0 or a computed layer. In the load-then-test sequences after each call, none tests layer-0
  bit 0x8 (Select) or 0x20000000 (L3).
- Squirrel scripts (3,469 compiled .nut) name pad constants only in 7 adventure scripts: OK, CANCEL, HOLD, START,
  UP/DOWN/LEFT/RIGHT, PRESS/ON/REPEAT. `SELECT` appears only in world.nut `DebugMode()` / `DebugPad()`.
- libpad `scePadRead` is called only by CAnalysisPad, and no code loads the raw pad words by absolute address.

**Verdict:**
- L2 / R2: unused.
- Select: debug-only.
- L3: mapped to logical bit 0x20000000; no reader found.
- R3: debug-only (heap viewer on controller 2).

Nothing gameplay- or menu-required is lost on a stock pad.

The scan is static. Readers that cache the state pointer and test it far from the call would be missed. The first
full gameplay runs will show any that exist.

**Decision:**
- Keep the existing map: Z→Select, C→L2, D→R2 on controllers that have those buttons.
- Synthesize nothing on the stock pad: no chord, no trigger-depth L2/R2.
- So Start, L1 and R1 keep their exact timing, and no pressure byte changes. The game never reads the extra bits.

**Prompts:** the buttons tool (`assets/tools/buttons/prompts.csv`, 331 prompts) contains no Select, L2, R2, L3 or R3
prompt. docs/BUTTONS.md found none in the text either. Nothing to change.

**Test:** `tests/input/padtest_full.pad` (`set device full`): PASS, 95/95 steps, 115 fields, 9 s wall.
- Z → btn fffe with no pressure byte.
- C → feff with L2 pressure ff.
- D → fdff with R2 pressure ff.
- C+D with both triggers → f0ff, pressure L1 ff, R1 56, L2 ff, R2 ff.
- Select+Start+Cross → bff6.
- Face buttons and D-pad behave as on the stock pad.
- In analog-no-pressure mode (0x73) and digital mode (0x41), Select+L2+R2 → fcfe.
- L3/R3 never appear.
- The stock-pad test still passes and still checks that Z/C/D never appear there.

## Open items

- Right-stick use was not audited. CAnalysisPad turns it into floats at raw-state +0xAC..+0xC0, and the stock pad
  has no right stick.
- Heap pointers only resolve while the boot UTLB dump (a DIAG in `dc_stackguard.c`) stays in the build. Data-window
  addresses resolve through the psmem line alone.

## Needs physical hardware

- Real controller condition data: centre and gate shape of the stick (the emulator's gate is circular), trigger
  travel against the 0x40 threshold, and that C/Z/D are absent.
- Puru Puru level response for the large-motor levels 1/4/7, and the auto-stop timing.
- VMU attach/detach timing while a script-equivalent input sequence runs, using a hardware pad or a Maple sniffer.
