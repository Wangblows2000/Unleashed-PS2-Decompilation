# Handover: ws-cut (cutscene skip + story-path pads), 2026-12-20

## State
- Skip code merged into tex-b57 (be0402d3 -> b92a13fe): src/platform/dc_cutskip.c + Makefile GAME_WRAPS
  (func_0040E680, CPadInfo_SqDispatch0031C860). Ledger: docs/COMPATIBILITY.md (2 "Cutscene skip on Start" rows).
- Pads in tests/input/game: opening_chip, opening_skip, tutorial, common/new_game_to_movie; added here (not yet in
  tex-b57): skip_conflicts.pad (Start held into the stage, pause, resume), tutorial_noskip.pad (image without the wraps).
- Verified, local build (ws-cut + a450dfa2, stale Dec 14 assets: pictures black/pink, ignore them): all three pads PASS.
- Verified, Deck b197p (fresh assets, no skip wraps): opening_chip PASS and tutorial_noskip PASS, 0 FAULT, 8-9 pvr_mem
  lines, Chip scene and tutorial stage render (int-b196/ports/dreamcast/build-cut/deck_cutchip, deck_cuttut).

## Open: Deck runs on b199p (tree int-b198, DECK_TREE=.../worktrees/int-b198)
A background shell of the ended session was to start these once `b199p: rc 0`; it may have died with the session.
Check `tools/deck/deck.sh status`; if the tags are absent, start them (push build-cut/pads first):
- c9skip  tests/input/game/opening_skip.pad
- c9tut   tests/input/game/tutorial.pad
- c9conf  build-cut/pads/skip_conflicts.pad
- c9chip  tests/input/game/opening_chip.pad
  `DECK_NOSYNC=1 tools/deck/deck.sh run TAG -- python3 tools/input/run_script.py PAD build/gdi/disc.gdi --out build-deck-run/TAG --wall 3600`
Fetch: `DECK_PNG=1 tools/deck/deck.sh fetch build-deck-run/TAG build-cut/deck`. The Deck link drops often: retry.

## What to check in those runs
- c9skip: `CUTSKIP: movie 1 (first viewing)`, `MOVIE END M0_06 (stopped)`, `CUTSKIP: talk on` only after the
  `skip: released` mark (field compare), mode 4 with no input; skip_talk_held.png shows the scene, not a skipped one.
- c9conf: c_held.png = stage running, no pause window; c_pause.png = pause menu; c_resume.png = stage again.
- c9tut / c9chip: PASS, FAULT 0, pvr_mem count near 9, real pictures.
- Record results in the talk row of docs/COMPATIBILITY.md (replace the "NOT visually verified" sentence).

## Not covered (no pad reaches them yet)
- A talk scene with a choice menu (SetBalloonSelect must end the fast-forward), NPC talk in a town, in-stage movies
  (CScenarioMovie), gallery, credits, real hardware. Needs a save past the tutorial or a stage/town poke pad.
- TChipTalk prompts inside stages have no skip by design (Start = pause).

## Notes
- func_0031C470 is a syms.ld alias of CPadInfo_SqDispatch0031C860: never add it to GAME_WRAPS (recursion).
- Tools: scratch Squirrel bytecode dumper was in the session scratchpad only (not kept); facts are in dc_cutskip.c.
- ws-cut worktree extras: orig + assets/extracted symlinks, assets/converted seeded from main (stale), build/.
