# GS -> PowerVR2 backend v2 (`src/pvr/`)

Drop-in replacement for `src/platform/dc_gs_pvr.c` with the same API (`dc_gs_pvr.h`). The PS2 GIF stream (any path) is
parsed on the SH-4 and written as TA parameters into RAM arenas. At the GS flip each PVR scene goes to the Tile
Accelerator by one DMA per list range. The PVR2 does all rasterising, texturing, blending, depth and render-to-texture.

| File | Role |
|---|---|
| `src/pvr/gs_pvr.c` | GIF parser, GS state, vertex fast path, render targets and scenes, texture/CLUT cache, VRAM accounting, depth fit |
| `src/pvr/pvr_ta.[ch]` | TA parameter pool shared by OP/PT/TR (4 KiB chunks, 176 KiB), scene submission by the shared DMA queue (`src/dma`, ranges >= 4 KiB) or store queues, timing stats |
| `src/pvr/pvrtex.h`, `pvr_hash.h` | build-time texture pack format + transfer identity hash (shared with the host converter) |
| `assets/tools/pvrtex/` | build-time converter `pvrtex.py` (+ `pvrhash.c`, host build of `pvr_hash.h`); `afs_plugin.py`: `build_dc_afs.py --plugin` that stores the textures as native leaves (PVN1) in ONEPS2.AFS; `svr_index.py`: `converted/svr_index.tsv` without the .DT conversion |
| `src/pvr/gs_pvr_ext.h` | extra interface: per-frame stats, `gs_pvr_set_tex_budget`, `gs_pvr_vram_usage`, `gs_pvr_zfit` |
| `src/pvr/integration.patch` | Makefile: GS backend switch + `PVRTEX` (lead applies) |
| `assets/tools/integration_afs_full.patch` | Makefile AFS stage (PVN1 + buttons chain + leaf-share, `svrindex` stage instead of the .DT textures stage), `build_dc_afs.py` language fix + `load_plugins`, `check_langalias.py --plugin` (lead applies) |
| `tests/pvr/` | standalone test ELFs (synthetic GIF packets + 2 original SVR textures, `testtex.h`), `dump_xfers.c` (host: transfer list for the test pack), `check.py` pixel probes; `pvrtest_inl.c` + `mk_leaves.py` + `check_inl.py`: native leaves vs original bytes, VRAM lifetime; `pvn_decode.py` (host PVN1 decoder) + `check_btn_pvn.py`: button prompts in a built AFS |

## Build, run, verify
```
. ./env.sh && tools/memguard.sh 1200 make -C tests/pvr -j2      # build-pvr/pvrtest{,_pressure,_dev,_conv}.elf
OUT=build-pvr/run_pvrtest WALL=90 TMO=150 tools/run_flycast.sh build-pvr/pvrtest.elf 450 'PVRTEST: never'
python3 tests/pvr/check.py build-pvr/run_pvrtest/last.png       # 12 probes, exit 1 on failure
OUT=build-pvr/run_inl WALL=60 TMO=100 tools/run_flycast.sh build-pvr/pvrtest_inl.elf 300 'PVRINL: never'
python3 tests/pvr/check_inl.py build-pvr/run_inl                # native leaves (.svr + chunk-list .nep), VRAM lifetime
python3 -I tests/pvr/check_btn_pvn.py assets DC.AFS build-pvr/btn_pvn   # prompts in a built AFS, check_buttons on PVN1 pixels
OUT=build-pvr/run_disp WALL=60 TMO=100 tools/run_flycast.sh build-pvr/pvrtest_disp.elf 300 'PVRDISP: done'
python3 tests/pvr/check_disp.py build-pvr/run_disp               # present on a same-FBP DISPFB rewrite, clear-only scenes (8 checks)
python3 -B tests/pvr/test_swizzle.py [SVR ...]                  # host: PSMT4/8 swizzle maps (svr.py, gs_pvr.c, pvrtex leaves) vs GS tables
for v in adc adc_ref adc_c8; do OUT=build-pvr/run_$v tools/run_flycast.sh build-pvr/pvrtest_$v.elf 400 'PVRADC: done'; done
grep -h '^PVRADC: frame' build-pvr/run_adc*/serial.txt | sort | uniq -c   # every line 3 times (fast = generic TA words)
```
Same for `pvrtest_pressure.elf`. It sets a 24 KiB texture budget, draws a different texture copy each frame (LRU
eviction and re-conversion) and uses 6 PAL8 CLUTs per frame (more than 4 banks, so some are baked). The capture must be
identical. `HAVE_SVR` embeds `ui_bootmsg.svr` (T8) and `ui_caution_txt.svr` (T4) from `assets/extracted` into
`build-pvr/svr_data.h`, with reference PNGs `build-pvr/ref_svr*.png`. The header is game data and stays in git-ignored
`build-pvr/`.

## Build-time textures (no runtime conversion)
User directive 2026-12-08: no runtime texture conversion. `assets/tools/pvrtex/pvrtex.py` converts every texture
transfer of the inventory once, at build time, into the PVR-native form; the backend only identifies and binds it.
- Identity: `pvr_hash` (`src/pvr/pvr_hash.h`, two multiplicative lanes + additive lane, streaming) of the bytes of one
  GS IMAGE transfer + byte count. The backend hashes each transfer as its pieces arrive (no copy of the bytes) and
  looks the key up in the attached pack (binary search over sorted 32-byte records). The host converter compiles the
  same header (`pvrhash.c`, ctypes), so both sides use one source. Original asset bytes are not modified.
- Transfers per SVR are reproduced from the game's upload builder (func_00534AB0 / func_00538C00, PSM table at
  0x817C20 of SLUS_218.46: {bpp, x shift, y shift, min w, min h}): CLUT 8x2 / 16x16; each level as PSMCT32
  (w >> xs, h >> ys) in GS memory order when w >= min w and h >= min h (T8 128x64, T4 128x128, CT16 64x64), else in
  its own PSM; levels >= 0x7FFF1 bytes go in 2^k row bands.
- Native forms (records bit-exact with the runtime converter, checked by `pvrtest_dev.elf`, except VQ):

  | Source | Native record | Why |
  |---|---|---|
  | T4 + CLUT | PAL4 twiddled + CLUT record (ARGB8888 table, CSM1 resolved) | lossless, 4 bpp; palette units keyed by CLUT identity, so identical CLUTs share a unit |
  | T8 + CLUT | colour baked with the paired CLUT (record aux = CLUT hash, checked at bind): VQ (pvrtex small codebook) if its PSNR reaches the class gate (`pvrtex.VQ_GATE`; `pvrtex.py svr` default 35 dB) and it is smaller, else 565/1555/4444 by alpha | 2870 of 2877 256-colour CLUTs are distinct and 682 AFS entries hold > 4 of them, but palette RAM has 4 banks of 256: PAL8 would need runtime baking |
  | CT32 | 565 / 1555 / 4444 by alpha content | as the runtime path |
  | CT16 | ARGB1555, including the CT16-in-CT32 GS memory order of uploads >= 64x64 (GS block/column tables) | the runtime converter never handled that case |
  | mip levels > 0, extra bands | covered without data (not a miss) | the backend samples level 0 |
- Runtime (`gs_pvr.c`): native leaves first (next section); else `gs_pvr_attach_pack(pack, bytes)` (RAM-resident,
  32-byte aligned, up to 8, `gs_pvr_detach_pack`). A view whose upload has
  a matching TEX record is uploaded straight from the pack: `dc_dma_pvr(..., DC_DMA_VRAM64)` for >= 4 KiB, store
  queues below; `ta_scene` waits for the last PVR DMA ticket before `pvr_scene_finish`. VQ small codebooks: texture
  address = data - (2048 - codebook bytes). An upload used as texture or CLUT without a record prints
  `PVRTEX MISS <tex|view|clut> id=<hash> size dbp dpsm rr view` once per identity and counts in
  `gs_pvr_tex_stats.miss`. Release builds have no converter and no copies of upload bytes; `-DGS_PVR_DEV_CONVERT`
  keeps the old converter as a development fallback for misses (and the palette-full bake); `-DGS_PVR_VERIFY`
  compares every record with it.
