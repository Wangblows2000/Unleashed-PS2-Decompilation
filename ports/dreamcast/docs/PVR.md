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
    `func_00504520` (texture flag 2: uploads from a cached COPY of the payload, `func_005041B0`, see below), CSD
    `func_004F64E0` (memcpy of the whole SVR into a shared staging buffer, upload, obj+0x30 = 0),
    `NeParticle_Texture_vfunc02` (payload = embedded SVR + 0x20). obj+0x30 is read by `func_00528400` /
    `func_00524E00` (GS residency re-uploads), which pass it to the same packet builders.
  - Packet builders `func_00534AB0` / `func_00535080`: the payload pointer is only handed to `func_00534F30`
    (stored into the DMA tag, `sw t3, 0x74`) / `func_00538C00` and advanced by CLUT/level sizes; never dereferenced.
  - So the payload is read only as a DMA REF source (and copied whole by the CSD path). On DC the DMA walker
    (`dc_ps2hw.c`) passes REF sources zero-copy to `dc_gs_gif_stream`, so the backend sees the source address.
  - Payload cache `func_005041B0(key = payload, size, name)` (only caller `func_00504520`; size = GS payload bytes from
    the header, `func_005344D0`): map (key, name) -> `Heap_Alloc(size)` + `memcpy(size)`, refcounted, freed by
    `func_005042D0`; `func_00504520` uploads from the returned copy (flag 0x8000). The size is the ORIGINAL payload,
    not the leaf: native data past it (baked T8 16-bit = 2x, T4 bake 4x, the PAL4 tail ~128-160 B, .nep blocks
    appended to the leaf) was cut off and the upload DMA'd heap bytes into VRAM (title screen 2026-12-08: blocky
    tiles on the castle (Werehog chara01_00/01 ARGB4444 256x256), the horizon (gaia01/02) and the START GAME /
    OPTIONS labels (sys00), right halves garbage; `HEAP_ALLOC TEMP 0x10200 / 0x10400` from 0x8c114c06 =
    `func_005041B0`). b19 AFS scan: 6742 of 6743 baked leaves and 13873 of 14792 PAL4 / direct leaves exceed their
    span; VQ leaves fit. Fix: `__wrap_func_005041B0` (gs_pvr.c, `ld --wrap`, Makefile GAME_WRAPS) sizes the copy with
    `gs_pvr_leaf_bytes` (stub + block + data; never below the GS size: VQ leaves end inside it) and moves an appended .nep block
    behind the stub of the copy. Test: `pvrtest_inl` row D (the copy, mocked `__real_func_005041B0` with heap garbage
    after the block); its cells are also compared with the host decode of each leaf (`check_inl.py RUN INL_DIR`),
    including a baked-T4 128x64 ARGB4444 VQ with an 80-entry codebook and a 64x128 VQ. In game (b19 + this fix,
    `build-pvr/game/build_lc19.sh`): title, SELECT FILE thumbnails and the highlighted Options row are clean. The
    rectangular small-codebook VQ textures there (ui_fs_11, ui_mf_02/03) were never the fault: loads read back exact,
    the binds match their records and VRAM stays intact (diagnostic build `build-pvr/game/lc19d`).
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

## Texture diet (non-UI textures stored smaller; build time only)
User directive 2026-12-13: every non-UI texture may be stored at down to 1/5 of its resolution per side (goal: 33 ms
frames on stock 16 MiB). Texture bytes cost VRAM (squeezes the VRAM L2 code cache), game-heap pages of the stage file
buffers (ANON paging) and VRAM load CPU. Policy (`pvrtex.DIET`, power-of-two PVR sizes; each side keeps >= 8 texels):
- 'world' (stage textures, enemies, gimmicks, havok sets, 3D NPCs) and 'fx' (.nep particles): larger side >= 256 (the
  heaviest views, ~14% of the converted bytes) -> 1/8 per side (1/6 is no PVR size; 1/8 is the next step beyond 1/5),
  128 -> 1/4 per side (1/16 texels), 32 / 64 -> 1/2 per side, smaller: full. 'chr' (sonic / evil / ssonic packages, 21 unique
  SVRs, 140 KB): 1/2 per side. 'ui' and 'btn': never. A full-size VQ form that is smaller than the reduced one wins
  (T8 64x64: 1.5 KiB VQ vs 2 KiB 32x32 16-bit).
- Game-visible layout unchanged: the SVR header (PVRT size / length -> mip count), the upload packets, every transfer's
  key and byte count, TEX0 TW/TH and the GS addresses stay the original; only the record's data and fmt bits 0-3
  (`PVTX_FMT_NS`) change. gs_pvr.c normalizes UVs by TW/TH and sizes the PVR texture from the record (no runtime change
  was needed: shifts up to 3 per axis were already supported). Filter: box, alpha-weighted colour; binary alpha stays
  binary (coverage >= 0.5). Mip levels > 0 carry no data (backend samples level 0).
- UI class from the SOURCE CONTAINERS (`pvrtex.path_class`): entry extension (.sncp CSD projects, .fco/.fte font
  sheets, .gif/.snm UI packages), any entry / nested container whose name has a UI token (ui, csd, *cp sets such as
  sonic_ncp / evil_bcp / common_ecp / cp_so_result, cnv / tbg town screens, exbg / gallery / movie / edtxt extras,
  text / sheet / talk / converse / telop / tutorial / call / info pages, result / goal / start / pause / gameover /
  continue / caution / loading / save / option / mission screens, radar / gauge / cockpit / pointer / lockon / popup /
  qte HUD, title, world map, chip), else a leaf named as UI (ui_ / cp_ / bcp_ ... prefixes, text-page tokens; container
  tokens are too broad for leaves: eu_st_window01 is a wall). A texture shared with any UI context stays UI. Inventory
  (unique SVRs): ui 6,693 (376 MB native), world 2,439 (41.3 MB -> 2.85 MB), chr 21 (140 KB -> 35 KB). The old
  prefix classifier left 6,515 of 35,399 inventory paths as world / chr (stage_item info text, sonic_ncp/evil_ncp HUD, tutorial / pause /
  stage_call text, Chip talk pages, results text). .nep: 'fx', except interface effects (`nep_class`:
  ef_result_common_ps2.nep -> ui).
- Host check: `python3 -B tests/pvr/test_diet.py ASSETS [--per N] [--sheet PNG]` (real SVRs per class x format: record
  identity / views / src offsets / span unchanged, UI never reduced, shifts as `diet_shift`, PSNR vs the box-filtered
  full decode, binary alpha kept, leaf never grows). Run metrics: `tests/pvr/tex_metrics.py RUN_DIR...`.

## Integration (lead)
(Integrated since b10; the Makefile already builds `src/pvr/gs_pvr.c`, `pvr_ta.c`, `dc_gfx_policy.c`. Historical steps:)
1. `git apply ports/dreamcast/src/pvr/integration.patch`. It dropped `src/platform/dc_gs_pvr.c` from `SRCS` and adds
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

