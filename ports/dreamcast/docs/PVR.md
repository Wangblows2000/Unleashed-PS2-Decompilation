# GS -> PowerVR2 backend v2 (`src/pvr/`)

**Status (28 Dec 2026):** the port is considered finished at release 52676467f; later releases are bug fixes. The speed goal was not met in every stage: figures (console estimates) and open points are in HANDOFF.md.
Game meshes that take the direct strip path are in the last section ("Direct mesh draw").

Release `52676467f` (28 December 2026; diagnostic disc `a83a79dfd`), tested in the emulator only. Frame times per stage and boss are estimates and stand in `../HANDOFF.md`; 40 ms is not reached everywhere.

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
- Palette RAM: units reused once no frame in flight uses them; failing that, a unit not used by the frame being built, after a wait
  for the PVR (counted `pal_steal`); none: the primitive is dropped (`pal_full`, field N of the overlay). A 256-entry palette starts at a bank; with
  aux 128 (all `btn` ones: 128 colours) it takes the bank's first 8 units and 16-colour ones may use the other 8. 16-colour palettes keep out of the
  units one 256-entry palette needs while the others have one unused for 64 frames; if such a palette finds no room, the bank with the fewest units in
  use is emptied for the next frame (one draw lost). Test: tests/pvr/inflight.sh.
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
- The models in `.nep` leaves (type 1) get native mesh packets too (`assets/tools/sno/nep_plugin.py`, docs/VU1.md "Models in particle leaves").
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
- Park table size (hw-upload 2026-12-22): the game uploads a texture before nearly every use, so per drawn update the
  same textures replace each other in GS memory (Apotos night 571 uploads, Dragon Road start 557, tutorial 228; skipped
  updates upload nothing, so divide by the drawn frames, not by the flips). `upl` and its bytes on the GS-PVR line count
  those GS transfers, not VRAM loads (loads = `dma` + `sq`, or `loaded` on the `GS-PVR UPL` line, with the reason the
  copy was gone). With 64 park entries a cycle of 68-87 textures dropped each copy just before its re-upload: 2174 of
  2578 loads of the night run and 1215 of 1567 of Dragon Road were `table full`; view table, VRAM budget, CLUTs and
  PVR waits caused none. `PARK_MAX` 128, per drawn update: night 29.9 loads / 67 KB / 2.95 ms -> 0.1 / 0.1 KB / 0.03 ms,
  Dragon Road 14.5 / 76 KB / 1.62 ms -> 0 (Flycast times; DMA is instant there). Watch `peak N of 128`.
- Upload sets (hw-uplid 2026-12-22; `gs_pvr_run.h`, `gs_pvr_set.h`): the game writes one called sub-chain per texture (one or
  two transfers: CLUT, image) and calls it again for every use. The VIF1 walker offers each call, and each row of them (a model's texture list in one tag, dc_gspacket.h `GP_TEX_CODE`), to `gs_pvr_upl_run`; a packet
  whose uploads are held by a set is taken in one step, without GIF parsing or identification of its transfers.
  - Taken only if: every word of the packet with a meaning equals the set's (addresses, formats, sizes, sources); the
    asset's stub (magic, check, block offset, span), read once per DMA chain (`dc_dma_chain_serial`), is the one the set was
    made from; no DT binding; no render target over the blocks. Everything else goes transfer by transfer as before (`run_learn` then makes a set).
  - Why the source can not have changed: leaf data is written once by the asset load, before its address reaches the game;
    other data there has another stub or none; pages that move or are compressed keep address and bytes; CLUTs the game
    animates have another source address, or overwrite the stub.
  - A packet found once is known by a mark in itself (hw-tex2 2026-12-24) and not compared again: the ADDR word of its first tag, a cnt tag, which the DMA does not read, holds the
    `uid` of its set. The game writes a texture's packet once, when it makes the texture list, and calls the same memory every update. The mark ends when the packet is written again
    (`func_00538C00` / `func_00538ED0` store the whole tag, ADDR 0) and with its set (`uid`: VRAM taken back, age, record wanted elsewhere, another distance between its uploads, given to the other copy of its asset: `run_twin`); who frees or
    reuses the memory does not matter, and nobody has to tell. `func_00539180` adds one difference to all destinations of a packet: the first is read every time, the others follow (`rs_shift`).
    What covers the uploads in between (2D, movies, transfers sent another way) is seen as before: a covered member is asleep or its set is gone; stub, targets and bindings are asked
    at every packet. New code that changes a packet in place in any other way must clear that word. Stats builds compare one known packet in 61 whole: `known packets differ` must be 0
    (GS_PVR_RUN_CHECK: every one).
  - The transfer registers, the open transfer and the asset sequence a packet leaves behind are only noted (`rl`) and put in place when a
    transfer sent another way needs them (`rl_sync`: a write of BITBLTBUF / TRXPOS / TRXREG / TRXDIR, image data, the set's end). The GIF
    parser's tag layout is not touched: the packet's tags are complete.
  - A member another upload covers goes to sleep instead of to the park: it leaves `us[]`; slot, records, CLUT copy, VRAM and views stay
    as they are. The packet's return wakes it (`rs_wake`: a CLUT and its texture right above it, sent in this order, over uploads of sets: every packet of two transfers in the memory images looked at, 386; `rs_wake_gen` the rest): one place in `us[]` for the whole set, the state byte of each upload, nothing else
    (hw-upload3 2026-12-23); over set members only, i.e. nearly always, in one piece of code (hw-upl). What a swap asks of a slot (block range, set, live or asleep) is one 8-byte
    record, `ub[]`; the words every packet and draw touch lie together (`PVR_HOT`). VRAM pressure and the park's age limit end the set (`rs_free`). The game sends one asset to several
    GS addresses: a set asleep as a whole is moved to the address the packet names (`rs_move`).
  - Views have no TBP0 hash: `view_get` finds the live upload at TBP0 (`us_base`: hash of the slot last put at a block; else the search of
    `us[]`), then the view in that upload's chain (`view_t.blk` = block offset in it). So a sleeping upload's views need no change to be out
    of reach, and a set moved to another address takes them along. A view baked with a CLUT whose upload is new (another `seq`) is
    checked again (`view_pick`) and kept, not made a second time.
  - A known packet only writes down its set (`pd`, 2026-12-25); the tables are brought up to date when somebody asks (`pd_sync`): from the newest packet back, an upload is live if no newer
    one touches its blocks, so a texture covered before anything was drawn with it costs no wake. `tex_view` answers without that when no later packet touched the span of the set. New code that
    reads `us[]`, `ub[].st` or `rset_t.nz` must call `pd_sync` first. Stats: `packets put off`, `looks` (runs of `pd_sync`).
    A set sent to another address (190 of 322 packets of a picture of 0x4E) moves without that when a later packet lies over its texture (`pd_off`, 2026-12-27), also if its CLUT is still
    live: no TEX0 names a CLUT without its texture. Not if a single transfer found that CLUT in place and left it (`rs_mix`, 2026-12-28): another packet of the asset, its texture elsewhere, is drawn with it. A full list first loses what later packets cover (`pd_pack`). Replayed over a RAM image of 0x4E: 23 -> 5 looks, 235 -> 126 wakes a picture.
    Host tests: `tests/pvr/pd_move.c` (the list against the plain rule), `upl_view.c`.
    A set whose first upload is not a CLUT moves the same way when later packets lie over both uploads (2026-12-28).
  - `tex_view` (hw-tex2 2026-12-24) finds the view of a TEX0 by one note per set: `rset_t.mv`, the view it was last drawn with, and in that view the TEX0 (`klo`, `khi`; CBP as distance
    from TBP0, sets move as a whole). It holds while every upload of the set is live; a new set and a set with another distance start without one, a view freed or bound to another CLUT loses
    its key, a baked view is noted only if its CLUT is a member of the same set, banded levels never, and with any DT binding the note is not asked. Else `tv_find`: the look-ups below.
    (hw-tex3 2026-12-27: `run_take` put the texture's slot under its CLUT's block in `ubh`, and `mv` had 8 bits while views take new places up to 384 before one is used again: the note missed
    when the picture had a while behind it. Both gone.)
  - `pal_bind` (hw-tex3) asks the CLUT's upload first: `ub[].pu`, the units it was bound to last. Its CLUT can not change while it has its slot, and `pal_bind_new` clears `pu` for units it
    writes, so CSA and size are all there is to compare. Else the key (`pbm`), then the search of all 64.
  - A view of a banded level (`view_t.band`) asks `view_pick` at every use: whether it may be drawn hangs on the uploads of its other
    bands. A DT binding (movie) goes before any upload at its TBP0: an upload over it ends it, so one that is there is the newer.
  - Sets are found by the source address of their first transfer (`sh`). Tables: `RS_N` 176 sets of 64 bytes (`RS_T` 2 transfers; a longer packet counts as `other form`), `UPL_MAX` 352 slots, `RC_MAX` 384 records (peaks with larger tables: 138 / 279 / 279 over stg061 -> stg174 -> stg031, 117 / 235 / 235 in night 0x3C; with 96 / 288 / 192 night 0x3C kept ~27 packets a frame on the old path, records on the heap). A full table ends sets (`upl_take`, host test tests/pvr/upl_full.c).
  - Line `GS-PVR SET:`; `by transfer` = learned, `other form` = a call that looks like an upload but is not one the set code knows (0 expected).
  - Test build: `#define GS_PVR_RUN_CHECK 1` at the top of gs_pvr.c (not a make switch) runs the old identification beside every packet taken
    (`gs_pvr_runchk.h`) and compares upload, CLUT, texture bytes and the whole upload table, and every view a draw gets (record, CLUT
    pairing, bands, VRAM and the data in it) with a look-up without index, chain or cached view: `GS-PVR SETCHK: ... 0 differences`.
  - Host test tests/pvr/upl_view.c: the same source under random packets, draws, bindings and flips against an oracle; also with a full view table.
- Multi-pack API kept for packs outside the AFS (tests, development): `gs_pvr_attach_pack` (up to 8),
  `gs_pvr_detach_pack` (releases uploads identified from it). Hashing runs only while a pack is attached (release).
- VQ gate per class (`pvrtex.VQ_GATE`, class from the inventory path: AFS entry name, then container/file names such
  as `cp_*`, `ui_*`, `*result*`): UI 32 dB, world and characters 30 dB, particles 28 dB, `btn` never (class version
  3). Below the gate the RAM plan can still force VQ (next section). Visual check of three textures at 30.7-32.4 dB (two backgrounds, one results banner): VQ blocking barely
  visible at 2x zoom; the banner is UI-classed since class version 2.
- Button prompts (`btn`): the original and substituted sha1 of every `.svr` row of `converted/buttons/map.csv`
  (docs/BUTTONS.md) are class `btn`, never VQ: T4 -> PAL4 + ARGB8888 CLUT (exact), T8 -> PAL8 + ARGB8888 CLUT (128
  colours, `pvrtex.pal128`, from the palette alone since textures share one by its hash: at most 7 of 255 off, class version 10; the T8 view binds the unbaked PAL8 record and its CLUT goes to a palette bank at draw time), CT32
  -> 16-bit colour by alpha content (ARGB4444 for anti-aliased glyphs). Chain: `assets/tools/buttons/afs_plugin.py` is loaded after
  `pvrtex/afs_plugin.py`, substitutes the prompt leaf and calls the pvrtex converter with the substituted bytes, so
  the records, stub check and svr id come from the substituted pixels (leaf cache tag
  `buttons-<map>-svr-pvn1-svr-<pvrtex tag>`).
- Substituted SVRs inherit their original's class (2026-12-21): the converter sees only substituted bytes, whose sha1
  is in no inventory, so the vmutext atlases (VMU caution / save messages) and the options-menu label images
  (fskip_menu) fell to 'world' and were stored at 1/8 per side (256x256 -> 32x32: unreadable text). `afs_plugin.SUBST`
  maps every `.svr` out_sha1 of converted/vmutext/map.csv and converted/buttons/map.csv to its original's class (then
  `btn` overrides); it is part of the leaf cache tag. tests/pvr/check_btn_pvn.py fails on any reduced vmutext
  substitute in a built AFS.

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
- Cut-outs keep their pattern (`cut_shift`, hw-water 2026-12-24): a net or grille with holes smaller than a reduced texel closed to solid blocks with a few square
  holes (console photos of Adabat day: `sea_na_net00`, the safety net on both sides of the pier, 256x128 at 1/8: grey blocks over the water; alpha coverage 0.51 -> 0.76).
  A cut-out is now reduced only as far as the drawn mask agrees with the original's beyond chance (Cohen's kappa >= 0.4, `CUT_KEEP`) or differs on at most 5 % of the texture. In 383 reduced
  cut-outs 13 leaves change (nets, fences, gates, grilles; +27.6 KB in all, at most +13.3 KB in one AFS entry; the net 1/2 per side, 1,184 -> 2,848 B). Not a depth or list fault: in a TA dump the net's draw owns
  11,483 of the 15,669 grey pixels, and the same scene with the new texture has 7,077, with the full-size one 5,192.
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

## Two-layer materials (hw-upl 2026-12-24)

An NN material with flag 0x800 draws its mesh twice, the second time with the registers of context 2 (TEX0_2, ALPHA_2, TEST_2, ZBUF_2). The context comes from
PRMODE (PRMODECONT 0), written before each layer, not from the GIF tag's PRIM: `build_full` takes CTXT from the same register as the other attributes
(`cur.ctx`). Until 2026-12-24 it took PRIM's, so every second layer was drawn with the first one's texture and blend, since the first version of the backend.
In the disc's 2,994 distinct models 47 distinct material states are of this kind:
- 24 (Werehog enemies): layer 1 the diffuse, ALPHA A8 (Cs x FIX, FIX 0x80 = Cs), TEST without alpha test; layer 2 the environment map, ALPHA 11 = Cs (1 - Ad) + Cd Ad. The
  diffuse's texture alpha is the mask: 0 where the map covers it, and there its colours are filler (cyan, magenta). On the PVR layer 1 is ONE / ZERO with its
  texture alpha on, so the tile buffer holds Ad, and layer 2 INVDESTALPHA / DESTALPHA at the same depth (GEQUAL), both in the TR list in GS order (no autosort). Not in the OP
  list, though opaque: a translucent draw sent before the enemy and in front of it would then come between the two layers and change Ad.
