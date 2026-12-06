# HANDOFF — authoritative session-to-session record

Last updated: 2026-11-29, session 10 (90.06 % verified at a8e22163; work continuing).
Next session: say `Continue` and start at §17-s10. Long-run target: 100 % of in-scope functions.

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
- Session 6 (100 % push, interrupted): eight workers w14-w21 (X23). **14,852 verified matches; in-scope 14,363 /
  24,610 = 58.36 %** (bytes 23.87 %); unmatched in-scope 10,247. Increments committed with
  `/home/claude/vtool`-style verify→stage→rebuild (see §17 note).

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

## 11. Verified results (session 11, commit 519011ed)
In-scope (GAME + STATIC_INIT) 24,611; **matched 23,958 (97.35 %)**, bytes 80.55 %. Every new match was compiled
and compared (--record) and re-verified at commit (new or changed evidence only). 1,395 sources are ASM FALLBACK
(asmgen: data addresses byte-checked, symbol names not); 54 of them had no C attempt (header says so).
Matched functions outside the inventory (true boundaries inside multi-range rows): 6, listed in
`tools/session/extra_functions_s11.txt`; denominator unchanged. Session history: s9 77.30 %, s10 94.32 %,
s11 97.35 %.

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

## 17-s16. State after X37 — start here
Naming: 8,841 / 25,120 named; Phase 3 exhausted (X36). Single-function sources with a verified name are named
`<Name>_<ADDR>.<ext>` (`tools/naming/rename_files.py`, map `analysis/naming/file_renames.tsv`; run it after any
naming run and after each asm-to-C chunk; it re-verifies and rewrites evidence/doc references). Family sources keep
their family names.
Phase 4b (asm-to-C): chunks 6-9 done (X37); ASM FALLBACK sources 1,692. Resume at queue cursor 450
(/home/claude/vtool/p5: `python3 mkchunk.py 10`, 8 workers on prompt.txt with c010_<n>.txt, then
`bash finish.sh "<message>"`, which commits, renames and pushes). Chunk 5 (cursor 200-249) was cut short by the
usage limit: all 50 of its targets are still asm; they are in /home/claude/vtool/p5/retry.txt, which
`mkchunk.py` consumes before the cursor. Near-miss drafts accumulate in near_miss/.
Before chunk 10 (X38): `tools/session/triage.py` pre-triages each target from its asm (no model tokens).
`mkchunk.py` adds its tag as a sixth HINT column (LIB, FLOAT, VU, PMF, O0, SPLIT, NOPBR, NM<n>), writes SKIP rows
(t9-input, register-context save, no-return fragment, sqrt barrier with reloaded constants) to skipped.txt
instead of a list, and sorts by size before dealing. prompt.txt now caps 15 compiles per target and stops after
4 without gain (untested change; old prompt in prompt.pre10.txt). Near-miss second pass: `python3 nm2.py <n>`
writes nm<n>_<k>.txt for drafts whose header says <=4 words differ (14 now); workers use nm_prompt.txt.

## 17-s15. State after X35
Naming: 8,799 / 25,120 named; automated sources exhausted (RTTI incl. overlays and module copies, vtables,
ctors/dtors, CD_/CC_, thunks/wrappers, strings, 400+ template patterns); Sonnet review yield fell to about one
applied name per 16k tokens (X35). Remaining unnamed: 12,800 main + 2,900 overlay functions without strings, RTTI
links or named callees. Phase 4b (asm-to-C) paused at queue cursor 250 (/home/claude/vtool/p5, prompt and tools
listed in X35); 1,816 ASM FALLBACK sources remain; near_miss/ holds drafts.

## 17-s14. Phase 4 state (asm-to-C, X34)
First 400 candidates done (40 converted; ASM FALLBACK sources now 1,917). Candidate filter and lists:
/home/claude/vtool/p4/ (not in git); rebuild by re-running the selection in X34 if missing. Remaining candidates
1,234 (larger than 332 B) plus the 360 unconverted of the first 400 (near misses noted in X34 worker reports).
Expected yield at 2 attempts is about 10 %; a third attempt on the noted near misses is the cheapest next step.