## Graphics policy (simplification switches, `src/pvr/dc_gfx_policy.h`)
User directive (2026-12-09): simplify graphics for playability and performance through central switches, with the
original paths kept behind them. One decision point per category; nothing touches collision, physics, gameplay logic or
hit detection. Defaults first; FULL = original. `-DDC_GFX_ORIGINAL` (KOS_CFLAGS) or `dc_gfx_set()` (run time, applied at
the next presented frame) restores everything. Report: `GFX:` lines after each `GS-PVR:` report (decisions; displayer
draws; owner-class histogram `vptr:draws`, to map further classes from `analysis/naming/class_map.tsv`).

| Category | Decision point | Rule | Switch |
|---|---|---|---|
| Shadow | `gs_pvr.c` `gfx_class` (build_full) | offscreen target (not screen-class) whose first non-clear draw is untextured geometry = SHADOW (silhouette pass; a blur of it stays SHADOW). Its draws are not recorded (no scene, no RTT); a draw that samples it (the ground projection) gets a 64x64 ARGB4444 radial blob over the target's extent, with the game's geometry, UVs, depth test and order, TR SRCALPHA/INVSRCALPHA, alpha `blob_alpha` (0x50), no depth write | BLOB / OFF / FULL |
| Silhouettes | game skinned mesh draws func_0052F570 / func_00522F20 (`ld --wrap`, `dc_gfx_policy.c`) | render state D_0089C934 & 0x1C000 == 0x10000 (extruded-silhouette programs 8a6fabee / ea11290f; their batches test alpha NEVER, which the backend never draws): the mesh draw is not built (no packets, UNPACK, VU1 runs). The shadow target keeps its clear-only scene; output unchanged. Counter `silhouette mesh draws cut` on the GFX line | fixed |
| Post-processing | same | offscreen target fed from a render target = POSTFX (reduction / blur / glare buffers); draws into it, draws sampling it, and a screen target sampled into itself are dropped. The present copy (screen target -> another screen target, the game's FBP 0 -> FBP 0x70 copy) is never touched | OFF / FULL |
| Particles | game draw dispatch `DisplayerBase_vfunc01` 0x000D28B0 (`ld --wrap`, `dc_gfx_policy.c`) | owner (displayer +0x28) with vptr (+0x1C) NepsTask 0x00850EF0: THIN draws every effect while the previous frame drew at most `part_keep_below` (4) of them (lone hit / ring / damage cues), else 1 in `part_keep_1_in` (3) by a stable per-instance hash; simulation (NepsTask_vfunc03) runs unchanged. Spawn: the game's own live-effect cap `D_008714B4` (200; read only by the spawn func_002AF480, never written by the game) is set once per presented frame to `part_cap` (64) under THIN, 0 under OFF, the game's value under FULL; at the cap the game kills its oldest killable effect (node flag b2 == 1) or refuses the spawn with -1, its own heap-low path | THIN / OFF / FULL |
| Decoration | same dispatch | owner vptr in the decor table (GimCommonDecoration 0x00859CD0): draw skipped; its update and the collision it sets up (func_00461570) run unchanged | CULL / FULL |

Evidence: `tests/pvr/pvrtest_gfx.c` (game-shaped shadow + bloom passes; flycast, deterministic, PNG per mode): FULL 5 scenes
/ 4 RTT / 2 capture copies per frame, defaults 2 scenes / 1 RTT / 0 copies, OFF 2 / 1 / 0, FULL again restores 5 / 4 / 2.
vstress (no offscreen targets): identical prims / verts, frame time within 0.05 %. Dragon Road on b39 (plain vs policy GDI, same pad):
both stop presenting after MActionSonic state 7 (no stage frames, no CHN.AIX); title 34.7 vs 34.8 ms/frame, 401 vs 400
prims/frame, 2 scenes / 1 RTT per frame in both; no policy decision fires before gameplay. Open: the classes are inferred from GS
target shapes; confirm on stage frames that the character shadow pass is an offscreen silhouette (docs above: White
Sonic) and which displayer owners the stages draw (`GFX: draw owners`); effect-id keep list for particles (spawn
func_002AF780 ids) not wired.

Main RAM behind the skipped features (2026-12-09, for the 16 MiB fit, docs/MEMORY_FIT.md 16):
- Shadow and post-processing targets have no main-RAM storage in this backend: every render target is VRAM (RTT,
  RGB565), and the PS2 game keeps them in GS memory, not in EE RAM. Skipping them saves VRAM (the RTT of each
  dropped target) and TA pool entries, not main RAM. The blob texture is built in an 8 KiB temporary that is freed.
- Particles are the one main-RAM lever: new effects allocate from game heap 5 (PARTICLE; `HeapStack_Push(5)` only in
  func_002AF480 and NepsTask_vfunc03). PS2 sizes: 0x400 in config 0, 1,000 KiB in configs 1 and 2, 1,600 KiB in
  config 3; the spawn refuses below 100 KiB total free, so effects can use up to 900 / 1,500 KiB. With demand-backed
  PS2 memory only touched pages cost RAM, so the spawn cap bounds it. Drawing fewer effects alone saves nothing, so the
  cap is the policy's RAM switch. Meter: `GFX: particles cap ...` line (most effects drawn in a frame; heap 5 used /
  peak since the layout switch / smallest largest-free block, same arithmetic as func_000D6420 / func_000D63F0,
  read-only), per GS-PVR report.
- `ta_pool` (256 KiB .bss, MEMORY_FIT 16.4 item 8): vstress (stg061 real assets, no offscreen targets, so no policy
  decision) fills all 256 KiB in every phase and flushes mid-frame from 1x on, so the pool cannot shrink without more
  flushes; the policy lowers the stage load (dropped shadow / postfx / particle prims never enter the pool), to be
  measured with the `TA pool ... peak` figure once a stage runs at 16 MiB.

