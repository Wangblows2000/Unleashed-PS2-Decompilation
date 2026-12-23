# Direct mesh draw: from the game's draw call to the TA strips (hw-top, 2026-12-23; design, nothing built yet)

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

All: 21 / 22 / 22 / 13 -> about 9 (tutorial 6), if every mesh takes it. Realistic: -8 to -11 (tutorial -4 to -6): step 1 -3 to -4, step 2 -3 to -4, step 3 -2 to -3.

**Draw functions.** Leaves 0x52CF60, 0x523060 (rigid), 0x522F20 (skinned), 0x52CD10 (silhouette). Rigid leaves: 160 / 139 / 134 / 58 calls an update of the
169 / 149 / 143 / 67 mesh packets drawn (95 / 93 / 94 / 87 %); skinned and silhouette 9 in every scene. Vertices by leaf, and rigid with vertex colours against lit:
OPEN, from the chain dump. The extra layers 0x52F940, the point / sprite / HUD packets and the declined strips keep the packets.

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

**Memory.** Step 1: -16 KiB .bss, + ~1 KiB. Step 2: list data shrinks (six 64-byte aligned packets to one). Step 3: 32 bytes a material; count per stage OPEN. Disc: step 3 only, far under 1 MiB
at 32 bytes a material.

**Who else reads packets or VU memory:** the batch handlers and translated programs (declined strips, layers, effects), the game's VU1 memory window (dc_vu1.c), the silhouette
skip (PRMODE and tag at 504), `skin_env` (504, 505, 1012-1015), `gs_pvr_upl_run` (texture upload calls between material and mesh), `dc_meshcull.c` (skips the call, no packet).

**Risks.** An init that never runs is only correct if the next draw brings its own (every leaf above does: 0x5371F0 before the ref). Counted, not assumed: a program state asked for after its
constants were replaced prints in the report. Not bit-exact at vertex level in (c); game state is untouched (nothing here is read by the game).
