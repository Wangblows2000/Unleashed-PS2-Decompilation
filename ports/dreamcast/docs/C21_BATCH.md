# hw-c21: what the batch holds, and what comes out first

## Stopped 2026-12-25 at 99 % weekly usage

- **Merged**: every row of the table below. Each native / resident file compiles for the SH-4; the batch was never linked, never run, not pushed.
- **Stick (user's request, 26195c6d6)**: compiles alone. By reading: no other native or wrap for 0x503D20; 0x871348 is in the writable ANON window. Not shown: that the link takes it, any run. Diagonal blind pads may take another path.
- **Still to merge, in this order**:
  1. hw-mesh21 da058d872 + 3401062d6, both together (merge 3401062d6): read by a666d228725675362, no objection left. READY.
  2. hw-prep4 580700ba9: FAULT (0x537E30 / 0x5371C0 drop the value's upper 32 bits). Only with the author's fix, read again.
  3. hw-skin2 / hw-skin3 (7e93278af format, c7e8feaea + 9f4468b34 light): DO NOT MERGE. FAULT on the Deck bench: 22,610 entries written where hw-c21 writes 107,573 for the same meshes; cause open, no 15 % figure. The light patch needs the format, so it stays out too. Nothing of it is in hw-c21.
  4. hw-repack df027625e + 9760f5b1b (mixed code frames): one emulator run PASS (mission 109, then 0x54; no ms, no console). Still needs a second reader (TLB / I-cache).
  5. ba1469c2e (translator): needs blocks_tr.txt from the c20 trace.
- **Left out**: 5dd6df4b1, 16f6edac8 (duplicates), 637029138 (24c75ca41 has the same), 1ddbcb102 (96e1fb9a5 instead).
- **First step on resuming**: see that runs/c20-go.txt says the chain and trace have ended, merge what is ready above, run scripts-1224/c21/cc.sh, then scripts-1224/c21/c21_go.sh (it and c21_chain.sh are only syntax-checked).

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

## If a run is red: what comes out first
Newest first; the suspect of each merge stands in its row.
