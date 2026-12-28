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

What these runs do not show: they are single, unpaired runs. dir0's extra 10 ms come from its start alone (updates 0-10 cost 290 ms there, 102 in dir1:
disc reads); updates 40-120 take 56.9 against 57.3 ms, 40-240 107.3 against 102.2. The "about 1.0 ms" in the message of 09a52c1bf is an estimate.
A2: exact, reverted (near-plane batches end the run and run the vertex pass twice). C: exact (walkeq), reverted, no gain seen. D: same triangles, net 0,
reverted. docs/VU1.md "Runs of batches of a native packet".

What A1 gains, by pairs of the same game update (tools/prof/ab.py, cache simulator, `FLYCAST_GDLAT=0`, NOSTATS=1; median ms per update, 95 % interval):
| scene | builds | pairs | busy | game thread |
|---|---|---|---|---|
| Dragon Road, running, 24,000 TA vertices | f88a662d -> 535e2415d | 51 | -9.5 +-0.7 | -9.1 +-0.2 |
| Dragon Road, before the run, 3,400 TA vertices | same | 96 | +1.2 +-0.2 | +1.0 +-0.1 |
| tutorial at the prompt | m0 -> m1 (A1 as first merged) | 87 | -1.6 +-0.4 | -2.0 +-0.1 |
| tutorial, run forward | same | 18 | -0.7 +-0.8 | -1.5 +-0.7 |
| night 0x3C, from run_start | same | 51 | -2.2 +-0.6 | -2.4 +-0.3 |
| Dragon Road, before the run | a6bed73e without A1 -> 495ae5b1 | 93 | -0.2 +-0.3 | -0.1 +-0.0 |
Night from run_start + 600 fields: the two runs never hold the same state, no pairs.
The light-scene loss was cache misses of the layout; it is gone in the last row's build.

Whole branch against hw-int a6bed73e (md5 3070eef8), same method. "slim" = 495ae5b1 (fc9ff0b3): A1 without the dead fused path, no C++ exception runtime.
"final" = 22a39ad6 (2019930e): the same code with text_order.txt from its own traces (six windows: I-misses 3,457,514 -> 3,085,491, D cost 2,917,126 -> 2,723,686).
| scene | busy, slim | busy, final (pairs) | of it issue / I-cache / D-cache | ANON pool, KOS low-water KiB: a6bed73e -> slim -> final |
|---|---|---|---|---|
| Dragon Road, running | -13.2 +-0.5 | 192 -> 175: -17.3 +-0.7 (90) | -4.5 / -6.9 / -5.2 | 11,328 in all; 67 -> 92 -> 108 |
| Dragon Road, before the run | -0.2 +-0.3 | 67 -> 65: -1.8 +-0.3 (89) | 0.0 / -1.2 / -0.8 | same |
| night 0x3C | -5.5 +-0.4 | 128 -> 118: -10.8 +-0.9 (37) | -2.0 / -5.0 / -3.4 | same |
| tutorial at the prompt | -2.1 +-0.5 | 109 -> 103: -5.0 +-0.3 (78) | -0.9 / -2.1 / -1.9 | same |
Only the issue part is A1's instructions for certain; the cache parts are A1, the smaller image and the new order together.
RAM: A1 came with +8.8 KB of code. Now +1.75 KB: the fused single-batch path it replaces is removed (dc_sd_ncf_*, its glue) and nc_init is table loops. The
C++ exception runtime (libsupc++ throw / terminate, the DWARF unwinder, .eh_frame) was linked for the guard of one function static; own guards
(dc_cxxrt.c) take 33 KB of image out. .got 8c1b3c50 without A1 -> 8c1acdc4, _end 8c26d7a0 -> 8c269850 (.bss starts on a 16 KiB boundary: -16 KiB);
final order: .got 8c1abf04, _end 8c265a20 (-32 KiB; .got is 252 bytes under the boundary: a merge can take 16 KiB of it back).
KOS low-water follows the layout of a build, not chance: dir1-3 run through the same sequence (435 288 238 191 165 155 123 106), dirf night and tutorial
too (.. 92). dir0 -> dir1: free before psmem 11,724 -> 11,707 KiB crossed a 64 KiB grain, ANON pool 11,200 -> 11,136 KiB: the "gain" 59 -> 106 KiB of
low-water was that lost page frame. NOSTATS builds with and without A1: ANON pool 11,328 KiB, low-water 67-68 KiB in all three stages.
Proof of A1: sdviewrun_dr_nc_n3 / corpus_nc_n3 (SH-4, Flycast): TA entries, registers, last batch in VU memory, GIF: 0 of 285 / 114 meshes differ from batch by batch; ncinit_eq: 20,000 inits, 0 differ; nntest and sdtest pass.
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

## hw-load (2026-12-22): stage load time (Flycast + GD-ROM latency model, one run each; not a console measurement)
| load (bench:poke -> bench:loaded) | b45d79896 | hw-load |
|---|---|---|
| MYK day from the title | 16.8 s | 15.0 s |
| SNW day after MYK | 33.8 s | 27.3 s |
| EUC day after SNW | 40.0 s | 29.3 s |
| CHN day after EUC | 42.5 s | 31.1 s |
| CHN day from the title | 18.5 s | 17.2 s |

Cause: 86 % of the CHN load is the drive, most of it seeks. Files and AFS entries now lie in load order next to COLD.BIN, directories are read once at boot, the
next stage file is read ahead (docs/GDROM.md "Stage loads"). Largest rest: ~70 code pages read about twice in teardown + load (10 of 31 s).
With the load's code placed together (tests/mem/coldload.py on cold_order.txt, not applied on this branch): MYK 12.4, SNW 24.3, EUC 19.2, CHN 20.7 s.
## hw-pack (2026-12-22): reading the pool again before a streamed list is sent (gs_pvr.c strm_send / ta_pack, pvr_ta.c ta_opb_est)
Before = a0ecf67f1. Flycast ms per streamed scene, pack + pointer estimate; one run each. Details: docs/PVR.md "Budget of a streamed scene".
| pad | before | after |
|---|---|---|
| shards.pad, Dragon Road start | 11.9 + 1.8 | 7.3 + 1.6 |
| night 0x3C | 5.7 + 0.8 | 0.9 + 0.7 |
| day act 1 chain, 7 stages (pack only) | 3.7 | 0.60 |
| night act 1 chain, 7 stages (pack only) | 3.2 | 0.38 |
| Dragon Road 30 s, frame skip off, ms/update | 124.1 (242 updates) | 120.6 (249) |

Cache simulator: 113 -> 68 cycles per entry read. Dragon Road needs the pass (768 KiB unread, room 624); it goes when the VU1 kernels stop writing strips outside the screen.
Scene cuts: Dragon Road start 2 (2), its 30 s run 3 (3 in the hw-shards report), 0x12 3 (3), 0x2A 8 (8), 0x36 10 (same cut with the old code: the pool, not the buffer), others 0; PVR-GUARD 0.
Merged with hw-thrash 2e2bff317 and coldload.py applied (experiment, not on a branch): day chain 12.4 / 13.2 / 15.8 / 16.2 s, night chain MYK, EUC, PTR, EGB 14.2 / 20.0 / 21.5 / 22.4 s
(b45d79896: 17.7 / 37.5 / 43.0 / 47.0). hw-load alone: PTR and EGB night 42-52 and 53-58 s, slower than before; needs 4c31d0258 (docs/GDROM.md "Stage loads").

## Native strips (hw-strip 71e04f27f against a6bed73e9; PROF=1 NOSTATS=1, console cost model, busy ms per update)
| scene | base | native | change | compared |
|---|---|---|---|---|
| Dragon Road, run (>= 15,000 vertices) | 196.0 | 144.1 | -51.8 +- 2.1 | 132 pairs of equal game state |
| Dragon Road, rest (start, standing) | 65.8 | 44.1 | -20.0 +- 0.3 | 84 pairs |
| tutorial, run | 118 | 76 | -40.8 +- 0.8 | medians of 87 updates; states never equal: not paired |
| night 0x3C | 134 | 102 | -33.4 +- 0.6 | medians of 148 updates; not paired |

Harness (cachesim, stub gs_pvr), cycles per TA entry: 6acba9e3 168, c7a466da 152, skinned lit 225; camera inside the meshes (dr_in: cuts) 530.
0cf7ec3a7 measured 5 ms less in Dragon Road and 2 at night, but drew the tutorial's ground wrong and sent vertices beyond the GS range: not valid.
Not run on a console.

## Native strips on top of build 14's streams (hw-strip2 6d0c39c90 against hw-b14 371f9251a; PROF=1 NOSTATS=1, console cost model, frame skip off, busy ms per update)
| scene | hw-b14 | hw-strip2 | change | compared |
|---|---|---|---|---|
| Dragon Road, run | 131.8 | 96.4 | -35.4 +- 1.9 (game thread -34.2 +- 1.4) | 226 pairs of equal game state |
| tutorial, run | 112.3 | 72.5 | -39.8 | medians, states never equal: not paired |
| night 0x3C, run | 137.1 | 104.3 | -32.8 | medians, not paired |

The window cut (71e04f27f) costs 2.3 +- 1.5 ms of it in Dragon Road (291 pairs against 4a3bf6005). text_order.txt regenerated from these runs: I-misses -13 % in the
layout model, no change in the I-cache time of that pair (+0.15 +- 0.17 ms).
Largest rest in Dragon Road, by self time: gs_pvr 29.5 ms (streamed list 5.8, state 3.3, uploads 3.0), VIF1 / packet walk 9.8, the lit no-clip and environment
kernels without strips about 7 (db955cfa 2.5, 61ab6261 with dc_em_k3_I 3.7, fa46111f 0.5; night under 0.1), their conversion about 3.
Memory: KOS low-water 45 -> 95 KiB, ANON pool -64 KiB (one grain), l2 VRAM equal. Not run on a console.

## hw-thrash (2026-12-22): code pages re-read in stage play
Before = 3673da8f7 (as7), after = 2e2bff317 (th10), PROF=0 dev builds, one emulator run each, the same pads (forward and attacks for
2400 fields; tutorial.pad). Page-in counts are of stage play. Emulator times; no console run.
**The pair is not clean.** After also holds hw-sys and the later hw-adstall commits (b0d17e3ad, 5fb2f3152), and before ran on the laptop,
after on the Deck. Headline = the pair on one host (night 0x4E, laptop, as7 -> th8): code pages from disc 103 -> 36, updates > 200 ms
72 -> 72, > 500 ms 28 -> 12, code page-in time in the updates > 200 ms 21.6 -> 6.0 s. The frames of the run and the updates > 500 ms
are not from this work alone: ANON file pages bouncing were the second cost there (3258 re-reads with this work alone, 101 with
b0d17e3ad).

| pad (laptop -> Deck) | code pages from disc (overlay) | code pages from VRAM (overlay) | updates > 200 ms | > 500 ms | code page-in time in the updates > 200 ms | load ms | KOS low KiB | bad |
|---|---|---|---|---|---|---|---|---|
| night 0x4E | 103 (33) -> 20 (4) | 4770 (1578) -> 1749 (726) | 72 -> 80 | 28 -> 5 | 21.6 -> 4.0 s | 24835 -> 26255 | 92 -> 90 | 0 |
| night 0x54 | 19 (8) -> 6 (9) | 5428 (2289) -> 13 (22) | 45 -> 7 | 3 -> 2 | 3.9 -> 0.7 s | 22312 -> 24432 | 55 -> 54 | 0 |
| Dragon Road 0x18 | 9 (2) -> 1 (2) | 403 (206) -> 155 (18) | 8 -> 13 | 2 -> 3 | 1.1 -> 0.2 s | 10671 -> 8161 | 92 -> 90 | 0 |
| night 0x3C | 12 (5) -> 5 (7) | 65 (32) -> 5 (25) | 9 -> 4 | 2 -> 2 | 2.8 -> 1.2 s | 20638 -> 15685 | 92 -> 90 | 0 |
| tutorial | 22 (3) -> 9 (0) | 156 (2) -> 113 (0) | 11 -> 7 | 3 -> 0 | 2.9 -> 1.1 s | 7157 -> 8347 | 92 -> 90 | 0 |

0x4E varies between runs of one build. What is left in its updates over 200 ms is mostly not code paging (25.4 s in all, 4.0 s of it
code). KOS low-water: 1.2 KiB of the 2 is iop_dm (hw-sys).

**Load freeze and scenes (2026-12-23).** The order of the table above (2e2bff317) made the load freeze before `cold: play start` longer and Chip's talk
scene slower; the order of this round (scenes side by side, 29 code frames) takes both back. One run each; a7 and th8 on the laptop, th10 and
th15 on the Deck (emulated time, PROF=0). Copies = code page-ins of the freeze update, `slow:` line.

| last update before the play start | a7 (3673da8f7) | 2e2bff317 | now (th15) | HANG reports a7 / 2e2bff317 / now |
|---|---|---|---|---|
| night 0x3C | 6266 ms, 3177 | 8607 ms, 4844 | 3458 ms, 5 | 0 / 1 / 0 |
| night 0x54 | 7838 ms, 4595 | 9477 ms, 5380 | 3961 ms, 13 | 1 / 1 / 0 |
| night 0x4E | 9745 ms, 5769 | 10657 ms, 6094 | 4071 ms, 16 | 1 / 1 / 0 |
| Dragon Road 0x18 | - | 5298 ms, 1402 | 3909 ms, 5 | - / 0 / 0 |
| tutorial | - | 3565 ms, 1170 | 2432 ms, 4 | - / 0 / 0 |
| chain: Rooftop Run 0x12 | - | 5727 ms, 1190 | 4533 ms, 5 | - / 3 in the chain / 0 |
| chain: Arid Sands 0x1E | - | 3715 ms, 815 | 2858 ms, 5 | |
| chain: Cool Edge 0x0C | - | 7585 ms, 4766 | 2104 ms, 4 | |

What is left of a freeze is the drive (1.7-3.1 s) and work. In play, 2e2bff317 -> now: 0x4E code pages from disc 17 -> 6 and copies from VRAM 63 -> 36
per s; chain stages disc 5 / 8 / 6 -> 0 / 0 / 8, copies 2.3 / 2.5 / 1.0 -> 1.2 / 0.7 / 9.1 per s (1.0 / 0.7 / 7.8 ms per s). **Cool Edge got worse in
this run:** Sonic took the bobsleigh spring (`CSonicStateBobsleighSpring`), code no log had seen: 7 pages from the disc and ~160 copies in 4 s,
once. A block log of such a moment, or the run's serial as `--fault`, puts it in place. Chip talk 870 -> at most 13 copies/s (whole pad
22782 -> 231). Stage end to next load (forced by the pad): a `HANG` report before, none now.
Replay of a 0x4E log the order was not made from (but page faults of earlier runs of that pad were used), 29 frames: a7 order load 448 copies / 62 disc, play 9040 / 115; now 47 / 13 and 134 / 3. Replay of
Rooftop Run, Arid Sands, Cool Edge play, a7 order -> now: 4513 -> 10, 4978 -> 9, 630 -> 3 copies: these are the stages whose console photos showed 60 and
16-28 ms of code copies an update with the old order. **No console run of this order yet.**
Not run: the 14-stage sweep, story flow with results, bosses, water levels.

## hw-playcode (2026-12-23): code pages read from the disc in stage play
Bench discs (BENCH=1 PROF=0), Deck, Flycast with the GD-ROM latency model, one run each: emulator values, no console run, no ab.py pair.
Before = 44f06b435 (pc0b, 4 stages) and the 14-stage sweep of 15a; after = pc2b (4 stages) and pc3b (stopped after Dragon Road). Page-ins, updates
over 200 ms, their code page-in time and the worst update are of play from the countdown on; copies = code pages from VRAM over the stage. Load = `BENCH|` load s; freeze = last
`slow:` line before `cold: play start`.

| stage | code pages from disc | worst update ms | code page-in ms in updates > 200 ms | copies from VRAM | load s | freeze ms |
|---|---|---|---|---|---|---|
| Cool Edge day 0x0C | 17, 16 -> 4, 5 | 947, 1113 -> 605, 594 | 1862, 1840 -> 503, 634 | 2690, 2472 -> 324, 258 | 13.3, 15.0 -> 14.4, 14.6 | 1703, 3493 -> 2253, 2801 |
| Windmill Isle day 0x06 | 5, 1 -> 0, 0 | 850, 223 -> 130, 132 | 773, 150 -> 0, 0 | 215, 263 -> 166, 118 | 11.5, 12.0 -> 11.2, 11.3 | 263, 1938 -> 263, 1961 |
| Rooftop Run day 0x12 | 2 -> 1 | 280 -> 276 | 294 -> 147 | 131 -> 115 | 15.0 -> 14.7 | - |
| Dragon Road 0x18 | 1, 2 -> 0, 0 | 428, 580 -> 439, 652 | 158, 294 -> 0, 0 | 124, 137 -> 134, 164 | 14.9, 15.6 -> 14.2, 16.1 | - |
| night 0x4E | 2, 2 -> 0 | 733, 757 -> 756 | 290, 474 -> 0 | 193, 177 -> 242 | 15.6, 17.7 -> 18.2 | - |

**Final state (1748f489f, pc6b: Cool Edge, Windmill Isle, night 0x4E in this order; the chain differs, so load and freeze do not compare one to one):**

| stage | code pages from disc | worst update ms | code page-in ms in updates > 200 ms | copies from VRAM | load s | freeze ms |
|---|---|---|---|---|---|---|
| Cool Edge day 0x0C | 17, 16 -> 1 | 947, 1113 -> 302 | 1862, 1840 -> 135 | 2690, 2472 -> 192 | 13.3, 15.0 -> 13.0 | 1703, 3493 -> 2567 |
| Windmill Isle day 0x06 | 5, 1 -> 0 | 850, 223 -> 126 | 773, 150 -> 0 | 215, 263 -> 213 | 11.5, 12.0 -> 13.4 | 263, 1938 -> 1230 |
| night 0x4E | 2, 2 -> 0 | 733, 757 -> 762 | 290, 474 -> 0 | 193, 177 -> 181 | 15.6, 17.7 -> 17.5 | 2945, 3799 -> **5795** |

**The 5.8 s freeze of night 0x4E** needs the stages before it (Cool Edge, Windmill Isle: pc6b); the same code going straight there takes 3.7 s. Like for like (one disc each side, 0x4E first, then Dragon Road 0x18, Deck, GD-ROM latency
model, one run each, 44f06b435 -> ba2d7d86f):

| | freeze ms | drive ms, commands | file re-reads ms | first long update of the load ms | load s |
|---|---|---|---|---|---|
| 0x4E | 3452 -> 3679 | 2368, 22 -> 2577, 23 | 0 -> 0 | - | 15.5 -> 15.5 |
| 0x18 after it | 3944 -> 4771 | 2147, 15 -> 2904, 20 | 741 -> 1719 | 6835 -> 5730 | 21.0 -> 19.9 (serial times) |

The reads of that update (ADXFTRACE=1): at 0x4E 20 of them are pages of the enemy overlay `BIN/ENM_NIGH.SH4`, on both sides, 13 pages, 7 of them read twice within the update
(probably because l2_due gives an overlay page no rank in a load, so L2 refuses or drops it first); two are the jingle, one (new) a page of the next tier, 131 ms. At 0x18: dropped file pages
of the heap, enemy overlay pages and music refills in turn, a seek each; more file pages were refused by a full L2 in the new run (21 against 11 since boot). No read-ahead ran in a load. **Open:** keep the
overlay pages of the running load in L2 (about 1 s of the 0x4E freeze). 

What is left in the worst updates of Dragon Road and night 0x4E is file pages read again (no code). Load times of one build vary by 1-2 s between
runs: no change shown either way. A first order (pc1b) that placed the whole rare tier by address made the load 1.5-2.9 s longer (its listed
front is boot and load code) and night 0x4E re-read twice as many file pages when next-tier code went before them in L2: both taken back.
Cool Edge: the 4 pages left in pc2b and pc3b were first uses of the bobsleigh take-on (now in the next tier). pc5b then read 3 next-tier pages again:
file pages of the load held 30 of 32 slots, hence their rank in l2_due.
Its route was in the input of the order: Cool Edge measures the fix, not how well unseen stages do (docs/MEMORY_FIT.md 20.8 has the held-out count).

## hw-l2night: code pages of a night fight (2026-12-23)
Cache simulator, night 0x4E, `updrun.sh`, window `bench:run_start@1850;updates=20`, NOSTATS, base = hw-playcode ba2d7d86f. The two runs never hold the same random state
(ab.py finds no pair), but the same fight goes on (MsgGetPosition 3.95 / 4.05 calls per update): means.

| | base | hw-l2night |
|---|---|---|
| elapsed ms/update | 301.9 | 284.4 |
| l2_get + l2_write ms | 13.12 + 1.21 | 0 + 0 |
| copies out of VRAM per update | 7.7 | 0 |
| uncached stall ms | 3.0 | 1.0 |
| 64 KiB code pages run (in every update) | 27 (27) | 21 (15) |

