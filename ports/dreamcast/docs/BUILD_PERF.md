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
| textures (`convert_textures.py`) | script / svr.py change | **995 s wall, 15 s CPU, 944 MB read** for a no-op (re-hashes 35k SVRs) | **15.8 s wall, 1.1 CPU-s, 6 MB read** (index built once: 1,248 s, IO-bound) | SHA-1 index `converted/svr_index.tsv`, valid while `extracted/oneps2/one_tree.csv` is unchanged (`--rescan` forces). Full conversion ~0.12 CPU-s per texture (tex_probe: 199 in 23 CPU-s) = ~18 CPU-min for 9,153. svr.py CT16 fix (2026-12-08): `svr.DECODE_VERSION` reconverts only pf 8: 2,953 textures, 577 s wall, 503 CPU-s at `--jobs 2`, 6,200 pf 9 cached |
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
- Donor pool (2026-12-13): the lead moves build/gdi to build-snap every build, so every make_gdi was a full write
  (b51 45 s, b53 50 s of saturated HDD). `tools/gdi_retire.sh DIR...` moves old images into `build-gdipool/` (newest 4
  kept); a make_gdi without a usable track in OUT takes the pool image whose extents hold the most new bytes (at
  least 50%), by rename, and updates it incrementally (b50 incremental: 156 MB in 14.6 s). State v2 records the
  track's identity (inode, device, mtime, size): a track changed, copied or hard-linked (nlink > 1) is never trusted or
  written in place; images open in a process (/proc fd + maps) are skipped; a full write goes to a new inode.
  Retire old images with gdi_retire.sh instead of `rm -rf`. test_make_gdi.py pool cases: PASS.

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
| AFS `--leaf-share 65536` (DCZ2) | -129.9 | **802.2** | build, implemented and verified (afs_equiv, host + DC reader tests, game boot A/B below); needs `dcz2_adxf.patch` (GD-ROM) before `integration_leafshare.patch` (lead) |
| VQ `.DT` textures in the AFS | ~-55 (estimate: the -104.5 shrinks because shared textures are already stored once) | ~747 | PVR (converter plugin via `--plugin`) + lead (loader binding) |
| LZMA AFS entries | ~-22 (estimate, 15 % of the AFS) | ~725 | GD-ROM (decoder) + build (encoder flag); needs SH-4 decode-speed check |
| `--leaf-share 16384` instead of 65536 | ~-35 (estimate from the probe) | ~690 | build; costs more seeks (p99 13 extra spans per entry instead of 5) |
| or AICA ADPCM for music, AIX and movie audio | ~-50.0 (11.1 % of 450.6 MB) | ~675 | AICA + lead; ~4 dB SNR loss, replaces the retained CRI ADX decoder |

With leaf sharing, the path to < 700 MB no longer needs lower music rates: DT textures + LZMA + either the smaller
leaf-share threshold or AICA ADPCM (estimates; each step is measured once its owner lands it). 24 kHz music is not
taken (coordinator 2026-12-08: audible loss). Movies stay as they are (224 MB, video already 260 kbps). Boot without
the SQCHECK ELF saves another 5.7 MB (lead).

## Model, motion and stage data (2026-12-08)

`assets/tools/leaf_survey.py` (per leaf type, stored entries only) and `leaf_dedupe_probe.py` (cross-entry sharing):

| Type | Leaves | Raw MB | zlib of distinct content MB | Raw MB that repeats another entry's leaf |
|---|---|---|---|---|
| .svr (textures, PVR) | 15,851 | 483.9 | 87.9 | 262.8 |
| .sno (NN models) | 7,401 | 212.4 | 41.5 | 75.8 |
| .dat (`ps2_` SE banks 76.7 MB raw, `sgnt` paths) | 661 | 78.6 | 10.9 | 64.2 |
| .nep (particles) | 514 | 51.8 | 0.8 | 47.8 |
| .som (motions) | 6,612 | 33.2 | 4.9 | 26.6 |
| .sncp (FAPC UI) | 282 | 30.2 | 2.7 | 14.0 |
| .hkx (Havok) | 1,740 | 20.2 | 7.0 | 6.8 |

**Per-type stripping: not worth it.** The NN model loader `func_00108680` (src/gameplay/p5_func_00108680.cpp) reads
the NSIF header (magic +0, chunk count +8, data offset +0xC, NOF0 offset +0x14), applies every NOF0 relocation to the
data area, then walks the chunks for NSTL (texture list) and NSOB (object) and stops at NSOB or NEND. NSOB is
134.7 of the 136.6 MB of distinct .sno bytes, and its VIF/VU1 packets are consumed on the DC (docs/VU1.md: VIF1 UNPACK
+ translated microcode). The chunks the loader skips (NSNN node names 0.33 MB, NFN0 file name 0.14 MB) sit inside
the relocated area or are too small to matter. The other types are small once compressed (distinct zlib: dat 10.9,
hkx 7.0, som 4.9, sncp 2.7, nep 0.8 MB), so even a 30 % strip would save < 8 MB. They also lack a cited reader
proof, and the `ps2_` SE banks belong to the AICA stream. Nothing was stripped.

**Leaf sharing: about -136 MB, bytes unchanged.** The same leaf (with its container pad) repeats across stored entries
(day/night and per-act variants, per-stage SE banks, shared motion packs): 190 MB of zlib output. `build_dc_afs.py
--leaf-share MIN` stores each such leaf once (format in the script docstring: 'DCZ2' segment list). The game still
gets exactly the original container bytes from the same id, size and calls. Only the platform reader changes: it
inflates segments in disc order straight into the caller's buffer (`assets/tools/dcz2_adxf.patch` for
src/platform/cri_adxf_dc.c, GD-ROM owner, +~150 lines; no extra RAM beyond a header buffer up to 6 KB).
Leaves are grouped by the exact set of entries that hold them. MIN is the minimum group size (compressed bytes saved
per extra disc read; from the probe):

| MIN (group zlib) | saving (probe, zlib-6) | extra spans per entry: median / p90 / p99 / max |
|---|---|---|
| 16 KiB | -175.5 MB | 0 / 3 / 13 / 18 |
| **64 KiB (chosen)** | -134.3 MB | 0 / 1 / 5 / 8 |
| 256 KiB | -63.8 MB | 0 / 0 / 1 / 2 |

Measured at 64 KiB:

