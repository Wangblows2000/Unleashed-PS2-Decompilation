# HANDOFF — authoritative session-to-session record

Last updated: 2026-11-25, end of session 1.

## Confidence labels
CONFIRMED (direct evidence / reproducible test) · STRONG HYPOTHESIS (several independent observations) ·
TENTATIVE (limited evidence) · UNKNOWN.

## 1. Objective and requirements
Matching C/C++ decompilation of **Sonic Unleashed, PS2, USA (`SLUS-21846`)**. Ghidra is the primary RE
environment. No port, no reimplementation, no Dreamcast work. Never commit game data. Never invent names,
addresses or results. Full rules: `CLAUDE.md`.

## 2. Repository state
Branch `main`. First commit made in session 1 (repo was empty before). Layout: see `README.md`.

## 3. Completed milestones
- [x] Executable identified + manifest with hashes (`config/executables.json`).
- [x] Reference research → decisions (`docs/REFERENCE_RESEARCH.md`).
- [x] Ghidra 12.2 + Emotion Engine Reloaded working headless; R5900 language verified on the real ELF.
- [x] Full auto-analysis: 24,957 functions exported (`analysis/functions/inventory.tsv`).
- [x] **First-session acceptance test passed**: `0x006FF170` decompiled in Ghidra (`analysis/functions/`).
- [x] Bonus: `0x006FF170` **MATCHED** byte-for-byte with Metrowerks `mwccps2` at `-O3,p`+ (`src/unsorted/`).
- [x] Compiler family narrowed to MW 3.0.x for game code (prologue probe across 22 builds).

## 4. Work in session 1
Repo scaffolding; ISO → `SLUS_218.46`/`SYSTEM.CNF` extracted via 7-Zip on the user's PC (user then extracted
the whole disc); manifest tool; Ghidra built from source + EER built and installed; headless scripts;
inventory; compiler forensics (X1); first match (X2); documentation.

## 5. Files created
`.gitignore`, `README.md`, `CLAUDE.md`, `config/executables.json`, `docs/*.md` (HANDOFF, PROJECT_STATUS,
REFERENCE_RESEARCH, TOOLCHAIN, GHIDRA_SETUP, COMPILER_FORENSICS, RUNTIME_ANALYSIS, MATCHING_WORKFLOW,
INITIAL_ANALYSIS, EXPERIMENT_LOG), `tools/scripts/{inspect_exe.py,build_inventory.py,match_function.py,
setup_ghidra.sh,fetch_mw_compilers.sh}`, `tools/ghidra/{ExportFunctions,DecompileFunctions}.java`,
`tools/build/gradle-mirror-init.gradle`, `analysis/functions/{inventory.tsv,func_*.c,func_*.s}`,
`src/unsorted/func_006FF170.c`.

## 6. Git status
Clean after the session-1 commit, pushed to `origin/main`. Local-only (ignored): `orig/`, `tools/local/`,
`ghidra_projects/`, `analysis/exports/`.

## 7. Installed tools (cloud workspace of session 1 — NOT persistent across new sandboxes)
OpenJDK 25.0.5.1, Gradle 9.3.1 (conda-forge, in `/home/claude/tools/`); Ghidra 12.2 source build
(`/home/claude/nationalsecurityagency/ghidra/build/dist/ghidra_12.2_DEV`, symlinked as `tools/local/ghidra`);
EER installed as `Ghidra/Extensions/eer` with compiled `r5900.sla`; wibo 1.0.1 + 22 mwcps2 builds in
`tools/local/`; pip: rabbitizer 1.16.2, spimdisasm 1.42.4, zstandard.
A new sandbox must rerun `tools/scripts/setup_ghidra.sh` and `tools/scripts/fetch_mw_compilers.sh`
(≈20 min for the Ghidra source build).

## 8. Tool configuration and paths
`JAVA_HOME=<jdk25>/lib/jvm`, `GHIDRA_HEADLESS_MAXMEM=5G`. Ghidra project: `ghidra_projects/SonicUnleashedPS2`
(program `/SLUS_218.46`, fully analysed). Compilers: `tools/local/mwcps2/<build>/mwccps2.exe` via
`tools/local/wibo`; set `MWCIncludes` (any dir) to silence a warning.

