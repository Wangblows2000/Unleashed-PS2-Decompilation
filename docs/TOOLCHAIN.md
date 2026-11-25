# Toolchain

Status as of 2026-11-25. "Installed" means present in the cloud workspace used for session 1
(Ubuntu 24.04, x86-64, 2 cores, 7 GB RAM). Nothing proprietary is committed.

## Selected tools

| Tool | Version (pinned) | Purpose | Status | Why |
|---|---|---|---|---|
| OpenJDK | 25.0.5.1 (conda-forge `openjdk-25.0.5.1-h1602c4f_2`) | Ghidra 12.2 needs Java ≥ 25 | installed | apt only had 21 |
| Gradle | 9.3.1 (conda-forge `gradle-9.3.1-h707e725_0`) | Build Ghidra + EER (needs ≥ 9.1) | installed | system had 8.14 |
| Ghidra | 12.2 (`Ghidra_12.2_build`, `8ca9077040cc43cd790babcfccf19475622a3e9a`), built from source | Primary RE environment | built (see GHIDRA_SETUP) | newest release EER supports |
| Emotion Engine Reloaded | `4c787f8adcfa426031bd892c76ffc68368d3894e` (CHANGELOG v2.1.39, Ghidra 12.2) | R5900 language `r5900:LE:32:default`, MMI/COP2/VU, PS2 ELF handling | built | stock Ghidra has no R5900 language |
| rabbitizer | 1.16.2 (pip) | R5900-aware disassembly in scripts | installed | used for census + sanity checks |
| spimdisasm | 1.42.4 (pip) | Disassembly backend for splat | installed | future splat use |
| wibo | 1.0.1 (`decompals/wibo` release `wibo-x86_64`) | Run Win32 MW tools on Linux | installed at `tools/local/wibo` | used by memory-of-alessa; no Wine needed |
| Metrowerks `mwccps2`/`mwldps2` | all 22 `mwcps2-*` archives listed in `decompme/compilers` `values.yaml` | Matching | installed at `tools/local/mwcps2/` (git-ignored) | project default `mwcps2-3.0.1b210-060308 -O4,s` (COMPILER_FORENSICS) |
| Python | 3.13 | scripts | present | |

### Deferred (have a purpose, not yet needed)
| Tool | Purpose | Blocker / trigger |
|---|---|---|
| mwccgap | Let MW compile files with `INCLUDE_ASM` | needed with mwccps2 |
| splat | Split ELF/overlays into asm + data | after function inventory is trusted |
| objdiff / asm-differ | Function-level byte comparison | after first compile |
| m2c | Draft C from asm | MW-specific output needs checking |
| decomp-permuter | Grind near-matches | later |
| coddog | Find duplicate functions (overlays share code) | later |
| PCSX2 (user's machine) + EER `PCSX2SaveStateImporter.java` | Runtime evidence | see RUNTIME_ANALYSIS |

### Not needed now
- **ccc**: input is STABS/.mdebug; this retail ELF has none.

## Reproducing the install
`tools/scripts/setup_ghidra.sh [TOOLS_DIR]` (default `tools/local/`, git-ignored) performs every step:
conda-forge JDK/Gradle → Ghidra tag clone → dependency fetch (GitHub raw URLs rewritten to
`raw.githubusercontent.com`) → `gradle buildGhidra` with `tools/build/gradle-mirror-init.gradle` (Maven
Central mirror; Maven Central returned HTTP 429 once) → EER `buildExtension` → install into Ghidra.

On a normal desktop it is simpler to download the official Ghidra 12.2 release and the EER release zip
for 12.2, then install EER via *File → Install Extensions*.

## Sandbox network notes (session 1)
- Reachable: conda-forge, PyPI, Maven Central (+ Google mirror), `raw.githubusercontent.com`,
  anonymous `git clone` of public GitHub repos, sourceforge downloads via Ghidra's script.
- GitHub release assets (`github.com/<o>/<r>/releases/download/...`) **are** reachable; the GitHub API and
  `releases/latest` HTML page are not. decomp.me itself is not reachable (Cloudflare 403).

Fetch compilers + wibo again with `tools/scripts/fetch_mw_compilers.sh`.

## Reproducibility (tested 2026-11-25, session 2)
In a fresh clone (`git clone` of the repo into `/tmp/fresh`, empty `tools/local/`):
- `tools/scripts/fetch_mw_compilers.sh` → exit 0; wibo + 22 mwcps2 builds + `ps2_compilers` bundle (~30 s).
- `tools/scripts/setup_ghidra.sh` → exit 0 (~35 min on 2 cores): conda-forge JDK 25 + Gradle 9.3.1, Ghidra
  `Ghidra_12.2_build` from source (865 Gradle tasks; SBOM failure handled; natives copied), EER `4c787f8`
  built and installed, `r5900.sla` compiled. Smoke test (headless import of `SLUS_218.46` with
  `r5900:LE:32:default` + `DecompileFunctions.java 0x006ff170`): see EXPERIMENT_LOG X13.
- Remaining manual steps: supply `orig/` (README); `pip install rabbitizer` for diagnostics/show_asm.
