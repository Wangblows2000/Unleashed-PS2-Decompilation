# Build pipeline performance and disc size (build stream)

Host: ThinkPad T430, i5-3210M (2C/4T), 7.6 GB RAM, **7200 rpm HDD** (Hitachi HTS725050A7E630: seeks and bulk writes
dominate the I/O-bound stages), /tmp = tmpfs (3.8 GB). The machine was shared with other agents (load average 2-24
during these runs, column `load1`), so wall times carry large noise; CPU seconds are the stable figure. Raw rows:
`build-assets/timings.tsv` (`assets/tools/stagetime.py`: wall, user, sys, peak RSS of the largest child, block I/O).
Measured 2026-12-07/08 in `build-assets/` copies, never in `build/`. Heavy runs go through `tools/memguard.sh`.

## Stage timings

| Stage (Makefile) | Reruns when | Before | After | Notes |
|---|---|---|---|---|
| extract (`afs_extract.py`) | script change | not completed (run killed by the 2026-12-07 freeze at 3,540/4,783 entries, 2.4 GB written) | same | one-time; writes ~4.4 GB |
| textures (`convert_textures.py`) | script / svr.py change | **995 s wall, 15 s CPU, 944 MB read** for a no-op (re-hashes 35k SVRs) | **15.8 s wall, 1.1 CPU-s, 6 MB read** (index built once: 1,248 s, IO-bound) | SHA-1 index `converted/svr_index.tsv`, valid while `extracted/oneps2/one_tree.csv` is unchanged (`--rescan` forces). Full conversion ~0.12 CPU-s per texture (tex_probe: 199 in 23 CPU-s) = ~18 CPU-min for 9,153 |
| afs (`build_dc_afs.py`) | script / textures change | 228 s wall, 118 s CPU, 1 thread | 95 s cold (4 jobs), **67 s warm** (I/O: 862 MB raw read) | output byte-identical (cmp); per-entry cache `converted/afs_cache/` |
| afs, `--encoder 7z --dedupe` | flag change | - | **cold cache: 490.6 s wall, 793 CPU-s (`--jobs 2`), peak RSS 44 MB**; warm cache as zlib (entries cached per encoder); output 331.7 MB vs 348.7 MB zlib (-17.0 MB, -4.9 %) | 7-Zip `-mx9`: ~7.6x zlib CPU; `-mpass=15` measured 11x more CPU again for 0.2 % and dropped |
| audio (`convert_audio.py`) | script change | - | no-op 9 s (0.1 CPU-s); full 503 s wall, 270 CPU-s, 424 MiB peak (54 ADX + 9 AIX re-encoded) | default mode verified a no-op on the lead's tree (no inode changed, audio.csv identical) |
| movies (`convert_movies.py`) | final build only | - | M0_06 (181 s of video): 88 s wall, 47 CPU-s, 159 MiB | ~0.26 CPU-s per video second: ~18 CPU-min for all 4,194 s |
| PSDATA (`make_psdata.py`) | SLUS change | 0.5 s | same | byte-identical to build/psdata.bin |
| gamelink (lead) | sources | lead: 19 s platform change, 2-3 min translator inputs | - | report.txt of the last full run: g++ 881 s, mwabi 392 s, **sh-elf-nm 346 s over 38,835 calls**, objcopy 127 s, argmask 56 s (CPU-s summed over workers). The 51-min `-fno-weak` build was swap thrash (5 min CPU), not a baseline |
| GDI disc tree (`rm -rf disc_dev && cp -al`) | every `make gdi` | 0.04 s | removed (data read in place) | |
| GDI packaging (`make_gdi.py`) | every `make gdi` (`assets` was .PHONY) | **30-33 s wall**, 3.3 CPU-s, 761 MB written | **0.3-0.6 s** when only 1ST_READ.BIN changed (13 MB written), 0.6 s with no change; full write 26-53 s (first build / data change) | see below |
| GDI validation (`validate_gdi.py`) | every `make gdi` | 5.2 s (first/last MiB of 260 files) | 0.3-1.7 s | structure, extents, first/last 64 KiB, full 1ST_READ.BIN; `--full` = every byte (dist) |

### GDI packaging (tools/make_gdi.py)
- Root cause of the 30 s: every build copied the whole data tree into tmpfs `/tmp` (shutil.copy2: different device, so
  the hard-link path never applied; ~770 MB of RAM), then xorriso wrote a fresh ~770 MB track 3 on the HDD.
