# Asset extraction

Source: complete disc copy at `~/Desktop/game` (the copy in `unleashedps2/PS2ROOT` is incomplete).

```
python3 -I tools/afs_extract.py ~/Desktop/game/PS2ROOT/ONEPS2.AFS extracted/oneps2   # ~1.4 GB raw + ~3 GB unpacked
python3 -I tools/build_manifest.py ~/Desktop/game .                                    # manifest.csv, format_summary.csv
```

## Formats
- `ONEPS2.AFS`: CRI AFS, 4,783 entries, name table present but all zero. Every entry is a Sonic Team `one.` container:
  `"one."`, u32 count, count × {char name[56]; u32 offset; u32 size}, offsets relative to the container; containers nest.
  Raw entries kept untouched in `extracted/oneps2/raw/NNNN_<first-file-name>`; recursive contents in `unpacked/`. 240,883 nested files.
- Disc: `PS2ROOT/ADX` (249 ADX + 9 AIX, 48 kHz stereo enc=3 ADX seen), `PS2ROOT/PS2_MOV` (58 SFD, 1.57 GB, MPEG-PS pack header).
- Per-format counts/bytes: `format_summary.csv`. Confidence column: `verified` = header checked; `tentative` = signature known but layout not yet parsed; `unknown` = needs investigation.

## Open identification work
`som` (sig `OPT\x01`), `nut` (`fafa5249`), `fco`/`fte` (u32 4), `nep`, `mop`, `set`, `dat` (`ps2_`, `sgnt`), `spac` (134,847 tiny `.bin`), `mmd`, `wap/wcb/wic/wgc`.

## Size budget
Raw: movies 1.57 GB, textures 0.76 GB, audio 0.53 GB — conversion must reduce well below 700 MB total.

## How the game addresses AFS entries (from decomp)
- `OnePs2Afs_InitAndWait` (0x00504D20) loads the CRI ADXF partition `\PS2ROOT\ONEPS2.AFS` as ptid 0; files are then opened by **file id = AFS index**.
- Platform FS callback table installed by `PS2Skeleton_vfunc08` (0x004FF4D0) via `func_000E3D60`: f[0] open-by-name -> `ADXF_Open(name)` (disc ISO FS), f[2] open-by-id -> `ADXF_OpenAfs(0, id)`, f[10] exists-check -> `GetFileIdByPath`. **This table is the Dreamcast FS plug-in point** — implement the same callbacks over GD-ROM instead of editing callers.
- `GetFileIdByPath` (0x004DEE60): table `{char*;int}` at 0x00811DA0, 1,021 `load_etc/*` paths -> ids 1842..2862. Dump: `tools/afs_pathmap.py SLUS_218.46 afs_pathmap.csv afs_langremap.csv`.
- `func_000FE1E0`: per-language id remap (6 language codes, 2,570 pairs). Explains duplicated entries (e.g. `sonic_always.one` at 735/1254/1773). Base ids not in either table are numeric constants in code.
- Manifest `metadata` carries `logical_path=` and `langN_of=<base id>`.
- `.nut` = compiled Squirrel bytecode (`FA FA 'RIQS'`), verified; game scripts (`clOneFileSp` etc. bindings).
