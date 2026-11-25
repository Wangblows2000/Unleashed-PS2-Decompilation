# Sonic Unleashed (PS2) — matching decompilation

A work-in-progress **matching decompilation** of the PlayStation 2 version of *Sonic Unleashed*
(USA, `SLUS-21846`, executable `SLUS_218.46`). The goal is source code that the original compiler
turns back into the original machine code, byte for byte.

**Status:** foundation stage. Executable identified, Ghidra + Emotion Engine analysis working, first
functions decompiled with Ghidra. **No function is matched yet.** See `docs/PROJECT_STATUS.md`.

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

## Layout
| Path | Contents |
|---|---|
| `docs/` | Handoff, status, toolchain, Ghidra setup, compiler forensics, research, experiments |
| `config/executables.json` | Executable/overlay/module manifest (hashes, segments, headers) |
| `tools/scripts/` | Manifest builder, toolchain setup scripts |
| `tools/ghidra/` | Headless Ghidra scripts (function export, decompile) |
| `tools/build/` | Build helpers |
| `analysis/functions/` | Function inventory + curated per-function Ghidra outputs |
| `orig/`, `tools/local/`, `ghidra_projects/` | Local only, git-ignored |

## Toolchain
Ghidra 12.2 + Emotion Engine Reloaded; Metrowerks CodeWarrior for PS2 (`mwccps2`) under wibo for matching.
See `docs/TOOLCHAIN.md` and `docs/GHIDRA_SETUP.md`.