- Palette RAM: units reused once no frame in flight uses them; failing that, a unit not used by the frame being built
  (counted `pal_steal`: the in-flight frame may show it); none: the primitive is dropped (`pal_full`, release).
- Test pack: `dump_xfers` (host) writes the test's transfers, `pvrtex.py xfers` converts them, the ELF embeds the pack.
  Inventory pack: `pvrtex.py svr ASSETS OUT --jobs 2` -> `OUT/PVRTEX.BIN`, `coverage.csv` (per manifest row:
  converted / partial / failed + note), `stats.txt`; VQ results cached in `OUT/vq/` (incremental reruns).

## Native leaves (PVN1): the textures travel inside the game's own assets
Phase 3 (2026-12-08): the build-time records replace the PS2 texture payload inside ONEPS2.AFS instead of a separate
pack. Residency, identity, disc and RAM follow from that.
- Evidence from the original code (why the payload can be replaced and shrunk):
  - Loader `func_000D4810`: whole-file requests (AFS id at +0x18, size `func_000E4140` at +0xC) read into a buffer of
    that size (+0x10, `func_000D6690` / `Heap_Alloc` / caller buffer by +0x9C) by ADXF (`func_000E40F0`, completion
    callback 0xD4640, state 7 = done). The DC AFS inflates DCZ1 entries, so the buffer = rebuilt container size.
  - SVR parse `func_005343A0` reads only the chunk headers (GBIX/TIPS/TIPM/REGS skipped by length) and the first
    8 bytes of PVRT data (copied to obj+8; mip count `func_005341F0(w, h, PVRT length - 8)`); it stops at PVRT and
    returns the payload pointer. Callers: `func_0051EEE0` (stores it at obj+0x30), `func_00535360` / `func_005354F0`,
    `func_00504520`, CSD `func_004F64E0` (memcpy of the whole SVR into a shared staging buffer, upload, obj+0x30 = 0),
    `NeParticle_Texture_vfunc02` (payload = embedded SVR + 0x20). obj+0x30 is read by `func_00528400` /
    `func_00524E00` (GS residency re-uploads), which pass it to the same packet builders.
  - Packet builders `func_00534AB0` / `func_00535080`: the payload pointer is only handed to `func_00534F30`
    (stored into the DMA tag, `sw t3, 0x74`) / `func_00538C00` and advanced by CLUT/level sizes; never dereferenced.
  - So the payload is read only as a DMA REF source (and copied whole by the CSD path). On DC the DMA walker
    (`dc_ps2hw.c`) passes REF sources zero-copy to `dc_gs_gif_stream`, so the backend sees the source address.
- Leaf format (`pvrtex.h`): original header bytes unchanged (PVRT length too), then at the payload's first byte a
  16-byte stub {'PVN1', check, block offset, original payload span} and the block {nrec, data offset, svr id} +
  records (the same 32-byte records as the pack, data offsets from the block) + the original payload offset of each
  record's transfer + 32-byte aligned native data. `.svr` leaves end after the block (smaller game buffer).
- `.nep` leaves (`pvrtex.leaf_nep`, 2026-12-08): a .nep is a chunk list {u32 type (0 texture SVR, 1 model, 2 particle,
  3 end), u32 header bytes, u32 data bytes, u32 total bytes} + 48-byte name, then the data; every chunk starts
  32-aligned (all 44 distinct .nep). Its only reader is `func_000DD850` (the one code reference to the ".nep" string
  at 0x7A6B50, found by scanning every lui/addiu pair of the executable): for each container entry named *.nep it
  walks `chunk += total` until type 3 and calls the handler with (name = chunk + 0x10, data = chunk + header, data
  bytes): type 0 `func_001009C0` -> `NeParticle_Texture_vfunc02` (uses only the data pointer: `func_005343A0` reads
  the GBIX/PVRT headers, `func_0051EEE0` gets data + 0x20; data bytes ignored), type 1 `func_000FF220` ->
  `NeParticle_Model_vfunc02` (0x00100530: copies data bytes into its own allocation), type 2 `func_000DC0C0` (copies
  data bytes into its own allocation). Only texture chunks are used in place, and no field points across chunks.
  So each texture chunk holds the native leaf form of its SVR (as a .svr leaf) with data/total bytes rewritten
  (total kept a multiple of 32, later chunks keep their alignment); model and particle chunks are copied unchanged at
  their new offsets. Before (phase 3) the .nep kept every byte at its offset with blocks appended (+42%).
- Identification (`inl_resolve`, before any hashing): the first transfer of an asset starts at the stub (magic +
  block hash checked once per stub address, cached); the following transfers of the same packet must arrive at the
  next record's payload offset with the record's byte count, in order (as `func_00534AB0` emits them). Their bytes
  are never read: the source may lie beyond the shortened leaf. Anything else clears the context and falls back to
  the hash path (packs) or a MISS. Cost: one cached hash check per stub, no per-byte work.
- Lifetime (no load/free hook): the records live exactly as long as the game keeps the asset loaded, because they are
  part of it. The GS keeps its copy of uploaded data even when the source is reused (CSD staging buffer), so a
  native-leaf upload copies its CLUT entries (<= 1 KiB, malloc) and loads its texture into VRAM at transfer time
  (DMA >= 4 KiB, waited for: the game may overwrite the source as soon as its upload call returns). That VRAM belongs
  to the upload; views borrow it. Hence no hook in `cri_adxf_dc.c` / `dc_disc.c` / the heap code: attach/detach
  cannot go out of step with the game's buffers, and staging copies work, which address registration could not handle.
- Texture release in the original game (2026-12-08): no code releases a GS texture. The texture-object paths only bind
  or look up: `func_0051EDE0` sets the current texture (`D_00873CC8`, dirty flag `D_00873D90`), `func_005256E0` binds
  (`D_00873D88/8C`), `func_00525760` asks the residency callback `D_00873D48` (result 2 -> TEXFLUSH), CTextureSwap
  (`D_00877240`, register `func_00509280`, lookup/unregister `func_00509500`) maps names to objects. A GS texture ends
  when its blocks are overwritten (IMAGE upload, render target); the stub-keyed state (`ivc`, `ictx`) holds no
  memory and is revalidated (magic + check) before use. So the native VRAM is freed exactly there (`upl_release`),
  with no eviction heuristic: a released GS texture can only come back by being uploaded again.
- Reuse at that point (`park`): the VRAM of an overwritten native-leaf upload is parked for the rest of that frame and
  the next one (2 flips). A transfer that resolves to the same record (transfer hash + size, native format, size,
  flags, aux, and a fingerprint of the first/last 64 data bytes) takes it back without allocating or loading
  (texture swapping, in-place re-uploads, staging copies). Unclaimed parked VRAM is freed with the deferred-free
  stamp of the views that used it; under VRAM pressure (`tex_evict`) parked VRAM goes first. An adopted copy keeps
  the old stamp, so a later release cannot free it under a frame still in flight. Counters `reuse` / `park` / `drop`.
- Multi-pack API kept for packs outside the AFS (tests, development): `gs_pvr_attach_pack` (up to 8),
  `gs_pvr_detach_pack` (releases uploads identified from it). Hashing runs only while a pack is attached (release).
