# HANDOFF — authoritative session-to-session record

Last updated: 2026-11-25, end of session 5 (stopped at **47.69 %** of in-scope functions when usage ran out;
target was 50 % = 12,305). Next session: say `Continue` and start at §17 task 1 — 568 matches to 50 %.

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
| `tools/scripts/match_family.py` | template-driven family matching (`--scan`, `--members`, `--separate`, `--record`, `@N@` integers, `SYMBOL: *`) |
| `tools/scripts/scan_dtors.py` | strict parser for inline-chain destructors → templates + member lists |
| `tools/scripts/find_duplicates.py` | exact/masked duplicate groups across all modules |
| `tools/scripts/fingerprint.py`, `classify.py` | compiler fingerprint; ownership category per function |
| `tools/scripts/build_inventory.py`, `progress.py` | inventory (MATCHED only from evidence), progress report |
| `tools/scripts/show_asm.py`, `inspect_exe.py` | disassembly view; executable manifest |
| `tools/ghidra/*.java` | ExportFunctions, DecompileFunctions, LoadMWo3Overlays, ExportStringRefs |
| `src/unsorted/` | 4 hand-written matched functions |
| `src/templates/`, `src/families/` | family templates and their generated sources (365 families) |
| `src/gameplay/`, `src/overlays/`, `src/sinit/`, `src/unsorted/` | hand-written matched functions (218) |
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
- Session 4 (25 % milestone): `-Cpp_exceptions off` + `-inline level=8` default (X19); `--scan` and integer
  placeholders; static initialisers (X20: `__register_global_object`, `CO_` classes, R7 for `.bss` locals);
  Havok initialisers built with MW 3.0 b52; six parallel workers (X21). **9,494 verified matches; in-scope
  9,077 / 24,610 = 36.88 %** (target was 6,208 of the then 24,829). Every evidence file re-verified locally.
- Session 5 (50 % push, interrupted): seven workers (X22). **12,186 verified matches; in-scope 11,737 / 24,610 =
  47.69 %** (bytes 19.10 %). All 11,782 family instances and 453 singles re-verified before the final commit.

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
| Kind (config/match_kinds.json) | Matched |
|---|---|
| compiler-boilerplate (destructors, delete-member, static initialisers) | 4,521 |
| unknown (generic leaf families, w12/w13 families of unclear owner) | 2,770 |
| gameplay (hand-written main + overlays, overlay families) | 2,460 |
| library-template (boost::function / shared_ptr, MSL containers) | 1,255 |
| engine | 1,180 |
| **Total** | **12,186** (EXACT 2,799, NORMALIZED 9,387) |
In-scope denominator = GAME + STATIC_INIT = 24,610 (unchanged in session 5); **matched 11,737 (47.69 %)**, bytes
19.10 %; unmatched in-scope 12,873. Excluded scope: CRI 3,095, HAVOK 2,857, SDK 803 (448 matches there, all
generic leaf code or Havok initialisers); unclassified 111. Details: `analysis/reports/progress.md`; README has
the headline figure (update it with progress.md).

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
- STRONG HYPOTHESIS (X19): `-inline level=8 -Cpp_exceptions off` — required by shared_ptr creation; every other
  match holds with it. Now the default.
- STRONG HYPOTHESIS (X20): Havok compiled with `mwcps2-3.0b52-030722` (222 Havok static initialisers match
  only with b52).
- MW emits tail calls (`j`) — X21.

## 13. Matching infrastructure
v1 single-function and family matching are working and tested. Relocation rules and categories:
`tools/scripts/mwmatch.py` docstring and `docs/MATCHING_WORKFLOW.md`. Naming conventions used for verification:
`func_/D_/sym_XXXXXXXX`; placeholder classes `C_<vtable addr>` (vtable `__vt__10C_X`), `CD_<dtor addr>`
(destructor `__dt__11CD_XFv`), `CC_<ctor addr>`, `CO_<ctor>_<dtor>`; runtime symbols `__dl__FPv`, `__nw__FUi`,
`__ptmf_scall`, `__register_global_object` in `config/symbols.txt`. Rule R7 also covers compiler-local `.bss`. objdiff not integrated (needs per-object builds; see §17 task 4).

## 14. Experiments
X1–X22 in `docs/EXPERIMENT_LOG.md`.

