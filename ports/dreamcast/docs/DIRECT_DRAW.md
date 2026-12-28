# Direct mesh draw: from the game's draw call to the TA strips (hw-top, 2026-12-23)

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

## Two passes: state of up to 16 meshes, then their strips (branch hw-twopass, TA lists compared, NOT MEASURED, not run in the game)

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