- VQ gate per class (`pvrtex.VQ_GATE`, class from the inventory path: AFS entry name, then container/file names such
  as `cp_*`, `ui_*`, `*result*`): UI 32 dB, world and characters 30 dB, particles 28 dB, `btn` never (class version
  3). Below the gate the RAM plan can still force VQ (next section). Visual check of three textures at 30.7-32.4 dB (two backgrounds, one results banner): VQ blocking barely
  visible at 2x zoom; the banner is UI-classed since class version 2.
- Button prompts (`btn`): the original and substituted sha1 of every `.svr` row of `converted/buttons/map.csv`
  (docs/BUTTONS.md) are class `btn`, never VQ: T4 -> PAL4 + ARGB8888 CLUT (exact), T8 -> PAL8 + ARGB8888 CLUT (exact,
  class version 5; the T8 view binds the unbaked PAL8 record and its CLUT goes to a palette bank at draw time), CT32
  -> 16-bit colour by alpha content (ARGB4444 for anti-aliased glyphs). Chain: `assets/tools/buttons/afs_plugin.py` is loaded after
  `pvrtex/afs_plugin.py`, substitutes the prompt leaf and calls the pvrtex converter with the substituted bytes, so
  the records, stub check and svr id come from the substituted pixels (leaf cache tag
  `buttons-<map>-svr-pvn1-svr-<pvrtex tag>`).

## RAM rule (no stored entry larger in RAM than the PS2 original)
The game holds a loaded entry twice in the worst case: the whole-file buffer of the inflated size (`func_000D6690`,
0x800 granule) and, for a package, the TextureArchive block that `func_000D1D70` (pattern `*.?vr`, 0x7A60D0) builds
from its .svr leaves (align32(8 + 40 n) + sum of align32(leaf)). Both scopes are measured; nothing is converted at
runtime.
- Formats: T4 -> PAL4 (PS2 size + 128 B of stub/block/records per leaf); baked T8 views drop their CLUT copy
  (KNOWN record, aux `0xFFFFFFFE`, -1 KiB per T8 leaf); T8 above the class gate -> VQ; `btn` T8 -> PAL8 (PS2 size).
  Remaining growth: T8 below the gate stored 16-bit (2x) and the PAL4 overhead.
- Plan (`assets/tools/pvrtex/ram_plan.py`, before the AFS stage): every distinct stored entry is rebuilt with the
  gates only and its leaves measured. Where an entry or a .svr container sum is larger than PS2, T8 leaves of that
  scope are switched to their VQ form, best PSNR first, until the scope fits or no candidate is left (class floors: ui
  26, world / chr / fx 24 dB). The exact pass rebuilds the affected entries with the plan. Output
  `PVRTEX_OUT/ram_plan.tsv` (sha1, psnr, class, w, h, saving; read by the pvrtex plugin as `FORCE_VQ`, part of its
  cache tag) and `ram_plan.txt` (summary + every entry still larger: entry delta, largest container-sum delta, .svr
  leaves grown, T8 below the floor). Forced-VQ encodes are cached in `PVRTEX_OUT/ramplan/`.
- Result (class version 5, 2,008 distinct stored entries): 133 T8 SVRs forced to VQ (PSNR min 25.8, median 29.5 dB).
  Raw PS2 929,864,737 B -> DC 690,670,400 B. Still larger than PS2: 805 entries, +178,020 B in total (603 by <= 256 B,
  189 by <= 1 KiB, 11 by <= 4 KiB, 2 above; max +4,920 B `3026_stage_model`); only 84 of them change their 0x800
  allocation (+176,128 B). Entries with a container whose .svr sum is larger: 1,027, +788,640 B summed over the
  largest container of each (PAL4 overhead, e.g. `2990_stage_model` +15,520 B over 193 leaves). Boot entries: 4217 and 4712 within PS2 in both scopes; 4198 entry -1,760 / sum +128,
  4199 -5,824 / +128, 4229 +288 / +384, 4236 and 4328 +576.
- Visual check of the six lowest-PSNR forced textures (25.8-26.2 dB: a ground and a cottage texture, the world-map
  stage labels, two media-viewer image sets): blocking visible at 2x zoom, label text legible.
- Left for the lead to decide: the PAL4 overhead cannot be planned away (no T8 left in those scopes). Shrinking it
  means a shorter record form (src/pvr parse change) and still leaves stub + block (~64 B per leaf).

## Integration (lead)
1. `git apply ports/dreamcast/src/pvr/integration.patch`. It drops `src/platform/dc_gs_pvr.c` from `SRCS` and adds
   `src/pvr/gs_pvr.c` and `src/pvr/pvr_ta.c` with `-Isrc/pvr -Isrc/platform`. Verified: the patch applies, and both
   files compile warning-free with the game's `KOS_CFLAGS`.
2. No caller changes. `dc_platform.c` (`dc_gs_pvr_init`) and `dc_ps2hw.c` (`dc_gs_gif_stream`, `dc_gs_pvr_priv_write`,
   `dc_gs_pvr_flip`, `dc_gs_pvr_bind_dt`) use the unchanged API. `dc_gs_pvr.c` changed once since 2026-12-06 (uncommitted `DC_FPU_DETECT`
   flip hook); `gs_pvr.c` carries the same hook.
3. Init also calls `pvr_set_zclip(0)`. `pvr_init` parameters are unchanged (PT list on, autosort off).
4. RAM: one TA pool of 5632 entries of 32 B (176 KiB) shared by the three lists, handed out in 4 KiB chunks in frame
   order (`TA_POOL_ENTRIES` overrides). Measured with the game's `KOS_CFLAGS` (`sh-elf-size`): `gs_pvr.o` 65,994 +
   `pvr_ta.o` 180,656 = 246,650 B bss (b9: 655,908 B, three arenas OP 384 + PT 64 + TR 128 KiB); old `dc_gs_pvr.o`
   247,852 B (OP 128 + TR 64 + PT 32 KiB buffers). Text 58.2 KiB (old 20.6 KiB).
   - When the pool or the scene / segment tables cannot take the next primitive, the batch is flushed mid-frame
     (`batch_flush`: open scenes rendered to their capture textures, drawing goes on from those captures), so nothing
     is dropped; the cost is one extra scene render + background copy and the depth buffer does not carry over (see
     open issues). `ovf` counts only a single primitive larger than the whole pool.
   - Report line: `TA pool <size> KiB (frame <most used by one batch>, peak <most ever>) flush scn <n> pool <n>`.
     Size the pool from the in-game `peak` once gameplay frames render (boot so far: 65 OP entries = 1 chunk).
5. Diagnostics: `dc_gs_pvr_report()` prints one line every 120 frames (now with the pvrtex counters).
   `-DGS_PVR_PROFILE` adds fast-path timing.
6. TA and texture DMA go through the `src/dma/dc_dma.c` queue, which the Makefile already builds (GD-ROM agent's
   `SRCS +=` line). The patch adds `PVRTEX ?= 1` (release backend, no runtime converter: 50.7 KiB text vs
   56.6 KiB; `PVRTEX=0` compiles the development converter back in).
7. Textures in the game: `assets/tools/integration_afs_full.patch` (separate from the GS patch; the two apply in
   either order, both checked with `git apply --check` from the repo root). It replaces
   `assets/tools/integration_buttons_leafshare.patch` and the AFS part of the earlier GS patch:
   - Makefile: buttons stage (`gen_buttons.py`), fixed plugin chain `AFS_PLUGINS` = pvrtex then buttons (LAST),
     `AFS_FLAGS ?= --jobs 2 --encoder 7z --leaf-share 65536`, `PVRTEX_OUT` / `PVRTEX_DEPS`. New `$(ST)/svrindex`
     stage (`assets/tools/pvrtex/svr_index.py`): writes only `converted/svr_index.tsv` (the one textures-stage output
     `gen_buttons.py` reads; same file and cache key, `convert_textures.svr_index` imported). `$(ST)/buttons` depends on
     it instead of `$(ST)/textures`, so the .DT conversion is off the gdi path (rule kept, nothing depends on it; the
     default AFS path never reads `converted/tex`: `.svr` goes through the plugin chain).
   - `build_dc_afs.py`: language fix (store the English lang-1 set, alias the Japanese bases and FR/DE/IT/ES to it),
     `load_plugins` (shared with the check), docstring.
   - `check_langalias.py --plugin ...`: expected leaves = the plugin chain's output for the English originals.
   No platform hook: `cri_adxf_dc.c`, `dc_disc.c` and the heap code stay unchanged (DCZ2 reader already applied), no
   pack is attached. `PVRTEX_OUT` (default `assets/converted/pvrtex`) holds the VQ cache; copy `build-pvr/pvrtex/vq`
   there to skip the first-build encodes.