- 23: a second layer added or blended by its own alpha (As). Its first layer, and any other draw with FIX 0x80, goes to the OP list as an opaque one: `build_full` keeps a FIX 0x80
  draw of context 1 in the TR list only while ALPHA_2 blends by Ad (both contexts' registers are written before the first layer). ALPHA_2 of an earlier material may still say so: then the
  draw is in the TR list without need, with the same picture. (Before hw-ad all FIX 0x80 draws were in the TR list, SRCALPHA / ZERO.)
The second layer's texture has its CLUT elsewhere in the GS's CLUT buffer (TEX0_2.CSA is not 0). CSA does not say which CLUT it is: a texture baked with its CLUT (T8, and the T4 of
`t4_plan.tsv`) is bound by the CLUT upload at CBP alone (`view_pick`). With CSA in the test such a second layer had no view (`PVRTEX MISS view`) and was not drawn at all; the native strips then
sent the first layer again for every batch. A second layer that has no view is now passed over with its first one (`skin_two`).
TEX0_2.CSA is 31 in the 0x4E battle, TEX0_1.CSA 0 (RAM dump).
Emulator: Flycast renders a 565 target to a texture without alpha, so Ad reads 1 and the enemies stay cyan in its pictures, whatever we send. The PVR's tile buffer has alpha
for every output format. Judge these materials with a core that has `tools/flycast/0008-rtt-tile-alpha.patch`, by a TA dump (`tools/prof/pvr_fill.c -p`) or on a console;
pvrtest draws to the screen buffer, where every core keeps the alpha; pvrtest_flush draws through a 565 target and needs the patched core.
Checked in the 0x4E battle (3016272b9), cyan / crimson pixels at field 1450: base dump 5,147 / 1,015, new dump 612 / 2,926, emulator with 0008 (another run) 513 / 2,921. The new dump against the GS
equations over the disc's own textures: mean difference 10 to 14 of 255 on the enemies' pixels in three dumps (the disc's build reduces the textures). The cyan that is left is the diffuse's own (alpha 1).
A first layer with FIX other than 0x80 (no such material on the disc) would leave FIX as Ad: not exact. A mid-frame cut between the layers would lose Ad (the copied
background has alpha 1: the diffuse shows): `dc_strip.c` `skin_two` asks for the pool room of both layers before the first, so a cut falls before the pair. One batch drawn by
the VU1 program instead can still be cut; asking there too was tried and left out: with the pool filled to 40 different levels before the pair (pvrtest_flush, 48 entries of pool) no cut fell between the layers
in 760 pairs without it, because list streaming makes the room first (cuts at all: 2 in 1,800 fields of the 0x4E battle, 0 in the other stages measured). Console check pending: destination alpha blending (pvrtest, right edge of cell (1,1)).

**One layer where one is enough** (hw-onelayer 2026-12-28; build time, `assets/tools/sno/layers.py`). 32 of the 2,906 distinct models have two-layer meshes (96). Where the second layer adds a
texture that is black all over a triangle, the triangle is moved to a mesh of its own behind the old one, with a one-layer material (the first layer's words); a mesh of such triangles only just
changes its material. Two-layer strip vertices: Raybird 2,851 -> 1,707, Dragoon 2,714 -> 1,694, Lancer A 414 -> 338; a mesh is split from 200 such triangles on (a mesh of its own costs
time as well). Black means every texel that a filtered look-up at the size on the disc reads (`diet_shift`: 1/4 a side here), for the file's u v: no motion file moves these materials (`.snv` of Dragoon: material 4). Dark Gaia 1, 2 and Phoenix:
the glow covers nearly everything, nothing is taken.
Dark Gaia 1 and Dragoon's body have the same colours, texture function and u v in both layers: `assets/tools/pvrtex/join.py` stores min(255, first + glow) as the first texture and what is over 255 as
the glow, per texel of the disc's size; the glow is then black in 96 / 99 % of the texels. Vertices drawn twice: Dark Gaia 1 5,401 -> 862, Dragoon 2,714 -> 1,380. Both are 16-bit colour then: leaves 1,728 -> 8,512 bytes (Dark Gaia 1), 1,472 -> 4,416 (Dragoon). No fog in either layer (with it on the first one the sum would differ). Dark Gaia 2's
glow has another texture function (0x122): not joined. To be shown in the game: that nothing moves the glow's u v or colour, and a picture pair.
Test: `tests/vu1/layer_check.py` (readers of its own, texel by texel; 3 faults found), `nm1_check.py` behind it. Gain: an estimate (0.2 to 0.6 ms in Raybird and Dragoon), not measured.

## Graphics policy (fixed decisions, `src/pvr/dc_gfx_policy.h`)
Central, fixed draw decisions (no run-time or build switches; the original paths are gone). One decision point per category; nothing touches collision, physics, gameplay logic or hit detection. Active: blob shadows, no post-processing, particle cap 64 with thinning, decoration draw cull, draw distance x0.75 (far clip, NN object cull, fog), and frame skip (`dc_fskip_mode`: Auto default / Off / 2..16; a skipped frame runs the update and drops its draws and scenes; options-menu row, src/platform/dc_fskip_menu.c). Report: `GFX:` lines after each `GS-PVR:` report (decisions; displayer draws; owner-class histogram `vptr:draws`).

| Category | Decision point | Rule | Mode |
|---|---|---|---|
| Shadow | `gs_pvr.c` `gfx_class` (build_full) | offscreen target (not screen-class) whose first non-clear draw is untextured geometry = SHADOW (silhouette pass; a blur of it stays SHADOW). Its draws are not recorded (no scene, no RTT); a draw that samples it (the ground projection) gets a 64x64 ARGB4444 radial blob over the target's extent, with the game's geometry, UVs, depth test and order, TR SRCALPHA/INVSRCALPHA, alpha `blob_alpha` (0x50), no depth write | fixed |
| Character shadows | game `func_00508660` (`ld --wrap`, `dc_gfx_policy.c`; hw-sil2) | the game's stencil shadow-volume pass, one function with one caller (0x111F30). TEST 31011 on FBP 0x108 and FBP 0 with FBMSK ffff00ff (counter clear), the volumes 71001 (alpha test NEVER, AFAIL FB_ONLY, untextured), two copies through CT16, 3d011 with destination alpha: the backend draws none of it. Its caster list (+0x210) is emptied as the pass does at its end and nothing is built: no ground rays, matrices, packets, DMA tags, VU1 runs; an empty list is the game's own case. The backend's own rows (Shadow above) never fired for it (`shadow drop 0 blob 0` in every run looked at): the port shows no character shadow. The PVR's modifier volumes, or a blob quad from the caster list, could; not done. Counter `character shadow passes skipped` on the GFX line | fixed |
| Post-processing | same | offscreen target fed from a render target = POSTFX (reduction / blur / glare buffers); draws into it, draws sampling it, and a screen target sampled into itself are dropped. The present copy (screen target -> another screen target, the game's FBP 0 -> FBP 0x70 copy) is never touched | fixed |
| Particles | game draw dispatch `DisplayerBase_vfunc01` 0x000D28B0 (`ld --wrap`, `dc_gfx_policy.c`) | owner (displayer +0x28) with vptr (+0x1C) NepsTask 0x00850EF0: THIN draws every effect while the previous frame drew at most `part_keep_below` (4) of them (lone hit / ring / damage cues), else 1 in `part_keep_1_in` (3) by a stable per-instance hash; simulation (NepsTask_vfunc03) runs unchanged. Spawn: the game's own live-effect cap `D_008714B4` (200; read only by the spawn func_002AF480, never written by the game) is set once per presented frame to `part_cap` (64) under THIN, 0 under OFF, the game's value under FULL; at the cap the game kills its oldest killable effect (node flag b2 == 1) or refuses the spawn with -1, its own heap-low path | fixed |
| Decoration | same dispatch | owner vptr in the decor table (GimCommonDecoration 0x00859CD0): draw skipped; its update and the collision it sets up (func_00461570) run unchanged | fixed |

Evidence: `tests/pvr/pvrtest_gfx.c` (game-shaped shadow + bloom passes; Flycast, deterministic, PNG per mode): the policy cuts 5 scenes / 4 RTT / 2 capture copies per frame to 2 / 1 / 0. vstress (no offscreen targets): identical prims and verts.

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
| Framebuffer-sourced textures | display-sized targets render to a shared capture: 512x480 (480 KiB, a plain 512x512 texture) when the GS extent is at most 512 pixels wide, as the back buffer's (FBW 8), else 640x480 (render pitch 640, a 1024x512 stride texture, `TEXTURE_MODULO` 20, 600 KiB); a wide buffer that holds narrow captures only for 3 s gives its last 120 KiB back (`dc_pvrmem_trim`) | PVR RTT | done | captures come from one pool, a buffer is taken when a scene is rendered and only if nothing still needs it; a scene that goes on from its own picture stays in that buffer (`scn_dst`; as many as there are pictures still to be read: the newest of each screen target and every older one an open scene has sampled, at most `SCR_N` = 9 (5.4 MB); game logs so far: 2) | cell (2,2) = copy of (0,0), mean diff < 12 |
| GS Z (ZTST GEQUAL/GREATER/ALWAYS) | STQ prims: z = Q; non-STQ: z from a per-frame fit Zgs = a + b*Q | ISP depth (1/w float) | done | needs >= 5% Q spread among depth-tested STQ prims; before the fit: Z * 2^-zbits + 1e-6 | cell (3,1) boundary at x = 560; fit a=1000 b=8e6 recovered exactly |
| GS textures CT32/CT24/CT16, T8/T4 + CLUT | build-time records (assets/tools/pvrtex) stored in the asset itself (native leaves, identified by source address) or in a pack (keyed by transfer hash); T4 PAL4, T8 baked VQ/16-bit, CT32 565/1555/4444, CT16 1555 | TSP twiddled 565/1555/4444, VQ, PAL4; DMAC ch2 VRAM64 | done (test ELFs); in game after the AFS plugin is applied | T8 VQ lossy (gate per class: UI 40 dB, world/character 30, particles 28); T8 that fail VQ cost 2 B/texel; ARGB8888 palette | dev ELF: 73/73 records bit-exact vs runtime converter; `pvrtest_inl`: native leaves == original-byte path pixel for pixel (10 textures, 3 paths) |
| GS upload source lifetime (GS keeps its copy) | native-leaf uploads load their VRAM texture / copy their CLUT at transfer time; freed when a later upload or render target overwrites the GS blocks (the game's only texture release); a re-upload of the same record within the next frame reuses the VRAM (no load) | VRAM, malloc (CLUT) | done (test) | live GS copies are not evictable (like GS memory, bounded by the game's GS use); parked copies are | `pvrtest_inl` row C (staging buffer overwritten before the draw); lifetime run: release -> free VRAM back to baseline, reuse 16/16 in place and on swap |
| CLUT bank management | 64 units of 16 keyed by CLUT record identity (shared across CBPs/re-uploads); reuse after retirement, else steal a unit unused by the current frame (counted), else drop (counted) | palette RAM | done | stolen unit may show in an in-flight frame; T8 never uses palette RAM | pressure run: 0 steals, 0 full, 12/12 |
| GS memory (4 MiB) | texture VRAM budget + LRU eviction of re-creatable views whose frames retired; frees deferred until retirement | 8 MiB VRAM | done | budget is soft: textures still used by unretired frames are kept | pressure run: 252 evictions, 12/12 |
| ALPHA blend | Cs/Cd/0 x As/Ad/FIX -> PVR src/dst factors | TSP blend | partial | subtractive and other combinations approximated (SRCALPHA/INVSRCALPHA, warned); no overbright. Ad = destination alpha (tile buffer; 1 for a PSMCT24 target; lost over a mid-frame cut: the copied background has alpha 1), FIX 0x80 = 1 ("Two-layer materials") | cell (1,1) |
| Alpha test GEQUAL/GREATER | PT list, ALPHA_REF 0x80, blend always SRCALPHA / INVSRCALPHA (hw-order 2026-12-22; was ONE / ZERO without GS blending) | PT list | partial | LESS/LEQUAL/EQUAL ignored; ref fixed at 0x80; Flycast discards failing texels with any pair, so the pair is checked by the PVR-GUARD line, console check pending | cell (2,1); `pvrtest_strm` case 21 |
| Fog (FGE) | rigid meshes: the fog table (src/pvr/ta_fog.h), no fog word in their vertices; everything else, and a mesh whose fog line is not the scene's: vertex fog via offset colour alpha | TSP table and vertex fog | partial | skinned meshes and the VU1 kernels keep vertex fog | not tested |
| Scissor | PVR user clip (32 px tiles, rounded outward) | TA user clip | partial | tile granular | cells clip correctly; no finer test. Changes: `clip_to` (chip bug 18) |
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

## Measurements
Older emulator measurements (build-time textures, native leaves, RAM rule, real-asset stress, stress bottlenecks, 2026-12-08/09) were removed 2026-12-14; see git history. All timings below are emulator numbers.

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
- Build memo (`dirty = 2`): replaced on 2026-12-25 by the state table `kt[]` in `gs_pvr.c` (comment above it): 16 states of a cache line each,
  keyed by all that a state without its texture depends on; a build with a known key adds the texture's words only.
  `state_make` computes what is new. Host test `tests/pvr/state_eq.py REF.c [steps [controls]]` compares every build with an older `gs_pvr.c`.
  Code that gives `state_make` another input must put it into the key, or clear `kl` (geo_build, late_tr, cur_new do).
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

### PVR render time per picture (hw-fill, 2026-12-22, estimate, not a console measurement)
Flycast reports the PVR as free. `tools/prof/pvr_fill.c` rasterises the captured TA data of one picture (Flycast core with
`tools/flycast/0007-ta-dump.patch`, pads from `tests/pvr/fill_pads.sh`) and counts tiles, triangles, shaded pixels and texture
words; its header lists every constant with its source, guesses marked. est = ISP and TSP side by side, worst = added up.
The present copy (512 -> 640 columns, linear 565) was put at 4.1 / 11.3 ms of every picture (3.15 with the later tile figures below).

`src/pvr/ta_pass.h` drops the translucent runs that draw nothing (the game's full-screen fade / filter quads at alpha 0, two
to four in each stage picture, 2.5 ms each).
`tests/pvr/fill_check.sh FILE.tad...` prints before / after and compares the pixels of every scene; `test_ta_pass self` checks
the rule, and the masks kept over a flush, on random lists against an exact depth model.

| picture (ms) | OP | PT | TR before -> after | picture est | picture worst |
|---|---|---|---|---|---|
| tutorial, prompt | 4.7 | 0.0 | 10.9 -> 3.2 | 19.4 -> 12.7 | 37.3 -> 29.3 |
| tutorial, start | 4.3 | 1.1 | 17.0 -> 3.0 | 25.8 -> 12.7 | 51.5 -> 30.9 |
| Dragon Road 5 s | 3.9 | 0.0 | 8.6 -> 1.6 | 16.7 -> 10.2 | 31.1 -> 23.6 |
| Dragon Road 10 s (flushed: 2 game scenes) | 9.5 | 0.8 | 15.5 -> 3.4 | 31.0 -> 19.3 | 61.1 -> 43.1 |
| night 0x3C 10 s | 4.5 | 0.7 | 8.5 -> 2.5 | 17.9 -> 12.1 | 36.4 -> 28.7 |
| Chip talk | 3.1 | 0.0 | 11.3 -> 6.4 | 19.4 -> 14.4 | 38.9 -> 33.9 |
| loading screen | 3.1 | 0.0 | 17.0 -> 11.8 | 25.0 -> 19.9 | 42.5 -> 37.1 |
| title menu | 3.1 | 0.0 | 36.5 -> 23.8 | 44.5 -> 31.8 | 122.1 -> 91.1 |

OP / PT / TR: the game scenes only; picture: with the present copy and tile overhead.

**Second table and three cuts (hw-fill2, 2026-12-24, estimate; disc od0).** Where the time goes now, est / worst ms: title 32.4 / 94, 0x4E battle 22 / 56,
night 0x37 22 / 56, Dragon Road +600 fields 14.7 / 32, +1200 21.9 / 42. The present copy is 3.15 of each, tile overhead 0.9 a scene.
- Vertex alpha 0 strip by strip (`ta_pass.h` `tv_fades`, `tv_aside`): particles fade one by one, so a run stays visible while most of its area is not (Dragon
  Road +1200: glow billboards, 7.5 ms, two thirds of it alpha 0). `tz_pass` has the OR of a strip's colours at its end; an invisible strip that writes no
  depth is moved to x -64 and the TA drops it. (Not a degenerate strip in place: the chip draws those as lines.) Dragon Road +1200 21.9 -> 17.4 ms, battles
  -0.1. CPU: one test a strip, at most 1,400 strips a picture = some 40 us; no second walk over the vertices.
- Opaque layers at the head of the TR list (`tz_lead`): sent at the end of the opaque list, where only the top one of a pixel is shaded. Conditions
  in its header; stops at the first run that blends, so the order against translucent layers stays. Stages have
  only the present copy there: no gain, one header read. (The title's gain first written here, 32.4 -> 25.1, was counted on captures: on the disc its layers came
  with GEQUAL and none was moved until 2026-12-28.) It goes between two `ta_none` strips, as its clip state may differ from the opaque list's and from the closing header's.
- Title and its menu (game mode word 9 only, `dc_title_shown` / `dc_game_title`; 2026-12-28), three steps. All ms are counts on captures (tools/prof/pvr_fill.c), not console runs:
  1. `title_scene` (pvr_ta.c): where the opaque list wrote no depth, `tz_lead` takes GEQUAL as ALWAYS and vertex alpha 254 as 255. Menu 32.1 -> 21.5 ms.
  2. `title_cells` (title_cells.h): each quad is taken apart in cells of 1/16 of its texture. Empty cells are left out, opaque ones go to the opaque list with a depth of
     their own and hide what is below. title_masks.h holds the cells by record hash (tools/prof/title_masks.py, from captures); a texture with another hash is drawn whole.
     Menu 11 ms with step 3; SH-4 8.0 ms an update for 5.34 (emulator). Colours differ by at most 1 of 255 (host).
  3. `copy_gone` (gs_pvr.c): the 512-wide back buffer is drawn at 640 and sent to the framebuffer in place of the game's copy of it. Where the display's scene holds
     anything else (a fade), the copy stays, pixel for pixel. A build with statistics prints why. Without the copy a picture waits for the render before it.
  Tests: tests/pvr/test_ta_pass.c, tests/pvr/title_cells.sh. Pictures against the disc before: fades, logo, menu, Options, Start Game (Flycast).
- Werehog radar (`dc_gspacket.c` `__wrap_func_004E4930`): the game cuts the radar out with a full-screen mask of alpha 0 that writes depth. A GS scissor of
  the window's box from the mask to the radar's end makes that 16 tiles. Only where the radar shows (seen in 0x37 and 0x4E battles; elsewhere at night it was hidden by a bug of ours until hw-far2d, COMPATIBILITY.md "Fixed 2D view keeps its far plane"). Six such captures with that clip put in: pixels equal, -1.6 to -2.4 ms (worst -3.6 to -4.2). What the game draws later
  tests ALWAYS or lies in front of the mask.

### State to header (hw-walk 2026-12-23)
- `geo_build`: target, transform and clip are kept while FRAME, ZBUF, SCISSOR and XYOFFSET stay the same on a screen target; forgotten at a flip and a
  DISPLAY write. `hdr_words` makes the header's words directly; tests/pvr/hdr_words.sh compares them with `pvr_poly_compile`: 0 of 4,000,000 differ.
- The pointer forecast's scene density counts entries that draw (`strm_draw`: what `ta_pack` left, of a part sent unread what `ta_opb_est`'s sample finds on
  the target): undrawn strips sent unread made it too low. Case 4 of ta_pack_host.c, 40 other seeds, 8,960 frames, past the cap with the estimate alone /
  the TA register: hw-strip2 2 / 0, without this 5 / 1, now 1 / 0; cuts 1,860 / 2,024, 1,694 / 1,845, 1,900 / 2,052.
- Tried and removed: a link in each header to the next, so that `tz_pass` leaves a run once nothing more in it matters. It applied to about 9 runs an update
  (most runs write depth): `ta_send_list` 2.23 -> 2.27 ms in Dragon Road, 1.89 -> 2.03 at night.

### Budget of a streamed scene: `ta_pack` only where it is needed (hw-pack 2026-12-22)
The room is the large buffer set's 1,043 KiB less 16 (`VB_ROOM`; 1,012 until hw-cut; a scene of several passes 28 less, `VB_PASS`; 640 KiB until hw-floor, "Two buffer sets of unequal size"; the numbers below are from then). `strm_send` adds to `strm_vram` what the TA stores for the entries it sends:
- by the bound, without reading them: 40 bytes an entry (5 / 4) less what the writers know (`ta_less`: headers and clips store
  nothing, the native strips store what their lengths say: about 30 bytes an entry). At the close of a scene if all that is
  left fits that way; before that if the entries still to come would fit packed: `strm_rest`, by the larger of the last two
  scenes of more than a pool (smaller ones do not count, 2026-12-25: after two of them everything was read, 1.9 ms an update in a Dragon Road trace;
  none known: half the buffer) plus a sixteenth, at `VB_PACKED` = 27 bytes, and at least a full pool by the bound, 160 KiB (hw-walk had 108 KiB: see
  "Pool full of the lists that wait"). A scene cut for want of room counts as the whole buffer for the next two;
- else counted by `ta_pack`, which reads the list and takes out what draws nothing: strips outside one edge or without a
  pixel centre, and such triangles at both ends (an even number at the front: winding kept). Most strips are decided by two
  or three vertices.

Sent + 5 / 4 of the pool stays <= `VB_ROOM` in every case (`strm_lim`, `strm_room`).

| | entries per scene | read before -> after | pack + pointers, Flycast ms per scene | cache simulator, estimate for pack |
|---|---|---|---|---|
| Dragon Road start (shards.pad, 80 scenes) | 18,200 | all -> 15,300 | 11.9 + 1.8 -> 7.3 + 1.6 | 10.3 -> 5.2 ms |
| night 0x3C (63 scenes) | 7,800 | all -> 2,080 | 5.7 + 0.8 -> 0.9 + 0.7 | 4.4 -> 0.7 ms |
| tutorial 0x06 (147 scenes) | | 3,540 after | 1.4 + 0.6 after | 1.2 ms after |
| seven day acts (639 scenes) | | 1,510 after | 3.7 (pack) -> 0.60 + 0.34 | |
| seven night acts (792 scenes) | | 1,025 after | 3.2 (pack) -> 0.38 + 0.53 | |

Per entry read (tests/pvr/packbench.sh, OP lists of seven Dragon Road pools, 21,608 entries): `ta_pack` 113 -> 68 cycles (issue
27, misses 17, latency 24; 0.29 read misses, before 0.09: the prefetches cover less of a shorter loop), stored bytes 462 -> 475
KB; `ta_opb_est` 9.8 -> 7.5 cycles per pool entry (12 of 128 read).

Tried: reading only what the previous scene's size asks for (Dragon Road still reads 80 to 98 %); whole strips only (63 cycles,
501 KB: too close to the room in Dragon Road); 192 KiB unread in every scene (32 scenes cut in Dragon Road instead of 2). Counting
in the producers gives no gain: two thirds of the saving are strips outside the screen, which are cheapest never written (the
VU1 kernels), and then the scene fits by the bound and nothing is read. Left in where nothing is read: the PVR's set-up of the
undrawn triangles, about 14 clocks each at 100 MHz (1,500 of them, a quarter of a 10,000-entry scene: 0.2 ms; an estimate),
and their TA transfer.

Object pointers past the limit (hw-tahold, 2026-12-27): a console showed SB_ISTERR bit 3 in play. The TA then stores no more pointers, but the lists link to the blocks it left out,
and the PVR follows whatever lies there. So such a scene is not rendered (`pvr_ta.c` `scene_over`, asked in the PVR interrupt where KOS starts a render: bits 2 and 3, pending ones too,
and both positions of the TA): the last picture stays, overlay `K`. For some seconds after one, the bound leaves two eighths of the room free and decides twice as often (`ta_tight`),
and set 0's scenes go out in pieces with a look at the register before each: what does not fit loses its large objects (`send_tight`), the HUD and the lists' ends always go.
The bound itself: no coarse first look any more (one run in 512 entries missed walls close by; console only, the emulator has no register), the fifth for strips cut short also
with the register, a position past the limit counts as full, and chunks written by the near-plane path are read whole. While the register can be read, the last picture's
largest scene took less than 3/8 of the area and so does this one (what was sent, by the register once it has arrived, plus twice that share for the entries that wait), the entries are
not looked at at all (`ta_opb_quiet`); an emulator without the register always looks. Up to 5/8 in the last picture (`opb_near`, a scene of one pass
that streams): only the chunks of the near-plane path are read, each once; the register, twice the scene's share for a whole pool and twice those chunks' pointers must stay
under 3/4 of the area. Test: `tests/pvr/ta_pack.sh 10` (walls that come close, 1,920 pictures).

Object pointers (`opb_fits`): the forecast for the next pool was the scene's mean density, which entries sent unread and undrawn
lower. Now twice the larger of mean and pool density; if a whole pool does not fit that way, the next decision comes after a
half or a quarter pool, and only then is the scene cut. Past the cheap bound the sampled pointers are summed tile by tile before the
pool is read whole. tests/pvr/ta_pack_host.c case 4 (strips beside the target first,
then large ones), 40 seeds, 8,960 frames, estimate alone / TA register:

| | past the cap | cuts | most words of 24,000 |
|---|---|---|---|
| a0ecf67f1 | 12 / 9 | 2,070 / 2,042 | 27,776 / 25,376 |
| 9adc4e2c1 | 27 / 21 | 1,893 / 1,880 | 27,968 / 29,104 |
| now | 0 / 0 | 1,775 / 1,935 | 23,648 / 23,488 |

Flycast, 0x2A then Dragon Road start (one run; before = hw-pack runs of other pads): PVR-GUARD 0. 0x2A 9 cuts (8), all by the pointer
bound, before by other reasons; peak 17,824 words = 74 % (before not recorded). Dragon Road start 2 cuts in the first 88
frames (2), 0 by pointers, peak 10,040 words = 41 % (42 %). Pointer time there 2.2 -> 2.7 ms a scene, 0.25 -> 0.32 a spill
(estimate alone; different hosts). The console's register, exact, should pass the cheap bound more often: not measured.

Left, also before: a single pool that needs more than the cap by itself (over 5 tiles an entry on average). It is not known until
it is full, and its flush is one scene. With the test's largest strips doubled (radius 180 to 320 px): 352 scenes past the
cap in 2 x 2,240 frames, 728 on a0ecf67f1.

### Pool full of the lists that wait (hw-pool, 2026-12-23)
The three lists share 4,096 entries (128 KiB); one streams, the other two wait. Before, with OP streaming and PT + TR filling the pool,
the scene was cut: at once if the next draw was opaque, else at the first opaque draw after the OP list had been ended. Such cuts,
counted from sweep logs (`flush scn / pool` less the pointer cuts, `flush vram N opb N`):

| cuts for a full pool (of these for pointers) | 1b8ca4d2f (bench15a) | hw-c16 de0042ae3 (bench16w) |
|---|---|---|
| Apotos day / night | 0 / 19 (18) | 81 / 8 (4) |
| Holoska day / night | 0 / 92 | 0 / 148 |
| Spagonia day / night | 2 / 0 | 26 / 0 |
| Chun-nan day / night | 0 / 0 | 133 / 23 |
| Shamar day / night | 0 / 0 | 6 / 0 |
| Adabat day / night | 250 / 277 | 305 / 247 |
| Eggmanland day / night | 369 (201) / 42 | 426 (190) / 140 |
| all 14 (frames) | 1,051 of 22,502 | 1,543 of 23,577 |

The walker disc (bench16w) has more of them for a second reason: scenes sent unread until only 108 KiB of the vertex buffer
were left, while `strm_lim` allows waiting entries 40 bytes each. The pool shrank, the waiting lists filled it, the scene was cut,
and its parts then passed for small scenes, which are sent unread: the next frame was cut again. Dragon Road read 1,070 entries
a scene there instead of 9,600. Both causes are removed here.

Now one rule for every scene (gs_pvr.c `strm_next`, `late_tr`): the streamed OP list is ended, the TR list streams next (PT, if it
holds over half the pool), and opaque draws that come later go on in the TR list. The PVR draws that list last and in the order sent (no autosort), with each header's own
depth test and Z write, so the picture is the GS one (one exception, next item). No memory, no copy, no wait. A PT draw cannot move (a TR polygon writes the depth of
the pixels its texture leaves out; one whose alpha is known to pass can, `cur.force_a`).
- A punch-through draw after a late opaque one is drawn before it by the PVR (OP, PT, TR), and at equal depth (a decal on its ground)
  the opaque one would cover it, or not, depending on how full the pool was. So everything drawn from there on, in both lists, is moved
  nearer by 2^-15 of its depth (`strm_order`): the punch-through draw lies in front of what came
  before it, and a translucent layer or opaque draw that follows at its depth is moved as far and still passes. If only the punch-through
  draw moved, such a layer would be hidden. The step is above the PVR's plane error (2^-20 to 2^-17); runs tested with GREATER stay.
  In the recorded order of 9 stages (682 frames, every fifth with an event) only Adabat day reaches it: 44 of 89 frames, once a frame, some 290
  punch-through entries after it (652 at most), some 8,000 entries moved in all. Counter: `punch-through behind them N times`.
  The factor (`rs_z`, 1 + steps / 2^15, per state: `list_ready` sets it) is in the entries when they are written (hw-raise 2026-12-24; before, every list was read again
  before it was sent, `strm_raise`: 12,000 entries and 2.8 ms an update in the battle of 0x4E): the strips' matrix `S.M` divided by it (all four rows: x y stay, 1 / w takes it; sphere
  tests, near and far limits, depth-fit samples and fog keep the program's units, `S.zi` / `S.ln`), the generic writers' z times it, the VU1 kernels' entries in the cache when gs_pvr.c takes them
  (`vu_commit`; `own`: dc_strip.c's have it). The strip history for the generic path is without it (`vq_sync`). While it is not 1 the batch gate stays shut, so without a step
  no fast join asks. A step cannot fall into an open batch: only a punch-through state's own header makes one. Two layers in one pass (`skin_two`) need one factor for both states, else the program draws them.
- As ever while nothing is streamed: an opaque draw after a punch-through one at equal depth is drawn before it (OP list) and loses.
- Left as it was: translucent parts sent before the scene closes get no 2D tie fix (`ta_pass.h`: a run may be set to ALWAYS only when nothing
  nearer can still come, and punch-through draws may come until the close, also when there were none so far). 2D layers of one depth in
  such a part can lose triangles on a console, as before hw-pool in every streamed TR list. HUD and text come last in the frame, in the last part.
- Cost: hidden pixels of late opaque strips are shaded (the PVR defers shading only in the OP list), and `ta_pass.h` reads each TR
  entry. Counter: `opaque after its list's end N states`.
- Also when the lists that wait hold over 3/4 of the pool (`strm_tight`, before a spill): a strip run asks for three unused chunks, so each
  run then was a spill of some 80 entries. Boss state, 608 fields, model core, segment reuse in both: 245 -> 10 spills a frame, pointer check
  5.6 -> 1.4 ms, pack 2.9 -> 2.4 ms, 83 -> 100 updates; new lists 0 -> 1 a frame. Fill of the late opaque draws, first pass of two frames
  (`pvr_fill`, estimate): +0.4 to +0.6 ms (worst +1.7 to +1.8), no pixel differs from the same draws in the OP list. Host test: `ta_pack.sh` case 8.
- `strm_close` reads the depths of a waiting OP / PT list before it sends the last TR part (`ta_depths`), so the 2D tie rule still
  holds when TR reaches the TA first.
- PT draws after their list's end, or a pool full of lists that wait: the next section. Still cut: the vertex buffer; the object pointers.
- After a cut for want of room the next two scenes are read whole (`strm_last` ~0): a frame that fits when read is not cut twice.
- A closed streamed scene keeps its pool entries until the batch is sent. A new scene that no draw asked for (the copy to the display at
  the flip, a flat capture) could then find 0 free chunks and lose its first strip and background: the display picture empty for a
  frame. `seg_ensure` sends the batch first when fewer than 10 OP entries are left (at the flip nothing is cut, and no depth masks go
  into the copy or the next frame; another target's open scene is cut and takes its masks along). `PVR-GUARD: scene begun without its
  background`; `pvrtest_strm` cases 33, 34.
- Tests: `ta_pack.sh` (random scenes: header types, depth steps, depth pass; case 5: the room kept, frames after a cut), `pvrtest_strm`
  cases 1, 24 to 27, 33, 34. Broken copies of the rule fail them: late header of the opaque type, rule off, `ta_depths` off, either half of the
  room rule off, no depth step, step for one list only, `late_end` off, VU1 list not read again.
  Case 38: eight ways to write a vertex at one depth behind two steps (dc_quad.c's quad among them), each over the one before.
  `stripbench.sh` with `SBSTEP=1`: every corpus mesh with and without eight steps, then with the factor changed between two of its slices (as a scene cut there does).
  For all meshes: `SBFIELDS=6000 SBWALL=3400`; coloured skins: `mesh_corpus.py --flags 0x12,0x32 --bones-seed 7`. `quad_eq.sh`: the quads behind eight steps too.
  Broken copies they show: `own` ignored (347,842 of 505,006 entries off), `own` set for quads, `skin_two` without the factor (11,786 off), its kept matrices
  after a change (46 of 46 cuts in two-layer skins wrong, slices of at most 60 vertices),
  the near plane without the factor (2,738 of 512,545). Not shown by any test: `skin_two` when its two layers get different factors
  (it gives up, the program draws; read only).
  Depth steps (RS_MAX 8): no two-layer mesh on the disc has a punch-through second layer (96 meshes, 32 of 2,906 models, all second layers ABE = TR),
  so a two-layer mesh cannot use up the steps batch by batch.

Measured (emulator, disc f32d93f7b unless named; runs of a stage do not show the same frames, so cut counts compare roughly):
- Dragon Road, 300 updates, against hw-c16: cuts 117 -> 2; ms per update -1.6 +- 2.4 (`ab.py`, 108 pairs with equal vertices): no loss shown.
- Boss 0x16: 3e36eee62 (without the vertex buffer rule) still had 74 cuts, all for the vertex buffer, none for the pool.
- What is left is the vertex buffer: scenes of 510 to 550 KiB after `ta_pack` plus the room the waiting lists need (160 KiB)
  exceed VB_ROOM (624 KiB then, 1,024 since hw-floor: next section). Such a view gave Holoska day 13 cuts in a run where the older runs, on lighter views, had none.
- PVR time of late opaque draws, two boss scenes (`pvr_fill`, the late strips left in TR against moved to OP): estimate equal
  (17.35 and 12.16 ms a picture), worst case +0.36 ms at most; pictures equal to the byte. 72 and 94 headers, 3,076 and 2,719 vertices.
- Code +384 bytes, no data. `pvrtest_strm` PASS; `pvrtest_flush` 14 of 16, the same two cells ((1,2), (2,2)) fail without the change.
  Its forced flush now falls after cells (1,2) and (3,2): they take the background copy's dither step (one RGB565 step).

Whole sweep of the 14 stages (d25d32dfc, emulator): cuts 1,543 -> 409, 0 guard lines, 0 faults. All 409 lie in one battle, stage 0x4E (Adabat
night), at 2 a frame, none for the vertex buffer (602 KiB at most) or the pointers (10,856 of 60,000 words). Boss 0x16: 265 -> 0 cuts, -10.6 +- 2.3 ms per
update. Movies: 0 guard lines, SEGA logo 117 of 117 pictures.

### Several passes in one scene (hw-pool2, 2026-12-23)
**Off in the game since 2026-12-25** (`TA_GAME_PASSES` 1, pvr_ta.h). A console (disc 1fd5a3342, VGA, chip 11 / system bus b) stopped at 415 s in Apotos day: the PVR
never finished a render, and the perf line said `L1/0`: one further pass since boot. On 2026-12-27 bench disc a99b0f7dd hung in the first scene of two passes of its
last row: the same fault on demand. **Fault found (hw-ollimit):** `ta_pass_begin` moved `TA_OL_LIMIT` to 64 bytes below the new pass's bins (the report's
`offfd1880/ffffffc0`: limit less base is -0x40). The TA compares every address it stores an object pointer at with that limit; beyond it nothing is stored and SB_ISTERR bit 3 is
raised (System Architecture 8.4.3 and 3.7.6.1; the report says `S8`). So no bin of a further pass was ever written, not even its end of list, and the PVR followed what lay
there. The rest of the scene was right: 26 overflow blocks, as counted by hand for both passes. Now the limit stays behind all bins. Flycast ignores the register.
Proven: the wrong order of the addresses, on the console too. Very likely, until a console has drawn it: that this is what stops the render (`S` counts since boot, so bit 3 could be older). A scene that needs more than one is cut as
before hw-pool2 (`strm_flush`): colour goes on from a copy, depth is lost but for the masks, so for one picture things behind may show in front.
`TA_PASS_MAX` again only once a console has drawn such scenes: the check is src/pvr/ta_passtest.h (tests/pvr/pvrtest_pass.c, on no disc since the bench hung in it), 1 to 4 passes through the same functions, matrix and flags.
The rest of this section says how passes work.

The battle of 0x4E cannot be drawn in one pass from a pool of 4,096 entries: a frame has some 14,650 OP entries and 6,700 late ones, 7,900 to 9,700
PT and 3,700 TR, in turns. Whichever list streams, the others need more than the pool, and PT goes on after its list's end. The PVR has a way for that:
the TA is continued (`TA_LIST_CONT`) with new object lists, and the tile matrix holds several entries a tile, drawn one after the other.
Only the first clears the depth buffer, only the last writes the tile out. So depth and colour go on, exactly, without a copy. Sega's sources:
Dev.Box System Architecture 3.7.3.4.1 and 3.7.7, Holly register notes (TA_LIST_CONT, TA_OL_BASE, region array).

`pass_next` (gs_pvr.c), for every scene, instead of a cut: the three lists end with what the pool holds, `ta_pass_begin` (pvr_ta.c) waits for the
TA's three end-of-list interrupts (its registers may not change while it works; the FIFO drains, some microseconds; however long it takes, every
100 ms reported as a render timeout), sets the new bins and continues. The TA is idle then and its pointer position (`TA_NEXT_OPB`) exact: if it is
past the next pass's limit, which the estimate should prevent, a guard line is printed, no register changes, the scene is closed with the passes it
has, and cut. The GS order holds between passes whatever the list, so a PT draw in a new pass needs no depth step.
- Up to 4 passes (`TA_PASS_MAX`). Then, or with no room for vertices or pointers, the scene is cut as before.
- Vertices and overflow words go on behind those of the pass before. The bins of a further pass (48,000 bytes) come off the end of the overflow area
  only when it begins: 48,000, 36,000, 24,000 words are left (less 8 each). The matrix for several passes (28 KiB) lies in the end of set 0's
  vertices: a scene of one pass has all 1,043 KiB and may write over it, one of several ends below it, at 1,014: by its count, and `ta_pass_begin` moves the TA's own limit there and refuses a pass when the vertices are past it already; the matrix is written for every such scene (until hw-cut
  the matrix had memory of its own and every scene 1,012). In the overflow area instead it cost scenes of several passes 7,200 words: `pvrtest_strm` case 29 was cut.
  Texture memory is unchanged, main memory +0.
- KOS starts the render when all enabled lists have ended. A list bit that never ends (`TA_HOLD`) keeps it from that until the last pass (`ta_strm_last`).
- Each pass starts with an opaque strip that never passes the depth test (`emit_none`; "TA rules of the chip's bug list" below). Flycast ends its
  pass list at a tile entry without an opaque list. It covers 640 x 480 whatever the target's size: the tile matrix always has 300 tiles.
- The empty first entry of every tile matrix is pre-sorted like the others (0x30000000; KOS writes 0x10000000): the bug list says drawing may hang where the
  sort mode changes between tiles.
- `TA_OL_LIMIT` lies behind the bins of every pass and does not move (above). So the TA itself no longer keeps overflow blocks off a further pass's bins: `opb_ok` and
  `ta_pass_begin` do, by the count. It is an address the TA may store at, so it must be no other area's (register notes). 128 unused bytes lie behind set 0's overflow area; in
  set 1 it is KOS's unused header before the tile matrix.
- `ta_pass.h`: a list that ends while a further pass is possible (`ta_keepz`: by `pass_next`, or before it by `strm_next`) keeps its invisible depth-writing
  runs: what comes may depend on them. Until the review of aa80d1cbd those of a list ended by `strm_next` were dropped.
- For the console: serial line `PVR-TA: first continuation` (TA_NEXT_OPB and TA_ITP_CURRENT before and after, once per boot; both must be unchanged); `L passes / longest
  wait in us` in the perf line; `passes since boot, waits, longest` in the PVR-PEAK line; pass and finished lists in the hang report (`pN/L`).
- Counters: `new lists in the scene N times` (GS-PVR line), `ta_last.passes`.
- Tests: `ta_sets.sh` (registers, bins and limits apart, tile matrix of 1 to 4 passes, the render not started between), `ta_pack.sh` (random scenes, each pass
  compared by itself, passes refused by the TA; all of it with passes and as the game, without; frames near the buffer's size: 24 cuts -> 0), `pvrtest_strm` 28 to 30 (1 and 3 passes: depth kept, no flush; more than there are: a flush).
- Not proven on a console. Flycast draws the passes but ignores the region array's Z clear bit (without it all 32 cases pass too) and `TA_OL_LIMIT`: only `ta_sets.sh` checks the bit, and that all bins lie below the limit.
  The bench row adds `eN`, the error interrupts of its own scenes; its running line has those before it, and a hang report's `S` then has the test's alone.
  `tools/flycast/0007-ta-dump.patch` writes the first pass only.

Pixels the cut spoiled in the battle, before the change (three pictures captured at the TA, disc 56b662c54 + counters, `pvr_fill -c 0` against `-c 1`):
43 to 46 % of the screen differ, 34 to 38 % by 32 or more of 255. The whole picture is one scene of 1,001 to 1,052 KiB there (OP 401 to 467, PT 206 to 224,
TR 356 to 376), so it is also at the limit of the vertex buffer. Its bytes: nothing without fog, no strip twice but 45 KiB, no invisible layers (5 to 7 KiB);
units of six triangles repeat vertices for 101 to 107 KiB (the PVR's longest unit). What can go exactly: back faces the header culls by winding
(3,500 to 4,400 of some 9,000 triangles under such headers in the frame): `ta_pack` now takes them off both ends of a strip, 62 to 87 KiB a picture.

Measured (emulator, one run each; base = 56b662c54):

| 1,800 fields of running | cuts | further passes | waits for set 0, whole run | ms per update |
|---|---|---|---|---|
| 0x4E battle, base | 331 | | 522, 1,534 ms | 174.6 |
| the same, passes only (a4bd6f1a0) | 3, all for the vertex buffer | 370 | 20, 179 ms | 176.6 |
| Eggmanland day 0x2A (a4bd6f1a0) | 0 | 0 | 45, 518 ms | 74.5 |
| Dragon Road, base / a4bd6f1a0 | 0 / 0 | 0 | 0 / 1 | 75.1 / 75.5 |
| 0x4E battle with back faces taken off (25f1ee37a, two equal runs) | 2, both for the vertex buffer | 282 | 16, 133 ms | 171.6 |
| 0x4E battle after the review, hw-c16 859a18670 merged (64c4096a7) | 2, both for the vertex buffer | 270 | 82, 772 ms | 165.9 |
| Eggmanland night 0x54 (25f1ee37a) | 0 | 0 | 8, 73 ms | 35.7 |

The two cuts left are single frames at the limit (1,007 and 1,011 KiB counted, room 996). Part of the count is the bound for entries sent unread, as the frames
before had been smaller.

The same picture with and without the cut (test disc: 4fc53a0e7 plus a switch, 0x4E battle, game paused by pad after 20 s of running, so every picture shows
the same frame; five rounds of: passes / cut as before / a further pass forced early, 120 fields each, PNGs of the emulator, rows 40 to 479, difference >= 8 of 255):
- cut against passes: 38.2 % of the pixels. That is what the cut spoiled in this frame.
- passes split at two different places: 0.10 % (some 290 pixels, one group). Within a pass the PVR draws OP, PT, TR in this order, not the GS's; which of the two
  is right there was not examined.
- cut and early-pass pictures were the same in all five rounds, the passes' in three of five: the other two were cut frames. The frame counts 981 of
  996 KiB when all is read; after two whole scenes `strm_rest` trusted `VB_PACKED` again, sent the first entries unread, and the next was cut: a
  flicker every few pictures. Now each such cut raises the estimate (`strm_pk`; `ta_pack.sh`, equal frames of 81
  sizes: 6 were cut now and then, now none). Another stage or 16 small streamed scenes in a row clear it (hw-ta; until then one did, and a
  frame that streams a large scene and a small one cleared it every time).
0 guard lines, 0 faults. Flycast's render times are not a console's, so the waits it saves there are not measured.

### One pass: no cut for a full pool (hw-tex2, 2026-12-25)
Since hw-pvrhang a game scene has one pass (`TA_GAME_PASSES` 1), and what further passes had solved was cut again: a punch-through draw after its list's end, or a pool
full of punch-through entries. At 0x4E they are 206 to 224 KiB a picture, the pool is 128 (331 cuts in 1,800 fields before passes; 3 were for the vertex buffer).
- The translucent list, once it streams, is ended only with the scene: it is the one that takes draws of every other list.
- 10 of 32 chunks stay free of waiting entries, so that it can stream (`SHUT_ROOM`, `strm_lim`). When fewer than 5 more are left, the lists that wait take no more
  (`strm_shut`: `strm_done`; `strm_ended` says which have really ended at the TA), and `late_tr` sends every later draw to the translucent list.
- Opaque ones look as before. Punch-through ones (blend SRCALPHA / INVSRCALPHA in both lists) are blended by their alpha instead of tested, with the plain alpha table;
  they write the depth of their holes: something drawn later and farther away is missing in a hole, what was drawn before shows. The cut lost the depth of everything.
- What waits is exact: about the first 70 to 88 KiB of punch-through entries of a picture.
- Left: cuts for the vertex buffer or the object pointers, and entries of two open scenes in one list. Counters: `other lists into the translucent one`.
- `ta_pack.sh` with one pass, scenes cut before -> now: random sizes 34 -> 6 and 36 -> 7 of 72, near the buffer's size 29 -> 0 (twice), lists in turns 435 of 649 -> 43 of 311. Not run on an emulator or a console.

Before a cut for the vertex buffer the waiting lists, which take no more by then, are packed in the pool (`strm_known`): they counted at 40 bytes an entry, up to
110 KiB of the buffer, and store about 70. Once a scene, only where it would be cut.

16-bit texture coordinates near the buffer's end (`uv16` in `ta_pack`): where a scene's entries are read because the buffer may not hold them, a header's vertices
get them (24 instead of 28 bytes stored) if every |u| x width and |v| x height is 64 at most: no texel moves by more than a quarter, half texels stay exact. Not for
textures of pixels by rows. Only in scenes that need it (`uv_want`: the last whole ones came to 7/8 of the buffer by their entries, or were cut, or this one is past 3/4). How many headers qualify in play is not known (counter `headers with 16-bit texture coordinates`).

Skinned meshes (dc_strip.c `skin_run`, `skin_two`) write them so at once in such scenes (`gs_pvr_uv_next`, decided at a scene's end for the next one): the converter puts
the largest |u| and |v| of a mesh into its packet (words 6 and 7, since sno-nm1-v16), `gs_pvr_vu_uv16` asks once a state whether they stay within 64 texels' worth, environment maps
by their formula's bound. The writers then tell the exact size (`ta_less`), and the room kept for the rest of a scene (`strm_rest`) is at most what the bound said of the last two scenes,
a sixteenth more, one sixteenth more again for each cut that did not prevent (`strm_bk`): entries are read by `ta_pack` only if that does not fit. In the battle of 0x2E (c20,
cache model) reading them was 17.3 of 89 ms an update (`uv16` 8.3, `ta_pack` 7.0, `ta_shift` 2.1), the other stages of the c21b runs read almost none. Estimate: -11 to -14 ms there; not run yet.
Rigid meshes too; their far batches by a vertex loop of their own (`dc_strip_h`, 21 cycles a vertex in place of 18 and a second pass over the entries), where the header has no offset colour and
the run no alpha table. It leaves words 5 and 7 of an entry as they are: the TA does not read them.

Rigid meshes (dc_strip.c, 2026-12-27) do the same: `gs_pvr_vu_run_open` asks the rule of the mesh's largest |u| and |v| (its whole-mesh entry, sno-nm1-v17) and says so in the header it writes (`UV_SER`, as
`TAB_SER` for the table's fog: the state itself stays with floats, no packet joins such a batch); `post` packs the entries behind the vertex loop, while they are in the cache. Not environment maps, not
turned second layers, not meshes that take the old way. In the c21b traces about 2,000 to 2,500 vertices an update of late 0x18 and about 4,000 at the start of 0x4E passed the rule, skinned ones among them: at most 16 KiB of a
scene. Estimate: up to -1 ms at the start of 0x4E (`uv16`), more only where a scene now just fits; nothing where `gs_pvr_uv_next` is 0. Not run yet.

### TA rules of the chip's bug list (hw-ta, 2026-12-23)
Dev.Box System Architecture, section 9, table 9-4. Flycast has none of these faults, so the rules are checked on the entries themselves.

| rule | chips | what is sent |
|---|---|---|
| 18: a change of user clip rectangle, or of the clip mode in the header, acts one strip early | all | `clip_to`, the only writer of clips: before a change, one strip of the old state in one tile, depth test NEVER (header and 3 vertices). Per scene, pass and list; also in the replay of the depth masks (`masks_put`). A rectangle already in force is not sent again. The same strip (`ta_none`) ends every list whose last strip is clipped, because KOS closes a list with a header without clip |
| 22: drawing may hang where the sort mode changes between tiles | 2.2 to 2.42 | pre-sort bit in every tile entry, the empty first one too; `emit_none`, an invisible opaque strip over all 300 tiles, first in every pass of every scene, targets included |
| `TA_ISP_LIMIT` / `TA_OL_LIMIT` are addresses the TA may store at | all | 128 unused bytes before the end of both sets' vertices (they were set 0's bins and framebuffer 0), as already behind the pointers |
| 17: a clip rectangle may hang the TA unless strips hold one triangle | PVR revision 0x01 / 0x02 | nothing: no retail console should have it. The revision is on the serial line at boot (`PVR-TA: chip revision`) and in the hang report (`rev`) |

**Registers during a render** (2026-12-25). Sega's "Notes concerning Drawing System Registers" (the sheet the bug list belongs to) forbid writing these while the PVR
draws: PARAM_BASE, REGION_BASE, FB_W_*, FB_X / Y_CLIP, SCALER_CTL, FPU_*, ISP_*, FOG_*, PAL_RAM_CTRL, PALETTE_RAM, PT_ALPHA_REF. TEXT_CONTROL has no such note. What happens then
is not said. Until then `batch_submit` wrote FPU_CULL_VAL and FOG_COL_VERT, a GS FOGCOL wrote the latter at once, and `pal_bind` wrote palettes, all while the picture before was
drawn. Now `render_regs` does, in the hook at each render's start, none running: the fog colour as the scene's last list ended, and the palettes `ta_pal` has queued
(32 units of 16 colours; full: a wait for the render). With the PVR idle a palette is written at once.

Entries per picture, counted by applying the rules to captures (`tools/flycast/0007-ta-dump.patch`; render time: `pvr_fill`, estimate):

| capture | scenes | clip words | strips before a change | entries | render |
|---|---|---|---|---|---|
| Dragon Road, 10 s | 3 | 289 -> 5 | 7 | 24,618 -> 24,377 | 21.24 -> 21.31 ms |
| night 0x3C, 10 s | 2 | 192 -> 3 | 4 | 10,632 -> 10,469 | 12.08 -> 12.24 ms |
| 0x4E battle, 25 s (older disc, with cuts) | 5 | 243 -> 10 | 13 | 37,474 -> 37,318 | 42.32 -> 42.44 ms |

The clip had been sent with every header, so fewer entries go now than before. `emit_none` costs 5 entries and 300 pointers a pass.
Checks: `PVR-GUARD: clip change right behind a drawn strip` and `no opaque strip over the screen` (stats builds, after all edits of a list);
`ta_pack.sh` (every header under the clip its state asked for, random windows over passes and cuts, masks), `ta_sets.sh` (both limits), `pvrtest_strm` 31, 32.
Not run on a console.

Waits for set 0 (0x4E battle, 16 -> 82): one for each picture whose large scene is itself the one displayed. In four runs the count is 16 plus the `present` counter of the
GS-PVR line exactly (16 + 0, 16 + 65, 15 + 69, 16 + 66). There is no copy to the display then, so two large scenes follow each other.
It costs nothing against the usual order: there the small scene in between waits for the same render, inside KOS's wait, where it is not counted (model with KOS's
own code, 30 ms a large and 2 ms a small render: 4 pictures 110 ms with copies, 95 without). Only a second large buffer set would save it. The first waits of a stage and
every 64th print `PVR-NOTE: wait for set 0` with both scenes' size and entries.

### Two buffer sets of unequal size (hw-floor, 2026-12-23)
Console photos of 2026-12-23: Jungle Joyride's pier without planks (water in their place), Eggmanland's lava floor over Sonic and
through other floors, a black hole in it. All are the mid-frame cut: colour goes on, depth does not, so what is drawn after the
cut covers what was in front of it. Flycast shows the same (same pads, same disc).
- Jungle Joyride: the TA pool was full of the lists that wait; the rule above ends that.
- Eggmanland: one scene needs more than a buffer set held (up to 579 of 640 KiB and 97 % of the 24,000 pointer words when it was
  cut). KOS makes two equal sets, one filled while the other is rendered. But a frame is one large scene and one small one (the copy
  to the display, usually 81 entries), so the second set was nearly empty.

`ta_sets` (`pvr_ta.c`) divides the same memory again after `pvr_init`; KOS is not changed, only its addresses (`pvr_state`):

| | bank 0 (VRAM 0) | bank 1 (0x400000) |
|---|---|---|
| before | 640 KiB vertices, 12,000 + 24,000 pointer words, tile matrix, framebuffer | the same |
| now | 1,043 KiB vertices (1,012 until hw-cut; in their end the tile matrix for several passes, 28 KiB), 12,000 + 60,000 words, tile matrix | 32 KiB vertices, 12,000 + 12,000 words, tile matrix, both framebuffers |

- Set 0 takes any scene, set 1 only scenes of at most 128 entries (`TA_SET1_MAX`: they fit wherever they lie). The usual order
  large, small, large alternates as before: no wait. A large scene whose turn is set 1 (two large ones in a row: a cut frame, a
  frame without a copy) waits until set 0 is rendered (`ta_set0`), also past the 100 ms after which KOS's waits give up (each such timeout: HUD `T`,
  `PVR-GUARD: render timeout`, hang report at the 20th; the same loop now guards every place that writes or frees what the PVR reads); number and time on the PVR-PEAK line (printed with every GS-PVR line).
- Each half is 55 KiB smaller than before: 110 KiB more texture memory.
- `ta_pack` reads less: more scenes fit by the bound.
- Pointers sent come from the TA's register (`TA_NEXT_OPB`). Its unit is not documented for certain, so it is read off before each scene:
  the register then holds the start address just written, in words or in bytes (serial: `PVR-TA: pointer register`); anything else = the
  estimate alone, now with a fifth on top (sampled runs cut strips short: up to a fifth of the pointers missing).
- Flycast has neither limit, and its register does not advance: what the sets hold on a console is computed (`PVR-GUARD` checks both caps per set).
- `tests/pvr/ta_sets.sh`: the VRAM map and tile matrices with KOS's own allocation code; scenes in all orders with slow renders; the register's units.

Flycast, stage start, countdown and 480 fields of running (cumulative counters at the end; before = hw-c16):

| | mid-frame cuts | of them by pointers | pointer accounting, whole run |
|---|---|---|---|
| Jungle Joyride day 0x24 | 20 -> 0 | 0 -> 0 | 28 -> 27 ms |
| Eggmanland day 0x2A | 33 -> 0 (18 with 1,136 KiB and 36,000 words) | 17 -> 0 | 193 -> 51 ms |
| Dragon Road start (shards.pad; with 1,136 KiB and 36,000 words) | 0 | 0 | |

The planks lie under Sonic in Jungle Joyride, also 300 fields into the run, where the old build shows water only; the lava floor no longer covers him.
Frames that were not cut before have the same pixels. Waits for set 0 in
Eggmanland play (Flycast, f_egb.pad, last 9.8 s up to the last PVR-PEAK line, 30 pictures drawn): 6 large scenes, 71 ms in all, 12 ms
each, all in the first 4.6 s, none in the 5.2 s after. They come when a picture needs more than one large scene. A console's times
are not measured: Flycast's render times are not the hardware's.
`pvrtest_strm` 25 cases, `ta_pack.sh` pass (most pointer words of 60,000: 53,600 with the TA's register, 54,496 by the
estimate alone). Not run on a console.

### TA checker counted one unit too many (2026-12-23)
The bench sweep before 15a printed `vertex buffer overflow` three times on night 0x36 (641 of 640 KiB). `pvr_ta.c` opened a new unit as soon as
one was full (6 triangles), also when the strip ended there: 68 bytes too many per such strip. Counted right, a later run of the same stage peaks
at 611 KiB, below VB_ROOM (624), without a line. Another run, not the same scenes, and one streamed scene in three is checked. The `vbuf`
figures of older logs are too high for the same reason. Release builds hold no checker.

### Faults a console shows and Flycast hides (hw-order, 2026-12-22, photos of the bench disc b3ae3c91)
- Picture repeated to the right, copies at 1.25 x: a present copy (512 -> 640) rendered into the buffer it samples. The PVR
  writes each tile back before the next one, tile columns left to right, so later tiles read new pixels. It came from a
  mid-frame flush while the display target was open (fixed in a0ecf67f1) and lasted as long as frames flushed. Flycast
  samples the picture from before the scene: one step of the repeat, or none. `pvrtest_strm` case 20. One route is left
  since 0adb24c09: the same copy with no VRAM for a capture (Limits: `scn_dst` then takes the buffer the copy samples).
  Merged tree 7687e9e1b, Arid Sands from the title to 0'00"7 (emulator, one run): `no VRAM for a capture` 0 taken (all kinds), 0 lost,
  0 PVR-GUARD lines, no TA pool flush, one VRAM flush. Other stages not run on the merged tree: read the counters there too (last item).
- Black boxes around leaves and hedges: punch-through headers with blend ONE / ZERO (table above). `pvrtest_strm` case 21 (the header only).
  CONSOLE CHECK PENDING: the cause is inferred. Wanted: photos of Arid Sands at "1" and just after "GO!" with clean leaves,
  and the PVR time at the same moments (the cost of the fuller leaves and fences below is not measured).
- The boxes hid a second fault, visible in both: leaves and thin bars lost by the texture diet. The game tests at GREATER 127
  with a linear filter, so only full alpha passes. 7 stray texels (of 16,384) made a palm texture graded, and bars thinner than
  a reduced texel fell under half coverage. `pvrtex.py` box_down / cut_level (build time, sizes unchanged): area passing the
  test, original / before / now: palm crown 28.4 / 4.9 / 27.3 %, `pet_mu_saku` 24 / 8 / 23 %, `pet_nm_fence_01` 27.6 / 19.5 /
  30.1 %; mean error over all 309 cut-out textures 5.5 -> 2.6 points (the shipped rule, recomputed in the review). The rule
  assumes GREATER 127 (logged in one Arid Sands run): a texture blended or tested more loosely looks fatter (`eu_st_gate01`
  48 -> 73 % opaque).
- Not a fault: the near-black vertical bands between the house fronts of Rooftop Run (photo 23). The emulator shows them at the
  same moment, and the original model has them: side walls of the houses with baked vertex colours of (17, 19, 35) of 128.
- Dev builds report both: `PVR-GUARD: scene samples its own target`, `PVR-GUARD: punch-through blend`. PVR-GUARD checks only
  one in 7 normal scenes and one in 3 streamed scenes: a single bad scene can pass without a line. The `no VRAM for a capture`
  counters see every scene: a stage check reads `into one it samples / another target's` and `scenes lost` (both must be 0)
  as well as the guard lines. `in place (own source)` is harmless.

### The CPU does not wait for a spill (hw-pwait, 2026-12-23)
A list that outgrows the pool goes to the TA in parts (about 10 a picture in Dragon Road, 80 to 128 KB each). Until now the CPU stood still through each
transfer: 3 to 8 ms an update on a console (estimate from the 15a photos and 100 to 250 MB/s), for order alone, and nothing in Flycast, whose DMA takes no time.
Now it goes on; three things wait, each in one place:
- a pool chunk that is handed out again (`ta_grow`, a DMA ticket per chunk). A long run goes in parts of 2 chunks, 8, and the rest, and chunks are handed out in
  the order they were sent, so the wait is for the first 8 KB. Which chunk is free is decided as if the transfer were over: same cuts, same pictures;
- the next store-queue burst to the TA (`dc_dma_sq`): the next part, a list's end. A part's rest under 4 KB therefore goes by DMA too (4 a part at most);
- the read of the TA's pointer position (`ta_opb_sent`): it lags while data is on its way, and the bound would be too low.

The ends of the three lists are still waited for (the end-of-list goes by store queue). What may run beside the transfer, and why: docs/DMA.md, "What the CPU may
do while channel 2 runs". Threads that used to run in those waits (background eviction, sound) now get that time elsewhere.
Checks: `sh tests/pvr/ta_dma.sh`, a DMA of 10 to 530 MB/s that reads RAM behind the cache: 200 MB/s, 2.49 ms of transfers a scene, 0.77 waited (four spills a scene);
seven broken copies fail. Stats builds: `PVR-GUARD: pool chunk written while the DMA reads it`, `TA written / registers written beside its DMA`, and in the TEXCHK
line the waits as if a DMA took 5 ns a byte. Dragon Road, stats disc, Deck, 138 pictures with 5.3 spills each: 0.25 ms an update waited of about 3 ms of transfers
(200 MB/s; the emulated update takes far longer than 33 ms, so a fast console waits more), no guard line, PASS. On a console: column TA of the bench table, and
field X `e` / `j` for lost data (docs/DMA.md). Not run there.

### The picture is drawn while the game computes the next one (hw-wait, 2026-12-24)
The game's present (`PS2Skeleton_vfunc10`, 0x500D50): copy of the back buffer to the display and a clear of the back buffer from a packet of its own (`func_00500C10`), DISPFB write (our
flip), kick of the main packet. So the first VIF1 chain after a flip is the whole next picture, HUD included; then comes logic, 25 to 40 % of the
update, without a GS word. The streamed scene was closed only by the copy's texture, at 93 to 98 % of the update. Two waits came of it:
- the PVR stood still during the logic, and the next picture's first spill (13 to 17 % into the update) waited for its render: large scenes need buffer set 0;
- the pool was still full of the closed scene's entries, so the copy (some 100 entries) spilled too and became a streamed scene: a capture, a second copy, and a
  wait for the whole render just started (set 0 again), 22 to 29 ms in the updates it hit.

Now `dc_gs_pvr_chain_end` (called by dc_ps2hw.c after a VIF1 chain) closes the picture's scene after the first chain of a window (streamed, or in the pool with
more than TA_SET1_MAX entries), and `sent_free` gives its chunks back (`ta_grow` waits for a chunk's DMA, as after a spill). No VRAM, no third buffer. What a draw into a closed picture that has not been read yet does (only a flush by hand,
`PS2Skeleton_vfunc11`, could make one): it goes on from the capture like any cut, colour kept, depth not, for that one picture; serial `PVR-NOTE: draw into
the picture its chain had ended`; the next 600 pictures end at the copy as before (twice as many after each further time). Test: `pvrtest_strm` case 37.

### Wrong or stale texels on a console only: audit (hw-tex2, 2026-12-23)
Seen on disc 15a (1b8ca4d2f): textures striped, repeated or missing for about a second, then right. 15a has none of the hw-texfix
changes. Sources: Dev.Box System Architecture (section / table), KOS. "About a second": a damaged upload stays until the texture is loaded again.

| way | rule | state of the code | about a second? |
|---|---|---|---|
| store-queue burst or VRAM write during a PVR DMA, or into a full FIFO | 2.6 "burst write ... could result in the loss of some data"; Table 2-1 | broken on 15a, fixed by hw-texfix (`dc_dma_sq`, `dc_dma_fifo`, dc_vramrd.h) | yes: best candidate |
| bug 28: "texture data flickers (VQ is obvious) ... may even be damaged", no fix | table 9-4, Holly 2.2, 2.3, in part 2.4 | cannot tell: field R of the overlay names the chip | yes |
| palette unit rewritten while an earlier frame is drawn with it | the PVR reads palette RAM as it draws; Flycast takes it at STARTRENDER | was broken (`pal_steal`; 0 in the logs looked at), now waits | no: one frame |
| VRAM block freed while drawn: queue of 384 full | same for texels | was broken while a scene streams (`zq_force`; 0 so far), now waits | one frame |
| movie textures freed under the last picture | same | was broken (`dcmv_destroy`): now freed by the frame clock (`gs_pvr_vfree`), also for a quad still in the pool or in a streaming scene | one frame |
| DMA source page leaves and comes back between write-back and translation: dirty lines | SH-4: DMA does not see the cache | a window of microseconds, closed: pages pinned first (`submit`) | yes, rare |
| texture lost for want of VRAM / palette units | - | counted: field N of the overlay | until loaded: holes |
| block reuse against the render end, passes and copies | - | holds: 3 flips, `vram_drain` waits | |
| upload complete before STARTRENDER | - | holds by order alone: an upload enters the DMA queue (or the FIFO) before the lists that use it, and one queue serves both. KOS may start the render from the interrupt of the last list's end, so the wait in `ta_close` proves nothing. **This order must stay**: no list data may overtake a queued upload | |
| write-back before DMA | - | holds (`dc_dma_wback`; whole-cache purge from 64 KiB) | |
| LMMODE (64-bit path), TEXT_CONTROL stride 640, SPAN_SORT_CFG | registers | hold: written at init only, no 32-bit DMA user | |
| VQ codebook, twiddled and 32-byte addresses | - | hold | |
| ANON store, raw pages, L2 copies in VRAM against texture blocks | - | hold: one allocator, copies by the CPU under `l2_busy` or with IRQs off | |
| GD-ROM DMA into cached pages | - | holds: purged before the read | |
| bugs 2, 3, 6, 19, 21, 23 of table 9-4 | fixed by 2.4 at the latest | on 2.2 and 2.3 still there: 21 (misshapen or missing tiles) and 23 (two pixels at an edge); on 2.2 also 19 (the drawing can stop). Not handled; field R tells | no |

Test: `sh tests/pvr/inflight.sh` runs the four pieces of code against a model of the chip; each older version fails it. Not run on a console.

## Open issues
- RTT output is RGB565: the alpha of 32-bit render targets is lost. ARGB4444 output would need an FB_W_CTRL switch per
  scene.
- After a scene split, depth is not restored: the background copy carries no depth. The same holds for a mid-frame
  batch flush (TA pool, vertex buffer, scene table or VRAM): later depth-tested geometry no longer sees the earlier
  part's depth. Counted on the report line (`flush scn / pool`, `flush vram`; `between scenes`: the pool was
  full of finished scenes, nothing is cut). Exception: depth-only strips of the TR list
  (alpha 0 or ZTST ALWAYS, with Z write: fade quads at the nearest Z, window masks) go along into the next scene
  (`ta_zkeep`, 96 entries, not when the pool is short). A full clear in one sprite that writes Z, the first draw after
  the flush, drops them and is a clear in the OP list; so does the first column of a clear in columns once the picture
  has been sampled (hw-cutclear, 2026-12-28): the game clears FBP 0 in columns for the next frame, after the copy to the
  display but before the DISPFB write, so still in the old one. Until then a frame that had been cut turned that clear into a scene:
  background copy, full-screen TR layer and a second 600 KiB capture, for which the pager's and the code cache's VRAM was emptied
  (late 0x18: updates of 757 and 1,133 ms). A clear in columns of a picture nobody has read is a partial reset to
  `emit_sprite`: it goes behind the masks in the TR list, and opaque geometry drawn after it in the same frame would be
  covered. Replaying the earlier geometry needs
  the vertex-buffer space whose lack caused the split. Several passes ("Several passes in one scene") avoid the
  split where the pool or the list order is the cause; every pass still has to fit the vertex buffer.
- TV flicker filter (hw-spike, 2026-12-24): on an interlaced cable KOS sets the vertical scaler to 0x401 (`pvr_init`), a 3-line filter on
  everything the PVR writes, a render to a texture included, so a capture lost sharpness once more with every background copy. All
  renders now run with 0x400 (`pvr_ta.c ta_init`). Until 2026-12-25 only those to a texture did, but Sega's bug list (CLX, no. 13, all revisions) says that a
  render that scales down right after one that does not may never report its end, without a reset of the core between them: every picture was such a pair on a TV cable. No such hang
  was seen here (the console tested is on VGA, 0x400 anyway). Price: no flicker filter on a TV. `pvrtest_strm` case 35 (1-pixel lines and checker, cut
  and continued in place 8 times) is for the console; Flycast does not show the filter.
  A hook at the start of each render (`pvr_ta.c __wrap_pvr_begin_queued_render`) takes the dither (FB_W_CTRL bit 3) off for a texture and leaves it on for the screen: every copy of a capture added a step of
  it (in Flycast black became (72, 36, 72) after 8 copies and the display). Undithered, a copy gives back the same RGB565 pixels.
- A scene that goes on from a capture is rendered into that same capture (`captures in place (own source)` on the report line; each pixel reads only itself, and without dither the copy is exact; not looked at on a console yet),
  unless an open scene still reads it or the scene samples it elsewhere. No VRAM for another one (`no VRAM: into one it samples / another target's / scenes lost`): into one it samples, else into one
  nothing open reads; its former owner's picture is gone. Limit: a scene that samples that same buffer scaled (512 -> 640
  columns) or at another place reads tiles it has just written on a console: the picture repeats, as in photos 16 and 22 (Flycast does not show
  it); one cut while it samples it goes on from its own picture. Such a draw is NOT exempt from `PVR-GUARD: scene samples its own target`, although
  `scn_dst` takes the buffer knowingly: the guard reports what a console shows wrong. Exempt is only a draw that fetches every texel at its own
  pixel (background copy, 1:1 copy in place), right on both; `pvrtest_strm` cases 16 (counted) and 23 (silent). A safe scaled copy needs a
  second buffer, which is what is missing: the KOS framebuffers are in the 32-bit VRAM area and cannot be sampled. A scene is lost only when there are
  fewer buffers than pictures still to be read; the displayed target's is then the last to go.
  A flush seals scenes in the order they were begun (one that samples a picture before the one that goes on from it, which may
  render over it); only when the displayed target's scene finds no buffer is it sealed after the others (pvrtest_strm 17, 22).
