# Story path after the tutorial (workstream STORY, ws-story)

Scope: from the end of the first stage (stg011, the Chip tutorial) onward, played with scripted pad input as a player
would: tutorial clear, Apotos town (capital) cursor and NPC talk, world map, next stages, medals / Gaia gate,
day -> night, first night stage and boss, pause menu (continue / restart / quit), game over and retry, options, VMU
save -> power off -> load -> continue. New game -> opening -> Chip talk -> tutorial start: ws-cut (docs/INPUT_TEST.md,
COMPATIBILITY.md cutscene rows).

Pads: `tests/input/game/story_*.pad` (+ `common/new_game_to_stage1.pad`). Run:
`python3 tools/input/run_script.py tests/input/game/<pad> <GDI> --out build-story/run_X --wall 7200 --png-every 1200`.
All numbers are Flycast emulated time on PROF builds (frame skip off; since fix-fskip PROF builds run Auto unless the pad pokes `&dc_fskip_mode 0`); ms/update = delta t / delta u of the `BENCH u= t=`
serial lines inside the stage window.

Classes: PASS, FAULT (symbolized), softlock, black screen, wrong behaviour (versus the original).

Blind play: long play segments use `press_until ... soft` (tools/input: a timeout is logged, the script goes on), so a
pad survives stage sections, results and saves. Legs start from VMU saves (`--system` = a copy of a run's card,
common/boot_load_data1.pad) so they run in parallel on the Deck. Deck runs use a private harness copy
(build-story/input/, FLYCAST_INPUT_FE=<tree>/build-story/input/flycast-headless-input) so the tree's shared
build-input frontend is never rebuilt under other agents' runs.

Story structure seen so far: stg011 (Windmill Isle, stage id 6) is played as consecutive sections; each clear plays
the result (S_RESULT voice, JINGLE/CLEAR.ADX), autosaves (MAutoSave 19) and loads the next section of the same stage.

State (2026-12-21 05:45): the hub (town / world map) is not reached yet. stg011 section 1 clears and autosaves
(b199p, b201p with the entry_amb fix); section 2 was read as a boost lesson for X. That is wrong: the PS2 text says
circle = Sonic Boost ("Once it's full, press the circle button to do a Sonic Boost!"), square = slide, cross = homing attack; the action
table 0x7542D0 has the ground boost (bit 0x8) on circle too, and in act 1 B takes 15.5 of 60 energy, X none (c21cgame). So on the
Dreamcast B boosts and X slides, and the prompts are right. With X pressed again and again (story_to_hub_e.pad) Sonic then reaches the town part of the stage
but gets stuck at fences (E: field 19800). Next: story_to_hub_e/g from build-story/vmu_s1a (section-1 card) on the
Deck once it is open, several in parallel, and keep the best; once a card is saved in the hub, story_hub_explore.pad
(town / world map pointer sweep). Pause menu items are not drawn on b201p and item 1 acts as Continue (ws-vram).

## Results