8. RAM rule: `assets/tools/integration_ram_rule.patch` (`git apply --check` OK from the repo root against the current
   Makefile with the AICA plugin). Adds `$(ST)/ramplan` (`ram_plan.py`, texture plugins only) before `$(ST)/afs`, which
   now depends on it; the plan lives in `PVRTEX_OUT` and is part of the pvrtex leaf-cache tag, so a plan change
   rebuilds only the leaves it touches. Warm caches: 177-235 s (2 jobs, host under load). Residual per entry: `PVRTEX_OUT/ram_plan.txt`;
   check a built AFS with `tests/pvr/ram_delta.py ASSETS ONEPS2.AFS [--detail IDS]` (exit 1 while any entry is larger).

## Hardware ledger
| PS2 operation | Replacement | DC hardware | Status | Differences | Evidence |
|---|---|---|---|---|---|
| GIF PACKED/REGLIST/IMAGE parsing | stateful parser; register ids decoded once per tag | SH-4 | done | none known | pvrtest cells, both runs 12/12 |
| GS vertex kick (strips, lists, fans, sprites, lines, points) | fast path for PACKED {RGBAQ,ST,UV,FOG}+XYZ(F)2 strips/lists, written straight into the arena with MOVCA; untextured {ST,RGBAQ} strips (`PF_ST0`, the VU1 mesh layout when the direct TA path does not take the packet; VU1 agent, 2026-12-08); generic path for the rest | SH-4 -> RAM arena | done | the fast path starts a new strip only with >= 3 non-ADC vertices in the tag (otherwise generic path, same output) | bench below; 3-vertex-strip microbench |
| GS draw state (TEX0/ALPHA/TEST/FRAME...) | TA polygon header per state; re-sending an unchanged register keeps the header | TA header | done | | kind 3 bench: 6 headers for 750 strips |
| GIF -> GS transfer (PATH3) | shared chunked TA pool, one TA DMA per run of pool-contiguous chunks at flip (or mid-frame batch flush when the pool / scene table is full); SQ fallback | DMAC ch2 -> TA FIFO | done | a flushed batch loses depth continuity | submit 56-120 us/frame (DMA) vs 190-873 us (SQ); `pvrtest_flush` 12/12 with 5 flushes per frame |
| GS primitive order | in-list order kept, TR autosort off (presort); no-depth-test prims after TR/PT are promoted to TR/PT so 2D layering survives OP->PT->TR list order | ISP/TSP | done | promoted OP prims are drawn with ONE/ZERO in TR | cell (3,2) |
| Render targets (FRAME != display) | scene per target; sampling a target seals its scene and renders it to texture first (ping-pong buffers, background copy of earlier content) | PVR render-to-texture | done | RGB565 output only (alpha of 32-bit targets lost) | cell (1,2) two passes |
| Framebuffer-sourced textures | display-sized targets render to a shared 1024x512 capture texture (scaled 640x480) | PVR RTT | done | one capture pool: two different screen-sized targets sampled in one frame conflict | cell (2,2) = copy of (0,0), mean diff < 12 |
| GS Z (ZTST GEQUAL/GREATER/ALWAYS) | STQ prims: z = Q; non-STQ: z from a per-frame fit Zgs = a + b*Q | ISP depth (1/w float) | done | needs >= 5% Q spread among depth-tested STQ prims; before the fit: Z * 2^-zbits + 1e-6 | cell (3,1) boundary at x = 560; fit a=1000 b=8e6 recovered exactly |
| GS textures CT32/CT24/CT16, T8/T4 + CLUT | build-time records (assets/tools/pvrtex) stored in the asset itself (native leaves, identified by source address) or in a pack (keyed by transfer hash); T4 PAL4, T8 baked VQ/16-bit, CT32 565/1555/4444, CT16 1555 | TSP twiddled 565/1555/4444, VQ, PAL4; DMAC ch2 VRAM64 | done (test ELFs); in game after the AFS plugin is applied | T8 VQ lossy (gate per class: UI 40 dB, world/character 30, particles 28); T8 that fail VQ cost 2 B/texel; ARGB8888 palette | dev ELF: 73/73 records bit-exact vs runtime converter; `pvrtest_inl`: native leaves == original-byte path pixel for pixel (10 textures, 3 paths) |
| GS upload source lifetime (GS keeps its copy) | native-leaf uploads load their VRAM texture / copy their CLUT at transfer time; freed when a later upload or render target overwrites the GS blocks (the game's only texture release); a re-upload of the same record within the next frame reuses the VRAM (no load) | VRAM, malloc (CLUT) | done (test) | live GS copies are not evictable (like GS memory, bounded by the game's GS use); parked copies are | `pvrtest_inl` row C (staging buffer overwritten before the draw); lifetime run: release -> free VRAM back to baseline, reuse 16/16 in place and on swap |
| CLUT bank management | 64 units of 16 keyed by CLUT record identity (shared across CBPs/re-uploads); reuse after retirement, else steal a unit unused by the current frame (counted), else drop (counted) | palette RAM | done | stolen unit may show in an in-flight frame; T8 never uses palette RAM | pressure run: 0 steals, 0 full, 12/12 |
| GS memory (4 MiB) | texture VRAM budget + LRU eviction of re-creatable views whose frames retired; frees deferred until retirement | 8 MiB VRAM | done | budget is soft: textures still used by unretired frames are kept | pressure run: 252 evictions, 12/12 |
| ALPHA blend | Cs/Cd/0 x As/Ad/FIX -> PVR src/dst factors | TSP blend | partial | subtractive and other combinations approximated (SRCALPHA/INVSRCALPHA, warned); Ad treated as 1; no overbright | cell (1,1) |
| Alpha test GEQUAL/GREATER | PT list, ALPHA_REF 0x80 | PT list | partial | LESS/LEQUAL/EQUAL ignored; ref fixed at 0x80 | cell (2,1) |
| Fog (FGE) | vertex fog via offset colour alpha | TSP vertex fog | partial | fog table not programmed from FOGCOL yet | not tested |
| Scissor | PVR user clip (32 px tiles, rounded outward) | TA user clip | partial | tile granular | cells clip correctly; no finer test |
| CLAMP | REPEAT / CLAMP per axis | TSP UV clamp | partial | REGION_* modes not emulated | |

## Depth calibration (math)
GS Z is written by the game as a window-space value, typically Z = A + B/w or a similar affine function of 1/w. The
PVR ISP compares a float 1/w per vertex: larger means nearer, with GEQUAL/GREATER.
- STQ primitives carry Q = 1/w, so the PVR z is Q directly. This is exact up to the scale, which the ISP does not need.
- For depth-tested STQ vertices with Q > 0, the frame's extreme pairs (Qlo, Zlo) and (Qhi, Zhi) give
  b = (Zhi - Zlo) / (Qhi - Qlo) and a = Zlo - b * Qlo. The fit is accepted when b > 0 and Qhi - Qlo >= 0.05 * Qhi.