- Now: a deterministic ISO9660 writer (fixed timestamps, makeip `-d`, sorted names, L/M path tables, no Joliet: the
  game's `dc_disc.c` and the boot ROM read the primary directory) reads files in place from `assets/converted/disc`
  (`--exclude PS2_MOV` for dev images). `OUT/.make_gdi_state.json.track03.bin` records each extent (LBA, size, source
  size/mtime/inode, SHA-1 of 1ST_READ.BIN). A rerun rewrites only differing metadata sectors and changed extents and
  zero-fills freed sectors. The state file is deleted before the track is touched and rewritten after, so an
  interrupted run forces a full write. File order: ADX tree, PSDATA.BIN, ONEPS2.AFS (most often rebuilt),
  1ST_READ.BIN, so a boot-file change never moves data.
- `--layout end` (default, as before: 1ST_READ.BIN at LBA 549000-n, track03.bin = the whole 1,032,499,200-byte area,
  sparse) or `--layout compact` (track ends after 1ST_READ.BIN: image size = data size; the distributable form).
- Proof: `assets/tools/test_make_gdi.py` (both layouts: boot grow/shrink, same-size rewrite, file grow, add/remove,
  AFS shrink, exclude; in-place layout switch checked separately): every incremental image is byte-identical to a
  from-scratch build, `validate_gdi --full` passes, two fresh builds are identical: PASS. Real image: change the boot
  file and change it back gives the original SHA-1 (ae54faf6...). isoinfo (independent parser, `-N 45000`) lists the
  same 261 files and sizes as the old xorriso image and extracts identical 1ST_READ.BIN and DAY.AIX. flycast (emulator,
  RAM32, 1,800 fields, snapshot ELF 789e04e6): old xorriso image, new `end` image, new `compact` image and the
  deduplicated-AFS image give byte-identical serial logs (358 lines: disc ok, AFS 4783 files, id 0/1842 reads, psmem
  path table, "entering original main", SIFRPC tallies). The lead's 2026-12-07 23:47 build used the new tools.
  7z AFS image (`compact`, 744.1 MB, `validate --full` OK, 84.9 s full write): every serial line except the
  watchdog PC samples (timing-dependent: inflate time follows the stream) is identical (230/230 lines), and the
  heap high-water mark before psmem init is 4 KiB lower (two `sbrk` diagnostics), psmem free figure unchanged.

## Disc size

The old validator's "985.9 MiB of 1024 MiB" is the `end`-layout track file (the whole high-density area), not data.
Data on the disc (validator "used"): 770.5 MB for the current dev image (13.2 MB SQCHECK ELF; 7.5 MB without).
Category inventory: `assets/tools/disc_budget.py DISC --boot 1ST_READ.BIN [--replace REL=PATH]` (sector-rounded MB =
10^6 bytes; cap 700,000,000 bytes, the stricter reading of "700 MB").

| Item | Now | After implemented steps | Step (owner, status) |
|---|---|---|---|
| ONEPS2.AFS | 358.1 | **331.7** | `--dedupe`: 204 identical entries share an extent, -9.3 MB (afs_equiv: 4,783 ids identical through dc_inflate; flycast serial identical). `--encoder 7z`: -17.0 MB more (7-Zip DEFLATE `-mx9`, same raw-DEFLATE stream, decoded by the unchanged dc_inflate.c; afs_equiv: 4,783 ids, 1,482.3 MB decoded, 0 mismatches; flycast: every non-watchdog serial line identical, see below) |
| music ADX (54, 32 kHz stereo) | 269.4 | 269.4 | already 48 -> 32 kHz |
| stage music AIX (9, 2 layers) | 115.1 | **77.1** | `--aix-rate 32000`: same policy as the ADX music. SNR vs the resampled original 26.1-32.2 dB (DAY 26.1, SEA 28.1, PTR 30.7, LAST1RUN 32.2; ADX music policy: 29.0 dB on PTR_DAY); segment boundaries and loop points rescaled exactly (vgmstream: rate 32000, 3 ch, loop 579287..4803293 for DAY). Not yet heard in-game (game audio not wired, F2/F3) |
| voice/SFX ADX (195, 24 kHz mono) | 10.7 | 10.7 | |
| PSDATA.BIN | 3.8 | 3.8 | |
| 1ST_READ.BIN | 13.2 | 7.5-13.2 | build flags (lead) |
| movie video (58 M1V, 320x176, 260 kbps) | 119.9 | 119.9 | final only |
| movie audio (58 ADX, 22,050 Hz stereo) | 104.1 | 104.1 | final only |
| **dev image data** | **772.4** | **708.1** | |
| **final image data** | **996.4** | **932.1** | cap 700: margin -232.1 MB |

No free lossless channel savings: `audio_probe.py` found no dual-mono file among 258 (side/mid > -50 dB everywhere), and
no duplicate audio or movie files. Band energy above 16 kHz: ADX music median -38.4 dB, AIX median -28.7 dB.

### Measured options for the remaining gap (owners decide)

| Option | Saving | Quality / cost (measured) | Owner |
|---|---|---|---|
| VQ `.DT` textures in the AFS (`DC_AFS_TEX=dt`, bound via `dc_gs_pvr_bind_dt`) | **-110 MB** AFS (348.7 -> 238.8 MB with `--dedupe`; SVR leaves 487.2 -> 160.0 MB before DEFLATE); measured with `build_dc_afs.py` on staged `.DT` files, 905 s at `--jobs 1` | VQ PSNR vs SVR on 199 textures: RGB median 40.4 dB, p10 29.7, p1 25.9, min 22.7; alpha median 37.2, min 25.4. Also 1/4 the VRAM of PAL8. pvrtex output deterministic (199/199 identical) | PVR + lead (loader binding) |
| LZMA instead of DEFLATE for AFS entries | ~-19 % of the AFS (sample of 222 entries: xz 81.1 %, zstd 89.4 %, 7z-DEFLATE 95.2 % of zlib-9) | lossless; needs an LZMA decoder in cri_adxf_dc.c and SH-4 decode-speed measurement against GD-ROM read speed (hardware) | GD-ROM |
| AICA 4-bit ADPCM instead of CRI ADX for music / movie audio | -11.1 % of that audio (4.0 vs 4.5 bits/sample): ~-50 MB over music, AIX and movie audio | SNR at the same rate, 20 s excerpts: AICA 26.4 / 27.4 / 23.2 / 24.7 dB vs ADX 30.4 / 30.6 / 26.6 / 29.2 dB (PTR_DAY, EGG, VOCAL, a voice line): ~4 dB worse. Decode moves from SH-4 to AICA hardware, but replaces the retained CRI ADX decoder | AICA + lead |
| music 32 -> 24 kHz | ~-86 MB (25 % of ADX+AIX) | drops the 12-16 kHz band (median energy above 11 kHz: -30 dB ADX, -22 dB AIX) | lead / user |
| movies | 224 MB total | video already 260 kbps 320x176; movie audio is 46 % of it | build (format), lead |

### Plan to < 700 MB (final image, cap 700,000,000 bytes)

Running total, each step measured above (MB, final image incl. movies):

| Step | Saving | Total | Owner / status |
|---|---|---|---|
| baseline (2026-12-07 tree) | - | 996.4 | |
| AFS `--dedupe` + AIX `--aix-rate 32000` | -47.3 | **949.1** | build, implemented (`integration_size.patch`), verified (afs_equiv, flycast) |
| AFS `--encoder 7z` | -17.0 | **932.1** | build, implemented, verified; costs 793 CPU-s (490.6 s wall at `--jobs 2`) CPU on a cold cache only |
| VQ `.DT` textures in the AFS | ~-104.5 (-110 with zlib) | ~827.6 | PVR (converter plugin via `--plugin`) + lead (loader binding) |
| LZMA AFS entries | ~-33.5 (xz is 81.1 % of zlib-9, 7z-DEFLATE 95.2 %) | ~794.1 | GD-ROM (decoder) + build (encoder flag); needs SH-4 decode-speed check |
| AICA ADPCM for music, AIX and movie audio | ~-50.0 (11.1 % of 450.6 MB) | ~744.1 | AICA + lead; ~4 dB SNR loss, replaces the retained CRI ADX decoder |
| music ADX at 24 kHz (after AICA) | ~-60 (25 % of 239.5 MB) | ~684 | user decision: drops the 12-16 kHz band |

The measured steps that keep full audio bandwidth reach ~744 MB at best, 44 MB over the cap. Reaching < 700 MB
needs either the 24 kHz music step (~684 MB, the user's call because it is audible) or a reduction in the AFS model
and stage data below (not measured yet). Movies stay as they are (224 MB, video already 260 kbps). Boot without the
SQCHECK ELF saves another 5.7 MB (lead).

Remaining targets in the build area (models, stages, other data), uncompressed leaf bytes in the AFS:
svr 487.2 MB (textures, PVR), sno 212.8, dat 78.8, nep 51.8, som 34.8, sncp 30.2, hkx 20.8, nut 10.3. No reduction
there yet: each needs proof of which bytes the retained decomp parser reads before anything is stripped or re-laid
out, and must hook in through `--plugin` (below).

## Pipeline: build-time conversion, coverage and caching

All conversion happens at build time; the SH-4 only inflates DCZ1 (DEFLATE) entries, which is the loader's
existing path. `build_dc_afs.py` stages, each cached on content so changing one converter reruns only its own
assets:

1. leaf converters: `--plugin FILE.py` registers `CONVERTERS = {'.ext': ('tag', fn(bytes, name) -> bytes | None)}`.
   Output cached per leaf at `converted/leaf_cache/<tag>/<sha1(leaf)>`. Bumping the tag (converter version)
   invalidates only that class. `None` keeps the original leaf (counted as missed).
2. container rebuild + compression: cached per entry at `converted/afs_cache/<sha1(tag + rebuilt bytes)>.z`, so an
   unchanged entry is never recompressed, whatever changed elsewhere.
3. coverage: `converted/afs_coverage.csv` per leaf class (leaves found, converted, bytes in/out, converter), and
   a summary line in the build log. Audio coverage is in `converted/audio.csv`, movies in `converted/movies.csv`, and
   `manifest_conversions.py` folds all of them into `manifest.csv` (`conversion_status`, `dc_destination`).

Textures (`convert_textures.py`) keep their own SHA-1 index (`converted/svr_index.tsv`), so a no-op is 15.8 s.