## Hardware ledger
| PS2 operation | Replacement | DC hardware | Status | Differences | Evidence |
|---|---|---|---|---|---|
| GIF PACKED/REGLIST/IMAGE parsing | stateful parser; register ids decoded once per tag; A+D-only tags written in the tag loop, keeping the previous layout (the vertex tag after its state tag decodes nothing); A+D / REGLIST writes gs_write would ignore (SETR-only register rewritten with its value, register without a case) dropped before the call (i14) | SH-4 | done | none known | pvrtest cells, both runs 12/12; vstress i14 below |
| GS vertex kick (strips, lists, fans, sprites, lines, points) | fast path for PACKED {RGBAQ,ST,UV,FOG}+XYZ(F)2 strips/lists and sprites (`PF_SPR`: a pair -> emit_sprite's 4-vertex strip, z / colour / fog of the second vertex; states that can make a clear piece, OP untextured no-depth-test no-fog, stay generic), written straight into the arena with MOVCA; untextured {ST,RGBAQ} strips (`PF_ST0`, the VU1 mesh layout when the direct TA path does not take the packet; VU1 agent, 2026-12-08); generic path for the rest. i14: a dirty state at a fast-layout group is built there and the run goes fast when its first primitive is drawn (no GS history, closing vertex without ADC, no alpha lock); an off-target state (policy drop, no target) skips all but the tag's last group (GS history only, `off_run`); depth fit of a fast run: zfit_batch, or the per-vertex samples replayed (`zfit_replay`) when the batch could differ | SH-4 -> RAM arena | done | the fast path starts a new strip only with >= 3 non-ADC vertices in the tag (otherwise generic path, same output) | bench below; 3-vertex-strip microbench; vstress i14 below |
| GS draw state (TEX0/ALPHA/TEST/FRAME...) | TA polygon header per state; re-sending an unchanged register keeps the header | TA header | done | | kind 3 bench: 6 headers for 750 strips |
| GIF -> GS transfer (PATH3) | shared chunked TA pool, one TA DMA per run of pool-contiguous chunks at flip (or mid-frame batch flush when the pool / scene table is full); SQ fallback | DMAC ch2 -> TA FIFO | done | a flushed batch loses depth continuity | submit 56-120 us/frame (DMA) vs 190-873 us (SQ); `pvrtest_flush` 12/12 with 5 flushes per frame |
| GS primitive order | in-list order kept, TR autosort off (presort); no-depth-test prims after TR/PT are promoted to TR/PT so 2D layering survives OP->PT->TR list order | ISP/TSP | done | promoted OP prims are drawn with ONE/ZERO in TR | cell (3,2) |
| Render targets (FRAME != display) | scene per target; sampling a target seals its scene and renders it to texture first (ping-pong buffers, background copy of earlier content) | PVR render-to-texture | done | RGB565 output only (alpha of 32-bit targets lost) | cell (1,2) two passes |
| Framebuffer-sourced textures | display-sized targets render to a shared 640x480 capture (render pitch 640, sampled as a 1024x512 stride texture, `TEXTURE_MODULO` 20: 600 KiB instead of 1 MiB per buffer, 2026-12-13) | PVR RTT | done | one capture pool: two different screen-sized targets sampled in one frame conflict | cell (2,2) = copy of (0,0), mean diff < 12 |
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

Bottlenecks, ranked (status after `build-pvr/stream_ptop.patch`, next section):
1. TA input per frame vs one scene. stg061 at 1x is 2.49 MB/frame (after the harness dedup). b17 flushed 13.8 times
   per frame; with list streaming, PT->OP and the new sizes (1 MiB vertex buffer, 256 KiB pool) it flushes 3 times.
   What is left: the lists that are not streamed must fit in the pool, and one scene must fit in the vertex buffer.
   The full stg061 frame does not fit in 8 MiB VRAM next to the 2 MiB of render targets (about 2.15 MB of TA data,
   x2 with KOS). Draw distance E/3 and stg174 render without a split.
2. Backend CPU. 1.38 us/vertex with the ADC patch (about 124 ms of GS backend for stg061 1x in the emulator). Next:
   the VU1 agent's direct-TA path and per-strip overhead.
3. Done: all stage materials used PT. Alpha tests that cannot fail now go to OP: stg061 60% OP, stg174 87%,
   stg031 77%, Sonic 99%.
4. Done: stg031 palette binds (24 per frame failed). T4 textures over the palette budget are baked at build time;
   `pal full` is 0 in stg031.
5. New: the upload table (192 live GS uploads) was full in every stress run, so textures went unbound and their
   geometry was dropped (15,056 to 67,136 vertices per phase). It now holds 512 entries.
6. Fill. Opaque 59 and translucent 21.6 screens per frame on stg061 at 1x (all meshes in the frustum, no game
   culling). The translucent part is mostly sea planes.
7. VU1 microcode (VU1 agent): 11.6 us/vertex on terrain, 8x the GS backend cost. The VU1-output phases stay in PT.

### Stress bottlenecks: root cause and fixes (2026-12-08, emulator; `build-pvr/stream_ptop.patch`)
Before = b17 tree (`src/pvr` + `assets/tools/pvrtex` with fix16 and swizzle). After = the patch (`build-pvr/wip3`).
Both blobs come from the same base AFS, converted by each converter (`--reconvert`). Each model basename is drawn once
per scene (the old blob drew models repeated across a stage's chunk sets again: 15.5% of the stg061 geometry was a
harness artifact; `--dup` restores it).
```
python3 -B tests/stress/mk_stress.py build-pvr/afs/pvn_zlib.AFS build-pvr/stress/scenes_b17.bin --vmc build-vu1/meshes/corpus.json --reconvert build-pvr/afs/base_zlib.AFS
PVRTEX_DIR=$PWD/build-pvr/wip3/pvrtex python3 -B tests/stress/mk_stress.py ... build-pvr/stress/scenes_wip3.bin ...   # same arguments
make -C tests/stress V=_w5 PVRSRC=$PWD/build-pvr/wip3 BLOB=$PWD/build-pvr/stress/scenes_wip3.bin XFLAGS='-DPHASE_FRAMES=8 -DWARM=3'
```
`-DSTRESS_FRAMELOG` adds one `STRESSF:` line per frame (CPU, GS backend, TA bytes, flushes, scenes, DMA waits).
`-DDC_GS_PVR_VBUF=<bytes>` sets the PVR vertex buffer, `-DTA_POOL_ENTRIES=<n>` the pool (32 B entries). `tests/stress/table.py` turns a log into the table below;
`tests/stress/ptop.py` gives, per scene of a blob, why its alpha-tested meshes stay PT or go to OP.

**1. Mid-frame flushes.** What dominates, stg061 at 1x (b17 blob: 83,884 vertices, 11,707 strips, 2,485,625 B of
TA input per frame, 13.8 flushes):
- Duplicate submits: none left. The 15.5% in the old blob came from the harness (see above), not the backend.
- Strip splitting: 7.3 vertices per strip, 57% of the strips are quads, and no strip starts with the previous strip's
  last two vertices (`tests/stress/merge.py`: 5 of 16,890 strip starts in stg061 share even one vertex), so strips cannot be joined.
- Vertex format: 32 B of TA input per textured vertex is already the TA's smallest textured form. The 16-bit UV form
  only saves VRAM (20 instead of 24 B per vertex) and is not exact (7-bit mantissa).
- So the cause is the amount of geometry per frame: 2.49 MB against a 176 KiB RAM pool (each full pool was one
  flush) and a 768 KiB vertex buffer in VRAM (about 24 B per vertex + 12 B per strip there: 2.15 MB for this frame).

Fixes:
- List streaming (`list_spill`). When the pool is short, the open scene gets its TA scene now (rendered into its
  capture). Its biggest list goes to the TA, and those chunks return to the pool (free list). The list stays open at
  the TA, and later spills append to it. The other lists follow when the scene is sealed. Everything in that scene shares
  one depth buffer. A streamed screen is presented by one background-copy scene at the flip. Two limits are left:
  - the TA takes each list once per scene, so only one list streams; the other lists of the scene must fit in the
    pool until it is sealed (stg061 1x: PT 0.77 MB + TR 0.19 MB per frame; at E/3: 229 KB);
  - one scene's TA data must fit in the vertex buffer: `STRM_CAP` = vertex buffer - pool - 16 KiB (752 KiB of
    input with the new defaults).
  Either one seals the scene, and the next one starts from its capture (counted as `flush pool`).
