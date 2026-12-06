# Handoff (2026-12-06, session 2)

Repo: `/home/wobbles/Desktop/unleashedps2/repo` (clone of GitHub, branch `dreamcast-port`, pushed, gh authenticated). The old `Unleashed-PS2-Decompilation-main/` folder is the zip snapshot — ignore it.
Game data: `~/Desktop/game` (complete). `unleashedps2/PS2ROOT` is incomplete.
Tools: KOS `/opt/toolchains` (`. ports/dreamcast/env.sh`), flycast-headless `~/Downloads/saturncast-linux-x64/flycast/`, vgmstream-cli `~/src/vgmstream/build/cli/vgmstream-cli`. No ffmpeg.

Done this session: path->AFS id mapping (ELF table 0x00811DA0 + language remap), audio + SFD inventories, CRI ADXF replacement + host test (`make test` ALL OK), SH-4 compile survey (99.7% of non-asm sources). See PROGRESS.md, assets/README.md, docs/COMPATIBILITY.md.

Regenerate ignored data (from `ports/dreamcast/assets`):
```
python3 -I tools/afs_extract.py ~/Desktop/game/PS2ROOT/ONEPS2.AFS extracted/oneps2
python3 -I tools/build_manifest.py ~/Desktop/game .
```

Next actions:
1. Link the original FS layer on SH-4: compile `PS2Skeleton_vfunc08` (0x004FF4D0), its callbacks `func_00501F30/00501FC0/00502050/00502080/...`, `func_000E3D60/E3FD0`, request queue `func_000D4AE0/D4BE0/FD260/FD460/FD610`, worker `asm_v01_func_000D4810` (needs C translation), plus `GetFileIdByPath`. Provide `func_006A****` -> ADXF_* aliases (addresses in cri_adxf_dc.h). Test: load `load_etc/adventure.one` through the original path in flycast from a small test AFS on romdisk/CDI.
2. Shared headers: start with the FS/heap classes (`Heap_Alloc`, `HeapStack_Push/Pop`, `func_000D59A0` heap) since step 1 needs them.
3. CDI packaging for flycast with a subset AFS (full AFS 1.4 GB exceeds a CD image; GDI allows ~1 GB). Decide asset size reduction plan (movies first).
4. Identify unknown formats (som, fco/fte, nep, mop, set, dat, spac).