(hw-sean's figure of 23.6 ms was measured on hw-lit, without the `next` tier: there every page also had to be written to VRAM again.)
Controls: Dragon Road `@700;updates=60` busy +0.10 +- 0.53 ms (51 of 51 pairs). `@300;updates=60`, just after the play start: mean +11.5 +- 7.3, median +0.94 +- 4.4
(55 pairs); the difference is file pages read back from L2 and the compressed store (lz_seg_sh4, l2_get, fhash_ab) in the first 15 updates of the new run; code page-ins of
that play fell from 18 to 12. One run each: not shown to be chance. Night 0x3C `@1850` (no fight on that route): median 85.4 -> 86.0 ms, no pairs.
Stats build: night 0x4E (3900 fields), Dragon Road, night 0x3C RESULT PASS, no PVR-GUARD, FAULT or MISSING; `play pages` of 0x4E at most 5 for any page (base: 53).

### Second round: every night stage (hw-l2night f813b3a06 against hw-c16 843787c2e, both NOSTATS, cache simulator with latencies, `updates=20` / DR 60)
| scene | hw-c16 elapsed (busy) | hw-l2night | page copies ms (l2_copy_sum + l2_write) | compared |
|---|---|---|---|---|
| night 0x37 fight, mission 60 `@900` | 276.1 (259.5) | 125.9 (125.9) | 61.6 + 36.6 -> 0 + 0 | means, no equal states |
| night 0x4E fight, z4e `@1850` | 153.5 (142.9) | 149.3 (146.1) | 3.3 + 1.3 -> 0 + 0 | means, no equal states |
| Dragon Road `@300`, disc latency model on | 89.7 | 91.6 | | +1.86 +- 3.98, median +0.26 +- 1.10, 56 of 56 pairs |
| Dragon Road `@300`, off | 82.1 | 81.8 | | -0.30 +- 0.31, median -0.38 +- 0.23, 58 of 58 pairs |

The +11.5 +- 7.3 ms at `@300` of the first round does not come back.
In the 0x4E window the game thread went from 129.4 to 126.6 ms; the ANON evictor ran 5.4 ms per update in the new window and 0.1 in the base window. Its work comes in
bursts in this fight (0-33 stores/s in the stats run), so one window each does not show whether the total fell.
f813b3a06 pins two hot pages of ENM_NIGH; the build before it pinned three (0x37 fight 129.3, 0x4E fight 141.8 ms).
Pages (.cold) run in every update, the same logs on the layout before (22b86ca50) and after; these logs are the input of the order, so this is no independent test:
0x30 31 -> 13, 0x37 36 -> 13, 0x3C 27 -> 13, 0x43 23 -> 11, 0x48 32 -> 14, 0x4F 32 -> 13; Dragon Road 12 -> 12, Cool Edge 13 -> 13, tutorial 13 -> 12.
Stats build of f813b3a06: night 0x4E, Dragon Road, night 0x3C and mission 60 RESULT PASS; the chain of missions 36, 73, 61, 80, 99, 98 ran its first five units, the sixth was not waited for; no PVR-GUARD, FAULT, FATAL or MISSING, no bad page sum.
Open: outside a fight, mission 98 (0x54) still sends 10 pages round (31, 49, 55, 58, 9, 23, 7, 32, 19, 64: 33-74 page-ins each in ~9.5 s of play) and mission 61 (0x36)
eight (30-60 each): stage objects no input held. Names: the `cold: pl` lines in MAINSTORAGE/dcport/l2night-lists/v2/rg_g6_cold.gz.
## hw-l2all: one code order for all stages, and a screen capture that takes only the slots it needs (2026-12-23)
Cache simulator with latencies and the disc model, stats builds. Base = hw-l2night on 0be45876f, "bosses" = fd433f369 + 17f6a925e. A fight never goes the same way
twice (ab.py finds no pair), so: whole plays of 1800 fields, compared over equal numbers of game updates since the play start; vertices per update beside it.

| boss (mission) | ms per update | copies out of VRAM per update | vertices per update |
|---|---|---|---|
| 105 (stg125, night), updates 0-302 | 92.1 -> 74.5 | 17.9 -> 0.2 | 18972 -> 18927 |
| 102 (stg035, day), updates 0-232 | 133.8 -> 98.0 | 32.3 -> 0.7 | 13574 -> 14909 |
| 102 with an order made without the logs of 101, 102 and 106 (064f71139, without the VRAM fix), updates 0-232 | 133.8 -> 100.3 | 32.3 -> 0.8 | 13574 -> 14682 |
| 103 (stg065, day), updates 0-232 | 132.7 -> 126.0 | 37.9 -> 6.9 | 20209 -> 27001 |
| 103, the quarter with like scenes (updates 116-174) | 146.5 -> 128.0 | 38.5 -> 3.9 | 28524 -> 30017 |

The new fight of mission 103 stood in fuller scenes, so its mean says little. The update counts are read from a line every ~150 fields: quarters are good to a few ms.
Windows of 10 updates in the base: l2_copy_sum 61.6 of 138.5 ms (103), 56.1 + l2_write 19.2 of 193.5 (102), 26.8 of 106.8 (105).
Dragon Road `@300;updates=60`: busy mean +1.08 +- 1.44, median +0.08 +- 0.88 ms (45 of 53 pairs).
No FAULT, MISSING or PVR-GUARD, no bad copy.

**The branch head** (b126d60b6: order with missions 9, 61, 98 and the seldom code, hw-c17 merged; the figures hold hw-c17's work too, one run each):

| play, equal numbers of updates | base | 17f6a925e | head | copies per update, base -> head |
|---|---|---|---|---|
| boss 103, updates 0-232 | 132.7 | 126.0 | 123.8 | 37.9 -> 5.4 |
| boss 102, updates 0-232 | 133.8 | 98.0 | 104.2 | 32.3 -> 0.6 |
| boss 105, updates 0-269 | 92.4 | 74.5 | 79.2 | 17.5 -> 0.1 |
| mission 98, updates 0-147 | 72.7 | | 61.1 | 1.4 -> 0.2 |
| mission 9, updates 0-172 | 62.7 | | 61.8 | 8.6 -> 0.6 |
| mission 61, updates 0-71 | 78.1 | | 79.3 | 0.3 -> 0.4 |

Code pages from the disc in these three missions: 16 -> 0. Dragon Road against 17f6a925e: median -5.0 +- 3.1 ms (50 pairs of equal random state, --state: the
renderers differ), most likely hw-c17's.
Corrected 2026-12-24: the 5-6 ms that bosses 102 and 105 seemed to take more on the head than on 17f6a925e are the spread between runs; no change is at fault. The same code
(17f6a925e) run twice with the same pad (103, 102, 105): 105 77.6 and 80.6 ms (updates 0-335), 102 110.5 and 118.3 (0-261); hw-c17 8576bd38a with the head's order: 80.6 and 110-117.
One run per build cannot show less than about 8 ms on 102 and 4 ms on 105 by whole plays; compare equal random states (ab.py --state) instead. Windows of 100 updates, pad 105, 102:

| ab.py --state, busy ms per update, median | 105 | 102 |
|---|---|---|
| 17f6a925e -> hw-c17 8576bd38a with 17f6a925e's order | -3.78 +- 0.89 (92 pairs) | -2.00 +- 0.88 (93) |
| that -> the same code with the head's order (b126d60b6) | -0.79 +- 0.63 (98) | -0.42 +- 1.03 (95) |

In both the D-cache stall falls (-2.7 / -2.6 ms) and the latency grows (+2.2 / +1.1). send_range takes 1.5-2.2 ms more (direct draw), and what it replaces falls by more.
In mission 102
both screen capture buffers (1.2 MiB) stay in VRAM in the head's run, one in the run of 17f6a925e: 22 victim slots instead of 32.

**Late boss phases** (2026-12-24, order e1a089584). The logs behind the order held 20-28 s of each boss; the bosses' later phases ran code no log had. Four more block logs,
all nine bosses over 2400 fields (102+103, 105+101, 104+106, 107-109), added to the order and to dc_overlay_hot.txt. hw-c17 8576bd38a before / the same code with the new order, one run
each, 2400 play fields (updates over 200 ms; page-ins = their code page share):

| boss | longest update ms | code page-ins ms | code pages from disc | copies | ms/update, last quarter of equal updates |
|---|---|---|---|---|---|
| 102 | 1809 -> 822 | 2756 -> 503 | 5 -> 0 | 1312 -> 522 | 233.7 -> 189.5 |
| 103 | 1422 -> 318 | 3141 -> 436 | 13 -> 2 | 2852 -> 560 | 177.8 -> 142.3 |
| 105 | 576 -> 341 | 1429 -> 172 | 7 -> 0 | 763 -> 650 | 127.8 -> 117.2 |
| 101 | 701 -> 1192 | 1320 -> 9 | 4 -> 0 | 803 -> 495 | 108.3 -> 87.3 |

The 1192 ms in 101 are pages of loaded files read again (file re-reads 1113 ms), not code: stage 0x0A was in no list of file_order.txt; it is now (15 stages, 1521b8e30).
Fights do not repeat the same state, so the ms columns hold the spread between runs too; the page counts are the measure. Replay over all nine (copies / disc pages): 5366 / 178 -> 2251 / 37;
102 and 103 on an order made without their own new log: 2601 / 57 -> 2051 / 34, so most of the gain needs the log of the phase itself. The older logs' plays pay up to 5 copies/s more
(mission 90: 5.7 -> 11.0).
Dragon Road, same two builds: no regression seen, no gain proven (29 pairs with equal vertices: median -4.7 ms, 95 % -11.3..-1.7, but the issue time differs too, so the work was not the
same; copies in play 0.2 per update in both). Its load copies more code (451 against 102 ms) in the same total time (6.09 / 6.08 s).
Branch head 1521b8e30 (hw-c17 dd73bd695 + this order + the file list), 105 and 101 again: longest update 312 / 498 ms, file re-reads in 101 1113 -> 156 ms. 101 got further into its fight than
in the log and asked for 4 more code pages from the disc (200-500 ms each): open, needs a log of that phase.

**Replay of the block logs** (tests/mem/coldreplay.py, 12 victim slots, copies/s; final order; "left out" = the order made without that stage's log):

| stage | base | in the logs | left out |
|---|---|---|---|
| mission 102 / 101 | 262 / 176 | 4.7 / 3.5 | 6.7 / 5.1 |
| mission 105 | 135 | 0.2 | 17 |
| mission 9 | 126 | 17 | 35 |
| mission 91 (7 s) | 107 | 6.9 | 97 |
| missions 103 / 107 / 106 / 104 | 67 / 52 / 43 / 42 | 3.2 / 0.8 / 2.0 / 5.8 | 3.4 / 28 / 3.3 / 23 |
| missions 98 / 109 / 108 / 90 / 61 | 34 / 23 / 23 / 9 / 7 | 3.5 / 1.7 / 1.4 / 6.9 / 6.9 | 9.5 / 22 / 8.2 / 10 / 13 |
| mean of the 14 | 79 | 4.6 | 20 |

## Packet walk, draw state, streamed list (hw-walk 8a2dc8bfd on hw-strip2 + hw-uplid; PROF=1 NOSTATS=1, console cost model, frame skip off, busy ms per update)
| scene | base 05ffb4e61 | hw-walk | change | compared |
|---|---|---|---|---|
| Dragon Road, run | 114.3 | 96.3 | -17.0 +- 0.7 | 282 pairs of equal game state, median; mean -15.3 +- 2.1 |
| tutorial 0x06, run | 95.8 | 81.9 | -13.5 +- 0.5 | 141 pairs, median |
| night 0x3C, run | 99.4 | 82.9 | -16.1 +- 3.1 | states never equal: medians of 149 updates, not paired; means 98.5 -> 82.5 |

The change holds hw-strip2 788b608b6 and b42043b91 too, merged after the base. The three steps alone (0363e6d9f): Dragon Road -10.1 +- 0.8 (288 pairs), night
-9.3 +- 3.7 (not paired); tutorial not measured apart. By function there, Dragon Road / night: streamed list (strm_send, ta_shift, ta_opb_est) 6.2 -> 2.7 /
2.4 -> 0.5, VIF1 and GIF walk with init and constants 9.6 -> 7.5 / 11.8 -> 9.1, state build and list_ready 3.3 -> 2.2 / 4.9 -> 2.9, uploads unchanged (5.2 -> 5.5 / 7.5 -> 7.4).
The emulator was ended by its 1400 MiB memory limit after the tutorial's window was written, in both builds: the pad's end was not reached.
Memory: KOS low-water 96 -> 95 KiB. pvrtest_strm PASS (25 cases). Not run on a console.
More entries reach the TA, since strips that draw nothing are left in where the scene fits: Dragon Road 11,679 -> 14,687 an update, tutorial +1,383. By the console
calibration (0.3 us an entry) that is about 0.9 / 0.4 ms of TA wait, which busy ms leave out.
Largest rest of this part, Dragon Road / night (w6 profile): uploads 5.3 / 7.3 (gs_pvr_upl_run 2.1 / 2.5), ta_send_list 2.3 / 2.0, strm_send 1.7 / 0.1, build_state 1.4 / 1.9, dma_chain1 1.3 / 1.5.

## Lit and environment strips (hw-lit 9a8e61b05 against hw-uplid2 44b08a12b; PROF=1 NOSTATS=1, console cost model, frame skip off, ms per update)
| scene | base busy | hw-lit busy | busy, median | game thread, median | compared |
|---|---|---|---|---|---|
| Dragon Road, whole window | 96.1 | 82.3 | -13.1 +- 0.5 | -11.9 +- 0.1 | 261 pairs of the same random state (ab.py --near 3) |
| of it the run, over 15,000 vertices | 123.7 | 102.8 | -14.9 +- 3.8 | -12.6 +- 3.2 | 42 pairs |
| tutorial, run | 68.0 | 66.4 | -1.6 +- 0.5 | -1.3 +- 0.4 | 99 pairs, none bit-equal |
| night 0x3C, run | 88.5 | 86.4 | -2.1 | -1.4 | medians of 148 updates, no pairs |

Two causes. The strips: issue and latency, which the placement of code cannot change: Dragon Road -7.0, tutorial +0.2, night +0.2. The rest is caches,
from the regenerated text_order.txt; the base would gain part of that from a new order too (not measured).
The strips with the old order: Dragon Road -7.3 +- 0.5 (260 pairs), tutorial +2.0 +- 0.4, night +3.4 (medians): dma_chain1 had moved onto dc_vu1_vif1_run's cache lines.
So run order_text.py after a merge of this branch; its new sizes shift the functions behind them.
Memory: .text +2,944, .bss +1,504 bytes before the new order; KOS low-water 77 -> 79 KiB. Models -1.6 MB unpacked, ONEPS2.AFS -1.3 MB. Not run on a console.

## Lit strips on the packet walk (hw-lit b768d50d0 against hw-c16 de0042ae3; PROF=1 NOSTATS=1, console cost model, frame skip off, busy ms per update)
| scene | hw-c16 | hw-lit | paired median | of it issue + latency | compared |
|---|---|---|---|---|---|
| Dragon Road, whole window | 102.7 | 84.9 | -16.4 +- 0.7 | -7.5 | 202 pairs (35 bit-equal) |
| tutorial 0x06, run | 65.1 | 61.9 | -2.4 +- 0.5 | +0.7 | 78 pairs, none bit-equal |
| night 0x3C, run | 80.1 | 74.8 | -4.1 +- 1.3 | +0.3 | 29 pairs, 3 bit-equal |
| Cool Edge 0x0C, run (the order was not made from it) | 72.6 | 60.4 | -2.2 +- 0.5 | +0.1 | 40 pairs, 37 bit-equal, all from the light part of the window (41.6 ms); the medians compare unequal states |

Columns 2 and 3 are medians of each window. hw-lit has the text_order.txt made from the merged code, hw-c16 its own: outside Dragon Road the gain is caches, that is the order.
Picture, Dragon Road at equal state, strips on against off on one disc (sd_rn words set to 0 at action_time 848 and 988): 700 (both on) 0 pixels differ; 860 and 1000: 38-43 pixels
at far edges, at 860 also the last column (x = 639); the perf line differs by its own numbers. One of six shots at 1000 fell into another update.
Stats build: vis_chip_tut, Dragon Road, night PASS; PVR-GUARD, FAULT, HANG, strips ended for no room, PVR memory refusals all 0. Night: 8,387 strip runs ended by state and
18,942 by rows, 400 by the near plane (the kernels draw those; hw-strip2 had such counts too), Dragon Road 12 near. Not run on a console.

## Game code natives (hw-game 3125251a8 against hw-strip2 b42043b91; PROF=1 NOSTATS=1, console cost model, frame skip off, busy ms per update)
| scene | hw-strip2 | hw-game | change (median) | mean | compared |
|---|---|---|---|---|---|
| Dragon Road, run | 100.7 (mean) | 95.7 (mean) | -3.86 +- 0.29 (game thread -3.48 +- 0.18) | -4.94 +- 1.17 | 294 pairs of equal game state, 172 of them with bit-equal vertices |
| night 0x3C, run | 96.9 | 91.8 | -5.11 +- 0.97 | -5.4 | medians, not paired |
| tutorial, run | 69.4 | 65.5 | -4.11 +- 0.48 (game thread -3.86 +- 0.37) | -3.7 | 101 of 143 pairs of equal game state at shift -5 (70 and 66 beside it), vertices never bit-equal |

By cause in Dragon Road (median): issue -1.2, latency -0.5, I-cache -0.8, D-cache -1.3. Before the new text_order.txt (be5ee776e and earlier) the natives alone gave
-2.8 +- 0.2 (Dragon Road) and -1.6 +- 0.7 (night, mean -2.7) against 788b608b6: they moved the hot functions onto each other's cache lines.
Functions (Dragon Road, self ms): texture-swap list 0.63 -> 0.09, CSD tint / walk / cast draw 1.50 -> 0.32, memcpy entry 0.58 -> 0.37, Matrix4_Multiply 0.74 -> 0.47,
CSD memo free scans 0.23 -> 0.06; night: wavelet decode and transform 1.10 -> 0.03. Split of the game code: docs/HOT_GAME_FUNCS.md.
Memory: KOS low water 95 -> 93 KiB. Flycast itself grows past 1400 MiB in the tutorial pad (field ~8800, any build): FLYCAST_MEM=2000 for that run.
Not in these numbers: the shortcuts of the task walk, the displayer walk and the ray filter, which never ran on this disc (next section).
Not run on a console.

## Walk shortcuts live, new function order (hw-game a058afb70 on hw-c16 de0042ae3; PROF=1 NOSTATS=1, console cost model, frame skip off, busy ms per update)
| scene | hw-c16 | natives, shortcuts live (53497e8ec tree, old order) | + new text_order.txt (a058afb70) | compared |
|---|---|---|---|---|
| Dragon Road, run | 106.6 (mean) | -4.49 +- 0.30 (game thread -3.62 +- 0.10) | **-12.76 +- 0.43** (game thread -10.92 +- 0.16); mean 92.0 | medians of 292 / 288 pairs of equal game state |
| night 0x3C, run | 80.1 (median) | -4.90 +- 0.55 | **-11.97 +- 0.52**; median 68.2 | medians of 149 updates, not paired (no equal states) |
| tutorial, run | 66.3 (mean) | -4.59 +- 0.61 | **-8.53 +- 0.63**; mean 57.7 | medians of 102 / 102 pairs of equal state, shift -6 / -7 (71 beside it) |

About two thirds of the gain (Dragon Road -8.45 +- 0.35, build against build) is the function order, not game code: hw-c16 was linked with an order file older
than hw-walk, so a new order on hw-c16 alone would have gained part of it too (not measured). The order was searched on 3 updates of each of these
same scenes; other stages were not measured.
Calls an update, Dragon Road / night / tutorial: func_001F7B00 633 / 460 / 240 -> 0.1 / 0 / 0, func_000D51A0 130 / 102 / 65 -> 0, DisplayerBase_vfunc01
205 / 213 / 104 -> 0, func_001F3360 (ray filter thunk) 142 / 328 / 155 -> 0. The gain of the shortcuts alone was not measured apart.
Memory: KOS low water 81 -> 78 KiB. Default dev build (PROF=0) pads Dragon Road, night 0x3C, tutorial: PASS, no PVR-GUARD, FAULT or HANG. Not run on a console.

## File pages before load code and the next tier in L2 (hw-fkrank; BENCH=1 PROF=0, drive model on, frame skip off): mixed, not merged
Two disc orders per side, one run each (the emulator is deterministic: the same disc again gives the same figures). Sample 1 on hw-c16 859a18670 (stages 0x4E, 0x18, trace lines in),
sample 2 on 106d1decc (0x18, 0x48, 0x4E). Re-reads, drive and worst are ms in the 30 s of play; re-reads and drive only from updates over 200 ms.
| stage | sample | average update | re-reads | drive | worst update | code pages from the disc |
|---|---|---|---|---|---|---|
| night 0x4E | 1 | 154 -> 152 | 1653 -> 1366 | 1730 -> 1931 | 740 -> 713 | 0 -> 0 |
| night 0x4E | 2 | 132 -> 125 | 1764 -> 1173 | 1795 -> 1155 | 775 -> 689 | 0 -> 0 |
| Dragon Road 0x18 | 1 | 91 -> 90 | 1395 -> 824 | 1303 -> 778 | 1001 -> 467 | 0 -> 0 |
| Dragon Road 0x18 | 2 | **85 -> 88** | **1226 -> 1535** | **1106 -> 1715** | 382 -> 433 | **0 -> 1** (page 22, next tier) |
| night 0x48 | 2 | 44 -> 44 | 358 -> 173 | 339 -> 166 | 222 -> 209 | 0 -> 0 |

The page lost in Dragon Road is one the second rule (FK_MANY: after 4 file pages asked for, the load's file pages before the next tier) ranks lower. The first rule alone (l2_phase: periods
cleared at a load and at a play start) was not measured apart. Both rows are the version before the review: there a first miss already ranked as asked for, which costs the
next tier its slots too (MEMORY_FIT.md 20.8); the corrected version is host tested only. 0 PVR-GUARD, FAULT, HANG. Not run on a console.

## Function order for hw-c17 (hw-order-d17 4b4fcf705 on 4b0f4e0f0; PROF=1 NOSTATS=1, console cost model, frame skip off, busy ms per update)
| scene | old order (median) | new order (median) | change, median | change, mean | pairs of equal game state |
|---|---|---|---|---|---|
| Dragon Road, run | 67.6 | 63.7 | **-3.28 +- 0.38** (I-cache -2.50, D-cache -1.09) | -3.16 +- 2.06 | 294, shift 4 |
| night 0x3C, run | 52.3 | 49.3 | **-3.06 +- 0.26** (I-cache -2.19, D-cache -0.99) | -1.41 +- 0.59 (other threads +1.14) | 146, shift -2 |
| tutorial, run | 45.8 | 42.1 | **-3.14 +- 0.40** (I-cache -1.98, D-cache -0.97) | -4.16 +- 0.64 | 118, shift 2 |

One run per side, searched on these same scenes; one search, no second pass. Simulator, all windows, relinked program: 1,134,135 -> 910,599 instruction misses, D cost
1,229,508 -> 1,154,474. cold_head_check: page 21.39 of 22 (39 KiB free). 0 PVR-GUARD, FAULT, HANG. Not run on a console.

## Function order for the console disc tree (hw-order-d16 on hw-c16 45c730a86; PROF=1 NOSTATS=1, console cost model, frame skip off, busy ms per update)
| scene | old order (median) | new order (median) | change | compared |
|---|---|---|---|---|
| Dragon Road, run | 74.9 | 72.0 | **-4.17 +- 1.27** (mean -3.40 +- 1.78; I-cache -2.84, D-cache -2.27) | median of 285 pairs of equal game state, shift 13 |
| night 0x3C, run | 61.4 | 55.6 | **-5.61 +- 0.44** (I-cache -2.68, D-cache -2.65) | median of 58 pairs of equal state |
| tutorial, run | 52.2 | 48.2 | **-4.0** | medians of 148 updates, not paired (no equal states) |

One run per side, searched on these same scenes. Simulator, all windows: 1,142,452 -> 945,412 instruction misses. The second search (step 5) took I misses + D cost of the
relinked program from 2,361,366 to 2,295,020 (-2.8 %), about 1 ms of a Dragon Road update by the share of cache misses in it (estimate). cold_head_check: page 20.64 of 22.
0 PVR-GUARD, FAULT, HANG. Not run on a console.

## Function order of the merged tree (hw-order-c16 on hw-c16 843787c2e; PROF=1 NOSTATS=1, console cost model, frame skip off, busy ms per update)
| scene | old order (median) | new order (median) | change | compared |
|---|---|---|---|---|
| Dragon Road, run | 84.6 | 79.9 | **-4.81 +- 0.39** (I-cache -2.59, D-cache -2.18) | median of 294 pairs of equal game state |
| night 0x3C, run | 74.8 | 69.1 | **-5.7** | medians of 148 updates, not paired (no equal states) |
| tutorial, run | 60.7 | 57.3 | **-3.58 +- 0.61** (I-cache -1.83, D-cache -1.53) | median of 114 pairs of equal state |

One run per side; the order was searched on these same three scenes, other stages were not measured. In the simulator all windows together have 1,317,120 -> 1,112,310
instruction misses. cold_head_check passes (page 20.35 of 22), no PVR-GUARD, FAULT or HANG. Repeat after a merge: `tools/prof/reorder.sh TAG` (docs/SH4_PERF.md). Not run on a console.

## Skinned environment-map layer (hw-sean against hw-lit f6a66e8df; NOSTATS=1, cache simulator, console cost model, frame skip off, ms per update)
Night 0x4E (Jungle Joyride), the battle: 20 updates from 1300 fields after bench:run_start (updates 4992-5011 / 5007-5026: other game states, ab.py finds no pairs, so medians).
| | base | new |
|---|---|---|
| elapsed, median | 252 | 186 |
| busy, mean | 244.9 | 181.6 |
| the same without l2_get / l2_write (dc_cold.c) | 242.7 | 158.0 |
| 404d6534 + 641dc91d, translated | 54.4 | 0.1 |
| gif_stream_full, build_state, memcpy, dc_vu1_run, pf_*, vertex_kick | 26.6 | 7.0 |

From update 5009 on both builds page code between RAM and the VRAM store (l2_get + l2_write, 23.6 ms per update in the new window, which holds 18 such updates; the base's holds 3).
Left there: 755c86fc (silhouettes, untextured) 7.4, near_batch 4.5. Before the battle the stage never runs these programs. Dragon Road (control, does not run them):
-3.2 +- 2.4 busy, median of 55 pairs, with the build whose new path was still refused; code placement, not a gain of this change. Not run on a console.

## hw-rays (2026-12-23): the update that ends a stage; HUD half rate
Bench disc (BENCH=1 PROF=0, stages 0x12 -> 0x18 -> 0x48 -> 0x54, stage end forced by the pad), Flycast with the GD-ROM latency model, one run each: emulator
values. Not on a console: the "5.7 s update at the end of a stage" is an emulator figure too (docs/MEMORY_FIT.md), no console photo shows one.
Before = 4e5a2b446 (hrbase), overlay = 41209981c (hrA: overlay kept, no AD disc read), all = 4da9b7c63 (hrB: also the pages read first). hrA ran on the laptop, the others on the Deck.

| stage end | update that ends it, ms (before / overlay / all) | its drive time, ms | overlay commands | all updates of 1 s or more up to the next stage, ms (before -> all) |
|---|---|---|---|---|
| 0x12 -> 0x18 (day, same overlay) | 3748 / 3162 / 3054 | 3130 / 2788 / 2590 | 41 / 6 / 5 | 8930 -> 6912 |
| 0x18 -> 0x48 (day to night) | 4452 / 4212 / 3037 | 3776 / 3633 / 2361 | 45 / 14 / 14 | 9746 -> 8057 |
| 0x48 -> 0x54 (night, same overlay) | 3081 / 1947 / 2126 | 2717 / 1651 / 1626 | 45 / 4 / 6 | 4649 -> 3686 |

Load s of the four stages: 14.6, 16.0, 18.4, 14.0 -> 14.3, 14.7, 17.6, 13.0. No PVR-GUARD, FAULT, HANG or checksum line.
What is left is drive time: first uses of code pages L2 had no room for (3-5 of 17 were read ahead), the music stream, the overlay file itself.
Ray casts and collision after the filter fix (profiles of hgw3, Dragon Road / night 0x3C / tutorial, ms per update): all physics 6.4 / 3.6 / 7.8, ray casts
together 1.4 / 0.9 / 1.6, sweep and prune 1.2 / 0.3 / 1.2; largest single function castRay 0x611EC0 0.60 / 0.43 / 0.54. No single saving of 2 ms: not pursued.

HUD half rate back on (dc_gamecut.c; it had not run since 257d847e8, 2026-12-20). Dragon Road run, PROF=1 NOSTATS=1, console cost model, 300 updates, same tree
without / with the fix, ab.py --state, 293 pairs of equal state: game thread -0.98 +- 0.46 ms per update (mean), median -0.82 +- 0.42; busy 98.0 -> 97.4
(-0.60 +- 1.41 mean, median -0.60 +- 0.40). HUD updates in the window 300 -> 174 (the first 6 s after a HUD start run at full rate). Night and tutorial not measured.
Merged with hw-c16 843787c2e (a85e8abc5, default build, Deck): story_tutorial_clear_b.pad (7 stage ends through the result screen, longest update in that part of the run
1550 ms; no before run), Dragon Road and night 0x3C pads: PASS, no PVR-GUARD, FAULT or HANG. The bench chain was not repeated on the merged tree. No console run.
After the review (ecef84f9b; GD-ROM latency model, one run each, Deck, against hw-c16 843787c2e): the watchdog's limit in the teardown update is 60 s (printed with
`cold: stage left`). Stage ends, updates of 1 s or more: 0x1E -> 0x24 3403 + 2166 -> 3102 + 2200 ms, 0x24 -> 0x2A 2262 + 1972 -> 1765 + 2142. Two misses with respawn on 0x24:
play after the first respawn read 3 -> 1 code pages from the disc, 4 -> 4 file pages, no overlay page in either; no read-ahead while the miss is on screen.


## Off-target silhouette packets skipped whole; cut only what is in the drawn area (hw-sil 2026-12-23 on hw-strip3; PROF=1 NOSTATS=1, console cost model, frame skip off, busy ms per update)
| scene | skip off | skip on | median of equal states | issue + latency | I | D |
|---|---|---|---|---|---|---|
| night 0x3C, run | 70.53 | 68.43 | -2.40 +- 0.15 | -1.5 | -0.45 | -0.49 |
| tutorial 0x06, run | 57.92 | 55.05 | -2.58 +- 0.25 | -1.6 | -0.48 | -0.51 |

One ELF, the skip off by pokes to sd_rn; `ab.py --state`, 147 pairs each. Tutorial by function: nm_skin 0.78 -> 0.04, dc_vu1_vif1_run 0.75 -> 0.23, n_8a6fabee 0.51 -> 0, dc_vu1_run 0.34 -> 0.23.
Not in the table (against hw-strip3's profile of the same scenes): `near_batch` + `cut` 0x3C 1.67 -> 1.06, tutorial 3.68 -> 2.83.
Off-target silhouette strips skipped: tutorial run 77,300, 0x4E's battle 20,273. Both stats runs PASS, PVR-GUARD / FAULT / HANG 0.
Same picture: Dragon Road run, 12 shots at equal action time, skip on against off: 0 pixels differ outside the timing line and a hex panel that both runs show at times; 0x3C: 147 of 148 updates send bit-equal x y z.
Open: the game still builds and sends these packets (bone upload, list entries): leaving them out at func_0052CD10 / 0x0052CF60 / 0x00523060 would decide from the render state.

## Strips: orthographic, untextured, environment map without clip (hw-strip3 2026-12-23 against hw-c16 with hw-lit; PROF=1 NOSTATS=1, console cost model, frame skip off, busy ms per update)
| scene | before | after | issue + latency | I | D |
|---|---|---|---|---|---|
| night 0x3C, run | 74.75 | 70.19 | -2.8 | -0.6 | -1.1 |
| tutorial 0x06, run | 61.93 | 58.98 | -1.5 | -0.1 | -1.4 |

Medians of 148 updates each, no pair of updates in the same state; vertices per update 12,540 / 12,536 and 10,011 / 10,009; the old text_order.txt in both.
Night: about 20 orthographic c7a466da batches (414 vertices, the Werehog radar) and 10 untextured ones (159) an update went batch handler -> refusal -> GIF parser; dc_sd_p2_PIv 1.03 ms,
sd_c7a466da 0.43, ta_run 0.38, sd_iv_gif 0.23 are gone, pf_3_2_1_0_1_4_2 0.76 -> 0.21; dc_strip_run +0.48, zdep 0.19. Tutorial: vu1c_45920168 1.91 ms gone.
Stats build, vis_chip_tut and night 0x3C: PASS, PVR-GUARD / FAULT / HANG 0; strip runs ended by state 8,387 -> 0, by rows 18,942 -> 0, near plane 400 (skinned batches 51e3322a 280, 3c86d23c 120).
The silhouette programs 8a6fabee / ea11290f draw nothing: 72,800 of 72,800 batches (1,116,752 vertices, tutorial) and 46,550 of 46,550 (night) are off-target (alpha test NEVER; AFAIL FB_ONLY, which this backend does not draw), yet each
is still unpacked to VIF codes and VU memory; the rigid one, 755c86fc (translated, 7.3 ms an update in 0x4E's battle before hw-sean's build), the same: 16,940 of 16,940 vertices off-target in 0x4E.
Measured before the merge of hw-game, hw-pool, hw-sean; the merged tree: night 0x4E stats run PASS, guard / fault / hang 0, state 0, rows 0, near 20; not timed. Not run on a console.

## Character shadow pass not built (hw-sil2 2026-12-23 on hw-c16; PROF=1 NOSTATS=1, console cost model, frame skip off, busy ms per update)
func_00508660 with casters empties its list instead of building the shadow volumes (docs/PVR.md, Character shadows). One ELF, the pass on / off by a poke;
"on" already has hw-sil's packet skip, so this is what was left.
| scene | pass on | pass off | compared |
|---|---|---|---|
| Dragon Road, run | 86.03 (mean) | 83.35 (mean) | median **-0.97 +- 0.17**, game thread -0.97 +- 0.01; 296 of 296 pairs of equal game state at shift -2, 263 with bit-equal vertices (mean -2.68 +- 2.23: code paging) |
| night 0x3C, run | 68.07 (mean) | 67.10 (mean) | median **-0.93 +- 0.16**, game thread -0.87 +- 0.02; 147 of 148 pairs of equal game state with bit-equal vertices (switched at run_start) |
| night 0x4E, the battle | 167.9 (median) | 154.4 (median) | 40 updates each, no pairs; 9.7 of the 20 ms between the means is paging and code reads that differ between any two runs |

0x4E by function: vu1c_755c86fc (the rigid volumes) 1.23 -> 0, vif1_run 1.02 -> 0.64, dma_chain1 2.42 -> 2.09, dc_vu1_packet 1.23 -> 1.03, gs_gif_stream 1.41 -> 1.23; the rest of the drop is not
assigned. The packet buffers are allocated once at the stage start, so no memory is freed; the bytes the pass put in them were not measured. Text -10.6 KB, bss -0.4 KB.
Picture at one paused instant, pass on against off: 0 of 307,200 pixels differ (0x3C at action time 400 / 700 / 1000 / 1300, 0x4E at 500 / 1300 / 1700; perf text rows masked).
Merged tree 4cc0496b7 (default build): vis_chip_tut and night 0x4E pads PASS, PVR-GUARD / FAULT / HANG 0, passes skipped 104 and 263. Not run on a console.

## Texture swaps (hw-upload3 9310fdde6 on hw-c16 cd63c799f; PROF=1 NOSTATS=1, console cost model, frame skip off, busy ms per update)
| scene | base | hw-upload3 | change (median) | compared |
|---|---|---|---|---|
| Dragon Road, run | 85.2 | 84.1 | -2.60 +- 0.32 (game thread -2.92 +- 0.07); mean only -1.13 +- 0.71 | 294 pairs, bit-equal vertices |
| night 0x3C, run | 76.1 | 71.3 | -4.65 +- 0.19 (game thread -4.54 +- 0.06) | 57 pairs of equal game state, vertices not bit-equal |

Which uploads carry new bytes: next to none. Bench sweep of 14 stages (hw-pool sweep19): 373,428 texture uploads swapped with a copy already in VRAM, 48,264 over themselves, 964
loaded (0.2 %). The cost was the bookkeeping of the swap: per upload a search and a shift of the upload index, views out of and into two chains
and an index each, then the draw's look-up. Now a swap is one step in the index per packet; views stay on their upload (docs/PVR.md
"Upload sets"). Upload functions at night, by self time: 7.0 -> 3.9 ms (gs_pvr_upl_run 2.2 -> 1.3, view_get 0.95 -> 0.57, views / chains / index 2.1 -> 0.8,
run_diff 0.63 -> 0.46). Rest: gs_pvr_upl_run and the packet comparison read the packet itself (8 cache lines).
Dragon Road 6.2 -> 3.9 ms. That run's mean gained less than its median: more ANON paging (part restores 82 -> 160), 13-20 ms more in single updates.
Repeated on the merged tree (base b7568b879, hw-playcode + hw-c16; 295 pairs): f8b024185 -3.65 median, -3.59 mean (part restores 305 -> 781); 4f2b6e459 88.3 -> 83.1,
median -4.04 +- 0.32, mean -5.16 +- 1.27 (305 -> 262). Upload functions 7.2 -> 4.1 ms. The slow updates 4740-4781 did not come back in either.
Part restores scatter by themselves: base 82-305 over six runs (two builds, start shifted by some fields), 4f2b6e459 208-262 over four; the 781 is not explained.
Between the two commits: a packet was compared with the last sleeping set of its source only, and learned again where another one fitted. On the host the sets
moved and packets learned are the base's again; in the game the count did not change (999 / 1,019 learned in Dragon Road), so it is not what moved the paging.
Nearly every dc_vm_peek miss, base too, was "no room": see hw-peek below.
Memory: .bss -5.6 KB. Not run on a console.


## hw-rays (2026-12-23): the update that ends a stage; HUD half rate
Bench disc (BENCH=1 PROF=0, stages 0x12 -> 0x18 -> 0x48 -> 0x54, stage end forced by the pad), Flycast with the GD-ROM latency model, one run each: emulator
values. Not on a console: the "5.7 s update at the end of a stage" is an emulator figure too (docs/MEMORY_FIT.md), no console photo shows one.
Before = 4e5a2b446 (hrbase), overlay = 41209981c (hrA: overlay kept, no AD disc read), all = 4da9b7c63 (hrB: also the pages read first). hrA ran on the laptop, the others on the Deck.

| stage end | update that ends it, ms (before / overlay / all) | its drive time, ms | overlay commands | all updates of 1 s or more up to the next stage, ms (before -> all) |
|---|---|---|---|---|
| 0x12 -> 0x18 (day, same overlay) | 3748 / 3162 / 3054 | 3130 / 2788 / 2590 | 41 / 6 / 5 | 8930 -> 6912 |
| 0x18 -> 0x48 (day to night) | 4452 / 4212 / 3037 | 3776 / 3633 / 2361 | 45 / 14 / 14 | 9746 -> 8057 |
| 0x48 -> 0x54 (night, same overlay) | 3081 / 1947 / 2126 | 2717 / 1651 / 1626 | 45 / 4 / 6 | 4649 -> 3686 |

Load s of the four stages: 14.6, 16.0, 18.4, 14.0 -> 14.3, 14.7, 17.6, 13.0. No PVR-GUARD, FAULT, HANG or checksum line.
What is left is drive time: first uses of code pages L2 had no room for (3-5 of 17 were read ahead), the music stream, the overlay file itself.
Ray casts and collision after the filter fix (profiles of hgw3, Dragon Road / night 0x3C / tutorial, ms per update): all physics 6.4 / 3.6 / 7.8, ray casts
together 1.4 / 0.9 / 1.6, sweep and prune 1.2 / 0.3 / 1.2; largest single function castRay 0x611EC0 0.60 / 0.43 / 0.54. No single saving of 2 ms: not pursued.

HUD half rate back on (dc_gamecut.c; it had not run since 257d847e8, 2026-12-20). Dragon Road run, PROF=1 NOSTATS=1, console cost model, 300 updates, same tree
without / with the fix, ab.py --state, 293 pairs of equal state: game thread -0.98 +- 0.46 ms per update (mean), median -0.82 +- 0.42; busy 98.0 -> 97.4
(-0.60 +- 1.41 mean, median -0.60 +- 0.40). HUD updates in the window 300 -> 174 (the first 6 s after a HUD start run at full rate). Night and tutorial not measured.
Merged with hw-c16 843787c2e (a85e8abc5, default build, Deck): story_tutorial_clear_b.pad (7 stage ends through the result screen, longest update in that part of the run
1550 ms; no before run), Dragon Road and night 0x3C pads: PASS, no PVR-GUARD, FAULT or HANG. The bench chain was not repeated on the merged tree. No console run.
After the review (ecef84f9b; GD-ROM latency model, one run each, Deck, against hw-c16 843787c2e): the watchdog's limit in the teardown update is 60 s (printed with
`cold: stage left`). Stage ends, updates of 1 s or more: 0x1E -> 0x24 3403 + 2166 -> 3102 + 2200 ms, 0x24 -> 0x2A 2262 + 1972 -> 1765 + 2142. Two misses with respawn on 0x24:
play after the first respawn read 3 -> 1 code pages from the disc, 4 -> 4 file pages, no overlay page in either; no read-ahead while the miss is on screen.

Timing model, FPU stages corrected (2026-12-23; second plugin ~/src/flycast-cachesim-f3, in use from the final tree on; figures up to then are the old model's).
SH-4 core architecture manual (ADCS 7182230F) table 76: no. 186 FDIV.S holds stage F3 for 10 cycles and F1 for one at its end, no. 191 FSQRT.S 9 and one, no. 187
FLOAT FPUL,FRn F1 for 2; the old model stopped every FPU instruction for the 10 / 9 cycles and had no lock for FLOAT. The recorded instruction traces of hw-top's ht0
runs (2-3 updates a scene) through both models, i.e. the same instructions; ms an update at 200 MHz, issue + latency, old -> new: DR 49.33 -> 49.18, EGB 47.76 -> 47.81,
CHN 46.87 -> 46.82, TUT 32.35 -> 32.31. By function: dc_skin_p -0.03..-0.09, cut -0.02..-0.03, dc_strip_n / _f +0.04..+0.17 (two FLOATs a vertex). Not on a console yet:
the bench disc's line `fpu/10` (docs/HW_DIAG.md) tests the FDIV / FSQRT half.

Not taken: SH-4 assembly for the inner loop of tz_pass (ta_pass.h) and the tile box of ta_opb_est (pvr_ta.c), 204 bytes smaller together, output bit-equal
on the host and in Flycast. Dragon Road, both loops written over the old ones in one linked disc (same layout), simulator, 150 updates, ab.py --state, 146 pairs:
game thread +0.39 +-0.04 ms an update (median), no gain. tz_pass: latency -0.35 ms, wait for cache lines +0.52: the loop reads 16,000 lines an update at
about 18 cycles each, that is the memory's pace, not the code's. ta_opb_est: latency -0.03, issue +0.03. Less time there needs fewer lines read (depth and colour
bits gathered when the strip is written), not a faster loop. Other stages not measured.

## hw-peek (2026-12-23): snapshots of pages full of small leaves (dc_vm_peek)
Cause of the "no room" misses (a print at every miss, Dragon Road, night 0x3C, 0x4E; console cost model): not that a page's lines must fit in one piece (1 miss of
those looked at). A want set had 12 line ranges and closed the smallest gap when full. A page of small leaves and CLUTs then asked for 655 (night), 1244 (Dragon
Road, with all 576 lines of the pool free) and 1353 lines (0x4E), so it never had a snapshot, and every read after an eviction paged it in: a file page read again and
1-3 evictions, 5-21 ms. The Dragon Road page is read in 37 ranges, 170 lines.
Cost before, per update of the measured window: Dragon Road 0.5 ms (5-20 ms in the updates it hits; 34-38 of 677 ms in the updates over 150 ms), 0x4E 3.1 ms (most
of it one 124 ms miss; 186 of 12588 ms in those over 150 ms), night 0x3C nothing (9 misses, all in the load). So it is not what makes the updates of 700-1000 ms at the start of
the 0x4E fight.
Fix: a full want set goes on in unused sets (28-34 of 64 are used as first ones), no gaps; each part has its own run of pool lines; no more memory. A read that lies in one
range of a snapshot is the same short copy as one of a resident page (through peek_slow it took 0.57 ms an update in Dragon Road, 130 reads an update against 3).

| run (one each) | misses | "no room" | snapshot reads | pool lines, peak of 576 |
|---|---|---|---|---|
| Dragon Road, before (six runs with the old sets: 66-191 misses) | 66 | 62 | 969 | 570 |
| Dragon Road, whole sets | 7 | 0 | 39563 | 373 |
| 0x4E, before | 37 (25 SP) | 8 | 1565 | 451 |
| 0x4E, whole sets | 42 (32 SP) | 0 | 5290 | 466 |

SP misses (a part of the page is out) restore one 4 KiB part, 0.1-0.6 ms.
Gain, ab.py --state, Dragon Road, pairs of equal state, busy ms per update:
- Whole sets without the short copy, on e969c5dda (295 pairs): mean -1.14 +- 1.05, median +0.04 +- 0.18; updates over 100 ms 55 -> 43.
- Both parts, on 106d1decc (297 pairs): mean -2.18 +- 1.22, median -1.87 +- 0.52; updates over 100 ms 44 -> 38. About 1.7 ms of it is less D-cache time in the strip renderer
  (dc_strip_run, planes, rows, near_batch), code this change does not touch: placement, not a gain to count on. Paging and peeks: about -0.6 ms (l2_copy_sum -0.5, fhash_ab -0.3,
  peeks +0.12, decompression up).
0x4E: no equal states; mean 168 -> 158 ms on e969c5dda, but another run of the old code gave 237: not a measured gain.

## hw-logic (2026-12-23): sound + kernel layer and list walks, Dragon Road only
f18ff530f against 106d1decc, both PROF=0 NOSTATS=1, cache simulator, 150 updates from bench:run_start, one run each. Items: docs/HOT_GAME_FUNCS.md A-D.

| ab.py --state, 145 pairs, bit-equal vertices | ms per update |
|---|---|
| busy, median | -4.53 +- 0.27 (42.8 -> 38.3) |
| game thread / other threads, median | -2.82 +- 0.28 / -1.80 +- 0.22 |

**Do not count on -4.5.** By function (window sums, total -5.31):

| | base | new | |
|---|---|---|---|
| functions this work changes or no longer calls | 2.26 | 1.69 | **-0.56** |
| paging and decompression (l2_copy_sum, fhash_ab, zr_reclaim, lz_seg_sh4 ...) | 4.13 | 0.46 | -3.67: the base paged in this window, the new build did not; chance or placement, not this work |
| everything else | 37.28 | 36.20 | -1.08, spread over code not touched |

The -0.56 has no error of its own (one run each, sums not pairs). Estimate before the build: 0.8-1.1. 1ST_READ.BIN +1536 bytes.
Night and tutorial not timed. 0x61EFE0 (dc_gskfeat.c) came later and is not in these numbers.

### hw-prep2 (base 91ea60295): work at rest in the game walks, soft doubles, packet prefetches (2026-12-24)

Laptop cache model, NOSTATS, one run a side, ms per update, own functions (Dragon Road n0 / n5, Chun-nan night n0 / n3).

| Function | DR | CHNn | Change |
|---|---|---|---|
| func_00109E00 | -0.19 | -0.13 | walk skipped while no owner has a timer |
| func_0028C0A0 | -0.12 | -0.07 | the node's busy word before its cast (a miss) |
| softfp add / sub / mul / div | -0.10 | -0.09 | one SH-4 operation (RM = toward zero gives the truncated result) |
| func_00525A30, func_00537B60 | -0.06 | -0.06 | the next lines written are prefetched |
| sum | -0.48 | -0.35 | |

`ab.py --state` medians, Dragon Road, 510 equal states of 524 updates: game thread -0.31 +-0.03, busy -0.28 +-0.19, I-cache +0.09
(placement). Mean busy +0.75 +-0.79: page swaps fall on other updates; not shown to be a cost, not excluded either.
Tried and removed: a separate loop over tasks at rest in func_000E48A0 (0.43 -> 0.17 + 0.23, no gain).

## hw-ad (2026-12-24): second layers and destination alpha (3016272b9 against its base 478dced87)
A picture fix, not a speed-up. Dragon Road, cache model, one run each, 294 update pairs with bit-equal vertices, ms per update: game thread median +0.80 +- 0.04, busy +1.14 +- 0.14.
Of the busy median issue is +0.09, latency +0.04, I-cache +0.63, D-cache +0.36. 1ST_READ grew in `gs_pvr.c` (`build_state` +120 bytes), so the code behind it moved 224 bytes against the
order of `text_order.txt`; that this is the I-cache part is likely, not shown (the build before it, c374b14d0, moved otherwise: game thread +0.22). Regenerate the order after the merge.
PVR estimate (`pvr_fill`) of the 0x4E battle, both scenes of the dump at field 1450, not the same moment of play: 16.1 ms base, 15.9 ms new.
FIX 0x80 to the opaque list unless an Ad layer follows (2ef27955a against 3016272b9), Dragon Road, 295 pairs: game thread median +0.09 +- 0.02, busy +0.21 +- 0.26: no gain there, no such draw in Dragon Road
or Egg Base (3 TA dumps each).

## hw-near (2026-12-24): near-plane path, sphere planes, skinned normals (on hw-c17 4b0f4e0f0; PROF=1 NOSTATS=1, model core flycast-model-keep2, one run each)

Per update Dragon Road / Eggmanland: 120 / 150 batches and 2,630 / 3,420 vertices enter `near_batch`, `cut` gets 66 / 190 triangles, of which 54 / 170 cross the near plane; `planes` 151 / 140 calls.

| ms per update (cycles x 1.14) | DR before | after | EGB before | after |
|---|---|---|---|---|
| near_batch | 1.08 | 0.61 | 1.51 | 0.85 |
| dc_near_m | 0.67 | 0.56 | 0.86 | 0.74 |
| cut | 0.47 | 0.44 | 1.38 | 1.37 |
| planes + dc_near_p | 1.01 | 0.70 | 0.94 | 0.66 |
| inwin | 0.20 | 0.17 | 0.28 | 0.25 |
| dc_skin_n | 1.18 | 0.79 | 1.08 | 0.76 |
| sum | 4.61 | 3.27 | 6.05 | 4.63 |

ab.py, busy: DR mean -3.45 +- 2.02, median -2.00; EGB mean -2.44 +- 2.18, median -2.77. Only -1.3 / -1.4 is in the functions changed; the rest has not been traced
(dc_strip_run, not changed, is 0.4-0.5 lower, mostly D-cache: placement, not a gain to count on). These runs had a rewritten `cut` that gained nothing: taken out again after the review (only the copy of an original
vertex's entry stayed), and `dc_near_m` got its loads at the loop's top (no read past the batch). Not timed again in a scene.

## Texture packets known by address (hw-upl 2026-12-24, table of 256 x 1, on 780beb498; PROF=0 NOSTATS=1, console cost model, frame skip off)
| scene | busy, median ms an update | game thread | compared |
|---|---|---|---|
| Dragon Road, run | -1.74 +- 0.15 (mean 75.2 -> 72.8) | -1.58 +- 0.07 | 298 pairs, bit-equal vertices |
| Egg Base, run | -1.18 +- 0.21 (mean 76.3 -> 75.0) | -1.32 +- 0.03 | 147 pairs, bit-equal vertices |
| night 0x3C, run | no figure | | 2 pairs of equal state only |

Functions of the upload path and the view look-up, self time an update: Dragon Road 4.05 -> 2.63 ms, Egg Base 3.43 -> 2.28, night 4.16 -> 2.67, tutorial 1.72 -> 1.17.
**Two places per address (256 x 2, same 2 KB; branch hw-upl17, not merged):** packets not known fall from 124 to 25 an update in Dragon Road and from 71 to 32 in Egg Base, but every known packet costs more
(gs_pvr_upl_run 314 -> 404 cycles a call in Dragon Road) and a set's end walks the table (0.09 ms an update). Upload path -0.25 ms in Dragon Road, -0.02 in Egg Base; whole game thread, median, against 2ef27955a:
Dragon Road +0.05 +- 0.04 (294 pairs), Egg Base +0.45 +- 0.02 (148 pairs, cache misses). Full self-check without a difference in Dragon Road, night and tutorial. Not worth it.
What is left around it: build_state 1.9 ms an update (136-155 calls of 2,400-2,800 cycles, half of it instruction-cache misses).

## hw-chain (2026-12-24): VIF1 chain walk, packet builders
Cache model, Dragon Road from run start, 204f4d028 -> c509951e9, `ab.py`: 135 pairs at equal state, one run each, ms per game update at 200 MHz.

| | median | 95 % | mean | +- |
|---|---|---|---|---|
| busy | -0.93 | 0.44 | +0.84 | 1.37 |
| issue / latency / D-cache | -0.82 / -0.68 / -0.28 | 0.17 / 0.12 / 0.13 | -0.15 / -0.21 / +0.27 | 0.52 / 0.35 / 0.44 |
| I-cache | +0.85 | 0.06 | +0.92 | 0.11 |

The means hold pager bursts that fall on other updates in each run. Both builds were linked with the order file searched for older code.
One traced window of each (390 and 387 meshes), order searched anew on both: I-misses 378,223 -> 388,967, D cost 463,065 -> 452,838.
So a new order should take back part of the +0.85, not all; not built or timed. Code lines a mesh in the walk: 70.3 -> 63.5.
0x37 has no timing (its states never pair).
What did it: next tag's packet and next tag row prefetched, packet lines allocated without a fill, one put_const, PRIM without gs_write's frame, only the
game's four tag forms in the loop, eight ocbwb a turn. No gain from the first rewrite of the loop (one test chain, 840404e6e): latency took what issue gave.

## hw-boss (2026-12-24): rigid two-layer meshes as native strips (b89d01ffb against 69e1377fa; laptop, model core flycast-model-keep, one run each)

Both builds have the dev checks of the TA stream (no NOSTATS): `chk_*`, `itp_*`, `send_range` cost 9-10 ms per update in both, which a release does not spend.
Mission 102 (EggBeetle), 40 updates from field 1500 of the fight; the two fights are not the same moment of play (ab.py finds no equal states), spread between such runs about 8 ms.

| per update | before | after |
|---|---|---|
| busy | 213.1 ms | 99.0 ms |
| instructions | 25,240k | 12,999k |
| vertices | 22.5k | 21.5k |
| listed functions | 140.7 ms | 50.2 ms |

Second pair, field 700: busy 147.8 -> 94.9 ms, instructions 18,325k -> 12,592k (translated 95a108bb -25.3 ms, of the strips' functions the largest is `runs`, +4.6).
Picture, field 1476, one save state, the strips on and (the two programs' entries poked to 0) off: three updates that both runs show differ in 30-66 pixels of 307,200 by more than 8 of 255,
all on the boss's body; afterwards the two runs are at different updates.

Largest parts: translated 95a108bb -33.9, l2_copy_sum -15.0, gif_stream_full -8.0, build_state -7.1, page faults -6.5, dc_vu1_vif1_run -4.6 ms.
Mission 103 (field 600): no change outside the spread (game thread -1.2 +- 5.4 ms); its boss has 414 two-layer vertices of 9,748.
stripbench, both layers, cost per mesh included: 95a108bb 888, bca5ca92 931 cycles per vertex.

Who uses the family (all 8,362 .sno of the disc, copies counted): state 1 rigid EggDragoon, EggLancerA, EggRaybird, EggRaybirdA (42 mesh sets) and nine stg075 models (ITOF12 normals, 11 sets);
state 1 skinned Dark Gaia 1 / 2, Dark Phoenix (15); state 3 rigid EggBeetle, EggDragoon, EggRaybird, msts_wand (9); state 3 skinned, native since hw-sean, 14 night enemies and bosses (210).

Dark Gaia (82b9cf29, dc3bcfb6) and the gates of 02b77810e (disc bt4, NOSTATS, laptop cache model, core flycast-model-keep; every run RESULT PASS, 0 guards).
Up to ac0b8dbb8 these strips were refused in the game (510 tries per update at 0x2E: the second layer does not write the depth); e3e9095fa takes them.

Stage 0x2E, the same disc with the strips off (`poke &two_ok 0xE000000B` at the title: 0 slices, 0 layers) and on, 22 equal updates paired by ab.py --state:

| per update | off | on | difference |
|---|---|---|---|
| busy | 738.4 ms | 214.9 ms | -523.4 +- 2.8 |
| game thread | 708.4 ms | 203.1 ms | -505.3 +- 2.8 |
| vertices sent | 32.2-32.4k | 33.2-33.6k | +3-4 % |

Slices of 193 vertices against 1,369: +19.2 +- 3.3 ms here (36 equal updates; upper bound, the base is newer too), most of it work done again per slice (`bones` 203k -> 1,155k instructions).
hw-zam's skin_two makes the matrices once a mesh. At 102 (rigid) the same step costs nothing outside the spread (game thread +1.0 +- 1.3 ms, 20 equal updates).

Scene cuts (batch_flush calls per update, 40 updates; NOSTATS, counted from the calls in the cache model's log):

| | before | bt4 |
|---|---|---|
| 0x2E | 0 (strips off) | 0.28: open, with hw-opb |
| 102, field 700 | 0 | 0 |
| 103, field 600 | 0.80-0.88 (hw-opb not in) | 0 |
| 105, field 1700 | not counted | 0 |

0x2E: 23 updates with equal states have 4 cuts with the strips on, 0 off. All of them in the pointer estimate (opb_fits without the TA's register, +20 %), with less than a full pool of vertex room left as well.
Whether a console refuses them is not known. With slices of 1,369 it was 0.85.

Busy per update, median / mean: 102 84.8 / 125.1 ms (two updates of 690 and 790 ms: code paged in, `l2_copy_sum`), 103 91.7 / 95.0, 105 123.3 / 121.8.
105 is no faster than hw-c17 (110-111 / 115-118, other updates): `bones` +5.3, `l2_copy_sum` +8.3 ms.

0x58 (two-layer 82b9cf29 / 7600187b at run start), disc bt4, strips off (`two_ok` poked to refuse) against on, updates 2-12 of each run, mean busy: **430.6 -> 104.3 ms**. Not bit-equal: `ab.py --state`
finds no pair of updates with the same random state, so this is two runs over the same stretch, not a paired figure. On, first 60 updates: 102.6 ms (median 101.5, max 129), 119 of 119 batches taken, 35.8 slices
and 71.6 layers an update, 0 cuts. Off: 0 slices, 0 layers, 282.9 batches refused an update. The 391 ms reported before was a disc without the depth rule (e3e9095fa), which refused the strips.
Dragon Road control, bt4, 50 updates from field 300: 52.4 ms busy (median 49.3), PASS. No update draws what bo0 / bo1 draw and those were stats builds, so it shows no regression and no gain either.

## Occlusion at run time: ceiling (hw-boss census, 2026-12-24), nothing built

21 TA pictures (3 a stage, running forward from the start; census disc, Deck). A mesh counts as hidden when its box lies wholly behind the picture's own depth.
ms = estimate 0.08 ms/mesh + 1.4 us/vertex (hw-visset's, not checked here), mean of the pictures, BEFORE the cost of the test.
**Correction (hw-occ, same day): these ms are about twice too high.** Dragon Road's own functions give some 0.11 ms a mesh + 0.3 us a vertex; hw-visset's estimates used the same dear vertices.
"512 / 128": depth made of that many largest triangles only, smallest 1/w of each 8 x 8 block. 3D box: a mesh's box in view space, as build-time boxes would give.

| | 0 px drawn, stage + objects | 3D box, full depth | 512 | 128 |
|---|---|---|---|---|
| CHN night (one place, 2 pictures) | 17.3 + 12.6 | 22.4 | 18.9 | 14.2 |
| EUC day | 12.2 + 3.3 | 10.9 | 7.7 | 5.5 |
| EGB day (16.7 / 3.5 / 2.3 at 512) | 16.8 + 2.6 | 9.8 | 7.5 | 1.4 |
| DR | 6.1 + 4.1 | 4.8 | 3.3 | 2.9 |
| boss 105 | 9.4 + 5.8 | 5.9 | 2.1 | 1.9 |
| PTR day | 3.3 + 0.8 | 1.1 | 0.5 | 0.2 |
| SEA day | 5.1 + 2.3 | 0.6 | 0.2 | 0.2 |

Data per cell made at build time stays closed (branch hw-visset: the safe test hides 0 ms, a sampled set drops visible meshes). The recorded bounding spheres are too large to hide anything.

## hw-snd3 (2026-12-24): sound + KOS + threads + interrupts by layer, analysis only

Dragon Road, disc hw-prep-n5 (NOSTATS), laptop cache model, 300 updates of 3.19 fields; ms per update, own code of each layer.

| Layer | ms |
|---|---|
| KOS switches, exceptions, locks, every user of them (43 thd_schedule, 99 exceptions) | 1.06 |
| CRI: libraries 0.56, SJ / ADX locks 0.12, DTX / RNA exchange 0.10 | 0.78 |
| EE thread layer 0.49, vblank / intc / syscalls 0.12 | 0.61 |
| SNDFI driver (sequencer, voices; 200 Hz) 0.47, its IOP kernel and status copies 0.22 | 0.69 |
| on-screen perf line (dc_hud.c vbl, development only) | 0.32 |
| AICA registers over G2 | 0.14 |
| pad and maple | 0.10 |
| ADPCM stream player | 0.05 |
| PVR interrupts, SIF RPC | 0.03 |
| sum | 3.78 |

By thread (own code + switches): IOP 1.00, the two CRI threads 0.70 + 0.42, vblank thread 0.25, stream worker 0.14, pad 0.08.
- No ADX decode and no PCM mixing on the SH-4 in play: streams are build-time ADPCM, one 4 KiB DMA per block.
- The CRI server still makes a whole tick every field for streams the native player owns. One tick an update: at most ~0.9 here
  (estimate: 1.37 x 2.19 / 3.19), ~0.4 at two fields an update. Not done there; done as hw-critick below, by state instead of by time.
- The cost is per second (~7 % of the time), so it shrinks with the update. No single change reaches 1.5 ms.

### hw-prep3 (base 84f5aa05a): model draw preparation, no change (2026-12-24)
Cache model, existing profiles: Dragon Road = hw-prep-n7 (has hw-prep2 and hw-chain), Egg Base = hw-top egb_w0_lod4h (has neither). My group cut leaves out 0x0D9xxx / 0x1F9xxx.

| part, ms an update (issue / I / D) | Dragon Road | Egg Base |
|---|---|---|
| state and material packets, 15 functions | 1.48 (0.59 / 0.31 / 0.35) | 2.31 (0.77 / 0.50 / 0.74) |
| matrices, nodes, lights, 16 functions | 1.43 (0.64 / 0.35 / 0.25) | 1.73 (0.81 / 0.46 / 0.25) |
| mesh submit | 0.64 | 0.98 |
| visibility | 0.55 | 0.70 |
| about 225 small functions | 1.84 (0.55 / 0.59 / 0.44) | 2.74 (0.83 / 0.89 / 0.65) |
| sum | 5.94 | 8.46 |

What repeats (probe of 2026-12-24 on hw-c16, Dragon Road / night): matrix products 34 / 25 % again within an update, node transforms 17 / 14 %, spheres 36 / 18 %;
material setup 0 % within an update but 100 % the same as in the last one. Ceiling if every repeat cost nothing, not even its check: Dragon Road 0.9 ms (material 0.64,
products 0.14, spheres 0.06, nodes 0.05), Egg Base about 1.3 (0.95, 0.20, 0.06, 0.05; the Dragon Road rates were used, Egg Base was not probed).
Both are under 1.5 ms before the compare of 128 bytes a product or of the material and state words a draw, so nothing was built.

## hw-wait (2026-12-24): the PVR draws while the game computes (docs/PVR.md, same date)
Disc PROF=0 NOSTATS=1 of d7419e0d2 (on hw-c18 abaa10ab3), core flycast-model-keep, PVR render time set with FLYCAST_PVRMS (render + copy ms: DR and EGB 20+4, 0x3C 15+4),
frame skip off, one run each; base: disc hw-prep-n6. Without FLYCAST_PVRMS Flycast's own 2 to 7 ms hide these waits. Idle = wall less busy, all of it `_dc_perf_pw`
(wait for the end of the render before). ms per update, mean (median):

| | wall | busy | idle | wall now | busy now | idle now |
|---|---|---|---|---|---|---|
| DR, 200 updates | 70.1 (70.3) | 54.3 (57.7) | 15.8 (13.5) | 61.0 (57.7) | 60.9 (57.7) | 0.08 |
| 0x3C, 150 | 57.5 (51.5) | 41.3 (41.3) | 16.2 (8.5) | 40.0 (40.0) | 40.0 (40.0) | 0.01 |
| EGB, 150 | 82.3 (78.0) | 64.1 (63.3) | 18.2 (13.3) | 61.9 (60.4) | 61.9 (60.3) | 0.01 |
| CHNn, 150, 15+4, one disc | 61.9 (63.4) | 55.4 (56.9) | 6.5 (7.2) | 54.8 (55.7) | 54.8 (55.7) | 0.01 |
| 0x4E battle, 100, 24+4 | | | | 114.5 (95.8) | 113.5 (95.8) | 1.0 (0.01) |

CHNn's base is the same disc with `gs_pvr_ce_wary` poked to 1000000 (old close point; the chunks go back at once in both). No late draw, no PVR-GUARD in the five runs; DR, 0x3C
and 0x4E with the pause menu. The two DR windows cover different parts of the run (fewer standing updates in the second): compare the medians. The phase estimate (render time R, first spill at 14 % of
the update) for a console at some 135 ms busy: 0 ms at R 13 to 20, 2.5 ms at R 24 from the late close; what the full pool cost there is not known (photos of disc 15a
have P in one sum, 6 to 18 ms an update, TA DMA waits included). At 45 ms busy: 8 to 19 ms. Not measured on a console.

## game: other, split by subsystem (2026-12-24): closed, no broad saving

Estimates from the t18 recordings (older than hw-prep2), nothing built. Without the misfiled CRI sound and HUD helpers the group is 6.2 / 7.4 / 5.5 ms (DR / EGB / TUT): player 1.0 in 666 functions, effects 0.5 / 1.7 / 0.5, soft float and maths 0.6, task walk and messages 0.5 / 0.4 / 0.3, gimmicks 0.5 in 524 functions, NN motion wrappers 0.5; the rest is flat. Exact savings add up to about 0.5 ms in DR and 0.9 in EGB (bar: 1.5 in both). Best single ones: a distance bound for the switch boxes (func_00363200, 0.06 / 0.17), the player parameter lookup (func_00167170, 0.08 / 0.08). Player, gimmick and NN code was not read function by function.

## Ready strip lists for static packets (2026-12-24): closed before a build

Idea: records made at build time replace the DMA walk, the GIF parse and the VU1 glue of rigid meshes. From the op1 traces (3 updates, x 1.14; approximate, booked to the next draw or upload), with all of that free: 2.3 / 2.9 / 3.5 ms (DR / EGB / CHNn), below the 3 ms asked for in DR and EGB before the new path costs anything. With header build and strip set-up replaced as well, hw-onepath's replay model needs at most 130 lines of code a mesh and 80 % hits; hw-onepath reached 188 and 74.5 %, and its two largest named misses (alpha-table punch-through, short of TA chunks) are not learning problems.

Chain + GIF / glue by trigger, DR / EGB / CHNn: rigid meshes 0.93+1.33 / 1.27+1.65 / 1.62+1.86; stretches that end at a texture upload (257 / 202 / 291 an update; mostly 2D vertices and GIF work before it, not the uploads themselves, see below) 1.25+0.30 / 0.88+0.35 / 0.95+0.35; 2D and HUD 0.88+0.07 / 0.61+0.36 / 0.70+0.23; effects 0.10+0.19 / 0.50+3.43 / 0.17+0.36 (EGB: translated programs and kernel batches, the ground of hw-gif). Not measured: the share of packets whose words stay equal.

## Texture uploads left out or put off (2026-12-24): closed before a build

Uploads from call to return, hw-upl included (op1 traces, x 1.14): 2.38 / 2.51 / 2.75 ms (DR / EGB / CHNn), plus at most 0.2 in the walk; this holds most of table-c18's "texture upload, views". Known by address 156 / 146 / 180 calls, found by content 97 / 53 / 108, new 3 each. The rest is the swap itself: nearly every packet covers another texture's address. func_00528A10 binds a model's whole list before the meshes are culled, so a hook cannot know what is used. Waking each texture only when a draw looks it up: about 1.2 / 1.1 / 1.2 ms net (estimate; bar 1.5) and it needs exact order against 2D uploads and render targets.

## hw-night3 (2026-12-24): HUD draw, and two ideas for the night fight closed (base 903ea960f; Deck, model core flycast-model-keep2, PROF=1, one run each)
The CSD cast draw 0x28C2D0 / 0x28C400 / 0x28CA20 / 0x525760 is native C (dc_csddraw.c); the quads that follow each other in its packets, each under a tag of its own, are
sent in one pass (gs_pvr.c quad_run). The packet is not kept: it is built every update, so no copy, no dirty tracking, nothing to go stale when the HUD updates out of turn.

| ms/update, B - A | median | mean | pairs |
|---|---|---|---|
| DR, busy | -0.79 +-0.19 | -1.40 +-0.69 | 283 of 283 overlapping updates, state and vertices bit-equal |
| DR, game thread | -0.54 +-0.09 | -0.78 +-0.39 | |
| 0x37 fight, whole update | not comparable: no two updates in the same state. Busy 85.7 -> 88.7 with 4.6 % more vertices and 1.05 more code paging; single runs | | 0 |

Self time of the functions of the HUD path (cast draw, GIF side of its quads): DR 2.41 -> 1.84, fight 3.46 -> 2.48. This part does not depend on pairs, but on how much HUD the fight showed.
Placement matters as much as the code: with the new functions put in the place of longer ones, some 50 hot functions behind them moved by 0x80 to 0x134 and DR gained only
-0.42 +-0.15. text_order.txt now fills the hole of 0x525A30 to the line; put_const, skin_all and near_batch still cost some 0.1 each more than in the base.
Closed, enemies at rest (reuse of the character proxy 0x20F470): a counter on 0x2106B0 found the position bit-equal to the last update in 0 of 1283 enemy calls of the fight.
Closed, Werehog ray memo: estimate 0.2 in the fight, up to 0.9 on 0x3C, under 1 ms; not built.

## hw-uv (2026-12-24): float-uv scenery as native strips (converter only; docs/VU1.md "Native strips")
Discs PROF=0 with the same ELF (hw-c18 ea37a7c31), only ONEPS2.AFS differs (sno-nm1-v8 / v9); core flycast-model-keep2, frame skip off, 60 updates from 200 fields after the
stick is pushed, one run each. Updates paired by their number since the end of the load. ms per update:

| stage | pairs | before | after | difference | vertices before / after |
|---|---|---|---|---|---|
| 171 (0x54) | 53 | 66.8 | 63.8 | -3.0 +-1.0 | 16,282 / 16,281 |
| 174 (0x57, Egg Dragoon) | 36 | 290.7 | 164.1 | -127 +-6.5 (single pairs -82 to -163) | 19,402 / 14,850 |

174: no stick in either run, measured from update 4,602 / 4,626 on; in all 36 pairs the two state words of the cache simulator's update log are equal. The strips leave out parts
outside the view, so fewer vertices reach the PVR (a first pair with the stick pushed 17 updates apart gave -129). Most of it is not the kernel but the clipping of strips that cross the near plane, which the kernels hand on one by one (sd_near 299 -> 7 calls an update,
lib_path 21.5 -> 0.7 ms, sd_d8dd38e2 1,012 -> 109 calls); a cost estimate from vertices x kernel cycles (-32 ms) misses it. Disc data: AFS 206,440,448 -> 206,376,960 bytes.
154 (0x4B) not measured: that stage does not finish loading on the disc before either.

## More SH4ZAM-style vector code (2026-12-24): closed, about 0.3 / 0.3 / 0.9 ms (DR / EGB / 0x4E)

By reading and tables, nothing built (the 0x4E table is an older guard build). Possible, of the cost now: dc_skin_n 25 -> 21 cycles a vertex 0.10 / 0.10 / 0.24; dc_skin_p with FSRRA for the divide 0.08 / 0.08 / 0.19; `planes` with FIPR and FSRRA 0.05 / 0.04 / 0.3; sphere culling 0.09 / 0.08 / 0.13. Game code (65 functions with FP work, 4.1 / 3.9 / 6.5 ms) must stay bit-equal: FTRV, FIPR, FMAC, FSRRA and FSCA round differently, so only paired moves, order and FSQRT are allowed, a guess of 0.25 / 0.25 / 0.4 spread thin.

hw-zam at stage 105: busy 63.3 -> 51.4 ms (74 pairs by random state, none bit-equal; the base holds the bones-per-slice loss).

## hw-gif (2026-12-24): effect particles, draw preparation and update native (dc_particle.c: 0x101890, 0x101120, 0x1054A0)
Cache simulator, PROF=1 NOSTATS=1, base 1aec4e06e against d6857d3cf, 150 updates each, `ab.py --state` (B - A, median +- 95 %):

| | game thread | all threads | particle functions (pf sum) | pairs with bit-equal TA vertices |
|---|---|---|---|---|
| EGB, running | -0.78 +- 0.12 ms | -1.48 +- 0.49 | 2.65 -> 1.98 | 145 of 145 |
| 0x3C night, 4 quads an update | +0.43 +- 0.05 | +0.59 +- 0.20 | 0.73 -> 0.65 | 147 of 147 |

The night's plus is in functions this change does not touch, nearly all D-cache (+0.41); cause not found. DR not measured. Expected had been -1.5 to -1.8 at EGB.
Quads with all corners at w <= 0 get no packet: 8 of 47 an update at EGB. Size 0: none, alpha 0: 2 of 226 captured quads, so no test for them. The update's rest is in the start of new nodes
(0x102DC0, 1.0 ms at EGB in the op1 trace, 3.7 calls an update).
Fault on the way: `float m[16]` on the stack handed to dc_ds_mul, which rounds addresses down to 16 (as lqc2 does); the SH-4 stack is not aligned to 16, the host's was: host tests passed, quads
were misplaced on the console. Locals for such routines need alignment by hand or aligned(16); `SH4=1 tests/asm_c/test_particle.sh` runs the comparison on the SH-4.

## hw-quad (2026-12-24): a particle's quad as one packet, drawn without the VU1 kernels (dc_quad.c). NOT measured on a build yet
Trace replay (EGB window hs5, f1745fb99: instructions + 19 x I-misses, no data misses), VIF side of one single-quad packet, start of its batch to the next one's: 10,400 cycles (median of 165),
some 55 an update then, 39 since hw-gif drops those behind the eye. Its colours and uv come as V4-32, which the stream handlers do not take: every quad ran its noted init, built the
kernel constants and went through the general batch.
Now pt_draw (layout 4) sends matrix, program start and vertices in one DMA tag; dc_vu1.c quad_packet knows it by its codes, dc_quad_draw writes the four entries. Near plane, beyond the clipper's window, back
faces, other states: the same codes through the kernels, as before. Expected -1.5 ms at Egg Base (estimate, no run).
Host: tests/vu1/quad_eq.sh (153,000 quads: entry words equal, u v within 5e-7), tests/asm_c/test_particle.sh (the one packet = the original's three in a row).

## hw-pgo (2026-12-24): never-run blocks moved to the end of their function, not merged
GCC plugin tools/gccplugin/blkpack.cc, list src/mem/blocks.txt; how it works: docs/BUILD_PERF.md "Rare blocks". Base ea37a7c31, PROF=1 NOSTATS=1, console cost model, frame skip off, one run each.
Built with the function order of the base, which was tuned to the old function sizes. Dragon Road, `bench:run_start@0;updates=300`, 293 bit-equal pairs, ms per update:

| base -> 1,915 functions packed | mean | median |
|---|---|---|
| busy (55.66 -> 54.06) | -1.60 +- 1.05 | -0.40 +- 0.27 |
| game thread | -0.38 | -0.10 +- 0.08 |
| I-cache stall | -0.03 | +0.04 |

5 updates in which the two runs did different amounts of work make 0.87 ms of the mean; the 57 pairs with nearly equal instruction counts are 0.26 +- 0.11 ms slower.
Measured without a new function order it gains nothing that counts. Whether it gains with a new order was not tested: only the simulator's estimate exists (order + blocks -3.9 / -1.8 / -2.6 ms at
Dragon Road / 0x3C / tutorial, the order alone -1.8 / -0.4 / -1.1). The packed code takes 3 KiB more of the pinned head (28 KiB free, 31 before).
blkcheck.py (symbolic comparison of old and new code) left 117 of the 1,915 functions with notes; they are off the list, which now holds 1,798. That list was built, but neither checked again nor timed.
Second check, on hw-c18 145a6f8cf (branch hw-pgo2, PROF=0 NOSTATS=1, packed against the open list): 1,764 functions the same program, 227 with unchanged bytes, 12 not in both, 5 not shown to be the same (`func_00688FB8`, four statics named `report`): off the list, 1795 lines left.
The functions whose blocks really move hold 125-144 KB of the 314-378 KB of code run once per update or more in six windows (34-40 %) and 34-54 % of their I-cache misses (traces of bt4 / bo0). The gain with an order searched for it is still an estimate only.
Not run: the 0x3C pair, deltatest with the plugin. The tutorial pair ran, but its 148 updates never hold the same random state in both runs: nothing to compare.

## hw-raise (2026-12-24): depth steps in the vertices as they are written (docs/PVR.md `strm_order`), no `strm_raise`
Model x 1.14, PROF=1 NOSTATS=1, one run each, not the same moments: only the functions touched are compared, not the sums (0x4E 99.3 -> 91.2 has 20 % fewer strips in it, and hw-c18's merges).
0x4E, 80 updates in the fight: `strm_raise` 2.83 -> 0; new or dearer: vu_fuse_full +0.17, vu_consts +0.17, list_ready +0.07, vu_steps +0.02, gs_pvr_vu_fuse2 -0.22. Net about -2.5 ms (range -2.4 to -2.8).
DR, 300 updates (against hw-c18 cbbee24da + hw-lod): 64.95 -> 64.97, no loss shown; no step there (vu_steps never runs). 0 guards, both runs PASS.
Closed, poses of undrawn enemies at 0x4E: 5 poses an update (0x39BAD0, 0.073 each), 3.2 of them for models the sphere test drops: 0.23 ms. Palettes come after that test in the draw functions read. `bones` (1,632) is the strips' matrix set-up of drawn batches.

## hw-pins (2026-12-24): pins swapped when code pages cycle (dd67fd4b0 on hw-c18 8c2772151)
What it does: comment at play_storm, src/mem/dc_cold.c. Cause it is meant to cure: mission 102, two updates of 690 and 790 ms with about 300 page copies each (2.06 ms a copy in the model).
Lines set by the coordinator before any run (both builds PROF=0 NOSTATS=1, same tree, only the pin code differs):

| scene | passes when |
|---|---|
| 102 | no update above 200 ms from code page-ins, and the mean is lower |
| 105 | game thread mean not slower beyond its error; page-ins per update and the worst update no higher than the spread of two base runs. Fails: no merge as it stands, no exception per mission |
| Dragon Road, a quiet stretch | the extra UTLB flush (at most one per 4 updates) does not show beyond the error |
| 0x2E, hub, a stage change, a restart | one run each: swap counter read, 0 guards and faults |

Reviewed by the hw-preplay agent (no fault left at 3aa25e4fd). The rows below are dd67fd4b0; 3aa25e4fd lets a storm take pins past the twelfth and is only host tested: pins_host, l2policy_host, l2file_host pass.
Then a review by another agent. Replay of 26 stage plays (coldreplay.py --storm, 100 ms block logs, settings chosen on the same logs): 3006 -> 2603 page-ins, with every step run three times 5989 -> 4816.
Above today's spread there: mission 105 log 416 -> 465 (1171 -> 1203), one play of la_lc 348 -> 378 (three times only).

Results (base 8c2772151 built in the same tree, model core flycast-model-keep2, frame skip off; copies = calls of `l2_copy_sum`):

| scene | base | pins | |
|---|---|---|---|
| 102, 40 updates | 56 copies, worst update 174 ms | 7 copies, worst 142 | paired (30 equal states): busy -3.34 +- 2.13, game thread mean -2.90 +- 2.03, median -0.90 +- 2.15 |
| 105, 40 updates | 346 copies, busy mean 109.7, worst 121.4 | 287, 105.2, worst 133.9 | other moments of play, no pairs |
| 105, other disc speed (FLYCAST_GDLAT=0) | 402, 111.4, worst 133.9 | 264, 100.4, worst 112.6 | same |
| Dragon Road, 300 updates | 92 copies | 95 copies | 298 bit-equal pairs: game thread median -0.18 +- 0.02, mean -0.19 +- 0.13; busy mean +0.40 +- 0.70 |

102: the updates of 690 and 790 ms of disc bt4 do not come up in this base any more, so the gain here is about 3 ms and not the 32 ms the copies cost there.
105: the second base run of the same disc is bit for bit the first, so it shows no spread. Against that alone the worst update (133.9 against 121.4) misses the line. The pair at another disc speed was added after that figure was known; there the base's own worst update is 133.9.
Decision (coordinator, 2026-12-24): GO after a review. The line for 105 set beforehand was missed (133.9 against 121.4). Accepted all the same: the base reaches the same 133.9 at the other disc speed,
page copies fall by 17 and 34 %, the busy mean by 4 and 11 ms, and every gain without a large regression is taken. The second pair was chosen after the first result was known.
0x2E: 40 updates, 0 copies, 5 swaps, PASS. story_pause (new game, stage, restart, quit to the title): 13 swaps, PASS. Stage change 0x2E to 0x0A (sweep_pad.py 0x2E,0x0A --play-fields 2400): 20 swaps, PASS. No fault and no guard line in any run.
The hub was not run: no test reaches it (docs/STORY_PATH.md, docs/STAGE_SWEEP.md "Hubs": the start `town:1` shows the opening movie).

## hw-pin (2026-12-24): cache indexes of data and listed code fixed at the link, image 62 KB smaller
- Dummy link: 5,120 bytes of extra .text moved none of 456 placed functions and objects (.text, .bss, .data / .rodata); `_end` grew by 5,120 bytes, not by 16 KiB.
- Release build: `_end` 8c292b30 (c18q, 0b029e3fa) -> 8c283530 (69b45587f with this branch, so with hw-gif's 5.4 KB more code). story_pause: rc 0, KOS low-water 18 (c18q) -> 82 KiB, ANON pool 11,456 KiB in both.
- Order searched again with four groups on the or1 traces (dr + n3): modelled misses 540,951 I / 584,832 D in the ELF before -> 460,409 / 518,346 at the list's offsets. Small .bss variables packed into
  shared lines gave 23,000 of the D part (541,116 without). Times not measured yet: the pair n3 / DR is open.

## hw-proxy (2026-12-24): the player's proxy phantom is not sent to the world origin and back

The game hands the proxy's shape offset to setPosition as a place, so the phantom goes to (0, 0.1, 0) and back twice an update, each way through the broadphase's three edge lists.
`src/platform/dc_proxy.c` notes such moves and makes them only for an access that could see them; also left out: a fixed body's set-transform with the pose it has (DR 2 of 7 calls).
Cache simulator (flycast-model-keep2), one disc, one save state before the stage, rule on against off (off: the class word in `px_can` and the motion class in `func_005D1680`
poked to 0 before the stage loads), ms per update, game thread, median with 95 %:

| window | off (mean) | on (mean) | median on - off | pairs |
|---|---|---|---|---|
| DR running, 298 updates | 68.99 | 68.46 | -0.79 +- 0.07 | 298 of 298 draw bit-equal vertices from the same random state |
| TUT, 148 updates | 45.54 | 44.63 | -1.12 +- 0.26 | 94 of 147 (a button press was read an update apart) |

Positions, rule on against off: DR (fixed code) equal in all 1,479 updates in which the traced word held a place, random state in 1,750 of 1,751, a fall and restart included; TUT 2,014 of 2,014 (disc before the
layer fix), 1,714 of 1,714 on the fixed one (standing mostly). Chain DR, 0x3C, DR: PASS. The figures above are from the disc before the layer fix.
Night stages: no trips to the origin (Werehog), no gain. Host tests th-proxy (900 worlds, 18 controls), th-setpose (400 seeds, 6 controls).
Two discs cannot be compared position by position: loading takes another number of updates. Same disc, same state, inputs keyed to the stage clock (0x00874520, +2 an update).

## hw-hot: small game functions made native or remembered (2026-12-24, from the t18 traces, estimates in us an update DR / EGB / CHNn / TUT; not on a disc yet)
| function | what | now | expected gain |
|---|---|---|---|
| 001788D0 (+ 178790 family's 3 helpers, 3 divisions a call) | bit set test from shifts, asm_c unit | ~220 / 200 / 0 / 210 | ~200 / 180 / 0 / 190 |
| 0028B990 | its first branch (value handed through) taken in 0028A0A0 (dc_csdfast.c) | 102 / 102 / 12 / 132 | ~85 / 85 / 10 / 110 |
| 00521160, 00521B10, 00528C40 | projection matrix, clip planes, depth constants kept for 8 views (dc_gfx_policy.c), 11 calls each | ~300 in every scene | ~230 |
| 00520C60 | quaternion to matrix without VU0 registers in memory, asm_c unit | 110 / 125 / 49 / 89 | ~85 / 95 / 38 / 68 |
| 005246B0, 00523BC0 (and 00523C60, 005381A0, 005363E0 inlined) | second material set-up (dc_nnmat.c), state update asm_c unit | ~260 / 240 / 330 / 180 | ~130 / 120 / 170 / 90 |
| 00392320 | corners of a flat object without the software doubles, asm_c unit; 7 calls | ~110 / 110 / 0 / 30 | ~75 / 75 / 0 / 20 |
Host tests against the translated originals: tests/asm_c/test_hot.sh, test_nnmat.sh, test_csdfast.sh, each with negative controls.
## Order list for the frozen disc (hw-order2, 2026-12-24, traces of b8999956d, PROF=1 NOSTATS=1)

Searched on Dragon Road and night only; mission 60 and Egg Base show whether it carries over. Modelled misses of three updates in the two linked programs, old list -> new (I-cache misses; D = misses + half the write-backs):
Dragon Road 349,181 -> 309,647, D 478,508 -> 470,618; night 0x3C 469,929 -> 416,044, D 512,746 -> 491,923; mission 60 438,217 -> 406,054, D 596,580 -> 586,287; Egg Base 360,540 -> 318,286, D 477,545 -> 471,646. Times not measured.
Link: 738 items at their place, 2 behind the list (0x688B18, 0x688D68: the search did not count the static function in front of them, corrected since); empty slots 21,732 -> 372 bytes; cold head 21.51 of 22 pages; `_end` 8c276ee0 -> 8c277050.
Listed functions have the same size in PROF=1 and release builds with NOSTATS=1 (compared with a release tree: one of them differs, by that branch's own change). A stats build is another matter: more of them outgrow their slots.

Traces of an older ELF (order_text.py OTHER_ELF:PREFIX): moved by instruction now, not by offset, because rare blocks go behind the others (src/mem/blocks.txt). Dragon Road trace of
b8999956d on hw-icache's ELF: opcodes that do not fit 13 % by offset, 3 % by instruction. Assembler functions (dc_near_m, ...) have no size in the ELF and stayed at their old address
(11 % of the references); they move too. An order made from old traces is still an estimate where the source changed.

New list for hw-c19 (2026-12-25, objects of c19xbench, NOSTATS=1): on that code the list of aa3218429 had 29 hot functions behind it and 42,760 bytes of empty slots. Now 749 items at their
place, 0 behind, `_end` 8c27d1d0, cold head 21.43 of 22 pages (link c19ygame). Replay of the traces of b8999956d moved to the new code, 3 updates a scene, old -> new list:

| | I-misses | D cost |
|---|---|---|
| Dragon Road, night 0x3C, m60, tutorial (searched, sampled) | 516,245 -> 447,679 | 636,346 -> 591,154 |
| Egg Base (not searched) | 370,131 -> 316,432 | 499,911 -> 465,974 |

Times not measured.

## hw-vc + hw-gif + hw-quad, 0x2E pair (2026-12-24): c18q (0b029e3fa) -> c18r, 55 pairs of equal state (ab.py --state)
Busy 140.97 -> 128.50 ms, median -12.38 +- 2.44 (game thread -11.3 +- 0.6). Functions x 1.14: eb12b6d1 6.62 -> 0.19, 1a472631 1.45 -> 0.05 (coloured skins as strips, 0 batches refused), dc_vu1 runner about -2,
particle quads about -2.5 (7,552 quads drawn, 0 to the kernels). Both discs carry the checking code (no NOSTATS=1): the level is 12-17 ms too high, the difference is not.
## hw-far2d (2026-12-24): the Werehog radar visible again, CPU cost (af716adbb against 0b029e3fa; Deck, PROF=0 NOSTATS=1, console cost model, one run each)

| scene | pairs | busy before -> after, ms per update | mean +- 2 s.e. | median (95 %) | game thread, mean |
|---|---|---|---|---|---|
| 0x42 CHN night | 148 of 148 | 50.74 -> 50.81 | +0.07 +- 0.23 | -0.07 +- 0.06 | -0.06 +- 0.11 |
| 0x18 Dragon Road day | 298 of 298 | 55.01 -> 54.94 | -0.07 +- 0.16 | +0.04 +- 0.07 | -0.09 +- 0.11 |

No measurable cost: the radar was drawn and sent before as well, only hidden by depth. Pairs by equal random state (`ab.py --state`, shift 0); no update has bit-equal vertices, as the clear quad's depth changed; vertex counts are equal in every
Dragon Road update. PVR fill of the now visible radar (about 11,000 pixels) is not in these figures and not measured. The same ELF run twice gives 0.00 ms in all 148 pairs, so one run a side is enough. A first pair was void: make in a Deck tree that
goes back to an older commit keeps the newer objects (the source comes back with its old time). Compare the md5 of the two ELFs before the runs.

## hw-skin2 (2026-12-24): skinned meshes (docs/VU1.md "Native strips")
- c0bfe2f21 `dc_skin_gs`, the GS range test two vertices at a time: bench corpus (363 meshes, 73,126 entries, equal before and after) over 11.66 whole passes in the cache simulator
  609.7 -> 602.1 cycles an entry, about 6 cycles a skinned vertex; Dragon Road (3,871 vertices an update) about 0.1 ms, an estimate. The commit's own figure (466.9 -> 427.8) is wrong:
  those runs took two thirds of a pass, not the same meshes. `stripbench.sh` needs SBN >= 12 for figures; SBN=1 only shows that it runs.
- Every vertex once (sno-nm1-v12, WIP commits 9e9a882b0, 5a8882fd9, cc8b1afa9; not on a disc, no game run): 327 meshes, same method (11.4-11.9 passes), cycles an entry, whole bench:
  672.0 old, 671.8 before the one depth question a part (cc8b1afa9), 661.4 with it: 1.6 %. The skinned functions 114.0 -> 109.3, `gs_pvr_vu_*` 18.7 -> 12.8. The kernels are far cheaper (dc_skin_p + n 56.0 -> p1 p2 h n1 na nb nl
  about 23), but copying (dc_skin_e 19.0, of it 9.2 D-misses), nm_skin 16.4, skin_run 11.7, skin_two 9.7, u_range 9.7 and bones 6.7 take most of it back. An earlier "halved" came from runs of part of a pass: wrong.
  Next: the range inside the kernels instead of u_range, prefetch of the unique vertices in dc_skin_e, set-up per part in nm_skin / bones.
- Converter: nm1_check.py over all 8,362 model files (2,906 distinct): 0 differing.
- Against the programs (stripbench SBCMP, 5a8882fd9): PASS, refused batches as with the old code, 56 of 210,162 pixels differ (old code 56). cc8b1afa9: comparison NOT read yet (run cmp4 on the Deck, t3.elf), so unproven.
- Corpora and bench scripts: build-vu1/keep-sk (not in git).
- aa9807dd4 (compiled for SH-4 only; no emulator, no console, not timed): parts of 128 vertices (sno-nm1-v13), bones and lights kept over a mesh's parts, `u_range` in whole words, MOVCA.L for the bone
  matrices and the second layer's copy, `dc_skin_e` fetches the strips' words ahead (14 cycles a vertex, 13 before), `dc_skin_e2` for the environment map. Host cache sketch over 61 packets (line fill 15,
  write-back 6 cycles assumed), waiting a strip vertex by the part's size: 48: 20.0, 64: 20.4, 96: 21.7, 128: 23.0, 192: 25.4, 256: 27.0; different vertices 0.55, 0.51, 0.47, 0.45, 0.43, 0.42 a strip vertex.
  128: near the best, few parts. Converter at 128: 63 packets, 28,303 strip vertices, every one as in the original packet.
- The bench's 672 cycles an entry are mostly rigid meshes and translated programs; the skinned functions are 114 of them. A gain of 5 % of the whole (34) would be 30 % of the skinned part.
  The format stays if they need 15 % less (coordinator, 2026-12-25). The count for the morning (build-vu1/keep-sk/morning.sh) is over the same meshes in both formats.
- m60 (trace m60_t18, 150 updates, ms x 1.22): skinning 4.4 ms (dc_skin_p 1.51, dc_skin_n 1.19, skin_all 0.89, dc_skin_c 0.51, bones 0.21), 7 packets and 200 batches an update; poses 1.3 ms
  (Dragon Road 3.2 and 0.9, CHN 4.4 and 1.4). table-c19's 13.0 ms for m60 is another, heavier run: dc_skin_p 1.8 and dc_skin_c 2.8 times these; the two must not be subtracted.
- Not made: far enemies' vertices worked out every second picture. The strips still have to be written every picture and the kept vertices moved with the camera; by the kernels' counts that leaves about half
  of a far mesh's skinning, in every second picture: with 5 of m60's 7 packets far, about 0.5 to 0.8 ms in that trace (perhaps twice that in the heavy run) and less with the new format, not 2 to 4. It wants 24 bytes a vertex kept for each enemy
  (about 50 KB for five; the low-water mark was 82 KiB) and shows as a lag of one picture. An estimate, nothing tried.
- Looked at and left: the pose sample 0x39BAD0 (native already, dc_gamefast.c; Dragon Road 0.28 ms, 0.13 of it cache misses), the wavelet functions 0x5465C0..0x547380 (0.02 ms in m60 and CHN).
- 72883510a: without a depth range known a part is tested against the far plane alone, then only its nearest and farthest vertex are looked for; 4637a6221: a part's batches after the first in one `dc_skin_e` call a
  chunk (not with vertex colours, not in skin_two). Expected 3 cycles a strip vertex of a first part, 60 to 80 a batch: estimates from the loops. Compiled only, with near_eq.c and stripbench.c. The MOVCA.L uses
  of aa9807dd4 were read by a second agent: no fault.
- Thought through and left: normals and colours in one loop. Both matrices and the light vector need all 32 FPU registers, so the three FIPRs of a colour wait for each other: about 35 cycles against 31 for the two loops.
- `kept_light` (2026-12-25): lit parts under 50 pixels a metre and 64 pixels across get their light colours in every second picture; positions stay this picture's (so no lag of the body, no view matrix, 4 instead
  of 20 to 24 bytes a vertex kept: 11 KB fixed, 48 parts, 2,048 vertices). The light is about 0.35 to 0.45 ms of m60_t18 with the new format, so 0.15 to 0.2 ms an update there, perhaps 0.5 in the heavy run,
  0 by day: estimates. Keeping positions too would add at most about as much. The 2 to 4 ms of the plan's item 3 are not there. Test: tests/vu1/kept_light.sh (host). Sonic is not asked for by name: beyond about 11 m he is treated alike.
- 2026-12-27, merged state (with hw-c21 21c2e5d31) counted on the Deck, 365 meshes, 11.4 whole passes, against hw-c21 itself, cycles an entry: whole bench 432.1 -> 411.3 (-4.8 %); functions with the skinned path's
  names 135.8 -> 116.7 (-14.1 %, the bar was 15; without `dc_vu1n_sd_skin`, the translated programs' part that neither changes, 127.5 -> 108.6, -14.8 %). `gs_pvr_vu_fuse_done` and `zf` fall by 4.3 besides, for the part's
  one depth question. A skinned entry: about 26 cycles less, so Dragon Road (3,871 an update) about 0.5 ms, m60_t18 about 0.4: estimates, no game run. Most is left in skin_two 19.0, dc_skin_e 15.2, nm_skin 11.7,
  dc_skin_p1 9.6, skin_run 8.7, u_depth 5.8 (only where no depth range is known: each mesh of the bench, seldom in the game).
  Against the programs (t3): PASS, 56 of 210,162 pixels differ (the old code's 56). near_eq: 0 differ, skin part and interrupts included. `kept_light` is not reached there (no picture number): host test only.
  The fault of 25 December (a fifth of the entries) was aa9807dd4's `bones`: asm whose outputs nobody reads and without `volatile`, so GCC threw the matrix stores away. 46 entries less in the bench than hw-c21: the
  first batch after a program's first use goes through the translated program, which the stub does not count.
- 2026-12-27, two-layer slices and misses. Bench of 159 skinned meshes (84,871 entries a pass, cache simulator, about 11.5 passes), cycles an entry, everything: 272.5 before, 266.9 with the second layer
  written straight from the vertices (skin_two + its loops 45.0 -> 39.9). near_eq: 0 differ; picture comparison PASS (56 of 30,138 pixels, as before); pvrtest_two PASS, also with slices of 304.
  NOT measured, estimates from the same run's per-instruction counts: slices of 304 instead of 184 (518 -> 355 slices); a slice's other batches in one row (165,000 cycles a pass of copies through
  `aside` and about as much for two loops over the ends, of 1.69 million in skin_two); MOVCA.L for U and nl (first store to a U entry: 15 cycles a vertex); the depth range right after the positions
  (u_depth 16 cycles a vertex, 6 of them misses); UNPACK V4-32 with MOVCA.L (40 cycles of misses a line); `skin_run`'s
  other batches in one row as well (host test only). Together perhaps 5 to 6 ms an update in the boss stage 0x2E (43,650 skinned entries a
  picture, nearly all two-layer), a few tenths elsewhere.
- 2026-12-27, a skinned part wholly beyond one edge of the drawn area (`u_off`, asked when its positions are done, depths inside the depth fit's range) gets no lights and no entries. Gain unknown until the
  stats line's "parts outside" has been read in a game; what a part inside pays is one vertex's test, as a rule.
- The bench's memmove (10 cycles an entry) is the TA stub's, not the game's; nm_skin and dc_vu1n_sd_skin hardly run in a game (0 to 15 batches of a million).
- Inline asm without `volatile` whose outputs nobody reads is deleted by GCC, a "memory" clobber does not help: bones() lost its 32 stores that way (fixed d5dd7eb9a). All 164 extended asm of src/ looked
  through: the only case.

## Small exact savings (hw-small, from 2026-12-24)

Switch boxes, func_00363200: the boxes near the point are listed once and tested alone until the point has moved by 128 (32 with many boxes); before, all 312 / 735 box tests an update (DR / EGB) went through the sphere test. Estimate from the t18 recordings 0.06 / 0.17 ms, not measured. Exact: tests/asm_c/test_gamefast.sh "po", 30,000 calls of a walking point on two tables against the original, 0 mismatches; six controls for the list fail as they must.
Parameter lookup, func_00167170 (0.08 / 0.08): left. It keeps nothing between calls that proves the maps unchanged; a memo needs every writer of the two maps wrapped.

Texture packets, traces of b8999956d (three updates, misses counted): of 216 / 159 packets an update (Dragon Road / Egg Base) 95 / 39 were not found by address, their entries in the table of 256 taken by others; with 1024 entries (6 KiB more) 15 / 7. What such a packet cost (run_new, run_find, run_diff): estimate 0.35 / 0.15 ms an update, not measured.
Two copies of one texture in memory: each packet ended the other's set and was learned again, two times 12,000 instructions an update in Dragon Road, about 0.16 ms; the set is now given to the other copy (run_twin). Host test tests/pvr/upl_view.c: seeds 1 to 4, self-check, 12 sets, 32 views: equal, 98 to 331 sets given a run. Broken copies of run_twin not finished.
## hw-critick (2026-12-24): CRI server ticks only when they have work (src/platform/dc_critick.c)
At each vblank the state the servers act on is read first; the two CRI threads are woken only if one of them would do something. No timer. Not timed on hardware or in the emulator yet.
Tick at once (any of): an ADXT status 1..5, its stream ready / in error or its decoder in error; decoder object running; a PS2RNA setting that differs from the last one sent (volume, pan, rate, play, stop), flush; DTR copy running; DTX reply with entries, exchange off or not finished; a chunk on an SJX line; sound side playing or with chunks to return; AIXP / AIXT status 1, 2; ADXSTM reading or with a stop / start / seek request; disc request or drive status 1, 2; unknown file device or server; any callback; a start of a file that is not AST1 waiting for the original decoder (the tick's own GetStat reissues it: found by the test); a lock held; a pass under way; a server thread not asleep.
Volume, pause and stop of native streams act at the call (cri_adxt_dc.c); the same call leaves a changed PS2RNA setting only when the original object's own value changes, and that ticks.
25 memory images of real runs (Dragon Road title, loading, countdown, run, pause, resume, end; stage 1, Chip's voice line): all quiet.
Host, original code interpreted: the calls behind those runs 22.8k -> 0.7k instructions a field, 98 % of the ticks left out, every call result, sound-side call and CRI memory word per frame equal.
Estimate: the tick is 1.37 ms of a Dragon Road update (3.19 fields, hw-snd3); the reads that replace it touch ~270 cache lines a field, ~0.2 ms an update: ~1.1 ms less an update.
Test: `sh tests/asm_c/test_critick.sh` (sessions, states, mutants; 15-25 min on the laptop). 89 of 110 broken copies are caught (with two memory images of real runs); the other 21 leave out a condition the test cannot tell apart (having it only adds ticks; listed in the script).

Lead, sndfi_img: the data-cache misses are the SNDFI sound thread (F_0a8c8 in the generated driver, 100 Hz): each pass reads one byte of 48 voice records (44 bytes apart) and two of 48 channel records (48 bytes apart) and the 2-byte state of a request table of 20-byte entries (module + 25100), used or not: ~95 % of the driver's misses in the host cache model (~540 a 16.5 ms frame). A bit mask of records in use, kept by the driver's stores, would skip them; not done.
| 001F9600, 001F9590, 001F9670, 001FA590, 001FA620 | vector object minus, plus, times, matrix on point / direction without the temporary object and two calls; about 450 calls | ~270 / 270 / 230 / 200 | ~140 / 140 / 120 / 100 |
| 00517F30 (00516E20) | normalize, 1 / sqrt inlined; about 97 calls | ~80 / 80 / 56 / 72 | ~40 / 40 / 28 / 36 |
| 00523180 | normal matrix without VU0 registers in memory | 88 / 53 / 132 / 51 | ~55 / 32 / 80 / 30 |
| 0058E2B0 (0054F640) | box of a convex shape's points | 0 / 110 / 268 / 0 | ~0 / 50 / 130 / 0 |
| 0054D210, 0059B4A0, 00630DD0 | physics: relative matrix, capsule box, ray query set-up; about 115 calls | 324 / 283 / 58 / 474 | ~190 / 165 / 35 / 280 |
| 0059AC20, 006220A0 | physics: capsule support vertex, first triangle contact; about 48 calls (tutorial 141) | 145 / 103 / 34 / 382 | ~95 / 68 / 22 / 250 |
| 00287070, 002875F0 (002864C0) | CSD scene step and draw, the empty observer and callback lists skipped; about 85 calls | 206 / 188 / 129 / 210 | ~110 / 100 / 70 / 110 |
Host tests against the translated originals: tests/asm_c/test_hot.sh, test_phys.sh, test_csdlists.sh, test_nnmat.sh, test_csdfast.sh, each with negative controls.
Wrong until now: tools/bin2asm.py lost the lane masks of VU0 operations (vmulaz.y became all four lanes), so the 33 functions with such operations and without
decomp source computed wrong values: the normal matrix 0x523180, 0x52B900, 0x631BD0 and 30 vector routines at 0x5AAB38-0x5B7F68. Pictures (lighting) and physics
may differ from every earlier build, and pad replays can drift.
Also wrong until now, same functions: the VU0 MAC flags read as 0 (15 reads; the box tests 0x5B0FF0 and 0x5B1388 always answered "inside"), the vector argument
of 0x5B6DE8 lost y and z (22 calls), and 3 of the VU0 program's 4 flag tests looked at an older partial sum (contact impulse clamp, friction limit).
## hw-sweep (2026-12-24): the broadphase ray cast keeps its start marks (dc_gamefast.c func_00611EC0). ms NOT measured yet

Each update casts 6-13 rays in a row (traces drt_op1, tutt_hs5) with no change of the endpoint lists between them, and each cast marked the objects around its start point from
nothing (about 85 / 170 endpoints an axis in DR / TUT). The marks now stay from cast to cast and a cast walks only the endpoints between the last start point and its own; every
function that writes the lists drops them (dc_sw_key; PX_EDIT in dc_proxy.c, func_006093C0, func_0060A860). After a ray only the bytes it toggled are set back, not the whole array
(DR: 44k of the function's 116k instructions). 2 KB .bss; more than 2,016 objects, own axis lists or a cast out of a collector take the old way.
Expected from the instruction counts: 0.2-0.4 ms (DR), 0.1-0.3 ms (TUT). Tests: test_gamefast axs (120,000 casts, half on kept marks), test_proxy (600 worlds).
On / off on one disc: hold `sw_last.busy` (+8) at 1.

## hw-prep4 (2026-12-24): packets written and closed in one step, matrix wrappers in place, no VU0 register file but vf10
What the functions cost before, ms an update by the cache model (DR = hw-prep-n7 | EGB = hw-top egb_w0_lod4h), calls an update in brackets:
Matrix4_Multiply .42 (223) | .59 (346); packet close 0x537B60 .26 (633) | .44 (907); UNPACK packet 0x537D40 .15 | .28; GS packet 0x538210 .13 | .26; matrix copy .13 | .25; dma_chain1 .78 | 1.39 (not touched; now hw-tight's).
- A packet of known length no longer goes through open, copy and close: 0x537960 / 0x537B60 are left for packets others fill. The copy on the SH-4 (Flycast, gspacket_sh4.sh): 5 qwords 626 -> 310 ns, 12 qwords 1,328 -> 581 ns.
- Matrix4_Multiply writes no VU0 register but vf10: 175 cycles a call (mat4_eq). Who reads what: tools/vu0_live.py (lists 29 functions and exits 1; it is a list to judge, not a gate).
- Closed: mips_resolve (.10 | .14, 784 calls at EGB, about 36 cycles each).
- vf10 claim checked by running the 29 listed functions with other leftovers (review): 26 the same memory; 0x5B0FF0 / 0x5B1388 differ in fourth lanes only, their caller 0x5B1620 never; 0x5AAB38 in 1 of 796 runs (a y lane stored at 0x5B0458), a dependence the original has too. For 0x5B3F70, 0x5B2E90, 0x5AFA40, 0x5AAB38 many random runs broke off (188 to 796 valid ones).
Night of 2026-12-25, comparisons with the originals only (no controls, no game run, no timing; the ms are estimates):
- d2d78889b chip draw passes 0.2-0.4 ms; e427e5e51 + 87cae3667 palette matrix kept in VU memory 0.1-0.4; 6f13f2bc0 object draw set-up in one native 0.05-0.15.
- dc_matobj.c: d8bb87a37 object transform 0x1EF2E0 0.1-0.25 at Dragon Road; f27117745 area flags 0x2DADB0 0.1. Left out: the vector helpers 0x1F9590, 0x1F9600, 0x1F9670, 0xDB420, 0x1FA590, 0x1FA620 (633158fda), natives in src/game/asm_c already.
- Closed by reading: projection set-up 0x521160 / 0x521B10 / 0x528C40 is kept for 8 views already (dc_gfx_policy.c); material 0x52AF30 already native, the game leaves out repeated materials itself.
State 2026-12-24 23:45 (tomorrow's first batch):
1. Done: th-matobj, th-gspacket, th-drawsub, th-particle, gspacket_sh4, drawsub_sh4, mat4_eq pass; review: no fault.
2. Not done: no game run, no timing; th-gamefast was stopped before its first result (this branch does not change dc_gamefast.c).
3. Next: `tools/prof/pair.sh p4n hw-c19 p4b > build/pair.log 2>&1` (build, base, Dragon Road + Egg Base, ab.py); needs 2 GB on the Deck. The script itself has not been run yet.
4. Expected, an estimate and not a measurement: 0.3-0.5 ms at Dragon Road, 0.5-0.9 at Egg Base.
5. Then ship, `sh tests/asm_c/test_gamefast.sh`, and add hw-rtimeout to ~/.deck-retired on the Deck.
## hw-sys3 (2026-12-24): interrupts, PVR DMA, sound thread, pad thread. NOT run in the emulator or on a console yet

Estimates are the cache model's (t18, Dragon Road, x 1.14). The KOS, sound / IOP and memcpy groups together were 6.4 / 7.2 / 4.3 ms an update (DR / EGB / TUT), of which ~0.7 ms profiler
interrupts and serial and ~0.4 ms the overlay of PROF discs: neither is on a game disc.
| What | Where | DR ms an update |
|---|---|---|
| Holly interrupt: one status read, set bits only; uptime clock with one counter and one flag read | src/platform/dc_kosfast.c | -0.15 |
| PVR DMA (~48 an update) started and ended here, same registers, values and order as KOS; an end event without a DMA is dropped (KOS would read through NULL) | src/dma/dc_dma.c | -0.25 |
| SNDFI sound thread passes idle voices and channels in two small loops | src/aica/tools/irx2c.py | -0.17 |
| "Is ENVX 0?" (15-23 an update) answered without the channel monitor while a voice cannot have ended; no wait shortened | src/aica/aica_sd.c `aica_sd_sounding` | -0.1 |
| Pad frame written at the game's read in steady play; the vblank wakes no thread | src/platform/dc_rpc_pad.c, dc_padread.c | -0.07 |
| Sound thread's clear loops store and mark only what is not 0 already: the status copy to the EE compared 211 groups an update for 0.8 that differ | src/aica/tools/irx2c.py | -0.1 |
| Stream worker: no lock for an empty slot | src/aica/cri_adxt_dc.c | -0.01 |
Host tests: tests/aica/host_sounding.c (540,000 polls, 0 differ, 70 % without a read, 3 broken copies fail), of the idle and clear loops 400,000 and 300,000 states, 0 differ (loops and tests since replaced by hw-critick2, host_sndf.sh). The first two and the
pad change are checked by reading only. A motor command (its SIF transfer) wakes the thread at the next vblank, as before.
Open: CRI lock pairs (85-106 an update, ~0.4 ms) are mostly the server ticks that hw-critick leaves out: profile again on a disc with it before touching. The rest of the IOP path (EE to IOP SetDma, ~0.11 ms)
is spread over hundreds of instructions, no lump.

## hw-opb2 (2026-12-24, base hw-c19 2cdfc4890): fewer entries read by tz_pass; opb check and HUD looked at
| Item | Result |
|---|---|
| Far entries of a strip run up to the near batch and behind it (`far_to`) | far_eq, 20,000 random runs with 2,902,687 entries: marked 1,264,154 -> 2,664,773 of 2,732,047 possible, 0 wrong; the broken copy 18,937 wrong. The game's gain is NOT measured (tz_pass is 1.07 ms in DR, 1.50 in EGB: the upper limit) |
| `ta_opb_est` 0.6-1.6 ms | stays. Mostly the emulator: its TA_NEXT_OPB stands still, so everything is read; with a register that advances 0.13-0.14 in EGB (hw-opbest, which also shows that the bound without reading fails) |
| HUD "2.0-2.4 ms" (c18 table) | measured before 7e23cf8a4; that commit's own figure is 1.84 in DR with the GIF side. Of 31 scenes an update 27 leave at once, 4.5 are evaluated, 1.3 of them because their time runs backwards against the last step (`dt * last < 0`), which evaluates all 15 channels of every cast again. Which scenes: open (counters on hw-opb2-dv ff3a7861a) |
## hw-critick2 (2026-12-24): the SNDFI sound thread reads only what is in use (src/aica/tools/irx2c.py, iop_env.c sif_copy)
Dragon Road n5 cache trace (6.33 fields an update), us per update: sndfi_call 556, IMP_sifman_7 174, n_chan_status 107, F_0ffdc 105, n_status_clear 100. The thread runs 200 times a second (the copy 100) and read all of it every time, used or not.
- 48 notes (44 bytes apart) and 48 voices (48 apart): n_note[] / n_voice[] say which may be in use, set from the store marks (iop_dm, now also over the voice records), cleared by the loops themselves. A record not in use is not read. The sequencer's own loop over the notes (0xffdc) is left at once when none is in use (the game's banks hold no sequence).
- The clear of 256 + 96 flag bytes touches only groups stored to, and marks only what it changed: the copy no longer compares those 33 groups each time.
- The mark scans of n_chan_status and sif_copy go a cache line (32 marks) at a time.
Host cache model of the driver (3,000 frames, banks of stage 1): 1,074 k -> 358 k misses; 223 k of the rest are up to 28 voices in use there. Size +836 B text, +132 B bss. Not timed on SH-4; estimate from the trace: ~0.6 of the 1.04 ms at 6.33 fields, ~0.3 ms at 3.19.
Other loops of the sound path in the same trace: nothing else runs over unused records for more than ~0.02 ms (func_00698AC0 0.017, func_00698D90 0.014); dc_rna_setdma 0.16 goes with the quiet CRI ticks (hw-critick).
The request table is no fixed scan: only waiting entries are read. The host tests had written its count as two bytes (n + 256 n), which made it look like one (the "lead" of hw-critick); they write a word now, as the game does.
Proof: `tests/aica/host_sndf.sh OLD NEW` (libsd calls in order, EE mirror after every copy, --check build, 12 mutants).
## hw-solver (2026-12-25): Havok's constraint solver 0x5B3F70 native (src/game/asm_c/hk_solver_005B3F70.cpp). ms NOT measured yet

The solver keeps a constraint's two bodies in VU0 registers and gives six of its 21 schema types to VU0 micro code. Translated, each start copied all VU0 registers three times:
9.7 ms an update at Arid Sands and 5.3 at Rooftop Run right after GO (cache model, c18n disc; 0 in the other windows). Starts an update there, by kind (Arid Sands / Rooftop Run):
contacts 137 / 63, friction circle 98 / 46 (two starts each), two contacts 20 / 25, friction with turning 16 / 14 (two starts each).
Now one loop that works on the bodies in place, all types, and the end of each step (damping, rest, summed velocities). 14.6 KB of code for the translation's 26 KB.
Reads step a pointer behind an empty asm: with constant offsets GCC kept a pointer to every field on the stack.
Same bits, also in the element an impulse goes to (the one before, at the next start) and in vf15 / vf17. Not kept: the other VU0 registers.
Expected from the instruction counts: 0.5-1 ms left at Arid Sands. The counts are from before the VU0 flag fixes (contact clamp, friction limit): measure again.
Test: tests/asm_c/test_hksolver.sh (th-hksolver): random schemas of every type incl. extreme values against the translation and its micro program; CALLS=file compares recorded calls.

## hw-solver (2026-12-25): Havok contact path native. ms NOT measured yet
- Contact rows 0x5AFA40 (`hk_contact_005AFA40.cpp`): expected 1-2 ms at Arid Sands, 0.6-1.2 at the EUC stage.
- Dispatch 0x5F4B60, 0x5F4ED0, 0x5924C0, 0x5FFB40, 0x5FC650: expected 0.5 / 0.3 ms.
- Penetration depth 0x61BD00 with seven helpers (`hk_depth_0061BD00.cpp`) and closest points 0x620D10 (`hk_closest_00620D10.cpp`): the model gives the originals 0.9 / 0.45 ms, about half should go.
- Result pass after the solver 0x5B71C8 (`hk_export_005B71C8.cpp`): the model gives the original 0.17 / 0.09 ms, about half should go.
Tests: th-hkcontact, th-hkagents, th-hkdepth, th-hkexport: random calls against the translations. Not done: an SH-4 run, the game, recorded calls.
| HUD "2.0-2.4 ms" (c18 table) | measured before 7e23cf8a4; that commit's own figure is 1.84 in DR with the GIF side. Of 31 scenes an update 27 leave at once, 4.5 are evaluated, 1.3 of them because their time runs backwards against the last step (`dt * last < 0`), which evaluates all 15 channels of every cast again. Which scenes: open (counters on hw-opb2-dv2 9ca71b1e6) |
| HUD: `0028B990` called only where it changes the value (channels 1, 2 of text / picture casts) | 183 of its 212 calls an update (DR) gave the value back as it was. About 0.08 ms from its profile (0.066 for 212 calls, and the calls), an ESTIMATE, no run. test_csdfast.sh runs the translated 0028B990 for every call left out |

Next: (1) build hw-opb2, a DR / EGB pair against 2cdfc4890, cuts at 0x2E / 0x4E must be the same; (2) hw-opb2-dv2 9ca71b1e6 (stats build, DR + EGB): "DZ2" = what tz_pass still reads and why, "DZ4" = casts placed / tinted
again with equal results, "DZ3" = the scenes whose time runs backwards; (3) from DZ3 / DZ4: a scene that alternates between two times is evaluated for nothing or for a reason (up to about 0.6 ms, all evaluation together);
(4) TR runs read only for their colours, if DZ2 shows many: the writer knows its smallest alpha.

### Next: rays that hit nothing (recorded 2026-12-24, NOT built)

TUT, 56 updates: 12.3 game rays (func_001F2890) an update, 37.8k cycles each = 2.3 ms; 593 of 713 hit nothing, and a 0.3-unit ray with no hit still costs 34k cycles. No ray repeats, neither
in an update nor from one to the next: keeping results gains nothing. Five rays of func_001F2790 come in a row in every update inside a box of 0.28 x 2.0 x 0.28 and always miss
(~0.85 ms), three of func_00201EA0 likewise (~0.4 ms).
Idea: one box query around the first ray (broadphase + the native MOPP box walk 0x630FE0); if nothing that passes the filter is in it, later rays inside the box miss at once, as long as dc_sw_key
says that the lists have not changed. To prove: the box walk never leaves out a triangle that the ray walk finds; a body that moves always clears dc_sw_key; same filter word.
A ray's instructions (trace tutt_hs5, before hw-sweep, 25.2k): func_00611EC0 6.9k, func_0062F5E0 (MOPP ray walk, native, 0.40 ms DR / 0.52 ms TUT) 6.4k, func_00587280 2.0k.
DR, 58 updates right after the start (he stands for part of them, so 5.4 rays an update repeat the update before): 12.5 rays, 19.1k cycles each; 621 of 745 miss, 185k cycles = 0.92 ms an
update; the same five and three in a row always miss. Not recorded: DR at full speed, night stages.
Open: hw-sweep ms pair (`build-px/sw.sh` on disc px4, Deck). Recordings and tools: dcport/runs/hw-proxy (rays_dr.log, rays_tut.log, tools.tgz, build-px-scripts.tgz).

## Interrupts, waits (hw-sys3, 2026-12-25, night). NOT run in the emulator or on a console yet, no ms measured

t18 trace, an update of DR / EGB (before hw-iopq and before the pad thread slept):
- Interrupt entries 227 / 290. Test builds only: PROF timer 60 / 68, serial 87 / 161. Holly 65 / 47: PVR DMA ends 48 / 30, PVR lists and render 9, vblank 4, maple 4, AICA DMA 1. Clock ticks 6. No event
  without a handler is enabled. An entry and exit costs 3.4 us (1.25 instructions, 2.2 cache misses), a DMA end with its handler about 6.
- PVR DMA ends: no interrupt for one that nobody waits for (d481a2a5c). Estimate -0.1 to -0.15 ms.
- Sleeps 36 / 40, about 11 us each: sound ticks 11 (hw-iopq takes most), INTC thread 7, pad 4 (gone in play), the rest the EE threads' gates. No uncontended semaphore sleeps.
- mutex_unlock searched KOS's sleep queue for a waiter each time (60 an update, 0.9 us); now only if one can be there. Estimate -0.05 to -0.08 ms.
- The perf line on the picture (dc_hud.c vbl) was the dearest thing in an interrupt: 0.39 ms an update in DR, drawn again at each flip.

## GS state on hw-sys3 (2026-12-25, night). NOT run in the emulator or on a console yet, no ms measured

- 7eff136e4 + 7705c03f2: `build_state` keeps what a state is without its texture (table `kt[]`, docs/PVR.md). 1.8 ms DR / 2.05 ms EGB an update before (t18 profile, 122 / 142 builds of 2,900
  cycles, half of it instruction-cache misses); 6,012 -> 3,348 bytes. Host: 292,000 builds equal, 12 controls differ. Estimate -0.6 to -0.8 ms.
- `dirty` says what changed (a bit per gs register, D_UPL a texture packet, D_ALL anything): a build with another texture only (55 %) looks at the texture and the order bits, the rest stays from
  `kl`; the four target registers are compared only after a write to them. Host: 43,900 builds equal. Estimate -0.2 to -0.3 ms DR / EGB.
- `list_ready`: what is missing in 1 call of about 10 (scene, segment, room, an ended list) is a function of its own, the header is written in place.
- Closed: waking uploads only when a draw needs them, found by overlap (hs5 traces: 42 % DR / 56 % EGB of the woken sets are drawn with, 33 % / 6 % overwritten before the next build): finding
  the overlaps costs what it saves, 0.2 / 0.05 ms net. hw-tex2's deferred packets (2b1db4d4d) are the better form of it.
- Closed: a whole GS state with its texture views as one memo (the texture changes in 55 % of the builds); the walk over the display list in func_000D2E10 (0.3 ms, all of it cache misses,
  prefetched since hw-prep4).
- Read but not taken: the packet writers of dc_gspacket.c / dc_nntex.c (0.7 ms) write whole lines with movca already; what is left there is the way over memory itself.

State 2026-12-24 24:00 (hw-hot):
- Run in the game: lanes + MAC flags + the 0x28B990 exit (disc vu0a against hot2). DR: 96 paired updates bit-equal, game thread +0.17 +-0.15 ms; tutorial -0.13 +-0.17 ms, physics 5.32 -> 5.23 ms; no faults.
- Not run before tonight's batch: the 0x5B6DE8 argument, the VU0 flag sources, every native after 0x392320. All us figures above are estimates; time them with tools/prof/ab.py --state on the batch disc.
- Next by cost (us an update DR / EGB / CHNn / TUT): 0x55C830 163 / 130 / 87 / 250 (sweep start; most of it calls), 0x542890 CHNn 298 (169 emitters), 0x545270 CHNn 121, 0x5826C0 66 / 45 / 53 / 123, 0x568BE0 70 / 45 / 31 / 135, 0x58E520 60 / 43 / 47 / 148, 0x59F660 46 / 37 / 33 / 141, 0x61E250 52 / 37 / 21 / 111.
- Written since (branch hw-hot2, not run in the game, not timed): 0x55C830, 0x59F660, 0x58E520, 0x592BF0, 0x568BE0, 0x5D9080, 0x542890, 0x545270, 0x54F640; square roots by FSQRT in place;
  per-site call caches in 0x6220A0 and the CSD lists; gamelink no longer drops 0x1F9590 / 0x1F9600 / 0x1F9670. Host tests test_phys2 / test_phys3 / test_anim / test_csdlists: 0 mismatches. In test_anim
  24 of 25 negative controls failed as required; the last (0x54F640 written over its own matrix) was not covered and is taken out. In test_phys2 11 of 27 have run since its last change; test_phys3 all 20.
- These single functions give 0.02 - 0.15 ms each; the whole translated rest will not bring 33 ms alone.
## hw-preplay (2026-12-24, open): code a play runs first is pinned in the last step of the load (0d465cc18 on hw-pins 3aa25e4fd)
What it does: docs/MEMORY_FIT.md 20.11, comment in `play_watch`, src/mem/dc_cold.c. Gate, set before the runs: load at most +0.3 s, longest update and disc re-reads in play not worse.
Base dd67fd4b0 (disc `pinb`, PROF=0 with stats, model core flycast-model-keep2, disc speed model on). Load and first 10 updates by the update counter (memtrace.csv, 16.7 ms steps), the longest from the "slow:" lines:

| scene | load | first 10 updates of play | longest update | read from the disc at the play start |
|---|---|---|---|---|
| Dragon Road | 11.86 s | 1435 ms | 573 ms | 3 microcode pages, 1 overlay page |
| 0x4E | 13.70 s | 1351 ms | 910 ms | 3 microcode pages |
| 0x2A (EGB act 1) | 11.53 s | 634 ms | 773 ms, at its second play start | 3 microcode pages, 1 code page, overlay code 157 ms, all at the second play start |

- Dragon Road and 0x4E ran twice: the second run is the first bit for bit. The same disc again shows no spread; another disc speed (FLYCAST_GDLAT=0) would. One run a scene is enough.
- 0x2A starts a second play without a new load (field 8291) and reads the microcode again there. Check that the new code covers this way in as well.
- Page copies by 4 KiB parts (2026-12-25, MEMORY_FIT.md 20.12) are a separate commit, not on `ppre`. Expected in play: copy time to about a third. In the base Dragon Road copies 147 pages in the first 2 s and 4 a second after, 0x4E 180 and 2.2, EGB 195 and 4.3. No run yet.
- **Not run:** the disc with the change (`ppre` = bedafe713, the same change on dd67fd4b0). Ended 2026-12-24 23:45 for the night's final builds. No merge before its figures.
- Two commits built one after the other in one Deck tree: with DECK_REF the files carry the commit's time, older than the objects, and make rebuilds nothing. Touch the changed files and compare the hashes of 1ST_READ.BIN.
## hw-repack (WIP, 2026-12-25): code pages of steady play, order file only
Steady page-ins are the largest single figure left at mission 105: 6.6-7.2 copies an update (pins in), about 14 ms at the model's 2.06 ms a copy. Everywhere else measured: Dragon Road 0.32 (0.7 ms), 102 0.2, 0x2E 0.
Cause at 105: code on 43 pages in 40 updates for 25 frames, 16 of the pages with less than 1.7 KB of code that ran. `coldall.py` places what a stage needs in 8 of 10 windows; what runs less often stays spread.
`tests/mem/coldfit.py` (with coldfit.c) puts everything any logged play runs on common pages and swaps functions until no stage needs more than --keep pages. First try on 11 cache simulator windows, not block logs:
all code they run is 962 KiB, 16 pages. Pages needed on average: 105 34.8 -> 24.0 (8 of them overlay and VU1), 102 24.5 -> 17, Dragon Road 21.9 -> 17, 0x2E 20.2 -> 19.
A stage left out gains nothing and loses 1-2 pages (105 left out: 34.8 -> 35.5), so every stage needs a log. No order file is changed yet, nothing replayed, nothing built.
Next: block logs of all stages (functions per 100 ms), kept with their ELF in MAINSTORAGE dcport/l2all/n1224 (scripts there too); coldfit.py on them; coldreplay.py --storm --stages old against new order, no stage worse; then one build, pairs at 105, 102 and Dragon Road.
## GS state on hw-sys3 (2026-12-25, night). NOT run in the emulator or on a console yet, no ms measured

- 7eff136e4 + 7705c03f2: `build_state` keeps what a state is without its texture (table `kt[]`, docs/PVR.md). 1.8 ms DR / 2.05 ms EGB an update before (t18 profile, 122 / 142 builds of 2,900
  cycles, half of it instruction-cache misses); 6,012 -> 3,348 bytes. Host: 292,000 builds equal, 12 controls differ. Estimate -0.6 to -0.8 ms.
- `list_ready`: what is missing in 1 call of about 10 (scene, segment, room, an ended list) is a function of its own, the header is written in place.
- Closed: waking uploads only when a draw needs them, found by overlap (hs5 traces: 42 % DR / 56 % EGB of the woken sets are drawn with, 33 % / 6 % overwritten before the next build): finding
  the overlaps costs what it saves, 0.2 / 0.05 ms net. hw-tex2's deferred packets (2b1db4d4d) are the better form of it.
- Closed: a whole GS state with its texture views as one memo (the texture changes in 55 % of the builds); the walk over the display list in func_000D2E10 (0.3 ms, all of it cache misses,
  prefetched since hw-prep4).
- Read but not taken: the packet writers of dc_gspacket.c / dc_nntex.c (0.7 ms) write whole lines with movca already; what is left there is the way over memory itself.

## hw-solver (2026-12-25): Havok contact path native. ms NOT measured yet
- Contact rows 0x5AFA40 (`hk_contact_005AFA40.cpp`): expected 1-2 ms at Arid Sands, 0.6-1.2 at the EUC stage.
- Dispatch 0x5F4B60, 0x5F4ED0, 0x5924C0, 0x5FFB40, 0x5FC650: expected 0.5 / 0.3 ms.
- Penetration depth 0x61BD00 with seven helpers (`hk_depth_0061BD00.cpp`) and closest points 0x620D10 (`hk_closest_00620D10.cpp`): the model gives the originals 0.9 / 0.45 ms, about half should go.
- Result pass after the solver 0x5B71C8 (`hk_export_005B71C8.cpp`): the model gives the original 0.17 / 0.09 ms, about half should go.
Tests: th-hkcontact, th-hkagents, th-hkdepth, th-hkexport: random calls against the translations. Not done: an SH-4 run, the game, recorded calls.

## hw-inittag (2026-12-27): program starts and masks in the tags. NOT run in the game, ms NOT measured
- Count in RAM dumps of Dragon Road (c20 disc): about 136 program starts and 26 masks an update, each a packet of one quadword: a cache line written, a tag, both read again. Now a code in the mesh's own tag, or a tag alone. Estimate -0.08 to -0.12 ms at Dragon Road.
## hw-solver (2026-12-25): MOPP tree walks rewritten. ms NOT measured yet
Box walk 0x630FE0 and ray walk 0x62F5E0 (`src/game/asm_c/mopp_*.cpp`): the model gave the literal versions 0.48 / 0.53 ms at PTR, 0.23 / 0.35 at EUC, 0.09 / 0.36 at SEA. Expected: a third to a half of that gone.
Box bounds 0x594AF0, box-box set-up 0x5F4700, island walk 0x6372C0 (`hk_boxaabb_*`, `hk_boxbox_*`, `hk_island_*`): the model gave the originals 0.42 / 0.25 ms at PTR / EUC; expected 0.25 / 0.15 less (the island walk ran an empty constructor over 256 points, 35 times an update). Not converted: box-box 0x605750 with 0x603330 (3,800 + 800 instructions, 0.22 / 0.15 ms).
Hull step 0x61AB00 with 0x61D200 / 0x61D400 inside, support vertex 0x61A8C0, MOPP starts 0x631CE0 / 0x592BF0 (`hk_epa_*`, `hk_support_*`, `mopp_start_*`, `mopp_rayq_*`): the model gave the originals 0.49 / 0.31 ms at PTR / EUC, 0.10 / 0.08 at SEA / MYK; expected about half of it less.
Motion step after the solver 0x5D66B0 native; shares its body with 0x5D46C0, which moved from dc_gamefast.c to `hk_motion_005D46C0.cpp` (pointer-stepped reads, shared parts `hk_motion_move` / `_rest` / `_spin` / `_clamp`). The model gave 0x5D66B0 0.108 / 0.057 ms at PTR / EUC (4 calls), 0 at SEA / MYK; expected about half less. 4.6 KB of SH-4 code for both.
## hw-kos21 (2026-12-27): file pages cut where the RAM pages start. ms NOT measured on the console
A page of a stage file that is dropped and read again: 31.7 -> 17.6 sectors, 1.11 -> 1.00 disc commands (the game's reader on the host, 107 pages). Estimate at 1.2 ms a sector: about 17 ms less for each such page (150 ms now); nothing in updates without one.

## hw-iopq (2026-12-27): register records in the DMA tags. NOT run in the game yet, ms NOT measured
- Count in a RAM dump of Dragon Road (older build): about 260 of some 400 register packets an update are one register or an equal pair: TEXFLUSH 78, FOGCOL 61, TEST_1/2 58, PRMODECONT 39, ZBUF_1/2 23, nearly all of a value that is set already.
- They cost a packet each: built (gp_words / gp_fill + gp_shut, estimated 0.5-1 us), read again and parsed (dc_gs_gif_stream 0.74 ms for 390 packets in the t18 profile, 1.9 us each). Now a tag only. Estimate -0.35 to -0.4 ms.
- Then the material packets (gp_regs): 171 packets of three registers and more, 1,058 registers, 206 of them new. By the rule of the code on two RAM dumps: 28 send nothing, 126 one to four records, 17 stay packets; of the 279 smaller ones 233 send nothing (before: a record each).
  Three later Dragon Road frames (ad0f): 138-156 packets of six registers and more, 22 change nothing, 85-100 change one; 294-350 cache lines written before, 117-135 with changes only.
  Estimate: 2-2.5 us for each of the 154 packets that go and 0.3 us for each of the 233 records: 0.35-0.45 ms at Dragon Road. Builds with statistics add a comparison tag for each packet that left something out, so they show less.

## hw-wave (2026-12-27): a block of a Havok wavelet animation decoded in one go (0x53FA20). NOT run in the game yet, ms NOT measured
- Only at night (the werehog's animations). Traces of 24 Dec, three updates each: 0.33 / 0.7 decodes an update of about 130 tracks = 0.62 ms (n3) / 1.26 ms (m60) by the cost model, about 1,960 instructions a track of 8 values (0x5465C0 270, 0x5469F0 395, 0x547380 1,164, 0x53FA20 130).
- Now counted from the code: about 400 instructions a track with 8-bit codes, 510 with others. No temporary buffers, the output's lines are taken with MOVCA.L. Estimate -0.4 / -0.9 ms an update in those two traces, most of it in the updates that decode (about 1.9 -> 0.5 ms each).
- Values bit-equal to the original's but for the sign of a zero (th-hkachunk, random blocks). Not converted: vector / matrix / quaternion leaves 0x516E00-0x519000: 0.2-0.39 ms together, mostly minimal code already, at most 0.1 ms to gain.

## hw-tabatch (2026-12-27): kept meshes read from their record. ms NOT measured
- Two passes: header, uv, fog, colour and alpha table of a kept mesh come from its record, not through the present state and back; the GS vertex registers once behind the last mesh. Estimate -0.05 to -0.1 ms an update.
- VU1 program change (`pm_map`): the resident list is no longer moved up by one entry. The model gave dc_vu1_prog with it 0.11-0.17 ms in five places, 0.38-0.61 in the other five; the part saved is not known.
- TA lists equal on 48 frames of four corpora (tests/pvr/run_eq.sh, 1,608 lines). Both sides must run on one machine: one ELF gives 1,314 different lines between the Deck and the laptop.

## hw-sys3 (2026-12-27): sound, IOP, PS2 kernel, what is left of table-c19's 1.8-3.2 ms. ms NOT measured
- c20 by function (cache model x 1.22, one window each, 0x2E / 0x06): 0.94 / 0.60 ms an update for the whole layer. The vblank check of dc_critick.c 0.33 / 0.15 (with dc_rna_quiet), threads and mutex wrap 0.17 / 0.10, FlushCache and its
  purge 0.09 / 0.06 (gone in c21), INTC thread 0.09 / 0.06, sound driver with its IOP side 0.05 / 0.10, the rest below 0.05 each. Switches: about 47 sleep / wake pairs a second, one a main loop.
- The vblank check read 319 cache lines a tick, about 190 of them slots nobody uses. Now the slots in use are known by a bit; the 11 create functions say when to look again. Estimate from the line counts: -0.2 / -0.09 ms an update.
- Test: th-critick; new in it: every store that takes a slot falls inside a create function, every used slot has its bit; without the notes it fails. The disc file's create function (0x6B9850) runs in none of the sessions.

## hw-quad2d (2026-12-27, base hw-kernm dbe10778a): 2D quads at depth 1 stay in quad_run
c20's cache trace of 0x06 (aa48), start -> x 1654: the drawing side grows by ~2.8 ms because of 2D quads in GIF packets (quad_run 56 -> 251 calls an update), at the same us a call. 88 quads were drawn
one a call; 142 calls ended at the depth test (Q = 1, depth ~1: a sample of the depth fit) and ~128 quads went one by one through fast_ready / packed_fast.
- quad_run takes such a quad when Q = 1 lies inside the fit's known range (or the state takes no samples): the sample changes nothing there. Outside it, the general way as before.
- The tag comparison ignores EOP, so a packet's last quad stays in the run.
Host: tests/pvr/quad_run.sh, 409,251 quads (23,070 at depth 1) equal to the general way, controls fail as they must. Estimate ~-1 ms at x 1493-1889 of 0x06, ~0 at its start; NOT measured.

## hw-camset (2026-12-27): the scene camera is set up once, not twice (0xF60E0). NOT run in the game yet, ms NOT measured
- Counts, c21b statistics build, stage 0x06, cache model: 0xF60E0 3 times an update standing, 11-12 moving (0x4D59D0 / 0x4D5DC0: an object with its own camera, three passes). Camera set-up in all 0.25 ms standing, about 0.8 moving, with 0x29DA80 (0.05 / 0.17).
- Estimate: half of 0x521160, 0x521B10, 0x528C40 and 0x29DA80 of these calls goes, and most of the view and planes by the kept ones: -0.3 ms moving, -0.07 standing.
- Model draw preparation otherwise: about 45 functions, none above 0.5 ms. Families (start / standing / highest): mesh set loops .66 / .96 / 1.07, materials .56 / .94 / .99, object tests .47 / .78 / .94, posed trees .48 / .58 / .90.

## hw-ringlit (2026-12-27): rings share their light. ms NOT measured, not run in the game yet
- Every ring has the same rotation in an update, only the position differs, but each drawn ring had its colours and its environment map's u v worked out anew. Now dc_strip.c light() keeps them (LK, 128 vertices) when a lit,
- hw-samelit (2026-12-28): the light and colour matrices of a lit rigid mesh (lights(), rows_more) are kept too while only the matrix at 508-511 changes: such a change and the noted init after it move the upper half of dc_vu1_kgen (DC_KGEN_MAT), everything else the lower. c24 trace, EGBd running: 40 calls an update, lights 0.15 + rows_more 0.11 ms of the model; expected gain about 0.2 ms there, 0.05 in SEAd and CHNn. ESTIMATE, not timed.
- Tests: note_eq.c kept_eq (host): 120,320 of 199,992 lit meshes with kept lights, 0 differ from new ones, two controls fail; run_eq 0 of 52 frames differ.
  environment-mapped mesh comes with the constants of the one before it in the same picture, and copies them for the next. Positions, depth and fog are still worked out for each ring: sharing them saves nothing (one transform a vertex either way).
- The kept values are bit for bit those worked out anew. Key: normal, uv and colour matrices, alpha word, picture number; per vertex by the record's address. A mesh with a second uv matrix is left out.
- Estimate from the cache model of 0x06's start (about 20 rings drawn, 2,203 vertices): dc_lit_e 0.34 + dc_skin_c 0.21 + light 0.04 ms, copying about 0.13: -0.45 ms an update, 0.024 a ring. Nothing where no ring is in view.
- Counted in the display lists of three real 0x06 frames (RAM images, not a run of this code): 12, 8 and 12 rings of 113 vertices sent, one behind the other with equal constants, so 10, 6 and 10 are copied (1,130 / 678 / 1,130 vertices):
  about -0.24 / -0.14 / -0.24 ms at 0.024 a ring. The -0.45 above needs 20 rings in view. The first ring of a picture sets the key, the second is kept.
- Test: tests/vu1/light_memo.sh (host): 519,838 batches, 91,470 from the kept colours, 0 differ; 9 negative controls fail. The assembly loops are stand-ins there; real rings not compared.

## hw-ringrow (2026-12-28): rings one behind the other are drawn in one go. ms NOT measured, not run in the game yet
- Kept lit meshes (dc_tp_t) whose records differ in the matrix alone (dc_strip.c in_row: mesh, state, lights by content, every batch wholly inside) are marked DC_TP_MORE and drawn by lit_row: one header and one run;
  each ring has its matrix (gs_pvr_vu_run_mat) and its batches turned away. dc_lit_m writes positions and light()'s kept words in one pass, 16 cycles a vertex by count.
- Before: 85 us a ring in the strip stage, 39 us on the state side (c27s trace of 0x4E, measured). ESTIMATE with the loop: 45-50 us in the strip stage, 0.35-0.9 ms an update with 11-25 rings.
- run_eq on 865979121, 52 frames, 1,308 meshes in rows: the number of visible triangles is the same in all of them, another sum in 7, 14 and 15. 7: the fog word under a header without one, which the PVR does not read.
  14 / 15: 100 triangles with another depth: a mesh that changes the drawing path half way, in the old program as well; where depends on how full the pool is. A copy of the draft without the comparison of the lights failed in 10 frames.
  NOT covered: batches turned away (the corpora have no directions of faces). pvrtest_run.c rounds u v to 16 bits before its sums: ta_pack does so or not by how full the vertex memory was.

## hw-kos21 (2026-12-27): cold code that runs all the time on one page, 48 functions resident. Host replay only, NOT run in the game yet, ms NOT measured
- Replay of c20 block logs, 25 frames, one pass, page copies in play, old -> new cold_order.txt: boss 0x2E (104 s) 7,233 -> 502; stage 0x11 section 2 (5 tries) 7,855 -> 1,703. Disc page-ins: play 2 -> 0, loads 24 -> 3. The order was learned from these logs.
- Learned without them: stage 0x11 7,367 -> 6,943, the boss 14,846 -> 20,666 (worse; mean of 6 settings). 0x18 area C has a serial but no block log: not replayed.
- 45 more functions resident (hot.txt), same logs, mean of 6 settings: 1,496 -> 1,269 and 877 -> 785.
- Correction to 1e9e49037 (0x62F5E0, 0x630FE0, 0x5D46C0 resident): "page 79 came in 255 times" is a counter that stops at 255, so at least 255.
## hw-kern2 (2026-12-27): a plain mesh's batches in one call of the vertex loop. ms NOT measured
- Before: a call a batch (prologue, a first vertex alone in the pipeline, epilogue, about 100 cycles). Now a word a batch in a list, up to the chunk's end; the next batch costs the loop about 6 cycles, collecting it about 30. Estimate -0.2 ms an update in the dr corpora (400 batches), -0.4 to -0.5 in play (about 900).
- TA lists equal on 48 frames of four corpora (run_eq, 1,608 lines), entries equal to strip_run's on 10,000 random meshes (far_eq). Only plain_go's meshes: strip_run, cut and second-layer batches still have a call each.

## hw-whole (2026-12-27): strip_run asks the whole mesh's sphere first, and only the edges' planes where only an edge can say anything. ms NOT measured
- `whole` (was the head of `keep`) answers for every rigid family: nothing to draw; every batch inside; only the drawn area's edges cross the mesh; look at each batch. strip_run (lit, 16-bit, two layers, meshes the queue refuses) made planes, dc_near_p and range for every mesh: 0.97 ms an update for 186 meshes in c21c's night windows (stage 0x4E, cost model), plus seven tests a batch. The second layer takes the first one's answer.
- `edge_planes`: such a mesh needs only the planes of the edges its sphere crosses (most often one): no dc_near_p, no range, and `over` tests a batch against those instead of seven. plain_go too. By counting instructions about 4 of the 5-6 us a mesh and 30 cycles a batch.
- Estimate -0.2 to -0.5 ms an update in stages with many lit or two-layer meshes; the share of whole meshes there is not known.
- Also here: a plain mesh behind an open batch in the same state goes the two-pass way (its own commit).
- A batch near the camera or with the farthest depths asked gs_pvr_vu_fuse_done for its depth range every time; now only if it lies beyond the range known (`beyond_q`, two products in place of two divisions and the call). 0x06 late (c21b, cost model): 275 batches an update asked, none lay beyond. Estimate -0.3 ms there, up to -0.5 late; it overlaps with what whole meshes save, do not add the two.
- `strip_run`: batches that need no look (inside, no new alpha minimum, in the same chunk) go to the vertex loop, the light and the depth loop together, as plain_go's do; lights in groups of up to 64 vertices. Stage 0x2E (c22, cost model): 578 batches an update in `runs`, about 240 cycles each besides the vertices. Estimate -0.4 to -0.7 ms there; lit, environment-mapped and two-layer meshes everywhere.

- `strip_run` behind an open batch of another state (a second layer, a mesh with culling: 56 of 58 runs an update in stage 0x2E, c22) asked for state, room and drawn area in four calls and made all constants twice. Now `gs_pvr_vu_run` and `gs_pvr_vu_run_open`
  as for the first run of a state, and of the constants only the lights' part (`lit_k`): the matrix stays for the next layer. Estimate -0.2 to -0.4 ms in 0x2E. Such runs may now also take the PVR's fog table and 16-bit u v.

## hw-uvpf (2026-12-27): uv16 fetches ahead. ms NOT measured
- Start of Adabat night (0x4E, c21c, cache model): scenes near the vertex buffer's end; uv16 reads about 8,000 vertices an update, a cache line each, and waits 0.50-0.54 of its 1.3 ms for them. Now the first round prefetches two vertices ahead, as strip_look does.
  Estimate: at most -0.5 ms an update there; nothing in scenes that need no 16-bit coordinates (0x4E from 9 s on, 0x06). Output cannot change (a hint only).
- tz_pass (4.4 ms raw in that trace) is not the present code: that disc is older than 8c2939aa5, which leaves far and near strips unread. To be counted again on the next disc.

## hw-posekeep (2026-12-27): a tree posed for every pass of a picture is walked once. NOT run in the game yet, ms NOT measured
- The object with its own camera is Chip in the talk box (TChipTalk's clConsoleModel): only while a hint is shown, not whenever the player moves. Passes: 0x4D5730 clears the depth and draws the opaque sub-objects (0x301), 0x4D5780 type 0x304, 0x4D57C0 the translucent ones (0x302); a fading Chip draws all three in the last. The passes draw different sub-objects, but each poses the same skeleton with the same camera.
- Counts an update (c21b statistics build, stage 0x06; start / h4 / h5 / h6 / standing): trees posed 6.8 / 6.8 / 7.4 / 12.4 / 7.0, nodes 65 / 86 / 79 / 134 / 82, about 5 us a node; three of the trees are Chip's while he talks.
- Estimate: -0.08 ms while Chip talks, 0 otherwise. Posed and then culled: none, every caller tests the object first.
- Object tests 18 / 33 / 31 / 53 / 50 an update, about 30 of the 53 answer "outside". The sphere is tested first; the box only for nodes marked for it, without a sphere before it. While the camera moves no answer can be kept.

## hw-nodes (2026-12-27): matrix of one node 0x527500 native. NOT run in the game, ms NOT measured
- The original calls itself for every node above the asked one and takes four calls a node (translate, turn, scale, flags); now a loop with the kernel of the tree walk (`ds_node`), bit-equal. Bent arms and legs (flags 0x1E000) stay with the original.
- Nodes an update in the traces of 24 Dec: 60 at MYK night, 13 at EGB, 2-3 elsewhere. Estimate 4-4.6 us a node: -0.25 ms / -0.06 ms / about 0.
- Looked at and left: FTRV for matrix products that only feed drawing (0.03-0.06 ms): other bits than the exact product, so two passes over one mesh could differ in depth.

## hw-posekeep, small objects' class (2026-12-27). NOT run in the game yet, ms NOT measured
- The object test reads the owner's class name (vtable, type, name: three cache lines, up to four compares) for every object: 48 / 42 / 129 / 120 strncmp an update (h4 / h5 / h6 / standing). The answer is now kept by vtable while the class is tested in every picture. Estimate -0.03 ms at h4, up to -0.08 at h6 and standing.
- Not worth code: list sorting (4-5 sorts, under 0.01 ms in all); the matrix product before a test that answers "outside" (about 25 x 1.4 us at h6, 0.035 ms: the scale taken before the product is not bit-equal, so the answer at the edge could change).

## hw-event (2026-12-27): play code that runs only on an event is read ahead (tier event). NOT run in the game yet, ms NOT measured
- What costs: a code page from the disc in play is 0.12-0.2 s. In 18 c21b serials 98 such reads were of tier rare: springs, dash rings, quick step, homing attack. Apotos 0x06 at x 722 (dash ring): five in a row.
- `tools/cold_event.py` writes `#tier event` (between warm and rare) of src/mem/cold_order.txt from the program itself: the functions of those moves, the player's classes, the object types the stages' set files name,
  three calls deep; `--learn` puts what runs named in front. 4,639 names, 651 KiB. One list for all stages: every stage with a set file has something on every page of it. The other tiers did not change.
- Held out (no run learned from): 75 of the 98 reads lie in the tier; for the two newest runs, 31 of 40, but that dash rings and quick step go first was decided after seeing them. With --learn all 98, which proves nothing.
- Layout with the objects of c22 (coldsplit.py, no link): event 40.49-50.67. The first 32 KiB, all learned functions, lie on page 40, which warm_load reads anyway; ten pages are left for the read-ahead.
- Pager (dc_cold.c next_keep): after the next and warm tiers and the enemy overlay, one page at a time, 500 ms apart, only while the drive is idle, over slots of file pages nobody asked for; two tries a page and play.
  Demanded pages, the stage list's read-ahead and the raw tier take the slots back at once. A stream that asks just after such a read began waits for that one read.
- The order file and the pager go together: without the pager change warm_load reads the ten pages in the load too (estimate +0.6 s).
- Two c23 serials the list was not made from (late 0x18, 0x4E): 21 disc page-ins of code in play, 10 of them of functions that were in rare, all 10 in the tier. 0x18 is a stage --learn had seen in an older run.
  The other 11: 5 next, 2 warm, 4 VU1 microcode and head. In late 0x18 only 5 slots held file pages nobody asked for, 0 after 20 s: little room for the tier there.
- Host tests: l2policy and l2file_host pass on the merge with hw-c23 6c40be2de. Controls on 9513d1732 (rank, try limit, idle check removed one by one): l2file_host fails on each.
- Open: page-ins of 0x4E with and without the tier (until 4 file pages are asked for, the tier may take up to ten slots of file pages not asked for yet), load time, a run through x 722.

## hw-vu1page (2026-12-27): the play's VU1 microcode is one page, not four. NOT linked, NOT run, ms NOT measured
- The list still had the microcode of g67, before the native versions. In all c22/c23 serials with a play `fb 0` (no native version ever fell back) and the translated programs ran 0-0.35 % of the runs outside 0x2E
  (0 in 0x07, 0x3C, 0x4E, Dragon Road), 1.2 % in 0x2E. Yet first_pages read pages 79-81 at every play start and pinned them: three frames, up to three seeks, again after a restart. Page 82 (a80b1877) came from the disc in play.
- Now `[__cold_vu1_play, __cold_vu1_play_end)` holds the eight programs without a native version that a play was seen to run: 64,000 B by section size. coldsplit.py starts them on a page if they would cross one, and prints where they lie.
  Natives' translated versions left the list. On the page behind, not read ahead: 82b9cf29 (0x2E, 0x58), 404d6534 (night 0x4E on c21c / c22), 8a6fabee, 755c86fc and the bosses' 95a108bb (older discs only); then bca5ca92 (boss)
  and three that no log names.
- Expected, not measured: two frames less pinned in a play, two reads less at each play start and restart, none in play for a80b1877. A play that does fall back, or runs a program not listed, pays one page read.
- The programs come from 93 serials (c20 to c23 and the draw distance runs before them), which do not reach all 45 stages.

## hw-afssize (2026-12-27): the size of a file is known at its open. NOT run in the game, ms NOT measured
- The game opens a file, asks its size and allocates in the same update. The size stood only in the entry's header on the disc (stored sizes are packed sizes), so the size query, or the read, waited for the
  drive on the game's thread. In play that hits every area start: with the pictures of six c23 starts 170-230 ms where two files open (0x07, 0x18), 0-117 ms in the others (upper bounds).
- ONEPS2.AFS now carries a list of all inflated sizes behind its table (10 sectors for 4,783 entries; the data moves back by as much). It is read once with the table, at boot (one read of 20 KiB, no seek), and lies in
  bits of the resident table that were free: no RAM. Over all 4,783 entries of the c20 disc: largest start sector 100,766 (17 of 20 bits), largest stored size 2,236,765 B (22 of 24), largest inflated 3,322,304 B (22 of 25,
  every one a multiple of 32). The reader and the builder refuse an archive that does not fit.
- `ADXF_ReadNw` of the game no longer waits for the header either: the job does, on the worker. The game polls the status in any case and ignores ReadNw's result.
- Checked on the host: for all 4,783 entries of the c20 disc the listed size equals the header's (the real first sectors behind a rebuilt table). tests/gdrom/adxf_async_host.sh runs the Dreamcast half on threads:
  stored entries, unlisted sizes, an archive without the list, pieces, Close and Stop at any point, a first read that fails (game and music), eight files at once; six controls.
- The time until the data is there does not change: only the game's thread goes on meanwhile. .text +946 B.
## hw-fxlazy (2026-12-27): effects are set up and stepped only when drawn. NOT run in the game yet, ms NOT measured
- Adabat night (0x4E) against Shamar night (0x48) at 9 s, statistics build c21c, calls an update: effects updated 23.6 / 6.8, effects drawn 6.4 / 2.5, emissions set up 5.0 / 0.5. The update costs 1.52 / 0.18 ms (0x1054A0 with all it calls; 2.25 ms at 4 s), of it 0.82 ms set-up at about 0.16 ms an emission.
- Not drawn: effects outside the view (0x243870), and the ones the graphics policy leaves out (1 in 3 drawn above four effects), which it did only after the whole update.
- Now the update keeps ages, numbers, lifetimes and the random generator; the draw (0x101E20) does the rest of the set-up and the steps a node is behind. A node that dies unseen costs neither. Effects that end their emission (0x1054A0 frees the emitters) are set up at that moment.
- Estimate for 0x4E: -0.9 ms at 9 s, -1.3 at 4 s (share of undrawn effects 73 % / 79 %, taken as the share of the nodes too). An effect that comes into view pays its nodes' steps in one picture, at most their lifetime (15 to 75 steps in the RAM image). Same work as before for an effect drawn in every picture.

## hw-rings (2026-12-27): rings too small to see are left out before their set-up. NOT run in the game yet, ms NOT measured
- Stage 0x07, standing still in the last area against the start (traces k07.1 / s07, statistics build c21b, 3 updates each): 61 / 12 rings an update in the list; at the end 47 of the 61 left it for their size (1.5 pixels, 0x5339B0) after they had been tested, multiplied and set up (0x518E40). Rings cost 123,000 / 48,000 instructions an update, 46,000 / 34,000 of them the drawing itself; about 1,300 a ring before it.
- Now 0x41D8B0 (a ring's draw) and 0x41C2F0 (the list's draw) are natives in dc_nncull.c: the product with the view is made once, straight in the palette; the size is judged from it, for one scale a kind; the library's node set-up runs for the last ring only (a model of one node that adds nothing). Another model, mode or projection goes the old way.
- Estimate: 1,300 -> about 350 instructions a ring; late 0x07 about -0.4 ms, every stage in proportion to the rings in view. Same rings drawn, same order, same matrices.
- Size test for whole models under 1 pixel, counted and NOT made: the captured pictures of 0x4E (4, 9, 14 s) hold 18 vertices in draws up to 2 pixels; 0x06 (hop6_a) 1,137, of which at least 868 are Sonic himself, 88 units from a far camera, 2 x 3 pixels, 2,988 vertices in 6 draws: he has to stay. Enemies and gimmicks under 3 pixels in radius already leave (dc_nncull.c, "Small objects").

## hw-nearest (2026-12-27): the nearest path point without working out every step. NOT run in the game yet, ms NOT measured
- 0x238880 (enemies that follow a path; four classes, up to 100 units before and behind in steps of 1): late in stage 0x07 two searches an update with 65 steps each, 0.22 ms (table), 54,000 instructions an update; at the start none.
- The path is straight between two nodes, so a step's distance to the enemy is known from below; the step at the cursor is worked out first, others only when they can beat it. Same result bits; closed paths, other path classes and the first 64 points (debug list 0x885630) go the old way.
- Estimate: -0.17 ms late in 0x07.

## hw-restart (2026-12-27): what a restart after a death runs stands together. NOT linked, NOT run, ms NOT measured
- Three restarts in late 0x18 (c22 twice, c23) read 25 code pages from the disc, each with a seek, 0.9-2.9 s a restart. 17 of them lay past the tier warm, all at functions that no log had seen in a restart.
- 17 functions, 3.5 KB, now stand at the head of warm (cold_order.txt): 15 came from the tier event, 2 from rare. From c22 / c23 serials (each with its own ELF) and the block logs of two restarts, which cover about a
  quarter of the time: the list is not complete. The other 8 page reads were pages of next and warm that had lost their slot; this does not change them.
## hw-ovlorder (2026-12-27): the enemy overlays' code stands by enemy, not in link order. NOT run in the game, ms NOT measured
- ENM_DAY is 13 pages of 64 KiB, ENM_NIGH 17. Behind the hot list (4 pages each with its callees) the code stood in link order: the enemies of one stage lay on nearly every page, and the first use of a page that is
  not in memory is a seek (0.12-0.2 s) on the game's thread.
- tools/ovl_order.py writes src/platform/dc_overlay_order.txt: what each enemy type reaches inside the overlay (calls, addresses, vtables), grouped by the set of types that use it, the groups placed by a search for the
  fewest pages a stage needs, all stages counted alike. The types of a stage come from its object lists. No log, no per-stage rule. The hot list stays in front.
- Counted from the binaries, not measured: pages a stage needs past the hot list, mean of 14 day stages 7.1 -> 4.4 (worst 9 -> 6), of 12 night stages 9.9 -> 6.9 (worst 13 -> 11).
- Against the 20 c23 serials: enemy pages read from the disc in play 7 -> 6. Those runs read few of them, because all pages of the overlay are read ahead as far as slots are free. A gain is to be expected where slots are short,
  and in the pages read ahead for nothing.
## hw-quads (2026-12-27): one packet an effect node, its quads drawn in groups. NOT run in the game yet, ms NOT measured
- Stage 0x4E at 4 s / 9 s (statistics build c21c, cache model): 114 / 38 particle quads an update in 29 / 19 nodes cost 5.0 / 1.8 ms, about 44 us (8,800 cycles) each: every quad was a packet of its own (22 quadwords) and paid for its constants (3.4 us), the program's note (2.1), the packet (1.7), room (5.0, a part of it the list's own work), batch test (4.3), window (1.9) and depth range (0.7) before and after its four vertices.
- Now `func_00101890` writes the quads of a node into one tag (DC_QUADS, dc_quad.h: the model's corners once, then matrix, colour and offset: 5 quadwords a quad), and dc_quads_draw asks state, room, window and depth range once for up to 15 quads. Same entries for the TA, bit for bit, same VU1 state afterwards; a quad that has to be cut, or one the direct way refuses, goes the old way alone.
- Estimate: -1.5..-2.5 ms at 4 s, -0.4..-0.6 at 9 s; in every scene with effects in proportion to the quads a node (3.9 / 2.0 here). Not in the estimate: the list's own work (`pool_short`), which stays.
- Host: tests/vu1/quad_eq.sh (one packet a node against one a quad), tests/asm_c/test_particle.sh (the packet against the original's codes).

## hw-orb (2026-12-27): the experience orbs in one packet a texture. NOT run in the game yet, ms NOT measured
- One orb (CExpOrb, user on dd8258d7f: about 4 ms in Rooftop Run night) is 17 quads: the body and a trail of 16 points in a second texture. The original draw 0x3D32F0 makes three matrix products and sends three tags (matrix, program start, 4 vertices) for each: at the 44 us of hw-quads' table about 0.75 ms an orb for the packets alone, the products and builder calls on top. No emitter, no texture or CLUT change per orb (two binds an update for all of them), no list change.
- Now (src/platform/dc_orb.c) all orbs' quads of a texture go in one DC_QUADS tag (48 a tag), rows 0-2 of the matrix are made once an update and row 3 per quad; dc_quads_draw takes them in groups of 15. Quads wholly behind the eye are left out.
- The update 0x3D2BD0 (flight, homing, 16 trail points with a square root and a division each) is native, too. An orb that has bounced used its ray only when it fell: the ray is cast only then (0.08 ms a ray in 0x4E).
- Estimate: about 1 ms an orb -> 0.2..0.3; the fill of 17 overlapping translucent quads stays. The other effects (sparks, hits, glows) are particle nodes: hw-quads.
- Many orbs: the trail is light added to light, so points that nearly coincide in the picture are one quad at their weighted middle with the sum of their light (as far as a quad carries it); past 6 orbs in the picture the farther ones get a quad for every two points; points under 1 pixel and quads beyond the picture go. Host test, light at every quad's place against the original's: 34,378 quads -> 8,594, off by 0.04 of full at most (up to 5 orbs); 77,340 -> 19,278, 0.23 at most, 0.0007 on average (up to 20). Estimate for 20 orbs: about 90 to 200 quads, 0.8 to 1.5 ms with the update (6.5 us a quad, read off the code).
- Host: tests/asm_c/test_orb.sh.

## hw-pairs (2026-12-27): pairs lost and made at once (0x5838C0) through a table. NOT run in the game yet, ms NOT measured
- Boss stage 0x28 (Egg Lancer, c23ks, cache model, 5 updates): 4.31 ms an update in the original's loop, 26,215 comparisons for 154 lost pairs. The native version of dc_island.c gave way as soon as one list had 32 pairs; the original has its hash table only when both have.
- Now the shorter list (under 32) goes into 64 chains and the longer one is read once. Estimate: 4.3 -> about 0.1 ms there; nothing where the lists are short.
- Host: tests/asm_c/test_pairs.sh, 20,000 cases against the translated original, 4 controls fail as required.
## hw-ended, hw-tamem, hw-anon, hw-keeplate2 (2026-12-27): TA memory, ends of lists, pager. ms NOT measured on a console
- hw-ended: rigid batches keep the fast path after a list has ended, behind depth steps and without two spare chunks. Known difference: with a pool of 1,536 entries (the game has 4,096) 20 of 26,194 vertices of one test frame differ (18 untextured ones in depth, one strip end moved); seen in the lists only.
- hw-tamem: a packet of several vertex tags leaves the GS registers known (night 0x4E: 137 of 205 eight-register material packets equalled the one before); a register that is back at its last built value builds no state; free chunks ordered by a word of bits (0x4E: 11 calls an update of 285 steps each before).
- hw-anon: zr_reclaim_ asks once a call for an empty raw slot and passes re-read files by a bit (0x18's burst: 26,900 and 14,600 looks an update before; same victims, host model, 161,232 decisions); a page stored in parts is read from RAM once.
- hw-keeplate2: rigid meshes are kept (two passes) also after a list has ended and behind depth steps. Guess, not measured: 0.3-1 ms in 0x4E.
- 0x18's bursts (c23): a picture cut for want of TA pool -> second 600 KiB capture -> 10 zframes from VRAM into main RAM -> pages compressed, 153 and 240 ms in the two updates after it. 76 pages stored in parts, 45 made whole again in the run up to there: keeping their old blobs would save little on average. The cut is the cause.
## hw-texlist (2026-12-27): a model's texture list is one tag of the chain, not one call tag a texture. NOT run in the game yet, ms NOT measured
- Night 0x42 (c21b, cache model, 5 updates each): 41.8 ms at 15 s, 49.4 at 25 s, 0x30 beside it 45.6. What grows is drawing: meshes 93 -> 138, texture packets 255 -> 403 an update (0x30: 201), about 100 textures drawn with. Skins,
  enemies, physics, effects do not grow. The game uploads a model's whole texture list before it draws the model (`func_00528A10`), whichever meshes are then in view.
- A packet cost 2.4 us in `gs_pvr_upl_run` and 0.6 us for its tag in `dma_chain1`, of 0.67 ms (raw) for all 1,192 tags. Now `func_00528A10` writes one cnt tag with the packets' addresses (dc_gspacket.h GP_TEX_CODE) for lists of
  two and more, and `gs_pvr_upl_run` takes the row in one loop and fetches the next packet's two lines while it works on one. Same packets, same order, same tests for each; what it does not know goes tag by tag up to its ret, then the row goes on.
- Not done: to put a list off as a whole and look at it when a draw asks. Lists overlap in part, packets are moved without notice (`func_00539180`), and unknown packets must be learned in order.
- Estimate, from instructions and misses in that trace: -0.3..-0.5 ms late in 0x42, -0.15..-0.3 elsewhere.
- Host: tests/pvr/upl_view.c sends rows: results equal to the byte with and without them (-DONE=1); tests/asm_c/gp_rec.sh: the chain with the record does what the call tags do.
  upl_view.c ends with "FAIL table size" for some seeds, in hw-c25's own form of the test too (2 of 18 runs of 40,000 steps); with -DCALM=1 one seed in three ends with a wrong texture, the same with single packets: open.

## hw-nep (2026-12-28): effect models as native mesh packets. NOT run in the game yet, gain estimated
- Egg Dragoon (0x57, c23ks, cache model, 5 updates): 28 lit and 12 unlit batches an update ran from VIF codes, about 2.5 ms; their addresses in the data trace lead to `efct_mdl_eggboss_barrier*` in `ef_boss_common_ps2.nep`. Estimate: -1.5 to -2 ms there, less wherever effects draw models.
  The denser rows of the test found a fault of f53a58da7 (sets that move): see hw-mix.
## hw-mix (2026-12-28): a moved texture set no longer takes along a CLUT that another picture is drawn with. NOT run in the game yet
- f53a58da7 lets a set move when its own texture is asleep and only its CLUT live. Two packets of one asset may have the CLUT at one address and the texture at two distances: the second is learned transfer by transfer, "identical re-upload"
  leaves the CLUT in the first set; when that set moved, the second picture had a texture and no CLUT and was not drawn. Now such a set is marked (rs_mix) and does not count as idle until its own packet comes again.
- tests/pvr/upl_view.c, 40,000 steps: 3 of 16 seeds (-DCALM=1) failed with f53a58da7, 0 of 16 before it; hw-c25's own form of the test failed for 2 of 18. With the fix 31 runs in six forms pass. Never seen in the game; no cost on the path of a known packet.
## hw-cutclear (2026-12-28): the clear at the end of a cut picture is a clear again. NOT run in the game yet
- Late 0x18, c24 statistics disc (k18): two pictures cut for want of TA pool, then updates of 292, 757 ms and of 1,133, 350 ms. Each cut: `promoted` +1, `bgcopy` +3, a second capture of 600 KiB (given back 3 s later). For it all raw slots
  went (16, then 7), and zvram zframes; the pages that came back into RAM pushed others out: 77 stores and 53 restores in 2 s against 0-2 a second while standing or running.
- Cause: the game copies FBP 0 to the display, then clears it in 32-pixel columns for the next picture, before the DISPFB write. After a cut the scene took the kept depth masks along (`ta_zkeep`), so the clear went behind them into
  the translucent list and was rendered as a scene. `emit_sprite` now drops the masks at the first column when the picture has been sampled since it was drawn.
- Standing still evicts nothing play needs (0-2 stores a second); the first long update after it (367 ms) is six pages of entry 3059 asked for the first time there: in file_order.txt since 2a9b7d2a0.
- Test: pvrtest_strm case 43, with the end of the DMA chain before the copy as in the game (without it the case passed with the old source too): old 0 of 12 clears are no scene, 5 background copies a picture, `promoted` +1; now 12 of 12, 3, 0. Late 0x07 has no such updates (one of 305 ms: code pages and drive).
## hw-palbank (2026-12-28): a 256-colour palette finds its bank. NOT run in the game yet
- Overlay N rose in Moray, Keeper and Dragoon (c24 game disc). In the statistics run of Moray (boss23b) it is `pal full` 0 -> 100 in 364 frames and `no-tex` +100; no-tex, `zq force` and VRAM failures of all other logs looked at are 0.
  A 16-colour palette took any never-used unit before an old one, so after 49 of them since the boot all four banks held some; a stage that draws with 30 to 40 kept every bank busy and the PAL8 button prompts were not drawn, one draw lost a frame.
- Now one bank is left to the 256-colour ones, and emptied within a frame if the stage has filled it. Host: tests/pvr/inflight.sh, nine palette loads: at most 1 to 4 draws lost, 300 to 600 with the old source in five of them. No ms.

## hw-env3 (2026-12-28): environment-mapped skinned parts. NOT run in the game yet, gain estimated
- Two-bone normals are blended once, u v come straight from the normal, both layers' entries are written in one pass (dc_strip.c, dc_skin_sh4.c). Estimate: -2 ms in Egg Moray (0x3A), whose skinning was 12 ms on c23ks.
- Host: skin_env 20,254 vertices, 0 entries off; two_rest, two_parts (6,000 meshes) and skin_all pass.
## hw-hdr (2026-12-28): the VIF1 chain read by rows, registers that change together in one tag. NOT run in the game yet, gain estimated
- c24, cache model, 5 updates: `dma_chain1` 0.8-1.6 ms an update (0x06 by day 1.34 for 973 tags), a third of it instruction cache misses, because every consumer threw its code out. `row_read` / `row_run` (VU1.md). Estimate: -0.3 to -0.6 ms.
- `GP_REGS_CODE`: one cnt tag for two registers and more (dc_gspacket.c dc_gp_flush_now, gs_pvr.c gs_pvr_regset). The register writes cost only about 0.2 ms before: estimate -0.05 to -0.1 ms.
- Not worth more work: in c24 half of `gp_regs` is the comparison sum of test builds; `build_state`, `state_key` and `gs_pvr_vu_run_open` have no single hot spot. In Gaia 1 (0x2E) `state_full` and `geo_build` ran 107 times an update on c24, 1.4 ms;
  a4f10078a (ZMSK alone is no new target) came after it: to be looked at on a c25 trace.
- Host: walk_eq, 6d49c196e against 0048b086e: GIF data and VU1 state equal on corpus_nc, tue3 and skb converted anew by vmc_nm1.py, and the chain with records equal to the one with packets. Convert again before use: *_n4.vmc files left from an older
  packet form are read as garbage and give another hash for every memory layout. `dc_nnmesh_call` always declines in this test (dc_strip_run is not linked): its inside is covered by call_eq.sh only. gp_rec.sh equal, gs_pvr_regset 0 of 1,000,000 differ.
## hw-tproom (2026-12-28): more meshes are kept for the second pass. NOT run in the game yet, gain estimated
- Kept only with 6 chunks left behind it, a mesh was refused between 9 unused chunks of the pool's 32 and the 4 at which the pool is sent. Now 2 chunks, 6 only with a mesh in the queue that is cut at the near plane or the window; and a mesh
  without room behind the waiting ones begins the next queue instead of being drawn at once (`DC_TP_FULL`). Estimate: -0.2..-0.4 ms a stage.
- `run_eq.sh`, hw-c26 6d49c196e against this: kept 1,068 -> 1,372 of 3,624 meshes, lists sent 694 = 694; 47 of 48 frames equal as shown. The script says FAIL for frame 2: one mesh (51 vertices) the old build left to the old calls near the
  pool's end is now kept, so its fog comes from the PVR's table and not from its vertices (gs_pvr.c `fog_other`); position, depth, texture, colour equal. Room as the cause is read from the code, not traced.
  A GIF strip without PRIM right behind such a mesh gets its last two vertices without fog, kept or not; only the test makes one.
- N in the bosses (hw-palbank): a RAM dump after Dragoon (c24 game disc) has `dc_perf_lost` 184 = `pal_full` 184, with units of the last picture in all four banks.
## hw-upl26 (2026-12-28): what is left of the list block, and the pages of a pause. NOT linked, NOT run in the game yet
- Late 0x07 (c24, cache model, 5 updates, checks out): 12.4 ms "GS state, TA lists" is flat. Largest: `ta_opb_est` 1.6 (not on the console since c25), `gp_regs` 0.8, `gs_pvr_vu_run_open` 0.7, `build_state` 0.6, the display list walk 0.5, `tz_pass` 0.5, `ta_grow` with its callers 0.4;
  texture packets 2.0 in seven functions. On c25's trial disc (boss Raybird) the packets are at 0.8 for 253 of them, `rs_wake` 0.1. No single cause of 0.5 ms is left there.
- `tz_pass` read the header and the last vertex of every far run also in the opaque and punch-through lists, 1.9 us a run in instructions alone (139 runs an update late in 0x07; 0.9 ms at the start of 0x4E). Once the written depth is at the ranges' bound,
  header and range are passed over with one word read. Estimate: -0.15 ms late in 0x07, -0.3 at the start of 0x4E.
- test_ta_pass self: old and new source give the same result, 215,595 entries fewer read. With both it ended with rc 1: in 2 of 1,094,332 lists a run that may keep GEQUAL was not noted as a covering rectangle; the test allows that now.
- Pause: opening or closing it read three code pages from the disc one after the other in 9 of 9 pauses (ad175, c24: 0.4 s, 1.1 s in 0x4E), at 00367720, 00368010, 002C2140, all in the tier rare. The 24 functions (7.3 KB) of a pause that lay in rare or warm
  now stand behind the restart's at the head of warm. 27 others stay in next and menu: one of them was read once. From two stages, "Restart Stage" is not in it.
## hw-occl (2026-12-27): mesh sets behind the course are not drawn. NOT run in the game yet, ms NOT measured
- RAM images of c20, the C kernel and the patches of faces.py on the drawn meshes, back faces culled; hidden mesh sets / vertices with the best 8 patches: 0x06 d2 51 / 4,103 of 22,150, d6 43 / 2,587 of 22,183, d4 13 / 1,388 of 20,211, d5 3 / 24, d0 0; Dragon Road b0 10 / 412, c0 0, c1 0 (5 / 281 with 16). No set with a visible pixel was hidden.
- The rule that picks 12 of them by looks finds 48-51, 42 and 13-16 sets in d2, d6 and d4, none in b0 and c1.
- Upper bound (aa48e675184142b14, TA data of 0x06): 9-73 % of the vertices belong to draws without a visible pixel.
- Value: table-c19 gives 0.08-0.17 ms a mesh and 0.33-0.69 us a vertex, so an estimated 6 / 5 / 2 ms in d2 / d6 / d4 less about 0.4 ms for the test (estimate too), nothing elsewhere.
- Flat convex faces alone, the first idea, hide 0-20 sets in 0x06; patches may be uneven, concave and holed.

## How much is skinned (2026-12-27): counted, nothing worth code found
- Count build of c22, 0x2E (116 pictures) / 0x4E (315): 7,656 / 5,965 parts, 796,224 / 636,809 vertices, 1,451,392 / 1,304,752 entries.
- Wholly out of the picture 0 / 35 parts (0.7 % of the vertices; the early-out of hw-skin4 takes them), turned away as a whole 0 / 0.
- Drawn in two layers 3,828 / 0 parts: position, depth and light are made once, only the entries twice (dc_skin_e3, 28 cycles each).
- All vertices on one bone 14 % / 40 %: one matrix a part already, 36 cycles a vertex against 92 with two bones (cache model).
- Bone and light as in the last picture 7 % / 4 % of the vertices: kept colours would give an estimated 0.1-0.15 ms and cost RAM. Not done.
- m60 not counted. An update that is not drawn skins nothing (by code).

### hw-skinl (901e1da8d) and hw-stopen: skinned loops by runs, a batch's end (28 Dec 2026)
- hw-skinl: `dc_skin_p1 / p2 / n1 / n2` go through a part's bone runs themselves (Gaia 1: runs of 13 and 4.3 vertices, a call each before). `tests/sh4/skin_runs.sh`: 34,524 vertices in 6,252 runs bit-equal, four planted faults seen.
  Estimate from a c24 trace: -1.0..-1.2 ms in Gaia 1 and Moray, -0.1 in stages; not traced since.
- hw-sklit: a skinned part's light and colour are one loop (`dc_skin_lc` for runs of one bone, straight from the packed normals; `dc_skin_lf` for the unit normals of two bones), as `dc_lit_c` is for rigid meshes; `dc_skin_n1 / nl / cu`
  are gone. By the timing model 25 and 22 cycles a vertex against 45 and 44. Estimate from c25 traces (Phoenix 0.28 / 0.16 ms, 0x4E 0.13 / 0.10, Moray about 0.2); not traced since.
  `tests/sh4/skin_runs.sh`: 35,125 vertices in 6,302 runs, every colour word as `dc_skin_c` makes it from the lights, 7 planted faults seen.
- hw-stopen: `dc_strip.c` ends an open batch with gs_pvr.c's own `vu_close` (`gs_pvr_vu_shut`) instead of the kernels' way (`dc_vu1_caller_fp`, `fb_end`, `gs_pvr_vu_end`), which stays for a batch with a new depth sample, unfinished entries or a
  depth step still to apply. On Lancer's c25 trace 57 of 125 batches an update ended there. `late_tr` and `run_ended` are called only when the state's own list has ended, their first question (Lancer: 117 and 131 calls an update that did nothing).
  Estimate -0.2..-0.3 ms where a list ends early, less elsewhere; not traced.
- hw-stopen, second patch (1ebdde84a, `build_state`'s short way for the other GS context, `geo.same`): taken out of hw-c26 again. `run_eq.sh` 41cdcc5f9 against 3f10c51b5 with two-layer meshes and culling: 5 of 48 frames differ; cause open.
- hw-stopen2: it is back with the remembered headers (`lh`) dropped at a change of context, as `state_full` does. That was the whole difference: without it a layer's
  header could be left out as the list's last one, so lists were cut elsewhere. `run_eq.sh` on the same corpora against 41cdcc5f9: 48 frames, 2,596 lines, 0 differ.
  Estimate -0.3 ms in Gaia 1 and Moray (63 to 76 `state_full` calls an update on c25), not traced. Whether leaving the header out is right too: open.
## hw-dgn (2026-12-28): Egg Dragoon (0x57) split. NOT run in the game yet, gain estimated
- c23b, two windows, cache model x 1.14: 68.5 / 71.3 ms without the checks. Against five other bosses of the same disc its own part was the effect models through the VU1 kernels (~3.5), the pointer bound
  (~2.5: `ta_opb_words`, `ta_opb_est`), single particle quads (~0.9), key frame poses (0.7). All but the last are changed since (hw-nep, `opb_near`, `dc_quads_draw`). No window of c24 or later exists yet.
- Poses (`dc_motion.c`; 80 nodes, 318 played tracks an update): tracks read once and walked by a pointer, the "once" range without a call, a key's search and its reading in one loop, 16-bit angles out of line,
  no walk over the last node's tracks for the nodes behind it. Estimate from the instructions -0.25 ms there; `th-motion` 0 differences in 200,000 calls, 9 controls fail as required.

## hw-pho (2026-12-28): Egg Phoenix (0x46) split. NOT run in the game yet, gain estimated
- c23b, two windows, cache model x 1.14: 69.7 ms without the checks; about 55 when every function is scaled by what the bee, kee and lan windows gained from c23b to c25b.
  Its own part against five other bosses: the two-layer skin (`skin_two` 1.3, `dc_skin_e3` 0.7, `dc_skin_e1` 0.5: changed since, hw-e13p), 19 effect nodes born and gone an update, more strips in the arena.
- Effect set-up (0x102DC0), about 1.9 ms with its callees: tangent and cosine of the key angles were made 254 times an update out of the emitters' own fixed angles, and every random number was a call.
  Now the last 32 angles' values are kept (512 bytes) and a particle's 21 numbers are made in one loop; an emitter without a birth no longer counts the effect's nodes. Estimate -0.45 ms.
  `test_emit` 40,000 and `test_partupd` 100,000 cases, 0 differ.
## hw-queue16 (2026-12-28): up to 16 kept meshes wait instead of 8. NOT run in the game, gain estimated
- c24, 0x4E's start (f4E): strip start and list open cost 3,400 cycles of instruction and 2,300 of data misses a run, for only 15 % of the meshes were kept: 132 of 179 refused as a list had ended (cured by 42010bd95, in c25), not for room.
  `gs_pvr_vu_run_open` loads 460 cycles of code a mesh there, 243 at 0x07 with 76 % kept in queues of 4.2. No single line is worth a patch; a shorter open for a mesh that differs in its texture only would save about 50 of its 350 cycles: not written.
- Estimate for 16: -0.1..-0.3 ms where many static meshes follow each other. About 2 KB of .bss.
## hw-chkrate (2026-12-28): a statistics disc checks one large scene in 31, not every third
- Stage 0x18 on c25's statistics disc: 24 % of the updates in play took 100 ms or more, in a strict rhythm: each third one, about 97 ms between two of 43. In the traces the checked update has 11.52 M instructions against
  5.77 M, and the whole difference is `chk_entries`, `chk_unit_close` (pvr_ta.c, TA_CHK_STRM) and `itp_entries` (ta_itp.h, ITP_EVERY): no work of the game. 0x4E has them too.
- Now 1 in 31 for both, and the stream check's time is left out of the update's (dc_perf_clock), as ta_itp.h's was. Statistics builds only: NOSTATS and bench discs are the same program as before.
- Taken off, 0x18 in play is about 52 ms an update, not 63.9 (estimate: each third update set to the mean of its neighbours). Figures of whole runs of statistics discs up to c25 contain the check; a disc after it looks better by that alone.
- The guards (PVR-GUARD, peaks of PVR-PEAK) see a tenth of the scenes they saw.
## hw-vbreg (2026-12-28): the vertex buffer's real fill before a scene is cut. NOT run in the game, register NOT read on a console yet
- Late 0x18 on c24 (r18s): two cuts in 9,439 fields, both for the vertex buffer by the count (entries sent unread count 40 bytes, up to all the room strm_rest leaves); 983 of 1,027 KiB counted, 1,155 and 1,379 entries came after the cut. How much of that is really stored is not known: Flycast's register does not advance.
- strm_reg: before a further pass, strm_known or a cut, TA_ITP_CURRENT (as in scene_over) takes the count's place; the rest of the scene and the next two are read, and strm_rest keeps more, as after a cut. In Flycast nothing changes: the cuts stay there.
- ta_pack.sh with the modelled register: sudden large frames cut 3 -> 1 of 3 (several passes), 3 -> 0 (one pass, the game's way); equal frames of 81 sizes, cuts in their first ten: 457 -> 437. PASS in both forms.
- Why a cut takes a second capture buffer is open: statistics discs now print "one more capture buffer" with the reason (8 lines at most).
## hw-phoq (2026-12-28): two small costs of 0x46's late fight. NOT run in the game yet, gains are estimates
- Phoenix, c25p, second trace window: `quad_cut` 22 calls an update (0.37 ms), 3 of which gave a polygon. A quad whose four corners are all beyond the same edge of the clipper's window is now dropped in `quad_one`, one wholly outside a plane at the start of
  `quad_cut`. How many of the 19 are of this kind was not counted: at most -0.3 ms. quad_eq.sh: same entries as before, two new controls (it did not link on this base; its stand-ins follow `ta_hot` and dc_strip.c again).
- Two-layer skinned parts whose run ends early (`gs_pvr_vu_two_end`): about 800 entries an update went up one by one (two `ta_entry` and a memcpy each, about 0.6 ms). `ta_up` (pvr_ta.h) moves them by stretches inside a chunk: about -0.4 ms. `skin_keep` copies
  its about 440 entries inline. tests/pvr/ta_up_host.sh: 4,000 random lists over scattered chunks, same as one by one. Neither occurs in the first window.
## hw-pal128 (2026-12-28): prompts take half a palette bank. NOT run in the game yet
- 0x57 alone, idle: `cp_ev_aa_ps202` (128x64, beside `cp_ev_aa_ps201`) was not drawn in 101 pictures in a row on c26, 100 on c25: about 37 palettes of 16 colours + 2 of 256 need 69 of the 64 units. No two palettes of 16 have the same colours, all are in use.
- The 37 T8 prompts: 128 colours are 42 to 61 dB and at most 7 of 255 off; ARGB4444 would be 33 to 45 dB and 22 off. Host model with this load: 300 of 300 draws lost -> 0.
## hw-quadrun (2026-12-28): effect quads in larger packets, a shorter loop. ESTIMATE, not run in the emulator or on a console
- Counted (c26/c27 traces, an update): 0x4E 47 nodes of 12 emitters, 44 packets for 89 quads, dc_quads_draw 0.81 ms, all effects about 2.4 ms; Moray 36 nodes of 5, 0.51 ms; late 0x18 25 of 3. Beetle, Keeper, Lancer, Gaia 2 not counted.
- One DC_QUADS packet an emitter instead of one a node (dc_particle.c pt_from / pt_to): the game sends nothing between two nodes of an emitter. About 900 cycles a packet saved: 0.15 ms in 0x4E and Moray.
- dc_quads_draw: corners by FTRV, constants and u v once a group, the window's test only if the first corner is beyond it, entries by MOVCA.L. 3,666 -> 3,004 instructions a quad drawn on tests/sh4/quad_many.sh's quads (-18 %).
- Together 0.3 to 0.4 ms in 0x4E, 0.2 to 0.3 in Moray, about 0.1 to 0.2 elsewhere. A larger group is more often refused for its depth range (then a quad at a time): not counted.

## hw-strips27 (2026-12-28): Skinned one-sided meshes: strips that are turned away are not sent. NOT run in the game, gain estimated
- c25s traces: the skinned runs of Gaia 1 and Moray are nearly all drawn from one side (the cull bits change in 110 of 112 and 117 of 137 calls). Bind pose seen from 14 directions: 25 % (DarkGaia1_h), 20 % (DarkGaia2_h) of the strips'
  entries lie in strips wholly turned away, 14-18 % more at the ends of the others; whole batches only 7-15 %, as the converter does not sort skinned strips by direction.
- `row()` (dc_strip.c) walks a row's strips once, takes the sign from the screen positions in U (as the PVR does, so a mirrored bone needs no case of its own) and gives the pieces to send, the strips' ends and ta_less's sums
  (`ends()` is gone). Only where every vertex of the part is known to lie inside. A row's last strip always goes out: k->last and LR are the mesh's last vertex. Estimate: -0.5..-0.9 ms in Gaia 1 and Moray.
- gs_pvr.c ta_pack takes such triangles off the strips' ends too, but only when it makes room, after they have been written.
- Checked: `tests/pvr/run_eq.sh seen` on 1b5198b86, 36 frames in Flycast: the same number of visible triangles in every frame; turned away and sent 420,788 -> 404,028 (on 43cafd340). A planted wrong sign lost 167 to 3,537
  triangles in each of the 18 frames it ran. `two_rest.sh`: 3,000 slices, 0 differ, its eight broken copies fail.
  What differs, and why: fewer entries, so the pool runs full elsewhere. ta_zkeep's depth masks (alpha 0) are drawn again after other cuts (28 in frame 14; counted apart now, `mask`), and other slices go to the translated
  program, whose positions are 0.0002 to 0.04 pixels off the native ones: frame 30 has one triangle fewer above 0.5 pixel, frame 34 another sum. The build without the patch differs from itself in the same way (frames 30 and 31, one input:
  74,988 and 74,993 above 0.5 pixel). Other sums come from headers: list, depth test and culling are part of them.

## hw-restpose (2026-12-28): keyframed bodies with an unchanged pose are now really left alone (0x5D1680). Ran in the 27 stages of 28 December without a fault (emulator, not a console); its gain was not measured on its own; ms ESTIMATED
- The short way of dc_proxy.c never applied to a keyframed body whose island is awake: the step writes 1 / its time into the fourth words of its place (+0x11C) and of its new centre (+0x13C), the call writes the matrix's and 0,
  so "changed nothing" was never true. 0x4E at 14 s (c27, block trace): 13 calls an update, 8 of them with the pose of the update before, all 8 in full; RAM dumps show 30.0005 in both words and nothing else that changes.
- Now both words are outside the sum and a call left out sets them itself: the memory is the call's, bit for bit.
- Estimate: 8 x 0.023 = 0.18 ms an update in 0x4E (emulator model), 0.24 on the console; elsewhere by the number of resting platforms, switches and traps that are awake.
- Host: tests/asm_c/test_setpose.sh; the world's step in it writes the two words now, two new controls.
- Effects in 0x4E, same trace: 12 to 33 effect objects stepped, a third of them drawn; one outside the view costs its counters only (births and steps wait for the drawing). What is left is spread out: about 5 nodes born and 5 ended an update 0.4 ms, drawing 0.5, stepping 0.2.
## hw-smallring (2026-12-28): rings under 20 pixels across as flat strips. Ran in the 27 stages of 28 December without a fault (emulator, not a console); its gain was not measured on its own; ms ESTIMATE
- A ring drawn as its mesh is 104 vertices and a matrix: about 110 us in the emulator's model (0x4E), 45 to 50 where kept rings go in a row (hw-ringrow), whatever its size on the screen. Under 10 pixels in radius
  it is now one strip of 18 entries, up to 32 rings a tag: about 3 us a ring + 5 us a tag by the count of its instructions. 12 to 22 small rings in view: about -0.5 to -1 ms. Nothing where no small ring is in view.
- Picture (host, 1,418 random rings of 12 to 20 pixels): 87 % of the pixels covered by either are covered by both, area 0.93 of the mesh's, middle 0.18 pixel off, the hole open in every ring seen from the front.
- Small rings are drawn behind the near ones and without a culling header. No new buffer. pvrtest_run (-DRUN_FLAT=1, the real gs_pvr.c in Flycast): 2,055 rings put on vertices of the mesh before them; 1,856 of the 1,877 looked for lie on one, all with its depth and fog.
  Tests: tests/vu1/ringflat.sh (16 controls), tests/asm_c/test_rings.sh, test_meshcull.sh.

## hw-onerun (2026-12-28): course meshes that differ in their texture alone as one tag and one loop. Ran in the 27 stages of 28 December without a fault (emulator, not a console); its gain was not measured on its own; gain estimated
- c27s, 0x4E: 76 (4 s) and 102 (9 s) meshes an update are marked GP_CALL_NEXT, in 19 runs; 119 and 89 us each, of it 37 / 27 us instruction misses: reader, walker, registers, state, mesh test and record evict each other for every mesh.
- `GP_MESHES_CODE` (dc_gspacket.h): registers and mesh are an entry of one tag while nothing else comes between; `dc_nnmesh_many` / `dc_strip_recs` take it whole: position and box test for up to 8 meshes, then registers and record for each. An answer from
  another drawn area or depth range is made again. Only rigid prelit packets; the rest of a tag goes one by one as before. Estimate: 17 us a mesh less, 0.8 to 1.3 ms in 0x4E.
- Checked: `gp_rec.sh` (chains equal, all controls), `test_texrun.sh` (60,000 cases), `tests/pvr/run_eq.sh` with RUN_RUNS=1 against 2: 256 frames, 16,616 lines, 0 differ.
- The first form failed that last test: whole() asked again for a range that had only grown, and no state for a mesh wholly behind the near plane. Now both as in dc_strip_rec.
  What still differed were words 5 and 7 of cut vertices under 16-bit UV without offset colour (stack leftovers the TA does not read): pvrtest_run.c leaves unread words out (read_).