- Alpha tests that cannot fail go to OP (item 2). OP is the list the stage geometry streams in.
- Sizes from the measured peaks (table below). `DC_GS_PVR_VBUF` is now 1 MiB (was 768 KiB) and `TA_POOL_ENTRIES`
  is 8192 = 256 KiB (was 176 KiB; the old dc_gs_pvr.c arenas were 224 KiB). KOS `pvr_init` always allocates two
  vertex buffers (two buffer sets, `pvr_buffers.c`, also with `vbuf_doublebuf_disabled`), so each byte costs 2 B of
  VRAM: texture RAM goes from about 5.19 MB to about 4.7 MB. The pool costs +80 KiB of RAM.
  2026-12-13: 512 KiB per buffer set. The caps now count TA input x 3/2 (VRAM bound), so STRM_CAP is 202 KiB; the
  freed 1 MiB holds the compressed ANON store (MEMORY_FIT.md section 20). The GS-PVR line shows KOS
  `vtx_buffer_used_max` ("used max"): hardware only. Flycast never advances TA_ITP_CURRENT for the Dreamcast TA, so it
  reads 0 there, and flycast does not enforce TA_VERTBUF_END either, so an emulator run cannot show an overflow.
  The tests/stress big-pool variant now also sets `DC_GS_PVR_VBUF`. A 2 MiB pool cannot be VRAM-correct: it needs
  2026-12-14 (i13): the bound is 5/4, the TA's own storage rule. A strip is stored in units of at most 6 triangles.
  Each unit holds a 12-byte ISP/TSP/TCW header and its vertices (28 B at most: xyz, uv, base, offset colour). Units
  after the first repeat the 2 vertices before them, so 6 input vertices (192 B) store 236 B, a ratio of 1.229. Short
  strips, with their 32-byte input header, and the 3-entry strips of fans and ADC restarts store at most 1.0.
  The scene budget is now dynamic: a streamed scene may hold sent + pooled TA data up to SCN_IN (396 KiB of input).
  While a scene streams, the pool may use only (SCN_IN - sent) / 4 KiB chunks (`ta_lim`, checked by `ta_avail` /
  `ta_grow`). A spill keeps the sum, so the mid-frame flush comes only when the scene is really full. Before, the
  streamed list was capped at 202 KiB with the whole 128 KiB pool reserved; Dragon Road g84 flushed at scene peaks of
  ~291,008 B, 100 pool flushes in the run. Each flush that no longer happens saves a capture + background copy and
  keeps the depth buffer, and the second 600 KiB screen capture buffer stays unallocated (`scr_idle_free` gives it
  back after 3 s unused).
  `gs_pvr_vu_window` (the whole-batch VU1 cull) now uses the PVR pixel clip (pw x ph, KOS PCLIP_X / PCLIP_Y)
  instead of the pow2 buffer. For a screen target that is 640 x 480, not 1024 x 512.
  3,328 KiB per buffer set, which with the OPBs and the framebuffer passes the 4 MiB half.
- Deferred VRAM frees (`vfree`). A full queue (96) used to call `pvr_wait_ready()`. While a streamed scene is open,
  that call cannot return before its 100 ms timeout: KOS clears `ta_busy` only when all lists of the open scene
  arrived. Phase 6 (texture wall: uploads replace textures in use) took 5-11 s per frame, all of it in the GS backend.
  Now the queue holds 384 entries. It waits only when no TA scene is open, and otherwise frees the oldest entry early
  (counted: `zq wait / force`).
- VRAM drain (`vram_drain`). In phase 6 the deferred frees did not retire inside one texture-heavy frame (3 MB
  deferred), so uploads failed (4 s per frame). When a texture allocation fails and the deferred bytes would cover it,
  the batch is flushed (`flush vram`), the backend waits for the render and frees the queue, and the allocation is
  retried. KOS prints `out of PVR memory` for each failed first try (109-150 lines in a full run, all in phase 6).
- Depth across a split: the PVR2 keeps depth in the tile buffer and has no depth buffer in VRAM to save or load.
  Sending the earlier depth-writing geometry again needs the same vertex-buffer space whose lack forced the split.
  The hardware route is multi-pass rendering: `TA_LIST_CONT` (0x5F8160) lets one render take the OP / PT / TR lists
  again in a second pass, and region-array entries without Z clear keep depth between passes. That removes the
  one-list-per-scene limit of streaming (above) with depth kept, but every pass still has to fit in the vertex
  buffer. KOS defines the register only (no multi-pass tile matrix); not implemented, emulator support not checked.

