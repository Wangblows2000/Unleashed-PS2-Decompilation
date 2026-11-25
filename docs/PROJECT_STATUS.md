# Project status

Updated 2026-11-25 (end of session 3). Authoritative details: `docs/HANDOFF.md`; live numbers:
`analysis/reports/progress.md` (regenerate with `tools/scripts/progress.py`).

## Progress
| Metric | Value |
|---|---|
| Functions in inventory (main ELF + 11 overlays) | 31,476 (25,043 + 6,433) |
| Verified matches (EXACT or NORMALIZED with verified symbols) | **3,925** |
| — of which EXACT / NORMALIZED | 575 / 3,350 |
| — by kind | gameplay 21, engine 453, library-template 546, compiler-boilerplate 2,904, unknown 1 |
| In-scope (GAME + STATIC_INIT: 24,829 functions) | 3,924 matched (15.80 %), 6.19 % of bytes |
| Excluded libraries (tracked) | CRI 3,095, HAVOK 2,636, SDK 803 — 0 matched |
| Classified functions | 31,476 (GAME 24,506, HAVOK 2,636, CRI 3,095, SDK 803, STATIC_INIT 323, UNKNOWN 113) |
| Overlays integrated in Ghidra | 11 / 11 |

## Working
- Toolchain reproducible from scripts (`fetch_mw_compilers.sh` verified in a fresh clone; `setup_ghidra.sh`
  status in TOOLCHAIN.md).
- Relocation-aware matcher with 5 result categories, symbol verification, evidence records, tests.
- Template family matcher; destructor shape scanner; duplicate finder; classifier; progress report.

## Missing
- splat/linker rebuild of the executable and overlays; objdiff integration.
- Pinned `-sdatathreshold`; distinction between 3.0.1 b198/b205/b210.
- Real names (stripped binary); translation-unit boundaries.

## Key decisions (session 2)
- Default compiler `mwcps2-3.0.1b210-060308 -O4,s` (config/compiler.json), re-verified across all matches.
- MATCHED is derived only from evidence files; EXACT and NORMALIZED are reported separately.
- Placeholder naming conventions (C_<vtable>, CD_<dtor>) so relocations verify against addresses.
- Library code is tracked (status LIBRARY_CODE) but not prioritised for matching.
