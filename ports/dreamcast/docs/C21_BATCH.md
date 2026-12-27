# hw-c21: what the batch holds, and what comes out first

## State 2026-12-27

- **c21 discs**: the first try (571b2431a, 11:16) did not link: dc_particle.c named 0xFF6E0 by its decomp name, the native defines only func_000FF6E0. Second try with the present tip, so all rows are in; "NOT in the c21 discs" in the table is out of date.
- **Second link c21b** (scripts-1224/c21/c21b_go.sh, after the c21 gates): those rows plus the late-stage fix. Still to come:
  1. Late-stage fixes: hw-late 9ad9bd00b (7eadc800f + 4835c0c5f read by a666d228725675362, 9ad9bd00b is the change asked for, unread; compiled, not run: wait for the author) and hw-coll 6d3eba51c, 73a3559bb, 970c59547 (read by a28a969d9769d3419; wait for one clean run; NOT 1ea44d565, unread; NOT e49a4800e until a28a969d9769d3419 says so), then a new cold order from late-play logs.
  2. hw-repack cb1a55756 (mixed code frames; read by a666d228725675362): goes with 1, not before.
- **State 12:40**: hw-late whole and hw-coll (with f3c46b482) are read by a666d228725675362 and a246e3b152b244188; one clean run of a disc with both is missing (asked of a28a969d9769d3419). Their one conflict: tests/mem/filedrop_host.sh, two awk lines, keep each once.
- **Model tag v14, one bake for all**: hw-mesh22 a7fd03766, 5b7d673ea, c56d9fdff (rigid format; unread by a666d228725675362, no game run) only together with hw-bake14 of a49aeb109e53dcfd1 (skin format): code and models must both be v14, never one alone.
- **Batch after c21b**: translator batch of a88c43bcc92aad9a1 (hw-solver: ba1469c2e, 09ec36513 folded in), then ad613984273316100's trace build, then blocks.txt and text order from that trace. hw-const 0a8817ac8 only after its statistics runs. hw-sphere waits for a fix.
- **Waits for the coordinator**: hw-skin4 d5dd7eb9a (skin format, needs a new model bake) and 866418d9e + the commit on top (light, both or neither). Counted on the Deck: skinned functions 14.1 % less, just under the 15 % asked; the lost entries were matrix stores GCC dropped, fixed. No game run. hw-skin2 / hw-skin3 have that fault: never merge them.
- **Later, one batch, because each rebuilds every game unit and needs a new block list**: ba1469c2e (translator; blocks_tr.txt from a trace) and hw-tail (tail calls, about -0.1 all, an estimate): 02dd3bcf5 only together with 76e1af8dd (overlay units), which nobody but its author has read.
- **Left out**: 5dd6df4b1, 16f6edac8 (duplicates), 637029138 (24c75ca41 has the same), 1ddbcb102 (96e1fb9a5 instead).
- **Stick (user's request, 26195c6d6)**: diagonal blind pads may take another path.

Base: hw-c20 2b8591240. One merge per patch: `git revert -m 1 MERGE` takes it out again (the newest merge of a branch first). ms = the authors'
estimates for an update, none measured in the game. Every merge compiles for the SH-4 and was read by a second agent unless marked.
Delete this file when the batch is through.

| merge | patch | expected ms | not tested, beyond the game |
|---|---|---|---|
| 72c444b8d | two passes: state of up to 8 plain meshes, then their strips (hw-twopass) | -0.9 to -1.1 DR / EGB | stats run must never print 'VU1-GUARD kept mesh'; run_eq says FAIL for two parser state lines, TA words equal |
| 7c3bf5c9c | coldrepack.py, coldreplay.c: tools only (hw-repack) | 0 | - |
| 9a29eccb3 | tests/ee_ref: tests only (hw-eeref) | 0 | natives does not link against hw-c20 (mopp_ray) |
| fc2b8ba01 | nc_init: 48 bytes zeroed by a loop, not memset (hw-hud21) | -0.02 EGB / TUT | - |
| c775c0b7a | skinned strips over a chunk's end copied with putn, not memcpy (hw-hud21; read by a666) | -0.06 to -0.10 DR, -0.03 to -0.05 EGB / TUT | the SH-4 loop of putn on this path |
| 21cba0444 | sweep_pad.py: a stage unit clears the last mission's entry (hw-mispad) | 0 | the pad on a disc |
| 73e587722 | displayer list walk 0xD2E10: idle stage-chip draws dropped in the walk (hw-dlist; read by ac11) | -0.15 to -0.3 all | test controls hidden chip and draw distance |
| cfb272394 | character proxy: simplex solver 0x5B1620, 0x5B0D58 native (hw-coll; read by ac11) | -0.03 to -0.06 | callers of the resulting w (stale in the original too) |
| 68edcf786 | PS2 DMAC: a chain's end on a masked channel does not wake the interrupt thread (hw-iopq 954d47654; read by a666) | -0.1 all | suspect for hangs, lost interrupts, missing pictures |
| 5bed29743 | perf line: pixel pairs sorted by colour (hw-iopq 3e79a7aa6; read by ac11) | -0.1 all, less about 0.03 for the text build | - |
| dda793103 | near batches' vertices proven inside the window by one FIPR each (hw-kern = hw-nearq; read by a03b) | -0.05 m60, up to -0.2 | game, console (near_eq complete: both roundings, with interrupts, 0 bad) |
| 598549948 | Havok box manifold 0x605750 native (hw-solver; read by a246) | -0.07 to -0.09 PTR, -0.05 to -0.07 EUC | - |
| 9886a61b9 | course models' update 0x112BF0, 0x112C90, 0x112D70, 0x115D70 native (hw-hot2; read by a246) | -0.03 to -0.05 all | - |
| fd0ff5f6c | block list 0x1159E0 native (hw-hot2; read by a246) | -0.01 all | more than 32 blocks at once |
| 64dc7eb75 | texture set 0xD9530 native (hw-hot2; read by a246, ac11) | -0.01 to -0.02 all | - |
| acffd1c6e | Havok nearest points 0x61E8A0, 0x620900, turned ray 0x59FF00 native (hw-coll; read by aee7) | -0.05 to -0.08 TUT, -0.02 to -0.03 DR | - |
| 728cc4282 | FlushCache no longer empties the operand cache (hw-iopq ea4324a35; read by a666) | -0.1 to -0.2 all | KOS's own drivers; FLYCAST CANNOT SHOW A FAULT: wrong textures, TA garbage or sound noise on the console: this one out first |
| 13aaa208e | textures of a model native 0x528A10, 0x509D80, 0x51EDE0 (hw-prep4; read by a666) | -0.1 to -0.2 all | mode 1; comes out after the fog |
| 6671e8958 | fog of a draw 0xDF3A0 native, last ramp kept (hw-prep4; read by ac11) | -0.1 to -0.15 DR | - |
| d39de3b2d | particle model packet 0xFF6E0 native (hw-oth21 ac9045075; read by ac11) | -0.03 to -0.08 EGB / TUT | - |
| f46fb1a46 | four half floats 0x399D50 native (hw-oth21 586632cec; read by ac11) | -0.1 TUT | - |
| e2486d4c8 | pose record 0x1106F0 native (hw-oth21 495abf630; read by ac11) | -0.05 EGB, -0.01 else | - |
| bc4647008 | tests/ee_ref: natives in the calls mode (hw-oth21 616f00070; tests only) | 0 | - |
| ad25dece7 | dc_vu1.c: the glue's state in three cache lines (hw-tight; read by a666) | not estimated, all | - |
| 489656d85 | perf line: no whole-box draws, one pass a row (hw-hudline2 24c75ca41; read by a666) | -0.05 to -0.1 all | one uncached VRAM read a picture in the vblank interrupt |
| 904622599 | a new texture asks the sleeping sets by one byte a slot (hw-tex2; read by a666) | part of 0.5 DR | textures wrong or VRAM faults: this and the next first |
| 9ccbaa5c4 | a texture whose stub's page is out is known by the page's snapshot number (hw-tex2; read by a666) | part of 0.45 at 0x3C | - |
| 6872a7da1 | ta_grow asks the DMA once a transfer (hw-sys3; read by a666) | -0.05 to -0.1 all | ta_pack.sh had no verdict (time limit) |
| 6ba5266ac | build_state: another material on the same target straight to the state table (hw-sys3; read by ac11) | -0.04 to -0.07 all | a fault would be a wrong or missing material |
| 01e322b0a | ta_sync tells ta_grow which transfer is over (hw-sys3; read by ac11) | with a1ea757ff | out together with a1ea757ff |
| 9cf8fd73f | blocks.txt: three lines of dc_vu1.c for its new block numbers (hw-tight2) | with 5241d6b9e -0.1 all | replaced by the chain's own list when blocklist.sh works; out together with 5241d6b9e |
| baca1902a | stick direction for the Dreamcast's round stick, 0x503D20 native (hw-stick; the user asked for it; read by ac11) | 0 | CHANGES behaviour on purpose: diagonal blind pads may take another path |
| d4a4ac1e0 | strip vertex loops, two vertices a round (hw-kern; read by a666) | -0.25 DR, -0.1 to -0.2 else | reads up to 24 bytes past a batch (4 before) (near_eq complete: both roundings, with interrupts, 0 bad) |
| 2c7b0cf04 | two passes: meshes that widen the known depth range are kept too (hw-mesh21 da058d872 + 3401062d6; read by a666) | -0.3 to -0.8 with many rigid meshes (a guess) | small pool; one orthographic mesh's depth differs; takes out alone (both commits) |
| 6ffc017cf | skin matrices 0x522E50 and register tag 0x5381A0 native (hw-prep4 580700ba9 + 74069517c; read by a666, the fix by ac11) | -0.05 to -0.1 with skinned models | the fix takes 0x537E30 / 0x5371C0 back to the translation |
| 8da96fe29 | order_offline.sh: traces of hw-c21 itself, warns when the strip path is not in the list (hw-order21; tools only) | 0 | not read by a second reader |
| fc51ab227 | stats report: two lines about the two passes (hw-mesh22; stats build only; read by ac11) | 0 | NOT in the c21 discs (chain already running): from the second link c21b on |
| b366149da | GS registers lie by context: a material's writes in two cache lines (hw-iopq 4e3692394; read by ac11) | -0.03 to -0.06 all | NOT in the c21 discs, from c21b on. Suspect if blend, texture or depth of a material is wrong, above all two-layer ones |
| c7b7cc8e6 | tests/pvr/quad_run.sh compiles again (hw-iopq 67dd68a42; tests only) | 0 | - |
| 8bd9e9a25 | body out of the broadphase 0x60CA10 + 0x60CCC0 native (hw-solver; read by a246) | -0.05 EGB | NOT in the c21 discs, from c21b on |
| 99aa10f24 | lights 0x5202F0 + reset 0x51F240 native (hw-solver; read by a246) | -0.04 DR / TUT, -0.1 EGB, -0.05 CHN | NOT in the c21 discs; differs only for a light kind over 3 |
| 3ae0e09a9 | comment: the range of light kinds (hw-solver) | 0 | - |
| 5f9d27d1b | dc_near_m: two vertices a round (hw-kern; read by a666) | -0.04 to -0.06 all | NOT in the c21 discs, from c21b on; game, console (near_eq complete 0 bad) |
| 44867fb28 | node tree of an object without motion 0x518B00, 0x5189D0, 0x518750 native (hw-prep4, with the link check 85d4dc59f; read by ac11) | -0.05 to -0.15, m60 most | NOT in the c21 discs. Link check fixed by 4e3933c33 |
| 0da8b0384 | turns 0x518650 / 0x5186D0, inverses 0x518450 / 0x518310 native (hw-prep4; read by ac11) | -0.05 all | NOT in the c21 discs. Of the VU registers only vf10 is left as the original does |
| e39af6569 | the link check for 64-bit arguments of wrapped functions walks lines now (hw-prep4; read by ac11) | 0 | NOT in the c21 discs; run on the real rows, not in a whole link: may stop the link with a list |
| 2fb404f49 | value handles 0x286430, 0x2862A0, 0x2865A0, 0x286560 native (hw-solver; read by a246) | -0.05 DR / EGB / TUT, -0.1 CHN | NOT in the c21 discs |
| a719a5393 | poses from key frames native: 0x51D590, 0x51D470, 0x518EE0, 0x517A20 / 0x517B50 / 0x517C80 (hw-prep4; read by ac11) | -0.05 to -0.1 EGB / TUT, -0.01 DR | NOT in the c21 discs. A wrong pose of a character or object: this one first |
| cc6a06848 | printf / puts from an interrupt, exception or masked thread no longer take the stdout lock (hw-irqsafe e66bee94d + ad3853fdc, both or neither; read by a28a the first, ac11 both) | 0 (hang) | NOT in the c21 discs. The first version looped at boot: no boot = this one first |
| d92a12001 | stage file streams of ONEPS2.AFS cut where their RAM pages start (hw-kos21; read by a246) | about -17 a re-read stage-file page (model), 0 without such reads | NOT in the c21 discs. The next build redoes the AFS stage; no full AFS build yet |
| fe9e28436 | three faults of the kind 'changes between look and use': dc_vmem.c, dc_disc.c, dc_dma.c (hw-twice; read by a28a) | 0 (fault) | NOT in the c21 discs. Emulator and console not run |
| 9dd1cb14e | VU1 constants the chain has already sent are left out (hw-const; read by af4b) | -0.4 all | NOT in the c21 discs. Red if a stats run prints 'VU1-GUARD constant left out' (compare with 'matrix not finite'); only NOSTATS builds really leave them out: look at those pictures. Wrong matrix, light or clip on the console: this one first |
| 45221090a | an unused 600 KiB capture buffer goes back to VRAM after 3 to 12 s, before up to 192 s (hw-tex2; read by a666) | 0 to fewer page-ins | NOT in the c21 discs |
| 293f15cf9 | state build in fewer cache lines (hw-sys3; read by a666) | at most -0.12 DR | NOT in the c21 discs. text_order.txt loses serial_ctr: take that line out of the list the c21 chain makes, too |
| bbe4490a1 | textures out of view stay in VRAM up to 64 KiB (hw-tex2; read by a666, taken by a28a's word) | stalls of 172 and 274 seen in DR | can cost one code slot; __end + 840 B |
| d54ffddc9 | native_names.py: a build stops at once when native code uses a function name the link will not define | 0 (build check) | the two Makefile lines in a real make; read by a88c43bcc92aad9a1 |
| 14dcfec96 | GS packets of one register or an equal pair as a record in their DMA tag (hw-regrec) | 0.35-0.4 (estimate) | in the game, console; TEXFLUSH + SCISSOR_1 with equal values would lose the SCISSOR_1 write (follow-up asked) |
| 9eb598500 | hot.txt: the collision tree walks 0x62F5E0, 0x630FE0 and the motion step 0x5D46C0 are resident again (they were on the last rare page, read again and again in play) | late-stage; not measured | link (_end + 13.4 KiB), game, console |
| d6639c909 | register records: TEXFLUSH paired with SCISSOR_1 of the same value keeps the SCISSOR_1 write (hw-regrec; read by ac11) | 0 (fault not seen in game data) | game, console |
| 4e71735d8 | late-stage: warm code tier keeps its slots and comes back in one sweep, page ages by game updates, mixed 4 KiB code frames, enemy overlay in the sweep (hw-late2 = hw-late + hw-coll + hw-repack; read by a666) | late-stage; not measured | game, console: no clean run yet (asked of a28a). Suspect for hangs, wrong code after a page change, slow loads |
| fe7788ee1 | list_ready: a state's header in 12 code lines, not 16 (hw-sys3; read by a666) | small, estimate | game, console |
| 2d977ee7d | late-stage, second part: a lent frame comes from the mixed frames during a disc read, overlay pages by 4 KiB parts (hw-late2; 51d058430, a02b3d253, d9cdd1619 read by a666, db2a82ffa by ac11) | late-stage; not measured | game, console. Watch 'read ahead ... not kept', l2_bad_r, 'OVL:' |
| 6934fbb62 | bounding spheres of bound models stay resident (hw-sphere ce7d67669 + 1d0021d6a + 722df48f0, all or none; read by a666) | late-stage; 3-190 ms per avoided page-in (estimate) | game, console. 'GFX: model spheres: ... different N' has to be 0; 16 KB resident |
| 608b102bc | materials VU1 already has are left out (hw-const; read by af4b) | 0.05-0.1 (estimate) | game, console. Unproven: nobody writes a material between draw and kick; red if a stats run prints 'VU1-GUARD material' or 'written to between draw and kick' |
| 112f77271 | the VU0 register vf10 is no longer kept: plain nodes of a walk go in one pass (hw-prep4 a6977357a; read by ac11) | 0.1-0.25 (estimate) | game, console. 37ccc9d12 (plane tests in assembly) is NOT in: waits for its emulator check |
| eb3007ccc | 235 KB less resident: game_funcs at the end of .cold, dc_entry_amb out, END_LIMIT 8c257000; cache purge (hw-coll ada2f5301, d19c64b0f, e9808f7ff, b35f576ca; read by a666) | late-stage: three more 64 KiB frames; not measured | link, game, console. Suspect for 'paged fault with interrupts masked' with pc in resolve_slow; the purge shows on a console only |
| 4b1d7cfe3 | wavelet block decode 0x53FA20 native, night stages only (hw-wave; read by a666) | -0.4 (n3) to -0.9 (m60), estimate; day 0 | game, console |
| 471d1298a | 104 KB less resident: constructor wrappers share bodies, static constructors in .cold; pager drops a file page with its bytes in VRAM first; END_LIMIT two frames lower (hw-coll b2fd223dc, 46a1d25ec, 7c20c7c89, 07ba27363 and a28a's 110d5df41, da0e010be; read by a666) | late-stage; not measured | NOT in c21b (from the next batch on); link, game, console. Look for 'GAME: raw PS2 address' |
| dc743b718 | new cold order: 139 functions that run every update stand on one page (hw-kos21 a2a23b56f; the list only, checked by ac11) | late-stage; page copies in a replay 7,233 -> 502 (boss 0x2E), 7,855 -> 1,703 (0x11), learned from the same runs | IN c21b, sent to the Deck before its link. Risk: a stage without a log can get up to 40 % more page copies |
| acf570ff2 | FPUDETECT=1: the symbol table is filled after dc_cold_init (hw-coll; read by ac11) | 0 (dev builds only) | a build with FPUDETECT=1 |
| 4392683a3 | crash fix: 0x615610 hands the plane to the triangle's call (TLB miss in 0x59E800; c20 and c21 have the fault, every stage) (hw-tri; read by ac11 against the original code) | 0 (crash, wrong contact normals) | IN c21b. Game, console |
| 763a3de3f | 45 small functions that run all the time are resident (hot.txt, hw-kos21; list checked by ac11) | late-stage; page copies in a replay 1,496 -> 1,269 (0x11), 877 -> 785 (0x2E) | NOT in c21b; link (5-12 KB), game, console |
| 1d7dc09b8 | parameter lookup 0x167510 / 0x167660 as natives with both walks inline (hw-param; read by a666) | 0.03-0.05 in day stages, nothing at night (estimate) | NOT in c21b; link, game, console |
| 21de40187 | skinned meshes with every vertex once, rigid meshes with one entry a mesh, depth test on the whole mesh first (hw-bake14 with hw-skin4, hw-mesh22; read by a666) | with the next row | NOT in c21b; NEEDS the sno-nm1-v14 bake; link, game (0x2E and DR against c21bs = its gate), console |
| 3bef393e3 | skinned parts: up to 304 entries a slice, second layer straight from the vertices, MOVCA.L buffers (hw-skin2; read by a666) | 5-6 in 0x2E, a few tenths elsewhere (estimate) | NOT in c21b; NEEDS v14; last two commits host-tested only; link, game, console |
| a26ee3076 | pager: a dropped page's slot rank (072c9fe85, read by a28a), a kept page hashed once with prefetch (ff99b1446, read by a666) (hw-coll) | late-stage paging, not measured | NOT in c21b; a28a's generation fix follows; host tests only; link, game, console |
| 8c056cba3 | pager: a dropped page's slot always gets its new generation and rank; l2policy_host / l2file_host repaired (hw-late2; read by a666) | with hw-coll 072c9fe85 | NOT in c21b; host tests only; link, game, console |
| d34afc60b | litpack: after the link, pool words that are read together share cache lines, near calls without a literal (hw-litpack 0ab6ba67c; read by a666; Makefile conflict: entry_amb.py stays out, ac11) | 0.2-0.35 (estimate, replay of five traces) | NOT in c21b; NEVER BOOTED: at a gate fault take its Makefile line out first (relink only); link, game, console |
| a44c0d738 | skinned parts: the other batches go out in one row; VU1 UNPACK V4-32 with MOVCA.L (hw-skin2 e92a4d177, 55016b3aa; read by a666) | not measured | NOT in c21b; NEEDS v14; host tests only; gate: also one skinned scene with many characters; link, game, console |
| 35ab98f8c | Frame Skip Auto: a single stall no longer raises the skip for seconds; N on the perf line (hw-coll; read by a666) | 0 (Off and fixed N unchanged); Auto: more pictures after stalls | NOT in c21b. CHANGES Auto on purpose: a lasting slowdown raises N 0.15-0.85 s later; extra cost in fewer than half the updates is not skipped away any more (a666's model, 30 ms drawn / 12 undrawn, +60 ms in 10 % of updates: 34.9 instead of 28.6 ms an update, 25.9 instead of 18.8 pictures/s). So slower updates with more pictures under Auto where page-ins are frequent are this change, not a regression elsewhere. Compare discs with Frame Skip Off |
| 5dfb789d5 | stats builds print the game heap's free list every 20 s (hw-late2; read by a666) | 0 (stats builds only) | NOT in c21b |
| 8c2939aa5 | tz_pass: strips of far runs and strips at depth 1 and nearer are not read any more, one bound a list (hw-sys3 d368c3189 + 139d7af6b; read by a666) | 0.05-0.1 DR for the first (estimate, raw); second not estimated | NOT in c21b; host tests only; skin loops' bound by reading only: red if a stats run prints 'PVR-GUARD far entry is none'; a fault = 2D picture parts in front of or behind the wrong thing; link, game, console |
| d7a288694 | text_order.txt: dc_vu1_ta_sopen and dc_dma_chain_serial in the cache line of gs_pvr_vu_fgen (hw-sys3; list only, read by ac11) | 0.05 raw (cache model of 24 Dec) | NOT in c21b; at the link: both must follow gs_pvr_vu_fgen directly in the map (slot @6260, 32 bytes), else take it out |
| 5180967c5 | pager: out of play the evictor makes room for the lent head slots (hw-coll; read by a28a) | late-stage / after a pause, not measured | NOT in c21b; watch: short faults after a pause (up to about 14 pages stored in idle time), 'l2 held pins' reaches 0 sooner after a play end |
| fa43f489c | view culling: plane tests of a box (0x5157C0) and a sphere (0x5160C0) in SH-4 assembly, next mesh set prefetched (hw-prep4 37ccc9d12, e9cfe63fe, fabcf0f8a; read by a666, who also compared old and new objects in an own model: 5,600 cases, 0 different) | 0.01 for the prefetch; culling not measured (instruction counts equal) | NOT in c21b; never run on an emulator: look for missing models at the picture's edge, or drawn although outside; at a fault take 37ccc9d12 out |
| 52b38d41b | TLB-miss vector: .cold pages go straight to the paged regions, no counters on NOSTATS discs (hw-coll; read by a666 and ac11) | 0.05-0.15 (estimate) | NOT in c21b; release builds return two instructions after LDTLB (nop, rte): the SH7750 manual asks for one between, Flycast cannot show a fault: a TLB crash or random wrong code on the console = take this out first. Tests that compare the counters need a build without NOSTATS |
| 7b7dcaf2a | stats line: which skinned paths ran | 0 (stats builds only) | never seen in a run |
| b62df55ce | Frame Skip: the saved setting decides, Off draws every update | 0 (Auto no longer runs under a saved Off) | run with a loaded save (goes on the c21c disc first) |
| a1cfcc153 | hw-kos22: store-queue entries only on a new destination, page-in drops the I-cache alone, short mutex_unlock | ~0.1-0.25 estimated (cache model), more with many page-ins | never linked or run; textures or sound broken on the console only: take fc6a70812 out first |
| 78c841246 | hw-kos22: memset under 64 B of whole words at the entry | 0.02-0.08 estimated | never linked or run on a disc |
| 4874c0029 | hw-sys3: CRI vblank check looks at used slots only (8dfccb334, f1d84ed36); INTC masks (f4fab0d6d) | 0.1-0.2 estimated (cache model) | never linked or run; the disc file's create 0x6B9850 in no host session |
| 657b97bb3 | hw-msgmap: message dispatch 0x10C1A0 with a memo (map, type) -> handler | ~0.08 estimated (Dragon Road) | never linked or run; hit rate in the game unknown |
| ce8e80a08 | hw-msgmap: overlay handlers named in main-program data are not kept | 0 | as f161e64d3; read by ac11, host test passes |
| 60b56de13 | hw-sys3: test_critick, one more session step and control | 0 (tests only) | - |
| d20ef75c0 | hw-skcull: skinned set cull also for render states 1, 3 and 0x10 | unknown | never linked or run; characters or their shine missing at picture edges = first suspect |
| 34e85e73f | hw-emitnew: creation of particle emitters 0x106E70 native | ~0.07 DR, ~0.11 EGB estimated | never linked or run; helpers rest on the host test; effects missing or odd = suspect |
| 2b8a2edb8 | Frame Skip: check of a release disc with a saved setting (fskip_save.sh) | 0 (test only) | - |
| 0d5c4dbec | hw-matrec + hw-inittag: material records, register tags, 0x5380D0 | 0.35-0.45 DR estimated (hw-inittag's share not in it) | never run in the game; no GS-GUARD register left out / VU1-GUARD constant or material left out in the first stats run |
| 4b8fe2eb5 | hw-kernm: VU1 kernels + strip table (hw-tabatch without 5c1479780) | see PERF_LEDGER, estimates | run_eq / near_eq of the merge still running at a03b: differs = back out this whole merge |
| c3b9eebdb | hw-quad2d: 2D quads take the short way with depth 1 | not measured | never linked or run; HUD, menus, fades wrong = suspect |
| 591006271 | hw-tex3: texture look-ups | 0.9-1.2 at 0x2E, 0.4-0.8 at 0x06 estimated | batch after c22; read by a1d68; never linked or run |
| c6fdad074 | hw-tex3: its host tests repaired | 0 | batch after c22; tests only |

## If a run is red: what comes out first
Newest first; the suspect of each merge stands in its row.