- Non-STQ primitives (UV sprites, untextured geometry) get z = (Zgs - a) / b, clamped to >= 1e-8. They then compare
  in the same 1/w space as the 3D scene.
- Before the first valid fit: z = Zgs * 2^-(32|24|16) + 1e-6, by ZBUF.PSM.
- The background plane is z = 0 (`pvr_set_zclip(0)`).
- The fast path tracks the extremes per call and solves once. This is equal to per-sample solving, because the spread
  test is monotonic in the extremes. It differs only when the final extremes give b <= 0 after an intermediate pair gave
  b > 0.
- Test (cell (3,1)): GS Z = 1000 + 8e6 * Q. Plane A (STQ, Q 1 -> 0.25) and plane B (non-STQ, Q 0.25 -> 1) cross at the
  cell centre. The fit returns a = 1000.0 and b = 8000000.0, and the boundary is at x = 560 in the capture.

## Resource retirement
- `frame_no` counts on-screen submissions. At each one, the KOS flip count is snapshotted.
- Frame f is retired once 3 more flips have been counted (`GS_PVR_FLIP_MARGIN`). At submission, at most two earlier
  on-screen renders can still be unflipped: one rendered and waiting for vblank, one queued.
- This is safe when other code submits KOS scenes directly. The earlier rule, "flips since init", was not: the test's
  two direct-KOS microbench scenes made in-flight textures look retired. The new pressure run caught this as corrupted
  checker cells, and the fix brought them back to 12/12.
- Cost: resources live up to two frames longer.

## Measurements (flycast emulator model; not real hardware)
Calibration in the same ELF: about 1 cycle per instruction, 8 ALU ops = 50 ns, FDIV = FSRRA = 10 ns. Caches are not
modelled. DMA is near-instant. Every number below needs a physical-DC check: cache misses on GIF input, real DMA
bandwidth, and dual issue.

| Workload (per frame) | gif+convert | TA submit DMA / SQ | entries |
|---|---|---|---|
| 2000 STQ tris, GEQUAL, 100-tri strips | 1069 us | 67 / 189 us | 2046 |
| 6000 same | 3112 us | 55 / 520 us | 6126 |
| 10000 same | 5151 us (0.50 us/vertex) | 55 / 846 us | 10206 |
| 6000 STQ tris no z test (kind 1) | 2725 us | 55 us | 6126 |
| 6000 Gouraud untextured (kind 2) | 2568 us | 55 us | 6126 |
| 6000 tris in 750 8-tri strips + per-strip A+D TEX0/TEST (kind 3) | 7670 us | 55 us | 7506 |
| 6000 tris in 750 8-tri strips (kind 4) | 5940 us | 55 us | 7506 |
- Per-tag costs: an A+D block (tag + 2 unchanged registers) costs 1.52 us. A 3-vertex STQ strip with its own tag + PRIM
  costs 5.47 us, so per-strip overhead is about 4 us.
- Optimisation history, 10000-tri gif+convert: 17.7 ms initially, then 7.4 ms with branch-free per-layout loops and
  no memcpy, then 5.15 ms with split functions, a precomputed constant block and fast strip starts. The kind 3 workload
  went from 15.6 ms to 7.7 ms.
- Arena write (MOVCA + 7 stores) costs 86.6 ns/vertex, plus an 18 us write-back per 384 KiB. Direct SQ to the TA costs
  171.7 ns/vertex.
- PVR render times are emulator-reported: 7.5 ms for the full-screen benches, 2.5 ms for the test scene.
- VRAM in the test scene (steady state):
  - 5,188,352 B free after `pvr_init`.
  - Textures 40,960 B. Render targets 1,114,112 B: the 1 MiB shared screen capture plus 2 x 32 KiB for a 128x128
    offscreen ping-pong.
  - Deferred frees 0. Free 4,032,968 B.
  - Palette: 4 new, then hits.
- Pressure run: textures 155,648 B (peak 163,840 B) under the 24 KiB soft budget. 266 conversions, 252 evictions,
  4 baked CLUTs, 0 allocation failures.
- Texture conversion after removing per-texel divisions averages 4.2 ms per texture in the normal run (6 textures,
  including two 128x128 SVRs; 5.2 ms before) and 2.5 ms in the pressure run (mostly 64x64). This is still slow and is
  listed under open issues.

### Build-time textures and DMA (2026-12-08, emulator)
| Metric | Before (runtime conversion) | After (build-time pack) |
|---|---|---|
| Per texture, normal run (6 textures, 61,440 B native) | 8.1 ms convert+upload (48,607 us / 6; `pvrtest_conv.elf`, T8 baked at runtime) | 15 us native upload avg (DMA 4, SQ 2) + hash 13.4 us/KiB of transfer (53,376 B: 0.71 ms total) |
| Pressure run (252 evictions) | 2.5 ms per re-conversion (phase 1) | 20 us per re-upload (71 uploads, 593,920 B, DMA 69) |
| Upload byte copies in RAM | every upload copied (<= 1 MiB each) | none (streaming hash; dev builds keep the copy) |
| Test texture VRAM | 40,960 B (T8 as PAL8 + bank) | 61,440 B (T8 baked 16-bit: both test T8 fail the VQ gate) |
| Backend text (game flags) | 56.6 KiB with converter | 50.7 KiB release |
| TA submit 65/196/327 KB | KOS DMA 55-67 us | dc_dma queue 56 us (SQ 190/520/846 us) |

Inventory (`pvrtex.py svr`, 2 jobs, 19 min cold incl. 2877 VQ encodes; VQ cached for reruns):
- 9,153 unique SVRs (265,080,576 B) -> pack 225,501,984 B (records 14,623: 8,907 TEX, 5,671 CLUT, 45 covered).
- TEX: T4 PAL4 6,101; T8 VQ 1,675; T8 baked 16-bit 1,202; direct 16-bit 175 (CT32 98, CT16 77 incl. 6 banded).
- Native VRAM if every texture were resident: 226,145,280 B (original GS bytes 265 MB).
- Coverage: 9,153 / 9,153 unique and 36,841 / 36,841 manifest svr rows converted, 0 partial, 0 failed (first run:
  48 rows failed = 6 banded 512x512 CT16 uploads; fixed by banded records). Rerun with warm VQ cache: 5 min 19 s.
- Palette data: 2,870 of 2,877 256-colour CLUTs distinct; 682 of 4,054 AFS entries hold > 4 of them (max 47);
  2,801 of 6,101 16-colour CLUTs distinct; 50 AFS entries hold > 60 (max 197).
- VQ quality sample (24 random T8): PSNR median 35.5 dB, UI 24-33 dB, backgrounds 34-45 dB; 0.45 s per encode.

### Native leaves (2026-12-08; AFS on the host, test ELF in the emulator)
AFS measured with `build-pvr/afs/run.sh` / `run_pvn.sh`: the same `build_dc_afs.py --jobs 2 --dedupe` on the same
extracted data, without and with `--plugin assets/tools/pvrtex/afs_plugin.py` (shadow assets dir, nothing written to
`assets/converted`). Raw = inflated entry = the buffer the game allocates for a whole-entry load.

| Metric | Original leaves | Native leaves | Change |
|---|---|---|---|
| ONEPS2.AFS file, 7z (Makefile `AFS_FLAGS` encoder) | 331,735,040 B | 255,522,816 B | -76.2 MB (-23.0%) |
| ONEPS2.AFS file, zlib-9 | 348,749,824 B | 265,560,064 B | -83.2 MB (-23.9%) |
| Raw bytes of stored entries | 928,764,736 B | 731,673,152 B | -197.1 MB (-21.2%) |
| .svr leaves (17,270) raw | 487,216,768 B | 265,501,152 B | -45.5% |
| .nep leaves (514) raw | 51,781,216 B | 73,544,896 B | +42% (phase-3 in-place form; chunk rewrite since: +0.2%, see below) |
| Boot/menu entries raw | bootmenu 135,104; title_common 2,059,552; mainmenu 1,891,424 | 100,064; 1,184,832; 1,010,976 | -26%, -42%, -47% |
| Largest entries raw | stage_model 4,042,208; sonic_always 3,693,920 | 3,980,288; 3,701,024 | -1.5%, +0.2% |
| Entries that grow most | ui_media_viewer (T8 thumbnails at 23-26 dB stay 16-bit) | +1,135,968 B | |