**2. Alpha tests that cannot fail -> OP.** The converter stores each view's lowest texel alpha level in PVN1 record
flags bits 6-7 (`FL_AMIN`): 2 = every texel GS alpha >= 0x80, 1 = >= 1, 0 = some 0 or unknown. The level is taken from
the alpha the PVR draws: CT32 converted; CT16 texels and CLUTs bit 15 -> 255 / 0, because the backend does not apply
TEXA (same assumption as the converter: TA0 0, TA1 >= 0x80); CT24 opaque. A PAL4 record carries the mask of the palette
indices its texels use (aux `0x10000 | mask`). At bind time the backend takes the level from the alpha of those bound
CLUT entries (`pb[].ge1 / ge80`, written by `pal_bind`). `build_state` handles ATE with GEQUAL / GREATER / NOTEQUAL
and no blending. `need` = the lowest passing alpha. The texel bound uses MODULATE `(At * Av) >> 7`, DECAL /
HIGHLIGHT2 `At`, HIGHLIGHT `>= At`; untextured or TCC 0 uses `Av`. When the test cannot fail for any vertex alpha
>= `avmin`, the state goes to OP. A vertex below `avmin` (checked in `vertex_kick` and the `packed_fast` pre-scan;
`gs_pvr_vu_begin` uses the kernel's `amin`, see Open issues) locks the state to PT until a draw register changes
(`pt_lock`). Render-target textures never move. On the GS a test that always passes draws exactly like no test (ABE off), so the moved geometry is drawn
the same.
Vertices by decision (`tests/stress/ptop.py`, after blob): stg061 60% OP / 32% PT (alpha-0 texels with AREF 0x7F, or
alpha-0 texels) / 8% TR; stg174 87% OP; stg031 77% OP; Sonic 99% OP. Before, everything alpha-tested was PT: 92% of
stg061, 87% of stg174, 88% of stg031, 99% of Sonic. Report line: `alpha test -> OP n states, PT kept, PT lock`.

**3. stg031 palette binds.** `assets/tools/pvrtex/t4_plan.py ASSETS OUT.tsv [--budget 40]` runs at build time, before
`ram_plan.py` and the AFS stage. A stage family is the AFS entries between two `space.bin` entries that hold a `stgNNN`
entry. In each family the plan counts the distinct T4 CLUTs by content, because `pal_bind` shares units by content.
Above 40 of the 64 PAL4 units (the rest stay for HUD, character and effect palettes and the PAL8 banks), it bakes
every T4 SVR of a CLUT, cheapest CLUT first. Cost = baked native leaf minus PAL4 native leaf, converted exactly as
the AFS stage converts (class VQ gate, VQ cache `PVRTEX_OUT/vq` shared with that stage). A 16-bit bake is 4x the PS2
texel bytes. A VQ bake (>= 64x64, above the class gate) is about half plus the codebook, so large VQ-able textures go
first and save RAM and VRAM. Baked means the T8 form: CLUT applied, record aux = CLUT transfer hash. The CLUT record
is dropped when no unbaked T4 view is left. `afs_plugin.py` reads `PVRTEX_OUT/t4_plan.tsv` (`PVRTEX_T4PLAN`) into
`pvrtex.FORCE_T4BAKE`. `ram_plan.py` treats baked T4 SVRs of >= 64x64 as VQ candidates, like T8.
At runtime `view_load` returns -3 for a baked T4 view, and `build_state` gets the view again paired with its CLUT
upload, as for T8 (counted `T4 baked`). The game's uploads and draws do not change.
Plan over the game: 14m33s for the first run (VQ encodes), then cached. It bakes 1,765 T4 SVRs in 36 families,
1,523 of them VQ: PS2 19,762,176 B, PAL4 20,008,928 B, baked 12,586,240 B (0.64x PS2, -7.4 MB against PAL4). stg031:
176 T4 textures with 176 distinct CLUTs, 136 baked. The first version baked the smallest textures first (16-bit
exact): 1,374 SVRs, PS2 7,738,560 B -> 9,302,816 B (1.20x PS2, +1.37 MB over PAL4), against the RAM rule. With cost order the stress blob's textures are
3,207,168 B, against 3,669,216 B for the tree converter and 4,020,896 B for the first plan.
Converter test `tests/pvr/test_pvrtex_t4.py [--pvrtex DIR]`: 59 checks, 0 failures. It uses synthetic T4 / T8 / CT32 /
CT16 SVRs and checks the PAL4 aux masks, that baking is exact against PAL4 + CLUT (64x64 own-PSM and 128x128
CT32-swizzled uploads), the CLUT hash in aux, the dropped CLUT record, the AMIN levels and the `FORCE_T4BAKE` routing.
`CLASS_VERSION` is 6, so the AFS is reconverted.

**4. sea_na_net00 smear: cleared for the texture.** `sea_na_net00.svr` (T4 256x128, CT32 CLUT, uploaded as CT32
128x32) is the non-square PSMT4 case of the swizzle fix. On the host, `svr.decode` with the old map4 (row stride
min(w, h)) gives scrambled texels, and the fixed map4 gives the net. The converter's PAL4 record
(`build-pvr/wip3/pvrtex`) through its CLUT equals the fixed decode for all 32,768 texels, colour and alpha. The
backend draws that record as is.
Horizontally streaked bands are still visible in the phase 11 frames, for example the green and grey bands at the left
of `run_w6v15/ram_011006.png`. They belong to other meshes; their UVs are not checked yet. `run_p11bigu` is not a
reference any more: the dedup moved the dense-part camera, so the same frame now looks at a rock face. The host
preview (`preview.py --scene 0 --frame 94 --far 0.3333`) confirms that view.

**5. Found by the stress: upload table full.** `upl[]` held 192 live GS uploads (textures + CLUTs in GS memory).
When it is full, a new upload is not identified, so its texture is not bound (`no tex`) and its geometry is dropped
(`drop off-target`). Every run printed `upload table full`, b17 included:
- stg174 after stg061 lost 15,056 vertices in 8 frames in both b17 and w6: the drum wall of the arena (host preview:
  a solid cylinder). That is why the phase 4 picture shows the arena's inside.
- stg031 lost 67,136 vertices in b17 and 58,576 in w6.
- The texture wall lost 22,978 in b17 and 18,142 in w6.
- Which textures were lost depends on the phase order. A run of phases 0/4/5/11 drew the drum but lost the rock in
  front of the phase 11 camera (63,570 vertices).
The table now holds 512 entries (`UPL_MAX`, about 150 B each: +48 KiB bss). With it, no run prints the warning. Lookups do not
scan the tables: `ub0`/`ub1` hold each upload's GS block range (4 B per slot), `dtm` marks the DT-bound views,
`upl[].vhead` chains an upload's views and `vh` hashes live views by TBP0. Chains keep ascending view index, so
every lookup returns the view the full scans returned and views are freed in the same order (`tests/pvr/pvrtest_scan.c`:
table / VRAM / lookup digests identical to the scanning version with both tables full; `check_scan.py`). Before, every
IMAGE upload read 512 upload slots and 384 views at 140 / 80 B strides (b19 title: `gs_write` 7.7 + `upl_release`
2.9 ms per 28.8 ms frame, SH-4 profile). Emulator: b19 title phase 29.7 -> 22.7 ms per frame (`tests/aica/title_bgm.pad`,
`tools/prof/framestat.py`, `build-pvr/game/run_scan19_title` vs `build/run_b19_title`); pvrtest_scan upload start
112 -> 68 us with both tables full. The `ub0`/`ub1` pass itself still visited all 512 slots per upload, view miss,
CLUT bind and target clear (b51 title, 63 uploads per frame: 7% of all CPU in that loop, PC histogram of
`build-deck-run/g51/bgm`). Since 2026-12-13 `upl_hi` (1 + highest live slot; slots are taken lowest-free-first, so all
slots from `upl_hi` up are free) ends every upload-table scan there (same slots, same order), `vfm` (bitmap of free
views) replaces the first-free view scans, `tgt_lookup_tex_any` reads inverted block-layout tables instead of
searching them, and a GIF tag with the previous tag's REGS/FLG/NREG reuses its decoded register ids. Identical
re-uploads: the game re-sends its textures every frame (b51 title: 63 uploads per frame, half of them parked-VRAM
reuses of the record they had just released). An IMAGE upload with the geometry (DBP, size, PSM) of the one live
native-leaf upload it overlaps, touching no DT binding and no render target, is decided at its first bytes: when
`inl_identify` gives the same records, the CLUT entries equal the upload's copy and the texture data fingerprint equals
its VRAM copy's (`inl_same`: the park reuse test), the upload, its views, VRAM and the draw state stay (counted as a
reuse); anything else runs the normal begin (`xfer_start`: release, DT/target invalidation, new slot) before the
bytes are attached, as before. Since i7 (2026-12-13) no lookup scans the slots at all: live uploads never
overlap (`xfer_start` releases every upload its range overlaps first), so `us[]` (live slots ordered by first block)
holds them as disjoint intervals: the overlap set of an upload, the upload holding TBP0, the CLUT upload at CBP, a
band's upload and a target's uploads are binary searches plus one run of `us[]`, matches handled in ascending slot
order as the scans did; `uu` (used-slot bits) gives the lowest free slot (b55a DR play: ~175 IMAGE uploads per frame,
two `upl_hi` scans each, 2.1 ms per frame). Verified against the scans by `build-zam/mk_uschk.py` (test-only copy
of gs_pvr.c running both, every lookup compared). The native-leaf record copies moved out of `upl_t` (2 x 32 B in all
512 slots) into a 64-pair pool (`rcp`, a malloc'd pair beyond it): -32 KiB bss. The report line ends with
`tables: upl live / peak (hi, max) views live / peak (n, max) rc live / peak (max) ovf us repl fp memo`, the measured
sizes for `UPL_MAX` / `VIEW_MAX` / `RC_MAX` (96 since b93+ri4: g67 peaks 76 Dragon Road, 94 night). Upload bookkeeping
cuts (render-helper i4, 2026-12-14; plan b93 #1 / #4), all giving the same tables, VRAM and PVR data:
- `us repl`: an IMAGE upload replaces the run of `us[]` entries it overlapped (released with `us_keep`) in place, one
  tail shift by n - 1 (none for the usual same-DBP re-upload) instead of n deletes + 1 insert (`src/pvr/gs_pvr_us.h`;
  host test `tests/pvr/us_shift_eq.c`: 1e6 random add / replace / delete against the memmove reference, us / uu equal
  after each; its no-shift control fails).
- Leaf reads: each `dc_vm_peek` costs ~1.2-2.4 us per call plus the copy (g67 Dragon Road: ~3.8 calls per upload,
  ~880 per frame). A .svr leaf keeps stub, block and the first record's data contiguous (blk 16): the first transfer
  reads up to 256 B at the stub in one `lrd` (window `lw`, valid inside that `xfer_feed` call) and its stub, block,
  records and the first record's head come from there; `ivc` (128 entries, was 32) remembers stubs whose block follows
  them, so a known one is one read. A next transfer whose address falls in the hashed part of the block copy (a 16-entry
  CLUT's src offset 64) is known not to be a stub without reading it. `fpm` keeps data fingerprints by asset (block
  address + check) and record: a leaf's native data is written once by its load (the game addresses the original
  payload, which the leaf no longer holds), so while the stub and check are in place the fingerprint is the one
  computed before. `rec_fp` of a texture <= 128 B is one read. `park_take` compares a 4 B key (hlo ^ fp) first.
  Exactness: a test build comparing every window-served read, memo hit, skipped probe, `park_take` and `us[]` against the
  b93 reads (`tests/pvr/mk_lwchk.py`): Dragon Road, 0 differences.
The
only vertices left undrawn are 1,632 in the texture wall: 408 failed palette binds of its 425 textures, which are not
planned for baking.
A run without spills is the reference: 1 MiB pool, 1.5 MiB vertex buffer, phases 4 and 11 (`run_w6g`). The streamed
run sends the same TA data within the per-spill headers: phase 4 OP 561,203 vs 560,806 B, phase 11 573,516 vs
573,158 B. The pictures match the host preview. In phase 4 the drum wall is drawn. In phase 11 the rock is in front
of the camera, and the sea, drawn later, does not cover it.

**Results, before / after** (emulator, 8 frames per phase, 3 of them warm-up). Before = b17 (`run_b17`). After = the
patch with its defaults: vertex buffer 1 MiB, pool 256 KiB, `UPL_MAX` 512 (`run_w6e`, `build-pvr/stress/build_w6e.sh`).
"Vertices dropped" is the backend's `drop off-target` (texture not bound) per phase. b17's lower TA totals in phases
4-6 are the geometry it dropped.
| Phase | frame ms | GS backend ms | flushes / frame | scenes / frame | TA KB/frame after: OP / PT / TR | pal full | vertices dropped |
|---|---|---|---|---|---|---|---|
| 0 stg061 1x | 198 / 205 | 117 / 124 | 13.8 / 3 | 14.8 / 4 | 1521 / 773 / 189 | 0 / 0 | 0 / 0 |
| 1 stg061 2x | 387 / 401 | 225 / 238 | 28 / 6 | 29 / 8 | 3063 / 1542 / 374 | 0 / 0 | 0 / 0 |
| 2 stg061 4x | 764 / 789 | 441 / 465 | 56 / 12 | 57 / 14 | 6108 / 3077 / 737 | 0 / 0 | 0 / 0 |
| 3 stg061 overview | 295 / 306 | 174 / 186 | 22 / 5 | 23 / 7 | 2386 / 1272 / 302 | 0 / 0 | 0 / 0 |
| 4 stg174 | 44 / 43 | 24 / 23 | 3 / 0 | 4 / 2 | 561 / 0 / 76 | 0 / 0 | 15,056 / 0 |
| 5 stg031 | 115 / 116 | 76 / 76 | 5 / 1 | 6 / 3 | 877 / 166 / 196 | 192 / 0 | 67,136 / 0 |
| 6 texture wall + stg061 | 342 / 500 | 246 / 404 | 14 / 5 | 15 / 6 | 1582 / 799 / 182 | 1440 / 408 | 22,978 / 1,632 |
| 7 16 Sonic + stg061 | 386 / 401 | 216 / 231 | 31 / 6 | 32 / 8 | 4527 / 779 / 213 | 0 / 0 | 0 / 0 |
| 8 VU1 stg174 terrain | 255 / 94 | 27 / 27 | 4 / 0 | 5 / 2 | 0 / 674 / 50 | 0 / 0 | 0 / 0 |
| 9 VU1 stg174 terrain 4x | 1018 / 376 | 111 / 110 | 16 / 3 | 17 / 4 | 0 / 2701 / 196 | 0 / 0 | 0 / 0 |
| 10 VU1 16 Sonic + terrain | 614 / 441 | 92 / 94 | 21 / 3 | 22 / 5 | 0 / 3662 / 82 | 0 / 0 | 0 / 0 |
| 11 stg061 draw dist E/3 | 61 / 63 | 36 / 38 | 3 / 0 | 4 / 2 | 344 / 122 / 106 | 0 / 0 | 0 / 0 |

b17's per-list byte counters do not cover the frame (OP 160 B), so its split is not compared; the host split is
in item 2.
- Mid-frame flushes on stg061 1x: 13.8 -> 3 per frame. With the old sizes (768 KiB / 176 KiB, `run_w6u`) it is 5.
  stg174 3 -> 0, stg031 5 -> 1, draw distance E/3 3 -> 0 (one scene: the rock in front of the camera keeps its depth
  against the sea drawn later).
- The emulator frame time does not drop: it measures SH-4 time, and the flushes cost there only in background
  copies. GS backend +7 ms on stg061 1x. Phase 6 costs +158 ms: about 21,000 more vertices drawn, 15 VRAM drains
  and 150 KOS `out of PVR memory` prints. Frame times of phases 8-10 come from the VU1 agent's kernels in
  `build-vu1/sh4`, which changed between runs; the GS backend column is the comparable one.
- Palette binds: stg031 192 -> 0 failed per phase. The wall (425 textures, synthetic thrash) 1440 -> 408.

Vertex buffer / pool, flushes per frame (scene peak = most TA input in one scene; texture RAM after `pvr_init`):

| Run | vertex buffer / pool | texture RAM | stg061 1x | stg174 | stg031 | E/3 |
|---|---|---|---|---|---|---|
| `run_w6u` | 768 KiB / 176 KiB | 5.19 MB | 5 | 0 | 2 | 1 |
| `run_w6d` | 1 MiB / 224 KiB | about 4.7 MB | 4 | 0 | 1 | 0.2 |
| `run_w6e` (defaults) | 1 MiB / 256 KiB | about 4.7 MB | 3 | 0 | 1 | 0 |
| `run_w6q` | 1.5 MiB / 256 KiB | 3.6 MB | - | 0 | - | 0 |
| `run_w6g` (no spills) | 1.5 MiB / 1 MiB | 3.6 MB | - | 0, one scene | - | 0, one scene |

Scene peaks with the defaults are 0.60-1.03 MB of TA input. The stg061 1x frame (2.49 MB) does not fit in one scene
at any size that leaves VRAM for textures and the 2 MiB of render targets.
`run_w6v15` and `run_w6p` (phases subsets) lost textures to the full upload table and are kept only for the record.

Screenshots (`build-pvr/stress/run_<run>/ram_<phase>006.png`; game data, git-ignored):
- stg061 1x (`000006`): b17 and w6e look alike. After 3 flushes the sea still covers the islands.
- stg174 (`004006`): w6e shows the closed drum wall with its glowing rim, as the host preview does. b17 / w6 show the
  arena's inside because the drum was dropped.
- stg031 (`005006`): w6e shows the city like b17 plus the textures b17 dropped. The full-height band at the left edge
  was a stress-harness fault (fixed 2026-12-09, see Open issues).
- texture wall (`006006`): b17 draws the first rows and some tiles. w6e fills the wall.
- E/3 (`011006`): b17 shows the sea over everything. w6e shows the rock face in front of the camera, matching
  `preview.py --scene 0 --frame 94 --far 0.3333`.

### VU1 direct path: batched fans and the PRIM build memo (2026-12-09, emulator)
- Batch (`DC_VU1_TA_BATCH`, in b23): `gs_pvr_vu_begin` opens a batch, `gs_pvr_vu_next(tag, k)` joins the next fan
  packet of the same tag words (`vb`: tag words, merged depth extremes, vertex count), `gs_pvr_vu_end` closes it with
  the gif state of the last joined packet that has vertices. The depth hazard is checked against the merged extremes;
  `list_ready` runs once, at the first drawn packet. n = 0 is the parser's NLOOP 0 case (tag skipped before the PRIM
  write, no state change): a no-op that returns 1. n = 1-2 returns 0 (parser). Exact: VU1 meshview 0cd 0 differing
  TA words, meshcheck 0 / 114. Terrain stage 20: 14.4 -> 9.6 ms; vstress terrain 64.6 -> 60.1 ms, counters identical.
  The 403 tag refusals per frame were the clipper's empty NLOOP 0 polygons, now dropped by the kernel.