## 17-s13. Naming state (session 12, Phase 3 maximised)
Matching unchanged: 24,611/24,611 in-scope (100 %). Naming coverage (`python3 tools/naming/coverage.py` ->
`analysis/naming/coverage.md`): see X33 in EXPERIMENT_LOG for the latest totals.
**Pipeline (all deterministic, rerunnable; run in this order after any change):**
1. `tools/naming/rtti.py` (vtable -> class names, main + overlays) -> `analysis/naming/rtti_classes.tsv`
2. `tools/naming/classes.py` (C_<vtable> -> RTTI class, re-verified) -> `analysis/naming/class_map.tsv`
3. `tools/naming/rtti_funcs.py`, `rtti_overlays.py` (vfuncs R1/R1b/R1c, ctors R3, dtors R2)
4. `tools/naming/cdcc.py` (CD_/CC_<addr> classes from R2/R3 names) -> `analysis/naming/cdcc_map.tsv`
5. `tools/naming/template_names.py` (reviewed per-template patterns `analysis/naming/template_patterns.csv`)
6. `tools/naming/propose.py` -> `analysis/naming/names.csv` (S1 symbols, S2/S3 strings, S4, S5/S5b thunks and
   wrappers, S7 RTTI, S8 templates, S6 model rows from `analysis/naming/model_names.csv`)
7. `tools/naming/apply.py` (main) and `apply_overlays.py` (module-scoped); both rename, write config/symbols.txt
   and re-verify every changed source/family (famverify.py), reverting names in failing files.
8. `tools/naming/rename_files.py` (file names follow verified names: `<Name>_<ADDR>.cpp`; re-verified).
Repeat 5-7 until nothing new applies (names enable more template names). `match_family.py` maps applied names,
classes and CD_/CC_ names when rendering, so regenerated families keep names (overlay function names excepted).
**Remaining:** unnamed functions are mostly non-virtual code without strings, RTTI or named callees. Model review
(`/home/claude/vtool/n{3,4,6}/prompt.txt` style, ~5k tokens/function, about 40 % STRONG) is the only route left;
`analysis/naming/centrality.tsv` ranks candidates. 634 TENTATIVE rows await stronger evidence.

## 17-s12. Session 12 end: 100 %
All 24,611 in-scope functions are matched (commit 3fe55d28), bytes 100 %; 19 extras outside the inventory are
matched too (`tools/session/extra_functions_s11.txt`). 1,957 sources are ASM FALLBACK (278 with no C attempt;
header gives the reason and real attempt count). Details: EXPERIMENT_LOG X30.
**Next work (user plan, cheapest first):**
1. DONE (X31): `tools/naming/propose.py` then `apply.py` (rerunnable); see `analysis/naming/`. Was: scripted naming: names only from evidence (MW runtime / Sony SDK signatures, debug and assert strings in
   `analysis/exports/string_refs.tsv`, RTTI/vtables, call-graph propagation from confirmed names). Write
   `analysis/naming/names.csv` (addr, name, evidence, confidence); apply only CONFIRMED and STRONG HYPOTHESIS, rebuild
   and re-verify every renamed function. Worker notes suggest part of the code is the Squirrel VM (SQVM::Return at
   0x0014EBD0, sqstd_printcallstack at 0x001577E0: STRONG HYPOTHESIS from code shape) and boost shared_ptr.
2. SUPERSEDED by §17-s13 (X33). Was: PHASE 3 first round (X32; 13 applied, 33 blocked by family templates; next: name map in match_family.py, apply
   RTTI class names to C_<vtable> classes, review the next centrality ranks; the family blocker makes more model review low-yield until the name map exists).
   Next scheduled work: Phase 4. Was: model-assisted naming of central subsystems (main loop, objects, player, camera, loaders, sound, UI).
3. Asm-to-C conversion: list `grep -l "ASM FALLBACK" -r src`, skip library code 0x0051xxxx-0x0053xxxx and
   VU0/COP2, ldl/ldr, MMI or hand-scheduled code; smallest first; at most 3 C attempts each; replace the asm file
   only on EXACT/NORMALIZED with --record. Several workers kept near-miss C drafts under /tmp (lost on restart).

