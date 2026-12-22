# Perf ledger (docs/PERF_RESCUE.md). Measured values only.
Metric: ms per game update, Dragon Road Act 1 (tests/stage/dragon_road_a1.pad), frame skip off (explicit: the pad pokes `&dc_fskip_mode 0`; builds default to Auto since fix-fskip), Flycast reicast_emulate_framebuffer=enabled, Deck host.
ms/update = PROF window ms / rendered frames, window = fields 6580-7179 (gameplay, after bench:loaded at field 6065 + countdown). Earlier windows are menus/loading.

Runs made after hw-disc (2026-12-22) use the GD-ROM latency model by default (FLYCAST_GDLAT=1): not comparable with earlier rows.

| build | commit | ms/update | conditions | top hotspots (window self time) | hardware |
|---|---|---|---|---|---|
| b190p (PROF=1) | 9ac42693 | 106.1 (94 frames in 10.0 s; non-idle CPU 102.5 ms/frame; 6.36 vblanks/frame). Previous window (fields 5983-6580, countdown tail) 124 ms | gdi PROF=1, run_script dragon_road_a1.pad, wall 2400 (ran 7200 fields), Deck | dc_vu1_vif1_run 3.7%, dc_sd_nc_PIv 3.4%, ta_iv_run 3.4%, dc_gs_gif_stream 3.1%, dc_vu1n_sd_nc 2.8%, gs_pvr_vu_next 2.8%, vu1n_p2_S2 2.5%, vu1n_ta_iv_s 2.5%, draw.constprop.0 2.3%, dc_vu1n_sd_skin 2.3%, sd_c7a466da 2.2%, dc_sd_match_p 2.1%, dma_run 2.1%, sd_try 1.7%, gs_write 1.5%. Classes: platform 65%, decomp 25.5%, kos 2.7% | untested |
| b191p (PROF=1) | tex-b57 1a741361 | 138.5 (72 frames/10.0 s; next window 232.5, 43 frames) | same as b190p, same window | dc_sd_ncf_PI 5.8%, draw.constprop.0 5.1%, dc_vu1_vif1_run 4.0%, dc_vu1n_sd_ncf 3.4%, dc_gs_gif_stream 2.6%, sd_try 2.5%, dc_sd_match_p 2.3%, sd_c7a466da 2.1%, vu1n_p2_S2 2.1%, gs_pvr_vu_fuse 2.1%, dma_run 2.0% | untested |
| b192p (PROF=1) | batch2 b8ca80c5 | 109.7 (91 frames/10.0 s; window 12: 232.5) | same | dc_sd_ncf_PI 5.1%, dc_vu1_vif1_run 3.8%, draw.constprop.0 3.6%, dc_vu1n_sd_ncf 2.6%, dc_gs_gif_stream 2.6%, vu1n_p2_S2 2.4%, sd_c7a466da 2.3%, sd_try 2.3%, dma_run 2.1%, dc_sd_match_p 2.1% | untested |
| b193p (PROF=1) | batch2 bbc65173 (meshcull, vm_peek memo, disc ring, crumb) | 144.6 (69 frames/10.0 s); prior window 97.6 (102 frames) | same | dc_sd_ncf_PI 5.2%, dc_vu1_vif1_run 3.6%, dc_vu1n_sd_ncf 3.1%, draw.constprop.0 2.6%, dc_gs_gif_stream 2.2%, dc_sd_match_p 2.1%, sd_try 2.0%, dma_run 2.0%, vu1n_p2_S2 1.9%, gs_pvr_vu_fuse 1.7% | untested |

Note: run-to-run spread between builds in this window is large (b190p 106, b191p 138.5, b192p 109.7 ms/update): the window mixes stage start-up and paging; do not read small deltas.

Window alignment differs per run (b193p windows 10/11 = 97.6/144.6): quote the 2-window mean when comparing; b190p 106 (w11 only), b193p mean of w10-11 ~121.

Gate b190p: 47 trap stubs, 154 compile_fail, 0 `GAME: MISSING` (build-gate/b190p.txt).
Gate b191p: 0 trap stubs, 47 platform_provided, 154 compile_fail, 0 GAME: MISSING. Gate b192p: same plus compile_fail +1 (EnmDarkGaiaEye_Construct: taking address of rvalue, falls back to bin2asm).

