# Matching workflow

Three separate things — never conflate them:
1. **Ghidra decompilation**: C-like output from Ghidra (`analysis/functions/func_<ADDR>.c`). A reading aid.
2. **Reconstructed C**: human-written source under `src/` meant to reproduce a function.
3. **Matching**: the reconstructed C, compiled with the project compiler/flags, gives the original bytes, shown
   by a reproducible comparison.

## Current pipeline (v1: relocation-aware single-function compare)
1. Pick a function from `analysis/functions/inventory.tsv`.
2. Decompile it in Ghidra (`DecompileFunctions.java`) and read the `.s` listing.
3. Write C/C++ in `src/unsorted/func_<ADDR>.c` (address-based names; one or more functions per file).
   Reference other functions/data by address-based names (`func_XXXXXXXX`, `D_XXXXXXXX`) so relocations can be
   verified, or add evidence-backed names to `config/symbols.txt`.
4. Compare: `python3 tools/scripts/match_function.py SRC ADDR SIZE [--compiler B] [--flags=F] [--record]`.
   Defaults come from `config/compiler.json` (current hypothesis: `mwcps2-3.0.3-020716`, `-O4,p`).
5. If it counts as a match, rerun with `--record` (writes `analysis/matches/<ADDR>.json`), set the
   inventory status to MATCHED and the `notes` to `EXACT` or `NORMALIZED`.
6. `python3 -m unittest discover -s tests` must stay green; every recorded match is re-verified there.

### How the comparison works (`tools/scripts/mwmatch.py`)
- Original bytes: read from `orig/SLUS_218.46` through the PT_LOAD program headers at `ADDR..ADDR+SIZE`.
  Boundaries come from the caller (Ghidra inventory); the tool does not discover them.
- Compiled bytes: the object's FUNC symbol (`func_<ADDR>` by default, or `--symbol`) — its section bytes from
  `st_value` to `st_value+st_size`, plus `.rel` entries inside that range. C++ names are mangled by MW; pass
  `--symbol` or use `extern "C"`.
- Categories: **EXACT** (bytes identical — always checked first and independently), **NORMALIZED**,
  **MISMATCH**, **UNSUPPORTED**, **INSUFFICIENT**. Only EXACT, or NORMALIZED with every symbol address verified,
  counts as a match.
- Normalisation rules R1–R6 (full text in the module docstring): only the relocated field of a word with a
  supported relocation (`R_MIPS_26`, `HI16`/`LO16`, `GPREL16`, `R_MIPS_32`) may differ; every other bit must be
  identical; each reference resolves to an original address; one symbol must resolve to one address; known
  addresses (name convention / symbol map) must agree. GP = `0x00877F70`.
- Never masked: branch offsets (PC-relative, no relocation), register fields, opcodes, immediates without a
  relocation, function size.
- Diagnostics: per-word table with disassembly of both sides, the relocation type and the verdict (`-v` shows
  relocated words too).
- Evidence JSON stores hashes (executable, original function bytes, source, compiler exe, object, compiled
  function), flags, relocations, resolved symbols and per-word verdicts. Original bytes themselves are not
  committed (they are game code); they are reproducible from `orig/` and pinned by hash.

### MW relocation facts (experiment X4)
`mwccps2` 3.0.3 emits ELF `REL` (no `RELA`): `R_MIPS_26` for `jal`, `R_MIPS_HI16`/`R_MIPS_LO16` for absolute
addresses (pairs can interleave between symbols; several LO16 may share one HI16), `R_MIPS_GPREL16` for small
data (objects of known size ≤ `-sdatathreshold`, default 8), `R_MIPS_32` in the `.mwcats` metadata section.
With `-sdatathreshold 0` all data uses HI16/LO16.

## Status rules
UNDISCOVERED → DISCOVERED (Ghidra found it) → ANALYSED (boundaries reviewed) → DECOMPILED (Ghidra output
saved) → IMPLEMENTED (C written) → COMPILING → MATCHING (partial) → MATCHED (byte-identical, reproducible).
BLOCKED with a note when stuck on tooling or missing information.

## Planned pipeline (v2: full build)
- splat (spimdisasm/rabbitizer, R5900) to split `SLUS_218.46` and the 11 MWo3 overlays into asm + data.
- mwccgap + wibo + `mwccps2` 3.0.x to compile C files that still `INCLUDE_ASM` unmatched functions.
- `mwldps2` link back to a full ELF and MWo3 overlays; whole-file SHA-256 check against `config/executables.json`.
- objdiff (relocation-aware, per-function report) for progress; decomp-permuter for near-misses.
- Model on dreamingmoths/memory-of-alessa (same toolchain, also has MWo3 overlays).

## Known compiler facts (see COMPILER_FORENSICS.md)
- Game code: MW `mwccps2` 3.0.x family (STRONG HYPOTHESIS), optimisation level ≥ 3 (one function CONFIRMED).
- Sony SDK libraries: ee-gcc 2.96 (SDK 3.1.0) — match with ee-gcc, not MW.