- List streaming streams one list at a time (the TA takes each list once per pass). OP goes first, then TR with the opaque draws
  still to come; PT entries wait in the TA pool until the pass ends ("Several passes in one scene").
- KOS `pvr_init` allocates two equal vertex buffers, OPB sets and tile matrices (`pvr_buffers.c`, also with
  `vbuf_doublebuf_disabled`); `ta_init` divides that memory anew ("Two buffer sets of unequal size").
- CT16 alpha levels (`FL_AMIN`) assume the backend draws CT16 alpha as converted (bit 15 -> 255 / 0), as the converter
  does (TEXA TA0 0, TA1 >= 0x80). A game TEXA with TA1 < 0x80 would make the OP decision wrong for those textures.
- The VU1-output path (stress phases 8-10) still lands in PT: 2.7 MB of PT per frame in phase 9, while the host
  analysis puts 87% of stg174 in OP. The vertex alpha or TEST that path passes keeps the states PT (VU1 agent).
- Remaining caveat: a present does not keep the displayed buffer's content into the next frame.
- Two scenes per frame (hw-upload 2026-12-22): the game draws into FBP 0 and then copies it to the displayed FBP 0x70,
  so each frame renders to the 480 KiB capture and then draws it as a textured full-screen quad. This is PVR time (the
  CPU goes on), not an upload. It stays: the capture is written through the 64-bit VRAM area and the scanout reads the
  32-bit area, so swapping the scanout address cannot show it; drawing FBP 0 straight to the display buffer leaves
  nothing to sample when a later frame copies the old picture again (counted: 252 frames in a Dragon Road run,
  413 in the tutorial run, none in the stage-play windows), which is not known before the frame is drawn.
  `bgcopy` before 00d46cef also counted scenes of skipped frames, which are never sent.
