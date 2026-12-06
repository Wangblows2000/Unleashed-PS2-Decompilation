# Progress

## Done
- M1: KOS toolchain at /opt/toolchains verified (sh-elf-gcc 15.3). `build/unleashed.elf` builds and boots in flycast-headless; selftest prints on serial.
- M2 (first pass): ONEPS2.AFS fully extracted (4,783 entries, 240,883 nested `one.` files, 0 missing). `assets/manifest.csv` (219,983 rows: AFS entries, nested files, ADX/AIX, SFD) + `format_summary.csv`.

## Outstanding
- Map game logical paths (`ONE_PS2\character/sonic/sonic_always.one`, 1,069 `.one` strings in SLUS) to AFS indices — no AFS name table; find the lookup in decomp (`clOneFileSp_*`, file IO code).
- Parse/verify unknown formats (see assets/README.md).
- SFD stream layout per movie; ADX loop metadata via vgmstream (not installed).
- Shared header reconstruction for decomp sources; translate MIPS `asm` fallbacks needed for first milestone.
- Push: remote needs GitHub credentials (no `gh`, no SSH key). Local repo only.

## Known issues
- `unleashedps2/PS2ROOT` disc copy is incomplete; use `~/Desktop/game`.
- Raw asset size ~2.9 GB vs 700 MB target.
