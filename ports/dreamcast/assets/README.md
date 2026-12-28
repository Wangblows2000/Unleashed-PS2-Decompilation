# Asset extraction and conversion

Source: complete disc copy at `~/Desktop/game` (the copy in `unleashedps2/PS2ROOT` is incomplete).
`make gdi` runs every stage below; stamps are in `build/stamps/`: extract, textures, svrindex, buttons, vmutext, t4plan,
ramplan, aica, audio, movies, afs, ovl.

## Formats
- `ONEPS2.AFS`: CRI AFS, 4,783 entries, name table present but all zero. Every entry is a Sonic Team `one.` container:
  `"one."`, u32 count, count × {char name[56]; u32 offset; u32 size}, offsets relative to the container; containers nest.
  Raw entries kept untouched in `extracted/oneps2/raw/NNNN_<first-file-name>`; recursive contents in `unpacked/`. 240,883 nested files.
- Disc: `PS2ROOT/ADX` (249 ADX + 9 AIX: 195 files are 24 kHz mono, 63 are 48 kHz with 2 or 3 channels; `audio_inventory.csv`), `PS2ROOT/PS2_MOV` (58 SFD, 1.57 GB, MPEG-PS pack header).
- Per-format counts/bytes: `format_summary.csv`. Confidence column: `verified` = header checked; `tentative` = signature known but layout not yet parsed; `unknown` = needs investigation.

## Open identification work
`som` (sig `OPT\x01`), `nut` (`fafa5249`), `fco`/`fte` (u32 4), `nep`, `mop`, `set`, `dat` (`ps2_`, `sgnt`), `spac` (134,847 tiny `.bin`), `mmd`, `wap/wcb/wic/wgc`.

## Conversion
- `build_dc_afs.py` rebuilds `ONEPS2.AFS` with the same ids: `one.` containers, English only (language ids alias the English
  entry), entries compressed with the LZ codec (`dczcodec.py`, `dclz.c`; docs/GDROM.md). Converter plugins rewrite leaves:
  textures (`pvrtex/`, smaller non-UI textures, VQ/paletted native formats), button prompts (`buttons/`), VMU wording
  (`vmutext/`), models as strips (`sno/`), sound banks (`src/aica/tools/`).
- `afs_grid.py` and `assets/afs_order.txt` / `afs_grid.txt` fix the order of the entries on the disc.
- Audio: `src/aica/tools/aica_convert.py` (sound banks and ADX/AIX streams to AICA formats, docs/AICA.md).
- Movies: `convert_movies.py` to MPEG-1 320x176 (docs/MOVIE.md); `make_dummy_movies.py` for discs without movies.
- Checks: `check_manifest.py`, `check_langalias.py`, `check_afs_buttons.py`, `test_svr_ct16.py`, `test_make_gdi.py`.
  Size: `disc_budget.py`, `dist_size.py`; the GDI cap is 1 GiB.

## How the game addresses AFS entries (from decomp)
- `OnePs2Afs_InitAndWait` (0x00504D20) loads the CRI ADXF partition `\PS2ROOT\ONEPS2.AFS` as ptid 0; files are then opened by **file id = AFS index**.
- Platform FS callback table installed by `PS2Skeleton_vfunc08` (0x004FF4D0) via `func_000E3D60`: f[0] open-by-name -> `ADXF_Open(name)` (disc ISO FS), f[2] open-by-id -> `ADXF_OpenAfs(0, id)`, f[10] exists-check -> `GetFileIdByPath`. **This table is the Dreamcast FS plug-in point** — implement the same callbacks over GD-ROM instead of editing callers.
- `GetFileIdByPath` (0x004DEE60): table `{char*;int}` at 0x00811DA0, 1,021 `load_etc/*` paths -> ids 1842..2862. Dump: `tools/afs_pathmap.py SLUS_218.46 afs_pathmap.csv afs_langremap.csv`.
- `func_000FE1E0`: per-language id remap (6 language codes, 2,570 pairs). Explains duplicated entries (e.g. `sonic_always.one` at 735/1254/1773). Base ids not in either table are numeric constants in code.
- Manifest `metadata` carries `logical_path=` and `langN_of=<base id>`.
- `.nut` = compiled Squirrel bytecode (`FA FA 'RIQS'`), verified; game scripts (`clOneFileSp` etc. bindings).