| AFS | Size | Build (cold, `--jobs 2`) | Check |
|---|---|---|---|
| zlib `--dedupe` (reference) | 348.7 MB | - | - |
| zlib `--leaf-share 65536` | **212.5 MB (-136.2)** | 122 s wall | afs_equiv OK: 4,783 ids, 4,200 DCZ1 + 583 DCZ2, 0 mismatches |
| 7z `--dedupe` (current pipeline) | 331.7 MB | 491 s | afs_equiv OK |
| 7z `--leaf-share 65536` | **201.8 MB (-129.9)** | 526 s wall, 346 CPU-s (load average 17.6) | afs_equiv OK: 4,783 ids, 0 mismatches |

190 groups, 433 DCZ2 entries, max 364 segments (5,840-byte header), 38 MB of shared streams.

Reader checks (`assets/tools/dcz2_adxf.patch` applied to copies of the current file):
- Host: `tests/gdrom/host_adxf.c` against the patched file gives the reference CRC list
  (build-gdrom/afs_crc_host.txt) for all 4,783 ids, both on the DCZ2 AFS and on the lead's DCZ1 AFS (no regression).
  That covers whole reads, partial reads through zcache, Stop rules and the EOF read.
- Dreamcast: `assets/tools/dcz2_dctest.c` is a KOS ELF using the async ring + G1 DMA + worker path on a GDI holding both
  AFS files, in the emulator. It checks 15 worst-case DCZ2 ids (most spans, multi-sector headers, repeated leaves)
  and 51 consecutive stage ids (2895-2955). All 66 are byte-equal to the DCZ1 copy, and all 66 CRCs match the host
  reference. `kos-cc -Wall -Werror` is clean.

- Game boot A/B: one game ELF links the lead's current objects (`build-assets/game.mk`, a copy of the former tests/gdrom/game.mk
  with the patched reader, current build/ objects, `wide_ind.o` regenerated) and boots RAM32 for 1,800 fields on two
  images that differ only in ONEPS2.AFS (7z `--dedupe` vs 7z `--leaf-share 65536`). Both runs give 581 serial lines,
  and every non-watchdog line is identical, up to the known TEMP heap exhaustion. The 10 boot files
  (3 4198 1 4199 1842 4723 4217 4229 12 4218) are all DCZ1 in the leaf-shared AFS. So in-game this proves that the
  patched reader and the shared AFS change nothing on the DCZ1 path. The DCZ2 path in-game runs once the game loads
  stage data; until then it is covered by the DC test ELF and the host test above.

Load time, same ids from each AFS (emulator; the model row uses dc_disc's drive model with ASSUMED real-GD-ROM-like
parameters, 1200 KB/s + 100 ms per non-sequential request, not a measurement):

| Set | Emulator drive DCZ1 -> DCZ2 | Drive model DCZ1 -> DCZ2 |
|---|---|---|
| 51 consecutive stage ids (29.7 MB raw) | 8,029 -> 8,027 ms | 12,624 -> 13,876 ms (+9.9 %) |
| 15 worst-case DCZ2 ids (28.5 MB raw) | 8,277 -> 9,219 ms | 15,349 -> 21,639 ms (+41 %) |

The reader reuses the open's header sector, prefetch or boot read-ahead as the start of the first span. A first
version re-read sector 0 and paid an extra seek per entry: worst-case set 23,212 ms in the model. The extra time is
the inherent cost of one seek per shared group. MIN trades it against size, and real-drive seek cost needs hardware
measurement.

## Button prompts + language fix + leaf sharing (2026-12-08)

`assets/tools/integration_buttons_leafshare.patch` (Makefile + build_dc_afs.py) replaces integration_leafshare.patch
and assets/tools/buttons/integration.patch:
- a buttons stage, with `--plugin buttons/afs_plugin.py` as the last plugin;
- `--leaf-share 65536` (needs dcz2_adxf.patch first);
- the language fix.

**Language fix, checked against the data.** The base ids of afs_langremap.csv hold Japanese data, and the lang-1
targets hold English. For example, the info_text glyph atlas of id 30 is kana/kanji, while its lang-1 id 4224 is
Latin. 506 of the 515 base/English pairs differ (text .svr/.fco/.fte). The old builder stored the bases, so every
language loaded Japanese data. `check_langalias.py` decodes every id func_000FE1E0 can return (bases + all targets,
3,085 ids) and compares them with the original English leaves:
- current AFS: FAIL, 3,031 ids resolve to Japanese data;
- new AFS: PASS, 0 failures, 636 leaves matched as button substitutes.

Counts: before 2,009 stored, 2,570 language-aliased, 204 duplicate-aliased; after 2,008 / 2,570 / 205. The same
number of language aliases, but the English set is now the stored one.

**Sharing uses post-plugin bytes.** Leaves are hashed after the converters run (rebuild), so a substituted leaf can
only share with identical substituted copies.

| Check | Result |
|---|---|
| afs_equiv vs a zlib `--dedupe` reference built with the same plugin and fix | OK, 4,783 ids (4,218 DCZ1 + 565 DCZ2), 0 mismatches |
| `check_afs_buttons.py` (leaves decoded from the built AFS) | 0 PS2-prompt original leaves left; 39 of 141 substitutes stored. The other 102 map rows are leaves of the aliased JP/FR/DE/IT/ES entries |
| tests/buttons/check_buttons.py on the AFS-extracted leaves | ALL PASS, 264 prompts |
| AFS (7z, leaf-share 65536, buttons, fix) | **200.3 MB** (189 groups, 430 DCZ2 entries) vs 201.8 without buttons/fix, 331.7 current |
| AFS stage build, `--jobs 2` | uncached (empty converted/) 731.5 s wall, 763 CPU-s; cached 72.5 s wall, 51 CPU-s; outputs identical |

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

## Game objects: gamelink rebuild cost (2026-12-08)

`assets/tools/gamelink_cache.patch` changes tools/gamelink.py and the Makefile and adds tests/gamelink/test_unit_cache.py.
Apply it from the port root with `patch -p1 < assets/tools/gamelink_cache.patch`. `build-assets/gamelink/make_patch.sh`
regenerates it against the current tree with anchored edits, which fail loudly if an anchor moved. Applying it
rebuilds nothing: objects keyed with the old formula are accepted once and re-keyed (test S12). Tests:
`python3 tests/gamelink/test_unit_cache.py [GAMELINK_PY [MAKEFILE]]` reports 0 failures on the patched tree. On the
unpatched tree it reports 2, the stale mips2c objects after a FLAGS change.

### What re-keyed b4 and b5 (obj/*.o.key mtimes, git diff)

- **b4**: it rebuilt 9,387 of the 9,636 mips2c objects, plus about 20 decomp objects. FPUDETECT was not the cause.
  The cause was the mips2c.py prelude edit (`dc_ee_divf`/`dc_ee_rsqrtf`, the `mips_resolve_w` declaration)
  together with the new wide_indirect.txt. Every mips2c output starts with the prelude, so every unit's text changed.
  FPUDETECT changed build/config.stamp, which only re-ran gamelink (the no-change cost below).
