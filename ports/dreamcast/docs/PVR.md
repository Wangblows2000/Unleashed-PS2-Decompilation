# GS -> PowerVR2 backend v2 (`src/pvr/`)

Drop-in replacement for `src/platform/dc_gs_pvr.c` with the same API (`dc_gs_pvr.h`). The PS2 GIF stream (any path) is
parsed on the SH-4 and written as TA parameters into RAM arenas. At the GS flip each PVR scene goes to the Tile
Accelerator by one DMA per list range. The PVR2 does all rasterising, texturing, blending, depth and render-to-texture.

| File | Role |
|---|---|
| `src/pvr/gs_pvr.c` | GIF parser, GS state, vertex fast path, render targets and scenes, texture/CLUT cache, VRAM accounting, depth fit |
| `src/pvr/pvr_ta.[ch]` | per-list TA arenas (OP/PT/TR), scene submission by the shared DMA queue (`src/dma`, ranges >= 4 KiB) or store queues, timing stats |
| `src/pvr/pvrtex.h`, `pvr_hash.h` | build-time texture pack format + transfer identity hash (shared with the host converter) |
| `assets/tools/pvrtex/` | build-time converter `pvrtex.py` (+ `pvrhash.c`, host build of `pvr_hash.h`) |
| `src/pvr/gs_pvr_ext.h` | extra interface: per-frame stats, `gs_pvr_set_tex_budget`, `gs_pvr_vram_usage`, `gs_pvr_zfit` |
| `src/pvr/integration.patch` | main Makefile change (lead applies) |
| `tests/pvr/` | standalone test ELFs (synthetic GIF packets + 2 original SVR textures, `testtex.h`), `dump_xfers.c` (host: transfer list for the test pack), `check.py` pixel probes |