- `GS_PVR_PRIMSW` (dropping the repeated header on a PRIM 4 <-> 5 switch) is removed: vstress counters differed (PT
  entries in phase 3 420 -> 7,164).
- Build memo (`build_memo.patch`, `GS_PVR_MEMO`, default 1): a PRIM write that changes only the type (bits 0-2), with
  no `pt_lock`, sets `dirty = 2`. `build_state` then replays the last full build when nothing it reads can differ:
  same `bs_epoch` (bumped by `view_drop_vram` and `upl_release`), no `pt_lock`, same open scene and the scene's TR / PT
  flags as at the recorded build. The replay keeps `cur`, takes a new serial (so the header goes into the list as
  before), counts `dstates` and replays the counter deltas, then `fk_build`. TA words are unchanged. States built
  under `pt_lock` or sampling a render target are not recorded. Every other register change rebuilds as before.
  The VS per-begin counters are compiled only with `-DGS_PVR_VUSTATS`.
- `vu_trim.patch` (on top of the memo): strip `gs_pvr_vu_begin` skips the fan batch bookkeeping and inlines
  `vu_zmerge`. The fan end is out of line (`vu_fan_end`), so the strip end saves 3 registers instead of 8 (375 -> 267
  SH-4 instructions).
- A/B, VU1 agent (`build-vu1/pv7`, emulator): memo + trim vs `GS_PVR_MEMO=0`.
  - Exact: meshview 0cd / 0cdx with all meshes, raw pool hash equal in all 228 cases, 0 differing pixels, meshcheck
    0 / 114. vstress b23 vs memo + trim: counts and GS-PVR lines identical in every phase.
  - vstress terrain 60.1 -> 54.5 ms, objects 93.1 -> 91.5 ms, 1x 153.6 -> 146.1 ms, 4x 639.7 -> 610.3 ms.
  - SPROF: terrain fan begin 17.1 -> 5.6 us; phase 0 strip begin 3,048 -> 2,760 ns, strip end 1,264 -> 1,117 ns.