- **b5**: build/mwret.so changed, so every decomp unit re-keyed. That is correct, since they load the plugin.

| Input | Re-keys / re-runs today | Patched |
|---|---|---|
| build/config.stamp (DIAG, WATCH, SQCHECK, FPUDETECT, DBGRING, WDDUMP, PAD) | re-runs gamelink (no-change run, 331-710 s) | not a gamelink input. build/game.stamp holds what gamelink reads: GAME_ROOTS, ASM_C, GAMELINK_BIN2ASM, TRACE, ARGSP |
| GAME_ROOTS | **does not re-run gamelink** (not in config.stamp) | re-runs |
| Makefile edit | re-runs gamelink | no |
| mwret.so bytes | decomp units; mips2c units too whenever they reach the key check | decomp units only |
| xargs.h | its users by mtime, plus every unit that reaches a key check | units that `-include` it or name it |
| common.h, include/ | every unit at its next key check | decomp units |
| mips2c.py prelude edit | every mips2c unit | units whose body uses the edited items (b4 edit: 1,603 of 10,616) |
| FLAGS | decomp units; **mips2c objects stay stale** | every unit |
| a reverted input (plugin, header, flag) | recompile | object store hit, no compile |
| a unit that does not compile | recompiled every run (62-73 per run) | only when its key changes |

### Per-unit compile cost (sh-elf-g++ 15.3 -Os, `ctime.py`, 60 random linked units per class)

| Class | Linked units | CPU mean | p50 / p90 / max | Peak RSS p50 / max |
|---|---|---|---|---|
| mips2c (asm, bin2asm) | 12,290 | 0.56 s | 0.45 / 0.66 / 3.47 s | 46 / 104 MiB |
| decomp, plain | 8,204 | 0.04 s | | 39 MiB |
| decomp, mwabi | 4,739 | 0.05 s | | 39 MiB |

A full rebuild is about 7,450 compiler CPU-s, and 92% of it is mips2c units. A decomp-only rebuild (b5) is about
600 CPU-s of compiles, so the walk, not compiling, sets its wall time.

### Where the wall time goes, and before/after

All runs are in the sandbox `build-assets/glsand`, on one sample: 900 units invalidated (300 mips2c, 600 decomp,
`invalidate.py`, seed 5). `prof_run.py` samples the main thread every 20 ms, and `inflight.py` counts running cc1plus
once a second. Load average was 8-13 (b5 and other agents), so walls are inflated; compare the rows with each other.
The patched outputs (fnptr.c, objs.list, stubs.c, syms.ld) are identical to base. All 863 rebuilt sample objects are
byte-identical to base.

| Run | gamelink wall | Python CPU | children CPU | compiles in flight | main thread |
|---|---|---|---|---|---|
| base | 781.6 s | 198.1 s | 258.7 s | 0.46 (none 63% of the time) | 47.6% waiting for the unit it needs, 22.5% fnptr name set, 19.7% reading objects, 5.7% stat |
| patched, first run (no units.list) | 550.2 s | 104.9 s | 257.6 s | 0.77 | 71.7% waiting |
| patched, warm start, object reads in the main thread | 445.7 s | 103.1 s | 263.6 s | 2.01 | 65.7% reading objects (cold HDD, one at a time) |
| **patched, warm start + worker-side reads** | **228.6 s** | 90.4 s | 266.1 s | **3.56** (4.29 over the compile span) | 36.5% os.stat in nm_all (GIL reacquire behind busy workers), 15.8% waiting |
| no change, base | 331.4 s | 169.6 s | 6.5 s (63 failing units recompiled) | | |
| no change, patched | 120.0 s | 68.0 s | 3.3 s (0 compiles, 62 known failures) | | |
| config.stamp-only change (FPUDETECT etc.) | base: a no-change run | | | | patched: gamelink does not run |

memguard never throttled: gamelink peaked at 357 MiB, and a compiler takes 40-100 MiB.

### What the patch changes

1. **Scoped content key.** Every key covers OBJ_RECIPE, the compiler identity and the command line.
   - Decomp units (`-fplugin=`) add the plugin bytes and the project headers. xargs.h counts only where the unit
     `-include`s it or names it.
   - mips2c units add their body plus the prelude items it references, transitively. Unrecognised prelude items are
     always kept. For each name they `#include`, the key records whether it exists in the project include dirs and
     its content, so a shadowing header still re-keys them.
2. **Object store** `~/.cache/dcport/ocache/<key[:2]>/<key>.o` (one per host since 2026-12-13; was
   build/game/ocache), holding objects as compile_one left them (the walk's in-place symbol fixups run again every
   time). LRU, `GAMELINK_OCACHE_MB` (default 1024, 0 = off). Keys, stamps and the nm / unit-class caches spell paths
   relative to the repo, mwabi outputs carry a content key (`.mwkey`), so a seeded or copied tree (deck.sh DECK_TREE,
   worktrees) hits instead of recompiling (Deck w0: 24,872 compiles, 9,562 mwabi runs, 5,039 s gamelink). Keys of the
   absolute form are migrated once (no compile). `deck.sh store` (also after `deck.sh wait` of a build) copies the
   Deck's new store entries to the laptop when the toolchains match: after a recipe / flag bump, build on the Deck first.
3. **Failure cache** `<obj>.fail`: a unit that does not compile is retried only when its key changes.
4. **Work queue** (`UnitPool`) instead of the 4*JOBS prefetch window. The previous run's linked units
   (`build/game/units.list`) are queued in link order, and a unit the walk asks for jumps the queue. The walk, the
   link order and the build_unit calls are unchanged. `GAMELINK_WARM=0` disables the warm start.
5. Atomic writes of the shared hw/ and ti/ sources (family instances share them across workers).
6. mips2c units depend on rewrite.stamp, and an unchanged translation still goes through the content key, so a FLAGS
   change reaches them.
7. fnptr.c builds its set of pattern names once. Base rebuilt the 20k-name set for each of 26k table entries, about
   70 CPU-s on every run.
