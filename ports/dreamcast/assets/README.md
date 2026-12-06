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

## Size budget / conversion
Raw: movies 1.57 GB, textures 0.76 GB, audio 0.53 GB. Converted (limit 1 GB GDI): disc tree 827 MiB.
- `convert_textures.py`: SVR -> pvrtex VQ `.DT` (`converted/tex/<sha1>.dt`, `converted/textures.csv`). 4 PVR 8bpp palettes max, so VQ instead of palettes.
- `build_dc_afs.py`: rebuilds `one.` containers with .svr leaves replaced by .dt (same names), English only, DCZ1 = {'DCZ1', u32 raw, u32 zsize, u32 0, raw deflate} when smaller.
- `convert_audio.py`: 48 kHz ADX -> 32 kHz ADX v4 with loops rescaled; 24 kHz and AIX copied.
- `convert_movies.py`: SFD demux -> 320x176 MPEG-1 260 kbps GOP 30 no B-frames + 22,050 Hz ADX.

## How the game addresses AFS entries (from decomp)
- `OnePs2Afs_InitAndWait` (0x00504D20) loads the CRI ADXF partition `\PS2ROOT\ONEPS2.AFS` as ptid 0; files are then opened by **file id = AFS index**.
- Platform FS callback table installed by `PS2Skeleton_vfunc08` (0x004FF4D0) via `func_000E3D60`: f[0] open-by-name -> `ADXF_Open(name)` (disc ISO FS), f[2] open-by-id -> `ADXF_OpenAfs(0, id)`, f[10] exists-check -> `GetFileIdByPath`. **This table is the Dreamcast FS plug-in point** — implement the same callbacks over GD-ROM instead of editing callers.
- `GetFileIdByPath` (0x004DEE60): table `{char*;int}` at 0x00811DA0, 1,021 `load_etc/*` paths -> ids 1842..2862. Dump: `tools/afs_pathmap.py SLUS_218.46 afs_pathmap.csv afs_langremap.csv`.
- `func_000FE1E0`: per-language id remap (6 language codes, 2,570 pairs). Explains duplicated entries (e.g. `sonic_always.one` at 735/1254/1773). Base ids not in either table are numeric constants in code.
- Manifest `metadata` carries `logical_path=` and `langN_of=<base id>`.
- `.nut` = compiled Squirrel bytecode (`FA FA 'RIQS'`), verified; game scripts (`clOneFileSp` etc. bindings).

## Audio (`tools/audio_inventory.py` -> `audio_inventory.csv`, needs vgmstream-cli built at ~/src/vgmstream)
258 files, 0 errors, 9,669 s total. 195 × 24 kHz mono (voice/SFX), 54 × 48 kHz stereo, 9 AIX 48 kHz with two stereo layers (`S2[L2L2]`, stage music). 48 have loop points (in CSV). All CRI ADX 4-bit ADPCM, so the size matches AICA 4-bit ADPCM; no size win from format change alone.

## Movies (`tools/sfd_inventory.py` -> `sfd_inventory.csv`)
58 SFD, 4,194 s, 1.57 GB. Every file: MPEG-1 program stream; video 0xE0 MPEG-1 512×360 @30 (2 files @29.97); audio 0xC0 stereo 48 kHz ADX; 0xBB/0xBE/0xBF Sofdec system/padding/private. This matches the Sofdec v1 layout `sfd-muxer` supports. Budget: movies must shrink to roughly 250–300 MB, and the SH-4 must decode them in real time (lower bitrate, possibly lower resolution; decision pending profiling).