### GS parser fast paths (i14, package D, 2026-12-14, emulator)
- Dirty state at a fast-layout group (`fast_pre` / `fast_build`): vertex_kick's vq_sync + strip_end + build_state done
  at the group. The run then opens its primitive (list_ready / strip_begin) before its vertices, which the generic path
  does at the first drawn primitive, so only when that is the run's first primitive: vn 0, closing vertex (strip /
  list: third, sprite: second) without ADC, no avmin. Before, every packet that set PRIM in its tag sent its first
  vertices (a strip's three) through vertex_kick.
- Depth fit (`zfit_run`): zfit_batch from a fast run's merged extremes equals the per-vertex fit except when it would
  solve and fail on b (an intermediate per-vertex solve may succeed: vu_zmerge's hazard). That case now replays the
  run's samples through zfit_sample (Q of the group's last ST, Z of its XYZ), so fast mode-2 runs are exact, clean or
  dirty. Only the `zfit` counter (solves) can differ.
- A+D: an A+D-only tag (PACKED, NREG 1, REGS 0xE) is written in the tag loop and leaves `gif`'s layout alone (the
  stream alternates state and vertex tags: each vertex tag decoded its layout again). `gs_write_ad` (A+D and REGLIST):
  `gw_reg` gives the gs word of a SETR-only register (equal value: no call) or GW_NOP (no case in gs_write).
