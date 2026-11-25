# Reference research

Reviewed 2026-11-25 from shallow clones (HEAD of each default branch). Sources were read as documentation;
none of their code was executed in this project. Confidence labels follow `docs/HANDOFF.md` §Confidence.

The single most important fact shaping these decisions: **Sonic Unleashed PS2 was linked by the Metrowerks
toolchain** (`.comment` = `MW MIPS C Compiler (2.4.1.01)`, overlays in the Metrowerks `MWo3` format — see
`docs/COMPILER_FORENSICS.md`). Most PS2 decomps use SCE ee-gcc, so their compiler setups do not transfer.

## Summary table

| Project | Compiler | Most useful for us | Decision |
|---|---|---|---|
| dreamingmoths/memory-of-alessa (Silent Hill 2/3 PS2) | **Metrowerks** `mwccps2` 2.4 / 3.0.3, `mwldps2` 2.4 | MW build pipeline: wibo + mwccgap + MW linker, MWo3 overlays, splat config | **Adopt pattern** (closest analogue) |
| parappadev/parappa2 | ee-gcc 2.96 | splat+ninja `configure.py`, decomp guide, progress script | Adapt layout ideas only |
| ethteck/kh1 | ee-gcc 2.96 | `configure.py`, `romdiff.py`, `sym2pcsx2.py`, `masps2.py` | Adapt `sym2pcsx2` idea for runtime work |
| z3xox/Tenkaichi3Decomp | ee-gcc 2.96 | agent rules, `apply_names.py`, `names_from_strings.py`, `fdiff.py` | Adapt string-based naming idea; ignore port parts |
| chaoticgd/ccc | n/a (symbol tools) | `stdump`/`uncc` for STABS/.mdebug symbols | Not needed now: our ELF has **no** symbols/.mdebug. Keep for prototypes/other builds |
| shdecompilations/silent-hill-decomp (PS1) | GCC 2.7.2/2.8.1 | asm-differ, permuter, objdiff integration, func rater | Adapt tooling choices; PS1-specific parts avoided |
| kira-502/decomp-kit | ee-gcc + MW 2.3.3 | Notes: MW 2.3.x label is `2.3.1.01`; `-O4,p` lessons; mwccgap traps; elf2mwo | Use as MW knowledge source |
| Ketbome/decomp-skills | ee-gcc (GH3) | Agent method: byte-verify each function, commit per verified unit, state in files | **Adopt method**, not code |
| LinuxJessi/decomp-compat-kit | ee-gcc lane only | MW version lineage, MWo header layout, prologue-census heuristics | Use docs as hypotheses; our own tools re-derive results |

## Per-project notes

### memory-of-alessa (Silent Hill 2 / 3) — closest analogue
- Builds with `mwccps2.exe` under **wibo** (lightweight Win32 PE loader) via **mwccgap** (Python wrapper that
  lets MW compile files containing `INCLUDE_ASM`). SH3 compiles with `mwcps2-3.0.3-020716`, links with
  `mwldps2` from `mwcps2-2.4-001213`; SH2 uses 2.4-001213 at `-O2,p` (plus 2.3.3 for two files).
- Flags seen: `-O2,p` / `-O3,p`, `-sym=on,elf`, `-sdatathreshold 0`, `-str readonly`.
- Links back to a matching ELF **and 40 MWo3 overlays** — direct precedent for our 11 `MWo3` overlays.
- Compilers come from `decompme/compilers` GitHub releases (not reachable from the first sandbox; see TOOLCHAIN).
- **Adopt**: wibo + mwccgap + MW linker approach, splat for asm splitting, objdiff for comparison.
- **Avoid**: copying their exact flags — must be derived from our own experiments.

### parappa2
- Classic splat → ninja pipeline, `diff_settings.py` for asm-differ, `progress/` scripts, good beginner guide
  (`docs/decompilation.md`: delay slots, register reuse, m2c + Ghidra as complementary).
- **Adapt**: guide structure for our own `MATCHING_WORKFLOW.md`. **Avoid**: ee-gcc config.

### kh1
- `configure.py` + ninja, `romdiff.py`, `find_splits.py`, `sym2pcsx2.py` (push symbols into PCSX2 debugger).
- **Adapt later**: a symbol export to PCSX2 for runtime confirmation.

### Tenkaichi3Decomp
- Large ee-gcc PS2 decomp turned port. Useful: `names_from_strings.py` (names from assert/log strings),
  `apply_names.py`, `docs/agent_rules.md`, status/roadmap discipline.
- **Adapt**: our ELF embeds 147 `.cpp` filenames and many C++ class strings — naming-from-strings will help.
- **Avoid**: anything port-related (out of scope).

### ccc
- STABS/.mdebug parser feeding EER. Our retail ELF is stripped (`.symtab` size 0, no `.mdebug`), so ccc has no
  input now. Re-evaluate if a prototype/demo build with symbols is found.

### silent-hill-decomp
- Mature tooling around asm-differ, decomp-permuter, objdiff, m2c, func rater. **Adopt** tool choices, not configs.

### decomp-kit / decomp-skills / decomp-compat-kit (agent-oriented kits)
- decomp-skills' method matches this project's rules: verify every function by byte comparison, commit each
  verified unit, keep state in files, one owner per file. **Adopt method.**
- decomp-compat-kit docs give a Metrowerks lineage table (`2.4.1.01` is a constant label for CodeWarrior PS2
  2.4–3.0.x builds) and the MWo header layout. Their `fingerprint_elf.py` was **not run** (third-party code);
  we re-implemented the parts we need in `tools/scripts/inspect_exe.py` and checked them against our files.
- Its claim that MW PS2 prologues save with `sq`/16 does **not** match our dominant `sd`/16 shape — an open
  question recorded in `COMPILER_FORENSICS.md`.

## Tool decisions (detail in TOOLCHAIN.md)
- Ghidra 12.2 + Emotion Engine Reloaded (required; stock Ghidra has no R5900 language).
- rabbitizer/spimdisasm (R5900-aware) for scripted disassembly and later splat.
- Deferred until the compiler is pinned: splat config, mwccgap, wibo, objdiff, asm-differ, decomp-permuter, m2c.