- A third re-render of the same target in one frame can overwrite a buffer that is still waiting to be sampled.
- Sampling the previously displayed buffer (previous frame) is unsupported. So are PSM reinterpretation of targets
  (for example a T8 view of CT32), Z-buffer sampling, and offscreen targets larger than 640x480.
- Blend approximations, alpha-test modes, fog table and REGION clamp: see the ledger.
- UV-mode prims with varying Z get perspective-correct interpolation.
- Per-strip overhead (about 4 us in the emulator) dominates scenes made of short strips (not addressed in the
  build-time texture task). Next candidates:
  - build the fast-path tag key without 64-bit tag arithmetic;
  - an async double-buffered arena, so DMA overlaps the next frame's build.
- Button prompt textures (class `btn`, never VQ): the 34 T8 ones are PAL8 (128 colours, 1 B/texel = the PS2 size;
  baked 16-bit doubled `ui_key_00` 33,824 -> 65,696 B and kept 4236 / 4328 / 4712 larger than PS2); the 2 CT32 ones
  are ARGB4444 (which would be up to 22 of 255 off for the T8 ones). Each PAL8 needs half of one of the four 256-entry palette banks while drawn, two
  prompts beside each other two halves; PAL4 units fill the rest, see Palette RAM. In game: `pal full` at most 1 for each
  new prompt (a texture without its palette is not drawn).