## 17-s11. Next tasks — session 11 view (start here)
**Remaining: 653 in-scope functions, all single-range** (`tools/session/remaining_s11.txt`; multi-range rows are
done). They are the untried large main singles: pools `/home/claude/vtool/pF1.txt` (<=1500 B, cursor 360 of 698),
`pF2.txt` (1500-4000 B, cursor 84 of 226), `pF3.txt` (>4000 B, cursor 30 of 49); lists v14-v29 were stopped
part-way, so rebuild from `remaining_s11.txt` (sorted by size) rather than trusting cursors.
**Procedure:** `mks2.py PREFIX POOL CURSOR N "HH:MM UTC" [MULTIRANGE]` -> prompt; spawn general-purpose workers
(Opus, effort high); `commit_inc.sh "msg"`, then confirm `git ls-remote origin main` equals HEAD (a push failed
silently once). Template rule: >=1 genuine C attempt (skip only for code C cannot produce), <=4 (<=2 over
1500 B, 1 over 4000 B), then `tools/session/asmgen.py ... --reason "<N> C attempts ..."`.
**Yields (session 11, Opus):** <=1500 B lists 7-12 C + rest asm of 20; >1500 B mostly asm (0-8 C of 12).
**Also open:** 13 functions found after tail-call wrappers but not in the inventory (0x000DA580, 0x000EA010,
0x000F1C30, 0x001E69A0, 0x00369630, 0x0041BBB0; KEEPER 0x00987240, 0x00987E10, 0x00988500, 0x00988D90,
0x00989CE0, 0x0098AAD0, 0x0098AF20) — match and add to the extras list; 8 retry singles where asmgen itself
mismatches (`/tmp` log lost: rerun `asm_batch.py` on `remaining_s11.txt` after C passes to find them).
**After 100 %:** convert ASM FALLBACK sources to C (`grep -rl "ASM FALLBACK" src`; the "no C attempt" ones
first), then name functions by in-game role.

## 17-s10. Next tasks — session 10 view
**Setup in a fresh sandbox:** stage `SLUS_218.46` + `PS2ROOT/BIN/*.BIN` from the user's PC into `orig/`;
`fetch_mw_compilers.sh`; `setup_ghidra.sh` (Maven Central mirror fix in `tools/build/gradle-mirror-init.gradle`);
re-import per §18; optional Ghidra hints: `DecompileFunctions.java` per module into `/home/claude/vtool/decomp/`.
**Procedure:** copy `tools/session/*` to `/home/claude/vtool/` (scripts hard-code that path); `build_fresh.py` (pools of
never-assigned unmatched singles per module) or a retry pool; `mks2.py PREFIX POOL CURSOR N "HH:MM UTC"` writes
`/home/claude/vtool/h/PREFIX.txt`; spawn `general-purpose` workers (Opus, effort high) with "Read <prompt> and
follow it exactly" — up to 20 at once (harness limit); commit with `commit_inc.sh "msg"` every few hundred matches.
**Assembly policy (user instruction, session 10):** C/C++ first; after the C attempts fail, an inline-asm fragment
or a whole-function `asm` body is allowed. Such sources start with `/* ASM FALLBACK: reason */` so they can be
counted and revisited (`grep -l "ASM FALLBACK" src -r`). VU0/COP2, ldl/ldr, lq/sq, sqrt, crt0 bodies are asm anyway.
**Remaining at a8e22163:** ~1,000 never-tried main singles (end of `fresh_SLUS_218.txt`, cursor ~2080 of 3101,
largest functions last); ~940 tried-and-failed singles (`retry2_*.txt`, being retried with the asm fallback);
229 multi-range main rows and ~40 overlay multi-range rows (boundary fixes needed first); functions > 3000 bytes.
**Known blockers:** beqz+nop vs beql store placement (X24); x,y,z-ordered 3-float copy from a non-const source;
soft-double helpers not in `config/symbols.txt` (fptodp/dpmul/dptofp: add with evidence to unlock ~5 functions);
`__construct_new_array` / `__construct_array` (0x00539830 / 0x00539740) not in symbols.txt; code using `$at` or no
branch-likely (likely other flags or hand asm: 0x0053C100 group, 0x005332D0, 0x005265A0, 0x00399FB0).