8. The worker that built a unit also reads its symbol table and vtable words. The walk uses that result if the object
   is unchanged since (the nm cache's (mtime_ns, size) rule), and otherwise reads the object itself.
- Makefile: the `build/game.stamp` change described in the inputs table. The final link still depends on
  config.stamp.

### JOBS

Keep JOBS=8. The total stays under 1.3 GB against the memguard cap then used (3,500 MiB; a gamelink run is now `tools/memguard.sh 4200 env MEMGUARD_EXCL=gamelink make -j6 gdi`, dcport.slice 6 GiB): gamelink is at most 357 MiB, the
compilers at most 8 x 104 MiB, plus the mips2c workers. Compiles are CPU-bound on 2 cores / 4 threads, and 8 slots
cover the per-unit Python and I/O gaps. Before the work queue, the setting did not matter, because b5 averaged
0.5 compiles in flight and b4 1.2.

### Open

- Prelude scoping assumes mips2c output starts with `mips2c.PRELUDE`. If it does not, the key falls back to the whole
  text, which is safe but slower.
- A recipe-only Makefile edit no longer re-runs gamelink. Bump OBJ_RECIPE or touch build/game.stamp. A new Makefile
  variable that reaches gamelink or mips2c (exported ones included, like TRACE and ARGSP) must be added to GAME_VARS.
  The test covers the current set.
- Fixed with the patch (lead, b7): `defmw.setdefault` iterated a `set` of symbol names, so C1/C2 and D1/D2 picks in
  stubs.c and syms.ld varied with the Python hash seed. It now iterates `sorted(dd)`.
- Main-thread nm_all cost: fixed by the follow-up patch below.

### Follow-up: per-unit work in worker processes (2026-12-27)

c24 on the Deck: 3,168 s for 24,700 units, 13 units/s at best, 1-2.5 for 15 minutes with idle compilers. compile_one's
text rewrites ran in this process's threads, one unit at a time (Python's lock), and over the whole family file for
every instance: 726 MB of text for 6,817 family units (boost_function0_from_fnptr.cpp alone 1.6 MB x 214), about 1 s per MB.

- `in_worker(fn, *a)`: the rewrites and the content key (unit_input), the compiler, nm and objcopy (finish_obj), the
  symbols and vtable words (obj_info), mwabi.py and bin2asm.py run in the mips2c worker processes. The JOBS threads wait.
- A family file that mwabi does not touch keeps its rewritten text in the worker (shared_text): 477 of the 726 MB.
  mwabi's output differs per instance.
- Laptop, 195 units, 36 of them from the three largest family files, 3 jobs: main process 219 -> 11 ms per unit
  (compiled), 217 -> 5 ms (object store); wall with every object in the store 269 -> 107 s. Generated sources, objects,
  keys, symbols and vtable words equal. mwabi.py's own output varies with Python's hash seed (order of inserted
  members): compare with PYTHONHASHSEED=0.

### Follow-up: a link after a change of native C (2026-12-28)

Every new native function changes the tables the translations read. c24's link on the Deck, 3,168 s: argmask twice (240 s each), then all
11,970 units translated again for nearly always the same text. Every output is byte-identical to the old way's.

- argmask.py: static() is what the natives (ARGMASK_FIXED) cannot change, kept in ~/.cache/dcport/argmask/<key>.bin for all trees of the
  host; main() is the rest. The last liveness loop hands a changed value to the predecessors instead of asking each for all its successors
  (two of the minutes). 240 s -> 110 s, 12 s with the kept part.
- No second argmask run: whether every fixed row still has its native is checked before the run (it was found out after it).
- mips2c.track_job records which table rows a unit read; `build/game/m2cdep.pickle` keeps them with the source, the output and a digest of
  the rows. A unit is translated again only when one of its rows changed (test_unit_cache T0-T6).
- `build/game/facts.pickle` (abiwidth.fact): what gamelink asks the source files (prototypes, 64-bit widths, dc_mips_argsp), by file date
  and size. nmcache.pickle also holds an object's vtable words, so an object that is up to date is not opened.
- `build/game/blkwords.pickle`: the words each unit spells (crc32) and the blocks.txt lines they matched. A new blocks.txt re-reads the units
  it concerns; before, all 24,800 (test_unit_cache B1-B5).
- After gamelink: coldsplit and place.py run readelf / nm in parallel; the MOVCA.L check is a target beside gamelink; overlays.py keeps
  mips2c loaded instead of starting Python for each of the 218 chunks.

Measured on the Deck (load 30, nice 19), objects and tables compared with the old way's on c25 (24,721 objects, 0 differ): one source and one
blocks.txt line changed, 126 s without argmask (12 s kept, 90 s when argmask.py itself is new); the first run in a tree writes the records, 320 s.
A change of the compiler plugin, a common header or the flags still compiles every unit once per host (28 min): the object store is for the rest.

### Follow-up: nm memo (assets/tools/gamelink_nm_memo.patch)

**Problem.** After the cache patch, nm_all still ran os.stat and took the nm-cache lock on every call: 171,303 calls
per run, about 7 per object. The stat runs on the main thread while 8 workers hold the interpreter lock, so each call
waits to get it back.

**What the patch changes:**
- A per-run memo `_NMV` serves repeat calls with no stat and no lock. The first call per object per run still checks
  (mtime_ns, size) against the persistent cache.
- `nm_forget(obj)` drops the memo and cache entry after every in-run rewrite: the fno_weak_fixup objcopy, own
  globalize, and duplicate weaken.
- build_unit drops only the memo entry, so an up-to-date object keeps its persistent nm entry. The first draft dropped
  both and caused 26,950 nm runs.

**Test.** tests/gamelink/test_unit_cache.py now also checks:
- one os.stat per object per run;
- an objcopy `--weaken-symbol` followed by nm_forget reads back ('W', sym).

**Measured** in the sandbox (build-assets/glsand, prof_run main-thread sampler at 20 ms, niced, other agents' jobs
running):

| Run | Wall | Python CPU | nm_all share of main-thread samples |
|---|---|---|---|
| 900-unit sample rebuild, before (X6_D) | 241.3 s | 84.8 s | 29.2% (about 52 s) |
| 900-unit sample rebuild, memo (X5_memo) | 202.3 s | 80.4 s | below 0.3% |
| No-change run, before (N3_D) | 1031.5 s | 74.1 s | 13.6% |
| No-change run, memo (N4_memo) | 305.7 s | 62.5 s | 0.2% |

- The two sample runs were adjacent, at load 10-11. The sample wall drop of 39 s (-16%) is the main-thread time the
  workers no longer wait on.
- The no-change walls are not comparable: both ran beside another agent's whole-game gamelink, at load 17-18. Only the
  CPU and the sample shares count there.
- A third pair (X3_D 275.7 s, X4_memo 509.8 s) is confounded and not used: mwabi.py took 2.1 s in one run and 214.2 s
  in the other.
- Lock enter/exit samples in the no-change run fell from 6.4% to 2.0%.
- In every run, fnptr.c, objs.list, stubs.c and syms.ld are equal to the reference after C1/C2 normalisation, and the
  sample objects' md5s match.