- Live native-leaf VRAM (the GS copy of a texture still in GS memory) is not evictable: it is the only copy once the
  source buffer is reused, and the game never says it is done with it. It is freed when the game overwrites the GS
  blocks, so it is bounded by what the game keeps in GS memory (4 MiB minus frame buffers), x2 for T8 textures
  stored as 16-bit. Parked copies (released, kept 2 flips for reuse) go first under pressure. If VRAM still runs out
  the preload fails (counted `fail`) and the texture is missing until re-uploaded. In game: watch `vram` / `park` /
  `reuse` / `drop` on the report line, and `dropped: table full / age / vram` on the `GS-PVR UPL` line: many `age`
  loads would argue for a longer park window (memory vs DMA trade, no behaviour change).
- T8 textures that stay 16-bit (below their class gate, in scopes that the RAM plan did not need to shrink, or below
  the plan's floor) cost 2 B/texel in RAM and VRAM (PS2: 1 B/texel). PAL8 keeps 1 B/texel and is used for the 34
  `btn` T8 prompts; for the rest it needs one of the four 256-entry palette banks per distinct CLUT in every frame,
  which the build cannot guarantee (several entries are live at once), and a failed bank would need a runtime colour
  bake. Revisit with the in-game `pal full` counter.
- The DMA preload of native-leaf textures waits for completion (source may be reused). Real-hardware DMA vs store
  queue throughput decides whether DMA is worth it there.
- PS2 mipmaps (11 df 0x61 files) are covered but not used: the backend samples level 0. PVR mipmaps need square
  textures.
- All timings are emulator numbers. Physical-DC verification is still pending.

## Direct mesh draw: game draw call to TA strips (hw-top, 2026-12-23)

*Note 2026-12-24: console estimates written as "x 1.14" below are low; the calibration factor is now x 1.22 (traces of `NOSTATS=1` builds, docs/HW_33MS_PLAN.md).*

What a mesh takes today: the game writes 5-6 packets (material GIF packet, matrices, light, program call, init, mesh ref), the VIF1 chain is walked, codes are parsed
into VU memory, the program's init runs into VF registers, GS registers become a PVR header, `dc_strip_run` turns VF registers back into rows. The strips themselves are
already prepared at build time in the layout the loops read ("Native strips", docs/VU1.md): no new vertex data is needed.

**Cost today** (tree 36676af9e, cache model x 1.14, +-10 %; ms per update DR / EGB / CHN / tutorial; `runs/hw-top/detour_calls.txt`)

| part | today | target (estimate) | step |
|---|---|---|---|
| program upload `mpg`, `dc_vu1_run`, init kernels, its XGKICK | 2.9 / 2.9 / 2.9 / 1.8 | 0.4 | 1 |
| strip set-up: `rows`, `planes`, `consts`, `dc_nnmesh_run`, half of `dc_strip_run` | 5.2 / 5.1 / 5.5 / 2.3 | 3 | 1 |
| DMA walk, VIF parse, constants | 3.4 / 3.7 / 3.5 / 2.4 | 1 | 2 |
| GIF parse of the material | 1.6 / 1.6 / 2.1 / 1.4 | 0.6 | 2 |
| packet builders in the game's draw code | 2.4 / 2.4 / 2.3 / 1.5 | 1.4 | 2 |
| GS state to header (`build_state`, `view_get`, `clut_upl`, `fk_build`) | 3.7 / 3.7 / 3.5 / 2.0 | 1.2 | 3 |
| a TA batch opened per mesh | 2.1 / 2.4 / 2.1 / 1.2 | 1.2 | 3 |

All: 21 / 22 / 22 / 13 -> about 9 (tutorial 6) by repairing today's functions, 5-6 plus the packets that are no meshes as one new path (below). Step 1 -3 to -4, step 2 -3 to -5, step 3 -2 to -4: all estimates.

**Built (2026-12-24).** Step 1 (661e4eb4c to 3b598efae): init noted, strips take the constants themselves. Dragon Road game thread, 298 of 298 pairs of updates bit-equal: median -5.21 +- 0.17 ms,
mean -3.80 +- 0.74; `tests/vu1/note_eq.sh` compares every state the note stands for.

**What the dump showed** (Dragon Road, 4 kicks, 41 meshes each; `gs_pvr_upl_run` calls included): 66 % of the meshes follow the one before by exactly UNPACK of the material colours (0x1F0, 4 qw, in the tag),
A+D packet of 6 registers, init, mesh ref, another 7 % by that and one constant packet; ~90 % keep matrix and light. Runs of such meshes, seen from a mesh: 11 long. By record kind: 39 of 41 rigid with
vertex colours. So the short path is this one sequence, and what is left to win is code size (18,560 bytes of code a mesh, 26,900 cycles, against 8 KiB of cache).

**Step 2 in small pieces: tried, no gain** (Dragon Road, `ab.py --state`, only bit-equal pairs, game thread, median +- 95 %, ms an update)

| piece | result | now |
|---|---|---|
| init as a code in the ref's DMA tag, one packet less (188d418cf) | +0.20 +- 0.03 (mean -0.03) | reverted |
| finished draw states kept by register values (d22914cdf) | -0.29 +- 0.04 on top of the first; alone +0.11 +- 0.04 (286 pairs, 255 bit-equal) | not merged (branch hw-top) |
| chain walk by the tag's second code (2ea1c3a06) and one call for state, room, cull, window (07d785c18), together | +0.05 +- 0.04 | reverted |
| states kept over a new upload of the same texture (8facf98ee) | +0.03 +- 0.03; hits stay at 28 %, half of the misses are new texture views | reverted |
| own generation for the material's colours (6c897802c, of step 1) | tutorial +0.15 +- 0.03, Dragon Road undecided | out (8b8fb2f07) |

All together against f1745fb99: -0.08 +- 0.04. They save instructions, but the I-cache stall does not fall (+0.05 to +0.16): the block stays far over 256 lines, so a line saved here is a line missed there.
Two passes over a run of meshes (states first, strips after) are rejected by count: the strip side alone runs 360-430 lines, so it still would not fit. Chain side 5.7 ms, strip side 14.2 ms of the update
(2.0 and 3.8 of it I-stall): the gain is 2 ms at the very best. 

**Phases over a group of meshes: rejected by replay** (traces of f1745fb99, 3 updates each, 18.7 cycles an I-miss). An ordinary mesh runs ~330 lines (chain 62, GS state 77, set-up 109, loop and vertices 86) and
misses nearly all of them again: 7.4 ms I-stall an update in Dragon Road, 6.2 in Egg Base. Best single cut, after `gs_pvr_vu_state` in strip_run, 16 meshes a group: -0.78 / -0.36 ms, with the function order
searched anew -1.3 to -1.6 (Dragon Road), before the queue's own code. 2D, effect and skinned draws break the groups, and the records cost 0.3-0.6 ms of D-cache.

**Fewer code lines a mesh** (tools/prof/meshlines.py, docs/SH4_PERF.md). Upper limits by replay, Dragon Road, order searched anew on both sides: the trace with the hot code of these functions packed without a gap

| functions | packed, same code | packed and 20 % less code |
|---|---|---|
| GS state only (build_state, view_get, fk_build, helpers): 86 lines a mesh before, 59 / 47 after | today's order: -0.42 ms | -0.71 (Egg Base, today's order: -0.52) |
| all four parts of the path | -1.47 | -2.83 (Egg Base, today's order: -1.9) |

So the GS state part alone stays below 1 ms even if perfect; the parts pay only together.

**State of hw-tight (2026-12-25, in hw-c20; not run in the game yet)**
1. 30 native files at -Os (Makefile), gs_pvr.c with its loops at -O2: pvrtest_adc gives the same lists as at -O2 in all 24 frames. Estimate -1.2 to -1.4 ms.
2. Rare blocks behind the hot ones for every native function the traces run: `tools/prof/newblocks.sh` after the last merge (docs/BUILD_PERF.md "Rare blocks"), then the function order. Estimate -1.1 / -0.3 ms over hw-pgo2; overlaps with 1.
3. Next: one trace run of that build (Dragon Road, Egg Base): the replay below again, one `ab.py` pair.
4. Two passes, not built: chain and GS state of 8 to 16 meshes first, their strip loops after. Replay of the fr traces (code before dc_strip_plain): I-misses -0.9 ms with 8 meshes, -1.0 / -1.1 with 16 in that layout, -1.8 / -2.0 in an ideal one. The often-run blocks of the present code by size: chain 76 lines, GS state up to 230 (about 120 when its table hits), set-up, loop and near plane 206: more than the cache's 256 together, each pass under it.
   What it takes: per mesh the 32 bytes of header, `dc_strip_s`' rows and the fk constants kept; header, list room, `lserial` and the depth range (zc) in the second pass; room for the worst case asked for in the first one, because a mesh cannot fall back to `dc_strip_run` once the GS state is a later mesh's. The queue is drawn at once before: a state without depth order (`ord` in build_state reads tr_seen / pt_seen), any other draw (the vertex registers), a new target, scene or streamed list, a mesh that is not dc_strip_plain's, the end of the chain. First a trace of hw-c20 in the replay.
5. Closed: hand-made cold splits, the plugin does them block by block; packing small functions without the 32-byte steps, about ten lines of ~450.

**What is left of "VU1 native kernels, glue, clip"** (hw-glue, disc c18r = 4d71268cc, 150 updates each, x 1.14; c18r counts and checks: 0.43 / 0.48 ms of the program lookup are its test hash and are taken off, its other counters not)

| ms an update | Egg Base | CHNn | per update |
|---|---|---|---|
| batches through the kernels, near plane and clip code | 0.1 | 1.0 | Egg Base next to none; CHNn 4 skinned batches (55 vertices, near plane or past the range), 10 single quads of d8dd38e2 that are no dc_particle.c packets (hw-tight: through dc_quad_draw, `sd_quad`, estimate -0.4 ms there), 1 rigid batch: ~100 of ~17,000 vertices |
| particle quads (quad_packet, dc_quad_draw) | 0.5 | 0.05 | 39 / 4 quads; through the kernels they cost Egg Base about 2.4 ms (trace rail100) |
| glue, once a mesh or constant | 3.6 | 3.4 | ~130 meshes, 410-420 constant uploads (put_const 0.6), 98 code lines a mesh; a third (run_room, run_open, bf_flush, fb_end, close) is the room in the list |

No rigid mesh goes past the strips in Egg Base.  Two thirds of the glue are misses (98 of the ~330 lines a mesh runs).  A rewrite to 60 lines with the constants compared once: guess 0.7 - 0.9 ms, before the effect above (a line
saved here is missed there); all kernel batches of CHNn on strips: at most 0.6.  Under 1.5 ms for each scene: not built.

**Draw functions.** Leaves 0x52CF60, 0x523060 (rigid), 0x522F20 (skinned), 0x52CD10 (silhouette). Rigid leaves: 160 / 139 / 134 / 58 calls an update of the
169 / 149 / 143 / 67 mesh packets drawn (95 / 93 / 94 / 87 %); skinned and silhouette 9 in every scene. Vertices by leaf, see the dump above. The extra layers 0x52F940, the point / sprite / HUD packets and the declined strips keep the packets.

**Not at the call itself.** The list is built one update and kicked later, shared with packets that stay, and GS state and render target change along it. So the call
leaves one record in the list where the mesh ref is now, and the record is drawn when the chain gets there. Order against all other packets is the game's, by construction.

**Steps** (each a default, the old way deleted where nothing needs it; judged by `ab.py --state` before the next)
1. Chain side only, rigid course models first. (a) A program packet is known by its address (program data of the game's image, never written): no word is read again; the
   16 KiB word cache goes. (b) Program and init are noted, not run; the init's one GS effect (PRMODE) is put through at once. (c) The strips take rows, planes and
   constants from the constants themselves in one pass. A consumer of the program state (batch handler, translated program, VU memory read) runs what was noted first.
2. Record instead of packets: mesh, matrix, material registers and program in one 64-byte aligned piece, written by the native material and packet builders. Whatever else
   goes into the list first writes the state it relies on, as today's packets.
3. Header words per material and texture view, prepared: from the `.sno` at build time what the material decides (list, blend, depth, clamp, filter), the texture address at
   the upload. In gs_pvr.c, so after hw-ta.
Then lit and skinned meshes by the same record.

**Where 120 us a mesh go** (Dragon Road, all of the block over 169 mesh packets, packets of other draws included; `runs/hw-top/miss.txt`; a missed line costs ~21-25 cycles for code, ~27-32 for data
in the model)

| cycles a mesh | hits (issue + latency) | code lines missed | data lines missed | all |
|---|---|---|---|---|
| program, init | 2,200 | 43 | 49 | 4,600 |
| strip set-up, batch loop | 4,000 | 138 | 69 | 8,600 |
| DMA walk, VIF | 2,100 | 38 | 43 | 4,000 |
| GIF | 900 | 17 | 24 | 1,900 |
| GS state to header | 1,300 | 84 | 43 | 4,300 |
| TA batch | 800 | 40 | 29 | 2,600 |
| packet builders | 1,200 | 39 | 31 | 2,700 |
| sum | 12,600 | 399 | 287 | 28,700 |

Half of it is misses. The block's code run at least every third mesh is 660 lines (21 KB) against 256 lines of instruction cache: every mesh loads all of it again.

**What has to stay per mesh** (estimate, about 5 batches a mesh)

| part | hits | code / data lines | why |
|---|---|---|---|
| game side: material choice, one record of 2-3 lines | 350 | 40 / 8 | the game decides material, matrix and state here |
| read the record, compare ids | 60 | 5 / 3 | |
| matrix to rows, only when the matrix id changes (124 matrices for 160 rigid meshes) | 160 | 10 / 2 | screen scale times the game's matrix |
| the six sphere planes in the mesh's grid | 300 | 20 / 2 | the grid (origin, step) is the mesh's own |
| header: 32 prepared bytes, the texture's present address | 60 | 5 / 3 | textures move in VRAM |
| room in the list, write pointer, depth range | 80 | 10 / 2 | list chunks end anywhere |
| head and end of the run | 300 | 35 / 5 | |
| batch loop: 7 sphere tests, call of the vertex loop | 900 | 40 / in the strips' own | culling per batch |
| sum | 2,200 | 165 / 25 | about 6,500 cycles, 33 us: 5.5 ms for 169 meshes |

The 9 ms above (11-13 with what is declined) counted steps 1-3 as repairs of today's functions. As one new path it is 5-6 ms for the meshes, plus the packets that are not meshes: their part of the
28,700 is unknown until the dump, guess 2 ms. **5 ms or less for everything needs the code to stay in the cache from mesh to mesh**: draw function, batch loop and vertex loop in one block of
under ~180 lines (5.8 KB), with records next to each other in the list. Then the code misses go and a mesh is about 3,000 cycles, 15 us: 2.5 ms for the meshes. That is worth more than joining meshes.

**The four proposals**
- Matrix and light once per object: yes, by id. It saves little by itself (matrices 124 of 160 differ, light constants 57 of 160 inits were new).
- State by record id, not by value: yes. The writer numbers matrix, light block and material when it writes them; the reader compares numbers. Removes the 160 comparisons of 40 words and the constants' own.
- Joining neighbours of equal state: small. 143 headers are built for 169 mesh packets, so at most 15 % of the meshes follow one of equal GS state, fewer with an equal matrix too. Not built unless the dump
  shows more. One header per run of equal state comes by itself with ids.
- No TA batch per mesh: yes. What a batch holds (screen scale, texture scale, list pointer) belongs to the target, the header and the list; the depth range is a running minimum and maximum.

**What forbids what, by name**
- Drawing at the call: `gs_pvr_upl_run` (texture upload calls stand in the list between material and mesh), target changes (FRAME / ZBUF packets), and the kick of the list one step later.
- Changing the order of meshes (not planned): the extra layers of 0x52F940 at equal depth; draws without depth test or depth write after translucent ones (`tr_before`); translucent draws among each other.
  Opaque and punch-through draws with depth test and write could move, but for equal depth.
- One batch across meshes: only a header change. Today also `gs_pvr_vu_cull` (147 changes an update): culling becomes part of the prepared header.
- Skipping VU memory: only declined strips, `skin_two` and translated programs; they get the constants written first.

**Layout, so that nothing is written twice.** One structure (mesh, matrix, light block, material, program family, each with its id) and one draw function are written in step 1. Step 1 fills the structure from the
packets while the chain is walked; step 2 replaces only that filler by the record the game side writes; step 3 replaces only the header source. Rows, planes, batch loop and ids stay.

**Memory.** Step 1: -16 KiB .bss, + ~1 KiB. Step 2: list data shrinks (six 64-byte aligned packets to one). Step 3: 32 bytes a material; count per stage OPEN. Disc: step 3 only, far under 1 MiB
at 32 bytes a material.

**Who else reads packets or VU memory:** the batch handlers and translated programs (declined strips, layers, effects), the game's VU1 memory window (dc_vu1.c), the silhouette
skip (PRMODE and tag at 504), `skin_two` (504, 505, 1012-1015), `gs_pvr_upl_run` (texture upload calls between material and mesh), `dc_meshcull.c` (skips the call, no packet).

**Risks.** An init that never runs is only correct if the next draw brings its own (every leaf above does: 0x5371F0 before the ref). Counted, not assumed: a program state asked for after its
constants were replaced prints in the report. Not bit-exact at vertex level in (c); game state is untouched (nothing here is read by the game).

### Two passes: state of up to 16 meshes, then their strips (branch hw-twopass, TA lists compared, NOT MEASURED, not run in the game)

Why: the chain walk with the GS state build and the strip loop do not fit the 8 KB code cache together, so both are fetched again for every mesh. A replay of the calls gave 0.9-1.1 ms
an update at Dragon Road and Eggmanland, up to 2.0 with an ideal order of the code (ad175709a0a27d540). Expected, not measured with this code.

**How.** `dc_strip_plain` (families CLIP and NC, one layer, vertex colours) builds the state (`gs_pvr_vu_run`) and makes the rows as before; then `keep` looks at every batch's sphere and
writes a record (`dc_tp_t`, 88 bytes: header, texture scale, tables, list, mesh) and points at the constants (`dc_rows_t`, 160 bytes, shared by neighbours of equal constants). The mesh then counts as done.
`rows` writes them once, into five cache lines of their own (MOVCA.L, no read), and everything reads them there: `S.r`. While the last block belongs to a kept mesh, `rows` takes the next of seventeen; nothing is copied into a record or back.
`S.M` is kept while the rows and the target's scale and offset stay (`S.mr`, `fk.geo`): a mesh with the rows of the one before does not compute it again.
`gs_pvr_tp_flush` runs the records in order: `tp_set` puts a record's state into `cur` and `fk`, `dc_strip_go` points `S.r` at its rows, `plain_go` draws as before; then the live state again.

**Only meshes that cannot fail are kept**, because later nothing can be asked again (registers and constants are the next meshes'). Every batch: nearer than the far limit; behind the near plane
or across it only in CLIP; alpha not below what the state takes. A depth outside the range known (`zc`) is taken too (hw-mesh21): its sample is merged and the fit solved when the strips are made,
before anything outside the queue reads `zc`. `vu_zmerge` refuses a sample only if the fit would fall; `gs_pvr_tp_new` rules that out beforehand: every such mesh's own Z line (`zends`) at the known far end lies
below its and every other kept one's at the known near end, and below / above `zc`'s two samples, by 1,024. No fit yet, or a state without samples (`fk.mode` not 2): not kept.
Compared with hw-c20 2b8591240 (694 lists sent, 3,624 meshes, 737 kept, 692 without this): one list differs, in the depth of one orthographic mesh right behind a widening one in the same state. There it
joined the open batch and took the fit from before that batch's sample (frame 38: solved at mesh 9, now at mesh 7); now it takes the new one, as every later draw does. Plus the two `vq` lines below. Not kept: orthographic, a state that reads the screen,
the first translucent or punch-through mesh of a scene (`ord_bits` asks for them), no scene open. Such a mesh runs the queue and is drawn as before.

**Room**: vertices + 8 a mesh, a chunk a list, 12 entries for each triangle that may be cut; left over: 2 chunks, 6 with a mesh in the queue that is cut (what rounding's triangles take beyond their count).
The next run asks for its own room behind the kept ones. No room behind the ones waiting (`DC_TP_FULL`): the queue is run and the mesh begins the next one (hw-tproom); no room even then: drawn as before.

**What runs the queue** (`DC_TP_SYNC`): every entry of the backend with `VU_SCLOSE` but three that only change registers (A+D writes, PRMODE, a known upload packet); PRIM, vertex and transfer registers;
another target, offset or scissor (`geo_build`); another alpha table (`fk_alut`); the end of a segment (`seg_close`: all cuts, VRAM drains, seals); the end of the chain; `dc_strip_run`, `dc_skin_run`,
`dc_quad_draw`; before any VU1 program or kernel starts (`dc_vu1_run`, `sd_run_fp`: they use the same record buffer and batch constants).

**The whole mesh first (hw-mesh22, NOT MEASURED).** The packet has one sphere around all batches (docs/VU1.md, `dc_nm1_all_t`). `keep`: that sphere between near plane and far limit, inside the
known depth range and away from the clipper's window = every batch is, so the loop over the batches is skipped; wholly behind the near plane = nothing is kept or drawn. Any other mesh: the loop, as before.
Since hw-whole this is a function, `whole`, that `strip_run` asks too. Its answers: W_OUT (nothing to draw), W_DEEP (only the edges can say anything: `edge_planes`), W_IN.
`plain_go`: the sphere inside the drawn area, between the depth limits, no small batch possible = every batch would get `tests() == 1`: no `planes`, no `range`, no test per batch. It works in the
model's units with lengths made once for the rows and the drawn area (`WM`, invalid with `S.grid = NULL`). A drawn area not inside the clipper's window never counts as whole.
Since hw-plain such a mesh with every batch drawn (`faces` turns none away) and room in one chunk is one call of the vertex loop, in `plain_go` itself; any other one goes to `plain_rest` (chunks, batches left out, `scan`,
`plain_rare`), whose code the first kind does not touch. Compared with run_eq and far_eq: no difference. NOT MEASURED in the game.
Compared (`run_eq.sh`, hw-c21 9556c5865 with v11 packets against this with v14 ones, 48 frames, 3,624 meshes): all 694 lists sent are the same word for word, so are each mesh's entries, depth fit and scene;
727 meshes kept (737 before: 10 wholly behind the near plane). Two `vq` lines differ (frames 20 and 21, mesh 24), so the script says FAIL: a mesh behind the near plane no longer ends the strip of the drawn
one before it, as without the queue (see "One difference stays" below).

**In a stats build** the report has two lines "two passes": how long the queues were, why a mesh was not kept, who ran the queue (return address, times, meshes; `sh-elf-addr2line`). `VU1-GUARD kept mesh`
must never print: the rest of such a mesh is missing (the chain's gate counts every GUARD line as red).

**RAM** (PROF=0 NOSTATS=1): .bss 1,676 bytes, code 3,300 bytes: 5.1 KB of the ~28 KB left.

**Compared** (`tests/pvr/run_eq.sh`, Flycast, sources of hw-c20 4a1f3f470 against these; corpora dr_bf, dr_nc, dr, corpus_close_bf through `vmc_nm1.py`; 48 frames, 3,624 meshes): every TA list sent is the
same word for word, 528 lists with the pool of 4,096 entries, 718 with 2,560; so are each mesh's entries, `ta_less`, far ranges, chunks, depth fit and scene. 692 / 349 meshes were kept, queues of 1 to 6;
with `DC_TP_MAX` 2 the queue ran full 125 times, same lists. Control: without the sync in `geo_build` 53 lines differ, 11 of them lists sent.
One difference stays, so the script says FAIL (2 lines, frames 4 and 5, mesh 39): a mesh that draws nothing right behind a drawn one, no register write between. The old path leaves the first mesh's strip open in the
parser, the queue ends it at the second's PRIM (as the old path does too when a register write lies between). Only a GIF strip without a PRIM of its own directly behind would show it.
A full queue comes only from the frames 48 to 51 (`row`: static meshes in a row): with `DC_TP_MAX` 16 and 8 every frame and line the same (hw-c26 53da2da60), 41 queues longer than 8, full ones 65 -> 12. Control: rows (`rk`) for 9 meshes only,
two of these frames differ. Look at the entries a frame before believing a PASS: with the corpora lit_close_ml, lit_em_ml and lit_nc_ml whole frames draw nothing in both builds (mesh data read as GIF
registers, with hw-c25 too; cause not found).

**Lit meshes of one layer too (hw-keepall, NOT MEASURED)**, environment maps among them: `dc_strip_lit`, their lights in a record beside the rows, `lit_go` draws. Against hw-c27 cee422d38 (`run_eq.sh`, `-DRUN_VFOG -DRUN_REC -DRUN_SEEN`, the game's pool, dr
and three lit corpora, 52 frames): 4,872 meshes kept instead of 2,492; 49 frames equal, 3 differ. Frame 4: two triangles more, the harness's strip without a PRIM behind a mesh that does not show (it goes on
with the kept mesh before it; no packet of the game does that). Frames 6 and 7: 194 vertices of one mesh with constant w 4.3e-7 nearer. Control: without the lights brought back 4 frames differ.
The harness needs one z row for all meshes of a frame (2b4a69849, `RUN_MIX` = the old way): the corpora were recorded with near planes of 5 to 84, and which batch may move the depth fit then depends on how they are grouped.
`SLr` names the rows whose lights SL holds: a test that fills SL by hand sets it (far_eq.c).
In the game (0x18, c25) most queues end at a plain mesh that has no room, which hw-tproom (c26) changes.

**Open**: the game, ms. `src/gametext/text_order.txt` is from an older trace: the gain needs a new order with the first pass's functions (`dc_nnmesh_run`,
`dc_strip_plain`, `keep`, `gs_pvr_vu_run`, `build_state`, `put_const`) apart from each other and the second pass's (`plain_go`, `gs_pvr_vu_run_open`, `dc_strip_f`, `vu_close`) likewise; between the two it does not matter.
With statistics on, "VU1-GUARD kept mesh" says that a record was not drawn whole: that must never appear.
