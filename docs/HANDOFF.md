# HANDOFF — authoritative session-to-session record

Last updated: 2026-11-25, end of session 3. Next session: say `Continue` and start at §17 task 1.

## Confidence labels
CONFIRMED (direct evidence / reproducible test) · STRONG HYPOTHESIS (several independent observations) ·
TENTATIVE (limited evidence) · UNKNOWN.

## 1. Objective and requirements
Matching C/C++ decompilation of **Sonic Unleashed, PS2, USA (`SLUS-21846`, `SLUS_218.46`)** and its 11 MWo3
overlays. Primary metric: independently verified matching functions. Rules: `CLAUDE.md`.

## 2. Repository state
Branch `main` (pushed). Key paths:
| Path | What |
|---|---|
| `tools/scripts/mwmatch.py` | comparison core: EXACT / NORMALIZED / MISMATCH / UNSUPPORTED / INSUFFICIENT, rules R1–R6 |
| `tools/scripts/match_function.py` | compile one source + compare one function (`--module`, `--record`, `--side`, `--sweep`) |
| `tools/scripts/match_family.py` | template-driven family matching (`--members`, `--separate`, `--record`) |
| `tools/scripts/scan_dtors.py` | strict parser for inline-chain destructors → templates + member lists |
| `tools/scripts/find_duplicates.py` | exact/masked duplicate groups across all modules |
| `tools/scripts/fingerprint.py`, `classify.py` | compiler fingerprint; ownership category per function |
| `tools/scripts/build_inventory.py`, `progress.py` | inventory (MATCHED only from evidence), progress report |
| `tools/scripts/show_asm.py`, `inspect_exe.py` | disassembly view; executable manifest |
| `tools/ghidra/*.java` | ExportFunctions, DecompileFunctions, LoadMWo3Overlays, ExportStringRefs |
| `src/unsorted/` | 4 hand-written matched functions |
| `src/templates/`, `src/families/` | family templates and their generated sources (12 families) |
| `analysis/matches/*.json` | evidence for every match (the only source of MATCHED) |
| `analysis/functions/inventory.tsv` | 31,476 functions (main + overlays) with status and category |
| `analysis/reports/` | progress.md, classification.md, duplicates.tsv, fingerprints.tsv, dtor_shapes.tsv |
| `config/compiler.json`, `config/symbols.txt` | default compiler/flags hypothesis; evidence-backed symbol addresses |
| `tests/test_mwmatch.py` | 16 rule tests + 7 regressions incl. every recorded match (≈30 s) |

## 3. Completed milestones
- Session 1: executable identified; Ghidra 12.2 + EER; 24,957 functions; first match `0x006FF170`.
- Session 2: relocation-aware matcher with tests; overlays in Ghidra (+6,433 functions); compiler narrowed to
  MW 3.0.1 b198–b210 at `-O4,s`; code classification; family matching; 3,360 verified matches.
- Session 3: 546-member family identified (boost::function factories) and matched; **21 gameplay functions**
  hand-matched (16 main, 5 overlays: switches, loops, floats, varargs, virtual calls); rule R7 (jump tables and
  constants verified by content); `-O4` (not `-O3`) and `-sdatathreshold` 8–19 established; progress by code
  kind with an explicit in-scope denominator; 46 gameplay functions; jump-table bodies repaired;
  R_MIPS_LITERAL support. **3,950 verified matches.**

## 4. Work in session 2 (commits `df98697` … HEAD)
1. Matcher v1: relocation normalisation (R_MIPS_26, HI16/LO16, GPREL16, R_MIPS_32), symbol verification by
   address-based names / placeholder-class conventions / `config/symbols.txt`; evidence JSON; tests.
2. `LoadMWo3Overlays.java`: overlays as Ghidra overlay blocks; inventory keyed by (module, address).
3. Compiler: destructor family + `func_002C3EF0` + differential probes ⇒ `mwcps2-3.0.1b210-060308 -O4,s`.
4. Families: 12 templates, 3,356 functions (destructors, delete-member, pointer-to-member delegates).
5. Classification: SDK / CRI / Havok / static-init / game ranges (`docs/EXECUTABLE_LAYOUT.md`).
6. Progress report; setup-script test in a fresh clone (see §15).

## 5. Files created/modified this session
See `git log --stat df98697^..HEAD`. New doc: `docs/EXECUTABLE_LAYOUT.md`.