**Remaining main-thread time** is waiting on worker futures: 50-60% of samples, mostly mwabi.py (6 units, 113-124 s)
and the compiles. The walk's own Python is also on the main thread: `main`, regex matching and path joins.

## Full rebuild after a translator change: PCH + Deck compile slots (2026-12-13, tools/unitcc.py)

A translator round changes most mips2c bodies, so ~11.7k units really recompile (the content key already skips
units whose generated text is unchanged, and re-translation is ~0.06 s per unit in the m2c pool). Laptop b56:
gamelink 4,302 s, of which 11,736 compiles = 24,625 thread-s on 8 workers (~3,080 s wall), nm 1,230, mips2c 1,011,
objcopy 248 thread-s, argmask 231 s serial.
- Where a mips2c compile goes: its three system includes are libstdc++'s <cmath> in C++ (17.4k preprocessed lines);
  a unit of only those includes costs as much as a median unit.
- PCH: unitcc precompiles exactly the prelude's leading includes once per flag set (build/game/pch/<key>/) and
  `-include`s them; the unit's own includes become no-ops. Unit key unchanged (no rebuild on landing); a rejected PCH
  only costs time. Only units starting with mips2c.PRELUDE and including nothing else use it.
- Deck slots: a laptop gamelink also compiles mips2c units on the Deck: one ssh session (`ssh dcdeck`, nice 10) runs
  the compile server sent over stdin (no Deck tree involved); text out, object back, post-processing here. Enabled
  when the Deck's /opt/toolchains/sh-elf fingerprint equals the laptop's and the PCH header's dependency closure lies
  in the toolchain (the -I directories are then irrelevant and are not sent). Local slots (JOBS) first, up to 6 Deck
  slots (Deck nproc - 2) take the overflow; a dropped link (the wired link flaps every ~10-20 min) recompiles its
  in-flight units here and reconnects after 30 s. On the Deck itself there is no ssh alias: PCH only.
- argmask re-runs when the part of mips2c.py it can observe changes (`py_slice`: num, inline_core, INL_*, BRANCH and
  what they reach, ~5 KB of 128 KB), not on every translator edit: replaying mips2c.py history, 14 of the last 17
  commits would not have re-run it.

| measurement (laptop, load 9-11, b56 sources) | plain | PCH | PCH + Deck |
|---|---|---|---|
| 160 mips2c units, JOBS=4 | 40.0-52.8 s | 19.5 s (2.05x) | 12.9 s (4.1x; the Deck took 81) |
| objects differing from plain (other samples) | | 0 / 160 (0 / 121, 0 / 49) | 0 / 160 (0 / 74) |

Full population on the Deck (seeded worktree, b56 sources, PROF=1, every mips2c object deleted, store off, two other
builds running): 11,509 PCH compiles = 2,820 thread-s (0.245 s each; b55 on the Deck: 11,735 plain compiles = 11,940
thread-s, 1.02 s each). gamelink 2,145 s, including a one-time mwabi re-run of the seeded tree (9,562 runs, 2,232
thread-s). All 24,471 objects both links share are byte-identical to the laptop b56 objects; argmask outputs identical.

Unit choice is now host-independent: `index()` took the candidates of an address in os.walk (readdir) order, and 157
addresses have several (families, decomp vs asm fallback). ext4 hash order differs per filesystem: the Deck tree
ordered 33 of them differently and linked other units at 4 (b56 vs Deck: data_syms 6837 vs 6838, coldcross 49 vs 50
straddles). The walk is sorted and src/game/unit_order.txt fixes the order of all 157, recorded from the laptop's
order (every laptop tree had the same one), so laptop builds link what they linked before. Units the laptop picks and
the Deck picked otherwise: 004DF2D0 / 004DF420 gameplay/s148_func_* (Deck: asm/asm_func_*), 001AD9C0
gameplay/CSonicStateBobsleighSpring_MakeSharedPtr_001AD9C0 (Deck: families/w19_sp_new_chain4_zero2_last:1), 002DF920
families/w13_ctor_vptr0_base_arg_then_call:3 (Deck: families/w20_g_002DF920:0). With readdir shuffled (3 seeds),
index() returns the recorded order for all 157.

## Release profile: make dist (2026-12-08)

`assets/tools/release_profile.patch` changes the Makefile and src/main.c. Apply it after gamelink_cache.patch; to
regenerate it, run `build-assets/release/make_release_patch.sh`. Test: `build-assets/release/test_release.py`
(0 failures; the unpatched files fail 8 checks).

`make dist` runs one inner make with `RELEASE=1 TRACE=0 MOVIES=1` and every dev switch off. It then builds the
compact-layout GDI in build/dist, prints the disc_budget category report, and runs `validate_gdi.py --full --cap
700000000`. The outer make of `make dist` writes no build-variable stamps, so repeated dist runs do not toggle
config.stamp.

What DC_RELEASE does in main.c:
- **Removed:** the self-test, the GD-ROM/ADXF id check, the psmem and GetFileIdByPath prints, the debug watchdog thread,
  the main-stack canary, the showcase fallback (src/showcase.c is not linked) and the 600-frame shell loop.
- **Kept:**
  - dc_disc_init, which starts the GD-ROM reader. The game loads the ONEPS2.AFS partition itself (dev boot serial,
    line 168).
  - PSDATA mapping.
  - The fault hook. Its DTLB-miss path emulates PS2 hardware registers, so it is functional, not only a diagnostic.
  - The original main.
  - One error line each for: GD-ROM init failed, PSDATA.BIN not loaded, original main returned.

Size against the 700 MB cap for b10 (commit 502bf82c). Columns:
- **b10 as built**: AICA AST1 for all of PS2ROOT/ADX, COLD=1, MOVIES=1, but movie audio is still ADX.
- **+ AST1 movie audio**: adds `--overlay PS2_MOV=build-aica/disc/PS2_MOV`, the AICA stream's movie audio. That is
  pending as a MOVIES=1 category.

Run `disc_budget.py assets/converted/disc --boot <1ST_READ.BIN> [--overlay ...]` for the categories, and
`assets/tools/dist_size.py DISC BOOT [--overlay ...]` for the exact image. dist_size runs make_gdi's own compact
layout and sums the three track files the way validate_gdi does, so it agrees with disc_budget to 0.1 MB. The boot
binary is the b10 dev 1ST_READ.BIN (2,843,944 bytes, ADXFTRACE=1). The release binary differs slightly.