## 9. Executable provenance (CONFIRMED)
| File | Size | SHA-256 | Notes |
|---|---|---|---|
| `SLUS_218.46` | 8,008,040 | `7caf9b160e18e0f0b838f4a54ec82764239ea1e709f5a01d93a194c2dcc4bf3d` | ELF, entry `0xD0008`, load `0xD0000` |
| `SYSTEM.CNF` | 54 | `9ebd2f00…7b64` | `BOOT2 = cdrom0:\SLUS_218.46;1`, `VER = 1.01`, NTSC |
| 11 × `PS2ROOT/BIN/*.BIN` | see manifest | see manifest | MWo3 overlays, ids 1–11 ↔ ELF segments 1–11 |
| 11 × `PS2ROOT/MODULES/*` | see manifest | see manifest | IOP modules + `IOPRP310.IMG` |
Source: `Sonic Unleashed (USA) (En,Ja,Fr,De,Es,It).iso` (4,680,941,568 bytes) on the user's PC at
`C:\Users\wobbles\Desktop\UnleashedPS2\`. Disc files were extracted there by 7-Zip / the user.
Overlays: `ENM_DAY` (1) and `ENM_NIGH` (2) at `0x8CEA00`; bosses `PHOENIX` 3, `BEETLE` 4, `MORAY` 5,
`RAYBIRD` 6, `LANCER` 7, `DRAGOON` 8, `GAIA_2ND` 9, `GAIA_1ST` 10, `KEEPER` 11 at `0x983B00`.

## 10. Ghidra
Ghidra 12.2 + EER `4c787f8`; language `r5900:LE:32:default`, cspec `default`, gp `0x877F70`. Overlays not
loaded yet. Details and commands: `docs/GHIDRA_SETUP.md`.

## 11. Confirmed function addresses
| Address | Size | Status | Notes |
|---|---|---|---|
| `0x006FF170` | 32 | MATCHED | `(arr[idx].unk24 & 4) != 0`, stride 0x28 |
| `0x002392E0` | 24 | DECOMPILED | ctor-like: `*this = 0x850DA8; this[1] = a1; return this` |
| `0x00206EC0` | 124 | DECOMPILED | framed, float args; Ghidra param order wrong |
| `0x000D0008` | — | DISCOVERED | ELF entry (crt0 register clear) |

## 12. Compiler findings (`docs/COMPILER_FORENSICS.md`)
- CONFIRMED: Metrowerks CodeWarrior PS2 toolchain built/linked the image (`.comment`, MWo3 overlays).
- STRONG HYPOTHESIS: game code = `mwccps2` 3.0.x family (2.3.3/2.4 excluded by prologue + `paddub`).
- CONFIRMED for one function / STRONG HYPOTHESIS project-wide: optimisation level ≥ 3.
- STRONG HYPOTHESIS: Sony SDK libs = ee-gcc 2.96, SDK 3.1.0.
- UNKNOWN: exact 3.0.x build, `-sdatathreshold`, other flags; middleware compilers.

## 13. Matching infrastructure
v0: `tools/scripts/match_function.py` (single function, no relocation handling). v1 plan in
`docs/MATCHING_WORKFLOW.md` (splat + mwccgap + mwldps2 + objdiff).

## 14. Experiments
X1 prologue probe, X2 first match, X3 Ghidra analysis — `docs/EXPERIMENT_LOG.md`.

## 15. Known problems / blockers
- Ghidra parameter order is unreliable for EABI functions mixing int and float args (fix signatures by hand).
- EER: `rom0` memory block conflict warning; `VarnodeContext … vf7` error (VU0 regs) — harmless so far.
- Ghidra source build: SBOM step fails → platform natives copied by hand (scripted notes in GHIDRA_SETUP).
- Sandbox network: GitHub API blocked; GitHub release downloads, raw.githubusercontent, conda-forge, PyPI,
  Maven work. The auto-mode classifier initially blocked running third-party binaries; the user approved
  running wibo/mwccps2 and old/unlicensed tools in this project (2026-11-25).

## 16. Facts vs hypotheses
CONFIRMED: file hashes; ELF layout; MWo3 header layout & segment correspondence; MW `.comment`; Ghidra
function count; match of `0x006FF170`. STRONG HYPOTHESIS: MW 3.0.x for game code; -O3+; ee-gcc SDK libs.
TENTATIVE: MWo3 words 6/7 = static-initialiser table range; `0x002392E0` is a constructor; the `2.4.1.01`
label is constant across MW builds (third-party note, consistent with our data).

## 17. Next tasks (ranked)
1. **Pin the compiler build/flags**: match 5–10 framed MW-shaped functions (≥4 saved regs, float code, switch)
   with `match_function.py --sweep`; extend it to mask relocation fields first (compare with `lui/addiu/jal`
   immediates zeroed) so non-leaf functions can be tested.
2. **Load overlays into Ghidra**: script that adds each MWo3 `.BIN` as an overlay block at its load address
   (header included), then analyse; export per-overlay inventories.
3. **splat config** for `SLUS_218.46` (R5900, MW-style) and first `INCLUDE_ASM` build with mwccgap + mwldps2;
   goal: rebuild a byte-identical ELF from asm before decompiling at scale (model: memory-of-alessa).
4. **Library identification**: mark Sony SDK (ee-gcc) / CRI / Havok / Squirrel function ranges in the
   inventory so MW matching targets only game code; use the 147 embedded `.cpp` names to sketch TU order.
5. **objdiff integration** for relocation-aware, per-function progress reports.

## 18. Reproduce key results
```sh
python3 tools/scripts/inspect_exe.py                       # → config/executables.json (check SHA-256)
tools/scripts/setup_ghidra.sh                              # Ghidra 12.2 + EER into tools/local/
export JAVA_HOME=$PWD/tools/local/jdk25/lib/jvm GHIDRA_HEADLESS_MAXMEM=5G
tools/local/ghidra/support/analyzeHeadless ghidra_projects SonicUnleashedPS2 -import orig/SLUS_218.46 \
  -overwrite -processor r5900:LE:32:default -cspec default -scriptPath tools/ghidra \
  -postScript ExportFunctions.java analysis/exports/functions_SLUS_218.46.tsv
tools/local/ghidra/support/analyzeHeadless ghidra_projects SonicUnleashedPS2 -process SLUS_218.46 \
  -noanalysis -readOnly -scriptPath tools/ghidra -postScript DecompileFunctions.java analysis/functions 0x006ff170
python3 tools/scripts/build_inventory.py analysis/exports/functions_SLUS_218.46.tsv
tools/scripts/fetch_mw_compilers.sh
python3 tools/scripts/match_function.py src/unsorted/func_006FF170.c 0x006FF170 32 --flags=-O4,p   # MATCH 8/8
```
`setup_ghidra.sh` also handles the SBOM failure (copies natives) and compiles `r5900.sla` (the EER zip ships
only the `.slaspec`). It was written from the session-1 manual steps and has not yet been run end-to-end in a
fresh sandbox — verify on first use.

## 19. Environmental limitations
Cloud sandbox: 2 cores, 7 GB RAM; no persistent tools between sandboxes; no direct shell on the user's PC
(files reach the sandbox via staging, ≤ 400 MB per file — the ISO itself cannot be staged).