---

## Original extraction and conversion requirements (moved from repo/CLAUDE.md, 2026-12-09)

This is the full original requirements text, still binding when working on assets.

ORIGINAL GAME ASSET EXTRACTION AND CONVERSION

The PS2 version uses:
- CRI ADX audio files.
- CRI Sofdec SFD MPEG movie files.
- A primary archive named oneps2.afs, which contains most of the other game data and assets.

These files are essential to the port. Systematically inspect, extract, catalogue, understand and reuse their contents.

Do not assume that extracting files is sufficient. Determine what each asset does, how the original game references it, what format it uses and how the Dreamcast port should load it.

Tool recommendations

Use the following tools where appropriate. Prefer command-line tools that can be automated and integrated into reproducible extraction scripts.

1. CRI AFS archive extraction

Recommended first choice:
https://github.com/soyjxck/cri-afs

Python package:
cri-afs

Install and inspect its available commands and capabilities. It supports AFS archive inspection, extraction and packing.

Useful operations include:
- Inspecting oneps2.afs.
- Listing archive entries.
- Extracting all entries.
- Preserving entry indices and available filenames.
- Identifying file offsets, sizes and archive metadata.
- Inspecting the archive's internal filename table where present.

Example commands, subject to the installed version's CLI:

    pip install cri-afs
    cri-afs info oneps2.afs
    cri-afs extract oneps2.afs --out ports/dreamcast/assets/extracted/oneps2/

Alternative:
VGMToolbox
https://sourceforge.net/projects/vgmtoolbox/

Use its archive extraction functionality if the primary tool cannot correctly process this archive or specific entries.

Do not assume every AFS archive is identical. Validate the extracted contents against the original archive's entry table and file sizes.

2. ADX audio inspection and conversion

Recommended:
vgmstream
https://github.com/vgmstream/vgmstream

Use vgmstream-cli to:
- Inspect ADX metadata.
- Identify channels and sample rates.
- Decode ADX files for listening and analysis.
- Convert audio into intermediate WAV files.
- Check loop information.
- Identify unusual or unsupported ADX variants.

Example:

    vgmstream-cli -m input.adx
    vgmstream-cli -o output.wav input.adx

Preserve the original ADX files. Do not discard them after conversion.

Inspect loop points, sample rates, channel counts, playback duration, volume behaviour and other metadata. Preserve this information when creating Dreamcast-compatible audio assets.

Determine the most suitable native AICA playback format and implementation. Convert audio only when required.

Do not assume that ordinary WAV conversion automatically preserves loop behaviour or that the Dreamcast can play every original ADX file natively.

If the original ADX data can be used through a suitable native implementation without unnecessary conversion, investigate that option first.

Otherwise, convert to an appropriate Dreamcast-supported format, such as a suitable PCM or AICA-compatible ADPCM representation, while preserving playback behaviour and quality as closely as possible.

Test music, sound effects, dialogue and looping audio in the actual game.

3. SFD Sofdec movie extraction

SFD files contain Sofdec video and associated audio streams. Treat them as containers requiring proper inspection and demultiplexing, not as ordinary standalone MPEG files.

Recommended tools:

SFD Muxer:
https://pypi.org/project/sfd-muxer/

This tool supports demultiplexing certain Sofdec v1 files into MPEG-1 video and ADX audio streams.

Example:

    pip install sfd-muxer
    sfd-muxer demux input.sfd --video output.m1v --audio output.sfa

Important: this tool documents a specific format scope, including one MPEG-1 video stream and one stereo ADX audio stream. Do not assume every SFD in Sonic Unleashed uses exactly that layout.

Alternative:
SofdecVideoTools
https://github.com/Firebow59/SofdecVideoTools

Use SFDExtractor to inspect and extract supported SFD files. Its creator tools may also be useful when investigating movie reconstruction.

Additional option:
VGMToolbox
https://sourceforge.net/projects/vgmtoolbox/

Investigate its video demultiplexer and SFD-related capabilities.

Use FFmpeg:
https://ffmpeg.org/