| Category | b8 (MB) | b10 as built | + AST1 movie audio |
|---|---|---|---|
| music | 269.4 (ADX) | 242.0 (AST1) | 242.0 |
| AFS | 155.5 | 154.9 | 154.9 |
| movie video (MPEG-1) | 119.9 | 119.9 | 119.9 |
| movie audio | 104.1 (ADX) | 104.1 (ADX) | 92.9 (AST1) |
| stage music | 77.1 (AIX) | 69.4 (AST1) | 69.4 |
| cold game code (COLD.BIN) | in 1ST_READ.BIN | 10.4 | 10.4 |
| voice/SFX mono | 10.7 (ADX) | 10.1 (AST1) | 10.1 |
| boot 1ST_READ.BIN | not counted | 2.8 | 2.8 |
| PSDATA | 0.7 | 0.7 | 0.7 |
| ISO metadata + tracks 1-2 | (2.0 estimated) | 1.4 | 1.4 |
| **Image** | 728.5 (no boot) | **715.9 (15.9 over)** | **704.7 (4,685,728 bytes over)** |

With AST1 movie audio the image is still 4.7 MB over the cap. The AICA stream decides what to cut.

**After b10 (2026-12-08, measured).** The 09:00 AFS (152,713,216 bytes) was built with the PVR stream's RAM plan,
which forces VQ on the textures that grew. With it, `dist_size.py` gives **702,461,600 bytes, 2.46 MB over**.

Lossless levers:

| Lever | Saves | How it was measured |
|---|---|---|
| ISO9660 extent sharing for identical disc files | 0 | No two of the 377 files are byte-identical. Aligned 64 KiB blocks repeat for only 0.07 MB. Not implemented. |
| Release profile TRACE=0 (one 32.7-byte store per translated function) | -0.37 MB: 1ST_READ -0.063, COLD.BIN -0.306 | Exact store count (11,287 mips2c units, one store each: 1,940 hot, 9,347 cold). Bytes per store from compiling 80 random units both ways with gamelink's flags (22-60 B). `build-assets/trace/trace_cost.py` |
| COLD.BIN paged DEFLATE: 64 KiB pages (the dc_cold page) stored as raw DEFLATE plus a page table, inflated on page-in | -4.37 MB packed, -4.21 MB if each page is sector-aligned (10.42 MB → 6.05 MB, 7z-mx9) | Every page-in also reads about 42% fewer sectors. Needs a reader in src/mem/dc_cold.c (mem stream) and a packer step after objcopy (build) |
| 1ST_READ.BIN as a self-extracting boot image | -1.26 MB (2.84 MB → 1.58 MB, DEFLATE-9 per 64 KiB) | Needs a boot stub that inflates to 0x8c010000. Costs boot time |
| AFS `--leaf-share 16384` | several MB (not re-measured since PVN1) | Lossless, but more GD-ROM seeks per entry: p99 13 spans instead of 5 |

TRACE=0 plus COLD.BIN paging gives about 697.8 MB, roughly 2.2 MB under the cap, with no quality change.

**b11 (c8cfa223, the 09:00 RAM-plan AFS), measured with `dist_size.py`.** The boot binary is the b11 dev
1ST_READ.BIN, 2,737,448 bytes. COLD.BIN is 9,830,400 bytes, 0.59 MB smaller than b10 after SH-4 code-size round 3.

| Movie audio | Image | Margin |
|---|---|---|
| ADX (as built) | 713,008,800 | 13.0 MB over |
| AST1 (overlay) | 701,765,280 | 1,765,280 bytes over |

b11 COLD.BIN with paged DEFLATE (150 pages, 7z-mx9) shrinks to 5,748,467 bytes (58.5%): 4.08 MB saved if the pages
are packed, 3.92 MB if each is sector-aligned. That brings the image to about 697.7 MB, and to about 697.5 MB with
TRACE=0 as well. This work belongs to the mem/DMA stream.

**MOVIES=1 tree for real (2026-12-08 11:15).**
- `make build/stamps/movie_audio` has now run in the port root, as the coordinator asked (1 min 43 s):
  - 58 SFDs converted, 0 failed;
  - AST 92,860,416 bytes, against the 22,050 Hz ADX at 104,049,576 bytes (-10.8%);
  - start offsets all 0; SNR min 17.67 dB, median 24.68 dB.
- The stage did not remove the 58 earlier `PS2_MOV/*.ADX`: only `$(ST)/movies` (convert_movies.py) does that, and
  that stage has not run since 12-06. `src/aica/tools/aica_convert.py` (`--only mov`) now deletes the disc `<NAME>.ADX`
  next to each AST that converted successfully. The tree now holds 58 × (.M1V + .AST), 0 .ADX, and no logs; the
  sidecar logs are in assets/converted/aica/logs.
- `dist_size.py` on the real tree (b12 1ST_READ.BIN 2,745,768 bytes and b12 COLD.BIN 9,764,864, b11 AFS):
  **701,707,936 bytes, 1,707,936 over**. COLD paging (mem/DMA) would bring it to about 697.6 MB.
- Still pending: `$(ST)/movies`. convert_movies.py (LEVELS 'pvr1', b10) is newer than its stamp and
  converted/movie/LEVELS does not exist. The next MOVIES=1 build therefore re-encodes all 58 videos with the PVR level
  mapping, so the 119.9 MB of video is the pre-pvr1 encode.
- **Done at 12:00.** `nice -n 19 tools/memguard.sh 2500 make build/stamps/movies` re-encoded all 58 videos with
  LEVELS pvr1, one at a time: 40 min 52 s wall, 16 min 40 s user CPU, alongside b13. converted/movie/LEVELS = `pvr1`.
  - Every M1V is newer than the marker and the disc copies are hard links to it.
  - Video went from 119,859,475 to 119,936,555 bytes (+77,080, +0.06%).
  - Per movie: min 35.9 kbps (M8_16, 744 s), median 272.4, max 541.7 (SEGALOGO, 2 s); overall 228.8 kbps (was
    228.6).
  - movies.csv now lists the AST audio, and the manifest is refreshed.
  - The real tree is now **701,781,664 bytes, 1,781,664 over**. That uses the b12 boot (2,745,768); COLD.BIN is
    9,764,864, the same size in b12 and b13.

## RAM: file load buffers, PS2 vs DC (2026-12-08, b8 AFS)

**b10 boot, traced (ADXFTRACE=1, COLD=1, FULLMMU).** `ram_report.py ... --caller 0x8c1a003e` resolves every file
buffer to its id; the trace gives 14 reads. Only two entries in the boot grow:

| Id | Entry | Delta |
|---|---|---|
| 4217 | English ui_file_select.sncp | +79,872 |
| 4712 | English ui_mainframe.sncp | +69,632 |