## Per update range (tools/prof/bench.py; origin = stage music start + 5 s countdown, 60-update ranges, BENCH lines, fs=1 throughout)
Run: tests/stage/dragon_road_a1.pad with the forward hold extended (build-deck-run/dr_long.pad = 110 s of forward); only ~360 updates are reached because Dragon Road gets slow (the act end is far beyond that).
| range (updates) | b190q ms | b194p ms |
|---|---|---|
| 0-60 | 108.6 | 121.2 |
| 60-120 | 75.8 | 97.5 |
| 120-180 | 153.5 | 182.6 |
| 180-240 | 243.8 | 224.1 |
| 240-300 | 255.0 | 245.8 |
| 300-360 | - | 263.1 |
Mean of the 5 common ranges: b190q 167.3, b194p 174.2. b190q = b190p + BENCH instrumentation + aica pid fix (branch bench-b190q, 6cd7d788); b194p = tex-b57 58280ee3.
b194p heaviest PROF window (fields 8969-9567, 303 ms/frame): draw.constprop.0 14.2% (texture upload/paging), l2_get 6.6% (paging), dc_sd_ncf_PI 5.2%, sd_try 3.1%, dc_vu1_vif1_run 3.0%, dc_vu1n_61ab6261 2.4%, sd_c7a466da 2.4%, dc_vu1n_sd_ncf 2.3%, dma_run 1.8%, vu1n_ta_iv_s 1.4%, gs_pvr_vu_fuse 1.4%, vu1n_p2... classes platform 70%, translated/decomp 23%, kos 2.6%.
Class tests on b194p: stage 0x36 PASS, stage 0x2E PASS (wait on "BOSS/LAST1.ADX go"; the earlier wait string STG_S/EGB.AIX was wrong), no "not linked", no FAULT, no GAME: MISSING.

## b195p (tex-b57 2ad1b059, crumb fix included), dr_xl.pad, 60-update ranges
0-60 119.3, 60-120 88.3, 120-180 170.1, 180-240 195.3, 240-300 205.5, 300-360 234.0, 360-420 231.5, 420-480 214.2, 480-540 125.6 ms/update (mean 176.0). FAULT at ~u 560 (`pc 4006ffa4 pr 4003e518 tea 029b4350` = func_000D3110+4 called from func_000D2B00+0x44; run b195xl, build-deck/b195xl/serial.txt). 0 trap stubs, compile_fail 155, no `GAME: MISSING`.
Early window (u -44..136) vs b190q (u -67..113): 118.1 vs 110.1 ms/frame. draw.constprop.0 (crumb overlay, -3.2 ms/frame) is gone; offsetting growth: dc_sd_ncf_PI 3.8 + dc_vu1n_sd_ncf 2.2 (renamed kernel path; b190q dc_sd_nc_PIv 2.2), gif_front 1.5 (b190q dc_gs_gif_stream 2.7), dc_sd_table 1.5, nm_parse.part.0 1.3, gs_pvr_vu_fuse 1.1, dc_vu1n_ta_iv 1.0, func_001139B0 1.0.

## b196p (tex-b57 18a6791d, int-b196 Deck tree), dr_xl.pad, 60-update ranges
0-60 58.3, 60-120 79.9, 120-180 184.5, 180-240 181.4, 240-300 199.2, 300-360 226.1, 360-420 211.1, 420-480 197.1, 480-540 96.8 ms/update (mean 159.4; b195p 176.0). Same FAULT as b195p (pc 4006ffdc pr 4003e7b8 tea 029b4350 = func_000D3110+4 / func_000D2B00+0x44, the mwabi vtable bug fixed in 1f452613) at ~u 560. pvr_mem errors: 11.
Late window (updates 301-361, 208 ms/frame): l2_get 6.1%, dc_sd_ncf_PI 5.7%, dc_vu1_vif1_run 3.2%, nm_parse.part.0 2.7%, dma_run 2.4%, sd_try 2.2%, dc_vu1n_sd_ncf 2.2%, sd_c7a466da 2.1%, xfer_feed 1.9%, dc_sd_table 1.7%, dc_sd_p2_PIv 1.4%, dc_em_k3_I 1.3%, dc_vu1n_sd_skin 1.3%, __wrap_func_00611EC0 1.2%, vu1n_ta_iv_s 1.2%, dc_vu1n_fuse_finish 1.1%, __wrap_func_006093C0 1.1%, dc_nnmesh_register 1.1%, dc_vm_peek 1.1%, build_state 1.0%.
nnmesh (last): registered 84035 (parsed 176, refused 30213, evicted 118, compactions 33; 58 packets, 1792/1792 batch entries); packets hit 49464 (825148 table batches) miss 506602 stale 0. meshcull: 4824 skinned mesh sets, 3738 tested, culled 0 near / 0 far / 39 side, 1086 not tested (render state). cold: rate 7.3 pi/s, sum bad 0.
Registry cost (late window): nm_parse 5.6 + dc_sd_table 3.5 + dc_nnmesh_register 2.3 = ~11.4 ms/frame for ~1800 table batches per update (~6.3 us per batch). Hit rate 9% of packets (hit 49464 vs miss 506602).
Stage runs on b196p: 0x3C PASS; 0x0C FAIL (FAULT, not symbolized: Deck went down); 0x12, 0x36, 0x2E, 0x42 unfinished.

