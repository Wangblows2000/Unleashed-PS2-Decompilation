# Project status

Updated 2026-11-25 (end of session 1).

## Progress
| Metric | Value |
|---|---|
| Functions discovered (main ELF, Ghidra auto) | 24,957 |
| Functions with saved Ghidra decompilation | 3 |
| Functions MATCHED | 1 (`0x006FF170`, 32 bytes) |
| Overlays analysed | 0 of 11 (headers parsed and verified only) |

## What existed before session 1
The GitHub repository was empty (no commits). The user's folder held only the ISO; the user later extracted
all disc files next to it.

## Working
- Executable identification + manifest (`config/executables.json`, `tools/scripts/inspect_exe.py`).
- Ghidra 12.2 + EER R5900 analysis, headless import/analysis/export/decompile scripts.
- Metrowerks compilers run under wibo; single-function byte compare (`tools/scripts/match_function.py`).
- Function inventory (`analysis/functions/inventory.tsv`).

## Missing
- Overlay loading in Ghidra (MWo3), splat config, relocation-aware compare (objdiff), full-ELF rebuild.
- Pinned compiler build and project flags.
- Symbol/structure recovery; source-file split (147 `.cpp` names are embedded as strings).

## Broken / caveats
- Ghidra built from source: SBOM step of `assembleDistribution` fails; worked around (GHIDRA_SETUP).
- `mwcps2-2.3-991202` does not run under wibo 1.0.1 (irrelevant: excluded by evidence).

## Key decisions
- Ghidra 12.2 + EER `4c787f8` (newest pair EER supports).
- Metrowerks toolchain path modelled on memory-of-alessa (wibo + mwccps2; mwccgap/splat/objdiff next).
- Game files only in git-ignored `orig/`; inventory and manifests (metadata) are committed.

## Immediate priorities
See `docs/HANDOFF.md` §17.