- Total boot TEMP growth is +147,456 bytes.
- The untraced picks were wrong in two places. The 0x11F000 buffer is 4217 (not base id 22, though the same content).
  The first 0x52000 buffer is 1842 adventure.nut (-2,048).
- The game loads the lang-1 target ids, not the bases.

In the 09:00 RAM-plan AFS, 4217 is -69,632 and 4712 is -16,384 against PS2. Over all ids, DC load buffers total
1194.5 MB against PS2 1487.8 MB. 354 ids are still larger, but only by one or two sectors each (+729 KB in total,
at most +4,096 for havok_A.one and stage_model.one id 3026).

The DC heap is the binding constraint. The boot-time TEMP heap is about 3 MiB on DC (`DC heapcfg 1: ... TEMP
~0x2FF780`) and about 17 MiB on PS2 (docs/MEMORY_HEAPS.md). Every byte a converted entry adds to its load buffer comes
out of that 3 MiB.

**Columns.** manifest.csv now has `ram_ps2_bytes` and `ram_dc_bytes` on every afs row, written by
`manifest_conversions.py`.
- Each value is the buffer the game's file loader allocates: `ADXF_GetFsizeSct x 2048`, so the inflated size rounded
  up to 2048-byte sectors.
- PS2 is the original size of the content the id carries on DC. For a language-group member that is the English (lang
  1) original, because every member loads the English data on DC.
- DC is the inflated size of the stored entry: DCZ1 or DCZ2 raw size, or the stored size for a raw entry.
- Other rows (afs_one leaves, disc files) leave both columns empty.

**Totals over all 4783 ids:**
- PS2 1487.8 MB, DC 1242.4 MB.
- 651 ids grow, together +21.3 MB. 738 ids shrink, together -266.7 MB. 3394 ids are unchanged.
- The largest growths are all T8 leaves that became 16-bit PVN1 (2 bytes per texel):

| Entry | PS2 | DC | Delta |
|---|---|---|---|
| ui_media_viewer.sncp (ids 42, 317, 836, 1355, 3715, 4234) | 2,603,008 | 3,807,232 | +1,204,224 |
| ui_mv_doc.sncp (id 45) | 1,302,528 | 2,031,616 | +729,088 |
| stage_model.one (id 3156) | 2,154,496 | 2,473,984 | +319,488 |
| cp_ev_result2.sncp (ids 1831, 4191, 4711, 4768) | 937,984 | 1,110,016 | +172,032 |

**Boot report.** `assets/tools/ram_report.py ASSETS DC.AFS SERIAL [--caller 0x8cba095e] [--out CSV]` reads the
`HEAP_ALLOC` lines of a flycast serial log. It matches each file-loader allocation to the AFS entries with that DC load
size, and for every candidate that grew it lists the grown leaves with their SVR pixel format. Output:
assets/converted/ram_boot.csv. The b8 run is `build-assets/ram/ram_report_b8.txt`, on serial
`build-assets/ram/serial_b8.txt`.

The log carries no file ids, so equal sizes stay ambiguous. The table picks the candidate whose name fits the boot's
save/file-select sequence:

| Alloc (boot 1, caller 0x8cba095e) | Picked entry | PS2 | DC | Delta | Other candidates |
|---|---|---|---|---|---|
| TEMP 0x69000 | 1 sonic_icon.gif | 430,080 | 430,080 | 0 | unique |
| STATIC 0x2a000 | 2 sonic_icon.gif | 174,080 | 172,032 | -2,048 | unique |
| TEMP 0x52000 (heap cfg 0) | 794 ui_mainframe.sncp | 266,240 | 335,872 | **+69,632** | 1842 adventure.nut, 3307 stage_model_02 |
| TEMP 0x60800 (cfg 1) | 0 ui_loading.one | 395,264 | 395,264 | 0 | 3 more, all +0 |
| TEMP 0x11f000 (cfg 1) | 22 ui_file_select.sncp | 1,095,680 | 1,175,552 | **+79,872** | 6 ui_title_common_tgs ids, -876,544 each |
| TEMP 0x25800 (cfg 1) | 37 SaveMain_ps2_Save.fco | 153,600 | 153,600 | 0 | 2921 havok_D.one, +0 |

- With these picks, boot file buffers grow by +149,504 bytes over PS2. The whole candidate range is -878,592 to
  +149,504.
- A `-DDC_ADXF_TRACE` boot prints the file ids and settles the picks.

The grown leaves are all `svr pf 0x09 df 0x6c` T8 textures. Each 128x128 leaf goes from 17,440 to 33,952 bytes:
- ui_file_select: ui_fs_03 and default_icon_00..03 (+16,512 each); ui_fs_tuika (128x64, +8,320).
- ui_mainframe: ui_key_00 (256x128, 33,824 to 66,720); ui_sun_medals, ui_moon_medals, ui_mf_06 and ui_key_01 (+8,320
  each); ui_mf_04 (+4,224).

**The b8 boot stops on exactly this.**
- After the three cfg 1 file buffers and two other TEMP blocks (0x56460, 0xC7F30), the TEMP heap has 0x8C0 (2,240)
  bytes left.
- The next request is 0x2400 (9,216) bytes: `HEAP EXHAUSTED: game heap TEMP cannot satisfy 0x2400`. It is short by
  about 7 KB.
- ui_file_select's growth alone is +79,872, 11 times that shortfall.
- Storing its six grown leaves at their PS2 size would clear this allocation, provided nothing else differs. One way is
  PVR 8 bpp palettised textures, which keep T8 at 1 byte per texel. The PVR stream owns that.

**Check.** `assets/tools/check_manifest.py ASSETS [DC.AFS]` verifies mapping completeness and exits 1 on any failure:
- one afs row per id, each with a status, destination and RAM columns;
- the table's extents lie inside the file and do not overlap unless identical;
- the language aliases are exactly afs_langremap.csv's targets;
- every duplicate alias shares a stored extent;
- DCZ1/DCZ2 headers parse and every DCZ2 stream lies inside the file;
- every afs_one index is valid;
- every disc row has a status;
- the coverage report is current.

On b8 it passes:
- 4783 ids: 1586 DCZ1, 422 DCZ2, 2570 language aliases, 205 duplicate aliases;
- 176 leaf-share groups (the same count build_dc_afs.py reports), 2110 shared streams;
- coverage 17716/173036 leaves (.svr 17192, .nep 514, .fco 10), leaf bytes 912.0 to 692.7 MB.