## 17. Next tasks (ranked) — session 9 view
**Model (user instruction, session 9):** all workers on the default model (Opus 5.5, effort high); no Sonnet or
Haiku workers. Measured in session 9 (X27): Opus matched 28-36 of 40 on Haiku/Sonnet failures of 32-96 bytes
(Sonnet 15-24 of 40 on the same lists) and 17-18 of 20 on 401-600-byte functions (Sonnet 5-12 of 20).
**Procedure:** as session 8 (`tools/session/`): `build_pools.py LO HI`, `mks.sh PREFIX POOL CURSOR N "HH:MM UTC"`
(5th arg = deadline), spawn `general-purpose` workers with effort high and the prompt "Read <prompt> and follow
it exactly", commit with `commit_inc.sh "msg"` (verifies only untracked/modified evidence). Before stopping:
TaskStop workers, test every untracked source without evidence (default flags, then -O0), record matches,
delete the rest and any untracked MISMATCH evidence. Never pipe `--record` into head/grep (lost evidence, X27).
**Remaining pools (session-9 end; rebuild before use, worker lists are in /home/claude/vtool/h/ if present):**
1. 97-160 bytes: 368 unmatched (Sonnet failures). Opus lists s172-s176 covered entries 0-160 of that pool but
   were stopped part-way; rebuild the pool (matched entries drop out) and start from entry 0.
2. 161-260 bytes: 564 unmatched (Sonnet failures, untouched by Opus).
3. 32-96 bytes: pool entries from 440 onward (about 20) plus whatever s171 left.
4. 401-600 bytes from 0x00479160 excluding 0x00430000-0x00444000 and 0x00515000-0x0052A000: about 30 left
   (list pJ entries 120-150); 401-600 below 0x003A0000 untried by Opus (Sonnet: 0/20 at 0x0017-0x0019).
5. 261-400 bytes: low-yield ranges for Sonnet (0x00220000-0x00280000, 0x00340000-0x00370000 -O0 STL,
   0x00430000-0x00444000 -O0, 0x0050C000-0x0052A000 keyframe/VU0) are untried by Opus; also 601-1000 bytes.
**Known open shapes:** beqz+nop vs beql/bnel store placement (BLOCKED, X24); bc1t+nop+b keyframe binary search
(0x0051B680 family); gp byte `lbu` hoisted above `sd $ra` in the prologue (0x003A3DE0, 0x00453DA0); `$t9`
struct-by-value is `__ptmf_scall4` (solved); boundary fragments listed in §17a.

## 17a. Next tasks (ranked) — session 8 view
**Allocation (measured, X26):** sonnet first pass on explicit lists of 40 unmatched singles (97-160 bytes) or
30 (161-260 bytes) gives ~25-35 / ~20 verified matches per worker at ~200-260k reported tokens (~7-10k per
match), better than Haiku (~15-25k per match, 44 % first-pass yield on 32-96-byte functions). Use Haiku only for
tiny/mechanical lists; default model only for compiler problems.
**Procedure (tools/session/, copy of the out-of-repo helpers):**
1. `python3 -I tools/session/build_pools.py 97 160` (and 161 260, 32 96) -> pools of unmatched singles.
2. Prompt = `tools/session/singles_prompt_template.txt` with `__TARGETS__` (40 `0xADDR size` entries),
   `__P__` (unique source prefix, e.g. s43) and `__DEADLINE__`; `mks.sh` does this (adjust its paths). Spawn
   sonnet workers with "Read <prompt file> and follow it"; ~7 in parallel is fine on 2 cores.
3. Commit with `tools/session/commit_inc.sh "msg"` (verify every untracked evidence file — singles now pass
   `--symbol` — hold failures, stage evidence + referenced sources, rebuild inventory/classification/README, push).
   Before stopping, delete untracked sources without evidence and untracked MISMATCH evidence.