| step | pad | build | result | notes |
|---|---|---|---|---|
| new game -> movie (waited out, no cutskip) -> Chip talk (A) -> stg011 start -> first Chip prompt (V_014) | story_tutorial_clear.pad | b197p (laptop) | PASS to the first prompt; run stopped (laptop at 2.5 fields/s) | rendering OK at stage start (field_018000.png); ms/update: movie 16.9, Chip talk 44.7, stg011 start 96.6-116.0 (b197p) |
| title -> Options: language change/cancel, sound apply, vibration apply -> MAutoSave -> title | options.pad | b197p (laptop) | PASS | DC prompts correct (D-pad Select, A Accept, B Back); row labels blurred to unreadable (UI texture compression; HANDOFF b170 note), opt_list.png |
| new game -> movie skipped (Start, cutskip) -> Chip talk (A) -> stg011 -> first Chip prompt | story_pause.pad | b199p (laptop) | PASS | movie skip 148 fields; Chip talk 41.8, stg011 99.0-111.1 ms/update |
| stg011 pause (Start) | story_pause.pad | b199p (laptop) | WRONG: only the blur and the top/bottom frame are drawn, no items, title or prompts; no HUD in the stage either | pause_open.png, pause_cursor0.png; pvr_mem out-of-memory lines at stage load (field 6800); pause 89.3 ms/update |
| pause -> Continue (A on item 0) | story_pause.pad | b199p (laptop) | PASS | frame closes, play resumes (pause_continued.png) |
| pause -> Down -> A (Restart, item 1) | story_pause.pad | b199p (laptop) | SOFTLOCK: pause screen stays, no reload in 3600 fields while the game keeps updating (82.7 ms/update, ms_state 8) | ConfirmSelection case 1 plays the so_pause_index02 'select' motion; with the item scenes not present it likely never ends. field_012000.png |
| stg011 first tutorial section played blind (input B: X held, A every 2 s, stick wiggle) -> goal | story_tutorial_clear_b.pad | b199p (Deck) | PASS: result voice S_RESULT/V_019 + JINGLE/CLEAR.ADX at field 9746 (1750 fields after the first prompt), autosave mode 19 -> `VMU: close -> 0` (23/16 blocks), back to mode 4 on stg011 (next section: BGM again, Chip prompt V_017) | stage play 96.5-98.7 ms/update; result screen 136-181 ms/update (BENCH u=5040..5160) |
| pause -> Down, Down -> A (meant: Quit, item 2) | story_pause_quit.pad | b199p (laptop) | the cursor wrapped: the pause closed and play resumed (quit_after_1200.png), i.e. the menu behaves as 2 items (PauseMenu_UpdateCursorInput wraps at 2 when func_00217A50(project, "so_pause_index03") is true); no stage exit with A probes for 2400 fields | Down once -> A (item 1) is the stuck case of the row above. cp_so_pause.sncp (AFS 739) holds so_pause_index01..03 |
| VMU: save after stg011 section 1 (autosave) -> power off -> boot -> AUTO_LOAD finds system data -> Start Game -> SELECT FILE -> DATA:1 -> continue | story_continue.pad (card = vmu_s1a, copy of the Deck run's card after its autosave) | b199p (laptop) | PASS: `VMU: getdir icon.sys -> 1`, DATA:1 loads into stg011 (stage id 6) at the next section's start (cont_loaded_b.png, different start point), stage BGM keys on, no M0_06 | title/file select 17.5-18.5 ms/update; stg011 idle 64.3 ms/update |
| stg011 section 2 from the section-1 save, input B (boost, A taps, stick cycling 1200 fields) | story_to_hub.pad | b199p (Deck) | no clear in 22,000 fields (~4,100 updates, a winding path: field_026400.png); run lost in the Deck WSL restart 01:06 | section 2 still unclear what it teaches; drift (B) / quick step (LT/RT) variant D added |
| New game -> stg011 section-1 clear (laptop, external HDD) | story_newgame_to_hub.pad | b201p | FAULT: halted after JINGLE/CLEAR (ms_state 11): "computed call to SH-4 return address 8c0fc854" = func_003D7AE0 (NNModel dtor wrapper, array destructor, flag -1); runs/story_nghub201 | class fix 62af559d (tex-b57 f33e3376): tools/entry_amb.py lists every STT_FUNC entry, not only game_funcs (123 exposed entries, layout-dependent) |
| same, with the entry_amb fix (b201p ELF table patched, 1ST_READ repacked) | story_newgame_to_hub.pad | b201p+amb (laptop) | PASS: JINGLE/CLEAR t=205867 ms -> MAutoSave (19) VMU write -> section 2 loads (mode 4, field 13826); no computed-call halt | runs/story_nghubA; stg011 section 1: 98.1-126.3 ms/update (b201p, laptop emulator under load) |
| stg011 section 2 (b201p+amb, new-game run, blind input B) | story_newgame_to_hub.pad | b201p+amb (laptop) | no clear before the run was stopped (field 19000); Chip lesson V_017 "If you press the X button..." (field_016800.png, DC X icon) | BENCH: section 1 play 109.3 ms/update (540 updates), section 2 175-237 ms/update (u 6480-6660); 33 ms goal far off in stg011 |
| stg011 section 2 from the section-1 save, input E (X released and re-pressed every 300 fields) | story_to_hub_e.pad | b201p+amb (laptop) | PROGRESS: boost starts (aura, HUD ring counter + gauge, field_013200.png), Sonic reaches the town part of the stage (white houses, bridges); then stuck facing a fence from field 19800 to 22800 (hube_seg047.png, field_022800.png), stopped | input B held X from before the lesson: no press edge, no boost. Section 2: 155.8 ms/update over 1680 updates (91-321 per 60-update window). Variant F: 8-direction stick cycle |
| stg011 section 2 from the save, input F (8-direction stick, 300 fields each incl. full side and back) | story_to_hub_f.pad | b201p+amb (laptop) | worse than E: still in the canyon at field 15600 (E was in the town part by 13200), stopped | side/back segments lead Sonic off the path; variant G = E + 120-field side bursts |
| (all b201p runs) PNGs | - | b201p | note: a hex overlay (rows 0-C, "R AAAAAAAA BBBBBBBB") in some frames is dc_crumb (src/platform/dc_crumb.c, dev builds, redrawn every 1 s tick), compiled out with NOSTATS=1 (make dist): not a game bug | - |
| stg011 section 2 pause -> Down -> A, then Left/Up/Right/Down + A probes (from the save) | story_pause_back.pad | b201p+amb (laptop) | WRONG: START freezes the game but nothing of the pause menu is drawn (no blur, frame or items; pback_open.png = pback_item1.png = last game frame); Down is ignored: 300 fields after A, pback_item1_a.png and the control's pctl_item1_a.png (story_pause_ctl.pad, A only) are pixel-identical, so A acted as Continue on item 0 (V_017 timing only follows the later UP probe); no restart, no stage exit | b199p drew blur + frame and Down worked (Down -> A hung). Static gate: the action waits for so_pause_index0N motion 'decide' with scene+0xB0 (stopped flag) set, stepped by 3A82E0 in the CsdDisp task, not by drawing; HUD half-rate cut ruled out (0 skipped). Candidates: cursor lock D_00873474 nonzero (no SLUS / overlay store), or the Down edge missing; pads now trace 0x00873474 |
| pause -> Down -> A with the press timed: Down 60 fields at START+600 (story_pause_back.pad now) / Down 20 at START+1800 (story_pause_late.pad) | story_pause_back.pad, story_pause_late.pad | b201p+amb (laptop) | PASS: item 1 = Restart runs (stage-start camera without Sonic 300 fields after A, reload at 127-243 ms/update); the 20-field Down at START+600 was ignored because the menu's open motion had not reached 'idle' (gate opens between START+620 and START+660, ~10.5 s); cursor lock D_00873474 stays 0 | game time is frame-locked (func_000D8FB0: D_008709B0 = 60 / fps setting, fixed per update; CSD time = dt * 1/60 s): at ~61 ms per paused update UI motions run 3.7x slow, gameplay at 175-237 ms/update 10-14x; the pause menu still draws nothing (ws-vram) |
| stg011 section 2 from the section-1 save (story_pause_back.pad) | story_pause_back.pad | tex-b57 3ea9e544 (main's laptop GDI int-b196/b) | FAULT at field 5422 before the pause: pc 8c055c10 dc_vu1n_sd_ncf (dc_vu1_native2.c:530), pr 8c055c8a, evt 0x040 tea 0: the weak dc_sd_iv_hook pointer is read through address 0 (TLB miss under the MMU); chain nc_batch <- dc_vu1n_ta_iv <- dc_vu1n_xgkick <- sd_run_fp <- dc_nnmesh_run | reported to main; pause-draw check pending a build without it |
| pause -> Continue x4 / Restart / Quit, each button pressed once, every step waits for the menu's state | story_pause.pad (rewritten) | hw-c17 478dced87 (laptop) | FAULT: in about half of the openings the menu takes no button at all (the presses reach the game's pad word). The HUD half rate (dc_gamecut.c) skipped every 2nd CsdDisp update also under pause; that update runs the menu (3A8590 -> 3B3DF0 -> 3B0F00 -> 3B9EE0) and a press is visible for one update only. Fixed in dc_gamecut.c: no skip under pause or in an update with a new press (host test th-gamecut) | same disc with the half rate switched off by a poke: PASS, all of Continue x4, Restart (stage reloads), Quit (mode 9, title). The fix itself has not run on a disc yet. Restart and Quit ask Yes / No, No first: the old pads never answered it, so Restart could not pass. A new game's first stage has no Quit (save flag [0][0] is 0: the pad sets it) |

## Cutscene skip: not covered (moved from docs/handover/cut.md, 2026-12-20)
- No pad reaches: a talk scene with a choice menu (SetBalloonSelect must end the fast-forward), NPC talk in a town,
  in-stage movies (CScenarioMovie), gallery, credits, real hardware. Needs a save past the tutorial or a stage/town
  poke pad.
- TChipTalk prompts inside stages have no skip by design (Start = pause).
- `func_0031C470` is a syms.ld alias of `CPadInfo_SqDispatch0031C860`: never add it to GAME_WRAPS (recursion).

## State, release `52676467f` (28 December, emulator only)
| step | result |
|---|---|
| new game to first stage | PASS on c29bgame, and on c29fin with the real film skipped by Start: new game, film, Chip talk, first stage (stg011) |
| first section, autosave | PASS on c29bgame: stg011 section 1 to the goal, result voice and jingle, autosave written to the VMU (close 0), section 2 loads; section 2 itself was not cleared by the script |
| continue from VMU | PASS on c29bgame: power-on with that card, system data found, SELECT FILE, DATA:1 goes on at the start of section 2 |
| pause: Continue / Restart / Quit | PASS on c29bgame: Continue four times, Restart, Quit with their Yes / No windows, each button pressed once; Quit was made visible by setting the town flag of the save, and led to the title |
| town, world map and after | not reached on this build: with a new save the town start leads into the film and the Chip talk; the world map was only asked for by the debug request (mode 14), its picture stays black on c29bgame, c29game and c27s, the way through the story was not run |