- Off-target (`off_run`): cur.ok 0, no avmin: k = groups - 1 vertices only shift zero vertices through the GS history
  and count S.off_target; the last group goes generic (its register writes).
- view_get / view_free / bind_dt clear the view with `ZCLEAR` (memset + compiler barrier): GCC trimmed the memset head
  the field stores overwrite, and the unaligned remainder became an SH-4 byte loop (g97 DR: view_get 36 of its 71
  samples on that line).
- vstress (laptop, `build-zam/t14_local.sh`, vs b105's gs_pvr.c, same tree): 0 differing pixels in all 7 phases of
  the huge-pool and stock builds; prims, verts, flushes and scene peaks equal; fast vertices +10,798 (phase 6). Phase 6
  (1x through the GS parser) 147.95 -> 146.75 ms, stock 148.09 -> 146.89; phases 0-5 -0.02 to -0.2 ms.
- Test variants (not in the tree): replay and batch both computed on every mode-2 fast run, 38,473 runs: replayed zc
  = batched zc on every non-hazard run, 0 hazard runs. Every packet split into 3-quadword pieces (tags, A+D tags and
  groups across packet ends): i14 = b105 under the same split, 0 px, all counters equal.
- Under that split (b105 and i14 alike) the vertex counts equal the unsplit run's in phases 0-2 (no mid-frame flush)
  and differ only in the flushing phases (phase 3 1,920,032 -> 1,920,002; stock pool: flush points move, pixels
  differ). The fast and generic paths fill pool chunks differently (chunk tails), so a flush lands in another strip,
  and a strip cut by a flush is restarted with its last two vertices again.

## Open issues
- Stress stg031 band (resolved 2026-12-09, harness fault, not the backend): `tests/stress` accepted screen
  coordinates up to x 2240 / y 2140 with XYOFFSET 2048, so window coordinates >= 4096 wrapped in the 16-bit 12.4 XYZ
  field (as on the GS). `-DMESH_ID` (untextured, mesh index as vertex colour) named mesh 1000 (eu_st_build05, TR);
  on the host, frame 44's strip 22858 has a vertex at y 2065 that wraps to -2031, and the two wrapped triangles
  match the band edges (x 26-140 at the top, 24-164 at the bottom; the PNG named `005006` shows frame 44). Fix: guard
  band `sx, sy >= 2048` -> ADC. `run_band` vs `run_t21`: 59,471 changed pixels, all in columns 20-170, plus 3 others; the band is gone.
  Every walk phase had wrapping vertices (host: phase 0 400-880 per frame, phases 4/5 8-33, phase 11 52-76), so
  older stress `area` figures are inflated (phase 0 op 38.65 -> 35.93 screens; frame times within 1%). The phase 11
  streaks are probably the same fault; recheck on the next phase 11 run.
- VU1 direct path: `gs_pvr_vu_begin` cannot see the packet's vertex alphas (the kernel writes them later). Until the
  VU1 agent's `build-vu1/vu1_ta_amin.patch` (`dc_vu1_ta_t.amin`, `DC_VU1_TA_AMIN`; on top of `vu1_clip.patch`) is in,
  an OP-promoted state sends the packet to the parser. With it, the packet goes to the parser only when `amin` is
  below the state's `avmin`. Not run yet with both patches.
- RTT output is RGB565: the alpha of 32-bit render targets is lost. ARGB4444 output would need an FB_W_CTRL switch per
  scene.
- After a scene split, depth is not restored: the background copy carries no depth. The same holds for a mid-frame
  batch flush (TA pool, vertex buffer, scene table or VRAM): later depth-tested geometry no longer sees the earlier
  part's depth. Counted on the report line (`flush scn / pool`, `flush vram`). Replaying the earlier geometry needs
  the vertex-buffer space whose lack caused the split. The hardware route is multi-pass (`TA_LIST_CONT`, region-array
  entries without Z clear), which keeps depth across passes of one render but still needs every pass in the vertex
  buffer; KOS has no multi-pass tile matrix (not implemented).
- List streaming streams one list per scene (the TA takes each list once per scene). The other lists of the scene
  must fit in the TA pool until the scene is sealed: on stg061 1x the PT + TR lists (0.96 MB per frame) cause the
  remaining flushes at any vertex buffer size.
- KOS `pvr_init` allocates two vertex buffers, OPB sets and tile matrices (`pvr_buffers.c`, also with
  `vbuf_doublebuf_disabled`), so `DC_GS_PVR_VBUF` costs twice its size in texture RAM.
- `vram_drain`: KOS prints `out of PVR memory` for each failed first allocation before the drain retries it.
  VRAM pre-check (`build-pvr/vram_precheck.patch`): `vram_alloc` asks KOS only when `pvr_mem_available()` (or the
  estimate from the last flip's snapshot) covers the request plus a fragmentation margin; the release steps are sized
  by the shortfall. Stress b21 (`run_t21` vs `run_p21`, PHASE_FRAMES 8): prints 150 -> 55, all 55 fragmentation
  failures (`fail (short 0 kos 55)`: enough bytes free, no block); phase 6 frame 440 -> 374 ms, tex upload 148 -> 83
  ms; drops / fails / flushes identical; phases 0-5 and 7-11 within 1%.
- CT16 alpha levels (`FL_AMIN`) assume the backend draws CT16 alpha as converted (bit 15 -> 255 / 0), as the converter
  does (TEXA TA0 0, TA1 >= 0x80). A game TEXA with TA1 < 0x80 would make the OP decision wrong for those textures.
- The VU1-output path (stress phases 8-10) still lands in PT: 2.7 MB of PT per frame in phase 9, while the host
  analysis puts 87% of stg174 in OP. The vertex alpha or TEST that path passes keeps the states PT (VU1 agent).
- White Sonic (VU1 agent report, vstress): not a backend fault. vstress draws `sonic_shadow.sno` (shadow.one: 767
  vertices, skinned, PRMODE 8 = untextured Gouraud, vertex colour 0x80 grey) into the frame with the harness's mesh
  state (depth GEQUAL, Z write) at Sonic's pose +0.02 up, so the silhouette covers his body in white. b21 vstress
  phase 0 (`build-pvr/vs/run_w21` vs `run_w21ns`, `-DVS_NO_SHADOW`): the only difference is 774 pixels inside Sonic's
  box, colour (248, 252, 248); no mid-frame flush in either run (flush pool 0). In the game this model belongs to the
  shadow pass (its own FRAME / target); open: check that the game's shadow pass reaches its render target and not the
  frame once stages render.
- `stream_ptop.patch` adds about 7 ms of GS backend CPU on stg061 1x (117 -> 124 ms per frame, emulator), most likely
  the `packed_fast` vertex-alpha pre-scan and the DMA syncs of list spills. Not profiled yet.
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
