# Ghidra setup (Emotion Engine)

## Versions (session 1, 2026-11-25)
| Component | Version | Notes |
|---|---|---|
| Ghidra | 12.2, built from tag `Ghidra_12.2_build` (`8ca9077040cc43cd790babcfccf19475622a3e9a`) | install at `tools/local/ghidra` (symlink, git-ignored) |
| Emotion Engine Reloaded (EER) | commit `4c787f8adcfa426031bd892c76ffc68368d3894e` (v2.1.39, "support for Ghidra 12.2") | installed as `Ghidra/Extensions/eer` |
| JDK | OpenJDK 25.0.5.1 (conda-forge) | Ghidra 12.2 requires ≥ 25 |
| Gradle | 9.3.1 (conda-forge) | Ghidra 12.2 requires ≥ 9.1 |

Reproduce: `tools/scripts/setup_ghidra.sh` (see TOOLCHAIN.md). On a desktop, the official 12.2 release + EER
release zip is equivalent; install EER with *File → Install Extensions* and restart.

### Build notes (from-source path)
- `gradle buildGhidra` compiled everything but failed in `:assembleDistribution` while generating the **SBOM**
  (`Cannot expand ZIP …/jgrapht-core-1.5.1.jar`; the jar itself tests OK). The SBOM is not needed to run
  Ghidra, so the platform step was done by hand: copy `Ghidra/Features/{Decompiler,FileFormats}/build/os/linux_x86_64/*`
  into the same module paths under `build/dist/ghidra_12.2_DEV/…/os/linux_x86_64/`.
- EER's `buildExtension` zip contains `r5900.slaspec` but no compiled `.sla`. Compile it once:
  `support/sleigh -a Ghidra/Extensions/eer/data/languages` → `r5900.sla` (1 language, 8 NOP-constructor warnings).

## Why stock MIPS is not enough
Stock Ghidra 12.2 `mips.ldefs` only maps the IDA names `r5900l`/`r5900r` onto generic MIPS64; it has no
EE MMI (`padduw`, `pcpyld`, `lq/sq` 128-bit), COP2/VU0 macro instructions, or EE-specific COP0. The very first
instructions at the entry point (`padduw $rd,$zero,$zero`) are MMI.

## Processor configuration (CONFIRMED by headless import)
| Setting | Value |
|---|---|
| Language ID | `r5900:LE:32:default` (EER; processor `MIPS-R5900`) |
| Endianness | little |
| Address size | 32-bit (EABI64: 64-bit GPR ops, 32-bit pointers) |
| Compiler spec | `default` (`r5900.cspec`) |
| Loader | ELF; EER opinion selects R5900 from e_machine 8 + e_flags |
| gp | `_mips_gp0_value = 0x877f70` (from `.reginfo`) |
| Image base | ELF addresses as-is (no rebasing): text/data `0x000d0000–0x008cea00`, bss to `0x008cea00+` |

## Headless commands
Import + analyse + export the function inventory:
```sh
export JAVA_HOME=<jdk25> GHIDRA_HEADLESS_MAXMEM=5G
tools/local/ghidra/support/analyzeHeadless ghidra_projects SonicUnleashedPS2 \
  -import orig/SLUS_218.46 -overwrite \
  -processor r5900:LE:32:default -cspec default \
  -scriptPath tools/ghidra \
  -postScript ExportFunctions.java analysis/exports/functions_SLUS_218.46.tsv \
  -analysisTimeoutPerFile 7200 -log analysis/exports/headless_import.log
```
Decompile specific functions from the analysed project (no re-analysis):
```sh
tools/local/ghidra/support/analyzeHeadless ghidra_projects SonicUnleashedPS2 \
  -process SLUS_218.46 -noanalysis -readOnly -scriptPath tools/ghidra \
  -postScript DecompileFunctions.java analysis/functions 0x<addr> [0x<addr> ...]
```

Load the 11 overlays and export everything (session 2):
```sh
tools/local/ghidra/support/analyzeHeadless ghidra_projects SonicUnleashedPS2 -process SLUS_218.46 -noanalysis \
  -scriptPath tools/ghidra -postScript LoadMWo3Overlays.java orig/PS2ROOT/BIN \
  -postScript ExportFunctions.java analysis/exports/functions_with_overlays.tsv
tools/local/ghidra/support/analyzeHeadless ghidra_projects SonicUnleashedPS2 -process SLUS_218.46 -noanalysis \
  -readOnly -scriptPath tools/ghidra -postScript ExportStringRefs.java analysis/exports/string_refs.tsv
```

Repair MW jump-table functions (after overlays are loaded):
```sh
tools/local/ghidra/support/analyzeHeadless ghidra_projects SonicUnleashedPS2 -process SLUS_218.46 -noanalysis \
  -scriptPath tools/ghidra -postScript FixMWJumpTables.java analysis/exports/jumptables.tsv \
  -postScript ExportFunctions.java analysis/exports/functions_with_overlays.tsv
```

## Scripts (`tools/ghidra/`)
- `ExportFunctions.java` — TSV: entry, size, body range(s), name + source, thunk flag, caller/callee counts, block.
- `LoadMWo3Overlays.java` — overlay blocks `ovlNN_<NAME>` at the MWo3 load address (header mapped, bss
  appended), function seeding (first text word, `addiu $sp` after `jr $ra`/padding, data pointers), analysis.
- `FixMWJumpTables.java` — resolves MW `sltiu`/`lui+addiu`/`jr` jump tables, adds computed-jump references,
  repairs function bodies; report TSV.
- `ExportStringRefs.java` — string literals referenced by each function (classification, naming).
- `DecompileFunctions.java` — per-function `func_<ADDR>.c` (decompiler output with provenance header) and
  `func_<ADDR>.s` (instruction listing with bytes).

## Known limitations / warnings seen
- Loader: `Failed to add language defined memory block due to conflict: rom0 0x1FC00000 len 0x4000000` —
  EER's pspec BIOS block overlaps something the ELF loader created; harmless for EE RAM analysis. TENTATIVE.
- The ELF loader skips the 11 zero-size overlay sections; overlays are added by `LoadMWo3Overlays.java`
  (6,433 functions; boundaries from auto-analysis, TENTATIVE).
- Analysis: `VarnodeContext: out of address spaces … vf7-…` errors — constant propagation does not model VU0
  vector registers; affects only VU0-macro code paths.
- The ELF is stripped: all names are Ghidra-generated (`FUN_xxxxxxxx`).