## 15. Known problems / blockers
- Ghidra source build: SBOM step fails (worked around in the script); EER zip lacks `r5900.sla` (script compiles it).
- Overlay function boundaries are auto-analysis results (TENTATIVE). Overlay word6/word7 meaning UNKNOWN.
- Havok lower boundary (`0x004F68D0`–`0x0053CEA0`) UNKNOWN; MW runtime routines (e.g. `__ptmf_scall`) sit inside
  the "Havok" range, so that range is MW-compiled library code, not purely Havok.
- Inventory boundary errors found by workers (not fixed): `0x000EA000` and `0x000F1C20` start with a thunk
  (`j func; li a1,±1`) + padding before the real destructor (`0x000EA010`, `0x000F1C30`); GAIA_1ST `0x009859C0`
  is listed as 88 bytes but contains a jump-table switch reaching far beyond.
- Scope note (not assessed): IOP side has 10 IRX modules + `IOPRP310.IMG`; `SNDFI.IRX` and `SDRDRV.IRX` are not
  standard Sony names and may be game-specific IOP sound drivers (R3000, separate CPU; outside the inventory).
  No other EE code modules found beyond the main ELF and the 11 MWo3 overlays.
- 111 functions UNKNOWN category; the MW block `0x006FD7E8–0x006FF1E3` (contains `0x006FF170`) is unidentified.
- The auto-mode classifier blocked running third-party scripts/binaries early in session 1; the user then
  approved running wibo/mwccps2 and old/unlicensed tools. Third-party Python (decomp-compat-kit) was not
  re-attempted; its useful logic was re-implemented and checked against our data.

## 16. Facts vs hypotheses
CONFIRMED: hashes; ELF/MWo3 layout; overlay ↔ segment mapping; MW `.comment`; every match in
`analysis/matches/` (reproducible via tests); overlay vtables live in main-ELF data (slot-2 check, 864/864).
STRONG HYPOTHESIS: compiler build/flags; library ranges; static-initialiser area at `0x0083A0E0+`.
TENTATIVE: class interpretations beyond destructors; source parameter order where ints and floats mix.

## 17. Next tasks (ranked) — session 5 view
Immediate goal: 50 % = 12,305 in-scope matches (568 more). Same worker split works; each worker finished its
first pass in ~25 min, so give follow-up targets rather than broad domains. Use new family names for follow-ups
(re-recording a name with `--scan` drops earlier members, X22).
1. **Destructors using the new runtime symbols** (`__destroy_arr`, `__destroy_new_array`, `__dla__FPv`): ~80
   functions; start with template idea `w7_dt_nv_body_call_memarr` (0x000E16E0, 0x001F77C0). ~415 unmatched
   destructors remain, mostly singletons (343 main, 72 overlays).
2. **Pointer-to-member table group `0x008DC620`** (59 × 148 bytes, ENM_DAY/ENM_NIGH + main): local
   `void (C::*tbl[2])()` copied from .rodata (16-byte entry stride) then `__ptmf_scall`; now verifiable (X22 tool
   change). Declare targets as members `void func_XXXXXXXX();`.
3. **MSL tree recursive erase** groups (~60 functions; X22 open item) — find what limits recursive inlining to
   2 levels (try `#pragma inline_depth`, `inline_max_size`, explicit 2-level unrolling).
4. Overlays: ENM_NIGH and ENM_DAY remaining singletons (owner/state API: `func_00164070` owner getter, vptr at
   +0x1C, vslot 26; `func_008CF260` name assign; `func_001F7C90`/`func_000FDA10` param-node lookups); boss
   overlay near-misses listed by w11 (LANCER 0x009922A0, 0x00989BA0, 0x009877C0, 0x00987820; BEETLE
   0x00992290; DRAGOON 0x0098CB50; GAIA_2ND 0x009859C0, 0x00985C50).
5. shared_ptr users (~800 left, mostly ≥240-byte singletons of the `func_00163F10/001620C0(this, CO(arg), 0.0f)`
   state-change style); near-misses 0x002DF720, 0x0010BEE0.
6. Main gameplay/engine singletons 40–400 bytes in both halves of the main ELF (`0x000D3C60`, 131 × 344 Lua
   glue, is done: `family_w12_lua_dispatch`).
   Note: `build_inventory.py` needs the export path argument (`analysis/exports/functions_with_overlays.tsv`);
   without it it exits with an error and leaves statuses stale (happened in session 4 when output was discarded).
7. Fix the inventory boundary errors in §15; splat + mwldps2 rebuild, objdiff (unchanged).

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
