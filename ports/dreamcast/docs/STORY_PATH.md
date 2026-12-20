# Story path after the tutorial (workstream STORY, ws-story)

Scope: from the end of the first stage (stg011, the Chip tutorial) onward, played with scripted pad input as a player
would: tutorial clear, Apotos town (capital) cursor and NPC talk, world map, next stages, medals / Gaia gate,
day -> night, first night stage and boss, pause menu (continue / restart / quit), game over and retry, options, VMU
save -> power off -> load -> continue. New game -> opening -> Chip talk -> tutorial start: ws-cut (docs/INPUT_TEST.md,
COMPATIBILITY.md cutscene rows).

Pads: `tests/input/game/story_*.pad` (+ `common/new_game_to_stage1.pad`). Run:
`python3 tools/input/run_script.py tests/input/game/<pad> <GDI> --out build-story/run_X --wall 7200 --png-every 1200`.
All numbers are Flycast emulated time on PROF builds (frame skip off); ms/update = delta t / delta u of the `BENCH u= t=`
serial lines inside the stage window.

Classes: PASS, FAULT (symbolized), softlock, black screen, wrong behaviour (versus the original).

## Results

| step | pad | build | result | notes |
|---|---|---|---|---|
| new game -> movie (waited out, no cutskip) -> Chip talk (A) -> stg011 start -> first Chip prompt (V_014) | story_tutorial_clear.pad | b197p (laptop) | PASS to the first prompt; run stopped (laptop at 2.5 fields/s) | rendering OK at stage start (field_018000.png); ms/update: movie 16.9, Chip talk 44.7, stg011 start 96.6-116.0 (b197p) |