Per class (6,752 distinct .svr in stored entries; leaf / original raw bytes): world 4,152 assets 0.43 (T8: 1,907 VQ,
148 16-bit), UI 2,498 assets 0.96 (T8: 241 VQ, 321 16-bit; T4 PAL4 1,857 = original size; CT32 halved), characters
102 assets 0.86. With the UI gate at 40 dB UI leaves were 1.21x the original (499 T8 16-bit): 32 dB was chosen.
Leaf conversion: 2 min 22 s for the whole AFS with warm VQ cache and empty leaf cache (2 jobs).
Cross-entry duplication among stored entries (original bytes): .svr 17,193 leaves / 6,752 distinct, 261 MB raw
duplicated; .nep 514 / 44 distinct, 47.8 MB duplicated. Native leaves are deterministic per original leaf, so
`build_dc_afs.py --leaf-share` (build agent's choice of flags) dedups them exactly as before.

Runtime (`pvrtest_inl.elf`, emulator): 43 native-leaf transfers (622,570 B, never read) identified, CLUTs copied and
textures preloaded into VRAM (589,440 B) in 359 us total, 17 stub hash checks; the same textures from original bytes:
26 hashed transfers (591,861 B) 8,463 us of hashing before any upload. Rows A/B/C identical pixel for pixel for all
10 textures (VQ, PAL4 with CT32 and CT16 CLUTs, CT32, CT16-in-CT32, 8-transfer mip chain, 2-band 512x512, two
.nep-embedded); negative cases rejected (1 + 1). The emulator's DMA is near-instant, so the preload time needs a DC
check.

Lifetime (`pvrtest_inl.elf`, emulator, after frame 30; rows B + C = 16 native textures, 589,440 B VRAM):

| Step | Native VRAM | Loads (DMA + SQ) | Reuse | pvr_mem_available |
|---|---|---|---|---|
| loaded (first upload) | 589,440 | 16 | 0 | 4,024,808 |
| GS overwrite (plain uploads over the blocks) | 0 (589,440 parked) | | | |
| + 8 frames | 0, park 0, dropped 16, deferred 0 | | | 4,614,760 (+589,952) |
| reload | 589,440 | +16 | +0 | 4,024,808 |
| re-upload in place | 589,440 | +0 | +16 | 4,024,808 |
| swap (overwrite + reload in one frame) | 589,440 | +0 | +16 | 4,024,808 |
| release again | 0, park 0, deferred 0 | | | 4,614,760 (= baseline) |
| final reload (screen check) | 589,440 | +16 | | 4,024,808 |

MISS +0, fail +0; texture VRAM total 1,162,688 -> 573,248 on release and back. The final screen (drawn from the last
reload) passes `check_inl.py` 10/10 rows A == B == C; `pvrtest` and `pvrtest_pressure` (132 LRU evictions) 12/12.

### Full AFS configuration (2026-12-08; host, `integration_afs_full.patch`)
PVN1 native leaves + Dreamcast button prompts (chained) + `--leaf-share 65536` (DCZ2) + language fix, built with the
patched `build_dc_afs.py` in a shadow assets dir (`build-pvr/afsfull`, script `run.sh`), same
extracted data, `--jobs 2`. The machine ran other agents' jobs at the same time (load average 12-15 on 4 threads),
so wall times are upper bounds.

| ONEPS2.AFS (7z) | Bytes | vs current |
|---|---|---|
| current pipeline (`--dedupe`, PS2 leaves) | 331,735,040 | |
| PVN1 only (`--dedupe`) | 255,522,816 | -76.2 MB |
| leaf-share + buttons + language fix, PS2 leaves (build agent, BUILD_PERF.md) | 200.3 MB | -131.4 MB |
| **all four** (176 share groups, 22.1 MB shared streams, 422 DCZ2 entries, extra reads p90 1 / max 8) | **155,521,024** | **-176.2 MB (-53.1%)** |
| same with the phase-3 in-place .nep form | 155,539,456 | |

| Check | Result |
|---|---|
| `afs_equiv` (dc_inflate) vs a zlib `--dedupe` DCZ1 reference built with the same plugins and fix | OK, 4,783 ids, 4,231 DCZ1 + 552 DCZ2, 1,237.4 MB decoded, 0 mismatches |
| `check_langalias.py --buttons --plugin pvrtex --plugin buttons` | PASS: 3,085 returnable ids, 0 failures, 636 button substitutes, 23,547 plugin conversions (negative control on the PVN1-only AFS: FAIL, 3,067) |
| `tests/pvr/check_btn_pvn.py` (leaves walked from the AFS) | PASS: 17,192 PVN1 .svr leaves, 0 PS2-prompt originals; 110/110 prompt textures equal `leaf_svr(substitute, 'btn')`, stub check OK, no VQ, decode exactly to the substitute in PVR form (74 PAL4, 36 ARGB4444); `check_buttons.py` on the decoded pixels ALL PASS, 264 prompts |
| `pvrtest_inl` (emulator) with a real chunk-list .nep (texture, particle, texture, end; 2nd texture chunk moves 3136 -> 3264) | 10/10 rows A == B == C, inl 43/43, negative 1 + 1, MISS 0, fail 0 |
| cached rebuild | output identical (cmp) |

Raw (inflated, distinct extents, = what a whole-entry load allocates): 928,764,736 -> 709,092,128 B (-23.7%; the
stored set now holds the English entries instead of the Japanese bases). Leaves: .svr 482,270,112 -> 262,819,328
(-45.5%); .nep 51,781,216 -> 51,892,608 (+0.2%; in-place form 73,544,896, +42%); .fco 10 substituted. Entries:
bootmenu -24.5%, title_common -42.5%, mainmenu -46.5%, stage_model -0.8 to -29%, sonic_always +0.2%,
ui_media_viewer +46.3% (+1,204,960 B: UI T8 thumbnails below the 32 dB gate and prompt textures stay 16-bit).
Stage time: uncached (empty afs_cache and leaf_cache, warm VQ cache) 24 min 14 s wall (measured before the .nep chunk rewrite,
which changes 44 distinct leaves; a repeat under load average 19 was stopped); .nep converter change only 2 min 42 s;
fully cached 2 min 30 s (46 CPU-s). A cold VQ cache adds the ~3,300 T8 encodes (~0.45 s each, 2 jobs).
`svrindex` stage (`svr_index.py`, replaces the .DT textures stage on the AFS path): `--rescan` 6 min 14 s wall (35,399
.svr hashed, 9,153 unique; idle IO class, load average ~12), cached 3-8 s; output identical (cmp) to the textures
stage's `converted/svr_index.tsv`.

### RAM rule (2026-12-08; host, shadow `build-pvr/afsfull`, plan class version 5)
AFS built with the planned plugin chain (pvrtex WIP + buttons, `--jobs 2 --encoder zlib --leaf-share 65536`,
11 min 34 s wall with an empty leaf cache for the planned tag, load average ~9): 159,256,576 B, 690.7 MB inflated
(= the plan's figure).

| Check | Result |
|---|---|
| `tests/pvr/ram_delta.py` (2,213 distinct id/extent pairs) | PS2 960,740,041 -> DC 718,608,800 B; larger: 830 pairs, +179,748 B (max +4,920 `3026_stage_model`, +4,376 `3433_havok_A`); larger 0x800 allocation: 84 distinct sources, +176,128 B |
| boot entries `--detail` (inflated) | 4217 -69,888 B, 4712 -15,072, 4198 -1,760, 4199 -5,824, 1 -7 (no texture), 4229 +288 (3 PAL4 x +128 .svr), 4236 / 4328 +576 (6 leaves x +128, ui_key_00/01 PAL8); the three larger ones keep their 0x800 allocation (0x25800, 0x12800) |
| `check_btn_pvn.py` | PASS: 17,192 PVN1 .svr leaves, 0 PS2-prompt originals; 110/110 prompt textures exact (PAL8 34, PAL4 74, ARGB4444 2); `check_buttons.py` ALL PASS, 264 prompts |
| `check_langalias.py --buttons --plugin pvrtex --plugin buttons` | PASS: 3,085 returnable ids, 0 failures, 636 button substitutes, 23,547 plugin conversions |
| planner rerun | plan identical (cmp); 61 entries still larger hold a T8 whose VQ form is below the floor |

### Real-asset stress (2026-12-08, emulator; `tests/stress`)
Real game content through the game's src/pvr path. `tests/stress/mk_stress.py` reads the DC ONEPS2.AFS
(build-pvr/afs/pvn_zlib.AFS). It decodes the Ninja .sno meshes: VIF1 positions, colours, UVs (V2-16 4.12 or V2-32),
with node transforms applied. Textures are the PVN1 leaves the game loads, uploaded through the game's own GS transfers
(DMA REF in place). The blob is `build-pvr/stress/scenes.bin` (game data, git-ignored).

`stress.c` is a CPU stand-in for VU1: it transforms on the CPU and emits PACKED ST/RGBAQ/XYZF2 strips. It sets ADC on
the first two vertices of each strip and on clipped vertices. Phases 8-10 instead use the VU1 agent's corpus through
translated VU1 microcode (VIF1 -> dc_vu1 -> XGKICK).

The run uses 12 phases x 8 frames, 3 of them warm-up. One PNG per phase.
```
python3 -B tests/stress/mk_stress.py build-pvr/afs/pvn_zlib.AFS build-pvr/stress/scenes.bin --vmc build-vu1/meshes/corpus.json
tools/memguard.sh 1500 make -C tests/stress V=_all XFLAGS='-DPHASE_FRAMES=8 -DWARM=3' [PVRSRC=<wip dir>]
sh-elf-strip -o build-pvr/stress/stress_all_s.elf build-pvr/stress/stress_all.elf   # flycast refuses ELF files > 16 MiB
SYM_ELF=build-pvr/stress/stress_all.elf PNGF=6 tests/stress/run.sh build-pvr/stress/stress_all_s.elf build-pvr/stress/run_all
```
`STRESS_PASSES` (opaque / transparent mask), `STRESS_WALL_TEST` and `TA_POOL_ENTRIES` select diagnosis variants.
`tests/stress/preview.py` is an untextured host z-buffer reference of the same camera.

Per frame, HEAD vs `build-pvr/adc_fastpath.patch` (ADC inside strips on the fast path). Times in ms:

| Phase | verts / strips | TA B/frame | flushes | frame HEAD / ADC | GS backend HEAD / ADC (us/vertex) | transform | area op / tr (screens) |
|---|---|---|---|---|---|---|---|
| 0 stg061 1x | 94,341 / 12,931 | 2,800,172 | 15 | 334 / 221 | 243 / 131 (2.58 / 1.38) | 91 | 59.1 / 21.6 |
| 1 stg061 2x | 193,044 / 26,686 | 5,654,553 | 32 | 680 / 442 | 495 / 256 | 185 | 122 / 42 |
| 2 stg061 4x | 391,176 / 54,036 | 11,326,092 | 64 | 1374 / 882 | 1001 / 508 | 373 | 226 / 71 |
| 3 stg061 overview | 140,347 / 19,964 | 4,516,160 | 25 | 501 / 335 | 364 / 197 | 137 | 0.9 / 0.9 |
| 4 stg174 | 22,305 / 1,024 | 577,248 | 3 | 56 / 44 | 36 / 24 | 20 | 25 / 30 |
| 5 stg031 | 38,727 / 6,670 | 972,038 | 5 | 160 / 115 | 121 / 76 | 39 | 16 / 1.9 |
| 6 texture wall (425) + stg061 | 97,622 / 13,744 | 2,688,371 | 15 | 689 / 577 | 584 / 472 (incl. 244 upload) | - | 61 / 20 |
| 7 16 Sonic + stg061 | 189,605 / 19,612 | 5,831,609 | 33 | 571 / 406 | 392 / 226 | 179 | 64 / 16 |
| 8 VU1 stg174 terrain | 22,597 / 1,022 | 725,753 | 4 | 293 / 295 | 31.7 / 33.6 (1.40 / 1.49) | 262 VU1 (11.6 us/v) | - |
| 9 VU1 terrain 4x | 90,388 / 4,088 | 2,900,864 | 16 | 1171 / 1180 | 129 / 136 | 1043 VU1 | - |
| 10 VU1 16 Sonic + terrain | 116,885 / 7,374 | 3,749,222 | 21 | 964 / 976 | 117 / 129 | 847 VU1 | - |
| 11 stg061 draw dist E/3 | 29,382 / 4,533 | 721,088 | 4 | 114 / 71 | 86 / 42 | 28 | 42 / 18 |

Across all phases:
- VRAM textures are 0.9-1.7 MB resident, with 0 evictions and 0 GS upload bytes per frame in steady state.
- `ovf` is 0. TA wait is 8 us and TA submit about 1.1 ms (DMA).
- `pal full` is 0 until phase 5. stg031 then fails 24 palette binds per frame (104 T4 textures drawn > 64 PAL4 units).

Screenshots checked (`build-pvr/stress/run_all/ram_<p>006.png`, `run_p11bigu/ram_011010.png`):
- Single scene with the 2 MiB pool, phase 11, 696 KiB of TA: correct. Sky dome with clouds, sea, islands, thatched huts,
  bridge, flowers, the same layout as the host preview. One distant band shows horizontally smeared UVs.
- The same view with mid-frame flushes (normal 176 KiB pool, phases 0/1/2/11): the later TR batches (sea planes) cover
  the earlier opaque geometry, so the islands and huts are gone. The cause is depth loss across a flush, the first
  real-data evidence for that open issue.
- 2 MiB pool with 2.8 MB in one scene (phase 0): completely black. One scene above the 768 KiB vertex buffer does not
  render; that is a hard per-scene cap.
- Phase 5 (stg031 city), phase 6 (wall), phase 7 (16 Sonics): plausible.
- Phases 8-10 (VU1 terrain): one large black shape in the middle (VU1 data path; reported to the VU1 agent).

Bottlenecks, ranked:
1. TA input per frame vs one scene. stg061 at 1x is 2.8 MB/frame: 15 flushes, so 16 renders plus 15 background copies,
   and wrong pictures (depth loss). The pool is 176 KiB; the hard per-scene cap is the 768 KiB vertex buffer. Even the
   E/3 draw distance needs 721 KB.
   - Needed: the game's own visibility at this rate is unknown. Streaming of the open scene (prototype
     build-pvr/wip2: OP only, 180 spills, 0 fewer flushes, because stg061 geometry is in PT, see 3).
   - Needed also: a pool closer to the cap (RAM cost).
2. Backend CPU. HEAD costs 2.58 us/vertex on stg061 (7.3 vertices/strip). Of each strip's vertices, 41% took the
   generic path because ADC sat on the first vertices. The ADC patch brings this to 1.38 us/vertex (-46..51% on stage
   phases; VU1-output phases +6..10%). At 30 fps this is still about 130 ms for 94k vertices. Next steps:
   - the VU1 agent's direct-TA hook (no GIF parsing);
   - per-strip overhead.
3. All stage materials use the PT list. TEST 0x5000d = ATE GREATER AREF 0 and 0x507fd = AREF 0x7F, so 100% of stage
   opaque geometry is punch-through. That costs PT sorting on real hardware and blocks OP streaming.
   - Proposal: an alpha test that cannot fail goes to OP. That covers AREF 0, a texture with no alpha-0 texel (565,
     or a palette without alpha 0) and vertex alpha > 0. Only 12 stg061 vertices have alpha 0.
4. Palette RAM. stg031 draws 104 PAL4 textures per frame (1,664 entries > 1,024), so 24 binds per frame fail and those
   textures are not drawn. Fix options:
   - reload palettes per scene (palette writes deferred to scene submit);
   - build-time VQ for the overflow T4 textures.
5. Fill. Opaque 59 and translucent 21.6 screens per frame on stg061 at 1x (all meshes in the frustum, no game culling).
   The translucent part is mostly sea planes.
6. VU1 microcode (VU1 agent): 11.6 us/vertex on terrain, 8x the GS backend cost.

## Open issues
- RTT output is RGB565: the alpha of 32-bit render targets is lost. ARGB4444 output would need an FB_W_CTRL switch per
  scene.
- After a scene split, depth is not restored: the background copy carries no depth. Planned: replay the OP prims of
  the earlier part. The same holds for a mid-frame batch flush (TA pool or scene table full): later depth-tested
  geometry no longer sees the earlier part's depth. Counted on the report line (`flush scn / pool`).
- Present rule (b14, 506252b9): every DISPFB write presents what was drawn since the last present. Game scheme (b14
  GS-DISP log, b15 scene trace): offscreen + copy. The frame is drawn into FBP 0x000 (CT32, FBW 8 = 512x448), copied
  by 20 TR sprites of 32 pixels into FBP 0x070 (CT16 640x448, XYOFFSET y 0 / 8 per field), DISPFB1 = 0x070 once per
  frame (func_004FF8F0, a 64-bit store = two priv_write calls: the low word presents, the high word is an empty flip).
  No partial redraws, no DBX/DBY flips.
- Clear-only scenes (fix16, 2026-12-08): after the copy the game clears FBP 0 for the next frame in 32-pixel columns.
  Before: the clear was a second RTT scene with a full-screen capture copy, and the next frame's scene began with
  another copy of that capture (b14: rtt 2495 / bgcopy 2494 in 1320 frames). Now: clear pieces (opaque untextured
  sprites without depth test, full target height, one colour, gapless from x = 0) are tracked per scene against the
  target's GS extent (FBW * 64, not the 640-pixel PVR size); a scene made only of them is not rendered, the target
  keeps the colour (tgt_t.flat) and its next scene starts with a flat untextured quad; a flat target that is sampled
  first gets a capture of its colour. Per frame: 1 RTT, 0 copies, 1 flat quad (pvrtest_disp frames 60..99).
  Report line: `scenes (rtt, bgcopy, flat bg, clear-only)`; per frame in gs_pvr_stats.
- Parked native-leaf textures age per presented frame (fix16). With the b14 rule the empty second DISPFB write aged
  them too, so a texture released in frame N was freed before its re-upload in frame N+1 (b14: reuse 3569 of 32772
  uploads, drop 12805).
- Non-square PSMT4 textures (fixed in `build-pvr/swizzle.patch`, 2026-12-08). Game textures of >= 128x128 are uploaded
  as PSMCT32 (w/2, h/4) in GS memory order. `svr.map4` (build-time converter, host decoder) and the GS_PVR_DEV_CONVERT
  copy in gs_pvr.c used min(w, h) as the row stride. That is right only for square textures: 234 unique SVRs (579
  paths, 277 AFS entries) had scrambled pixels. Example: the Yes/No dialog labels `ui_fs_12` / `ui_fs_13` (256x128,
  4217_ui_file_select.sncp; b15 no-memory-card dialog). Now each 128x128 texel page is the 64x32 CT32 page at the same
  page position. `tests/pvr/test_swizzle.py` checks map4 and map8 against the GS manual block and column tables, for
  every size from 128 to 1024.
- Remaining caveat: a present does not keep the displayed buffer's content into the next frame.
- A third re-render of the same target in one frame can overwrite a buffer that is still waiting to be sampled.
- Sampling the previously displayed buffer (previous frame) is unsupported. So are PSM reinterpretation of targets
  (for example a T8 view of CT32), Z-buffer sampling, and offscreen targets larger than 640x480.
- Blend approximations, alpha-test modes, fog table and REGION clamp: see the ledger.
- UV-mode prims with varying Z get perspective-correct interpolation.
- Per-strip overhead (about 4 us in the emulator) dominates scenes made of short strips (not addressed in the
  build-time texture task). Next candidates:
  - build the fast-path tag key without 64-bit tag arithmetic;
  - an async double-buffered arena, so DMA overlaps the next frame's build.
- Native leaves are verified with synthetic SVRs only (`pvrtest_inl`); the game has not booted far enough to load a
  texture. First in-game check: the report line's `pvn` counters (identified transfers, stub checks, `bad`, preload
  `fail`) and `miss` = 0.
