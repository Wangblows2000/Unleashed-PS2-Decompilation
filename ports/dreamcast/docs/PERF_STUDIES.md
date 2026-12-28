# Performance studies (history, one paragraph each)

**Status (28 Dec 2026):** the port is considered finished at release 52676467f; later releases are bug fixes. The speed goal was not met in every stage: figures (console estimates) and open points are in HANDOFF.md.

Entry names are the branch names the area docs cite. Full tables: git history of docs/PERF_LEDGER.md (removed after 9a988fe64). Cache-model and emulator figures are not console times.

## Per update range (tools/prof/bench.py; origin = stage music start + 5 s countdown, 60-update ranges, BENCH lines, fs=1 throughout)

Run: tests/stage/dragon_road_a1.pad with the forward hold extended (build-deck-run/dr_long.pad = 110 s of forward); only ~360 updates are reached because Dragon Road gets slow (the act end is far beyond that).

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

## hw-native (2026-12-22): cull, node walk and GS packet natives; first PROF profile of the merged hw-dev code

Runs on the Deck, stock 16 MiB, GD-ROM latency model on. Before = 3f8f9b19 (peak1, no PROF), after = 97921130 (nat1, PROF=1: the profiler's cost is in "after" only). ms/update = fields x 16.683 / updates (memtrace.csv), one run each.

## hw-direct (2026-12-22): VU1 mesh batches run per packet

gdi PROF=1 NOSTATS=1 (no dev TA checker), dragon_road_a1.pad, stock 16 MiB, GD-ROM latency model on, one Deck run each. ms/update = (run_start .. run_end fields) x 16.683 / updates (memtrace.csv). Self times: profile windows 12-13 (the first two thirds of the run), ms per frame.

## hw-sys (2026-12-22): system layer (threads, semaphores, INTC, SIF, CRI, sound driver, timers, VBlank / AICA interrupts)

Before = 5d1644476, after = dd656766d, both PROF=1 NOSTATS=1, one run each on the cache simulator (docs/SH4_PERF.md): "console" = issue + cache + bus stalls of its model, not a console measurement; "emulator" = issue only. us per game update; windows Dragon Road 20 updates from bench:run_start + 300 fields (37.5 ms/update, a light part of the stage), night 0x3C and tutorial 60 updates (about 41 ms). Idle work (dc_cold_prealloc in idle_cb, about 1.4 ms) and prof_isr are waiting / profiler and left out.

## hw-load (2026-12-22): stage load time (Flycast + GD-ROM latency model, one run each; not a console measurement)

Cause: 86 % of the CHN load is the drive, most of it seeks. Files and AFS entries now lie in load order next to COLD.BIN, directories are read once at boot, the
next stage file is read ahead (docs/GDROM.md "Stage loads"). Largest rest: ~70 code pages read about twice in teardown + load (10 of 31 s).
With the load's code placed together (tests/mem/coldload.py on cold_order.txt, not applied on this branch): MYK 12.4, SNW 24.3, EUC 19.2, CHN 20.7 s.

## hw-pack (2026-12-22): reading the pool again before a streamed list is sent (gs_pvr.c strm_send / ta_pack, pvr_ta.c ta_opb_est)

Before = a0ecf67f1. Flycast ms per streamed scene, pack + pointer estimate; one run each. Details: docs/PVR.md "Budget of a streamed scene".

## Native strips (hw-strip 71e04f27f against a6bed73e9; PROF=1 NOSTATS=1, console cost model, busy ms per update)

Harness (cachesim, stub gs_pvr), cycles per TA entry: 6acba9e3 168, c7a466da 152, skinned lit 225; camera inside the meshes (dr_in: cuts) 530.
0cf7ec3a7 measured 5 ms less in Dragon Road and 2 at night, but drew the tutorial's ground wrong and sent vertices beyond the GS range: not valid.
Not run on a console.

## Native strips on top of build 14's streams (hw-strip2 6d0c39c90 against hw-b14 371f9251a; PROF=1 NOSTATS=1, console cost model, frame skip off, busy ms per update)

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
are not from this work alone: ANON file pages bouncing were the second cost there (3258 re-reads with this work alone, 101 with ...

## hw-playcode (2026-12-23): code pages read from the disc in stage play

Bench discs (BENCH=1 PROF=0), Deck, Flycast with the GD-ROM latency model, one run each: emulator values, no console run, no ab.py pair.
Before = 44f06b435 (pc0b, 4 stages) and the 14-stage sweep of 15a; after = pc2b (4 stages) and pc3b (stopped after Dragon Road). Page-ins, updates
over 200 ms, their code page-in time and the worst update are of play from the countdown on; copies = code pages from VRAM over the stage. Load = `BENCH|` load s; freeze = last
`slow:` line before `cold: play start`.

## hw-l2night: code pages of a night fight (2026-12-23)

Cache simulator, night 0x4E, `updrun.sh`, window `bench:run_start@1850;updates=20`, NOSTATS, base = hw-playcode ba2d7d86f. The two runs never hold the same random state
(ab.py finds no pair), but the same fight goes on (MsgGetPosition 3.95 / 4.05 calls per update): means.

## hw-l2all: one code order for all stages, and a screen capture that takes only the slots it needs (2026-12-23)

Cache simulator with latencies and the disc model, stats builds. Base = hw-l2night on 0be45876f, "bosses" = fd433f369 + 17f6a925e. A fight never goes the same way
twice (ab.py finds no pair), so: whole plays of 1800 fields, compared over equal numbers of game updates since the play start; vertices per update beside it.

## Packet walk, draw state, streamed list (hw-walk 8a2dc8bfd on hw-strip2 + hw-uplid; PROF=1 NOSTATS=1, console cost model, frame skip off, busy ms per update)

The change holds hw-strip2 788b608b6 and b42043b91 too, merged after the base. The three steps alone (0363e6d9f): Dragon Road -10.1 +- 0.8 (288 pairs), night
-9.3 +- 3.7 (not paired); tutorial not measured apart. By function there, Dragon Road / night: streamed list (strm_send, ta_shift, ta_opb_est) 6.2 -> 2.7 /
2.4 -> 0.5, VIF1 and GIF walk with init and constants 9.6 -> 7.5 / 11.8 -> 9.1, state build and list_ready 3.3 -> 2.2 / 4.9 -> 2.9, uploads unchanged (5.2 -> 5.5 / 7.5 -> 7.4).
The emulator was ended by its 1400 MiB memory limit after the tutorial's window was written, in both builds: the pad's end was not reached.
Memory: KOS low-water 96 -> 95 KiB. pvrtest_strm PASS (25 cases). Not run on a console.
More entries reach the TA, since strips that draw nothing are left in where the scene fits: Dragon Road 11,679 -> 14,687 an update, tutorial +1,383. By the console ...

## Lit and environment strips (hw-lit 9a8e61b05 against hw-uplid2 44b08a12b; PROF=1 NOSTATS=1, console cost model, frame skip off, ms per update)

Two causes. The strips: issue and latency, which the placement of code cannot change: Dragon Road -7.0, tutorial +0.2, night +0.2. The rest is caches,
from the regenerated text_order.txt; the base would gain part of that from a new order too (not measured).
The strips with the old order: Dragon Road -7.3 +- 0.5 (260 pairs), tutorial +2.0 +- 0.4, night +3.4 (medians): dma_chain1 had moved onto dc_vu1_vif1_run's cache lines.
So run order_text.py after a merge of this branch; its new sizes shift the functions behind them.
Memory: .text +2,944, .bss +1,504 bytes before the new order; KOS low-water 77 -> 79 KiB. Models -1.6 MB unpacked, ONEPS2.AFS -1.3 MB. Not run on a console.

## Lit strips on the packet walk (hw-lit b768d50d0 against hw-c16 de0042ae3; PROF=1 NOSTATS=1, console cost model, frame skip off, busy ms per update)

Columns 2 and 3 are medians of each window. hw-lit has the text_order.txt made from the merged code, hw-c16 its own: outside Dragon Road the gain is caches, that is the order.
Picture, Dragon Road at equal state, strips on against off on one disc (sd_rn words set to 0 at action_time 848 and 988): 700 (both on) 0 pixels differ; 860 and 1000: 38-43 pixels
at far edges, at 860 also the last column (x = 639); the perf line differs by its own numbers. One of six shots at 1000 fell into another update.
Stats build: vis_chip_tut, Dragon Road, night PASS; PVR-GUARD, FAULT, HANG, strips ended for no room, PVR memory refusals all 0. Night: 8,387 strip runs ended by state and
18,942 by rows, 400 by the near plane (the kernels draw those; hw-strip2 had such counts too), Dragon Road 12 near. Not run on a console.

## Game code natives (hw-game 3125251a8 against hw-strip2 b42043b91; PROF=1 NOSTATS=1, console cost model, frame skip off, busy ms per update)

By cause in Dragon Road (median): issue -1.2, latency -0.5, I-cache -0.8, D-cache -1.3. Before the new text_order.txt (be5ee776e and earlier) the natives alone gave
-2.8 +- 0.2 (Dragon Road) and -1.6 +- 0.7 (night, mean -2.7) against 788b608b6: they moved the hot functions onto each other's cache lines.
Functions (Dragon Road, self ms): texture-swap list 0.63 -> 0.09, CSD tint / walk / cast draw 1.50 -> 0.32, memcpy entry 0.58 -> 0.37, Matrix4_Multiply 0.74 -> 0.47,
CSD memo free scans 0.23 -> 0.06; night: wavelet decode and transform 1.10 -> 0.03. Split of the game code: docs/HOT_GAME_FUNCS.md.
Memory: KOS low water 95 -> 93 KiB. Flycast itself grows past 1400 MiB in the tutorial pad (field ~8800, any build): FLYCAST_MEM=2000 for that run.
Not in these numbers: the shortcuts of the task walk, the displayer walk and the ray filter, which never ran on this disc (next section). ...

## Walk shortcuts live, new function order (hw-game a058afb70 on hw-c16 de0042ae3; PROF=1 NOSTATS=1, console cost model, frame skip off, busy ms per update)

About two thirds of the gain (Dragon Road -8.45 +- 0.35, build against build) is the function order, not game code: hw-c16 was linked with an order file older
than hw-walk, so a new order on hw-c16 alone would have gained part of it too (not measured). The order was searched on 3 updates of each of these
same scenes; other stages were not measured.
Calls an update, Dragon Road / night / tutorial: func_001F7B00 633 / 460 / 240 -> 0.1 / 0 / 0, func_000D51A0 130 / 102 / 65 -> 0, DisplayerBase_vfunc01
205 / 213 / 104 -> 0, func_001F3360 (ray filter thunk) 142 / 328 / 155 -> 0. The gain of the shortcuts alone was not measured apart.
Memory: KOS low water 81 -> 78 KiB. Default dev build (PROF=0) pads Dragon Road, night 0x3C, tutorial: PASS, no PVR-GUARD, FAULT or HANG. Not run on a console. ...

## File pages before load code and the next tier in L2 (hw-fkrank; BENCH=1 PROF=0, drive model on, frame skip off): mixed, not merged

Two disc orders per side, one run each (the emulator is deterministic: the same disc again gives the same figures). Sample 1 on hw-c16 859a18670 (stages 0x4E, 0x18, trace lines in),
sample 2 on 106d1decc (0x18, 0x48, 0x4E). Re-reads, drive and worst are ms in the 30 s of play; re-reads and drive only from updates over 200 ms.

## Function order for hw-c17 (hw-order-d17 4b4fcf705 on 4b0f4e0f0; PROF=1 NOSTATS=1, console cost model, frame skip off, busy ms per update)

One run per side, searched on these same scenes; one search, no second pass. Simulator, all windows, relinked program: 1,134,135 -> 910,599 instruction misses, D cost
1,229,508 -> 1,154,474. cold_head_check: page 21.39 of 22 (39 KiB free). 0 PVR-GUARD, FAULT, HANG. Not run on a console.

## Function order for the console disc tree (hw-order-d16 on hw-c16 45c730a86; PROF=1 NOSTATS=1, console cost model, frame skip off, busy ms per update)

One run per side, searched on these same scenes. Simulator, all windows: 1,142,452 -> 945,412 instruction misses. The second search (step 5) took I misses + D cost of the
relinked program from 2,361,366 to 2,295,020 (-2.8 %), about 1 ms of a Dragon Road update by the share of cache misses in it (estimate). cold_head_check: page 20.64 of 22.
0 PVR-GUARD, FAULT, HANG. Not run on a console.

## Function order of the merged tree (hw-order-c16 on hw-c16 843787c2e; PROF=1 NOSTATS=1, console cost model, frame skip off, busy ms per update)

One run per side; the order was searched on these same three scenes, other stages were not measured. In the simulator all windows together have 1,317,120 -> 1,112,310
instruction misses. cold_head_check passes (page 20.35 of 22), no PVR-GUARD, FAULT or HANG. Repeat after a merge: `tools/prof/reorder.sh TAG` (docs/SH4_PERF.md). Not run on a console.

## Skinned environment-map layer (hw-sean against hw-lit f6a66e8df; NOSTATS=1, cache simulator, console cost model, frame skip off, ms per update)

Night 0x4E (Jungle Joyride), the battle: 20 updates from 1300 fields after bench:run_start (updates 4992-5011 / 5007-5026: other game states, ab.py finds no pairs, so medians).

## hw-rays (2026-12-23): the update that ends a stage; HUD half rate

Bench disc (BENCH=1 PROF=0, stages 0x12 -> 0x18 -> 0x48 -> 0x54, stage end forced by the pad), Flycast with the GD-ROM latency model, one run each: emulator
values. Not on a console: the "5.7 s update at the end of a stage" is an emulator figure too (docs/MEMORY_FIT.md), no console photo shows one.
Before = 4e5a2b446 (hrbase), overlay = 41209981c (hrA: overlay kept, no AD disc read), all = 4da9b7c63 (hrB: also the pages read first). hrA ran on the laptop, the others on the Deck.

## Off-target silhouette packets skipped whole; cut only what is in the drawn area (hw-sil 2026-12-23 on hw-strip3; PROF=1 NOSTATS=1, console cost model, frame skip off, busy ms per update)

One ELF, the skip off by pokes to sd_rn; `ab.py --state`, 147 pairs each. Tutorial by function: nm_skin 0.78 -> 0.04, dc_vu1_vif1_run 0.75 -> 0.23, n_8a6fabee 0.51 -> 0, dc_vu1_run 0.34 -> 0.23.
Not in the table (against hw-strip3's profile of the same scenes): `near_batch` + `cut` 0x3C 1.67 -> 1.06, tutorial 3.68 -> 2.83.
Off-target silhouette strips skipped: tutorial run 77,300, 0x4E's battle 20,273. Both stats runs PASS, PVR-GUARD / FAULT / HANG 0.
Same picture: Dragon Road run, 12 shots at equal action time, skip on against off: 0 pixels differ outside the timing line and a hex panel that both runs show at times; 0x3C: 147 of 148 updates send bit-equal x y z.
Open: the game still builds and sends these packets (bone upload, list entries): leaving them out at func_0052CD10 / 0x0052CF60 / 0x00523060 would decide from the render state.

## Strips: orthographic, untextured, environment map without clip (hw-strip3 2026-12-23 against hw-c16 with hw-lit; PROF=1 NOSTATS=1, console cost model, frame skip off, busy ms per update)

Medians of 148 updates each, no pair of updates in the same state; vertices per update 12,540 / 12,536 and 10,011 / 10,009; the old text_order.txt in both.
Night: about 20 orthographic c7a466da batches (414 vertices, the Werehog radar) and 10 untextured ones (159) an update went batch handler -> refusal -> GIF parser; dc_sd_p2_PIv 1.03 ms,
sd_c7a466da 0.43, ta_run 0.38, sd_iv_gif 0.23 are gone, pf_3_2_1_0_1_4_2 0.76 -> 0.21; dc_strip_run +0.48, zdep 0.19. Tutorial: vu1c_45920168 1.91 ms gone.
Stats build, vis_chip_tut and night 0x3C: PASS, PVR-GUARD / FAULT / HANG 0; strip runs ended by state 8,387 -> 0, by rows 18,942 -> 0, near plane 400 (skinned batches 51e3322a 280, 3c86d23c 120).
The silhouette programs 8a6fabee / ea11290f draw nothing: 72,800 of 72,800 batches (1,116,752 vertices, tutorial) and 46,550 of 46,550 (night) are off-target (alpha test NEVER; AFAIL FB_ONLY, which this backend does not draw), yet each
is still unpacked to VIF codes and VU memory; the rigid one, 755c86fc (translated, 7.3 ms an update in 0x4E's battle before hw-sean's build), the same: 16,940 of 16,940 vertices off-target in 0x4E. ...

## Character shadow pass not built (hw-sil2 2026-12-23 on hw-c16; PROF=1 NOSTATS=1, console cost model, frame skip off, busy ms per update)

func_00508660 with casters empties its list instead of building the shadow volumes (docs/PVR.md, Character shadows). One ELF, the pass on / off by a poke;
"on" already has hw-sil's packet skip, so this is what was left.

## Texture swaps (hw-upload3 9310fdde6 on hw-c16 cd63c799f; PROF=1 NOSTATS=1, console cost model, frame skip off, busy ms per update)

Which uploads carry new bytes: next to none. Bench sweep of 14 stages (hw-pool sweep19): 373,428 texture uploads swapped with a copy already in VRAM, 48,264 over themselves, 964
loaded (0.2 %). The cost was the bookkeeping of the swap: per upload a search and a shift of the upload index, views out of and into two chains
and an index each, then the draw's look-up. Now a swap is one step in the index per packet; views stay on their upload (docs/PVR.md
"Upload sets"). Upload functions at night, by self time: 7.0 -> 3.9 ms (gs_pvr_upl_run 2.2 -> 1.3, view_get 0.95 -> 0.57, views / chains / index 2.1 -> 0.8,
run_diff 0.63 -> 0.46). Rest: gs_pvr_upl_run and the packet comparison read the packet itself (8 cache lines).
Dragon Road 6.2 -> 3.9 ms. That run's mean gained less than its median: more ANON paging (part restores 82 -> 160), 13-20 ms more in single updates. ...

## hw-rays (2026-12-23): the update that ends a stage; HUD half rate

Bench disc (BENCH=1 PROF=0, stages 0x12 -> 0x18 -> 0x48 -> 0x54, stage end forced by the pad), Flycast with the GD-ROM latency model, one run each: emulator
values. Not on a console: the "5.7 s update at the end of a stage" is an emulator figure too (docs/MEMORY_FIT.md), no console photo shows one.
Before = 4e5a2b446 (hrbase), overlay = 41209981c (hrA: overlay kept, no AD disc read), all = 4da9b7c63 (hrB: also the pages read first). hrA ran on the laptop, the others on the Deck.

## hw-peek (2026-12-23): snapshots of pages full of small leaves (dc_vm_peek)

Cause of the "no room" misses (a print at every miss, Dragon Road, night 0x3C, 0x4E; console cost model): not that a page's lines must fit in one piece (1 miss of
those looked at). A want set had 12 line ranges and closed the smallest gap when full. A page of small leaves and CLUTs then asked for 655 (night), 1244 (Dragon
Road, with all 576 lines of the pool free) and 1353 lines (0x4E), so it never had a snapshot, and every read after an eviction paged it in: a file page read again and
1-3 evictions, 5-21 ms. The Dragon Road page is read in 37 ranges, 170 lines.
Cost before, per update of the measured window: Dragon Road 0.5 ms (5-20 ms in the updates it hits; 34-38 of 677 ms in the updates over 150 ms), 0x4E 3.1 ms (most
of it one 124 ms miss; 186 of 12588 ms in those over 150 ms), night 0x3C nothing (9 misses, all in the load). So it is not what makes the updates of 700-1000 ms at the start of ...

## hw-logic (2026-12-23): sound + kernel layer and list walks, Dragon Road only

f18ff530f against 106d1decc, both PROF=0 NOSTATS=1, cache simulator, 150 updates from bench:run_start, one run each. Items: docs/HOT_GAME_FUNCS.md A-D.

## hw-ad (2026-12-24): second layers and destination alpha (3016272b9 against its base 478dced87)

A picture fix, not a speed-up. Dragon Road, cache model, one run each, 294 update pairs with bit-equal vertices, ms per update: game thread median +0.80 +- 0.04, busy +1.14 +- 0.14.
Of the busy median issue is +0.09, latency +0.04, I-cache +0.63, D-cache +0.36. 1ST_READ grew in `gs_pvr.c` (`build_state` +120 bytes), so the code behind it moved 224 bytes against the
order of `text_order.txt`; that this is the I-cache part is likely, not shown (the build before it, c374b14d0, moved otherwise: game thread +0.22). Regenerate the order after the merge.
PVR estimate (`pvr_fill`) of the 0x4E battle, both scenes of the dump at field 1450, not the same moment of play: 16.1 ms base, 15.9 ms new.
FIX 0x80 to the opaque list unless an Ad layer follows (2ef27955a against 3016272b9), Dragon Road, 295 pairs: game thread median +0.09 +- 0.02, busy +0.21 +- 0.26: no gain there, no such draw in Dragon Road
or Egg Base (3 TA dumps each). ...

## hw-near (2026-12-24): near-plane path, sphere planes, skinned normals (on hw-c17 4b0f4e0f0; PROF=1 NOSTATS=1, model core flycast-model-keep2, one run each)

Per update Dragon Road / Eggmanland: 120 / 150 batches and 2,630 / 3,420 vertices enter `near_batch`, `cut` gets 66 / 190 triangles, of which 54 / 170 cross the near plane; `planes` 151 / 140 calls.

## Texture packets known by address (hw-upl 2026-12-24, table of 256 x 1, on 780beb498; PROF=0 NOSTATS=1, console cost model, frame skip off)

Functions of the upload path and the view look-up, self time an update: Dragon Road 4.05 -> 2.63 ms, Egg Base 3.43 -> 2.28, night 4.16 -> 2.67, tutorial 1.72 -> 1.17.
**Two places per address (256 x 2, same 2 KB; branch hw-upl17, not merged):** packets not known fall from 124 to 25 an update in Dragon Road and from 71 to 32 in Egg Base, but every known packet costs more
(gs_pvr_upl_run 314 -> 404 cycles a call in Dragon Road) and a set's end walks the table (0.09 ms an update). Upload path -0.25 ms in Dragon Road, -0.02 in Egg Base; whole game thread, median, against 2ef27955a:
Dragon Road +0.05 +- 0.04 (294 pairs), Egg Base +0.45 +- 0.02 (148 pairs, cache misses). Full self-check without a difference in Dragon Road, night and tutorial. Not worth it.
What is left around it: build_state 1.9 ms an update (136-155 calls of 2,400-2,800 cycles, half of it instruction-cache misses).

## hw-chain (2026-12-24): VIF1 chain walk, packet builders

Cache model, Dragon Road from run start, 204f4d028 -> c509951e9, `ab.py`: 135 pairs at equal state, one run each, ms per game update at 200 MHz.

## hw-boss (2026-12-24): rigid two-layer meshes as native strips (b89d01ffb against 69e1377fa; laptop, model core flycast-model-keep, one run each)

Both builds have the dev checks of the TA stream (no NOSTATS): `chk_*`, `itp_*`, `send_range` cost 9-10 ms per update in both, which a release does not spend.
Mission 102 (EggBeetle), 40 updates from field 1500 of the fight; the two fights are not the same moment of play (ab.py finds no equal states), spread between such runs about 8 ms.

## Occlusion at run time: ceiling (hw-boss census, 2026-12-24), nothing built

21 TA pictures (3 a stage, running forward from the start; census disc, Deck). A mesh counts as hidden when its box lies wholly behind the picture's own depth.
ms = estimate 0.08 ms/mesh + 1.4 us/vertex (hw-visset's, not checked here), mean of the pictures, BEFORE the cost of the test.
**Correction (hw-occ, same day): these ms are about twice too high.** Dragon Road's own functions give some 0.11 ms a mesh + 0.3 us a vertex; hw-visset's estimates used the same dear vertices.
"512 / 128": depth made of that many largest triangles only, smallest 1/w of each 8 x 8 block. 3D box: a mesh's box in view space, as build-time boxes would give.

## hw-snd3 (2026-12-24): sound + KOS + threads + interrupts by layer, analysis only

Dragon Road, disc hw-prep-n5 (NOSTATS), laptop cache model, 300 updates of 3.19 fields; ms per update, own code of each layer.

## hw-wait (2026-12-24): the PVR draws while the game computes (docs/PVR.md, same date)

Disc PROF=0 NOSTATS=1 of d7419e0d2 (on hw-c18 abaa10ab3), core flycast-model-keep, PVR render time set with FLYCAST_PVRMS (render + copy ms: DR and EGB 20+4, 0x3C 15+4),
frame skip off, one run each; base: disc hw-prep-n6. Without FLYCAST_PVRMS Flycast's own 2 to 7 ms hide these waits. Idle = wall less busy, all of it `_dc_perf_pw`
(wait for the end of the render before). ms per update, mean (median):

## game: other, split by subsystem (2026-12-24): closed, no broad saving

Estimates from the t18 recordings (older than hw-prep2), nothing built. Without the misfiled CRI sound and HUD helpers the group is 6.2 / 7.4 / 5.5 ms (DR / EGB / TUT): player 1.0 in 666 functions, effects 0.5 / 1.7 / 0.5, soft float and maths 0.6, task walk and messages 0.5 / 0.4 / 0.3, gimmicks 0.5 in 524 functions, NN motion wrappers 0.5; the rest is flat. Exact savings add up to about 0.5 ms in DR and 0.9 in EGB (bar: 1.5 in both). Best single ones: a distance bound for the switch boxes (func_00363200, 0.06 / 0.17), the player parameter lookup (func_00167170, 0.08 / 0.08). Player, gimmick and NN code was not read function by function.

## Ready strip lists for static packets (2026-12-24): closed before a build

Idea: records made at build time replace the DMA walk, the GIF parse and the VU1 glue of rigid meshes. From the op1 traces (3 updates, x 1.14; approximate, booked to the next draw or upload), with all of that free: 2.3 / 2.9 / 3.5 ms (DR / EGB / CHNn), below the 3 ms asked for in DR and EGB before the new path costs anything. With header build and strip set-up replaced as well, hw-onepath's replay model needs at most 130 lines of code a mesh and 80 % hits; hw-onepath reached 188 and 74.5 %, and its two largest named misses (alpha-table punch-through, short of TA chunks) are not learning problems.

## Texture uploads left out or put off (2026-12-24): closed before a build

Uploads from call to return, hw-upl included (op1 traces, x 1.14): 2.38 / 2.51 / 2.75 ms (DR / EGB / CHNn), plus at most 0.2 in the walk; this holds most of table-c18's "texture upload, views". Known by address 156 / 146 / 180 calls, found by content 97 / 53 / 108, new 3 each. The rest is the swap itself: nearly every packet covers another texture's address. func_00528A10 binds a model's whole list before the meshes are culled, so a hook cannot know what is used. Waking each texture only when a draw looks it up: about 1.2 / 1.1 / 1.2 ms net (estimate; bar 1.5) and it needs exact order against 2D uploads and render targets.

## hw-night3 (2026-12-24): HUD draw, and two ideas for the night fight closed (base 903ea960f; Deck, model core flycast-model-keep2, PROF=1, one run each)

The CSD cast draw 0x28C2D0 / 0x28C400 / 0x28CA20 / 0x525760 is native C (dc_csddraw.c); the quads that follow each other in its packets, each under a tag of its own, are
sent in one pass (gs_pvr.c quad_run). The packet is not kept: it is built every update, so no copy, no dirty tracking, nothing to go stale when the HUD updates out of turn.

## hw-uv (2026-12-24): float-uv scenery as native strips (converter only; docs/VU1.md "Native strips")

Discs PROF=0 with the same ELF (hw-c18 ea37a7c31), only ONEPS2.AFS differs (sno-nm1-v8 / v9); core flycast-model-keep2, frame skip off, 60 updates from 200 fields after the
stick is pushed, one run each. Updates paired by their number since the end of the load. ms per update:

## More SH4ZAM-style vector code (2026-12-24): closed, about 0.3 / 0.3 / 0.9 ms (DR / EGB / 0x4E)

By reading and tables, nothing built (the 0x4E table is an older guard build). Possible, of the cost now: dc_skin_n 25 -> 21 cycles a vertex 0.10 / 0.10 / 0.24; dc_skin_p with FSRRA for the divide 0.08 / 0.08 / 0.19; `planes` with FIPR and FSRRA 0.05 / 0.04 / 0.3; sphere culling 0.09 / 0.08 / 0.13. Game code (65 functions with FP work, 4.1 / 3.9 / 6.5 ms) must stay bit-equal: FTRV, FIPR, FMAC, FSRRA and FSCA round differently, so only paired moves, order and FSQRT are allowed, a guess of 0.25 / 0.25 / 0.4 spread thin.

## hw-gif (2026-12-24): effect particles, draw preparation and update native (dc_particle.c: 0x101890, 0x101120, 0x1054A0)

Cache simulator, PROF=1 NOSTATS=1, base 1aec4e06e against d6857d3cf, 150 updates each, `ab.py --state` (B - A, median +- 95 %):

## hw-quad (2026-12-24): a particle's quad as one packet, drawn without the VU1 kernels (dc_quad.c). NOT measured on a build yet

Trace replay (EGB window hs5, f1745fb99: instructions + 19 x I-misses, no data misses), VIF side of one single-quad packet, start of its batch to the next one's: 10,400 cycles (median of 165),
some 55 an update then, 39 since hw-gif drops those behind the eye. Its colours and uv come as V4-32, which the stream handlers do not take: every quad ran its noted init, built the
kernel constants and went through the general batch.
Now pt_draw (layout 4) sends matrix, program start and vertices in one DMA tag; dc_vu1.c quad_packet knows it by its codes, dc_quad_draw writes the four entries. Near plane, beyond the clipper's window, back
faces, other states: the same codes through the kernels, as before. Expected -1.5 ms at Egg Base (estimate, no run).
Host: tests/vu1/quad_eq.sh (153,000 quads: entry words equal, u v within 5e-7), tests/asm_c/test_particle.sh (the one packet = the original's three in a row). ...

## hw-pgo (2026-12-24): never-run blocks moved to the end of their function, not merged

GCC plugin tools/gccplugin/blkpack.cc, list src/mem/blocks.txt; how it works: docs/BUILD_PERF.md "Rare blocks". Base ea37a7c31, PROF=1 NOSTATS=1, console cost model, frame skip off, one run each.
Built with the function order of the base, which was tuned to the old function sizes. Dragon Road, `bench:run_start@0;updates=300`, 293 bit-equal pairs, ms per update:

## hw-raise (2026-12-24): depth steps in the vertices as they are written (docs/PVR.md `strm_order`), no `strm_raise`

Model x 1.14, PROF=1 NOSTATS=1, one run each, not the same moments: only the functions touched are compared, not the sums (0x4E 99.3 -> 91.2 has 20 % fewer strips in it, and hw-c18's merges).
0x4E, 80 updates in the fight: `strm_raise` 2.83 -> 0; new or dearer: vu_fuse_full +0.17, vu_consts +0.17, list_ready +0.07, vu_steps +0.02, gs_pvr_vu_fuse2 -0.22. Net about -2.5 ms (range -2.4 to -2.8).
DR, 300 updates (against hw-c18 cbbee24da + hw-lod): 64.95 -> 64.97, no loss shown; no step there (vu_steps never runs). 0 guards, both runs PASS.
Closed, poses of undrawn enemies at 0x4E: 5 poses an update (0x39BAD0, 0.073 each), 3.2 of them for models the sphere test drops: 0.23 ms. Palettes come after that test in the draw functions read. `bones` (1,632) is the strips' matrix set-up of drawn batches.

## hw-pins (2026-12-24): pins swapped when code pages cycle (dd67fd4b0 on hw-c18 8c2772151)

What it does: comment at play_storm, src/mem/dc_cold.c. Cause it is meant to cure: mission 102, two updates of 690 and 790 ms with about 300 page copies each (2.06 ms a copy in the model).
Lines set by the coordinator before any run (both builds PROF=0 NOSTATS=1, same tree, only the pin code differs):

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

## hw-hot: small game functions made native or remembered (2026-12-24, from the t18 traces, estimates in us an update DR / EGB / CHNn / TUT; not on a disc yet)

Host tests against the translated originals: tests/asm_c/test_hot.sh, test_nnmat.sh, test_csdfast.sh, each with negative controls.

## Order list for the frozen disc (hw-order2, 2026-12-24, traces of b8999956d, PROF=1 NOSTATS=1)

Searched on Dragon Road and night only; mission 60 and Egg Base show whether it carries over. Modelled misses of three updates in the two linked programs, old list -> new (I-cache misses; D = misses + half the write-backs):
Dragon Road 349,181 -> 309,647, D 478,508 -> 470,618; night 0x3C 469,929 -> 416,044, D 512,746 -> 491,923; mission 60 438,217 -> 406,054, D 596,580 -> 586,287; Egg Base 360,540 -> 318,286, D 477,545 -> 471,646. Times not measured.
Link: 738 items at their place, 2 behind the list (0x688B18, 0x688D68: the search did not count the static function in front of them, corrected since); empty slots 21,732 -> 372 bytes; cold head 21.51 of 22 pages; `_end` 8c276ee0 -> 8c277050.
Listed functions have the same size in PROF=1 and release builds with NOSTATS=1 (compared with a release tree: one of them differs, by that branch's own change). A stats build is another matter: more of them outgrow their slots.

## hw-vc + hw-gif + hw-quad, 0x2E pair (2026-12-24): c18q (0b029e3fa) -> c18r, 55 pairs of equal state (ab.py --state)

Busy 140.97 -> 128.50 ms, median -12.38 +- 2.44 (game thread -11.3 +- 0.6). Functions x 1.14: eb12b6d1 6.62 -> 0.19, 1a472631 1.45 -> 0.05 (coloured skins as strips, 0 batches refused), dc_vu1 runner about -2,
particle quads about -2.5 (7,552 quads drawn, 0 to the kernels). Both discs carry the checking code (no NOSTATS=1): the level is 12-17 ms too high, the difference is not.

## hw-far2d (2026-12-24): the Werehog radar visible again, CPU cost (af716adbb against 0b029e3fa; Deck, PROF=0 NOSTATS=1, console cost model, one run each)

No measurable cost: the radar was drawn and sent before as well, only hidden by depth. Pairs by equal random state (`ab.py --state`, shift 0); no update has bit-equal vertices, as the clear quad's depth changed; vertex counts are equal in every
Dragon Road update. PVR fill of the now visible radar (about 11,000 pixels) is not in these figures and not measured. The same ELF run twice gives 0.00 ms in all 148 pairs, so one run a side is enough. A first pair was void: make in a Deck tree that
goes back to an older commit keeps the newer objects (the source comes back with its old time). Compare the md5 of the two ELFs before the runs.

## hw-skin2 (2026-12-24): skinned meshes (docs/VU1.md "Native strips")

- c0bfe2f21 `dc_skin_gs`, the GS range test two vertices at a time: bench corpus (363 meshes, 73,126 entries, equal before and after) over 11.66 whole passes in the cache simulator
  609.7 -> 602.1 cycles an entry, about 6 cycles a skinned vertex; Dragon Road (3,871 vertices an update) about 0.1 ms, an estimate. The commit's own figure (466.9 -> 427.8) is wrong:
  those runs took two thirds of a pass, not the same meshes. `stripbench.sh` needs SBN >= 12 for figures; SBN=1 only shows that it runs.
- Every vertex once (sno-nm1-v12, WIP commits 9e9a882b0, 5a8882fd9, cc8b1afa9; not on a disc, no game run): 327 meshes, same method (11.4-11.9 passes), cycles an entry, whole bench:
  672.0 old, 671.8 before the one depth question a part (cc8b1afa9), 661.4 with it: 1.6 %. The skinned functions 114.0 -> 109.3, `gs_pvr_vu_*` 18.7 -> 12.8. The kernels are far cheaper (dc_skin_p + n 56.0 -> p1 p2 h n1 na nb nl
  about 23), but copying (dc_skin_e 19.0, of it 9.2 D-misses), nm_skin 16.4, skin_run 11.7, skin_two 9.7, u_range 9.7 and bones 6.7 take most of it back. An earlier "halved" came from runs of part of a pass: wrong. ...

## Small exact savings (hw-small, from 2026-12-24)

Switch boxes, func_00363200: the boxes near the point are listed once and tested alone until the point has moved by 128 (32 with many boxes); before, all 312 / 735 box tests an update (DR / EGB) went through the sphere test. Estimate from the t18 recordings 0.06 / 0.17 ms, not measured. Exact: tests/asm_c/test_gamefast.sh "po", 30,000 calls of a walking point on two tables against the original, 0 mismatches; six controls for the list fail as they must.
Parameter lookup, func_00167170 (0.08 / 0.08): left. It keeps nothing between calls that proves the maps unchanged; a memo needs every writer of the two maps wrapped.

## hw-critick (2026-12-24): CRI server ticks only when they have work (src/platform/dc_critick.c)

At each vblank the state the servers act on is read first; the two CRI threads are woken only if one of them would do something. No timer. Not timed on hardware or in the emulator yet.
Tick at once (any of): an ADXT status 1..5, its stream ready / in error or its decoder in error; decoder object running; a PS2RNA setting that differs from the last one sent (volume, pan, rate, play, stop), flush; DTR copy running; DTX reply with entries, exchange off or not finished; a chunk on an SJX line; sound side playing or with chunks to return; AIXP / AIXT status 1, 2; ADXSTM reading or with a stop / start / seek request; disc request or drive status 1, 2; unknown file device or server; any callback; a start of a file that is not AST1 waiting for the original decoder (the tick's own GetStat reissues it: found by the test); a lock held; a pass under way; a server thread not asleep.
Volume, pause and stop of native streams act at the call (cri_adxt_dc.c); the same call leaves a changed PS2RNA setting only when the original object's own value changes, and that ticks.
25 memory images of real runs (Dragon Road title, loading, countdown, run, pause, resume, end; stage 1, Chip's voice line): all quiet.
Host, original code interpreted: the calls behind those runs 22.8k -> 0.7k instructions a field, 98 % of the ticks left out, every call result, sound-side call and CRI memory word per frame equal.
Estimate: the tick is 1.37 ms of a Dragon Road update (3.19 fields, hw-snd3); the reads that replace it touch ~270 cache lines a field, ~0.2 ms an update: ~1.1 ms less an update. ...

## hw-sweep (2026-12-24): the broadphase ray cast keeps its start marks (dc_gamefast.c func_00611EC0). ms NOT measured yet

Each update casts 6-13 rays in a row (traces drt_op1, tutt_hs5) with no change of the endpoint lists between them, and each cast marked the objects around its start point from
nothing (about 85 / 170 endpoints an axis in DR / TUT). The marks now stay from cast to cast and a cast walks only the endpoints between the last start point and its own; every
function that writes the lists drops them (dc_sw_key; PX_EDIT in dc_proxy.c, func_006093C0, func_0060A860). After a ray only the bytes it toggled are set back, not the whole array
(DR: 44k of the function's 116k instructions). 2 KB .bss; more than 2,016 objects, own axis lists or a cast out of a collector take the old way.
Expected from the instruction counts: 0.2-0.4 ms (DR), 0.1-0.3 ms (TUT). Tests: test_gamefast axs (120,000 casts, half on kept marks), test_proxy (600 worlds).
On / off on one disc: hold `sw_last.busy` (+8) at 1. ...

## hw-prep4 (2026-12-24): packets written and closed in one step, matrix wrappers in place, no VU0 register file but vf10

What the functions cost before, ms an update by the cache model (DR = hw-prep-n7 | EGB = hw-top egb_w0_lod4h), calls an update in brackets:
Matrix4_Multiply .42 (223) | .59 (346); packet close 0x537B60 .26 (633) | .44 (907); UNPACK packet 0x537D40 .15 | .28; GS packet 0x538210 .13 | .26; matrix copy .13 | .25; dma_chain1 .78 | 1.39 (not touched; now hw-tight's).
- A packet of known length no longer goes through open, copy and close: 0x537960 / 0x537B60 are left for packets others fill. The copy on the SH-4 (Flycast, gspacket_sh4.sh): 5 qwords 626 -> 310 ns, 12 qwords 1,328 -> 581 ns.
- Matrix4_Multiply writes no VU0 register but vf10: 175 cycles a call (mat4_eq). Who reads what: tools/vu0_live.py (lists 29 functions and exits 1; it is a list to judge, not a gate).
- Closed: mips_resolve (.10 | .14, 784 calls at EGB, about 36 cycles each).
- vf10 claim checked by running the 29 listed functions with other leftovers (review): 26 the same memory; 0x5B0FF0 / 0x5B1388 differ in fourth lanes only, their caller 0x5B1620 never; 0x5AAB38 in 1 of 796 runs (a y lane stored at 0x5B0458), a dependence the original has too. For 0x5B3F70, 0x5B2E90, 0x5AFA40, 0x5AAB38 many random runs broke off (188 to 796 valid ones). ...

## hw-sys3 (2026-12-24): interrupts, PVR DMA, sound thread, pad thread. NOT run in the emulator or on a console yet

Estimates are the cache model's (t18, Dragon Road, x 1.14). The KOS, sound / IOP and memcpy groups together were 6.4 / 7.2 / 4.3 ms an update (DR / EGB / TUT), of which ~0.7 ms profiler
interrupts and serial and ~0.4 ms the overlay of PROF discs: neither is on a game disc.

## hw-opb2 (2026-12-24, base hw-c19 2cdfc4890): fewer entries read by tz_pass; opb check and HUD looked at

## hw-critick2 (2026-12-24): the SNDFI sound thread reads only what is in use (src/aica/tools/irx2c.py, iop_env.c sif_copy)

Dragon Road n5 cache trace (6.33 fields an update), us per update: sndfi_call 556, IMP_sifman_7 174, n_chan_status 107, F_0ffdc 105, n_status_clear 100. The thread runs 200 times a second (the copy 100) and read all of it every time, used or not.
- 48 notes (44 bytes apart) and 48 voices (48 apart): n_note[] / n_voice[] say which may be in use, set from the store marks (iop_dm, now also over the voice records), cleared by the loops themselves. A record not in use is not read. The sequencer's own loop over the notes (0xffdc) is left at once when none is in use (the game's banks hold no sequence).
- The clear of 256 + 96 flag bytes touches only groups stored to, and marks only what it changed: the copy no longer compares those 33 groups each time.
- The mark scans of n_chan_status and sif_copy go a cache line (32 marks) at a time.
Host cache model of the driver (3,000 frames, banks of stage 1): 1,074 k -> 358 k misses; 223 k of the rest are up to 28 voices in use there. Size +836 B text, +132 B bss. Not timed on SH-4; estimate from the trace: ~0.6 of the 1.04 ms at 6.33 fields, ~0.3 ms at 3.19.
Other loops of the sound path in the same trace: nothing else runs over unused records for more than ~0.02 ms (func_00698AC0 0.017, func_00698D90 0.014); dc_rna_setdma 0.16 goes with the quiet CRI ticks (hw-critick). ...

## hw-solver (2026-12-25): Havok's constraint solver 0x5B3F70 native (src/game/asm_c/hk_solver_005B3F70.cpp). ms NOT measured yet

The solver keeps a constraint's two bodies in VU0 registers and gives six of its 21 schema types to VU0 micro code. Translated, each start copied all VU0 registers three times:
9.7 ms an update at Arid Sands and 5.3 at Rooftop Run right after GO (cache model, c18n disc; 0 in the other windows). Starts an update there, by kind (Arid Sands / Rooftop Run):
contacts 137 / 63, friction circle 98 / 46 (two starts each), two contacts 20 / 25, friction with turning 16 / 14 (two starts each).
Now one loop that works on the bodies in place, all types, and the end of each step (damping, rest, summed velocities). 14.6 KB of code for the translation's 26 KB.
Reads step a pointer behind an empty asm: with constant offsets GCC kept a pointer to every field on the stack.
Same bits, also in the element an impulse goes to (the one before, at the next start) and in vf15 / vf17. Not kept: the other VU0 registers. ...

## hw-solver (2026-12-25): Havok contact path native. ms NOT measured yet

- Contact rows 0x5AFA40 (`hk_contact_005AFA40.cpp`): expected 1-2 ms at Arid Sands, 0.6-1.2 at the EUC stage.
- Dispatch 0x5F4B60, 0x5F4ED0, 0x5924C0, 0x5FFB40, 0x5FC650: expected 0.5 / 0.3 ms.
- Penetration depth 0x61BD00 with seven helpers (`hk_depth_0061BD00.cpp`) and closest points 0x620D10 (`hk_closest_00620D10.cpp`): the model gives the originals 0.9 / 0.45 ms, about half should go.
- Result pass after the solver 0x5B71C8 (`hk_export_005B71C8.cpp`): the model gives the original 0.17 / 0.09 ms, about half should go.
Tests: th-hkcontact, th-hkagents, th-hkdepth, th-hkexport: random calls against the translations. Not done: an SH-4 run, the game, recorded calls.

## Interrupts, waits (hw-sys3, 2026-12-25, night). NOT run in the emulator or on a console yet, no ms measured

t18 trace, an update of DR / EGB (before hw-iopq and before the pad thread slept):
- Interrupt entries 227 / 290. Test builds only: PROF timer 60 / 68, serial 87 / 161. Holly 65 / 47: PVR DMA ends 48 / 30, PVR lists and render 9, vblank 4, maple 4, AICA DMA 1. Clock ticks 6. No event
  without a handler is enabled. An entry and exit costs 3.4 us (1.25 instructions, 2.2 cache misses), a DMA end with its handler about 6.
- PVR DMA ends: no interrupt for one that nobody waits for (d481a2a5c). Estimate -0.1 to -0.15 ms.
- Sleeps 36 / 40, about 11 us each: sound ticks 11 (hw-iopq takes most), INTC thread 7, pad 4 (gone in play), the rest the EE threads' gates. No uncontended semaphore sleeps.
- mutex_unlock searched KOS's sleep queue for a waiter each time (60 an update, 0.9 us); now only if one can be there. Estimate -0.05 to -0.08 ms. ...

## GS state on hw-sys3 (2026-12-25, night). NOT run in the emulator or on a console yet, no ms measured

- 7eff136e4 + 7705c03f2: `build_state` keeps what a state is without its texture (table `kt[]`, docs/PVR.md). 1.8 ms DR / 2.05 ms EGB an update before (t18 profile, 122 / 142 builds of 2,900
  cycles, half of it instruction-cache misses); 6,012 -> 3,348 bytes. Host: 292,000 builds equal, 12 controls differ. Estimate -0.6 to -0.8 ms.
- `dirty` says what changed (a bit per gs register, D_UPL a texture packet, D_ALL anything): a build with another texture only (55 %) looks at the texture and the order bits, the rest stays from
  `kl`; the four target registers are compared only after a write to them. Host: 43,900 builds equal. Estimate -0.2 to -0.3 ms DR / EGB.
- `list_ready`: what is missing in 1 call of about 10 (scene, segment, room, an ended list) is a function of its own, the header is written in place.
- Closed: waking uploads only when a draw needs them, found by overlap (hs5 traces: 42 % DR / 56 % EGB of the woken sets are drawn with, 33 % / 6 % overwritten before the next build): finding ...

## hw-preplay (2026-12-24, open): code a play runs first is pinned in the last step of the load (0d465cc18 on hw-pins 3aa25e4fd)

What it does: docs/MEMORY_FIT.md 20.11, comment in `play_watch`, src/mem/dc_cold.c. Gate, set before the runs: load at most +0.3 s, longest update and disc re-reads in play not worse.
Base dd67fd4b0 (disc `pinb`, PROF=0 with stats, model core flycast-model-keep2, disc speed model on). Load and first 10 updates by the update counter (memtrace.csv, 16.7 ms steps), the longest from the "slow:" lines:

## hw-repack (WIP, 2026-12-25): code pages of steady play, order file only

Steady page-ins are the largest single figure left at mission 105: 6.6-7.2 copies an update (pins in), about 14 ms at the model's 2.06 ms a copy. Everywhere else measured: Dragon Road 0.32 (0.7 ms), 102 0.2, 0x2E 0.
Cause at 105: code on 43 pages in 40 updates for 25 frames, 16 of the pages with less than 1.7 KB of code that ran. `coldall.py` places what a stage needs in 8 of 10 windows; what runs less often stays spread.
`tests/mem/coldfit.py` (with coldfit.c) puts everything any logged play runs on common pages and swaps functions until no stage needs more than --keep pages. First try on 11 cache simulator windows, not block logs:
all code they run is 962 KiB, 16 pages. Pages needed on average: 105 34.8 -> 24.0 (8 of them overlay and VU1), 102 24.5 -> 17, Dragon Road 21.9 -> 17, 0x2E 20.2 -> 19.
A stage left out gains nothing and loses 1-2 pages (105 left out: 34.8 -> 35.5), so every stage needs a log. No order file is changed yet, nothing replayed, nothing built.
Next: block logs of all stages (functions per 100 ms), kept with their ELF in MAINSTORAGE dcport/l2all/n1224 (scripts there too); coldfit.py on them; coldreplay.py --storm --stages old against new order, no stage worse; then one build, pairs at 105, 102 and Dragon Road. ...

## GS state on hw-sys3 (2026-12-25, night). NOT run in the emulator or on a console yet, no ms measured

- 7eff136e4 + 7705c03f2: `build_state` keeps what a state is without its texture (table `kt[]`, docs/PVR.md). 1.8 ms DR / 2.05 ms EGB an update before (t18 profile, 122 / 142 builds of 2,900
  cycles, half of it instruction-cache misses); 6,012 -> 3,348 bytes. Host: 292,000 builds equal, 12 controls differ. Estimate -0.6 to -0.8 ms.
- `list_ready`: what is missing in 1 call of about 10 (scene, segment, room, an ended list) is a function of its own, the header is written in place.
- Closed: waking uploads only when a draw needs them, found by overlap (hs5 traces: 42 % DR / 56 % EGB of the woken sets are drawn with, 33 % / 6 % overwritten before the next build): finding
  the overlaps costs what it saves, 0.2 / 0.05 ms net. hw-tex2's deferred packets (2b1db4d4d) are the better form of it.
- Closed: a whole GS state with its texture views as one memo (the texture changes in 55 % of the builds); the walk over the display list in func_000D2E10 (0.3 ms, all of it cache misses, ...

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
- Estimate from the cache model of 0x06's start (about 20 rings drawn, 2,203 vertices): dc_lit_e 0.34 + dc_skin_c 0.21 + light 0.04 ms, copying about 0.13: -0.45 ms an update, 0.024 a ring. Nothing where no ring is in view. ...

## hw-ringrow (2026-12-28): rings one behind the other are drawn in one go. ms NOT measured, not run in the game yet

- Kept lit meshes (dc_tp_t) whose records differ in the matrix alone (dc_strip.c in_row: mesh, state, lights by content, every batch wholly inside) are marked DC_TP_MORE and drawn by lit_row: one header and one run;
  each ring has its matrix (gs_pvr_vu_run_mat) and its batches turned away. dc_lit_m writes positions and light()'s kept words in one pass, 16 cycles a vertex by count.
- Before: 85 us a ring in the strip stage, 39 us on the state side (c27s trace of 0x4E, measured). ESTIMATE with the loop: 45-50 us in the strip stage, 0.35-0.9 ms an update with 11-25 rings.
- run_eq on 865979121, 52 frames, 1,308 meshes in rows: the number of visible triangles is the same in all of them, another sum in 7, 14 and 15. 7: the fog word under a header without one, which the PVR does not read.
  14 / 15: 100 triangles with another depth: a mesh that changes the drawing path half way, in the old program as well; where depends on how full the pool is. A copy of the draft without the comparison of the lights failed in 10 frames.
  NOT covered: batches turned away (the corpora have no directions of faces). pvrtest_run.c rounds u v to 16 bits before its sums: ta_pack does so or not by how full the vertex memory was. ...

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
- `strip_run`: batches that need no look (inside, no new alpha minimum, in the same chunk) go to the vertex loop, the light and the depth loop together, as plain_go's do; lights in groups of up to 64 vertices. Stage 0x2E (c22, cost model): 578 batches an update in `runs`, about 240 cycles each besides the vertices. Estimate -0.4 to -0.7 ms there; lit, environment-mapped and two-layer meshes everywhere. ...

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
- Pager (dc_cold.c next_keep): after the next and warm tiers and the enemy overlay, one page at a time, 500 ms apart, only while the drive is idle, over slots of file pages nobody asked for; two tries a page and play. ...

## hw-vu1page (2026-12-27): the play's VU1 microcode is one page, not four. NOT linked, NOT run, ms NOT measured

- The list still had the microcode of g67, before the native versions. In all c22/c23 serials with a play `fb 0` (no native version ever fell back) and the translated programs ran 0-0.35 % of the runs outside 0x2E
  (0 in 0x07, 0x3C, 0x4E, Dragon Road), 1.2 % in 0x2E. Yet first_pages read pages 79-81 at every play start and pinned them: three frames, up to three seeks, again after a restart. Page 82 (a80b1877) came from the disc in play.
- Now `[__cold_vu1_play, __cold_vu1_play_end)` holds the eight programs without a native version that a play was seen to run: 64,000 B by section size. coldsplit.py starts them on a page if they would cross one, and prints where they lie.
  Natives' translated versions left the list. On the page behind, not read ahead: 82b9cf29 (0x2E, 0x58), 404d6534 (night 0x4E on c21c / c22), 8a6fabee, 755c86fc and the bosses' 95a108bb (older discs only); then bca5ca92 (boss)
  and three that no log names.
- Expected, not measured: two frames less pinned in a play, two reads less at each play start and restart, none in play for a80b1877. A play that does fall back, or runs a program not listed, pays one page read. ...

## hw-afssize (2026-12-27): the size of a file is known at its open. NOT run in the game, ms NOT measured

- The game opens a file, asks its size and allocates in the same update. The size stood only in the entry's header on the disc (stored sizes are packed sizes), so the size query, or the read, waited for the
  drive on the game's thread. In play that hits every area start: with the pictures of six c23 starts 170-230 ms where two files open (0x07, 0x18), 0-117 ms in the others (upper bounds).
- ONEPS2.AFS now carries a list of all inflated sizes behind its table (10 sectors for 4,783 entries; the data moves back by as much). It is read once with the table, at boot (one read of 20 KiB, no seek), and lies in
  bits of the resident table that were free: no RAM. Over all 4,783 entries of the c20 disc: largest start sector 100,766 (17 of 20 bits), largest stored size 2,236,765 B (22 of 24), largest inflated 3,322,304 B (22 of 25,
  every one a multiple of 32). The reader and the builder refuse an archive that does not fit.
- `ADXF_ReadNw` of the game no longer waits for the header either: the job does, on the worker. The game polls the status in any case and ignores ReadNw's result. ...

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
- Against the 20 c23 serials: enemy pages read from the disc in play 7 -> 6. Those runs read few of them, because all pages of the overlay are read ahead as far as slots are free. A gain is to be expected where slots are short, ...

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
- Host: tests/asm_c/test_orb.sh. ...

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
- Estimate, from instructions and misses in that trace: -0.3..-0.5 ms late in 0x42, -0.15..-0.3 elsewhere. ...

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
- Test: pvrtest_strm case 43, with the end of the DMA chain before the copy as in the game (without it the case passed with the old source too): old 0 of 12 clears are no scene, 5 background copies a picture, `promoted` +1; now 12 of 12, 3, 0. Late 0x07 has no such updates (one of 305 ms: code pages and drive). ...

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
  packet form are read as garbage and give another hash for every memory layout. `dc_nnmesh_call` always declines in this test (dc_strip_run is not linked): its inside is covered by call_eq.sh only. gp_rec.sh equal, gs_pvr_regset 0 of 1,000,000 differ. ...

## hw-tproom (2026-12-28): more meshes are kept for the second pass. NOT run in the game yet, gain estimated

- Kept only with 6 chunks left behind it, a mesh was refused between 9 unused chunks of the pool's 32 and the 4 at which the pool is sent. Now 2 chunks, 6 only with a mesh in the queue that is cut at the near plane or the window; and a mesh
  without room behind the waiting ones begins the next queue instead of being drawn at once (`DC_TP_FULL`). Estimate: -0.2..-0.4 ms a stage.
- `run_eq.sh`, hw-c26 6d49c196e against this: kept 1,068 -> 1,372 of 3,624 meshes, lists sent 694 = 694; 47 of 48 frames equal as shown. The script says FAIL for frame 2: one mesh (51 vertices) the old build left to the old calls near the
  pool's end is now kept, so its fog comes from the PVR's table and not from its vertices (gs_pvr.c `fog_other`); position, depth, texture, colour equal. Room as the cause is read from the code, not traced.
  A GIF strip without PRIM right behind such a mesh gets its last two vertices without fog, kept or not; only the test makes one.
- N in the bosses (hw-palbank): a RAM dump after Dragoon (c24 game disc) has `dc_perf_lost` 184 = `pal_full` 184, with units of the last picture in all four banks. ...

## hw-upl26 (2026-12-28): what is left of the list block, and the pages of a pause. NOT linked, NOT run in the game yet

- Late 0x07 (c24, cache model, 5 updates, checks out): 12.4 ms "GS state, TA lists" is flat. Largest: `ta_opb_est` 1.6 (not on the console since c25), `gp_regs` 0.8, `gs_pvr_vu_run_open` 0.7, `build_state` 0.6, the display list walk 0.5, `tz_pass` 0.5, `ta_grow` with its callers 0.4;
  texture packets 2.0 in seven functions. On c25's trial disc (boss Raybird) the packets are at 0.8 for 253 of them, `rs_wake` 0.1. No single cause of 0.5 ms is left there.
- `tz_pass` read the header and the last vertex of every far run also in the opaque and punch-through lists, 1.9 us a run in instructions alone (139 runs an update late in 0x07; 0.9 ms at the start of 0x4E). Once the written depth is at the ranges' bound,
  header and range are passed over with one word read. Estimate: -0.15 ms late in 0x07, -0.3 at the start of 0x4E.
- test_ta_pass self: old and new source give the same result, 215,595 entries fewer read. With both it ended with rc 1: in 2 of 1,094,332 lists a run that may keep GEQUAL was not noted as a covering rectangle; the test allows that now.
- Pause: opening or closing it read three code pages from the disc one after the other in 9 of 9 pauses (ad175, c24: 0.4 s, 1.1 s in 0x4E), at 00367720, 00368010, 002C2140, all in the tier rare. The 24 functions (7.3 KB) of a pause that lay in rare or warm ...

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
- m60 not counted. An update that is not drawn skins nothing (by code). ...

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
- Checked: `tests/pvr/run_eq.sh seen` on 1b5198b86, 36 frames in Flycast: the same number of visible triangles in every frame; turned away and sent 420,788 -> 404,028 (on 43cafd340). A planted wrong sign lost 167 to 3,537 ...

## hw-restpose (2026-12-28): keyframed bodies with an unchanged pose are now really left alone (0x5D1680). Ran in the 27 stages of 28 December without a fault (emulator, not a console); its gain was not measured on its own; ms ESTIMATED

- The short way of dc_proxy.c never applied to a keyframed body whose island is awake: the step writes 1 / its time into the fourth words of its place (+0x11C) and of its new centre (+0x13C), the call writes the matrix's and 0,
  so "changed nothing" was never true. 0x4E at 14 s (c27, block trace): 13 calls an update, 8 of them with the pose of the update before, all 8 in full; RAM dumps show 30.0005 in both words and nothing else that changes.
- Now both words are outside the sum and a call left out sets them itself: the memory is the call's, bit for bit.
- Estimate: 8 x 0.023 = 0.18 ms an update in 0x4E (emulator model), 0.24 on the console; elsewhere by the number of resting platforms, switches and traps that are awake.
- Host: tests/asm_c/test_setpose.sh; the world's step in it writes the two words now, two new controls.
- Effects in 0x4E, same trace: 12 to 33 effect objects stepped, a third of them drawn; one outside the view costs its counters only (births and steps wait for the drawing). What is left is spread out: about 5 nodes born and 5 ended an update 0.4 ms, drawing 0.5, stepping 0.2. ...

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
  What still differed were words 5 and 7 of cut vertices under 16-bit UV without offset colour (stack leftovers the TA does not read): pvrtest_run.c leaves unread words out (read_). ...
