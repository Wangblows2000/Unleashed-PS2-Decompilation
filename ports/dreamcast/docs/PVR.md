# GS -> PowerVR2 backend v2 (`src/pvr/`)

Drop-in replacement for `src/platform/dc_gs_pvr.c` with the same API (`dc_gs_pvr.h`). The PS2 GIF stream (any path) is
parsed on the SH-4 and written as TA parameters into RAM arenas. At the GS flip each PVR scene goes to the Tile
Accelerator by one DMA per list range. The PVR2 does all rasterising, texturing, blending, depth and render-to-texture.

| File | Role |
|---|---|
| `src/pvr/gs_pvr.c` | GIF parser, GS state, vertex fast path, render targets and scenes, texture/CLUT cache, VRAM accounting, depth fit |
| `src/pvr/pvr_ta.[ch]` | per-list TA arenas (OP/PT/TR), scene submission by DMA (`pvr_dma_load_ta`) or store queues, timing stats |
| `src/pvr/gs_pvr_ext.h` | extra interface: per-frame stats, `gs_pvr_set_tex_budget`, `gs_pvr_vram_usage`, `gs_pvr_zfit` |
| `src/pvr/integration.patch` | main Makefile change (lead applies) |
| `tests/pvr/` | standalone test ELF (synthetic GIF packets + 2 original SVR textures), `check.py` pixel probes |

## Build, run, verify
```
. ./env.sh && tools/memguard.sh 1200 make -C tests/pvr -j2      # build-pvr/pvrtest.elf, build-pvr/pvrtest_pressure.elf
OUT=build-pvr/run_pvrtest WALL=90 TMO=150 tools/run_flycast.sh build-pvr/pvrtest.elf 450 'PVRTEST: never'
python3 tests/pvr/check.py build-pvr/run_pvrtest/last.png       # 12 probes, exit 1 on failure
```
Same for `pvrtest_pressure.elf`. It sets a 24 KiB texture budget, draws a different texture copy each frame (LRU
eviction and re-conversion) and uses 6 PAL8 CLUTs per frame (more than 4 banks, so some are baked). The capture must be
identical. `HAVE_SVR` embeds `ui_bootmsg.svr` (T8) and `ui_caution_txt.svr` (T4) from `assets/extracted` into
`build-pvr/svr_data.h`, with reference PNGs `build-pvr/ref_svr*.png`. The header is game data and stays in git-ignored
`build-pvr/`.

## Integration (lead)
1. `git apply ports/dreamcast/src/pvr/integration.patch`. It drops `src/platform/dc_gs_pvr.c` from `SRCS` and adds
   `src/pvr/gs_pvr.c` and `src/pvr/pvr_ta.c` with `-Isrc/pvr -Isrc/platform`. Verified: the patch applies, and both
   files compile warning-free with the game's `KOS_CFLAGS`.
2. No caller changes. `dc_platform.c` (`dc_gs_pvr_init`) and `dc_ps2hw.c` (`dc_gs_gif_stream`, `dc_gs_pvr_priv_write`,
   `dc_gs_pvr_flip`, `dc_gs_pvr_bind_dt`) use the unchanged API. `dc_gs_pvr.c` has not changed since 2026-12-06, so
   there is nothing to merge.
3. Init also calls `pvr_set_zclip(0)`. `pvr_init` parameters are unchanged (PT list on, autosort off).
4. RAM: the default arenas are OP 12288 + PT 2048 + TR 4096 entries of 32 B = 576 KiB bss.
   - Totals: new code 55 KiB text + 632 KiB bss; old `dc_gs_pvr.o` 21 KiB text + 248 KiB bss.
   - For the 16 MiB budget, override with `-DTA_OP_ENTRIES=6144 -DTA_PT_ENTRIES=1024 -DTA_TR_ENTRIES=2048` (288 KiB).
   - On arena overflow, primitives are dropped (counted as `ovf`), never corrupted.
5. Diagnostics: `dc_gs_pvr_report()` prints one line every 300 frames. `-DGS_PVR_PROFILE` adds fast-path timing.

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
| GS textures CT32/CT24/CT16, T8/T4 + CLUT | converted once per upload (twiddled), cached by (TBP, PSM, size); CLUT in palette RAM | TSP twiddled 565/1555/4444, PAL8/PAL4 | done | ARGB8888 palette (halves bilinear fill for paletted textures) | cells (1,0), (3,0), (0,1), (0,2) vs ref PNGs |
| CLUT bank management | 64 units of 16; PAL8 from bank 0 up, PAL4 from unit 63 down; reuse only after the frames using a unit retired; none free: CLUT baked into a direct-colour texture | palette RAM | done | baked textures cost 2 B/texel VRAM | pressure run: baked 4, still 12/12 |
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
- Per-strip overhead (about 4 us in the emulator) dominates scenes made of short strips. Next candidates:
  - build the fast-path tag key without 64-bit tag arithmetic;
  - an async double-buffered arena, so DMA overlaps the next frame's build.
- Texture conversion costs about 0.6 us per texel in the emulator (scan pass plus twiddle with a per-texel GS
  address). Use table-driven swizzle and a single pass.
- All timings are emulator numbers. Physical-DC verification is still pending.