- Button prompt textures (class `btn`, never VQ): the 34 T8 ones are PAL8 (exact colours, 1 B/texel = the PS2 size;
  baked 16-bit doubled `ui_key_00` 33,824 -> 65,696 B and kept 4236 / 4328 / 4712 larger than PS2); the 2 CT32 ones
  are ARGB4444. Each PAL8 needs one of the four 256-entry palette banks while drawn (`ui_mainframe`: ui_key_00 +
  ui_key_01 = 2 banks; PAL4 units fill from the top). In game: `pal full` must stay 0 (a full bank table leaves the
  texture undrawn in release builds).
- Live native-leaf VRAM (the GS copy of a texture still in GS memory) is not evictable: it is the only copy once the
  source buffer is reused, and the game never says it is done with it. It is freed when the game overwrites the GS
  blocks, so it is bounded by what the game keeps in GS memory (4 MiB minus frame buffers), x2 for T8 textures
  stored as 16-bit. Parked copies (released, kept 2 flips for reuse) go first under pressure. If VRAM still runs out
  the preload fails (counted `fail`) and the texture is missing until re-uploaded. In game: watch `vram` / `park` /
  `reuse` / `drop` on the report line; a high `drop` with re-uploads more than one frame apart would argue for a
  longer park window (memory vs DMA trade, no behaviour change).
- T8 textures that stay 16-bit (below their class gate, in scopes that the RAM plan did not need to shrink, or below
  the plan's floor) cost 2 B/texel in RAM and VRAM (PS2: 1 B/texel). PAL8 keeps 1 B/texel and is used for the 34
  `btn` T8 prompts; for the rest it needs one of the four 256-entry palette banks per distinct CLUT in every frame,
  which the build cannot guarantee (several entries are live at once), and a failed bank would need a runtime colour
  bake. Revisit with the in-game `pal full` counter.
- The DMA preload of native-leaf textures waits for completion (source may be reused). Real-hardware DMA vs store
  queue throughput decides whether DMA is worth it there.
- PS2 mipmaps (11 df 0x61 files) are covered but not used: the backend samples level 0. PVR mipmaps need square
  textures.
- `assets/tools/svr.py` pf 8 decoding (red/blue swap, CT16-in-CT32 order): fixed by the build agent in the working
  tree (2026-12-08, uses `pvrtex.ct16_in_ct32`). The native leaves never used svr.py's colour decoding.
- All timings are emulator numbers. Physical-DC verification is still pending.
