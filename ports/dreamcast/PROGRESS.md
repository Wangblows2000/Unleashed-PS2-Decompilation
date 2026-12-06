# Progress

## Done
- M1: KOS toolchain at /opt/toolchains verified (sh-elf-gcc 15.3). `build/unleashed.elf` builds and boots in flycast-headless; selftest prints on serial.
- M2 (first pass): ONEPS2.AFS fully extracted (4,783 entries, 240,883 nested `one.` files, 0 missing). `assets/manifest.csv` (219,983 rows: AFS entries, nested files, ADX/AIX, SFD) + `format_summary.csv`.

## Outstanding
- DONE: path->AFS id mapping (afs_pathmap.csv, afs_langremap.csv; see assets/README.md). FS plug-in point = PS2Skeleton_vfunc08 callback table.
- DONE: audio_inventory.csv (258 ADX/AIX, loops) and sfd_inventory.csv (58 MPEG-1 512x360 + ADX).
- DONE: CRI ADXF replacement (src/platform/cri_adxf_dc.c), host-tested against real AFS.
- DONE: SH-4 compile survey 9,323/9,355 non-asm sources OK.
- Parse/verify unknown formats (see assets/README.md).
- Shared header reconstruction for decomp sources; translate MIPS `asm` fallbacks needed for first milestone.

## Known issues
- `unleashedps2/PS2ROOT` disc copy is incomplete; use `~/Desktop/game`.
- Raw asset size ~2.9 GB vs 700 MB target.