## Rare blocks (2026-12-24)
`src/mem/text_order.txt` and `src/mem/cold_order.txt` place whole functions. Inside them, blocks that play never runs sit between the ones it runs and share their cache lines. `tools/gccplugin/blkpack.cc`, a GCC plugin pass after `sched2`, puts those blocks behind the others, inside the same function. It changes the order of blocks and nothing else: no unrolling, no value profile, no floating-point change.
- **List:** `src/mem/blocks.txt`, one line per function: name, number of blocks, checksum of its flow graph, bitmap of the blocks that run, and (optional) bitmap of those that few of its calls run: they lie between the others and the ones that never ran (docs/SH4_PERF.md "Size of the native code"). A function whose checksum no longer fits keeps GCC's order, so an old list is safe. A run of rare blocks under 8 bytes stays where it is.
- **Make the list:** build with the list of `tools/prof/blocks.py --open ELF` (order unchanged, block addresses kept in a section that is never loaded), record play, then `blocks.py ELF RUN... -o src/mem/blocks.txt`. A block seen in any run counts as warm. Then `blocks.py ELF --few 0.25 [OLD.elf:]PREFIX...` for the blocks few calls run and the functions without a line. Every build has the block addresses of the functions on the list, moved or not (original numbers), so a trace of a packed build does as well.
- **Without a new trace (native C files):** `tools/prof/newblocks.sh TRACES "" [MORE...]` as the last step before a build. `blklines.py` compiles the sources of the trace's build again (591 of 593 traced functions come out at their old size, so an address is a source line and column), gives every block of the present code the share of the calls that ran its lines (new lines count as run), and links the native files alone, in GCC's order and packed (with the finished list), for `blkcheck.py`. Functions it does not prove get an open line by themselves. Game functions keep their lines. Any change of a function's flow graph or flags (`-Os`) takes it off an old list, so run this after the last merge.
- **Once a batch:** after the merge stop and a first link, before the order search (sizes change with the list): `tools/prof/newblocks.sh TRACES LAST.elf [MORE...]`, one to three minutes a folder (MORE: other trace folders, the bosses among them; blocks that run only there join the lines), then link again: only the units of the changed functions compile. LAST.elf is that first link; every function it names as changed, native or translated, gets its line from `tools/prof/blkalign.py`: the machine code of the traced program beside the new one's, registers and distances left out, moved blocks found in a second round. Functions that ran often and have no line get an open one ("name 0 0 0", GCC's order), so that the next link gives their blocks.
  - Checked on functions whose line is known (c21b's traces, a later link, 27 Dec): 355,442 bytes, 90 % in the same class; of the 216,000 bytes that run often by the list 9 % count as never run (the list also knows other traces than the nine used). A wrong guess costs time only.
  - **Better for native code, and before any link:** `newblocks.sh TRACES "" [MORE...]`. TRACES then also has `SOURCE` (commit or .tgz; make variables of the traced build: `NOSTATS=` with statistics, `NOSTATS=1` without; `NOSTATS=0` once built the wrong sources). The native files go by source line (above), ten minutes on the Deck; translated functions keep their old lines. On 28 Dec 1,299 of 1,305 traced functions of c24 came out at their old size; blkalign.py finds only 69 % of the instructions again across `-frename-registers` and statistics, too few for `runs`, `skin_two`, `gs_pvr_upl_run`.
  - `WEIGHT="4E=4,2E=4"` counts the calls of the slowest places four times. Replayed on windows the counts do not know (c24's own layout = 0, native functions, instruction misses): 0x2E -7.8 % -> -8.7 %, 0x4E -9.1 % both, 0x2A -7.5 % -> -7.6 %, 0x07 -7.9 % -> -7.7 %; twelve times is worse everywhere.
- **Lost layouts:** a changed function silently falls back to GCC's order. Every link says so (`blkmiss:` lines, tools/prof/blkmiss.py): c21c still had c20's list, 120 functions changed, 40 of them hot (gs_pvr_upl_run, mc_draw, dma_chain1, build_state, skin_run).
- **Toolchain:** `build/blkpack.so` is built from the plugin headers of the SH GCC. Without them the build prints one message and goes on in GCC's order.
- **Proof:** `tools/prof/blkcheck.py NEW.elf OPEN.elf` (same sources, OPEN built with the open list) walks both versions of each function on symbols and compares stores, calls, conditions and returns. A register that differs at a call or return counts as not proven where the compiler passes or returns something in it: `newblocks.sh` compiles both sides with `-fplugin-arg-blkpack-calls`, which writes the registers of every call and return into `.debug_cal`. ELFs without that section: unless DWARF says that the function has no result there or the called one no such argument. Not proven either is an address outside its section; the calls it takes as never coming back are printed. Functions it does not prove go off the list. Displacements out of range stop the assembler. Translated game functions: `tools/prof/blkgame.py TREE DIR` compiles every unit that defines a listed function twice the same way, then `blkcheck.py DIR/new.elf DIR/open.elf DIR/blocks.txt`, then `blkgame.py TREE DIR --elf build/prelit.elf` compares each of them with the real link, instruction by instruction (c25: 1,384 of 1,386 shown, all as linked). `blkgame.py TREE DIR --units OLD --list NEW` says how many game units a new list compiles again and keeps the old lines of names that occur in thousands of units. `newblocks.sh` never changes their lines in its second way.
- **More passes in the same plugin** (every native C file, and the game units on the list):
  - *Short constants.* GCC loads a constant outside -128..127 from a literal word beside the code: 4 bytes in all, and a data-cache line of its own. `two_step` builds 955 of them as `mov #k` + one of `add rN,rN / shll2 / shll8 / shll16 / extu.b / extu.w`, also 4 bytes, without T. It runs before `sched2`. `blkcheck.py` folds these pairs, so it can compare a build with them against one without.
- **Order inside code pages:** `tools/prof/order_text.py --pages src/mem/cold_order.txt` keeps every function in its page and searches the order inside it. Run it after the page list is final.

## Register names
`-frename-registers` for the C files of `src/` (`RENREG` in the Makefile; the translated units have it in `M2C_FLAGS`). Issue and result waits of the traced C functions over c21b's traces, no console figure: m60 -4.6 % (-0.18 ms), k06.1 -3.8 % (-0.19), egb -5.0 % (-0.22), j18.1 -3.9 % (-0.17). 327 of 328 functions keep their flow graph (blocks.txt stays valid), code 0.2 % smaller. `-fschedule-insns -fsched-pressure` on top: k06.1 -4.9 % over the 214 functions that keep their graph, 27 others change it and lose their block layout; not used.
An asm statement that reads XMTRX or FPSCR without naming it must be `volatile`: otherwise the scheduler may move it past the statement that sets them.
