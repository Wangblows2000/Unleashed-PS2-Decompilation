# Sonic Unleashed (PS2) — matching decompilation

A work-in-progress **matching decompilation** of the PlayStation 2 version of *Sonic Unleashed*
(USA, `SLUS-21846`, executable `SLUS_218.46`). The goal is source code that the original compiler
turns back into the original machine code, byte for byte.

## Dreamcast port (this branch)

`ports/dreamcast/` holds a native Sega Dreamcast port for a stock 16 MiB console. Release `26a47a108` (28 December 2026) is tested in the
emulator only; state, open faults and speed are in `ports/dreamcast/HANDOFF.md`. The disc is built from your own copy of the game (`ports/dreamcast/easybuild/`).

## Progress

**100.00 % of in-scope functions matched** — 24,611 of 24,611 game functions (main executable + 11 code
overlays) have C/C++ source in `src/` that Metrowerks `mwccps2` compiles back to the original machine code.
By size that is 100.00 % of in-scope code bytes (6,051,810 of 6,051,690), because many matched functions are short.

| Measure | Value |
|---|---|
| Verified matches, all code | 25,100 (EXACT 3,943 · NORMALIZED 21,157) |
| In scope (game code + static initialisers) | 24,611 / 24,611 functions (100.00 %) |
| In-scope bytes | 100.00 % |
| By kind | compiler boilerplate 4,648 · gameplay 10,903 · unknown-owner leaf code 6,852 · library templates 1,517 · engine 1,180 |
| Excluded scope (tracked, not counted) | Sony SDK 803 · CRI 3,095 · Havok 2,857 functions |

A function counts as matched only when a recorded byte comparison passes: **EXACT** (identical bytes) or
**NORMALIZED** (identical apart from relocated address fields, with every referenced symbol's address
independently verified). Evidence for every match is in `analysis/matches/`; `python3 -m unittest discover -s tests`
recompiles and re-checks all of them. Full breakdown: `analysis/reports/progress.md`. Handoff: `docs/HANDOFF.md`.

This repository contains **no game data**. You need your own legally obtained copy of the game.

## Supplying game files
Copy these from your disc image into `orig/` (git-ignored; never committed):

```
orig/SLUS_218.46                 # main EE executable (8,008,040 bytes)
orig/SYSTEM.CNF
orig/PS2ROOT/BIN/*.BIN           # 11 Metrowerks MWo3 code overlays
orig/PS2ROOT/MODULES/*           # IOP modules (IRX) + IOPRP310.IMG
```
Then verify: `python3 tools/scripts/inspect_exe.py` (rewrites `config/executables.json`; compare the
SHA-256 values with the committed copy — `SLUS_218.46` must be
`7caf9b160e18e0f0b838f4a54ec82764239ea1e709f5a01d93a194c2dcc4bf3d`).

## Easy build (Linux)
`./build.sh <game.iso | extracted disc folder>` (or drag the ISO onto the script): copies the needed game files
into `orig/`, checks their SHA-256, downloads the toolchain if missing, compiles a test function against your disc
and writes the source to `./SonicUnleashedPS2-src`. Options: `--verify-all` (re-check every match, slow),
`--skip-verify`, `--out DIR`. Not yet tested.

## Layout
| Path | Contents |
|---|---|
| `docs/` | Handoff, status, toolchain, Ghidra setup, compiler forensics, research, experiments |
| `config/executables.json` | Executable/overlay/module manifest (hashes, segments, headers) |
| `tools/scripts/` | Matcher (`mwmatch.py`, `match_function.py`, `match_family.py`), inventory, classification, progress |
| `tools/ghidra/` | Headless Ghidra scripts (function export, decompile) |
| `src/` | Matched sources: hand-written (`gameplay/`, `overlays/`, `engine/`, `library/`, `sinit/`, `unsorted/`) and family templates (`templates/`) with generated instances (`families/`) |
| `analysis/matches/` | Match evidence (one JSON per function or family) |
| `tools/build/` | Build helpers |
| `analysis/functions/` | Function inventory + curated per-function Ghidra outputs |
| `orig/`, `tools/local/`, `ghidra_projects/` | Local only, git-ignored |

## Toolchain
Ghidra 12.2 + Emotion Engine Reloaded; Metrowerks CodeWarrior for PS2 (`mwccps2`) under wibo for matching.
See `docs/TOOLCHAIN.md` and `docs/GHIDRA_SETUP.md`.