## Build, run, verify
```
. ./env.sh && tools/memguard.sh 1200 make -C tests/pvr -j2      # build-pvr/pvrtest{,_pressure,_dev,_conv}.elf
OUT=build-pvr/run_pvrtest WALL=90 TMO=150 tools/run_flycast.sh build-pvr/pvrtest.elf 450 'PVRTEST: never'
python3 tests/pvr/check.py build-pvr/run_pvrtest/last.png       # 12 probes, exit 1 on failure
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
  | T8 + CLUT | colour baked with the paired CLUT (record aux = CLUT hash, checked at bind): VQ (pvrtex small codebook) if PSNR >= 35 dB and smaller, else 565/1555/4444 by alpha | 2870 of 2877 256-colour CLUTs are distinct and 682 AFS entries hold > 4 of them, but palette RAM has 4 banks of 256: PAL8 would need runtime baking |
  | CT32 | 565 / 1555 / 4444 by alpha content | as the runtime path |
  | CT16 | ARGB1555, including the CT16-in-CT32 GS memory order of uploads >= 64x64 (GS block/column tables) | the runtime converter never handled that case |
  | mip levels > 0, extra bands | covered without data (not a miss) | the backend samples level 0 |
- Runtime (`gs_pvr.c`): `gs_pvr_attach_pack(pack, bytes)` (RAM-resident, 32-byte aligned). A view whose upload has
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

## Integration (lead)
1. `git apply ports/dreamcast/src/pvr/integration.patch`. It drops `src/platform/dc_gs_pvr.c` from `SRCS` and adds
   `src/pvr/gs_pvr.c` and `src/pvr/pvr_ta.c` with `-Isrc/pvr -Isrc/platform`. Verified: the patch applies, and both
   files compile warning-free with the game's `KOS_CFLAGS`.
2. No caller changes. `dc_platform.c` (`dc_gs_pvr_init`) and `dc_ps2hw.c` (`dc_gs_gif_stream`, `dc_gs_pvr_priv_write`,
   `dc_gs_pvr_flip`, `dc_gs_pvr_bind_dt`) use the unchanged API. `dc_gs_pvr.c` changed once since 2026-12-06 (uncommitted `DC_FPU_DETECT`
   flip hook); `gs_pvr.c` carries the same hook.
3. Init also calls `pvr_set_zclip(0)`. `pvr_init` parameters are unchanged (PT list on, autosort off).
4. RAM: the default arenas are OP 12288 + PT 2048 + TR 4096 entries of 32 B = 576 KiB bss.
   - Totals: new code 55 KiB text + 632 KiB bss; old `dc_gs_pvr.o` 21 KiB text + 248 KiB bss.
   - For the 16 MiB budget, override with `-DTA_OP_ENTRIES=6144 -DTA_PT_ENTRIES=1024 -DTA_TR_ENTRIES=2048` (288 KiB).
   - On arena overflow, primitives are dropped (counted as `ovf`), never corrupted.
5. Diagnostics: `dc_gs_pvr_report()` prints one line every 120 frames (now with the pvrtex counters).
   `-DGS_PVR_PROFILE` adds fast-path timing.
6. The patch also adds `src/dma/dc_dma.c` (TA and texture DMA go through its queue; drop it from the patch line if
   `src/dma/*.c` is already in `SRCS`), the `$(ST)/pvrtex` asset stage, and `PVRTEX ?= 0`: until the game attaches a
   pack, the pvr objects build with `-DGS_PVR_DEV_CONVERT` (runtime fallback, every texture logged as a MISS).
   `PVRTEX=1` is the release backend (no converter: 50.7 KiB text vs 56.6 KiB with it).
7. Pack residency in the game (open): the whole-inventory pack is far larger than RAM (see measurements). Planned:
   per-AFS-entry sidecar packs attached by the platform loader when the game reads that entry (needs multi-pack
   attach/detach in `gs_pvr.c` and a hook in the platform file layer).

## Hardware ledger
| PS2 operation | Replacement | DC hardware | Status | Differences | Evidence |
|---|---|---|---|---|---|
| GIF PACKED/REGLIST/IMAGE parsing | stateful parser; register ids decoded once per tag | SH-4 | done | none known | pvrtest cells, both runs 12/12 |
| GS vertex kick (strips, lists, fans, sprites, lines, points) | fast path for PACKED {RGBAQ,ST,UV,FOG}+XYZ(F)2 strips/lists, written straight into the arena with MOVCA; generic path for the rest | SH-4 -> RAM arena | done | the fast path starts a new strip only with >= 3 non-ADC vertices in the tag (otherwise generic path, same output) | bench below; 3-vertex-strip microbench |
| GS draw state (TEX0/ALPHA/TEST/FRAME...) | TA polygon header per state; re-sending an unchanged register keeps the header | TA header | done | | kind 3 bench: 6 headers for 750 strips |
| GIF -> GS transfer (PATH3) | per-list arenas, one TA DMA per contiguous range at flip; SQ fallback | DMAC ch2 -> TA FIFO | done | DMA is synchronous (`pvr_dma_load_ta` blocking) | submit 55-67 us/frame flat (DMA) vs 189-846 us (SQ) |
| GS primitive order | in-list order kept, TR autosort off (presort); no-depth-test prims after TR/PT are promoted to TR/PT so 2D layering survives OP->PT->TR list order | ISP/TSP | done | promoted OP prims are drawn with ONE/ZERO in TR | cell (3,2) |
| Render targets (FRAME != display) | scene per target; sampling a target seals its scene and renders it to texture first (ping-pong buffers, background copy of earlier content) | PVR render-to-texture | done | RGB565 output only (alpha of 32-bit targets lost) | cell (1,2) two passes |
| Framebuffer-sourced textures | display-sized targets render to a shared 1024x512 capture texture (scaled 640x480) | PVR RTT | done | one capture pool: two different screen-sized targets sampled in one frame conflict | cell (2,2) = copy of (0,0), mean diff < 12 |
| GS Z (ZTST GEQUAL/GREATER/ALWAYS) | STQ prims: z = Q; non-STQ: z from a per-frame fit Zgs = a + b*Q | ISP depth (1/w float) | done | needs >= 5% Q spread among depth-tested STQ prims; before the fit: Z * 2^-zbits + 1e-6 | cell (3,1) boundary at x = 560; fit a=1000 b=8e6 recovered exactly |
| GS textures CT32/CT24/CT16, T8/T4 + CLUT | build-time records (assets/tools/pvrtex) keyed by the transfer hash, bound by DMA from the pack; T4 PAL4, T8 baked VQ/16-bit, CT32 565/1555/4444, CT16 1555 | TSP twiddled 565/1555/4444, VQ, PAL4; DMAC ch2 VRAM64 | done (test); game pack residency open | T8 VQ lossy (PSNR >= 35 dB); T8 that fail VQ cost 2 B/texel; ARGB8888 palette | dev ELF: 73/73 records bit-exact vs runtime converter; cells (1,0), (3,0), (0,1), (0,2) |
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

## Open issues
- RTT output is RGB565: the alpha of 32-bit render targets is lost. ARGB4444 output would need an FB_W_CTRL switch per
  scene.
- After a scene split, depth is not restored: the background copy carries no depth. Planned: replay the OP prims of
  the earlier part.
- A third re-render of the same target in one frame can overwrite a buffer that is still waiting to be sampled.
- Sampling the previously displayed buffer (previous frame) is unsupported. So are PSM reinterpretation of targets
  (for example a T8 view of CT32), Z-buffer sampling, and offscreen targets larger than 640x480.
- Blend approximations, alpha-test modes, fog table and REGION clamp: see the ledger.
- UV-mode prims with varying Z get perspective-correct interpolation.
- Per-strip overhead (about 4 us in the emulator) dominates scenes made of short strips (not addressed in the
  build-time texture task). Next candidates:
  - build the fast-path tag key without 64-bit tag arithmetic;
  - an async double-buffered arena, so DMA overlaps the next frame's build.
- Build-time textures: the game does not attach a pack yet. The whole-inventory pack is 225 MB (RAM 16 MiB), so it
  needs per-AFS-entry sidecars attached by the platform loader (multi-pack attach/detach + loader hook). Until then
  the game builds with `-DGS_PVR_DEV_CONVERT` (patch default `PVRTEX=0`).
- Transfer hashing costs 13.4 us/KiB in the emulator (20.8 us/KiB with the dev copy). If game re-uploads are
  frequent, add an address cache (source pointer + size + sampled words) or have the loader hook register asset
  ranges. Measure in game first.
- T8 textures that fail the VQ PSNR gate (1202 of 2877) cost 2 B/texel VRAM (PAL8 would be 1 B/texel but needs one of
  4 palette banks per texture). Option: PAL8 for them when banks are free, baked fallback record otherwise.
- PS2 mipmaps (11 df 0x61 files) are covered but not used: the backend samples level 0. PVR mipmaps need square
  textures.
- `assets/tools/svr.py` decodes pf 8 (16-bit) as RGB5A3 with R in the high bits and ignores the CT16-in-CT32 order of
  >= 64x64 direct textures; the GS semantics (R low, bit 15 alpha) and the GS-table order produce coherent images
  (checked on npc face/body and a banded 512x512 texture). The build agent's `convert_textures.py` .DT output inherits
  that error for the 2953 pf 8 files.
- All timings are emulator numbers. Physical-DC verification is still pending.