## 6. Git status
Clean after the final session-2 commit; pushed to `origin/main`. Local-only (ignored): `orig/`, `tools/local/`,
`ghidra_projects/`, `analysis/exports/`, `build/`.

## 7. Installed tools (session-2 workspace; not persistent across sandboxes)
JDK 25.0.5.1 + Gradle 9.3.1 (`/home/claude/tools/`), Ghidra 12.2 source build + EER (`tools/local/ghidra` →
`/home/claude/nationalsecurityagency/ghidra/build/dist/ghidra_12.2_DEV`), wibo 1.0.1 + 22 mwcps2 builds
(`tools/local/`), pip: rabbitizer 1.16.2, spimdisasm 1.42.4, zstandard.
Fresh sandbox: `tools/scripts/fetch_mw_compilers.sh` (verified in a fresh clone) and
`tools/scripts/setup_ghidra.sh` (both verified end-to-end in a fresh clone, see `docs/TOOLCHAIN.md`
§Reproducibility; Ghidra build ≈ 35 min). Then re-import (§18).

## 8. Tool configuration
`JAVA_HOME=<jdk25>/lib/jvm`, `GHIDRA_HEADLESS_MAXMEM=5G`. Ghidra project `ghidra_projects/SonicUnleashedPS2`,
program `/SLUS_218.46` with overlay blocks `ovl01_ENM_DAY … ovl11_KEEPER`. Compiler runs:
`MWCIncludes=<repo>/include wibo mwccps2.exe <flags> -c src -o obj` (wrapped by match_function.py).
MW option parser: never put a comma in an output filename; `-DNAME=VALUE` works.

