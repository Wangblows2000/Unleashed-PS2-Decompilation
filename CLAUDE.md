# Instructions for agents working on this repository

Project: matching decompilation of **Sonic Unleashed (PS2, SLUS-21846, `SLUS_218.46`)**. Not a port, not a
reimplementation. No Dreamcast work.

## Start of every session
1. Read `docs/HANDOFF.md` (authoritative state + ranked next tasks).
2. `git status`; verify the handoff against files and tools actually present (`tools/local/` is not in git —
   rebuild with `tools/scripts/setup_ghidra.sh` and `tools/scripts/fetch_mw_compilers.sh` if missing).
3. Game files go in `orig/` (git-ignored). If missing, ask the user to supply them (see README).
4. Start the top unfinished task in the handoff. Do not ask what to do next if the handoff says.

## Rules
- Never commit game binaries, ISOs, overlays, IRX modules, extracted assets or bulk decompiler dumps.
  Small curated per-function samples under `analysis/functions/` are allowed.
- Never modify files in `orig/`.
- Never invent names, addresses, compiler results or test outcomes. Unknown names stay address-based
  (`func_<ADDR>`). Ghidra labels (`FUN_…`) are tool labels, not names.
- Every important finding carries one of: CONFIRMED, STRONG HYPOTHESIS, TENTATIVE, UNKNOWN, with evidence.
- Keep these distinct: Ghidra decompilation ≠ reconstructed C ≠ matching. A function is MATCHED only after a
  reproducible byte comparison of compiled output against the original.
- Function statuses: UNDISCOVERED, DISCOVERED, ANALYSED, DECOMPILED, IMPLEMENTED, COMPILING, MATCHING,
  MATCHED, BLOCKED.
- Log significant experiments in `docs/EXPERIMENT_LOG.md`; update `docs/HANDOFF.md` after each milestone.
- Prefer building and validating real output over bookkeeping; do not let status files block work.
- Commit messages and docs: plain, factual English.
