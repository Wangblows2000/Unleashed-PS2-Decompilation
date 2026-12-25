# hw-c20: what the batch holds, and what comes out first

Base: hw-c19 7078e820a (the disc of 2026-12-25, c19x). One merge per patch: `git revert -m 1 MERGE` takes it out again (of one branch
the newest merge first). ms = the authors' estimates for an update, none measured in the game. "Host" = compared with the original or
the old code on the host. **2026-12-25, laptop:
the release ELF of 017898cba (without the 0x167E80 native, dropped by the build until 6f608b3cf) linked and ran in Flycast without a
fault or hang: title, Dragon Road, Apotos day by the left route, tutorial, 0x2E; the boost gauge fills. No stats disc, no timing and no
console run yet.** Every one
compiles for the SH-4 unless marked. Delete this file when the batch is through.

| merge | patch | expected ms | not tested, beyond the above |
|---|---|---|---|
| dbecda2af | GS range test of skinned batches, two vertices at a time (plain commit: `git revert`) | 0.1 | - |
| e96745b97 | hw-tex2 633f6d1fc: a texture packet known by a mark in itself; view of a texture in one step; the 8 KiB table is gone | not stated | game: "known packets differ 0" is the condition |
| 7effdaa0d | hw-prep4 a555620fa: matrix wrappers, GS / VIF packets of known length as natives | 0.3-0.9 | a clean DR + EGB is the condition |
| f5f5e990d | hw-sys3 d9bcac991: Holly interrupts, uptime clock and PVR DMA without KOS detours; pad frames at the game's read; sound thread idle loops | not stated | interrupts and DMA on a console |
| 4541c5ee9 | hw-opb2 8cda89145: a near batch takes only itself out of the far entries | not stated | - |
| f15cdd336 | order list names of dc_strip.o (in c19x) | 0 | - |
| 146ec0774 | hw-sys3 c65aaa63d: a motor command wakes the pad thread. Belongs to f5f5e990d | 0 | console |
| 423efd356 | hw-order2 1fdd95e9a: new order list, coldsplit.py leaves out renumbered statics | I-misses -13 % (replay) | the list with this batch's sizes |
| 9ae437023 | hw-critick2 0193245ab: SNDFI thread reads only notes, voices, flags in use. Replaces two loops of f5f5e990d: revert this one first | not stated | host run of the merge with hw-sys3 was stopped |
| 9751a0714 | hw-solver 8ca0c013e: Havok's constraint solver as one native | not stated | works only in 0x1E and 0x12 of the profiled windows: run both |
| bf5a21754 | hw-opb2 646d99c0d: HUD channel evaluation asks 0028B990 only for the channels it changes | not stated | host test not rerun after the merge with 0349b4445 |
| d022a2b59, e0b29b27e | ledger text; tests only | 0 | - |
| c9fa8c99d | hw-skinenv bf63a3088: Chip, brht_m as skinned strips with an environment map | 0.7 while Chip is on screen | stripbench; look at Chip's texture in the tutorial |
| 7dbf1c1e7 | hw-tex2 f930c5786: a texture and its CLUT wake in one step | not stated | - |
| e3e272124 | hw-prep4 ea997857b: material cache lines asked for early | 0.05-0.1 | - |
| 95278c59f | hw-prep4 c1b4e2853: point, translate, scale kernels | 0.05-0.1 | - |
| 231644152 | hw-prep4 29f2edf43: mesh set culling | 0.15-0.3 | - |
| 7f3e8fb86 | hw-prep4 d647013d2: displayer prefetch | 0.05 at most | - |
| c0beb558e | hw-sys3 7eff136e4: GS state kept when only the texture changed | 0.4-0.6 | joined by hand with hw-tex2's tex_view; tests/pvr/state_eq.py is written for the code before that |
| 6889271a8 | hw-hot2 945449a34: gamelink no longer drops the natives of 0x1F9590, 0x1F9600, 0x1F9670 | 0.05-0.1 | these three natives run for the first time |
| 68b1c62e1 | hw-hot2 14f59543e: 9 natives (physics rays, child pairs, closest pair, phantom cast, animation control, bone pose), FSQRT in place | 0.3-0.5, most in the tutorial and at night | part of test_phys2's negative controls |
| d88c3d301 | hw-solver 0558866ed: Havok contact rows 0x5AFA40 native, no VU0 micro starts | -1 to -2 PTR, -0.6 to -1.2 EUC after GO, ~0 elsewhere (estimate) | SH-4 run, game, ms, no negative controls; host 100,000 manifolds equal |
| 1d9a61779 | hw-sys3 31fa29201: hang report names the render the PVR did not end, all SB_ISTERR bits | 0 (diagnosis, wanted on the next console disc) | link, emulator, console; no host test |
| a456ffcdf | hw-tex2 2b1db4d4d: texture packets put off until a look-up (read by a07aa7cd2c9104e81). Stats run: known packets differ 0; read 'packets put off N, looks M' | -0.3 to -0.5 an update (estimate) | any disc, ms; failure would be stale textures |
| e12604cd8 | hw-sys3 7705c03f2: table of 16 GS states without their texture (read by a1d6841768ab1b0a1) | -0.3 an update (estimate) | link, any disc, ms; failure would be wrong polygon headers |
| e26702c00 | hw-pvrhang a6d2932f4: the game never continues a scene (TA_GAME_PASSES 1), it cuts, as before hw-pool2 (fix for the Apotos render hang; LIKELY, not proven, not reproduced) | 0 or a small loss (not measured) | link, emulator, console; only the console can show it |
| ee4b204a5 | hw-pvrhang f2683b612: vertical scaler 0x400 for every render (Sega bug list no. 13; TV cables only, VGA unchanged) | 0 | link, emulator, console; no flicker filter on a TV any more |
| bb9e7accf | hw-tex2 8234e8795 + 87f53ed47: set entry in one cache line, palette bind without sync (read by ac11) | -0.1 to -0.2 an update (estimate) | any disc, ms |
| 5afa97a40 | hw-onepath2 09f72b6c2: usual mesh in a strip function of its own (read by a666; out together with 8d1a3f0c7) | -0.7 DR, -0.8 EGB, -1.5 0x3C (estimate) | tests/pvr/run_eq.sh, any disc, ms |
| 23b61f64a | hw-onepath2 f0e0bb047: PRMODE / PRMODECONT / FOGCOL sent again end in the table (read by ac11) | -0.15 DR (estimate) | any disc, ms |
| e70139977 | hw-onepath2 d84370666: mesh packet straight from the chain (read by ac11) | -0.1 DR (estimate) | any disc, ms |
| 5cd1008e5 | hw-onepath2 2c267c59c: chain walk (read by ac11; host walk_eq identical) | -0.15 to -0.2 DR (estimate) | upload calls and native mesh packets in the host test, any disc, ms |
| 22fd8bf85 | hw-onepath2 8d1a3f0c7: branch that cannot run left out (belongs to 09f72b6c2) | 0 | any disc |
| f31b98f14 + the commit "plain_rare calls near_batch" after it | hw-kern 6ebe55001 + 38f3e3a3e + 1aa629189: near batches, cut (cache use read by a666, the rest by ac11; host near_eq 0 bad) | -0.5 DR, -0.5 TUT, -0.8 EGB (estimate) | broken copies, any disc, ms |
| 62dc51167 | hw-kern 4a84e88e3: zdep constants in registers (read by ac11) | -0.05 (0x3C, estimate) | any disc, ms |
| 9c4c15fcf | hw-kern d78f452b7: put_const asks for the next line ahead (read by ac11) | -0.05 (estimate) | any disc, ms |
| 870da69a2 | hw-pose 3be0621f4 + 4a2c20538: Havok animation controls and pose transforms native | -0.5 at night (m60, CHN), ~0 DR (estimate) | link with the wraps, game, ms; host th-hkpose 0 different |
| bb07b0f34 | hw-preplay: 0d465cc18 first code pages pinned before play; 118ad4a71 + 1f9566de7 code pages by 4 KiB parts (read by a666) | -1.8 PTR after GO, -0.3 EUC, ~0 DR / EGB (estimate) | vmtest.elf and coldtest_gdi FIRST (commands in 118ad4a71); needs the new COLDSUM.BIN; paged fault: revert 1f9566de7 and 118ad4a71 only |
| 5809181b3 | hw-repack eecab35bf: tools for a repacked cold code order (host only, no order changed yet) | about -3 at mission 105 once the order is made (replay estimate) | repack.sh, a disc with a new order |
| 9b7703e92 | hw-pvrhang b1117c2e0: ta_pack.sh without further passes (test only) | 0 | - |
| 230769418 | hw-iopq 7e718d0d7 + aa7a8afac + a0b49f611: sound thread sleeps over ticks that do nothing (read by a666; the last fix by ac11); perf line without normal fields (aa7a8afac, read by ac11) | -0.4 to -0.5 DR, -0.1 to -0.15 perf line (estimate) | real semaphore path, emulator, game: LISTEN for cut or hanging sounds; the perf line's picture. aa7a8afac can be reverted alone by its hash |
| 6c35d97e4 | hw-pose db742140b: Havok pose combine native | -0.05 at night (estimate) | game, ms; host 0 different |
| d9e209365 | hw-solver 3d75233ae: Havok contact dispatch native, five functions (read by ac11) | -0.5 PTR, -0.3 EUC after GO (estimate) | 5F4B60 compiled only; SH-4 run, game, controls. A crash at PTR / EUC after GO: take this out first |
| 3e7bba635 | hw-sys3 ceafbc2c9: list_ready, short way for the usual call (read by ac11) | -0.1 to -0.2 (estimate) | the list writing has no host test; link, any disc, ms |
| b4efde381 | hw-prep4 d2d78889b: chip draw pass native (read by ac11) | -0.2 to -0.4 (estimate) | controls, game, ms; host 60,000 calls 0 different |
| acd1e1a51 | hw-prep4 e427e5e51 + 87cae3667: matrix and light matrix kept over the mesh sets of a node (read by ac11) | -0.1 to -0.4 (estimate) | 87cae3667 not in the comparison run; a scene with posed models of rigid and skinned parts (light, position) |
| f266fc4bc | hw-resolve e15cf8dd0: eight more functions with a cache per computed-call site (all eight below 0x6FF1E4 = main program, none in an overlay) | -0.07 everywhere (estimate) | not built (gamelink), any run |
| 33fdb25ce | hw-pose d9f40a532: 0x543FF0 controls prefetched (read by ac11) | -0.02 to -0.04 at night (estimate) | game, ms; host 200,000 cases 0 different |
| 89073972c | hw-pose d1acaf200: Havok wavelet sample 0x540010 native (read by ac11) | -0.05 at night (estimate) | negative controls, game, ms; v0 taken as unused |
| 6dc3ce4f5 | hw-pose 0f08626ff: bone lookup 0x260250 tries the last node first (read by ac11) | up to -0.1 at night (estimate) | game, ms; host 0 different |
| 1ff1dfec3 | hw-pose 22c974a21: 0x5447E0 only controls with a weight (read by ac11) | -0.03 at night (estimate) | game, ms; host 0 different |
| bb07f7714 | hw-pose d8002cfee: hw-hot2's natives of 0x542890 / 0x545270 deleted, dc_hkpose.c wraps both | 0 | that both wraps resolve in the full link |
| 08ca4fbfc | hw-sys3 62d640560: build_state, dirty as a bit mask, another texture only looks at the texture (read by ac11) | -0.2 to -0.3 DR / EGB (estimate) | five new controls, link, any disc; failure would be a wrong or stale state |
| 3689489a3 | hw-iopq 7920c39b4: libm kernels, sinf, tanf, rand native (read by ac11) | -0.05 to -0.1 (estimate) | link, game, ms; host 4 M arguments 0 differ |
| f191c13e9 | hw-hot2 fa78ebdf2: a linked address is called without a memo lookup (read by ac11) | -0.2 to -0.4 everywhere (estimate) | link, any run. Computed calls crash: take this out first (a wrong pointer faults at its pc, no BADCALL report) |
| 584c5ab7f | hw-hot2 faa28d693 + e60ccf7ed: nine natives (2D fitting, world ray, segment / triangle, key quaternion, vectors; read by ac11) | -0.3 to -0.5 DR / TUT, -0.2 night (estimate, still with the model draw, which hw-prep4 has) | link, game, ms; host 0 mismatches |
| f8eaa25af | hw-solver 57af4259d + 49baa9c5b: Havok penetration depth 0x61BD00, closest points 0x620D10 native (not read by a second agent) | -0.45 PTR, -0.2 EUC (estimate) | SH-4 run, game, ms, controls; results 1 and 2 of 0x61BD00 never came up; 0x620D10 with stand-ins for its callees |
| 9aa611799 | hw-pose f77ce8779: the two fast paths of 3be0621f4 and d1acaf200 compare with the linked functions (they were dead on the console; read by ac11) | makes those two work; 0f08626ff is -0.07, not -0.1 | full link, game, ms; host 0 different |
| 1423516fc | hw-tex2 412c8361e (read by a07) | up to -1.8 where the flush happens | game, ms; watch flush counters and cut pictures |
| 6452d4914 | hw-tex2 249b24610 (read by a07) | -0.04 DR, -0.15 EGB (estimate) | game, ms |
| f15a20b01 | hw-tex2 6dc7a0769 (read by a07) | -0.1 to -0.4 (estimate) | game, ms; 'PVR-GUARD far entry is none' must not appear; far_eq.sh |
| 28cb0e245 | BOOST GAUGE 60eadf2eb: mips2c.py takes a call's float result read behind a branch; 24 translated functions change (read by ac11; a4ea reads the rule) | fix, no ms | link, game; boosting now widens the view (70 to 100 degrees, before near 60), so it draws more than c19x: suspect for higher ms or a full TA room in a boost; all translated units are made again; Apotos trace HUD+0xC1C must be 3.0 |
| d6afa6458 | hw-order2 d13eebdc5: order_offline.sh, the order list on the laptop | tool | the run on c20's ELF |
| 062bfcc8b | hw-hot2 25727822c: particle emission set-up 0x102DC0 native (read by ac11) | -0.1, SEA / m60 -0.2 (estimate) | link, game, ms, controls |
| 875a17d13 | hw-coll fe62ef9ea: game rays 0x1F2890 that hit nothing answered from one box (read by ac11) | -0.5 to -1.0 day (estimate) | game, ms; FIRST SUSPECT for a fall through a floor or a missed wall; box dropped with changed lists only read |
| 61e23bd78 | hw-coll d82b245d5: broadphase move with no neighbour passed = three compares (read by ac11) | -0.2 to -0.35 SNW / PTR, -0.1 else (estimate) | game, ms |
| d50f3efac | hw-coll be1882d8d: closest-feature search steps in one file (read by ac11) | -0.1 to -0.2 (estimate) | game, ms, controls |
| 3690dba86 | hw-csd baea1d44a: HUD draw walk keeps the shown nodes (read by ac11) | -0.15 to -0.2 (estimate) | link, game, ms; HUD parts missing: this one |
| 33b76d30b | hw-csd 45381f77b: HUD channels in one pass (read by ac11) | -0.05 to -0.1, tutorial -0.2 (estimate) | link, game, ms; boost gauge wrong: out first |
| 21a299f8f | hw-csd 133c7fc72: HUD pattern node 0x280F70 (read by ac11) | -0.1 (estimate) | link, game, ms |
| 516bcd65d | hw-prep4 6f13f2bc0: object draw set-up in one native (packet read by a666, rest by ac11) | -0.05 to -0.15 (estimate) | game, ms, controls |
| 66f84beb0 | hw-prep4 d8bb87a37 + f27117745: object transform 0x1EF2E0, area flags 0x2DADB0 (read by ac11; 633158fda left out: its six helpers are natives already) | -0.2 to -0.35 DR (estimate) | game, ms, controls |
| 2df4a4d5f | hw-sys3 d481a2a5c: the end of a PVR DMA nobody waits for makes no interrupt (read by a666) | -0.1 to -0.15 (estimate) | link, emulator, console; hang photo: bit 19 set in IST N is normal when the dma line says 'end' |
| a08b77195 | hw-prep4 f724936eb: test_matobj for d8bb87a37 / f27117745 (tests only) | none | its four new controls |
| 26f6ce8b7 | hw-hud2 afa714598: GetSceneByKey compares names by words (read by ac11) | -0.08 (estimate) | link, game, ms |
| da708f1a8 | hw-onepath2 1d5609116: a 2D quad under its own GIF tag straight to quad_run (read by ac11) | -0.1 to -0.15 (estimate) | compiled only |
| d358baac3 | hw-onepath2 e360edbec: object pointer estimate from a quarter of the samples (read by ac11) | -0.3 to -0.5, console only (estimate) | console; Flycast runs the old scan; full tests/pvr/ta_pack.sh in the morning; TA overflow on the console: this one |
| a25397bd7 | hw-tight 1ad99c2d9 .. 0b44196a0: 12 native files at -Os, rare blocks in three classes, single d8dd38e2 quad through dc_quad_draw (read by ac11) | -1.2 DR / EGB, night 0x3C -0.4; blocks -1 to -1.5 with the new list (estimate) | link, game, ms; bit equality of 11 files at -Os; blocks.txt must be made again |
| 937f173cb | hw-tight 816d39c35 + 4ebb07c44: blklines.py, dc_vu1.c at -Os, quad_eq | in the row above | as above |
| 33504a33b | hw-coll 7466c7a71: linear cast, convex against triangle, mesh triangle native, dc_cast.c (read by ac11) | -0.1 to -0.2 (estimate) | link, game, ms, controls |
| 06eda1d3e | hw-coll 9dbe69d7d: linear cast against many children 0x55C830 (read by ac11; out before 7466c7a71) | -0.05 to -0.08 (estimate) | link, game, ms, controls |
| c541a4ba9 | hw-sys3 e93669008: genwait_wake_one skipped when nobody can wait (read by a666) | -0.05 to -0.08 (estimate) | link, emulator, console; a thread that never wakes: this one |
| 4f229d544 | hw-hot2 4f543bdae: character proxy natives, six files (read by ac11) | -0.1 (estimate) | link, game, ms, controls; characters fall through the ground or slide: this one first |
| 5d526110e | hw-solver 017410c5e: Havok result pass 0x5B71C8 native (read by ac11) | -0.1 PTR (estimate) | SH-4 run, game, ms, controls |
| 26ac1f003 | hw-solver be910edf9: MOPP tree walks 0x630FE0, 0x62F5E0 rewritten, the old ones out of dc_gamefast.c (read by ac11) | -0.3 to -0.5 PTR, -0.1 to -0.2 with rays (estimate) | SH-4 run, link, game, ms, controls, test_gamefast and test_proxy after the move; fall through a floor: after fe62ef9ea this one |
| be238fa58 | hw-hot2 7e3933ff6: camera place and view planes 0x29DA80 native (read by ac11, a246) | -0.03 to -0.04 (estimate) | link, game, ms; wrong culling at the picture's edge: this one |
| be9c94630 | hw-hot2 27ec09bce: sound slot loop 0x2C5200 native (read by ac11, a246) | -0.01 to -0.02 (estimate) | link, game, ms, controls |
| bea0dbb3a | hw-hud2 adc326e6d: the HUD's four scene questions without counted pointers (read by ac11) | -0.07 (estimate) | link, game, ms; HUD part hidden or stuck: this one |
| bb04cffdd | hw-solver a74fc15fb: box bounds 0x594AF0, box-box set-up 0x5F4700, island walk 0x6372C0 native (read by ac11) | -0.25 PTR, -0.15 EUC (estimate) | SH-4 run, link, game, ms, controls |
| d205eda35 | hw-sys3 47e04cea4: hang report skips the grown genwait_wait wrapper (read by ac11) | 0 | link, run |
| 2c597e28f | hw-sys3 2b500cccd: palettes, fog colour and clip value written only at a render's start (read by a666) | about 0; may matter for the console hang, unknown | link, emulator, console, the palette queue; wrong colours or fog: this one |
| b0b11cec0 | hw-hud2 69c6a352e + 44253b221: near_batch / spill copy rows in one MOVCA.L loop (read by a666) | -0.05 (estimate) | link, game, ms, near_eq break |
| 3e9145ea5 | hw-tex2 3da19702d: a pool full of waiting entries no longer cuts a scene, strm_shut (read by a666; ta_pack.sh PASS) | about 0, picture fix for 0x4E and bosses | link, emulator, console; something missing behind a hole of a late leaf: known cost |
| 64eeaaac8 | hw-coll 21166db17 .. d3a2ad491: lock, capsule, tree box queries, phantom; five doubles deleted (read by ac11) | -0.1 day, -0.15 to -0.2 EUC / PTR (estimate); 9dbe69d7d is 0 now | link, game, ms, test_cast's controls |
| 6ade78dc6 | hw-sys3 c7ddb87d5: a mesh whose matrix has a NaN or an infinity is dropped where the matrix arrives (read by a666) | +0.05 (estimate), guard, not the hang's fix | link, emulator, console, note_eq / quad_eq |
| 7f277e0d1 | hw-hot2 b902cc4f8: natives state machine message 0x163B90, update 0x161D50, task holder 0x1688A0 (read by ac11) | -0.08 DR and tutorial (estimate) | link, game, ms; suspect first if player states stop changing or a message is lost |
| a300f1be0 | hw-sys3 c7ddb87d5: a mesh whose matrix has a NaN or an infinity is dropped where the matrix arrives (read by a666) | +0.05 (estimate), guard, not the hang's fix | link, emulator, console, note_eq / quad_eq |
| e45256dcc | hw-hot2 960e970e7: natives filter key index 0x1FEE70, 0x1FEF90, affine matrix copy 0x1F1450 (read by ac11) | -0.1 DR and tutorial, -0.01 Chun-nan (estimate) | link, game, ms; suspect first if the wrong things collide |
| 3fa87343f | hw-ray 12c19130b: ray casts 0x611EC0, 0x587280, 0x587470, 0x5F37A0: filter in place, walk in registers (read by a88, ac11) | -0.05 to -0.1 DR, -0.3 to -0.5 tutorial (estimate) | link, emulator, console, ms, test_proxy.sh, test_gamefast.sh after the merge |
| d42ead0cd | hw-tight 6ae3d32e2: 18 more service files at -Os, 36 KB less code (read by ac11) | -0.15 DR and EUC (estimate) | link, game, ms; RED WITH HANGS: revert this one first (dc_ps2k_thread.c, dc_mips_rt.c, dc_dma.c) |
| 8c031ce75 | hw-tight fe283b2f9: tools/prof/blocklist.sh and its first blocks.txt, 671 functions (read by ac11) | in the pgo2 row | link, game; the list is made again on the Deck after the last merge |
| 1abecaaa4 | hw-solver 4be51d390: NEEDED fix of 49baa9c5b (0x620D10), the result buffer holds all nine floats | 0, fix | link, game |
| ebcf66692 | hw-solver c3e8c0f94: natives hull step 0x61AB00, support vertex 0x61A8C0 (read by ac11); its 0x631CE0 / 0x592BF0 left out, both were there | -0.02 (the author's correction: 0x61AB00 is already inside 0x61BD00) | link, game, ms |
| 2f5813e39 | hw-tex2 e00192053: 16-bit texture coordinates where a scene nears the vertex buffer's end (read by a666; one-pass ta_pack PASS) | not estimated, fewer cut scenes | link, emulator, console, ms |
| 1d7b39598 | hw-tex2 3dc5d5169: strm_shut leaves 10 chunks; alpha table of a joined batch (read by a666) | 0, fix of 3da19702d | link, emulator, console |
| 8bbf0bdeb | hw-tex2 b3471a472: 16-bit coordinates only where the scene needs them (read by a666) | less than e00192053 alone costs | link, emulator, console, ms |
| f2974add9 | hw-repack 14be4eb66: coldfit.py --loads for the morning's cold order (tool) | with the order: page-ins 16.25 -> 5.72 in the sum of four stages per 100 ms step (replay) | disc |
| 58ad601e8 | hw-coll 05d370583 + 8ca135be2: turns by a matrix, motion state, triangle corners, list search (read by ac11) | -0.05 day, -0.1 PTR (estimate) | link, game, ms, negative controls |
| 74bc9d1eb | hw-abi2 41713702c: bench disc only, last row MYKr drives the Apotos route over the place of the hang (read by ac11) | 0, sweep a minute longer | disc, run |
| b3eca19d1 | hw-solver 9b1cd5d3a: motion step after the solver 0x5D66B0 native, 0x5D46C0 moved to its own file, one body for both (read by ac11) | -0.05 PTR, -0.03 EUC (estimate) | link, game, ms, test_gamefast after the move; suspect if bodies move oddly |
| 55c35b482 | hw-coll 8c23ed1e3 + d1942ede7 + b9f7c7193 + 5cf645e31: drivers of the physics step and pair handlers native, motions of up to 32 quiet islands first (CHANGES THE ORDER); one merge, they only go together (read by a03b) | -0.2 to -0.35 (estimate) | link, game, ms; suspect if physics is odd or the stack is overwritten: revert this merge whole |
| e0d0ce1f7 | hw-tex2 d9ada824c: before a cut for the vertex buffer the waiting lists are packed in the pool, strm_known (read by a666, their line is in) | about 0 | link, emulator, console; stats disc: flush pool, cuts for the vertex buffer, opb at 0x4E, 102, 103, Apotos z 542-605 / 639-700, boost at full energy; PVR-GUARD must be 0 |
| cd707705e | hw-caps e5cd368a3 + 672246b1f: capsule contacts 0x566950, 0x6331D0, 0x564CC0, 0x632E60 native (read by a246; the alignment fix by ac11) | -0.4 to -0.6 m60, 0 elsewhere (estimate) | link, emulator, console, ms; suspect if fights have odd contacts |
| d83f2af7e | hw-sys3 ff5c58edf: three divisions a state and a chunk by one FDIV, ta_udiv (read by ac11) | -0.05 (estimate) | link, emulator, console, ms |
| 3243eb1a7 | hw-hot2 94d7e4b1c: natives player velocity split 0x183F10, effect switch 0x2AFAE0 (read by ac11) | -0.04 DR / tutorial, -0.06 Chun-nan (estimate) | link, game, ms; suspect if the player moves oddly on slopes |
| 6097a2f7f | hw-hot2 39d17049c: natives collision filter virtuals 0x1F3100, 0x1F3200, 0x1F3320, 0x1F3350 (read by ac11); its 0x1EFF10 left out, dc_cast.c has it | -0.03 (estimate) | link, game, ms; suspect if the wrong things collide |
| 9ddc59194 | hw-iopq 39a449169 (cherry-pick, ba1469c2e below it stays out): pad action map 0xE2160 as one loop, 0xE29D0, 0xE2B30, 0xE1400 native (read by aee7) | -0.1 everywhere (estimate) | link, game, a real pad, ms; suspect if buttons are lost or repeat wrongly |
| 6d01ced24 | hw-solver 500673992 + the n = 0 guard after it: contact manifold 0x601490, 0x615610, 0x6209F0, 0x61C050 native (read by a246) | -0.15 PTR, -0.09 EUC (estimate) | link, game, ms; every convex contact goes through it: first suspect if bodies sink, jump or hang |
| dcfeed6b3 | hw-solver 6281d023b + 53a38dab5: box against box 15-axis test 0x603330 native; the n = 0 guard as its author made it (read by ac11) | -0.04 PTR, -0.02 EUC (estimate) | link, game, ms |
| e05a9b134 | hw-abi2 19052b935: eleven functions reached only by vtable or pointer return their float again (collision columns, height field) (read by ac11) | 0, bug fix | equality run, link, game; collisions with columns, boxes and height fields change towards the original: suspect if the ground or a trigger behaves differently |
| f850d2707 | hw-hot2 a9b5f5e7d: task walk 0xE48A0 with three arguments, one kind test per run of tasks (read by ac11, a246) | -0.1 everywhere (estimate) | link, game, ms, test_gamefast after the merge; every task goes through it: suspect if an object never updates, never ends, a stage does not start; table changed during a walk: fixed by hw-hot2 9fe2934e3 |
| 20390aab1 | hw-hot2 0e87e7bbb: natives stage paths and the walkers on them, 0x2276F0 .. 0x238F60 (read by ac11, a246) | -0.1 to -0.15 on 0x3C while a path is searched, 0 elsewhere (estimate) | link, game, ms; suspect if rails, forward paths or the camera path go wrong |
| 7d2b348d1 | hw-hot2 9fe2934e3: fix of a9b5f5e7d: may-update slot read for every task (overlay over a table) (read by ac11, a246) | a few loads per task back (not measured) | link, game, ms, test_gamefast after the merge; belongs to f850d2707: take both out together, this one first |
| 52ac5a80d | hw-abi2 bd164997e: sin, cos and tan of doubles: the kernel's second double passed whole (read by ac11) | 0, bug fix | full build, link, disc; NaN in sin / cos / tan of doubles before (host run of ad613); suspect if the link reports argument slots in 0x673328 .. 0x688548 |
| c472e327e | hw-hot2 2ca0e6c02: Havok linear cast 0x582040 native (read by a246; ac11 only skimmed) | -0.1 on 0x3C, 0 on DR / EGB (estimate) | link, game, ms; suspect if casts of moving convex shapes go wrong on 0x3C |
| be9a36ecc | hw-hosttest da73fd3c8: th-vu1rt, th-vif1, ta_dma and host_sndidle build again (tests only, read by ac11) | 0 | run by the author: all PASS |
| cd861b5de | hw-coll 8067ac816: fix of d82b245d5: broadphase shortcut not for a box left inverted (read by ac11, who found the same fix) | 0 | link, game, ms; belongs to 61e23bd78 (d82b245d5): take both out together, this one first |
| 327854b46 | hw-csdctl be2ead74e: eight controls of test_csdfast apply again (test script only, read by ac11) | 0 | run by the author, without the 0x2896A0 controls |

## If a run is red: what comes out first
Newest first inside a line; one step = all merges of the line, then build again. Halve inside the line only after it is green.

1. Hang, no boot, black screen, lost interrupts, pad dead: 9ae437023, 146ec0774, f5f5e990d.
2. Wrong or missing textures, PVR guard, "known packets differ" > 0: c0beb558e; then 7dbf1c1e7, e96745b97.
3. Geometry missing, at the wrong place or flickering (DR, EGB): 231644152, 95278c59f, 7f3e8fb86, e3e272124; then 7effdaa0d. Only skinned models or Chip: c9fa8c99d, dbecda2af. Only near the camera: 4541c5ee9.
4. Fall, contact, ray or progress wrong: hw-hot2 14f59543e, then hw-solver 9751a0714 (0x1E, 0x12).
5. HUD numbers or animation: bf5a21754. Sound: 9ae437023.
6. FAULT without a pattern: hw-hot2 14f59543e and 945449a34, then 7effdaa0d and what follows of hw-prep4, then 9751a0714, then f5f5e990d.
7. Link: `_end` over the limit or items behind the list: a new list (ad613984273316100), nothing comes out.

Lead for the Apotos hang, not proven (a246): the path search loop in 0x238880 never ends on a closed path (mode + 8 = 0) when cursor distance + range >= path length; the original has the same loop. If a hang dump shows the PC in func_00238880 or func_0067B4D0 (fmodf), look at mode, length, cursor + 0x14 and the range.