## 9. Executable provenance (CONFIRMED) — see `config/executables.json`
`SLUS_218.46` 8,008,040 bytes, sha256 `7caf9b160e18e0f0b838f4a54ec82764239ea1e709f5a01d93a194c2dcc4bf3d`.
11 MWo3 overlays (ids 1–11 ↔ ELF segments 1–11), 11 IOP files. Source ISO on the user's PC:
`C:\Users\wobbles\Desktop\UnleashedPS2\` (all disc files extracted there by the user).

## 10. Ghidra
Ghidra 12.2 + EER `4c787f8`, `r5900:LE:32:default` / `default`, gp `0x877F70`. Overlays loaded (§18).
Ghidra's parameter order is wrong for mixed int/float EABI signatures — derive from registers ($a0–$a3 and
$f12–$f19 are independent sequences; the source order of ints vs floats is not recoverable from codegen).
Ghidra drops some stores it considers dead (e.g. inline temporary destructors) — always read the `.s`.

## 11. Verified results
| Kind | Count | Source |
|---|---|---|
| Kind (config/match_kinds.json) | Matched |
|---|---|
| gameplay (hand-written: `src/gameplay/` 16, `src/overlays/` 30, … see kinds) | 46 |
| engine (pointer-to-member delegate family) | 453 |
| library-template (boost::function family + representative) | 546 |
| compiler-boilerplate (destructor/delete families, ctor) | 2,904 |
| unknown (`0x006FF170`) | 1 |
| **Total** | **3,950** (EXACT 584, NORMALIZED 3,366) |
In-scope denominator = categories GAME + STATIC_INIT = 24,829 functions; matched 3,949 (15.90 %), bytes 6.23 %;
unmatched in-scope 20,880. Excluded (tracked): CRI 3,095, HAVOK 2,636, SDK 803; unclassified 113; SDK/middleware
matches 0. Details: `analysis/reports/progress.md`. Regression `0x006FF170` EXACT and its `-O2,p` control pass.

## 12. Compiler findings (`docs/COMPILER_FORENSICS.md`)
- CONFIRMED: Metrowerks toolchain (`.comment`, MWo3).
- STRONG HYPOTHESIS: game code = `mwccps2` **3.0.1 build b198/b205/b210** (only these reproduce the C++
  destructor family and `func_002C3EF0`; they are byte-identical on all probes so far), C++ front end.
- STRONG HYPOTHESIS (multiple units): optimisation **`-O4,s`** — `,p` fails on 3 units, `-O3` fails on 2 units.
- `-sdatathreshold` in [8, 19] (two bounding units; MW default 8 fits).
- Inlining deeper than default (`-inline level>=5` or `bottomup`) needed by the boost family only; whether it
  is project-wide is open (all other matches work either way).
- STRONG HYPOTHESIS: Sony SDK and CRI = ee-gcc (prologue shape, `break 7` zero checks, `GCC2096 SCE3100`).
- Havok is MW-compiled (prologue shape) — compiler build/flags for Havok UNKNOWN.
- b198/b205/b210 identical on every input so far (31 hand matches, 3 families) — unresolved, low impact.

## 13. Matching infrastructure
v1 single-function and family matching are working and tested. Relocation rules and categories:
`tools/scripts/mwmatch.py` docstring and `docs/MATCHING_WORKFLOW.md`. Naming conventions used for verification:
`func_/D_/sym_XXXXXXXX`; placeholder classes `C_<vtable addr>` (vtable `__vt__10C_X`), `CD_<dtor addr>`
(destructor `__dt__11CD_XFv`); runtime symbols `__dl__FPv` (operator delete, `0x000D6BF0`) and `__ptmf_scall`
(`0x0053A030`) in `config/symbols.txt`. objdiff not integrated (needs per-object builds; see §17 task 4).

## 14. Experiments
X1–X12 in `docs/EXPERIMENT_LOG.md`.

## 15. Known problems / blockers
- Ghidra source build: SBOM step fails (worked around in the script); EER zip lacks `r5900.sla` (script compiles it).
- Overlay function boundaries are auto-analysis results (TENTATIVE). Overlay word6/word7 meaning UNKNOWN.
- Havok lower boundary (`0x004F68D0`–`0x0053CEA0`) UNKNOWN; MW runtime routines (e.g. `__ptmf_scall`) sit inside
  the "Havok" range, so that range is MW-compiled library code, not purely Havok.
- 113 functions UNKNOWN category; the MW block `0x006FD7E8–0x006FF1E3` (contains `0x006FF170`) is unidentified.
- The auto-mode classifier blocked running third-party scripts/binaries early in session 1; the user then
  approved running wibo/mwccps2 and old/unlicensed tools. Third-party Python (decomp-compat-kit) was not
  re-attempted; its useful logic was re-implemented and checked against our data.

## 16. Facts vs hypotheses
CONFIRMED: hashes; ELF/MWo3 layout; overlay ↔ segment mapping; MW `.comment`; every match in
`analysis/matches/` (reproducible via tests); overlay vtables live in main-ELF data (slot-2 check, 864/864).
STRONG HYPOTHESIS: compiler build/flags; library ranges; static-initialiser area at `0x0083A0E0+`.
TENTATIVE: class interpretations beyond destructors; source parameter order where ints and floats mix.

## 17. Next tasks (ranked) — session 3 view
1. **Sustained gameplay matching** in main + overlays: pick GAME/mw-fingerprint functions 60–300 bytes, prefer
   overlays (enemy/boss logic, already 5/5 quick wins) and `gm_*.cpp`-referencing functions. Use the idioms in
   `docs/MATCHING_WORKFLOW.md`. Parallel workers: give each a disjoint address range or module; they may only
   write `src/gameplay|overlays/` + `--record` evidence.
2. **Jump-table boundaries**: DONE in session 3 (`FixMWJumpTables.java`, X17: 251 tables, 25 bodies fixed).
   Remaining: 6 tables in code without a Ghidra function (create those functions, re-export).
3. **shared_ptr factory family** (518 `Create<T>` functions such as 0x000F7610: `boost::shared_ptr<Base>(new T)`
   with `sp_counted_impl_p`, bad_alloc path, `sp_enable_shared_from_this` 0x000E9D30): needs integer placeholders
   (`new` size) in `match_family.py`.
4. Destructor synthesiser for the ~1,600 remaining destructors (old task 1) — boilerplate, lower priority.
5. splat + mwldps2 rebuild, objdiff (unchanged).

## 17b. Previous next-task list (session 2, kept for reference)
1. **General destructor synthesiser** (~1,600 unmatched destructors, 30+ shapes): read each destructor
   (vptr stores per level, inline vs out-of-line bases, member-destructor calls with `a1=-1` at member offsets,
   delete path) and emit the class chain with padded members; verify with `match_family.py --members --separate`.
   Start from `scan_dtors.py` (shape A) and the templates `dtor_vptr0_base2_outofline`,
   `dtor_nonvirtual_base_outofline`, `dtor_trivial_nonvirtual`.
2. **Hand-match diverse game functions** (switch/jump tables, loops, float-heavy, VU0) to pin `-sdatathreshold`
   and confirm `-O4,s` across many TUs; `--sweep` every new match; keep negative controls.
3. **Remaining large masked families**: `0x000F7580` (546 × 144 bytes: guarded static init + function
   pointers), `0x000D3C60` (131 × 344), `0x000ECFA0` (88 × 172), `0x00382BA0` (69 × 240) —
   `analysis/reports/duplicates.tsv`.
4. **Executable reconstruction**: splat config (R5900, MW) for the main ELF + MWo3 overlays; a byte-identical
   rebuild from asm with `mwldps2` (model: dreamingmoths/memory-of-alessa); then objdiff for progress.
5. **Static initialisers** (`0x0083A0E0+`, ~323): e.g. 62 × 68-byte functions construct a global object with
   two empty by-reference default arguments (std::map/set-like ctor at e.g. `0x000FC6E0`) and register its
   destructor (`0x000FC700`) through `0x00539F80` (MW global-destructor registration) with a compiler-generated
   record. Those records are anonymous TU-local symbols: define and document a verification rule for
   compiler-local symbols (e.g. consistency + placement next to the object) before counting them. Their order
   gives translation-unit link order.

## 18. Reproduce key results
```sh
# environment (fresh sandbox)
tools/scripts/fetch_mw_compilers.sh && tools/scripts/setup_ghidra.sh
export JAVA_HOME=$PWD/tools/local/jdk25/lib/jvm GHIDRA_HEADLESS_MAXMEM=5G G=tools/local/ghidra/support/analyzeHeadless
# Ghidra: main ELF, overlays, exports
$G ghidra_projects SonicUnleashedPS2 -import orig/SLUS_218.46 -overwrite -processor r5900:LE:32:default \
   -cspec default -scriptPath tools/ghidra -postScript ExportFunctions.java analysis/exports/functions_SLUS_218.46.tsv