**Remaining work (session-8 end):** 97-160-byte pool: addresses from 0x003BF000 up were only partly done
(workers s37-s41 stopped mid-list); 161-260-byte pool: done up to ~0x00110E50 (first 180 entries); 32-96-byte
pool: first pass complete, failures partly escalated. Rebuild pools rather than reusing old lists.
Known open shapes: beqz+nop vs beql/bnel store placement (BLOCKED, X24); `bc1t` vs `bc1tl` on float-compare
bool returns; refcount-copy load order (0x00164940 family); vec3 third-triple split; void functions with a
non-tail call and 0x10 frame (0x00539ED0, 0x0053C240, 0x00845B90); PMF call + zero tag arg (0x003170E0,
0x0031B370, 0x0031B400). Not functions: 0x001F3100, 0x001F3180, 0x0048DA40, 0x000E4BEC, 0x00113EA0.
Still valid from session 7: ENM_DAY/ENM_NIGH singles (w17 list), boss overlays (X24), destructors generator,
thunk+padding inventory rows.

## 17b. Next tasks (ranked) — session 7 view
**Model allocation (Haiku-first, X25):** Haiku for small/straightforward singles, getters/setters, wrappers and
template adaptations (trial: 4/5 matched, 1-2 attempts each); sonnet for functions Haiku skips or fails and for
moderate control flow; default model only for compiler-behaviour problems and generators. Give Haiku bounded
address lists (~20-30), the compact prompt in `/home/claude/vtool/h1.txt` style (MW idioms section only, 2 examples,
gp = 0x00877F70, D_/func_ address naming), 5 attempts per function, skip list returned for escalation.
Measure verified matches per batch, tokens and wall clock per verified match, escalation rate.
Use sonnet workers for bulk singles (≈70k tokens/pass, 30-100 matches); default model only for hard groups.
Resume a worker rather than respawning (killed workers cannot be resumed). Give explicit addresses and a
wall-clock end time (workers misjudge durations). Record follow-ups under NEW family names.
Commit procedure: `/home/claude/vtool`-style verify→stage→rebuild (see X22/X23): recompile every new family
instance + re-run every new single, drop failures, stage evidence + referenced sources only, then
`build_inventory.py analysis/exports/functions_with_overlays.tsv`, `classify.py`, `progress.py`, README Progress.
1. Main executable singles (bulk of what remains), both halves; -O0 code at ~0x00436000-0x0043D6xx and
   0x0033F5A0-0x00343700 (`-O0 -inline level=8 -Cpp_exceptions off`). w20 leads: 0x004EDCB0 group (~8, now
   unblocked by `__ptmf_test`), 0x004EF010, 0x004EF7D0, 0x004EF9E0.
2. ENM_DAY and ENM_NIGH singles (w22 started ENM_DAY; w17 list: 0x008DC540, 0x00912720, 0x00963110,
   0x00908C80, 0x00922D30, 0x00922DC0, 0x00944130, 0x008D2D30, 0x009026A0, 0x00937DA0, 0x00960710).
3. MSL string area (w16): 0xDCE20 callers 0x2CDE00, 0x4D65B0, 0x2CCBA0, 0x2A3140, 0x2E7860, 0x236FE0,
   0x2D32A0, 0x2E1A40, 0x2DF3C0, 0x176330, 0x165A60, 0x168D50, 0x2FD8E0, 0x232140, 0x2D23B0, 0x2CDA70;
   stream TU 0x2CF310, 0x2D0120, 0x2D1F10, 0x2D1FA0; num_get 0x2D1160, 0x2D2180, 0x2D2240, 0x2D2300.
4. Boss overlays: w18 lead list in X24 report summary (LANCER 0x0098D390, 0x0098F100, 0x00989420; MORAY
   0x0098D4D0, 0x0098CD00; GAIA_2ND 0x00986240 untried) plus older near misses.
5. PMF tables: seed 0x008DC620 group already done (w10); PHOENIX 0x0098BF10 next; MI ctors ENM_DAY 0x008E17D0,
   0x008DAFF0.
6. Destructors (~228): branch-following generator (both paths) for static-manager/handle-holder shapes.
7. BLOCKED: beqz+nop vs beql / bnel store placement (X24) — skip such functions.
8. Inventory: thunk+padding multi-range rows (~20) need per-range Ghidra data.

## 17c. Previous next-task list (session 2, kept for reference)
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
