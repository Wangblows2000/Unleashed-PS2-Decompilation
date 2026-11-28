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
- R7: compiler-local data (`@nn` jump tables, `.rodata` constants) is verified by content against original memory
  (jump-table entries must equal the original case addresses).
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

## MW code-generation idioms seen in matched game code (for writing sources)
- Switch: `sltiu` + local jump table `@nn` in `.rodata` (verified by R7); case blocks in source label order;
  `default:` merges into its case group; an empty `case: break;` merges with the exit unless it assigns.
- `if (!x) return 0;` and `if (x) {...} return 0;` produce inverted block layouts — pick by the branch.
- Struct return: `T q = f();` elides the copy, `T q; q = f();` keeps it; passing `f()` to `const T&` avoids it.
- `long` is 8 bytes (ld/sd, dsll32/dsra32 sign extension); pointers and int are 4.
- `c + a*b` → `mtc1 $zero` + `adda.s` + `madd.s`; `a - b*c` → `adda.s` + `msub.s`; `x*y + z*w` uses `mula`.
- u32→f32: bltz/srl/or/cvt.s.w/add.s; f32→u32 compares with 0x4F000000.
- Loops are rotated (jump to the test first) with branch-likely increments.
- Empty tag objects passed by value (boost tag dispatch) still reserve stack (frame size evidence).
- Reassigning a parameter (vs a new local) changes register allocation (`func_002C3EF0`).
- Varargs: `va_start` must expand to `__builtin_next_arg`/`__builtin_args_info(2)` arithmetic (see 0x0027F610).
- Function-local statics: guard `@GUARD@fn@var` 4 bytes before `@LOCAL@fn@var`.
- Virtual calls go through `$t9` (`lw/lw/jalr $t9`) only with real C++ classes; slot = (offset − 8) / 4.
- Float compares: `a<b` → c.lt+bc1f; `a>b` → c.le+bc1t; `a>=b` → c.lt+bc1t (operand order matters).
- Float literals: `$gp`-relative `.lit4` constants (R_MIPS_LITERAL), reloaded at each use; `extern` globals are not.
- Constant-trip-count loops are not rotated; variable-bound loops jump to the test first.
- A `u8` parameter adds `andi 0xFF`; `f32 v[3]` copies with ld+lwc1, named x/y/z with three lwc1/swc1.
- Local array initialisers: 3 words via FPU registers, 5 words via a lw/sw loop (source data in `.data`, R7).

## Family matching (`tools/scripts/match_family.py`)
For many functions that share code except relocated addresses (C++ template instances, destructors):
1. Write one template in `src/templates/` with placeholders `@SELF@` (own address) and `@A0@..@A9@`
   (addresses used inside address-based names) plus a `// SYMBOL:` line naming the compiled symbol.
2. Members: the masked-duplicate group of the seed (`analysis/reports/duplicates.tsv`) or `--members FILE`
   (e.g. generated by `scan_dtors.py`). Singletons work (size from the inventory).
3. The tool compiles a probe with 8-character dummy tokens, resolves every member's placeholder addresses from
   its relocated fields, instantiates real sources, compiles (`--separate`: one TU per instance via
   `-DFAMILY_INSTANCE=k`) and verifies each instance with `mwmatch.compare` and symbol verification.
4. `--record` writes `src/families/<name>.cpp` (generated, committed) and `analysis/matches/family_<name>.json`.
   `tests/` recompiles every committed family source and re-verifies every member.
5. `--scan` (X19) replaces the member list with every unmatched inventory function of the probe's size whose
   non-relocated, non-placeholder bits equal the probe (any module). `@N0@..@N19@` are integer placeholders
   (16-bit immediates such as field offsets or `sizeof`); probe values are multiples of 16.
6. `// SYMBOL: *` selects the only function of the object (compiler-named functions such as `__sinit_<file>`;
   needs `--separate`). Symbols containing two placeholders (`CO_<ctor>_<dtor>`) are attributed through the
   naming convention.

Naming conventions that verify (mwmatch `expected_address`): `func_/D_/sym_/jtbl_/lbl_XXXXXXXX`;
`C_<vtable>` (`__vt__10C_X`); `CD_<dtor>` (`__dt__11CD_XFv`); `CC_<ctor>` (`__ct__11CC_XF…`, any arguments);
`CO_<ctor>_<dtor>` (both); runtime names in `config/symbols.txt`. Default flags
`-O4,s -inline level=8 -Cpp_exceptions off`; Havok static initialisers need `mwcps2-3.0b52-030722` (X20).
Templates encode an interpretation (e.g. "virtual destructor of a class chain"); each is backed by an
experiment in EXPERIMENT_LOG (X7, X10, X12). Families count as matches like any other function, and progress
reports them separately (hand vs family).

## Status rules
UNDISCOVERED → DISCOVERED (Ghidra found it) → ANALYSED (boundaries reviewed) → DECOMPILED (Ghidra output
saved) → IMPLEMENTED (C written) → COMPILING → MATCHING (partial) → MATCHED (evidence file with EXACT or
NORMALIZED + verified symbols; set automatically by `build_inventory.py`). BLOCKED with a note when stuck.
LIBRARY_CODE: DISCOVERED functions classified SDK/CRI/HAVOK (set by `classify.py`). EXCLUDED: reserved.

## Planned pipeline (v2: full build)
- splat (spimdisasm/rabbitizer, R5900) to split `SLUS_218.46` and the 11 MWo3 overlays into asm + data.
- mwccgap + wibo + `mwccps2` 3.0.x to compile C files that still `INCLUDE_ASM` unmatched functions.
- `mwldps2` link back to a full ELF and MWo3 overlays; whole-file SHA-256 check against `config/executables.json`.
- objdiff (relocation-aware, per-function report) for progress; decomp-permuter for near-misses.
- Model on dreamingmoths/memory-of-alessa (same toolchain, also has MWo3 overlays).

## Known compiler facts (see COMPILER_FORENSICS.md)
- Game code: `mwcps2-3.0.1b210-060308` (≡ b198/b205 so far) at `-O4,s`, compiled as C++ (STRONG HYPOTHESIS).
- Sony SDK and CRI libraries: ee-gcc — match with ee-gcc, not MW (not attempted yet).