$G ghidra_projects SonicUnleashedPS2 -process SLUS_218.46 -noanalysis -scriptPath tools/ghidra \
   -postScript LoadMWo3Overlays.java orig/PS2ROOT/BIN -postScript ExportFunctions.java analysis/exports/functions_with_overlays.tsv
$G ghidra_projects SonicUnleashedPS2 -process SLUS_218.46 -noanalysis -scriptPath tools/ghidra \
   -postScript FixMWJumpTables.java analysis/exports/jumptables.tsv -postScript ExportFunctions.java analysis/exports/functions_with_overlays.tsv
$G ghidra_projects SonicUnleashedPS2 -process SLUS_218.46 -noanalysis -readOnly -scriptPath tools/ghidra \
   -postScript ExportStringRefs.java analysis/exports/string_refs.tsv
# inventory, reports
python3 tools/scripts/build_inventory.py analysis/exports/functions_with_overlays.tsv
(cd tools/scripts && python3 find_duplicates.py); python3 tools/scripts/fingerprint.py
python3 tools/scripts/classify.py; python3 tools/scripts/progress.py
# verify every recorded match (plus -O2,p / -O4,p / wrong-symbol negative controls)
python3 -m unittest discover -s tests
# single function / family examples
python3 tools/scripts/match_function.py src/unsorted/func_002C3EF0.cpp 0x002C3EF0 168 --sweep
python3 tools/scripts/scan_dtors.py
python3 tools/scripts/match_family.py src/templates/dtor_chain_oC_d3.cpp 0x00110100 \
   --members build/dtor_members/dtor_chain_oC_d3.txt --separate --out src/families/dtor_chain_oC_d3.cpp --record
```

## 19. Environmental limitations
2 cores / 7 GB; tools not persistent between sandboxes (rebuild ≈ 25 min); no shell on the user's PC; staging
cap 400 MB per file; GitHub API blocked but release assets and raw files reachable; decomp.me unreachable.

## Do not repeat
- Searching for Ghidra on conda-forge/PyPI (not there); building EER without compiling `r5900.sla`.
- Distinguishing b198/b205/b210 or `-O3` vs `-O4` with the 15-probe suite (identical output) — needs real code.
- Matching destructors in C mode (only the C++ front end reproduces them).