for inspecting, decoding and converting extracted video and audio streams where appropriate. Do not assume FFmpeg alone can correctly demultiplex every SFD variant.

For each movie:
- Identify its Sofdec version and internal stream layout.
- Extract video and audio separately without losing original data.
- Preserve the original extracted streams.
- Record resolution, frame rate, duration, audio properties and other relevant metadata.
- Verify audio/video synchronisation.
- Identify whether the movie can be reused directly or requires conversion.
- Determine whether the Dreamcast playback implementation can support the original movie format.

Dreamcast movie playback

Investigate native Dreamcast-compatible Sofdec playback and available development tools before deciding to transcode every movie.

If original SFD files can be played correctly through a suitable native Dreamcast implementation, prefer retaining them.

If the PS2 SFD variant is incompatible with the intended Dreamcast playback system, convert it using a reproducible pipeline while preserving the original video and audio quality as closely as Dreamcast hardware allows.

Account for the Dreamcast's limited CPU resources. MPEG decoding, audio playback and synchronisation must be practical on SH-4.

Do not simply replace cutscenes with static images, remove movies or leave nonfunctional placeholders to simplify the port.

Preserve original cutscene ordering, triggers, timing, audio and game transitions.

4. Asset identification and cataloguing

Do not assume file extensions accurately identify every archive entry.

Inspect file signatures, headers, sizes and internal structures. Identify formats by their actual contents.

Create an automated asset inventory that records:
- Original archive entry index.
- Original filename, if available.
- Extracted filename.
- File size.
- Detected format and signature.
- Asset category.
- Relevant metadata.
- Extraction status.
- Conversion status.
- Destination path in the Dreamcast project.
- Any unresolved identification issues.

Identify and categorise all available assets, including:
- Textures and images.
- Models and geometry.
- Animation data.
- Level and stage data.
- Collision data.
- Character and enemy resources.
- UI graphics and fonts.
- Sound effects.
- Music.
- Voice and dialogue.
- Cutscenes.
- Configuration and game data.
- Scripts and other supporting files.

Investigate unknown formats rather than ignoring them.

When a format is not supported by an existing tool, inspect its structure, search for existing format documentation or extraction implementations, and develop a small purpose-built parser if necessary.

Do not invent format specifications. Validate any parser against multiple archive entries and known file signatures.

5. Original asset preservation

The extracted PS2 assets are the authoritative source material.

- Preserve untouched originals.
- Never overwrite original extracted files with converted versions.
- Keep converted assets in separate directories.
- Retain original names and archive indices in the inventory.
- Maintain mappings between original assets and their Dreamcast equivalents.
- Avoid unnecessary recompression or quality loss.
- Preserve transparency, palettes, animation, looping and other metadata.
- Do not silently substitute unrelated assets.

Use deterministic scripts so the asset extraction and conversion process can be repeated.

Do not manually perform hundreds of repetitive conversions when a reliable batch process can be written.

6. Asset integration

Determine how original game code locates, loads and interprets these assets.

Preserve original resource identifiers, naming conventions, references and loading relationships wherever possible.

Adapt the resource-loading layer to Dreamcast storage and memory constraints without unnecessarily changing the original game-facing interfaces.

Avoid introducing broken references, mismatched asset IDs, incorrect file ordering or inconsistent resource lifetimes.

Verify that extracted and converted assets are actually used by the game.

Maintain a clear mapping between original assets and the assets loaded by the Dreamcast build.

7. Asset extraction deliverables

Maintain:

ports/dreamcast/assets/README.md
Asset extraction, format identification and conversion instructions.

ports/dreamcast/assets/manifest.csv
Machine-readable inventory and mapping of original assets to extracted and converted files.

ports/dreamcast/assets/tools/
Small project-specific extraction, inspection and conversion scripts where appropriate.

ports/dreamcast/assets/extracted/
Untouched extracted source assets. Keep these out of public Git commits if they contain copyrighted game data.

ports/dreamcast/assets/converted/
Dreamcast-ready converted assets, also excluded from public Git commits unless explicitly authorised.

Do not commit proprietary game assets, extracted copyrighted material or large intermediate asset collections to the public repository.
