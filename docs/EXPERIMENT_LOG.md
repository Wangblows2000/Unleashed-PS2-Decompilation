# Experiment log

## 2026-11-25 — X1: MW prologue probe across compiler builds
- Objective: find which Metrowerks PS2 builds emit the game's prologue/move shape.
- Hypothesis: game code comes from one MW family; 2.x and 3.x differ in callee-save/move idioms.
- Inputs: 4-call probe function (`docs/COMPILER_FORENSICS.md` X1), 22 `mwcps2-*` builds, wibo 1.0.1.
- Commands: `MWCIncludes=. wibo mwccps2.exe -O2,p|-O4,p -c probe.c -o o.o`; rabbitizer disassembly.
- Results: 2.3.3/2.4 → `sq $ra` + `paddub` moves; all 3.0.x → `sd $ra` + `sq $s*` + `daddu` moves.
  Game census: `sd $ra` 21,174 / `sq $s*` 34,007 / `daddu` moves 157,141 / `paddub` moves 5.
- Conclusion: game code is MW 3.0.x-family output. Confidence: STRONG HYPOTHESIS.
- Next: discriminate 3.0.x builds with real functions (scheduling at `-O4,p` differs from 3.0.1b74 on).

## 2026-11-25 — X2: first match, `func_006FF170`
- Objective: first end-to-end compile-and-compare.
- Hypothesis: a relocation-free leaf can be matched byte-for-byte by MW at some optimisation level.
- Inputs: `src/unsorted/func_006FF170.c`; original bytes `0x006FF170`+32 of `SLUS_218.46`.
- Tool versions: wibo 1.0.1; mwcps2 2.3.3-000906, 2.4-001213, and all 3.0.x listed in TOOLCHAIN.
- Commands: `python3 tools/scripts/match_function.py src/unsorted/func_006FF170.c 0x006FF170 32 --sweep`
  (equivalent loop run manually first).
- Results: MATCH 8/8 words for every build at `-O3,p`, `-O4,p`, `-O4,s`; `-O2`/`-O2,p` give 9 words
  (`sltu` before `jr`, `nop` delay slot).
- Conclusion: function MATCHED; project optimisation level ≥ 3 (STRONG HYPOTHESIS for the project, CONFIRMED
  for this function). Build not discriminated.
- Next: match framed functions with ≥ 4 saved registers and float code to pin the build.

## 2026-11-25 — X3: Ghidra auto-analysis of `SLUS_218.46`
- Objective: prove Ghidra + EER analyse the real executable.
- Inputs: `orig/SLUS_218.46`; Ghidra 12.2 (source build) + EER `4c787f8`; language `r5900:LE:32:default`.
- Command: see `GHIDRA_SETUP.md` (analyzeHeadless … -postScript ExportFunctions.java).
- Results: 369 s, 24,957 functions; warnings: `rom0` block conflict; one `VarnodeContext … vf7` error.
- Conclusion: analysis pipeline works. Confidence: CONFIRMED.
- Next: load MWo3 overlays; review function boundaries in VU0/inline-asm areas.

## 2026-11-25 — X4: Metrowerks relocation encoding
- Objective: learn how `mwccps2` 3.0.3 encodes calls, absolute addresses and small data in objects.
- Input: `/tmp/reloc/r.c` (extern call, extern int, extern array, global, static) at `-O4,p`,
  `-O4,p -sdatathreshold 0`, `-O4,p -sdatathreshold 8`; `readelf -r`.
- Results: REL only. `R_MIPS_26` (jal), `R_MIPS_HI16`/`LO16` (arrays of unknown size; everything at
  `-sdatathreshold 0`), `R_MIPS_GPREL16` (known-size objects ≤ threshold, default 8), `R_MIPS_32` in `.mwcats`.
  HI16/LO16 pairs interleave between symbols. Object fields hold the addend (0 for externs).
- Conclusion: CONFIRMED for 3.0.3; rules R1–R6 implemented in `tools/scripts/mwmatch.py`.

## 2026-11-25 — X5: relocation-aware matcher validation
- Objective: show the matcher separates true matches, wrong symbols and unverifiable symbols.
- Inputs: `func_002392E0` with `D_00850DA8` (correct), `D_00850DB0` (wrong), `some_vtable` (unnamed).
- Results: NORMALIZED (symbols verified) / MISMATCH ("wrong symbol address") / NORMALIZED (unverified).
  `func_006FF170` stays EXACT at `-O4,p`; `-O2,p` stays MISMATCH (size 36 vs 32).
- Tests: `python3 -m unittest discover -s tests` → 21 tests OK (16 rule tests, 5 regression tests).
- Conclusion: second verified match `0x002392E0` (NORMALIZED, symbols verified). Confidence: CONFIRMED.