## b197p (tex-b57 6ab53307, int-b196 tree), stability agent's stabDR run, dr_xl.pad, 60-update ranges
0-60 59.2, 60-120 74.3, 120-180 185.1, 180-240 180.6, 240-300 186.0, 300-360 223.2, 360-420 208.6, 420-480 199.4 ms/update (mean 164.5; b196p 159.4 over its first 8 ranges 163.7). The earlier vtable FAULT is gone; a new FAULT at ~u 540: `pc 4002aa94 pr 8c073a1a tea 00000014` = func_000D57A0+0x18 called from free_block+0x1b2 (null object on a free path), handed to the stability agent. pvr_mem errors: 8. nnmesh: registered 84470, packets hit 49902 (845276 table batches) miss 509607.
Gate b197p: 0 trap stubs, 155 compile_fail, 0 `GAME: MISSING` (no increase vs b195p).

Tutorial stage on b197p (cut agent run cuttut): 100 ms/update (user-requested row; conditions per the cut agent's pad, frame skip off).
Stage runs on b197p: 0x42 PASS, 0x36 PASS (no FAULT, no GAME: MISSING).

## hw-native (2026-12-22): cull, node walk and GS packet natives; first PROF profile of the merged hw-dev code
Runs on the Deck, stock 16 MiB, GD-ROM latency model on. Before = 3f8f9b19 (peak1, no PROF), after = 97921130 (nat1, PROF=1: the profiler's cost is in "after" only). ms/update = fields x 16.683 / updates (memtrace.csv), one run each.
| stage, window | before | after |
|---|---|---|
| Dragon Road Act 1, bench:run_start + 1800 fields | 112.1 (268 updates) | 112.9 (266) |
| night 0x3C, bench:run_start + 1800 fields | 41.0 (733) | 41.2 (729) |
| tutorial, "prompts answered" + 600 fields | 40.9 (245) | 41.4 (242) |

No gain is visible at the level of an update; the differences are inside the run-to-run spread. There is no PROF run of the same code without the change, so the self time saved per group is not known.
| group | self time after, Dragon Road (windows 12-13, 180 frames) | proof |
|---|---|---|
| NN view culling (dc_nncull.c) | 0.34 ms/frame with its callers' leaves | th-nncull, bit-equal |
| node matrix walk (dc_drawsub.c) | 0.91 ms/frame, 0.32 of it Matrix4_Multiply for other callers; one node 7.06 -> 1.14 us, one product 1.21 us (Flycast, drawsub_sh4) | th-drawsub, drawsub_sh4, bit-equal |
| GS / VIF packet leaves (dc_gspacket.c) | 0.48 ms/frame, without the close 0x537B60 (0.50) | th-gspacket, bit-equal |

What game code (every function with a PS2 address) costs per update: Dragon Road 17.0 of 107.6 ms busy, 9.6 of it not native yet (translated MIPS or compiled decomp C, 556 functions); night 12.0 of 32.6, 6.3 not native (458); tutorial 10.3 of 26.8, 6.8 not native (727). Night and tutorial run at frame skip 8, so an update there is mostly game code, and part of the 41 ms is idle time (20 % and 35 % of the samples). Night: one window (14), tutorial: windows 21-22.
Largest non-native functions left (ms/update): 0x28A380 CSD node 0.15-0.44, 0x61EFE0 0.25 and 0x28AA10 0.16 (tutorial), 0x58E2B0 0.28, 0x542890 0.22, 0x53FA20 0.19, 0x25EB60 0.17 (night), 0x287070 0.10-0.18, 0xD2E10 0.07-0.15.

## hw-direct (2026-12-22): VU1 mesh batches run per packet
gdi PROF=1 NOSTATS=1 (no dev TA checker), dragon_road_a1.pad, stock 16 MiB, GD-ROM latency model on, one Deck run each. ms/update = (run_start .. run_end fields) x 16.683 / updates (memtrace.csv). Self times: profile windows 12-13 (the first two thirds of the run), ms per frame.

| build | ms/update (updates) | no-clip kernels | TA conversion, batch glue | c7a466da | VIF, DMA walk, MPG | busy | kept |
|---|---|---|---|---|---|---|---|
| dir0: before, f88a662d | 113.1 (260) | 6.75 | 10.26 | 2.49 | 4.82 | 87.6 | |
| dir1: A1, 6acba9e3 batches of a packet run together, native no-clip init | 103.5 (275) | 6.72 | 9.49 | 2.90 | 5.43 | 90.9 | yes |
| dir2: A1 + A2 (c7a466da the same way) + C (constant loads in the DMA tag, one program compare per transfer) + D (lit no-clip programs: compact records) | 107.0 (271) | 7.01 | 9.28 | 3.67 | 4.72 | 91.2 | A2, D no |
| dir3: A1 + C | 107.0 (265) | 7.61 | 9.71 | 3.10 | 4.97 | 93.9 | C no |

How far to trust it: the runs drift apart (first 40 updates, with disc reads: 128 / 82 / 96 / 110 ms) and the older 112.1 (peak1, dev TA checker on, about 6 ms of self time) next to 113.1 here (checker off) puts the spread of one run at 5 ms or more. All three builds with A1 are 6-10 ms under dir0, but busy time per frame in windows 12-13 is not lower (87.6 -> 90.9-93.9; the scene differs: the untouched near-plane path went 5.18 -> 5.43-6.33), so the profile does not confirm that size. Harness (dr_nc_n3, same meshes): 1748 -> 1077 ns/vertex. A2: exact, reverted (near-plane batches end the run and run the vertex pass twice). C: exact (walkeq), its functions 5.43 -> 4.97, ms/update not lower: reverted. D: same triangles, net 0, reverted. docs/VU1.md "Runs of batches of a native packet".
Proof of A1: sdviewrun_dr_nc_n3 / corpus_nc_n3 (SH-4, Flycast): TA entries, registers, last batch in VU memory, GIF: 0 of 285 / 114 meshes differ from batch by batch; ncinit_eq: 20,000 inits, 0 differ; nntest and sdtest pass. RAM: +9.4 KB code and data, _end +16.9 KB (.bss starts on a 16 KB boundary; 8 KB of it is slack).
Kept state (dirf, dev GDI, no PROF): night 0x3C 40.6 ms/update (739; peak1 41.0, 733) and vis_chip_tut.pad 41.4 in the tutorial, "prompts answered" + 600 fields (240; peak1 40.9, 245): both PASS, no guard line, no difference beyond the spread. KOS low-water: 92 KiB in both (peak1: 141 night, 102 tutorial); Dragon Road 59 before, 106 with A1: it moves by tens of KiB from run to run.
## hw-sys (2026-12-22): system layer (threads, semaphores, INTC, SIF, CRI, sound driver, timers, VBlank / AICA interrupts)
Before = 5d1644476, after = dd656766d, both PROF=1 NOSTATS=1, one run each on the cache simulator (docs/SH4_PERF.md): "console" = issue + cache + bus stalls of its model, not a console measurement; "emulator" = issue only. us per game update; windows Dragon Road 20 updates from bench:run_start + 300 fields (37.5 ms/update, a light part of the stage), night 0x3C and tutorial 60 updates (about 41 ms). Idle work (dc_cold_prealloc in idle_cb, about 1.4 ms) and prof_isr are waiting / profiler and left out.
| item | Dragon Road console (emulator) | night console | tutorial console |
|---|---|---|---|
| SNDFI sound tick, 200 Hz | 510 (137) -> 251 (104) | 581 -> 327 | 572 -> 315 |
| SNDFI status copy, 100 Hz: 81 -> 13 us a call, 4 calls | 309 (160) -> 46 (26) | 334 -> 55 | 333 -> 54 |
| KOS switches and locks: 31 thd_schedule at 2.5 us, 65 exceptions at 1.3 us, 24 genwait_wait at 2.1 us | 585 -> 637 | 641 -> 664 | 590 -> 587 |
| memcpy / memset / memcmp, all callers (454 memcpy at 0.3 us; memcmp is the CSD memo and PVR caches) | 391 -> 376 | 572 -> 588 | 470 -> 463 |
| EE kernel shims (dc_ps2k_prof_ee is profiler only) | 311 -> 326 | 347 -> 375 | 311 -> 318 |
| VBlank, AICA, maple interrupts | 146 -> 154 | 202 -> 210 | 198 -> 219 |
| CRI locks, server ticks, streams (dc_rna_setdma 8 at 6.6 us) | 118 -> 118 | 144 -> 147 | 123 -> 121 |
| IOP threads, lock, timer | 91 -> 90 | 103 -> 107 | 99 -> 98 |
| SPU2 / AICA registers (ENVX poll 2.4 us a read in the model, 6 a update in Dragon Road) | 38 -> 36 | 94 -> 97 | 177 -> 173 |
| total | 2498 -> 2034 | 3019 -> 2569 | 2872 -> 2349 |

Cause removed: the driver re-derived 512 channel entries and the copy compared 12.4 KiB every 10 ms whatever had changed; a store log visits the changed groups only (docs/AICA.md). The cost is per second, not per update: it scales with the length of an update.
ms/update over the pads' run windows did not move in the emulator (Dragon Road 58.7 -> 58.5, night 40.4 -> 40.5, tutorial 41.2 -> 41.0): inside the noise. Nothing left in the layer is a single cause above 0.1 ms except the switches themselves. Not done: the ENVX poll (its settle time guards a console-only hazard).
Size: .text +6.8 KiB, .bss +1.2 KiB; .got stays below the same 16 KiB boundary.
