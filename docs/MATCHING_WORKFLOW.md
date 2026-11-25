# Matching workflow

Three separate things — never conflate them:
1. **Ghidra decompilation**: C-like output from Ghidra (`analysis/functions/func_<ADDR>.c`). A reading aid.
2. **Reconstructed C**: human-written source under `src/` meant to reproduce a function.
3. **Matching**: the reconstructed C, compiled with the project compiler/flags, gives the original bytes, shown
   by a reproducible comparison.

## Current pipeline (v0, relocation-free functions only)
1. Pick a function from `analysis/functions/inventory.tsv` (status DISCOVERED/DECOMPILED).
2. Decompile it in Ghidra (`DecompileFunctions.java`) and read the `.s` listing.
3. Write C in `src/unsorted/func_<ADDR>.c` (one function per file for now; names stay address-based).
4. Compare: `python3 tools/scripts/match_function.py SRC ADDR SIZE --compiler mwcps2-3.0.3-020716 --flags=-O4,p`
   (`--sweep` tries every installed build × `-O2,p -O3,p -O4,p -O4,s`).
5. On `MATCH`: set inventory status MATCHED, confidence CONFIRMED, note compiler/flags; log in EXPERIMENT_LOG.

`match_function.py` compares the first `.text` section of the object to the original bytes. It does **not**
resolve relocations, so any function containing `jal`, `%hi/%lo` address pairs or `$gp`-relative accesses
will show differences in those fields even when correct. Do not mark such functions MATCHED with v0.

## Status rules
UNDISCOVERED → DISCOVERED (Ghidra found it) → ANALYSED (boundaries reviewed) → DECOMPILED (Ghidra output
saved) → IMPLEMENTED (C written) → COMPILING → MATCHING (partial) → MATCHED (byte-identical, reproducible).
BLOCKED with a note when stuck on tooling or missing information.

## Planned pipeline (v1)
- splat (spimdisasm/rabbitizer, R5900) to split `SLUS_218.46` and the 11 MWo3 overlays into asm + data.
- mwccgap + wibo + `mwccps2` 3.0.x to compile C files that still `INCLUDE_ASM` unmatched functions.
- `mwldps2` link back to a full ELF and MWo3 overlays; whole-file SHA-256 check against `config/executables.json`.
- objdiff (relocation-aware, per-function report) for progress; decomp-permuter for near-misses.
- Model on dreamingmoths/memory-of-alessa (same toolchain, also has MWo3 overlays).

## Known compiler facts (see COMPILER_FORENSICS.md)
- Game code: MW `mwccps2` 3.0.x family (STRONG HYPOTHESIS), optimisation level ≥ 3 (one function CONFIRMED).
- Sony SDK libraries: ee-gcc 2.96 (SDK 3.1.0) — match with ee-gcc, not MW.
