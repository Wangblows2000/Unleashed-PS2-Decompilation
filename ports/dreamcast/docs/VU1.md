# VU1 (PS2 vector unit) on SH-4

Build time: `tools/vu1_extract.py` finds MPG uploads in `orig/SLUS_218.46` -> `build/vu1/chunks.json`;
`tools/vu1c.py` translates every unique chunk to C (`build/vu1/gen/vu1_gen_NN.c` + `vu1_gen_tab.c`, files are only
rewritten when their content changes). Runtime: `src/platform/dc_vu1.c` (VU1 data memory, VIF1 UNPACK/regs/MPG/MSCAL,
XGKICK->`dc_gif_stream`, EE view of all VU memories `dc_vu_ee_ptr`, `dc_vumem.h`).

## Facts
- 254 MPG sites, 247 unique chunks (41,778 instruction pairs), 215 units (chunks of one packet at contiguous
  addresses, e.g. 256@0 + n@0x100), all in the static DMA packets at 0x6FF200-0x753F00 (`ret`-tag packets; per-material
  program table 0x76BC80-0x76C55C, 568 slots; 0x6FF200 is the empty E-stub). The VIF0 packet 0x7534E0 (VU0 microcode,
  tools/vu0_extract.py) is excluded. 213 sites have a table slot; the 41 unit heads without one are referenced by the
  table at another header offset, by code (unit 0x70271C: lui/addiu at 0x536F34), or not at all (unit 0x74FB34, see Size).
- Upload identity: key = FNV-1a over (imm addr, 32-bit words) computed in dc_vu1.c `mpg()`; translated chunk functions are
  `vu1c_<key>`. Unknown upload -> `dc_vu1_stats.mpg_unknown/last_unknown_key` (program skipped, never interpreted).
- Cross-chunk control flow: chunk function returns the next absolute pc; `dc_vu1_run` dispatches via `prog_at(pc)` (the list of loaded chunks, last one first)
  (11-bit micro PC; JR targets and TPC masked the same way, VU0 uses 9 bits). An upload overlapping a loaded chunk
  invalidates that whole chunk.
- EE view (dc_vumem.h): 0x1100C000-0x1100FFFF IS `dc_vu1.mem`, 0x11004000-0x11004FFF IS `dc_vu0_data` (one copy;
  dc_ps2hw.c resolves EE loads/stores through `dc_vu_ee_ptr`), micro memories are plain storage, the holes
  0x11001000-0x11003FFF / 0x11005000-0x11007FFF have no memory.

## Entries (MSCAL / MSCNT / JR)
- Runtime-built VIF codes: MSCAL imm 0 (func_00537EA0), MSCNT (w20 family: `0x17000000,0,0,0`), no MSCALF. Static
  packets: one post-MPG stream (unit 60e32fa9, 0x74FB34) with MSCAL. So every program entry is 0 or E-bit+2 (MSCNT
  resumes at TPC).
- `vu1c.py` derives all labels statically (`static_entries`, no entries file needed): branch targets, E+2, COND/BAL/JALR
  returns (pc+2), chunk ends that fall into the next chunk, and JR/JALR targets by VI constant propagation over the CFG;
  a target in another chunk becomes that chunk's label. Written to `gen/entries_static.txt` (3,709 labels).
- 6 JR sites have no constant target (`# ... JR at` lines): 47bc99a0@265 (vi15 = JALR/BAL link set in da6d7c81),
  68b5f971@1331/1342 and 82fefe1a@1823/1826 (vi15/vi10 restored by ILWR from the register save area at TOP+425 after a
  BAL), ae78b643@1296. All are saved link registers, so their targets are BAL/JALR return labels (present).
- `--entries FILE` (`<chunkid> <abs pc>` lines) still adds labels; a missed entry shows as `dc_vu1_stats.dispatch_miss`.

## Pipeline model
1 pair/cycle, no vf/vi interlock stalls (results visible immediately); both slots read pre-pair state (lower-first or
snapshot when a pair's lower reads what its upper writes). MAC flag (layout Z bits 0-3, S 4-7, U 8-11, O 12-15, x = high
bit of each nibble, PCSX2 VU_MAC_UPDATE): FMAC writers add/sub/mul/madd/msub/opmula/opmsub only; reader (FMAND) takes the
latest writer >=4 cycles older, resolved per reader on the CFG (delay slots, loops). Clip: immediate. Q: latency 7
(DIV/SQRT) / 13 (RSQRT), WAITQ stalls; chunks that read Q while a divide is in flight (1 chunk) use a cycle counter +
pending-Q model, others plain immediate Q. P likewise. Not modelled: stall cycles, MAC underflow bit, status flag (no
readers), R register (unused), D/T/M bits.

## Float
SH-4 runs with FPSCR RM=zero + DN (set in `dc_vu1_run` / VU0 `vu0_run`): VU truncation, overflow -> +-MAXF (IEEE RZ),
denormal results flushed. vu_div clamps to +-MAXF, ftoi saturates. The XGKICK consumer (`dc_gif_stream`, port code) runs
in the caller's FPSCR (`gif_out`). Target test: `DC_VU_SH4` (dc_vu1.h, from `__sh__`). Until 2026-12-08 the code tested
`__SH4__`, which sh-elf-gcc never defines: the SH-4 build ran VU1/VU0 programs in round-to-nearest and never emitted
FTRV (C fallback) - found by the on-target check (tests/vu1/vu1bench.c: 267 of 364 cases had wrong registers).
gcc contracts `a*b+c` into SH-4 FMAC unless `-ffp-contract=off`; the VU rounds the product, so the generated VU code is
compiled with `-ffp-contract=off` (Makefile patch build-vu1/integration.patch): bit-identical to the host-verified
translation whatever FMAC does (flycast: not fused, real SH-4: to verify).
FPU probe on flycast (vu1bench, FPSCR RZ|DN): fdiv/fsqrt/float(int)/overflow honour RZ, denormal results flush; denormal
*operands* are NOT flushed (5*2^-149 * 2^100 = 0x28200000; real SH-4 with DN=1 treats them as zero, as the host's DAZ).
Known differences (differential test, documented): inputs with exponent 255 (PS2 data never holds inf/NaN); a denormal
input passed through a multiply by 1.0 (gcc folds x*1.0 / vf0.w) stays denormal where the VU flushes it to 0.
dc_vu1_rt.h (2026-12-13): on SH-4 `vu_ftoi` (FTOI0/4/12/15) is `ftrc` + `fsts`, 5 instructions with the scale: FTRC
saturates as the VU does (>= 2^31 -> 0x7FFFFFFF; <= -2^31 and NaN -> 0x80000000), so the compare / branch clamps went
(the host keeps them: x86 cvttss gives 0x80000000 for both overflows). `vu_mac1` builds a lane's MAC bits branch-free:
S, Z and O (exponent 255) exactly as before; the translated programs read S / Z (8a6fabee: masks 0x88, 0xD0, 0x22).

### FTRV (off by default since 2026-12-08)
`vu1c.py --ftrv`: 4x4 chains `MULAx/MADDAy/MADDAz/MADDw` (w from V.w or vf0.w) -> SH-4 FTRV when ACC is dead afterwards:
595 of 1,139 chains (244 of 726 inside loops). Default is scalar: FTRV results differ from the VU's rounded mul/add (flycast:
1 ulp in 1 of 4 lanes of the probe; 120-164 of 364 bench cases end with different register bits, control flow identical
in all) and it is not faster on flycast (SH-4 benchmark below). Static chain shapes (tests/vu1/chain_scan.py): 1,144
4-term, 241 3-term xyz (3x3, FTRV would need a zero 4th column), 415 other, 0 single-lane (FIPR shape) - FIPR unused.
Options with `--ftrv` (tests/vu1/ftrv_cov.py prints the coverage and rejection reasons):
- `--acc-cfg`: per-lane ACC liveness over the chunk CFG (loops, partial MULA writes) instead of the linear scan;
- `--ftrv-ext`: also chains whose last pair's lower loads the next V/M (emitted after the FTRV: that upper still reads
  the old value) and chains holding DIV/SQRT/WAITQ (immediate-Q chunks);
- `--ftrv-cache`: keep XMTRX loaded across FTRV sites while the matrix registers are unchanged (`xmk_`, reset on any
  write to a matrix register, after XGKICK and at function entry; KOS saves both FP banks on context switch);
- with all three: 1,024 chains (625 in loops). `--no-ftrv`: scalar (the default; kept for scripts).

## Tests (tests/vu1, host; never linked into the game)
- `tools/memguard.sh 3000 make -f tests/vu1/Makefile -j2 test` (outputs in build-vu1/):
  - `vu1_rt`: dc_vu1.c unit test (UNPACK formats, CL/WL, mask/mode, MPG hash, MSCAL/MSCNT double buffer and OFFSET
    reset, 11-bit PC, XGKICK sizing, EE window: EE store -> VU program reads it, VU result -> EE reads it, holes).
  - `vu1diff`: independent reference interpreter (`vu1ref.c`: own decoder, PCSX2/manual semantics, interlocks, MAC/clip/Q/P
    latencies, branch VI delay, XGKICK snapshot) vs the translated chunks driven by the real dc_vu1.c. Every unit, every
    entry (0, chunk starts, E+2), modes R (realistic), Z (w=0), H (huge/tiny/denormal/+-0), N (inf/NaN), 3 runs per case
    (MSCNT continuation, TOP double buffer). VU data memory is materialised lazily by the reference (first read decides:
    vertex floats for LQ, small ints for ILW, GIF tags for XGKICK) and uploaded to the translation. Compared after every
    run: stop pc, vf1-31, vi1-15, ACC, Q, P, I, clip, TPC, all 16 KiB, every XGKICK packet byte for byte.
  - `vu1diff -E`: same, input words stored through the EE window (0x1100C000+, `dc_vu_ee_ptr`) and the result memory
    read back through it.
  - Reference cycle cap `-L` (default 2,000,000): random ILW data gives unmasked `0x8000|n` loop counts (~1M pairs);
    the old 400,000 cap left 5,451 of 13,620 cases uncompared. Capped cases are reported (`ref cap by mode`), never
    counted as passes.
  - Result 2026-12-08 (in-tree vu1c.py, build-vu1/test_final.txt, whole suite 77 min): vu1_rt all passed; vu1diff 13,620
    cases / 21,574 runs, **0 mismatching** (every field 0, no hazards); ref cap 4,261 runs (2,417 cases never compared at
    run 0: R 1,798, Z 922, H 946, N 595 capped runs); not counted (documented): inf/NaN-operand runs 7,458, dead ACC at
    program end 1,122, JR via entry-state VI 9; 95 dispatch misses where the reference leaves at the same pc.
    `-E`: 2,043 cases / 3,460 runs, 0 mismatching (ref cap 675 runs, 363 cases never compared at run 0).
- Trace a divergence: `make -f tests/vu1/Makefile trace ONLY=<chunk>`, `build-vu1/vu1diff_tr ... -u U -e E -x R3 -t`,
  `python3 tests/vu1/trcmp.py`.
- Variants: `make -f tests/vu1/Makefile B=build-vu1/x VU1C_FLAGS="--ftrv --acc-cfg --ftrv-ext --ftrv-cache" all`.

## SH-4 benchmark (tests/vu1/sh4.mk, flycast)
`vu1diff -D -L 40000000` records the 364 R-mode run-0 cases (registers, non-zero data words, the host translation's result
hashes, VU pairs executed); `vu1bench.c` replays them on the SH-4 build (min of 5 timed runs per case, GIF output only
hashed), checks the hashes (R regs, M memory, K GIF bytes, S control flow = stop pc + XGKICK count/sizes) and dumps the
final state of failing cases (`VUD:`); the same file built for the host (`build-vu1/host/vu1bench_host <records>`) dumps
the expected state, `tests/vu1/vud_diff.py` diffs them. `bench_report.py` -> per-chunk ns, ns/VU pair, A/B, sizes.
Conditions: flycast-headless (saturncast), RAM32 dev mode (removed 2026-12-09; 16 MiB only now), `reicast_emulate_framebuffer=enabled`, one emulator. Flycast time
is instruction-count based (4-instruction loop = 15.04 ns/iteration, ~0.75 cycle/instruction at 200 MHz; no cache, FPU
latency or stall model): "flycast ns", not hardware time. Timer floor ~2 us per call (2-pair E-stub = 2.08 us).

Totals over the 364 cases (107.7 M VU pairs executed, 2.62 M GIF vertices), VU .text = sh-elf-size of the 9 objects
(all rows compiled with the fixed `DC_VU_SH4` runtime, i.e. real FTRV where used):

| config | translation | gcc | VU .text | flycast total | on-target check |
|---|---|---|---|---|---|
| b5 (git HEAD vu1c.py) | FTRV, no static entries | -O2 | 2,523,740 | 6.878 s (15 cases abort on dispatch miss; other 349: 5.516 s vs 5.462 s now at -O2) | 205/364, 15 control-flow |
| b6 (04:37 tree) | FTRV 595, JR switch = all labels | -O2 | 2,895,636 | 12.335 s | 215/364 (FTRV rounding), control flow 364/364 |
| same, -Os | as b6 | -Os | 2,260,276 | 14.003 s (+13.5%) | as b6 |
| x | FTRV 1,024 + XMTRX cache | -O2 | 2,995,264 | 12.839 s | 174/364, control flow 364/364 |
| scalar, JR all | no FTRV | -O2 | 2,860,704 | 12.222 s | 361/364 |
| scalar, JR all | no FTRV | -O2 -ffp-contract=off | 2,902,508 | 12.458 s | 361/364 |
| **default now** | scalar, JR targeted | -O2 -ffp-contract=off | 2,620,108 | 12.317 s | 361/364 (3 = flycast denormal operands), control flow 364/364 |
| default, Makefile flags as b5 | scalar, JR targeted | -O2 | 2,573,828 | 12.077 s | 361/364 |

The 3 failing cases with exact translation: flycast keeps denormal operands under FPSCR.DN=1 (probe; real SH-4 flushes them,
as the host's DAZ): `vud_diff.py` shows MAXF/0 swaps after divisions by integer bit patterns in float lanes.
FTRV: no gain on flycast (mat_load per site; the cache variant is slower: key compare + lost scheduling) and inexact.
Cost per VU pair: 115 ns on average (VU1: 3.39 ns/pair, ~34x), 50-490 ns per chunk; per-vertex for chunks with a vertex
loop (innermost backward loop holding a 4x4 chain, `--chunks`): 0.8-5.5 us/vertex (e.g. 77d8ff03 59-pair loop 3.2 us,
a653623f 18 pairs 1.3 us, beae1fa7 13 pairs 0.8 us; PS2 VU1: 0.04-0.2 us). Chunk calls cost ~2-3 us each (copy-in/out of
the used VF registers; loops crossing chunk boundaries, e.g. bbc4a904 at 487 ns/pair). The translated VU1 path alone
cannot carry gameplay vertex rates: transform-heavy programs need a native SH-4/PVR path (see open issues).

## Mesh corpus (real game meshes, tests/vu1/mesh_corpus.py, 2026-12-08)
How the game draws Ninja (.sno, "NS" Ninja Next) models, from the files and the code:
- Meshes are PREBUILT VIF1 packets in the .sno, sent by DMA REF; nothing is built per vertex at run time. NSOB
  vertex list = {flags, qwc, packet, nmtx, mtxpal}; each mesh set {center, radius, node, mtx, mat, vtx, prim}. Batch =
  STCYCL 4/4, UNPACK V4-32 to 0x200 / 0x000 alternately (header {nvert, 0, 0, nvert*208}, GIF tag NLOOP nvert EOP PRE
  NREG 3 ST/RGBAQ/XYZF2, then 3 qw per vertex: pos+weight, normal, uv + bone refs), MSCNT. Prelit terrain: STCYCL 3/1,
  V3-32 pos +0x202, V4-8 colour +0x203, V2-32 uv +0x204. Material texture = NSTL index (material word 23 >> 16).
- Program: state D_0089C934 = 0; skinned func_00522F20 k = (flags&3)<<11 | (flags&0x70)<<1, rigid func_00523060
  k = (flags&3)<<11 | (flags&8)<<28; k -> D_0076A2B0 / D_0076AF30 -> microcode id -> func_00536110 packet (MPG to micro
  0). Library unit 11 (4 chunks) sits at micro 1024 from PX_Initialize (packet 0x702700) and serves the clipper (JALR).
- Constants before BASE 0 / OFFSET 0x200 / MSCAL 0 (the init run XGKICKs the PRMODE A+D at 0x1F8): bones 0x180+4i,
  material 0x1F0-0x1F4, guard band 0x1FA/0x1FB (SLUS 0x76BA10), MVP 0x1FC-0x1FF (VU columns), viewport 0x2DA/0x2DB,
  fog 0xDA-0xDC (func_00536BF0), light directions 0x3F8, light colours 0x3FC. Skinned/rigid/prelit programs read the same layout.

Corpus = 6 models from 4 AFS families: sonic.sno (0735 sonic_always), chse_m.sno + goalring.sno (3156), stg121_o_A09
(3307), stg033_b_S01 (3026), stg174_o_S01 (3657): 114 mesh sets, 33,197 vertices, 1,868 batches, 6 programs. Camera per
model from its bounding sphere (pitch 0.25, 2.6 r, fov 55, 640x448), identity bones (bind pose), rigid meshes placed by
their node's inverse bind matrix, one directional light. Format VMC1 (`tests/vu1/vmc.h`): per mesh the library / program /
constant / mesh VIF1 streams, chunk key, k, flags, nvert, nbatch, texture name + NSTL index, PRMODE and the word offsets of
the MVP and PRMODE in the constant stream (patch them for another camera / no texture).
```
python3 tests/vu1/mesh_corpus.py build-vu1/meshes/corpus.vmc --json build-vu1/meshes/corpus.json \
  0735_sonic_always.one/sonic_always.one.d/sonic_model.one.d/sonic_model_default.one.d/sonic.sno \
  3156_stage_model.one/enemy_stage061.one.d/archive.one.d/model.one.d/chse_m.sno \
  3156_stage_model.one/gimmick_stage061.one.d/archive.one.d/model.one.d/goalring.sno \
  3307_stage_model_02.one/stage_model_02.one.d/stg121_o_A09.sno 3026_stage_model.one/stage_model.one.d/stg033_b_S01.sno \
  3657_stage_model.one/stage_model.one.d/stg174_o_S01.sno          # paths under assets/extracted/oneps2/unpacked
```
Loader (`tests/vu1/vmc.c`, test only): `vmc_open(&v, blob, size)`; `vmc_kick(&v, i, VMC_PATH_VIF)` sends the library (once),
the program (when it changes), the constants and the mesh through `dc_vu1_vifcode`; the translated program XGKICKs to
`dc_gif_stream` (-> `dc_gs_gif_stream`). `VMC_PATH_DMA` (-DVMC_DMA) builds a REF chain for the dc_ps2hw.c D1 walker.
The GS context is the caller's: PRMODECONT 0, TEST ZTE GEQUAL, Z24, XYOFFSET 2048-320 / 2048-224; TEX0 is not in the stream.

Checks (`tools/memguard.sh 3000 make -f tests/vu1/Makefile -j2 mesh` = corpus, meshrun, poison run, PNGs; SH-4 viewer:
`make -f tests/vu1/sh4.mk meshview`, run lines in sh4.mk):
- Host `build-vu1/meshrun corpus.vmc [-g gif.bin] [-p] [-v] [-m mesh]` (reference interpreter vs translation before every MSCAL /
  MSCNT, all state + GIF): 1,982 runs, 0 mismatches, 0 dispatch misses, 0 unknown MPG, 33,197 GIF vertices = corpus.
  The programs' software pipelines read up to 3 qwords past the last vertex (LQ/LQI/ILW prefetch, 11,184 reads);
  `-p` fills them with garbage (0x7F7F03FF) and the GIF output stays byte-identical: discarded. No other uninitialised read.
- `tests/vu1/gif_raster.py` (host Z-buffered Gouraud raster of gif.bin): Sonic T-pose, chaser robot parts, goal ring
  disc, snow-stage structure (snw_* textures), terrain pieces, all recognisable (build-vu1/meshes/png).
- SH-4 `meshview_<n>.elf` (sh4.mk `meshview`; src/pvr rel + O2 VU objects + corpus): GIF FNV hash of every mesh equals the
  host translation (`tests/vu1/meshcheck.py gif.bin serial.txt`: 114/114). Flycast screenshots build-vu1/run_mesh0/last.png
  (Sonic, 18 meshes) and run_mesh3/last.png (stg121_o_A09) match the host raster.

Per model on flycast (flycast ns, RAM32, framebuffer emulation; kick = constants + mesh through VIF/VU1, GIF counted
only, min of 3; `meshcheck.py --md`; per-mesh lines in build-vu1/run_mesh0/serial.txt). VU cycles = reference interpreter
with stalls (PS2 VU1 at 294.912 MHz):

| model | meshes | vertices | batches | program | VU cyc/v | kick ms | flycast ns/v | chunk calls | dispatch miss |
|---|---|---|---|---|---|---|---|---|---|
| sonic.sno | 18 | 5,893 | 397 | 51e3322a 3c86d23c (skinned) | 82.9 | 58.9 | 9,989 | 415 | 0 |
| chse_m.sno | 24 | 1,175 | 153 | 41493c4e (skinned) | 48.6 | 13.2 | 11,200 | 177 | 0 |
| goalring.sno | 3 | 348 | 32 | 5914e443 (rigid) | 47.5 | 3.4 | 9,675 | 35 | 0 |
| stg121_o_A09.sno | 8 | 2,928 | 232 | c7a466da (rigid prelit) | 43.8 | 24.0 | 8,187 | 240 | 0 |
| stg033_b_S01.sno | 2 | 256 | 32 | d8dd38e2 (terrain) | 44.0 | 2.4 | 9,210 | 34 | 0 |
| stg174_o_S01.sno | 59 | 22,597 | 1,022 | d8dd38e2 (terrain) | 42.1 | 172.6 | 7,638 | 1,081 | 0 |
| all | 114 | 33,197 | 1,868 | 6 | 49.8 | 274.4 | 8,265 | 1,982 | 0 |

- Chunk calls = batches + 1 per mesh: every run is one chunk call (no chunk-boundary crossings, no misses).
- Full path per frame (VU1 + GS -> PVR conversion, flycast, before "Native kernels"): Sonic 5,893 v 69.8 ms (11.8 us/v), stg121 2,928 v 28.2 ms
  (9.6 us/v); flip < 0.1 ms; PVR render 6.8-9.3 ms. The VU1 translation is ~85% of it: at 10-12 us per vertex (VU1 +
  GS) a 30 fps frame (33 ms) holds ~3,000 vertices before any game logic; Sonic alone takes 2 frames.
- Hot set (`vu1_hot.py` on the meshview serial): executed 6 sections 58,028 B; loaded (+ library unit 11, 4 chunks,
  never called here: no mesh crossed the guard band) 10 sections 85,828 B of 2,617,140 B -> build-vu1/meshes/vu1_keep_loaded.txt
  (coldsplit `--keep`; the library must stay resident: the clipper runs whenever a mesh crosses the guard band). Run context:
  main thread, imask 0, no IRQ (pageable).

## Native kernels (src/platform/dc_vu1_native.c + dc_vu1_native_sh4.c, 2026-12-08)
Status: in the tree since b13 (build-vu1/vu1_native.patch). Phase 2 (build-vu1/vu1_ta.patch): constant cache, skin inside
pass 2, direct TA path ("Direct TA path" below). Phase 3 (build-vu1/vu1_clip.patch): the library path ("Library path"
below), constant-stride UNPACK. Tests build against `VU1_SRC` (default src/platform).

Why: on flycast the translated programs cost 4.5 us per corpus vertex (kick), so VU1 + GS takes 10-12 us per vertex.
That is about 3,000 vertices per 30 fps frame. The kernels cover the 6 programs the Ninja mesh draw uses.

Dispatch (dc_vu1.c):
- `dc_vu1_run` looks up the program's key once per program slot in `dc_vu1_natives[]` (weak, sorted).
- At each dispatch it calls `fn(&dc_vu1, pc)` before the translated chunk. Return values:
  - -1: the batch is done. GIF packet in VU memory, XGKICK, and VF16 / VF28 / VF29 / Q / I / VI6 / VI7 / TPC as the program leaves them.
  - 0: pc is not a batch entry (e.g. the MSCAL 0 init). The translated program runs.
  - 1: the kernel hands the batch back. The translated program (and the library clipper) runs it, and nothing it reads was changed.
    Since the library path, the stg174 scene and both corpora hand back nothing.
- `dc_vu1_stats.native` / `native_fallback` count the -1 and 1 cases.
- `-DDC_VU1_NATIVE=0` compiles the dispatch out. `dc_vu1_native_on = 0` switches it off at run time.

| key | program key k (bit 31: rigid path only; 0x20 / 0x40: skinned path only) | kind | input / batch |
|---|---|---|---|
| d8dd38e2 | 0x1000 | prelit terrain | V3-32 pos, V4-8 RGBA, V2-32 uv |
| c7a466da | 0x80001000 (rigid) | prelit, uv ITOF12 | as d8dd38e2 |
| 41493c4e | 0x800 | lit: light matrix VF5-8, colour matrix VF9-12 | V4-32 pos / normal / uv |
| 5914e443 | 0x80000800 (rigid) | lit, uv + normal ITOF12 | as 41493c4e |
| 51e3322a | 0x820 (skinned) | 2-bone skin + lit | pos+weight, normal, uv + bone refs |
| 3c86d23c | 0x860 (skinned) | 1-bone skin + lit | as 51e3322a |
| 8a6fabee | 0x10820 (skinned, render state 0x10000) | 2-bone skin, light-facing extrusion, flat colour (`sil_batch`) | as 51e3322a |
| ea11290f | 0x10860 (skinned, render state 0x10000) | 1-bone skin, extrusion, flat colour (`sil_batch`) | as 51e3322a |

Kernel = batch(), parameterised per program:
- Prechecks hand the batch back (1) when any of these holds:
  - the vertex count is outside 1-26, or the header is not `n*208`;
  - the output or clip area does not fit;
  - a guard-band limit is outside the exact direct-compare range (`gb_ok`);
  - VF0.w != 1;
  - a colour cap is >= 2^30;
  - a bone's 4 rows wrap VU memory;
  - (a vertex outside the guard band no longer hands back: the batch takes the library path, "Library path" below.)
- Constant cache (`kc`): the prechecks above that read constants (upper guard band, VF0.w, caps) and the pass-2 /
  pass-3 constant tables are built once and reused while `dc_vu1_kgen` and the kernel are unchanged. dc_vu1.c bumps
  `dc_vu1_kgen` on every translated run (all VF / VI changes outside the kernels), reset, EE access to VU1 memory, and
  any UNPACK that reaches qwords 218-219, 730-731 or 1008-1019 (1008-1011: the environment map, dc_strip.c) (upper bound of the CL / WL pattern, no division); the
  kernel bumps it when its packet reaches them. The lower guard band (VF16, or the qword at VI6 on a cont entry) is
  read and checked per batch. Corpus: 1,754 of 1,868 batches reuse the tables (one build per mesh).
- Pass 1 (skinned only, C): the bone row pointers per vertex (wrap check), and the skin of the last vertex for the
  registers below. The skin of every vertex (blend the bones as in the program, P = M (pos, 1), N = M3x3 n) runs inside
  pass 2 in the XF bank, so a guard-band hand-back stops before the remaining vertices' skin; pass 3 normalises N with
  SQRT and DIV as the program's skin pass. Results go to locals (`rec`), not back into the batch. The last vertex
  leaves the program's garbage VF28 / VF29 (2-bone: l2 / N1^2 / N2^2 and the normalised N; 1-bone: raw N), and the
  first two cull tests of the next phase read them.
- Pass 2 (SH-4 asm `vu1n_p2_<v>`) computes, per vertex:
  - clip = ((M0x + M1y) + M2z) + M3;
  - Q = 1/w, or +-MAX for |w| < FMIN;
  - ST, the screen position, the guard band, fog, the strip cull (ADC);
  - FTOI4 XYZF2, and the prelit RGBA copy.
- Pass 3 (SH-4 asm `vu1n_p3_*`, lit only): clamp(C * max(L * (n, 1), 0)), the cap, then FTOI0. `vu1n_p3k_*` when the
  constants prove lane 3 (kc_build `kc.k3`; every lit batch of the game): L lane 3 = (+-0, +-0, +-0, 1) gives l3 = 1
  for any finite normal, so C3 * l3 = C3 (C3 normal or zero), and C lane 3 = (+-0, +-0, +-0, c) makes alpha the
  per-batch constant FTOI0(clamp(c)) (`kc.a3`). Same values, ~37 fewer instructions per vertex ("Per-vertex cost").
  The k3 forms keep C and L lane 2 in the XF bank and L3 in fr8 / fr11 for the whole call, so the loop head is the
  only block that loads ("Flycast block layout" below).
- With the direct TA path (DC_VU1_TA), the SH-4 asm passes 2 / 3 write compact records (`ta_ivb`, 8 words per vertex),
  not the GIF packet ("batch_k records" below).
- Then XGKICK of the packet, or pass 4 (compact records, SH-4 asm `vu1n_ta_iv_s` / `vu1n_ta_iv_z`): the packet straight
  into the TA pool
  ("Direct TA path" below).
- Exactness:
  - Every float operation is the program's, in its order, under the VU1 FPSCR (RZ + DN set by dc_vu1_run).
  - There is no FMAC in passes 1-3: the file has `#pragma GCC optimize("fp-contract=off")` and passes 2 / 3 have no
    fmac. Pass 4 (direct TA) is GS -> PVR conversion, not VU arithmetic: it uses fmac exactly where gs_pvr.c's compiled
    conversion does (`__builtin_fmaf` / asm fmac), in the caller's FPSCR.
  - `fsqrt` is inline, because sqrtf would be a libm call.
  - Products by VF0.w = 1 are dropped, which is exact.
- Not written: the skinned programs' in-place vertex rewrite and the clip array at TOP+192. Only the program and its
  clipper read them; a handed-back batch reruns the program from the untouched input. SH-4 records path: the GIF
  packet's vertex qwords except the last vertex when the TA takes the packet, all of them for a dropped batch (as
  dc_sd.c's compact batches).
- Asm source: `tests/vu1/native_sh4.s`. `python3 tests/vu1/gen_native_sh4.py [VU1_SRC]` writes `dc_vu1_native_sh4.c`
  (a top-level `__asm__`, so no Makefile rule). Host builds use the C passes, with the same operations.
- `-DDC_VU1N_ASM=0`: C passes on SH-4 too.
- `-DDC_VU1N_FTRV=1` (not the default): the pass-2 clip transform uses FTRV, with XMTRX loaded once per batch. This is
  not exact; see the tolerances below and "FTRV bound" (why it stays off).

Exactness evidence:
- Host `make -f tests/vu1/Makefile mesh` (meshrun -N): native vs reference interpreter on every batch. 1,868 native runs,
  0 mismatches, and GIF bit-identical to the translation.
- Host `mesh_close`: corpus_close.vmc, camera at 0.8 radii, yaw 0.6.
  - 1,868 native, 518 of them on the library path (313 clipped triangles), 0 handed back; 27,630 GIF vertices,
    bit-identical (before the library path: 1,350 native and 518 handed back).
  - Also identical with all VU memory poisoned (-P). The clipper's 1,536 "uninit" reads are 384 whole-qword LQs
    (micro 1040-1613): 366 of the clip-array entry one past the last vertex (TOP+192+n) and 18 of TOP+436. They are
    prefetches whose values are discarded.
- Host `mesh_scene` (vstress scene, 375,040 runs): 0 mismatching runs; its "meshes failing 2384" counts meshes with
  uninitialised reads, all of the same two kinds (73,716 lane reads = 15,166 clip-array entry n + 3,263 TOP+436
  qwords, library LQs only; every failing mesh is terrain d8dd38e2 with bad / cap / field differences 0). Under -P
  the scene's GIF (252 MB) is byte-identical: a known prefetch stand-in, not a defect.
- SH-4 flycast `meshview_<n>` measures every mesh both ways from the same VU1 state:
  - 33,197 vertices, 0 differing GIF words; meshcheck 114/114 hashes equal to the host.
  - Close variant `c`: 0 differing words over 27,630 vertices, 0 handed back (518 library-path batches); kick
    7,277 ns/v translated vs 2,662 native (x2.7; with hand-backs before the library path: 5,724 native).
    Log build-vu1/clip/run_mv0c2.
  - last.png native vs translated render (`t` variant): 0 differing pixels for Sonic and stg174 (untextured Gouraud + Z).
- `tests/vu1/unpack_eq.c`: 200,000 random STCYCL / STMOD / STMASK / ROW / COL / BASE / OFFSET / UNPACK commands
  (VU0 + VU1). VU memory after every command is identical to HEAD's dc_vu1.c.
- FTRV tolerance (`f` variant, whole corpus, against the exact kernels):
  - structure, ADC, RGBA and fog: 0 differences;
  - XY: 9 vertices differ, max 1/16 px;
  - Z: 1,592 differ, max 2 (GS Z units);
  - ST: 3,174 differ, max relative 2.9e-7;
  - renders: 0 differing pixels.
  - This is a hardware-transform rounding difference, documented in COMPATIBILITY.md.

### Silhouette programs (8a6fabee, ea11290f skinned; 755c86fc, 4b85353b rigid): never run (hw-sil2)
The extruded volumes of the game's stencil shadow pass (keys 0x10xxx, loaded only by the pass's material callback 0x508DC0). The pass is not
built any more (docs/PVR.md, Character shadows), so the native kernels of 2026-12-13 (`sil_batch`) and hw-sil's packet skip (`nm_sil`) are gone
(-10.6 KB of code); the translated programs stay in the tables. `mesh_corpus.py --state 0x10000` still makes a corpus of them.

### Whole-batch cull, back-face census and VIF run loop (2026-12-14, i12 / i12b; cull: game path only)
With the direct TA path on and the program's clipping on (`rx_on`), a family batch (`batch_k`) that would draw nothing
and change nothing is dropped. `gs_pvr_vu_window` gives the area the PVR draws (its pixel clip from XYOFFSET,
pw / sx by ph / sy since i13, was the pow2 buffer tw x th; 2 px margin, XYZF2 / 16 units) and the depth fit's Q extremes, only when the state is clean with the
tag's PRIM, on-target and the target's scene already open (a packet's first draw would open the scene: capture, clear,
clear-only detection), so the query changes nothing. A dropped packet must also leave the depth fit (zc, `vu_zmerge`)
alone: every Q > 0 strictly inside the extremes.
- (i12b) where each test sees exact values, at no per-batch cost for kept batches. `batch_out` is gone: it was a C
  transform before pass 2 with widened bounds, and with the per-batch window query it cost more than it saved
  (vstress terrain +2.5 ms/f). All-behind batches go to `lib_behind` again (pass 2's exit at vertex 0). The window is
  cached (`wc`). A batch is pre-selected against the cached copy and dropped only after a fresh query agrees: same state,
  target, open scene and depth fit. An unknown window is asked again after 16 batches.
- after pass 2 (no library exit: every vertex in front, inside the guard band; exact packet values): every XYZF2 X or Y
  beyond the same edge (`xy_out`; skinned batches too) or every triangle ADC (`all_adc`: the program's own backface test
  marked them all), with every Q inside the fit (`q_in`): no pass 3, no packet. Not when the packet overlaps a cached
  constant qword (pass 3 would write it).
- the library's relaxed packet (every w inside, x / y beyond the guard band; `lib_drop`): `xy_out` + `q_in`. It is not
  sent; the registers are as when the TA takes it.
- the library proper (`lib_emit`, a vertex behind the near plane; relaxed, so the clipper cuts only w): front vertices
  are tested as pass 2 wrote them. The near-plane vertices it adds are `clip_lerp * (1 / VF16.w) + VF27` (`c_near_isect`,
  `near_fast`), lerps of two vertices' clip values, so every vertex's `clip * (1 / VF16.w) + VF27` must be beyond the
  same edge by more than the lerp's rounding (2^-20 x the largest magnitude; `lib_out`). Front Q values must lie inside
  the fit, and the near-plane Q (1 / VF16.w) must not exceed its maximum (`lib_qin`). The batch is not dropped when the
  piece buffers / save areas (TOP+224..495) hold a cached constant. A dropped batch leaves what the triangle loop leaves
  without its pieces: TOP+110.z of the last triangle with a vertex behind, CLIP from the last two vertices' flags, the
  closing empty packet (PRIM write) when that triangle is the last one, and the loop's register tail (VF13-15, VF18.w,
  VF19, VF20-22, VF28-30 from the packet). Q and I stay as `near_fast` leaves them: pass 2's Q, I = 255.
Exit registers are those of the path the batch would have taken. The GS vertex registers keep the previous packet's
values. "VU1:" line: `cull` (direct or relaxed packet beyond an edge), `libcull` (library batches), `bf` (all-ADC
batches, their triangles), and `TA tris` / `adc`: the triangles of the packets reaching the TA path and how many the
program marked ADC. `VU1BF:` gives the same per program (key adc/tris; 0 adc = drawn double-sided).
vstress (Deck, 1.25 MiB TA pool so phases 0-2 / 5 / 6 have no mid-frame flush): PNGs equal to i10b in those phases;
frame time terrain 31.0 -> 26.4 ms, 1x 112.4 -> 108.7, 4x 469.9 -> 456.9 (i12: 33.5 / 117.0 / 491.7). Phases 3 / 4
(2x / 4x) still flush, at points that move when packets are dropped.
Program entries (`n_<key>`) test the entry pc before `batch` builds its frame: runs at other pcs return at once.
MSCAL 0 (i13, plan #12): `init_k` runs the six batch programs' init chunk natively. There are three variants: prelit
c7a466da / d8dd38e2, lit 41493c4e / 5914e443, and skinned 51e3322a / 3c86d23c. Each loads VF1-4, VF16-18 and
VF24-27 (the lit and skinned variants also VF5-12, with the light colours times VF16 / VF17 as loaded from 496 / 497),
sets VI1 / VI3-9, writes 221.x, kicks the PRIM packet at 504 and sets TPC to the batch entry. It bumps `dc_vu1_kgen` as
a translated run does. Host meshrun -N with every register compared on those runs: c0 / c0c 114 init runs each, 0
mismatching.
The PVR's own culling stays off: ADC is the program's per-triangle decision (cullsign VF16.z, 0 = both faces) and the
TA path already leaves ADC triangles out.
Scene corpus (host, window 640 x 448 at 2048): of 2,585,680 unskinned vertices 375,810 are in all-behind batches and up
to 655,204 in batches beyond one edge. Host meshrun (TA off) unchanged.
`dc_vu1_vif1_run` takes NOP, STCYCL and the mesh entry's UNPACKs (`unpack_fast`, shared with `vif_unpack`) in its own
loop with the counters summed locally, every other code through `vif1_one` (the previous per-code body): g67 DR spent
9.1 ms per frame in this function, ~60 % of it per-code overhead (~10,700 codes per frame: NOP x2.3, STCYCL x2, UNPACK
x4 per batch). Exact: tests/vu1/vif1run_eq.c (77,581 lines equal), unpack_eq.c (200,000 lines equal to b73).

### Packets between the meshes, and an init with the same inputs (hw-walk 2026-12-23; exact)
- `dma_chain1` gives a tag's data to `dc_vu1_packet` first: a packet that is one constant block (STCYCL 4/4 and an UNPACK V4-32 to an absolute address),
  BASE / OFFSET / MSCAL 0 or STMASK is done whole. A ref tag whose second code is the UNPACK of its data goes to `dc_vu1_tag_unpack`. Everything else
  goes to `dc_vu1_vif1_run` as before. A whole A+D packet is written at the head of `dc_gs_gif_stream`, before the GIF parser's frame is built.
- `put_const` changes `dc_vu1_kgen` only when a value changed (218-221, 730-731, 1008-1023: since hw-lit the environment map at 1008-1011 counts, an init no longer renews what `dc_strip.c` keeps of it). MSCAL 0 with the inputs of the last init (496-499, 506-511, 220.x; `dc_vu1n_init_same`)
  keeps the generation, and with it what the kernels and strips derived from the constants. VF16-18 and VF24-27 are loaded every time.
- Uploads and inits (hw-top 2026-12-23, step 1a / 1b of docs/DIRECT_DRAW.md). An upload packet inside the game's image is known by its address (`dc_vu1_prog`): its words
  are hashed once, later neither they nor its header are read (program data of the image is never written; stats builds hash every time and print "program words changed",
  must stay 0). The loaded chunks are a list of at most 32 (`pm`), an upload takes out whole every chunk it touches. The 16 KiB word cache and the 2048-entry map are gone.
- Programs in two parts (over 256 instructions: the skinned ones with a second layer or an environment map) are known by address as well (hw-prog2 2026-12-27). Before, their
  packet went code by code, and as the second part's words begin 2056 bytes behind the first's, both had the same place among the 64 of `pk`: each upload hashed both (c21b, m60:
  11.2 hashes of 303 words an update, 0.27 ms, and 0.1 ms for the codes; 0 on stages without such meshes). An entry point that ends at once (`E` in the first pair, no operation:
  the init of 132 programs, these among them) returns before the registers are read (`tools/vu1c.py`). note_eq.c takes both kinds of packets.
- MSCAL 0 of a program the strips draw is noted (`note_init`): TOP, ITOP, TPC, mem[221] and the PRMODE write are done, the registers are not. PRMODE unchanged leaves an open
  strip batch open. The strips take their constants from VU memory (`rows`, `lights`); a batch handler, a translated program or an EE read of VU memory first runs the init
  (`note_run`). A constant changed since the last init sets `dc_vu1_cnew`: the strips decline, and the
  init, when its registers are asked for then, runs on the old values (`nu`: `put_const` keeps what it overwrites, 32 quadwords, more: the init runs first; every other
  writer runs it first). So a program drawn on without a new init has what the PS2 had. tests/vu1/note_eq.sh (host): registers, memory, VIF1 state, PRMODE and batches equal
  to an init run at once, also with constants changed in between and inits that are not noted; `rows` / `lights` equal to the registers' values; the chunk list equal to a
  2048-entry map; 16 broken copies, each caught. No program reads a register that a noted init sets before its own init or batch has set it: 184 upload packets of one part and 30 of
  more, the clip library in its place, two batches each on random data, 1,212 pairs of runs. 15 of them differ only in the clip library's copy of VF9-12 (it saves VF9-31 in VU memory and puts
  them back; the programs concerned, c7a466da, 7e8fb950, 1d0e7495, never load VF9-12). Not shown: 66 pairs whose run loops on the random data, among them all of 8925e514. That one and
  82ccca44 (its neighbour in the image; same layout, some runs end) are in none of 184 kept logs, nor in the all-stage sweep of 2026-12-23 (17 programs used).
  221, which the init writes, counts as a constant: a late init does not overwrite a newer one.
- The environment map's programs with near clip (61ab6261 / 7b747471, hw-zam 2026-12-24) are init kind 4: the lit init (kind 1) with the fog in VF28 / VF29.  Before, the kernel was asked,
  rebuilt its constants and declined, the translated init ran (2,250 instructions, 12-18 times an update) and the mesh went through `nm_rest`.  VF28 / VF29 are loaded when the init is
  noted: other programs read them from before their init.  note_eq.c `init_eq`: every native init equal to the translated one from random registers (4,400 cases).
- tests/dma/walk_eq.c (13 corpora, material packets sent again same and changed): GIF hash, registers, VU memory equal to the old path.

### VIF1 packet path and VU1 dispatch (2026-12-14, i19, after i12; all exact)
g75 DR (b75, PROF windows 10-11, 161 frames at 117.5 ms): VIF1 interpreter + VU1 dispatch 22.9 ms/f (dc_vu1_vif1_run
14.0 with its UNPACK copies, dc_vu1_run 2.2, vif_stream 1.7, the chain walker in dc_hw_w32 1.5, vif_cyc 0.7, mpg 0.6,
start_program 0.4), for ~2,200 VIF1 DMA packets, ~1,100-2,800 VU1 runs and ~5,000 UNPACKs per frame.
- dc_ps2hw.c `vif1_packet`: a VIF1 DMA packet (and a TTE tag's two codes) goes straight to dc_vu1_vif1_run when nothing
  is pending (no DIRECT data owed, no split payload, VU1 set up); vif_stream takes over only at the code the run stops
  at (DIRECT*, split payload, unhandled), with `ran` set so it does not call the run again on it. dma_data is inlined
  into the walker. Before: dma_data -> vif_stream -> dc_vu1_vif1_run per packet.
- dc_vu1_vif1_run: MSCAL / MSCALF / MSCNT start the program in the loop (start_program inlined; was vif1_one ->
  vif_cmd -> start_program per batch, counted the same); STCYCL calls vif_cyc only when CL or WL change (vif_cyc is a
  function of CL, WL and MODE).
- dc_vu1_run: the native kernel by one cached pointer per program (`nat_fn`; was index, weak-symbol test and table
  entry per run); ctx_check compares the run's context id with the previous run's and scans only on a change (was a
  thd_get_current call and a scan of up to 8 ids per run; the same VU1CTX lines).
- dc_vu1_report calls dc_vu1n_bf_report through a weak reference: dc_vu1.c links alone again (vif1run_eq, unpack_eq).
UNPACK copies, left as they are: the hot formats are at or near the SH-4 minimum already (V4-32 `qcopy` 5.5
instructions per qword, V3-32 FMOV.D pairs, V2-16 9 per element, V4-8 13; gcc emits no post-increment loads, an
assembly V4-8 loop would save 2 of 13). Store queues bypass the operand cache, and the kernels read the unpacked qwords
right after (and a dirty cached line of VU memory would later overwrite the SQ data); MOVCA.L changes nothing in
flycast (no cache model), a real-hardware-only line-fill saving.
Tests (host): tests/vu1/vif1run_eq.c mode 2 (the packet entry: modes 0 / 1 / 2 of old and new identical, 77,581
lines); unpack_eq 200,000 lines identical; meshrun -N identical (GIF 1,642,848 B); tests/vu1/vif1run_mesh.c (new: the
corpus through vmc_kick with the natives, per code and through dc_vu1_vif1_run, old and new: identical GIF / VU1
memory / counters per mesh, 2 rounds); uploads: now tests/vu1/note_eq.c. Mutants caught: STCYCL test without WL, MSCNT not counted (vif1run_eq); MSCNT from the
immediate instead of TPC (vif1run_mesh: 114 meshes x 2 rounds, 3,964 VU1 runs, 3,736 native, GIF 203,374 qw).

### Stream-direct batches (2026-12-14, SD; src/platform/dc_sd.h, dc_sd.c, dc_sd_sh4.c)
Prelit mesh batches (c7a466da, d8dd38e2) skip the UNPACK copies and dc_vu1_run: the kernel reads the DMA packet.
- dc_vu1.c `dc_vu1_vif1_run`, at a STCYCL 4/4 whose TPC program has a `dc_sd_progs` handler (`sd_fn[s]`, looked up once
  per program): `sd_try` matches the whole batch inside the packet: STCYCL 4/4, V4-32 n 2 -> TOPS (header, tag),
  STCYCL 3/1, V3-32 n -> TOPS+2, V4-8 n -> +3, V2-16 / V2-32 n -> +4, NOP*, MSCNT (STMOD 0; masked forms only with
  MASK 0; no wrap; nothing in the constant qwords the kernels cache; not the program's first run).  The handler runs
  in the VU FPSCR with `in_run` set (dc_vu1_caller_fp works).  Taken: TOP / ITOP latched, DBF flipped, CL / WL 3 / 1
  (vif_cyc on a change), counters as the per-code path (vifcnt STCYCL 2, UNPACK 4, NOPs, MSCNT; payload bytes; stats
  unpack 4, mscal, runs, native).  Declined (handler 0, nothing changed): the codes run one by one as before.
  SH-4: the P / L match is `dc_sd_match_p` (sd_sh4.s; C reference `sd_match_c`, sdview SDCHK compares them per batch):
  branch-free, every check ORed into one flag, loads past a short packet redirected to p, one branch at the end
  (NOPs before the MSCNT: a loop off that path); sd_try's bookkeeping with few branches and no ctx_check (an SD handler
  runs no translated program).  Flycast cost model: a block per branch, its first 3 memory ops 5 cycles each with
  the MMU on (2 without), so a C matcher with a branch per check and spilled registers was 16 ms per frame of
  self time in DR (b132 PROF, ~4 us per batch).  sdview runs with the MMU on (as the game).  The same discipline in
  the kernels (i10): SD_NC with its constants (255, FMIN) in registers and its loads ahead of the Q guard, the rare
  MAXF Q a forward branch; SD_P2's ADC select branch-free (FCMP / MOVT mask) with FMIN preloaded; sd_prelit's w pass
  two vertices per iteration without a branch, its entry checks ORed; sd_gather one loop per format (the format
  tests out of the loop).  sdview vs b142 (local flycast, MMU on): DR 3900 -> 3842 ns/v, DR TA 4874 -> 4740,
  corpus_nc TA 3175 -> 3075, corpus_em 3474 -> 3406; asm == C, sd-off 0 mismatches.  i11: dc_vu1_native2.c's lit
  loops (em_batch 61ab6261 / 7b747471, nc_batch db955cfa / fa46111f) without a branch per vertex: vmax0 / rcp as
  FCMP-mask selects of the bits (vmax0b, rcpb), the colour FTOI0 clamps on the truncated values (ftoi0c: FTRC is
  monotonic; the r < cap select keeps NaN's), fog FTOI4 as FTRC(x * 16) clamped to 0 .. 4080 (ftoi4f), ADC FCMP/GT |
  FCMP/EQ (fge), em's w test ORed and handed back after the loop (only the packet area written), nk.k3 a constant
  per copy of the loop: em loop 21 blocks / ~510 flycast cycles per vertex -> 2 blocks / ~346 (cost-model replay of
  the compiled code; sdview: ~146 cycles less per em vertex).  sdview vs b142: corpus_em 3482 -> 3345 ns/v (em
  ~9% of its vertices), corpus_nc 2761 -> 2662, DR TA 4874 -> 4751, corpus_nc TA 3190 -> 3058; SDVIEW output hash
  (GIF, registers, VU memory, TA) equal to b142's on all five; host sdtest / sdtest_ta, also on a close-camera
  em corpus (404 batches handed back on w) and new == b142 natives there.  i12: SD_P2's fog clamp moved up to the Q
  guard (K37 / K38 / 255 loaded with the clip loads, the clamped fog in fr3): the clamp blocks without memory ops, one
  memory-paying block less per vertex (cost-model replay 150 -> 139 cycles); sd_prelit's entry with fewer branches
  (gb_ok as (x == x) & !(x > c), gcc branching on <=; the pc / shape checks one branch; VF16's source a select; kgen
  via kc_hit; the c7a466da / d8dd38e2 wrappers one format branch).  sdview DR 3863 -> 3778 ns/v, output hash and
  asm == C unchanged; host sdtest / sdtest_ta / ta_iv_eq pass.  i13 (6acba9e3 / c515657b per batch): sd_nc's checks
  and nc_batch's entry / size checks one branch each, the V4-32 header copy unrolled, the compact-packet conditions
  ORed before the TA query, kc_hit bitwise (kgen added, no branch), the end Q via rcpb, sd_nc's iv counters without a
  branch (dc_vu1n_sd_nc 76 -> 52 conditional branches).  sdview vs b150: corpus_nc 2659 -> 2619 ns/v, TA 3061 ->
  3036; output hashes (corpus_nc, its TA run, DR) unchanged; host sdtest / sdtest_ta / ta_iv_eq pass.
- dc_sd.c handler = batch_k for prelit programs, the same decisions: where batch_k first asks the off-target query
  (`dc_vu1n_sd_guess` bit 0: its off_guess), the same query after the constant checks (`dc_vu1n_sd_off`: fan_close,
  gs_pvr_vu_off); consumed: VF16 (cull sign flipped n times), I, VI6 / VI7, TPC as batch_k leaves them, nothing
  written; in library mode (2: lib_guess, TOP <= 528) lib_path's direct
  exit for every w inside (float guard-band sum n * 208: the packet as is, no drop; else lib_drop or the TA; else
  declined), the guesses updated after every SD batch by `dc_vu1n_sd_done`; entry pc 24 / 96, n 1-26, header n * 208, TOP <=
  806, guard-band constants gb_ok, VF0.w = 1 (else declined: the kernel hands those back); w of every vertex first
  (one outside (VF16.w, VF17.w): the near-plane path below with the direct TA path on, else declined before anything
  is written: the kernel's library path runs; every vertex behind with lib_behind's margin, rx_on, n >= 3, TOP <= 528,
  NLOOP n: `sd_behind`, lib_path's exit before the triangle loop -- tag qword NLOOP 0 at TOP+112 XGKICKed, VF16 /
  VF24-27 / I / VI6-8 / TPC as it sets them, lib_guess set; the packet area past the tag dead); the pass
  (pass2_c's operations in its order; SH-4: sd_sh4.s `dc_sd_p2_PI` / `dc_sd_p2_P`, the VU1N_P2 body with stream loads:
  pos 12 B, uv V2-16 signed 4 B (ITOF12) or V2-32 8 B, RGBA 4 bytes zero-extended; ST lane 3 = 0 as the V2 UNPACK
  writes) into the GIF packet at TOP+112; direct TA path on: batch_k's post-pass drop itself (`dc_vu1n_sd_drop`:
  `post_drop`, the shared window cache), relaxed packets to the TA; x / y beyond the guard band and not taken: declined (library);
  then `dc_vu1n_kick` and the registers batch_k leaves (VF16, VF28 / VF29, Q, I, VI6 506, VI7 TOP, TPC 96).
- Near plane (`sd_near`, rx_on; n >= 3, TOP <= 528, a vertex with w >= VF16.w, tag NLOOP = n): the relaxed library's
  output (lib_path -> lib_emit -> near_fast) as ONE strip packet from a local buffer (`dc_vu1n_ta_packet`, joins the
  open strip batch): per strip triangle in order, runs of all-front triangles = pieces (the program's vertices, first
  two marked ADC = a strip restart), all-behind dropped, the rest clipped at w = VF16.w with near_fast's arithmetic,
  window-plane reject and winding cull; each fan triangle (v0, v[j-1], v[j]), v[j] not ADC, as a 3-vertex piece
  (lib_emit's whole-batch drop first: `dc_vu1n_sd_libcull` = `lib_cull`, then nothing is sent).  The
  TA entries equal the library's (ta_fan writes fan triangles as 3-entry strips; a piece's EOL comes from the next ADC
  restart instead of a packet end); not sent: the library's empty XGKICK (draws nothing).  TOP+110, the tag word and
  the registers as lib_path / lib_emit leave them (VF13-15, 18.w, 19-22, 24-30, clip flags, VI6-8, TPC); the piece
  buffers TOP+224..495 are not written.  Declined with nothing sent: a polygon vertex |Q| >= 2^60 (lib_clip), the TA
  refusing the packet.
- Shape S (skinned 51e3322a / 3c86d23c; plan #9 folded in): STCYCL 4/4, NOP*, V4-32 2 + 3n -> TOPS, NOP*, MSCNT,
  payload 16-byte aligned, header n = (num - 2) / 3: TOPS / ITOP latched first (restored when declined) and
  `dc_vu1n_sd_skin` runs batch_k on the VIF source in place (batch_k / lib_path take the input pointer; NULL = TOP).
  Taken: CL / WL 4 / 4, vifcnt STCYCL 1, UNPACK 1, stats unpack 1.  Exact: the kernel's own path, only the copy skipped.
- Shape L (lit 41493c4e / 5914e443): shape P with the third UNPACK V3-32 / V3-16 normals -> TOPS+3; the three streams
  gathered as unpack_fast writes them (V3 lane 3 = 0; 16-bit fields sign- / zero-extended; V2 lanes 2 / 3 = 0) into a
  local input buffer, `dc_vu1n_sd_lit` runs batch_k from it (the VIF codes, the VU-memory UNPACKs and dc_vu1_run
  skipped).  Counters as P.
- dc_vu1_native2.c programs (no-clip 6acba9e3 / c515657b shape P, db955cfa / fa46111f shape L; environment-mapped
  61ab6261 / 7b747471 shape L; c515657b = 6acba9e3 with V2-32 uv, 7b747471 = 61ab6261 with V3-32 normals, the same
  kernels without the ITOF12: meshrun -N with dc_vu1_native2.o on corpus_nc / corpus_em 0 mismatching runs; SH-4,
  6acba9e3 / c515657b in the game's formats (V4-8 USN, V2-16 signed / V2-32, header n = UNPACK count): sd_sh4.s
  `dc_sd_nc_PI` / `dc_sd_nc_P` run nc_batch's loop on the VIF streams and write the input to VU memory in the same
  pass, `dc_vu1n_sd_nc`; sdview corpus_nc checks it against the C path): their kernels' register tails read VU memory past the batch, so SD writes the input there as unpack_fast would
  and calls the kernel directly (the VIF codes one by one, the UNPACK dispatch and dc_vu1_run skipped); their
  hand-back limits (n <= 35 / 26, packet below 1024) are checked first.  Host corpora: `corpus_nc.vmc` /
  `corpus_em.vmc` (mesh_corpus.py --state 0x2000 / 0x10), `corpus_turn.vmc` (--dist 1.2 --turn 2.0: most batches
  behind the camera, the rest near-plane); rules in tests/vu1/sd.mk.
- Compact packet (dc_vu1.h "Compact packet"; the direct TA path on, prelit P batches every w inside and not in library
  mode, no-clip 6acba9e3 / c515657b; USN colour, a strip tag with NLOOP n >= 3, no cached constant under the packet):
  the pass writes 8 words per vertex (T Q S Z X Y RGBA F, the TA conversion's FMOV.D pairs; sd_sh4.s `*v` variants)
  instead of the 12-word GIF packet; batch_k's post-pass drop and `dc_vu1n_ta_iv` (ta_run's scan, begin / next,
  `dc_vu1n_ta_conv`, end on it) take it with the tag at TOP+112 and only the last vertex's GIF words at
  TOP+113+3(n-1) (gs_pvr's GS registers: off-target answer, end, the strip batch's kept vertex; the tails' VF16).  The
  TA refusing it: the GIF packet is written from it (dc_vu1_iv_gif) and the batch goes on as after a refused attempt.
  Counter `VU1SD: compact packets`.
- Not written: VU memory [TOP, TOP+2+3n) (the batch input; read by nothing after the program); compact batches taken
  or dropped: [TOP+113, TOP+110+3n) (their packet; sdcmp masks it).
- Counters: `VU1SD:` lines (dc_vu1_report): matched, taken (vertices, culled, near-plane batches and their clipped
  triangles, all-behind batches and their vertices, off-target batches), declined entry / shape / const / near / xy;
  skinned, lit and no-clip / env taken (vertices), declined.
- Tests: `tools/memguard.sh 3000 make -f tests/vu1/sd.mk -j2 sdtest` (host; tests/vu1/sdcmp.c): corpus, corpus_close,
  dr / dr_close (Dragon Road stg041 chips: 285 meshes, 7,783 c7a466da batches, 5.5 vertices per batch) through
  dc_vu1_vif1_run without and with dc_sd.o: GIF stream, VU1 registers, counters and VU1 memory outside the SD input
  identical per mesh, also with that input poisoned (0x7F7F03FF) after every taken batch (shape S: also before the
  kernel runs).  `sdtest_ta`: the same with tests/vu1/ta_stub.c (gs_pvr_vu_* over a RAM pool, gs_pvr.c's strip EOL
  rule) and the direct TA path on, full window, a small one (drops), every third mesh off-target (-o: begin 2, the off
  query consumes; the stub hashes the last vertex's GS registers as gs_pvr reads them) and begin refusing packets with
  ndraw % 3 == 1 (-r, a function of the packet as gs_pvr's refusals are; not on the close / turn corpora: SD's
  near-plane packet joins the library's pieces, so a per-packet rule answers it differently, and a batch SD declines
  after a refused attempt (xy, near) asks begin once more, which gs_pvr answers the same way without effect):
  TA entries + call sequence identical; after
  a near-plane batch the TA entries (and registers, memory) are compared, not the GIF / call sequence.  Mutants
  caught (an XYZF2 bit, VF28.z, VI6; the near interpolation; shape S reading TOP).  The corpora never enable the
  clipper's winding cull (mem[506].z = 0): that branch is near_fast's code, untested here.  vif1run_mesh (code == run == b100), vif1run_eq, mpg_eq, unpack_eq identical to b100 (SD not
  linked there).  SH-4: `make -f tests/vu1/sd.mk sdview` (tests/vu1/sdview.c, flycast): per mesh SD asm vs SD C vs
  the per-code path from the same VU1 state (GIF, registers; memory asm vs C) and kick ns/v; `sdviewta_*`: the same
  with the stub linked and the direct TA path on (the compact packets; TA entries + call sequence compared too).

### Relaxed guard band and off-target packets (2026-12-13, i10; approved visual cuts, game path only)
With the direct TA path on (`rx_on`: `dc_vu1_ta_on`, gs_pvr.c linked, the program's clipping on: mem[220].x & mem[221].x),
the kernels stop emulating the GS's coordinate limits; tests with the TA off (host meshrun, meshview's comparisons) still
take the exact paths (host scene: 375,040 runs, 0 mismatching):
- Guard band on w only: pass 2 (`native_sh4.s` lib 0, `pass2_c`) leaves for the library only for a vertex with w outside
  (VF16.w, VF17.w) (behind the near plane); x / y beyond (VF16, VF17) are FTOI4'd with saturation and the packet goes
  to the TA unclipped (`kick_ta`; the PVR clips at the tile / screen edges, ~2000 px outside the screen for the GS
  window; the same geometry on screen, but vertex colour / fog gradients across such a triangle are no longer those of
  the clipped polygon: vstress PNGs differ by mean 1-3 levels per pixel, <16 for 85-90 % of the differing pixels,
  on near-camera terrain). The TA entry takes the whole X / Y words (`ta_vert`, pass 4 `.Lconv`: no 16-bit mask;
  identical for every packet inside the guard band). Such a packet never reaches the GS parser (its 16-bit fields
  would wrap): `xy_in` (the XYZF2 integers with a margin) decides, and a refused or clipping-off packet runs the exact
  library (`lib_path` guess 2).
- Library (`lib_emit`): only the w plane is clipped; triangles with x / y beyond the window join the strip pieces. A
  piece the TA refuses is redone exactly (`lib_redo`: window pieces / `lib_clip`). A library batch with every w inside
  leaves as the direct path (`kick_ta`).
- Near plane (`near_fast`): a triangle with a vertex behind is clipped against w = VF16.w alone in clip space (xyzw,
  S / Q, T / Q, RGBA linear; the new vertex as the clipper's `c_near_isect`: Q = 1 / VF16.w, x y = clip * Q +
  mem[731], Z = mem[730].z * Q + mem[731].z, F = mem[220].w, FTOI4), front vertices the program's qwords; dropped when
  every vertex is beyond one window plane, culled as the clipper (winding of the first three polygon vertices,
  cullsign mem[506].z, odd triangles flipped), and sent as a fan; refused or |Q| > 2^60: `lib_clip`. Host check
  against `lib_clip` on c0c (231 polygons inside the window): XY / RGBA / Z / F equal, STQ within 7.4e-7 relative.
- All behind (`lib_behind`, unskinned): every vertex's w (M3 . (pos, 1) * VF26.w) below VF16.w with a 2^-10 margin:
  the library's exit before the triangle loop (empty packet, registers) without computing the packet.
- Off-target packets (gs_pvr.c): `gs_pvr_vu_begin` returns 2 when the draw state is off-target (e.g. alpha test NEVER):
  the packet is consumed with the parser's bookkeeping (counters, GS vertex registers, zero history), no XGKICK /
  parse. After such a packet the kernel's next batch (`off_guess`, families) first calls
  `gs_pvr_vu_off(tag)` (PRIM write, state build) and skips the whole batch when it is off-target (registers as the
  direct path; VF28 / VF29 / Q, read only by the next batch's first two backface tests, which draw nothing, are not
  computed).
- States that can write no pixel count as off-target too (gs_pvr.c build_full, one rule; hw-never 2026-12-24): depth test NEVER, alpha test NEVER,
  colour and depth both masked, empty scissor. Native strips and skinned runs (dc_strip.c) ask `gs_pvr_vu_state` first: -1 = nothing of the state is drawn,
  and all batches are done before matrices, strips and room; the registers a following program reads are left as after a run. Report: "state draws nothing".
Scene corpus (host count, the exact library's classification): 52,396 library batches, 4,529 with every w inside,
18,462 all behind; triangles 259,610 inside, 546,508 all behind, 116,094 crossing the w plane, 99,233 clipped only
at x / y (46 % of the clipped).
SH-4 (Deck flycast, vstress 7 phases, frame time vs i9): objects 82.4 -> 82.1 ms, terrain 51.6 -> 31.4, 1x 132.1 ->
113.5, 2x 268.4 -> 231.6, 4x 552.5 -> 475.1, high camera 139.8 -> 119.4, GS parser 146.2 -> 149.0 (noise); the
VIF1RUN variant the same. PNGs vs i9: objects and GS-parser phases identical; terrain mean 0.27 levels per pixel, 4x
2.2, high camera 3.0 (85-99 % of the differing pixels < 16 levels). meshview meshcheck (TA off) 114/114 exact.

### Library path and VIF cuts (2026-12-13; g55 Dragon Road: 81 % of the native batches take the library path)
All exact (same VU memory, registers and GIF / TA output as before):
- Library-mode guess (`lib_guess[fl]`, unskinned programs): after a library batch the program's next batch starts in
  library mode (pass 2 lib over every vertex) instead of running pass 2 until its first vertex outside the guard band
  and then again in library mode; a batch found all inside there (VI6 = n * 208) leaves exactly as the direct path
  (kick, registers). The open strip batch is closed after pass 2, only when the library runs (it holds copies of its
  last vertex, not VU memory). Scene: 45,438 of 52,396 library batches start in library mode; 6,957 guesses were
  all-inside batches (pass 2 lib instead of pass 2), 6,958 direct attempts still failed (was 52,396).
- Window outcodes on the packet's integers (`lib_emit`): ITOF4(x) - zc > wl <=> x > 16 (zc + wl) etc. when 16 zc and
  16 wl are integers below 2^22 (the game: zc 2048, wl 2040); else the float CLIPw compares as before.
- Strip pieces copied as one run of FMOV.D pairs (`qrun`) when the piece ends, instead of three qwords per accepted
  triangle with 32-bit moves: the same qwords at the same addresses before the same kick.
- Pass 2 FTOI4 (`native_sh4.s`, direct z and library x / y / z): FTRC, which saturates as the VU FTOI and `vu_ftoi`
  (flycast too: probe 2026-12-13, +-3e9 / +-2^31 / inf -> 0x7FFFFFFF / 0x80000000, NaN -> 0x80000000); the compare
  and branch clamps are gone (NaN, never in PS2 data, now matches the C path's 0x80000000 instead of 0x7FFFFFFF).
- `dc_vu1_vif1_run` (the game's VIF1 path) runs every code inline: UNPACK through `vif_unpack`, the others through
  `vif_cmd` (no call into `dc_vu1_vifcode` with its prologue and re-decode per code; g55 DR: the dispatch, not the
  copies, is most of dc_vu1_vifcode + dc_vu1_vif1_run, ~10 ms per frame). dc_vu1.o text +2 KB. Evidence: tests/vu1/vif1run_eq.c (modes 0 / 1 equal, and equal to
  b58's dc_vu1.c), tests/vu1/unpack_eq.c (200,000 commands equal to b58).
Host: meshrun -N c0 / c0c / st1 / st1c 0 mismatching runs, c0 / c0c GIF identical to the reference; scene 375,040
runs 0 mismatching (52,396 library batches, 174,581 clipped triangles, as before).
SH-4 flycast (Deck; base = b58's VU1 files): vstress per-phase PNGs and GS-PVR line identical; XYCHECK build 0
differing in every stage (library pass 2 asm vs C: 26,073 batches in phase 3). Phase times base -> i9: objects 81.8 ->
80.5 ms, terrain 53.4 -> 51.6, 1x 135.2 -> 132.1, 2x 274.4 -> 268.4, 4x 564.7 -> 552.5, high camera 142.7 -> 139.8,
GS parser 149.2 -> 146.2. meshview (c0 / c0c) meshcheck 114 / 114, native vs translated 0 differing words; native
ns/v 1,686 -> 1,644 (close 2,138 -> 2,093), d8dd38e2 1,425 -> 1,385.

### Library path (2026-12-08; dc_vu1_native.c `lib_path`, `lib_emit`, `lib_clip`)
Why: in the stress scene every batch with a vertex outside the guard band went back to the translated program and its
translated clipper library: 72 % of the visible terrain batches, 333 of the 451 ms of a 1x frame on flycast
("Stress with real content" below).

What runs natively now, for all six programs (one copy, `fl` at run time):
- `lib_path`: pass 2 in C in library mode over every vertex (the program's saturating FTOI4, its VI6 guard-band flag
  sum, the clip array values kept in locals), pass 3 for the lit programs, the NLOOP check, then `lib_emit`. The
  registers are left as the program leaves them after its JALR returns.
- `lib_emit` is the library's triangle loop (units 264c204a / 68b5f971 / 2f77f5b7 / 82fefe1a at micro 1024). Per strip
  triangle it takes the outcodes (w < VF16.w; outside the window on the packet's integer XYZF2), then:
  - all inside: the triangle joins the open strip piece. A piece is its own packet (tag copy, NLOOP | EOP), built in
    TOP+224 / TOP+304 alternately, and XGKICKed when the run of inside triangles ends;
  - trivial reject: dropped exactly as the library drops it (clipping off, all three behind, or none behind and either
    the third vertex's ADC or an outside plane shared by all three);
  - otherwise `lib_clip`.
- `lib_emit` also does the empty-batch kick (the tag with NLOOP 0, EOP: only its PRIM write reaches the GS) wherever
  the library sends one.
- `lib_clip` is a port of the clipper: register save, the near plane w = VF16.w with its winding cull, the -x / +x /
  -y / +y planes, the output fan as a polygon packet (TOP+384 / TOP+432) and its XGKICK.
- Order delivered: (a) trivial accept / reject native, with batches that need the clipper still handed back; then (b)
  the clipper. Both use the library's own arithmetic in its order (VU DIV, ITOF / FTOI, MAC / CLIP flags as the
  translation computes them), so the check is identical packets, not "proven-equivalent".
- Not reproduced (nothing reads them after the batch; the comparison excludes exactly these): the clip array at
  TOP+192, and the w lanes of VF13-15 and TOP+489..491 (program loop temporaries).
- The register save area (TOP+425 / TOP+473) is written by the last clipped triangle only (`save_t`, found from the
  outcodes before the loop): every clip writes the same qwords, so only the last one's values survive.

Exactness evidence (final code):
- Host meshrun -N, `compare_lib`: per batch every field (VF, VI, ACC, Q, P, I, clip flags, TPC, VU memory except the
  above, every XGKICK packet) against the reference interpreter running the program and the library.
  - `mesh`: corpus GIF identical.
  - `mesh_close`: 518 library-path batches (313 clipped triangles), 0 handed back, GIF identical, also with all VU
    memory poisoned (-P).
  - `mesh_scene` (meshrun -S: the vstress views, 16 frames of phases 0-5, tests/vu1/vscene.h): 375,040 runs, 0
    mismatching, 52,396 library-path batches, 174,581 clipped triangles, 0 handed back.
- SH-4 flycast meshview `c` (close corpus, build-vu1/clip/run_mv0c2): 27,630 vertices, 0 differing GIF words native vs
  translated, meshcheck 114/114 hashes equal to the host.
- vstress: handed back 0 in every phase.

Cost (flycast, terrain-only phase of vstress, per frame: 361 library batches, 1,186 clipped triangles). Logs:
build-vu1/run_vs (before), run_vs_clip (first clipper build, without the UNPACK change), run_vs_cu2 (final); profile
builds run_vs_p, run_vs_cu_p (first clipper build with the UNPACK change), run_vs_cu_p3:

| per frame | before (translated program + library) | library path, first build | library path, final |
|---|---|---|---|
| frame | 352.0 ms | 121.3 ms | 83.9 ms |
| frame (profile build) | 384.1 ms | 124.7 ms | 89.8 ms |
| translated VU1 | 333.4 ms | 0.2 ms | 0.2 ms |
| kernels, including the library path | 8.0 ms | 114.6 ms | 79.7 ms |
| - pass 2 + 3 in C (every vertex of a library batch) | | 12.2 ms | 12.3 ms |
| - lib_emit (triangle loop, pieces, clipper) | | 93.9 ms | 59.5 ms |
| -- clipper, with its fans' XGKICK | | 81.8 ms | 47.6 ms |
| -- strip piece / empty kicks | | 6.6 ms | 6.6 ms |
| UNPACK | 6.3 ms | 5.8 ms | 5.8 ms |
| GIF / TA (inside the above) | 27.2 ms | 25.3 ms | 25.1 ms |

- Split source: `dc_vu1n_prof_ns[4]` in dc_vu1_native.c (`-DDC_VU1_PROF` SH-4 builds only: pass 2 + 3, lib_emit,
  lib_clip, piece kicks), printed per phase by vstress_p; `dc_vu1_stats.native_lib` / `lib_clip` count library-path
  batches and clipped triangles in every build.
- The first clipper build spent most of its time in newlib: a 16-byte `memcpy` is a library call on SH-4 (not
  inlined). The qword moves are now 4 explicit loads / stores (FMOV.S moves bits unchanged): clipper 81.8 -> 49.2 ms.
  Writing the register save area for the last clipped triangle only: 49.2 -> 47.6 ms.
- Per clipped triangle ~40 us including the fan's XGKICK through the GS parser (an estimated ~12.7 us of that is the
  parser).

Size (SH-4, game flags = plain KOS_CFLAGS): dc_vu1_native.o text 10,332 -> 23,776 B (lib_clip 7.4 KB, lib_path 4.3 KB),
dc_vu1.o 7,342 -> 8,226 B. Both are platform code (resident, not in the cold VU1 microcode pages).

Open (next levers, by size):
- The clipper's fans go to the TA pool directly when gs_pvr.c takes them ("Direct TA path", triangle fans; with
  build-pvr/vu_fan.patch). The strip pieces were already single-tag strip packets on the direct path.
- The clipper and pass 2 in library mode: done in assembly ("Assembly clipper" below).

### Assembly clipper (2026-12-08; native_sh4.s `vu1n_p2l_*`, `vu1n_xyplane`, `vu1n_nearplane`, `vu1n_clipsetup`, `vu1n_polyout`)
The library path's C stages, each replaced by an SH-4 assembly kernel with the same operations in the same order
(FMOV.S bit copies, the program's ADD vf0.x (+0) copies, VU DIV with its FMIN / MAXF rule, saturating FTOI). The C
stays as the reference, the host path and the fallback.
- `vu1n_p2l_P / PI / L / LI` (`pass2_lib`): pass 2 in library mode for the unskinned programs: every vertex, the
  guard-band flag sum (the sign bits of VF16 - s and s - VF17 ANDed), FTOI4 x / y saturating, the clip array values
  (clip * VF26) into the clipper's array. The VU1N_P2 macro with `lib=1`. Skinned programs keep pass2_c (no skinned
  batch reaches the library path in the stress scene).
- `vu1n_clipsetup` (`clip_setup`): VF19, Q = DIV 1 / VF19.w, mem[220].z, polygon buffer A (ST copy, RGBA ITOF0,
  XYZF ITOF4 with x / y - 2048 unless the near bit). The C runs when the triangle's packet qwords reach mem[220]
  (the program reads them before and after that write).
- `vu1n_nearplane` (`near_plane`): the c_near_edge loop; mem[220] / mem[731] read where the program reads them (the
  output buffer may cover 731).
- `vu1n_xyplane` (`xy_plane`): the c_xy_edge loop of one plane; not taken (C loop) when |VF18.w| is zero or denormal.
- `vu1n_polyout`: the polygon out (ST, RGBA FTOI0, XYZF + 2048 FTOI4).
- State that the C leaves in the clipper's registers and nothing reads afterwards is not written (listed at each
  wrapper in dc_vu1_native.c).
- GAS truncates an out-of-range 8-bit immediate without an error (`add #-208` assembles as `add #48`; the first
  clip-setup build read its vertex 0 from the wrong qword, which the cross-check caught). gen_native_sh4.py now
  refuses an `add` / `mov` / `cmp/eq` immediate outside -128..127 and a logical one outside 0..255.

Exactness evidence:
- `-DDC_VU1N_XYCHECK` (vstress / meshview test builds only): every kernel call runs the assembly and the C from the
  same VU memory state and compares memory TOP+110..TOP+495, mem[220] / mem[731], Q, I, VF19 and the counters;
  vstress prints the counts per phase. Flycast (build-vu1/pv/run_xyck4, phases 1-3): x / y planes 169,118, polygon out
  50,225, clip setup 75,298, near plane 50,916, library pass 2 23,005 batches: 0 differing; handed back 0, kick err 0.
- Host meshrun -N (C path, scene: 375,040 runs, 52,396 library-path batches, 174,581 clipped triangles): 0 mismatching;
  corpus and corpus_close GIF identical to the interpreter.
- SH-4 flycast meshview, model 0 (build-vu1/pv4/run_mv0, run_mv0c, run_mv0d; the clipper with the UNPACK pair
  copies): 114 / 114 meshes' GIF hashes equal to the host translation in all three; native vs translated 0 differing
  words; close corpus (`c`, 518 library-path batches) kick 7,112 ns/v translated vs 2,315 native (x3.1; was 2,662
  with the C clipper); direct TA compare (`d`) 67,762 entries, 0 differing words.
Frames (flycast, vstress, non-profile builds; logs build-vu1/pv/run_vs_pv2 = b19, run_vs_cl2 = assembly clipper).
Vertex, batch, packet, TA, flush counts and the GS-PVR line identical in every phase; handed back 0, kick err 0:

| Phase (flycast) | b19 | Assembly clipper | Change |
|---|---|---|---|
| Objects + characters | 91.6 ms | 91.6 ms | 0.0 % |
| Terrain only | 83.1 ms | 67.0 ms | -19.4 % |
| 1x | 175.0 ms | 159.0 ms | -9.1 % |
| 2x | 352.9 ms | 321.6 ms | -8.9 % |
| 4x | 725.9 ms | 660.7 ms | -9.0 % |
| 1x high camera | 184.1 ms | 168.2 ms | -8.6 % |
| 1x GS parser | 182.7 ms | 166.7 ms | -8.7 % |

- Stage profile, terrain phase per frame (`-DDC_VU1N_SPROF`, flycast; build-vu1/pv/run_spc0 C clipper, build-vu1/pv4/
  run_spc4 final code; 360 library-path batches, 1,181 clipped triangles per frame):

| Stage (ms per frame) | C clipper | Assembly | Change |
|---|---|---|---|
| clip setup | 3.9 | 3.0 | -0.9 |
| near plane + cull | 5.1 | 2.9 | -2.2 |
| x / y planes | 16.6 | 10.3 | -6.3 |
| polygon out | 3.1 | 1.3 | -1.8 |
| polygon XGKICK (GS parser) | 16.2 | 16.8 | |
| library pass 2 + 3 | 11.7 | 6.9 | -4.8 |
| lib_emit total (clipper and kicks included) | 56.6 | 46.7 | -9.9 |
| frame (profile build) | 83.5 | 68.6 | -14.9 |

  The fans' XGKICK through the GS parser is now the largest clip stage (14.2 us per clipped triangle). The direct fan
  path ("Direct TA path", triangle fans) replaces most of it: terrain 66.8 -> 64.6 ms.
- Size: dc_vu1_native_sh4.o +4,608 B (library pass 2 x 4: 2,528, x / y plane 608, near plane 544, clip setup 608,
  polygon out 320).

### FTRV bound (2026-12-08; `make -f tests/vu1/Makefile mesh_ftrv`, tests/vu1/ftrv_meas.h)
Question: can the clip transform use FTRV for outputs that only feed the GS / TA (screen XY, Z, ST, fog), with the exact
path wherever a clip or cull decision could change? Measured on the host over the stg174 stress views (16 frames of
phases 0-5, 4,225,539 fast-path vertices in 306,628 batches), against the exact kernel's VU chain in RZ:
- Three FTRV models, since flycast is not hardware and the SH-4 manual gives the sequence, not a bound:
  - float RN: ((m0 x + m1 y) + m2 z) + m3, single precision, round to nearest (a dynarec);
  - double RN: the 4-term sum in double, rounded once;
  - hw trunc: exact products aligned to the largest one's exponent and truncated to its 24-bit grid, then truncated
    to single (a pessimistic reading of the manual's multiply / align / add / normalise sequence).

| model | max screen XY error | max Z | max ST rel | words differing (XY16 / Z / fog / ST) | guard-band flips | ADC flips |
|---|---|---|---|---|---|---|
| float RN | 0.0022 px (0.035 of 1/16) | 0.44 | 1.3e-6 | 1,083 / 640,510 / 61 / 1,704,663 | 0 | 0 |
| double RN | 0.0015 px | 0.47 | 1.1e-6 | 1,007 / 637,566 / 61 / 1,717,883 | 0 | 0 |
| hw trunc | 0.0029 px (0.047 of 1/16) | 0.56 | 1.4e-6 | 1,018 / 1,283,072 / 111 / 2,432,559 | 0 | 0 |

- The lead's gate (< 1/16 px, no decision flips) holds on this content for all three models. Largest |FTRV - exact|
  per clip lane: 3.8 ulp of sum_j |M_ij v_j|.
- A runtime gate must catch the flips that this content does not show, so it needs a sound per-vertex bound:
  E_i = 2^-17 sum_j |M_ij v_j| (17x the largest measured error; 0 violations), carried to screen space with Q, then
  "uncertain" when a guard-band compare or the strip cross product lies within it. Result: the gate missed no flip,
  but 821,477 vertices are uncertain. 754,459 of them are strip joins with two bit-identical input positions (cross
  = +-0 either way, exempt). The rest still sends 30,951 batches (10 %, 459,362 vertices) to the exact path.
- Cost: the gate needs per vertex the |M| |v| sums (a second transform), the screen bound (Q multiply), 6 margin
  compares and the cross-product margin (4 fabs, adds, 2 multiplies), about 25-30 SH-4 FPU operations. FTRV saves
  about 23 (the scalar transform's 12 multiplies + 12 adds, minus FTRV). The unsound FTRV variant saved 132 ns/v
  (5.8 %) on flycast; with the gate the net is about zero there and small on hardware.
- Decision: FTRV stays off (`DC_VU1N_FTRV=0`, exact). The measurement stays as `mesh_ftrv` for a hardware-specific
  model later (FTRV error measured on a real SH-4: hardware-verification item).

UNPACK fast path (dc_vu1.c `unpack`): STMOD 0, vl != 3, CL >= WL, which covers every mesh UNPACK. It uses an element
counter instead of `/` and `%`, per-format loops, and a decoded write mask. The corpus UNPACK cost drops from 103 ms to
20 ms per pass on flycast, which helps the translated path too.
Constant stride (2026-12-08, the "UNPACK fusion" step): unmasked with CL = WL (every V4-32 mesh stream: consecutive
qwords) or WL = 1 (the prelit streams: every CL-th qword) steps a pointer by the stride instead of the CL / WL cycle
counter; V4-32 with stride 1 is a block copy up to the wrap (SH-4: FMOV.D pairs with FPSCR.SZ when source and
destination are 8-byte aligned, else 4 x mov.l; VIF data may be only 4-byte aligned). Same VU memory as before
(`tests/vu1/unpack_eq.c`, 400,000 random VIF commands, VU0 + VU1 memory identical after every command). vstress UNPACK
per frame (flycast profile build): objects 15.2 -> 12.5 ms, terrain 6.3 -> 5.8, 1x 21.4 -> 18.4, 4x 92.9 -> 80.8.
Mesh entry (2026-12-08, "Per-vertex cost"): `dc_vu1_vifcode` stores V2 / V3 / V4-32 UNPACKs with STMOD 0, no write mask
in effect (unmasked, or masked with MASK 0: every masked mesh UNPACK of the scene, 0 of 980,000 with MASK != 0),
STCYCL n/n or n/1, full data and no wrap past qword 1023 itself, without `unpack()`'s setup (same stores, stats and
constant-cache test; `unpack_eq` also compares the UNPACK count and dc_vu1_kgen: 9,081 of 400,000 commands take it).

Pair copies (2026-12-08): on SH-4 the mesh entry's strided V2 / V3-32 streams (STCYCL 3/1) use FMOV.D pairs with
FPSCR.SZ, as qcopy: V2 one pair load and two pair stores per element ((x, y), (0, 0); 6 -> 3 memory operations), V3
three pair loads and four pair stores per two elements with the odd words regrouped through FPUL (14 -> 7 memory
operations + 7 FPU moves); a V3 stream starting 4 bytes off does its first element in C, an odd count its last.
The scene's V2 streams all start 8-byte aligned, its V3 streams 94 % (build-vu1/stress/s174.vmc). FMOV.D / FLDS / FSTS /
FLDI0 move bits, so VU memory is the same; `-DDC_VU1N_XYCHECK` compares every element against its source words and
zero lanes (vstress "UNPACK pair check"). The pair order of FMOV.D (FR2n at the lower address) is the one KOS's
matrix loads rely on; verify on hardware with the check build. Check build (build-vu1/pv4/run_vs_c, phases 0-3):
2,336,800 elements, 0 differing. Frames (flycast vstress, build-vu1/pv/run_vs_cl2 -> build-vu1/pv4/run_vs_t; counts
and GS-PVR identical): objects 91.6 -> 91.5 ms, terrain 67.0 -> 66.8, 1x 159.0 -> 158.7, 2x 321.6 -> 321.0,
4x 660.7 -> 659.4 (-0.1 to -0.4 %). UNPACK stage (profile builds, build-vu1/pv/run_spc0 -> build-vu1/pv4/run_spc4):
terrain 3.44 -> 3.09 ms, 1x 10.96 -> 10.41 ms per frame.

VIF1 per-code cost (2026-12-13, integration7). Dragon Road (b52 run window, laptop profile): ~890 VU1 runs/s of ~13
vertices, ~3 UNPACKs each, so per-run overhead dominates (VU1 code 7.9 % of busy CPU; vif_stream + vif_dispatch +
dc_vu1_vifcode 4.0 %). Changes, all exact:
- `dc_vu1_vif1_run`: vif_stream (dc_ps2hw.c) hands each packet's run of complete VIF1 codes to dc_vu1.c in one call
  (same payload lengths, counters, STCYCL snoop); the per-code path keeps DIRECT*, split payloads and unhandled codes.
  tests/vu1/vif1run_eq.c: 60 random streams in qword packets (with 2-word tag code packets), 124k UNPACKs, 39k split
  payloads, every packet's VU memory / counters / GIF bytes identical to the per-code path; 6 mutants caught.
- Mesh entry: the STCYCL / STMOD test cached (`vif.fast`, `vif.st`, kept by `vif_cyc`), and V4-8 (prelit colours) taken
  there instead of `unpack()`.
- `qcopy`: two qwords per iteration with pre-decrement pair stores (5.5 instead of 8 SH-4 instructions per qword).
- unpack_eq: 400,000 commands identical to the previous dc_vu1.c (host); `-DUNPACK_EQ_SUM` SH-4 build in flycast
  (source 8-byte aligned or 4 off at random: both copy paths) gives the host's hash. tests/dma viftest: 0 fails.
- `VU1:` line in the HW report (every 10 s): runs, native, handed back, library path, clipped triangles, direct TA
  packets, XGKICKs, UNPACKs, MSCAL, dispatch misses, programs used (cumulative).

Lazy UNPACK (analysis, 2026-12-08; not implemented): the kernels would read the VIF source and VU memory would be
written only when something else can read it. Ceiling: the UNPACK stage, 294 ns/v in the objects phase and 386 ns/v
at 1x (11.0 ms of a 175 ms 1x frame, b19 profile build). Exact only with all of:
- every kernel input read through per-stream (pointer, stride) pairs: pass 1 bone refs, skin_c, the ten
  pass-2 assembly variants and the four library-mode ones, pass 3, the C passes; the scene's streams differ per
  program (prelit: V3-32 positions, V4-8 colours through unpack(), V2-32 ST) and the kernels read lanes a narrow
  stream leaves 0 (pass 2 copies the ST qword's lane 3 into the packet), so each pass needs the stream format too;
- materialising the pending qwords before any other reader: a translated program run (hand-back, MSCAL 0 init, other
  programs), EE access (dc_vu_ee_ptr), an UNPACK that only partly overlaps a pending range (the batch two later into
  the same buffer with fewer vertices leaves the tail), and the end of the VIF1 DMA chain, after which the EE may
  rewrite the source (dc_ps2hw.c, lead-owned: a `dc_vu1_vif_end()` call; also a VIF1 stall);
- a new exactness harness (materialise into a poisoned copy at every reader and compare).
Estimate after bookkeeping and chain-end materialisation: ~0.2-0.25 us/v (5-7 ms per 1x frame). The pair copies
above are the exact local part (no hooks, no kernel change).

Phase-1 flycast numbers (emulated SH-4 time, RAM32, framebuffer emulation; `meshcheck.py --native exact --md`). Kick = constants +
mesh through VIF / UNPACK / VU1 per vertex. Kernel = `p` variant per-stage profile, minus the timer pair (~0.76 us per batch):

| program | vertices / batches | translated kick ns/v | native kick ns/v | x | kernel ns/v | FTRV kick ns/v |
|---|---|---|---|---|---|---|
| d8dd38e2 | 22,853 / 1,054 | 3,909 | 1,752 | 2.2 | ~1,030 | 1,610 |
| c7a466da | 2,928 / 232 | 4,719 | 2,438 | 1.9 | ~1,190 | 2,274 |
| 41493c4e | 1,175 / 153 | 6,839 | 4,041 | 1.7 | ~2,180 | 3,865 |
| 5914e443 | 348 / 32 | 6,410 | 3,885 | 1.7 | ~2,010 | 3,729 |
| 51e3322a | 2,320 / 159 | 6,613 | 3,993 | 1.7 | ~3,460 | 3,885 |
| 3c86d23c | 3,573 / 238 | 5,706 | 3,693 | 1.5 | ~3,060 | 3,647 |
| corpus | 33,197 / 1,868 | 4,494 | 2,283 | 2.0 | | 2,151 |

- Full path per frame (VU1 + GS -> PVR, render model, frame 2 / 60):
  - Sonic (5,893 v): translated 44.1 ms, native 30.8 ms (5.2 us/v), of which GS -> PVR 8.0 ms.
  - stg174 (22,597 v): translated 117.0 ms, native 68.2 ms (3.0 us/v), of which GS -> PVR 28.2 ms.
  - FTRV: 30.4 / 65.0 ms.
  - Translated Sonic was 69.8 ms in the corpus section's measurement. The UNPACK fast path saves ~2.5 us/v of that
    (~15 ms); the rest comes from other changes since then.
- Flycast cost model (`tests/vu1/calib.c`, sh4.mk `calib`):
  - ~5 ns per ALU or FPU instruction, including fdiv, fsqrt, fsrra, ftrv and fipr;
  - 8.8 ns per load, store or pref;
  - 15 ns for a mul.l + sts pair.
  - Flycast does not model SH-4 latencies or dual issue, so real hardware will rank them differently (fdiv / fsqrt
    ~10+ cycles latency, FTRV throughput 1 per 4 cycles, loads 1 cycle on a cache hit).
- Where phase 1 landed against the 1 us/vertex target, and why:
  - Prelit terrain kernel: ~1.03 us/v, at the target. The kick is 1.75 us because UNPACK (3 streams) and the per-batch
    VIF / C setup add ~0.7 us.
  - Lit: ~2.0-2.2 us/v. Skinned: ~3.1-3.5 us/v.
  - The exact floor is set by the program's own operation count at ~5 ns each, plus 8.8 ns per constant / vertex load.
    Pass 2 is ~1 us; the lighting pass adds 16 multiply / adds, 3 compares, clamps and FTOI per vertex; the skin pass
    (still C) adds ~1.4 us/v.
  - Phase-1 levers, done in phase 2 (numbers below): asm skin pass (inside pass 2), per-batch constant cache, early
    guard-band exit for skinned batches (the skin of each vertex in pass 2), direct TA submission.
  - Still open: FTRV / FIPR / FSRRA for all transforms: est. ~0.8 / 1.1 / 1.6 us/v, but not exact (guard-band, cull and
    colour decisions need margin checks).

Phase 2 numbers (flycast, same harness; HEAD = phase 1 as integrated in b13, with the current src/pvr):

| program | translated kick ns/v (HEAD / phase 2) | native kick ns/v (HEAD / phase 2) | x (phase 2) |
|---|---|---|---|
| d8dd38e2 | 3,909 / 3,944 | 1,752 / 1,741 | 2.3 |
| c7a466da | 4,719 / 4,776 | 2,438 / 2,414 | 2.0 |
| 41493c4e | 6,833 / 6,956 | 4,041 / 3,897 | 1.8 |
| 5914e443 | 6,410 / 6,482 | 3,885 / 3,758 | 1.7 |
| 51e3322a | 6,612 / 6,627 | 3,993 / 2,955 | 2.2 |
| 3c86d23c | 5,706 / 5,725 | 3,693 / 2,832 | 2.0 |
| corpus | 4,494 / 4,531 | 2,283 / 2,102 | 2.2 |

- Skinned: -26% / -23% (asm skin, no skin pass ahead of pass 2). Lit: -3.5% (constant cache). Prelit: ~-1%.
- Translated runs: +0.8%. This is the cache's cost: the UNPACK range check and the generation bump.
- Close corpus (`c`), skinned batches all handed back:
  - 51e3322a: native 8,987 ns/v vs translated 8,417 (HEAD native 10,310);
  - 3c86d23c: 7,961 vs 7,451 (HEAD 8,920).
  - The waste is now pass 2 up to the first vertex outside the guard band.
  - Corpus native 5,724 ns/v (HEAD 5,922).
- Full path, VU1 + GS -> PVR per frame (frame 60, ms). Pixels are identical across all three columns:

  | model | HEAD, parser | phase 2, parser (`u`) | phase 2, direct TA |
  |---|---|---|---|
  | Sonic untextured (5,893 v) | 31.6 | 26.2 | 21.8 (3.7 us/v) |
  | Sonic textured | 28.7 | 23.2 | 21.9 |
  | stg174 untextured (22,597 v) | 71.4 | 71.1 | 55.0 (2.4 us/v) |
  | stg174 textured | 60.2 | 59.9 | 55.3 |

  - Untextured packets on the parser path go through `pf_generic`; textured ones use the specialised
    `pf_3_2_1_0_1_4_2`, so the direct path's gain is larger untextured.
  - The direct times include the two timer reads per packet for S.build_ns, about 0.55 ms per frame on Sonic.

### Direct TA path (src/platform/dc_vu1_ta.h; dc_vu1_native.c pass 4; src/pvr/gs_pvr.c `gs_pvr_vu_*`)
Why: on the XGKICK path the kernel writes the GIF packet, then dc_gs_gif_stream parses it again and converts every
vertex (untextured packets through `pf_generic`). The kernel already has the packet in registers and memory, so it
converts it into the TA pool itself, with the parser's words and strip rules. Interface agreed with the src/pvr owner;
the header comment of dc_vu1_ta.h is the specification.
- The kernel (ta_run, caller's FPSCR through `dc_vu1_caller_fp`, as gif_out) scans the packet: the depth-fit extremes
  (first vertex with the smallest / largest Q > 0 and its Z) and the drawn count.
- `gs_pvr_vu_begin(tag, k)` takes exact cases only: one EOP PACKED tag, NREG 3 (ST RGBAQ XYZF2), PRE, triangle strip,
  n >= 3, the parser between tags, `GS_PVR_FAST`, room for 2n + 16 entries on every list, and not the depth-fit hazard
  below. It does the tag's PRIM write, `strip_end` + `build_state` when the state is dirty, `list_ready` / `ta_grow`
  where the parser would, and fills the conversion constants. 0 = not taken: XGKICK as before.
- `amin` (`DC_VU1_TA_AMIN`, build-vu1/vu1_ta_amin.patch): the smallest A byte over all the packet's vertices (ADC ones
  included), from the kernel's scan before begin. Begin runs before pass 4 but after passes 2 / 3, so the value is
  exact. The PVR side uses it for its PT -> OP decision (a state promoted to OP whose vertex alpha is below its avmin
  goes to the parser). The field sits after `nput` (offset 120, padding before `pfx`), because the pass-4 assembly
  addresses the struct up to `last`.
- Pass 4 writes the entries from compact records (dc_vu1_ta.h `DC_IV_*`, 8 words per vertex: T Q S Z X Y C F, C the
  four colour bytes, X / Y / F raw): ta_run's scan builds them for a strip packet (`ta_ivb`), dc_sd.c's passes and
  batch_k's SH-4 passes 2 / 3 write them directly. `dc_vu1n_ta_conv` runs the strip rules as runs (drawn vertices a..b: entries a - 2 .. b, EOL on b
  when an ADC vertex follows; one run when ndraw == n - 2) and calls, per pool chunk, the asm `vu1n_ta_iv_s` (STQ
  modes 1 / 2) / `vu1n_ta_iv_z` (mode 0): one entry per record, no strip state, no per-vertex branch on the common
  path ("Pass 4 from compact records" below). C `ta_iv_lin` on the host, with `DC_VU1N_ASM=0`, and when c8 / alut
  are not gs_pvr.c's tables. Fans keep `ta_fan` on the GIF words.
- Triangle fans (`DC_VU1_TA_FAN`, `fan` at offset 124, 2026-12-08; src/pvr side build-pvr/vu_fan.patch): the
  clipper's polygon packet (lib_clip, PRIM 5) goes through `kick` like the batch packets. ta_run clears `k->fan`
  before begin (a gs_pvr.c without fans takes strips only and never sets it). Begin accepts PRIM 4 or 5 and sets
  `fan` for 5 (room 3n + 16 entries, `list_ready` when ndraw != 0, no `ta_grow`). The kernel (`ta_fan`, C: the
  packets are 3-7 vertices) writes, for each drawn vertex i >= 2, the triangle (v0, v[i-1], v[i]) as one 3-entry
  strip with EOL on its last entry: the parser's `vertex_kick` case 5 (history v0 kept, v[i-1], v[i]) and
  `emit_tri`. ADC vertices write nothing but still shift the history. Each vertex is converted once (`ta_vert`
  depends on the vertex words alone). Then ntri = ndraw, pre = 0, last = NULL. End rebuilds the parser's fan
  history (v0, v[n-2], v[n-1]) and closes the strip. Stats-only difference: S.fastv now counts the fans' vertices
  (the parser's generic fan path does not), so the GS-PVR "fast" count rises (vstress terrain 492,875 -> 537,687).
- `gs_pvr_vu_end` commits, sets the GS ST / Q / RGBA / fog registers from the last vertex, merges the depth fit
  (`zfit_batch`, mode 2), the counters (S.verts = entries, S.prims = triangles, S.fastv = every vertex of the packet,
  as a fast-path run counts it; S.build_ns = begin to end, so the frame's "gif us" stays comparable), and the strip
  history.
- Strip rules by vertex index (equivalent to the parser's prefix counter): the prefix before a drawn vertex i is
  always (i - 2, i - 1), and the strip is open at i exactly when i - 1 >= 2 was drawn. Drawn i with i - 1 drawn: entry
  i. Drawn i otherwise: entries i - 2, i - 1, i. ADC i after a drawn i - 1: EOL on the last entry. Otherwise nothing,
  so a vertex is converted only when an entry is written. Packet end: strip open (history = the last three entries)
  or a two-vertex prefix, converted into the parser's vertex history without being written.
- Depth fit: the parser samples per vertex on its generic path and per run on its fast path. Both end with the fit
  from the final extremes when that solve succeeds, and keep the earlier fit when it fails on the spread (a monotonic
  test). The one case where the sampling order changes the result (an intermediate solve with b > 0, the final one
  b <= 0) goes to the parser: begin tests it before any state change.
- Weak references: the path is inert until gs_pvr.c has the hook (build-vu1/gs_pvr_vu_hook.patch) and never runs in
  host tests. `dc_vu1_ta_on = 0` turns it off at run time.
- Arithmetic: x / y / z / u / v / colour / fog as gs_pvr's fast path (PF_BODY), including fmac where its compiled code
  contracts `a * b + c` and FSRRA for 1/Q. Flycast's FMAC is not fused (see Size), so the flycast compare cannot tell a
  contracted site from an uncontracted one: run the `d` variant on hardware.

Exactness evidence (flycast):
- meshview `d` (MV_TACMP): for every mesh, untextured and textured, a warm-up parser run, then the same kick through
  the parser and through the direct path from the same VU1 + GS state. It compares the pool words of lists 0-2 and
  their counts, the depth-fit state, and VU1 memory and registers. Result: 114 meshes x 2, 67,762 entries,
  3,736 of 3,964 kicks direct (the other 228 are the MSCAL 0 init packets, XGKICKed by the translated program),
  0 differing words, depth fit and VU1 state identical.
  Since hw-sil the depth of untextured kernel packets is Q, the parser's (Z - a) / b (gs_pvr.c `VU_STQ`): in the untextured half the vertices'
  depth word is left out of the compare and counted on the "ta total" line; the textured half runs first, so that a depth fit is there. Result
  (hw-sil2): 67,762 entries, 0 differing words, 0 meshes; 32,883 depth words not compared.
- meshview `cd` (MV_TACMP on the close-camera corpus, guard band crossings: the clipper runs), with the fan
  gs_pvr.c: 114 meshes x 2, 57,542 entries, 0 differing words, depth fit and VU1 state identical. Direct packets
  3,428 of 4,676 kicks (without fans, build-vu1/pv4/run_mv0cd: 2,842; the other 1,248, strips and fans, are refused
  by begin's existing checks, e.g. the init packets, the depth-fit hazard, off-target state; not broken down). meshcheck 0 / 114 mismatching for `_`, `c`,
  `d`, `cd` (build-vu1/pv5/run_mv0*).
  `cd` is no gate any more: batches outside the drawn area are dropped before the transform on the direct path only, so counts and VU1 state differ
  (53 of 228 mesh runs, the same figures at 859a18670 and with hw-sil; with the area test off the entries are 57,542 again).
- vstress, flycast (build-vu1/pv4/run_vs_t without fans, build-vu1/pv5/run_vs_f with): counts and GS-PVR identical
  except the direct packet count (terrain 396 -> 1,175 per frame) and the fast count above.

| Phase (flycast) | without fans | with fans | Change |
|---|---|---|---|
| objects+characters | 91.5 ms | 92.2 ms | +0.7 % (no fans in this phase: run to run / layout) |
| terrain only | 66.8 ms | 64.6 ms | -3.3 % |
| 1x | 158.7 ms | 157.2 ms | -1.0 % |
| 2x | 321.0 ms | 318.2 ms | -0.8 % |
| 4x | 659.4 ms | 653.8 ms | -0.9 % |
| 1x high camera | 167.9 ms | 166.0 ms | -1.2 % |
| 1x GS parser (`dc_vu1_ta_on = 0`) | 166.4 ms | 168.0 ms | +1.0 % (path off: run to run / layout) |

  Terrain: GS backend 23.5 -> 20.1 ms per frame for 779 fans (~4.4 us each), frame -2.2 ms. The rest of the 14.2 us
  per clipped triangle stays: per packet the scan, the FPSCR switch (`dc_vu1_caller_fp`), begin and end are fixed
  costs that a 3-7 vertex fan does not amortise. Batched below.
- Fan batches (`DC_VU1_TA_BATCH`, `nvtx` at offset 192, `gs_pvr_vu_next`; 2026-12-09, src/pvr side
  build-pvr/vu_batch.patch): a run of the clipper's fans inside one lib_emit shares one begin / end. Nothing reaches
  the GS between two fans of a run (only VU computation), and a same-PRIM tag is prim_reset only in the parser, so
  the run equals the per-packet sequence. Kernel side (dc_vu1_native.c `kick_fan`, `fb_k`, `fan_close`):
  - The first fan: begin; with `gs_pvr_vu_next` linked the batch stays open (`fb_k` static, d / dend kept).
  - Each further fan: the per-packet scan into k (npos, Q / Z extremes, ndraw, amin), then `gs_pvr_vu_next(tag, k)`
    (tag words, room / grow, amin, depth-fit hazard on the merged extremes, the batch's first list_ready). 1: the
    entries are written; 0: end for the batch so far, then begin for this packet (or XGKICK if refused).
  - NLOOP 0 fans (the clipper kicks its polygon even when the winding cull or a plane emptied it): skipped inside a
    batch before the scan. The parser skips such a tag before PRE / PRIM (dc_gs_gif_stream), so it is a no-op.
  - nput, ntri (ndraw per fan), nvtx (GS vertices, S.fastv) are summed; end gets the last packet with vertices
    (`fb_g`, `fb_n`: still in VU memory, pieces and fans alternate two buffers) for the history and registers.
  - `fan_close()` before lib_emit's piece kicks and its final kick: no other packet sees an open batch.
  - Without `gs_pvr_vu_next` (an older gs_pvr.c) every fan is begin / end as before.
- Checks (flycast): meshview `cd` 57,542 entries, 0 differing words, depth fit and VU1 state identical, direct packets
  3,456 of 4,676 kicks (the empty fans inside batches count as direct); meshcheck 0 / 114. vstress counts and GS-PVR
  identical to the unbatched build except the direct count.
- Stage profile, terrain (`-DDC_VU1N_SPROF`, stages 24-28 = fan scan / begin / convert / end / next; build-vu1/pv6/
  run_spc6 unbatched, run_spc6c batched), per frame: 1,181 clipper kicks, 778 fans with vertices.

| Fan stage (ms per frame) | unbatched | batched |
|---|---|---|
| scan | 0.6 (1,181 calls) | 0.6 (1,011: empty fans in a batch skip it) |
| begin | 5.8 (778, 7.5 us) | 4.1 (240, 17.1 us: mostly a state rebuild after a piece's PRIM 4) |
| next | | 0.8 (538, 1.4 us) |
| convert | 2.2 | 2.4 |
| end | 3.4 (778) | 1.1 (240) |
| polygon kick total (stage 20) | 14.4 | 9.6 |

| Phase (flycast vstress) | fans, unbatched (pv5/run_vs_f) | batched (pv6/run_vs_b0) | Change |
|---|---|---|---|
| objects+characters | 92.2 ms | 93.1 ms | +0.9 % (no fans: run to run / layout) |
| terrain only | 64.6 ms | 60.1 ms | -7.0 % |
| 1x | 157.2 ms | 153.6 ms | -2.3 % |
| 2x | 318.2 ms | 311.3 ms | -2.2 % |
| 4x | 653.8 ms | 639.7 ms | -2.2 % |
| 1x high camera | 166.0 ms | 161.8 ms | -2.5 % |
| 1x GS parser | 168.0 ms | 166.8 ms | -0.7 % |

- Left: the begins (240 per frame, 17 us) rebuild the state because pieces (PRIM 4) and fans (PRIM 5) alternate and
  a PRIM type change sets dirty in gs_pvr.c. `GS_PVR_PRIMSW=1` (src/pvr, a type-only PRIM write keeps the built
  state) was measured: terrain 60.1 -> 53.6 ms, 1x 153.6 -> 147.1 ms (build-vu1/pv6/run_vs_b1). Meshview `cd` /
  `cdx` with every mesh rendered (`-DMV_ALLMESH`): 0 differing pixels, and the pool differs only by 286 removed
  duplicate headers (`MESHVIEW: tacanon` lines: per list, a control entry equal to the list's previous one dropped;
  equal canonical hashes in all 228 cases). But vstress with real states differs beyond headers: S.verts 8-28 fewer
  for equal prims, PT headers in phase 3 3,738 -> 6,991 per frame, also in the parser-only phase. Parked at 0 (src/pvr
  owner) until a frame-locked compare explains it.
- Build memo (src/pvr build-pvr/build_memo.patch + vu_trim.patch, 2026-12-09; replaces PRIMSW): a type-only PRIM write
  still does what SETR does (prim_reset, dirty, a new serial and header at the next kick), but build_state reuses the
  last build when nothing else changed, replaying its side effects, so the TA words stay the same and only the state
  computation goes. vu_trim moves the fan / batch bookkeeping out of the strip begin / end and compiles the VS counters
  out (`-DGS_PVR_VUSTATS`). Kernel (this patch): `ta_direct` always inline again (the second caller `kick_fan` had
  made it a call), one `fb_open` load per packet, no `nvtx` store for strips (gs_pvr.c keeps its own sum).
- Checks (flycast): meshview `cd` / `cdx` with `-DMV_ALLMESH`, gs_pvr.c with `GS_PVR_MEMO=0` vs memo + trim
  (build-vu1/pv7/m0 vs t1): the raw pool hash (`MESHVIEW: tacanon ... raw`, every entry word) equal in all 228 mesh /
  texture cases, 0 differing pixels in every field, TA compare 0 differing words, meshcheck 0 / 114. vstress: counts
  and GS-PVR lines identical in every phase (build-vu1/pv6/run_vs_b0 vs build-vu1/pv7/run_vs_t).

| Phase (flycast vstress) | batched, b23 (pv6/run_vs_b0) | + memo + trim (pv7/run_vs_t) | Change |
|---|---|---|---|
| objects+characters | 93.1 ms | 91.5 ms | -1.7 % |
| terrain only | 60.1 ms | 54.5 ms | -9.2 % |
| 1x | 153.6 ms | 146.1 ms | -4.8 % |
| 2x | 311.3 ms | 296.8 ms | -4.7 % |
| 4x | 639.7 ms | 610.3 ms | -4.6 % |
| 1x high camera | 161.8 ms | 154.1 ms | -4.8 % |
| 1x GS parser | 166.8 ms | 160.8 ms | -3.6 % |

  Stage profile (build-vu1/pv6/run_spc6c -> build-vu1/pv7/run_spc7): terrain fan begin 17.1 -> 5.6 us (4.1 -> 1.4 ms
  per frame), piece kicks 23.4 -> 13.1 us (6.0 -> 3.4 ms), the clipper's polygon kicks 9.6 -> 6.8 ms; objects phase
  strip begin 3,048 -> 2,760 ns, end 1,264 -> 1,117 ns, kick stage 26.4 -> 24.9 ms (b20: 24.5). flycast timing is
  deterministic: the same ELF twice gives identical frame times in every phase (run_vs_b0 / run_vs_b0r).
- Strip batches (`DC_VU1_TA_SBATCH`, 2026-12-09; src/pvr side build-pvr/strip_batch.patch): consecutive strip packets
  with identical tag words share one begin / end, across VU1 program runs. The parser at such a tag does prim_reset
  only (EOL on the open strip, history dropped), which `gs_pvr_vu_next` replays. Kernel side (dc_vu1_native.c):
  - `kick` passes batch mode; the first strip packet: begin, convert, the batch stays open (`fb_k`,
    `dc_vu1_ta_sopen` = `fb_open`); a later one: the scan, `gs_pvr_vu_next(tag, k)` with k->pre / last still the
    previous packet's, then `dc_vu1n_ta_conv(k, ta_ivb, n, 1)` (nput / ntri summed; last / pre / pfx this packet's); refused: end,
    then begin as before.
  - end needs only the last vertex's 12 words: `fb_keep` copies them per packet (48 B), end gets (copy, 1), so a close
    after the packet's VU buffer is reused reads the right words.
  - Closes: gs_pvr.c calls `dc_vu1_ta_close()` at every external entry except gs_pvr_vu_* (dc_gs_gif_stream: XGKICK,
    DIRECT, PATH3; flip, privileged writes, bind / unbind, attach / detach, report, zfit, budget); the kernel closes
    before its own XGKICKs (`kick`, `kick_fan` fallbacks, lib_emit's empty kicks) and at lib_path entry. sopen is
    cleared before end. `-DDC_VU1_TA_SBATCH=0`: per-packet begin / end as before (tests).
  - Tests: `vmc_vu_hook` (tests/vu1/vmc.c) runs after every MSCAL / MSCALF / MSCNT; vstress `-DSTRESS_IL=n
    [-DSTRESS_IL_FLIP]` and meshview `-DMV_IL=n` inject GS traffic there (a flat triangle through dc_gs_gif_stream,
    every 3rd an unbind, every 61st a flip), i.e. while a batch is open; meshview closes the batch after each kick
    before reading the pool (as the next GS entry would).
- Checks (flycast): meshview `cd` / `cdx` (`-DMV_ALLMESH`, build-vu1/pv10/t1): 0 differing words, raw pool hashes and
  pixels equal to the unbatched build (pv9/t1), meshcheck 0 / 114. Interleaved (`-DMV_IL=3`, pv10/t2 vs t3 with
  SBATCH=0): raw pool hashes equal in all 228 cases. Both showed mesh 32 textured with 4 words direct vs parser (the
  clear sprite's z): a meshview start-state artifact, not gs_pvr. A frame carries the depth fit and GS registers (PRIM,
  the last ST / Q) from the run before; the injected PACKED RGBAQ triangle (textured STQ under the mesh's PRMODE)
  samples the fit with that Q, so one parser warm-up left the parser run and the direct run on different fits.
  meshview now warms up twice (dm -2, -1; src/pvr's build-pvr/il/meshview_il_gate.patch): MV_IL=3 with SBATCH 0 / 1,
  and with MV_IL_FLIP, 0 differing words, 0 meshes (build-pvr/il/run_w2-w4).
  vstress SBATCH=1 vs 0: counts and GS-PVR identical in every phase, also interleaved with flips (`-DSTRESS_IL=7
  -DSTRESS_IL_FLIP`, phases 0-3; build-vu1/pv10/run_il1 vs run_il0).
- Objects phase profile (build-vu1/pv10/run_sp10): 1,758 of 1,841 strip packets per frame join (83 begins); next
  1.8 us per packet against begin 2.76 + end 1.12 us; kick stage 24.9 -> 22.7 ms (the per-packet copy was a memcpy
  call then: inline now).

| Phase (flycast vstress, same gs_pvr.c) | SBATCH=0 (pv10/run_vs_o) | SBATCH=1 (pv10/run_vs_t) | Change |
|---|---|---|---|
| objects+characters | 86.7 ms | 83.8 ms | -3.4 % |
| terrain only | 54.8 ms | 54.7 ms | -0.1 % |
| 1x | 141.4 ms | 138.2 ms | -2.2 % |
| 2x | 287.0 ms | 280.8 ms | -2.2 % |
| 4x | 590.9 ms | 577.8 ms | -2.2 % |
| 1x high camera | 149.0 ms | 145.9 ms | -2.1 % |
| 1x GS parser | 155.8 ms | 155.6 ms | -0.1 % |

- last.png direct vs parser (`_` vs `u`, `x` vs `xu`): 0 differing pixels for Sonic and stg174, untextured and textured
  (`x`: 64x64 RGB565 checker bound at TEX0, MV_TBP). Also 0 against HEAD's phase-1 build.

### Passes 2-4 fused: measured, not done (2026-12-08)
- The local part, ta_run's scan before `gs_pvr_vu_begin` (smallest A byte, the first vertex with the smallest /
  largest Q > 0, the drawn count) in assembly, was built and checked (vstress check build: 0 of 147,366 scans
  differing over phases 0-3) and measured: every vstress phase within 0.1 ms of the C scan (build-vu1/pv/run_vs_cl2
  vs build-vu1/pv2/run_vs_t; the compiled C loop is as short: 3 loads and ~20 ALU / branch instructions per vertex).
  Not kept.
- Moving the scan into pass 2 has no registers to work with (the non-library pass 2 uses r0-r14 and fr0-fr15 except
  fr10) and would move its loads, not remove them.
- Fusing the TA entry writes into the last pass that writes a vertex (pass 2 prelit, pass 3 lit), so that pass 4
  does not read the packet back, needs `gs_pvr_vu_begin` before that pass: begin fills the conversion constants.
  But begin also decides from the scan: the depth-fit refusal (Q / Z extremes), the `amin` PT -> OP refusal and
  `ndraw` for `list_ready` depend on every vertex of the packet (only the room test, 2n + 16, needs n alone), and
  begin is the last point where the parser path is still possible (it returns 0 before any state change). Pass 2 can
  also still leave for the library path. So a fused pass needs begin split in two (src/pvr owner): a reservation
  before the pass (constants, room) and a commit after it that can still refuse, with the entries already in the
  pool dropped and no state changed on a refusal or a library-path exit.

### 2-bone blend reuse: measured, not kept (2026-12-08; code in build-vu1/pv3_s2)
- Tried: after pass 1, runs of two or more consecutive 2-bone vertices with the same bone row pointers and the same
  weight bits share one blend M = A * (1 - w) + B * w (12 elements, each two MULs and one ADD as skin_c and the
  assembly SKB, same FPSCR), computed once in C; the run's records point at it with B = NULL, and pass 2 takes the
  1-bone transform for them (exact: the same values; no reuse when the packet's GIF qwords cover a bone row, since
  the assembly reads the rows after the earlier vertices' writes).
- Checked: host meshrun -N scene (375,040 runs) 0 mismatching, corpus / corpus_close GIF identical; vstress counts and
  GS-PVR identical. 77.4 % of the scene's 2-bone vertices are on such runs (1,389,280 of 1,795,840).
- Measured (flycast vstress, build-vu1/pv2/run_vs_t vs build-vu1/pv3_s2/run_vs_t): slower in every phase with
  skinned meshes: objects 91.6 -> 94.5 ms (+3.2 %), 1x 159.0 -> 161.9 ms (+1.8 %), 4x 660.7 -> 672.5 ms (+1.8 %).
  The per-vertex blend in pass 2 costs one extra load and two FP operations per element (~13 ns on flycast, ~0.17 us
  per vertex); the run search, the bone-row overlap test, the record rewrites and the per-run blend in C cost more
  than that. An in-assembly cache (compare A, B, w with the previous vertex; store each computed blend) has no free
  registers in the S2 pass and comes out about even on the cost model at the scene's run lengths. Not kept.

### In-game profile (`make VU1PROF=1`)
- `-DDC_VU1_PROF` on dc_vu1.c, dc_vu1_native.c and dc_mips_rt.c. The watchdog thread calls `dc_vu1_prof_report()`
  once per second, and keeps calling it after its own 120 s of lines.
- Without the flag, the three objects compile to the same code as before (checked by object disassembly).
- Each report covers the time since the previous call (the first one: since boot), and nothing is printed when no VU1
  program ran:
  - one summary line:
    `VU1PROF: <ms> ms: runs (native, handed back) | packets, direct (%) | GS vertices | VU1 us = ns/v (kernels,
    translated, GIF/TA) | UNPACK us`;
  - then the 8 programs with the most run time:
    `VU1PROF:  <key> runs .. native .. fb .. | pk .. direct ..% | v .. | us ns/v (GIF/TA us)`.
- What is counted where:
  - A run is attributed to the program whose slot it enters. The first 23 programs reached get their own rows; later
    ones share the row with key 0.
  - GS vertices are the NLOOP of PACKED tags with an XYZ register, plus the vertices of direct packets.
  - "kernels" includes the kernels' own XGKICK / direct TA time, which "GIF/TA" also counts.
  - Counters are read without locks: it is a profile, not exact accounting.
  - Two timer reads per run, kernel call, translated chunk call, kick and UNPACK inflate the times (flycast: ~0.4 us
    per pair; meshview VU1+GS per frame: Sonic 21.8 -> 23.0 ms, stg174 55.0 -> 59.9 ms).
- meshview `p` prints the same lines at render frames 2 (since start) and 60 (frames 3-60).

Tests: meshview variants `_` (exact), `t` (render translated, pixel baseline), `f` (FTRV), `p` (stage profile),
`c` (close corpus), `d` (direct TA vs parser pool compare), `x` (textured), `u` (render through the parser), as listed
in sh4.mk. Phase-2 flycast logs: build-vu1/run_td{0,0d,0u,0x,0xu,5,5u,5x,5xu,0c}/serial.txt, HEAD baseline
build-vu1/run_h{0,0x,5,5x,0c}. Flycast logs are in build-vu1/run_fin{0,0t,0f,5,5t,5f}/serial.txt and
build-vu1/run_nat0p, run_nat0c.

### Stress with real content (tests/vu1/vstress.c, vstress.mk; 2026-12-08, flycast)
The stg174 Egg Dragoon scene through the game's path: 12 models, 164 mesh sets, 51,144 vertices, PVN1 textures.
- Content: terrain stg174_o_S01 + stg174_a_S01, the boss with 2 drills, 4 ice walls, 21 rings, Sonic with his shadow,
  the werehog and an NPC.
- Camera: third person behind Sonic running round the tower base. Each mesh set has a sphere frustum test before its
  kick. Scale N submits the whole set N times.
- Logs: build-vu1/run_vs (176 KiB TA pool, as the game), run_vs_p (profile build), run_vs_big (2 MiB pool, no
  mid-frame flushes). Screenshots: ram_00P012.png, where P is the phase.

Before the library path (b17 tree with vu1_vstress.patch):

| Phase (flycast) | Frame | VU1 | GS->PVR | Vertices | Vertices/s | TA data | Flushes per frame |
|---|---|---|---|---|---|---|---|
| Objects + characters | 99 ms | 72 ms | 22 ms | 25.5 k | 257 k/s | 0.8 MB | 4 |
| Terrain only | 352 ms | 320 ms | 27 ms | 10.6 k | 30 k/s | 0.3 MB | 1 |
| 1x | 451 ms | 393 ms | 49 ms | 36.1 k | 80 k/s | 1.09 MB | 6 |
| 2x | 889 ms | 772 ms | 100 ms | 73.8 k | 82 k/s | 2.2 MB | 12 |
| 4x | 1852 ms | 1613 ms | 203 ms | 150.8 k | 81 k/s | 4.5 MB | 26 |

How to read the table:
- The VU1 and GS->PVR columns come from the profile build. VU1 = kernels + translated + UNPACK - GIF/TA; GS->PVR is
  GIF/TA.
- TA wait is 0 to 13 us and flip submit 0.2 to 2.4 ms.
- Uploads are 0 B per frame after warm-up. VRAM tex peaks at 1.0 MB with no evictions.
- PVR render time is not modelled by flycast (a constant 7.5 ms).

After the library path and constant-stride UNPACK (build-vu1/vu1_clip.patch; logs build-vu1/run_vs_cu2, profile
build run_vs_cu_p3). Same scene, same TA pool, same vertex / TA / flush counts; nothing is handed back in any phase:

| Phase (flycast) | Frame before | Frame after | x | Vertices/s before / after | Library batches per frame | After, profile build: kernels incl. library path / UNPACK / GIF-TA |
|---|---|---|---|---|---|---|
| Objects + characters | 99.2 ms | 97.0 ms | 1.02 | 257 / 263 k/s | 0 | 78.8 / 12.5 / 22.3 ms |
| Terrain only | 352.0 ms | 83.9 ms | 4.2 | 30 / 126 k/s | 360 | 79.7 / 5.8 / 25.1 ms |
| 1x | 451.2 ms | 181.0 ms | 2.5 | 80 / 199 k/s | 360 | 158.6 / 18.4 / 47.5 ms |
| 2x | 889.2 ms | 366.2 ms | 2.4 | 82 / 201 k/s | 714 | 318.5 / 38.8 / 95.8 ms |
| 4x | 1852.2 ms | 754.1 ms | 2.5 | 81 / 199 k/s | 1,498 | 655.6 / 80.8 / 195.8 ms |
| 1x high camera | 457.0 ms | 191.3 ms | 2.4 | 82 / 196 k/s | 338 | 166.1 / 20.4 / 51.6 ms |
| 1x GS parser | 457.4 ms | 189.1 ms | 2.4 | 78 / 191 k/s | 360 | 167.6 / 18.4 / 55.5 ms |

- GIF/TA is inside the kernels' time (their XGKICK / direct TA). Translated VU1 time is 0.2-6.1 ms per frame: the MSCAL 0
  init runs.
- Terrain after: the library path is 71.8 of the 79.7 ms kernel time (pass 2 + 3 12.3, lib_emit 59.5, of which the
  clipper 47.6 and the piece kicks 6.6). The 1,186 clipped triangles per frame are now the largest single item.
- Evictions 0 and kick errors 0 in every phase, before and after.

Findings (before the library path):
- Every terrain batch with a vertex outside the guard band goes back to the translated program and its clipper
  library (translated, micro 1024). That is 72 % of the visible terrain batches, and 68 % from a camera 30 back and
  25 up.
  - Cost: about 0.93 ms per batch, i.e. 46 us per vertex against 2.7 to 3.4 us per vertex in the native kernels.
  - Share: 333 of the 451 ms of a 1x frame.
- Host classification of one frame (guard band VF16 (0, 0, -, 1) / VF17 (4095, 4095, -, 1e7)) for the triangles of
  the batches that go back:
  - 27 % are inside, 63 % lie wholly outside one plane, and 11 % actually cross a plane (6 % the w = 1 plane).
  - 146 of the 333 batches that go back have no crossing triangle.
- The native kernels cost 2.7 to 3.4 us per GS vertex including direct TA, plus UNPACK at 0.6 us per vertex. At 33 ms
  that leaves room for about 8.5 k vertices per frame on flycast.
- Resolved by the library path ("Library path" above): terrain 352 -> 84 ms, 1x 451 -> 181 ms.
- Still open for a 30 fps 1x frame (181 ms on flycast): the clipper (asm), fans and pieces through the parser (a direct
  TA fan path needs the src/pvr interface), library-mode pass 2 in C, and for objects the kernels' own cost plus
  GIF/TA. Flycast does not model SH-4 pipelining or PVR render time, so hardware will rank these differently.

### Per-vertex cost (2026-12-08; vstress objects phase, flycast)
Target from the lead: 1 us per vertex in the objects phase (was ~3.8 us: 97 ms for 25.5 k vertices), bit-exact.

Method:
- Stage profile: `make -f tests/vu1/vstress.mk ROOT=$PWD SRC=$PWD/src/platform V=_sp OV=_sp XFLAGS=-DDC_VU1N_SPROF
  QF=-DSTRESS_PHASES=1 build-vu1/stress/vstress_sp.elf`. dc_vu1.h `SP_T` / `SP_ACC` read TMU2's raw count (Pck / 4,
  80.2 ns per tick) around each stage of `batch`, `ta_run`, `dc_vu1_run`, the UNPACK and `vmc_kick`; vstress prints
  us per frame, ns per call and ns per native-batch vertex per stage. An empty timer pair reads 0 ticks.
- flycast cost model (tests/vu1/calib.c; build-vu1/pv/run_calib3, run_calib4): every ALU / FPU instruction 5 ns
  (fdiv, fsqrt, fsrra, ftrv, fipr included; no latency, so dependent chains cost nothing extra), mov / nop 2.5 ns, a
  load or store 8.77 ns (an FPU or ALU op right after it is free: ld + fmul 8.77, fmul + fadd 10, ld + ld 13.77),
  FMOV.D pair load or store = one load, a taken branch free (fcmp + bt over one instruction: 5 ns), bsr / rts no
  measurable cost in pass 4. Time is close to 5 ns x instructions + ~3.8 ns x memory operations.

Profile, objects phase (25,524 native-batch vertices, 1,856 batches, 13.75 vertices per batch; ns per vertex; b19:
build-vu1/pv/run_sp0 with the tick fixed, after: run_sp2):

| Stage | b19 | After |
|---|---|---|
| UNPACK | 448 | 294 |
| Prechecks + pass 1 (bone rows, last vertex's skin in C) + epilogue | 232 | 248 |
| Pass 2 (+ skin in the XF bank) | 1,104 | 1,120 |
| Pass 3 (lighting) | 740 | 590 |
| Pass 4 kick: TA scan / gs_pvr_vu_begin / convert / gs_pvr_vu_end / rest | 112 / 180 / 428 / 72 / 124 | 115 / 182 / 421 / 74 / 160 |
| VIF codes and DIRECT GIF state outside dc_vu1_run | ~270 | ~270 |
| Whole mesh kick (vmc_kick) | 3,904 | 3,688 |

Instruction level (loop bodies from the assembler listing, per vertex):
- Pass 2: L ~176 instructions (78 FP arithmetic, ~46 loads of which 40 constants, 8 stores, ~14 branches); S1 ~258;
  S2 ~312 (151 FP: the 12-element two-bone blend is 60 of them).
- Pass 3: ~143 (61 FP, 35 loads); the k3 variant ~110 (43 FP).
- Pass 4: ~93 per drawn vertex (TA_COL 33, x / y / z / uv ~35, strip state 13, 8 stores, the first through movca.l).
  From compact records (2026-12-14): ~52 per entry (below).

The four suggested cuts, against the kernels:
- VU flag liveness: the native kernels compute no MAC, status or clip flags; only the translated code and the library
  path have them (the clipper's are the next step).
- Dead clamps: none left. There is no MAXF clamp in passes 2-4 (RZ overflow already gives MAXF; exponent-255 inputs
  are the documented difference). Every remaining clamp is the program's (lighting max 0, colour / alpha cap, fog
  0-255, Z saturation, the guard band) and changes results.
- Vertices in registers: within a pass every vertex stays in registers. Between passes it goes through the GIF packet,
  which is the program's output and is written anyway. The constants are reloaded (40 + 35 loads per vertex); a load
  beside an FP op costs ~3.8 ns on flycast, so keeping them in the XF bank or loading FMOV.D pairs saves < 0.1 us (pairs: done, exact cut 3).
- Store queues: pass 4 fills the TA pool with movca.l (no read before the write). Store queues straight to the TA FIFO
  replace the PVR side's pool-to-FIFO step, so they belong with the gs_pvr_vu interface. Store queues into the RAM
  pool: "Strip entries through the store queues" below.

### Strip entries through the store queues (2026-12-28; host tests only so far, no console yet)
**Why.** The strip loops write their 32-byte entries with MOVCA.L into `ta_pool` (128 KiB). Each entry takes a line of the direct mapped operand cache from other data and is written back later. Replay of the
c25 data traces (eight windows): pool lines are 24-44 % of all misses; without them the other data would miss 5-17 % less, about 0.7-0.9 ms an update in most scenes, 1.7 in Gaia 1 (0x2E). An estimate and an
upper bound: it takes every access to the pool out, and only part of the entries move.

**What moves.** `dc_strip_n` / `_f` / `_h` have twins `dc_strip_nq` / `_fq` / `_hq` (dc_strip_sh4.c, macros CA, STEP, SENT) for runs of `DC_SQ_MIN` (8) entries and more that nobody has to finish afterwards: `put_strips` in dc_strip.c, called
by strip_run (not lit), chain and plain_go. Not: lit meshes (`light()` writes colours into finished entries), near batches, `post()`, headers. Later: the skin loops `dc_skin_e*`. An entry is sent (PREF) one entry late, when its
last word is there; the last one at the end, and a store to its queue waits until it has left. From then on the entries are memory like any other (`zdep`, `d[-8]`, the flush before the DMA).

**Address.** With the MMU on the queues' addresses go through the UTLB. KOS wires 62 / 63 for `sq_lock`'s users. `__wrap_mmu_init_basic` (dc_sqmmu.c) wires one more for the pool (two if it crosses a megabyte) with KOS's `mmu_page_map_static`:
0xE0200000 -> the pool's megabyte, never turned again. It lowers MMUCR.URB, and dc_vmem.c's flush keeps every entry from URB on. `dc_sqs.k` is the distance from a pool address to its window, 0: no window, cached loops.

**Who has the queues.** There is one pair and no thread switch saves it. `dc_sq_run` (dc_sqrun.h) turns interrupts off for the run (13-30 us, 128 entries at most) and looks at the holder of KOS's store queue mutex: somebody else stopped
in the middle of a burst holds it, then the cached loop runs. No waiting. KOS's mutex is static in its sq.c, so dc_sqmmu.c has all of that file's functions. Second net: every `sq_lock` and `sq_wait` counts `dc_sqs.gen`; has it moved over
a run (a page fault in the loop that let another thread run), the cached loop makes the run again. The first and last words of the records are read before, so that a fault comes before the queues hold anything,
and holder and count only behind that: the pager may wait there, and another thread may stop in its burst meanwhile. Loops and `put_strips` must lie in RAM, not in .cold (native code does; check a link with `nm`). More than 128 entries (a run over joined pool chunks) go in pieces of whole batches, 103 to 128 each: interrupts stay off for some 15 us.

**Stale lines.** A dirty line of the pool written back later would lie over the new entry in RAM; a clean one would give old data to a reader. OCBI of the run's lines before the loop removes both; only lines written whole.

**Proof.** `tests/sh4/sq_strip.sh`: twins against the MOVCA.L loops on the interpreter with cache, queues and interrupts (`sh4run -q`): 3,000 runs, 225,951 entries and 153,566 other bursts right; seven planted faults seen. tests/pvr/run_eq.sh links the real path. No emulator shows a
stale line, so BENCH=1 discs carry `dc_sqbench.c`: the last line of the bench table, `sq wrong/looked w p|own their|planted x3|cycles cached>queues x entries an update` (the file's head explains it): the first five numbers must be 0 and the
three planted ones must not be, or the row proves nothing.
Way back: `dc_sqs.k` stays 0.

Exact cuts:
1. UNPACK mesh entry (dc_vu1.c `dc_vu1_vifcode`, "UNPACK fast path" above): 448 -> 294 ns/v. What is left is the copy
   itself, 7 memory operations per V3 element.
2. Pass 3 k3 variants (`vu1n_p3k_*`, "Native kernels"): no l3 lane, no C3 * l3 multiplies, alpha a stored constant:
   740 -> 590 ns/v. Every lit batch of the scene qualifies (host count: 280,000 of 280,000).
Tried and dropped: pass 4's entry conversion inlined in the open-strip loop (421 -> 418 ns/v, +340 bytes).
### Pass 4 from compact records (integration15, 2026-12-14)
- One strip converter for every producer. A record is 8 words per GS vertex: T Q S Z X Y C F (dc_vu1_ta.h `DC_IV_*`).
  - ta_run's scan writes it into `ta_ivb`: the first word by MOVCA.L, the colour as 4 byte stores.
  - dc_sd.c's passes write it themselves (SD integration8).
  - `dc_vu1n_ta_conv` keeps ta_conv's semantics (last / pre / pfx / nput / ntri, grow at chunk ends). The strip
    rules run as runs of drawn vertices.
- The SH-4 loop (`vu1n_ta_iv_s` / `_z`, native_sh4.s) is one entry per record, about 52 instructions:
  - FPSCR.SZ = 1. T Q, S Z, the u v constants and the output pairs move as FMOV.D pairs. The record order puts Q in
    the odd lane (TA z) and T / S into FR0 for FMAC.
  - X / Y go by LDS.L @+ into FLOAT.
  - s mode has one compare per vertex (Q > ZMIN). Q <= ZMIN, zero, negative or NaN goes out of line.
  - z mode: zf = FLOAT(Z & 0x0FFFFFE0) / 16, which is exact.
  - Colour: c8 = min(2x, 255) on 4 bytes at once (SWAR), the byte swap by SWAP.W, then & cm | co for the
    alut / rgbor cases. Fog is (~F << 20) & fogmask.
  - Stores: MOVCA.L, then 5 pre-decrement stores.
  - Each run's chunk-limited piece is one call.
  - The XF bank is untouched (XMTRX users).
- Stage profile (vstress, ns per native-batch vertex, objects / 1x):

  | Stage | Before | After |
  |---|---|---|
  | TA convert | 445 / 459 | 301 / 309 |
  | TA scan, now with the records | 162 / 169 | 293 / 307 |
  | kick | 963 / 932 | 947 / 919 |

  - ta_run's own records cost about what the convert saves. The gain is in producers that write the records in
    their passes: dc_sd.c now, batch_k's passes 2 / 3 as the next step, which also drops the scan.
- Exactness:
  - tests/vu1/ta_iv_eq.c (host): 400,000 random strip packets against the replaced GIF-word convert, 0 differing
    over 8,465,099 entries. The packets cover ADC runs, Q edge cases, colour words above 255, modes 0-2, alut c8 or
    constant, random chunk sizes / start room, and joined packets.
  - vstress -DDC_VU1N_XYCHECK (assembly vs ta_ivert, every entry, all phases): 4,138,803 compared, 0 differing.
  - meshview MV_TACMP, models 0 / 5, normal and close corpus: the direct pool hash and the direct-vs-parser line of every
  mesh equal b129's (912 of 912; the close corpus's parser differences are b129's own).
  - vstress stock pool: 0 px in all 7 phases, every counter equal (TA bytes, entries, prims, verts).
  - A slip found on the way: an asm operand number in the scan's MOVCA.L stored to the T word's value as an address.
    meshview caught it (32,426 differing words), XYCHECK could not (same records on both sides).
- batch_k records (integration17, 2026-12-14): the SH-4 passes 2 / 3 write the records themselves.
  - `vu1n_p2_*` / `p2f_*` (the batch_k forms of VU1N_P2, `iv=1`): T Q S from the ST registers, X Y Z F, prelit C from
    the colour words' low bytes; 32 B per vertex, no uv.w load. `vu1n_p3v_*` / `p3kv_*` (VU1N_P3 `iv=1`): the clamped
    FTOI0 bytes packed into C (k3: the constant alpha byte pre-shifted). lib_path keeps the GIF forms.
  - batch_k: the drop is `dc_vu1n_sd_drop_iv`, xy_in is `xy_in_iv`, and the TA path is `dc_vu1n_ta_iv`, so ta_run's scan is
    gone for these packets. Same decisions, in the same order, as the GIF-word flow.
  - VU memory gets the tag and the last vertex's GIF words, which are what gs_pvr reads (begin's off-target answer, end,
    fb_keep). The whole packet is written first for n < 3, a fan tag (ta_direct), or a packet over a cached constant
    (kc_hit), and before an XGKICK when the TA refuses. A dropped batch writes nothing (a drop never covers a cached
    constant). The C passes (host, `DC_VU1N_ASM=0`) still write the GIF words and convert them (`iv_from_gif`).
  - Stage profile (vstress -DDC_VU1N_SPROF, b136 vs this, objects / 1x / 4x): kick 951 / 924 / 932 -> 818 / 798 / 805
    ns/v; dc_vu1_run total 73.2 / 96.2 / 401.1 -> 68.6 / 91.3 / 380.2 ms/frame (-5 to -6 %); vmc_kick per mesh -4 to
    -5 %.
  - Exactness:
    - SH-4 asm records vs pass2_c + pass3_c (test build, every batch incl. skinned): 0 differing over 327,702 vertices.
    - vstress TA word hash vs b136 (a test-only FNV in pvr_ta.c send_bytes, not in the tree): 112 frames equal,
      every counter equal in 7 phases; also with `DC_VU1N_ASM=0` on SH-4. The hash skips a 32-byte polygon header's
      unused words 4-7, which carry stale bytes that differ between builds.
    - meshview MV_TACMP models 0 / 5, normal and close: per-mesh canonical / raw pool hashes equal b152's. Direct vs
      parser equal. VU1 state equal outside the unwritten qwords (`dc_vu1n_iv_hook`, `-DDC_VU1N_IV_TEST`). Native vs
      translated GIF 0 differing words.
    - Host sdcmp (C passes): b136 vs this on corpus / corpus_close for '', -w, -o, -r, equal; sdtest_ta on == off.
3. Constant pair loads (2026-12-09, build-vu1/pv8): kc_build lays K2 / K3 out so pass 2 and pass 3 read their
   constants as FMOV.D pairs (FPSCR.SZ = 1 only around pair loads and FP arithmetic; register moves and clamps run
   with SZ = 0). K2: MVP in lane pairs (KMVP), the scalars in order of use from index 20, every pair 8-byte aligned;
   K3: L at 6, C at 22, lanes 0 / 1 interleaved per coefficient, then lane 2, then lane 3 (K3P); pass 3 saves and uses
   fr12-15 as pair temporaries. Same operations in the same order per lane (only the lanes' interleaving and the
   load width change). Per vertex: pass 2 (L) 40 -> 22 constant loads, pass 3 k3 24 -> 12. Profile
   (build-vu1/pv7/run_spc7 -> pv8/run_sp8b): pass 2 1,121 -> 1,053 ns/v, pass 3 589 -> 514 ns/v; ~3.8 ns per load
   saved, as the cost model says. Gate: meshcheck 114 meshes 0 mismatches, meshview TA compare 0 differing words, raw
   TA hashes and pixels equal to pv7 (pv8/t1); the general pass-3 variants (test flag `-DDC_VU1N_NOK3` forces them;
   no game batch uses them) give the same TA words (pv8/t2). The 2-bone skin rows: exact cut 4. Host: meshrun -N on the close corpus (with and without
   NOK3) and the vstress scene (375,040 runs) 0 mismatching runs, gif_close identical. Non-profile vstress
   (build-vu1/pv7/run_vs_t -> pv8/run_vs_t; counts and GS-PVR identical): objects 91.5 -> 87.9 ms, terrain 54.5 ->
   54.6, 1x 146.1 -> 142.4, 2x 296.8 -> 288.9, 4x 610.3 -> 594.8, high camera 154.1 -> 150.1, GS parser 160.8 ->
   157.1 ms.

4. Skin pairs (2026-12-09, build-vu1/pv11): the skin in pass 2 (`vu1n_p2_S2` / `S1`, XF bank) runs with
   FPSCR.SZ = 1 from its first load to the end of the clip transform. Position, normal and each bone row (two
   pairs: elements 0 1, then 2 and the unused w) are FMOV.D loads; elements 0 1 are blended as a pair, copied with
   one pair move for the normal, and multiplied in place; element 2's product goes into the position / normal
   component at its last use, so P2 / N2 stay in fr0 / fr4 and dr12 / dr14 are free again for the next row (P0 P1
   dr8, N0 N1 dr10). Same operations on the same operands in the same order per element as skin_c (the products and
   sums only commuted). P is no longer written to the record: two pair moves (`fmov dr8,xd4`, `fmov dr0,xd6`) put it
   in the FR bank's fr4-6 for the clip transform (no store and reload; every C reader of P runs skin_c first: the
   library path, the C passes). skrec_t is now A, B, N, P, 8-byte aligned, so N goes out as two pair stores (rec + 8,
   + 16; + 20 gets a dead lane); pass 3 reads N through the same pointer; the FTRV variants read P at rec + 20.
   S2 per vertex: 184 -> 151 instructions from the skin to Q's divide, 34 -> 20 loads, 6 -> 2 stores.
   Gates: meshview `d` / `dx` (normal corpus: 159 S2 and 238 S1 batches, fallback 0)
   and `cd` / `cdx` (build-vu1/pv11/t1): meshcheck 0 / 114 against the translation, TA compare 0 differing words,
   raw TA hashes and pixels equal to pv10/t1 in all 228 cases each. Host meshrun -N: corpus / corpus_close GIF equal
   to the reference, scene 375,040 runs 0 mismatching. meshview `d` native ns/v: 51e3322a 2,534 -> 2,490,
   3c86d23c 2,359 -> 2,296. vstress (build-vu1/pv10/run_vs_t -> pv11/run_vs_t; counts and GS-PVR identical in every
   phase): objects 83.8 -> 82.8 ms, terrain 54.7 -> 54.7, 1x 138.2 -> 137.3, 2x 280.8 -> 278.8, 4x 577.8 -> 574.1,
   high camera 145.9 -> 144.9, GS parser 155.6 -> 154.4 ms.

Frames, non-profile build, the same tree (b19 + vu1_ta_amin; logs build-vu1/pv/run_vs_tree, run_vs_pv2). Vertex,
batch, packet, TA and flush counts are identical; kick errors and evictions 0:

| Phase (flycast) | Before | After | Change |
|---|---|---|---|
| Objects + characters | 98.3 ms | 91.6 ms | -6.8 % |
| Terrain only | 84.6 ms | 83.1 ms | -1.7 % |
| 1x | 183.1 ms | 175.0 ms | -4.5 % |
| 2x | 370.2 ms | 352.9 ms | -4.7 % |
| 4x | 762.6 ms | 725.9 ms | -4.8 % |
| 1x high camera | 193.7 ms | 184.1 ms | -5.0 % |
| 1x GS parser | 191.0 ms | 182.7 ms | -4.4 % |

5. Flycast block layout (integration18, 2026-12-14). Flycast's cost model (core decoder / sh4_cycles):
   - Every branch ends a block.
   - With the MMU on, the first 3 memory operations of a block cost 5 cycles each; later ones cost their normal
     issue cycles.
   - So a branch costs little unless the block after it starts with loads or stores.
   The hot kernels were reshaped so that a vertex's memory operations sit in as few blocks as possible. Same
   operations in the same order; exact.
   - Pass 3 k3 (`VU1N_P3K`, all `vu1n_p3k*`):
     - Per call, C (6 pairs) and L lane 2 (2 pairs) go into the XF bank, and L3 lanes 0 / 1 into fr8 / fr11.
     - The loop head loads n and L0-L2. The L and C stages then use pair moves (`fmov xdN,drM`), so the blocks between
       the clamps have no memory operations.
     - The records form (`p3kv`) stores the previous vertex's C word in the next iteration's head, behind its loads.
       r0 = 0 the first time, which is a dead store to vertex 0's C word.
     - The XF bank is scratch in batch_k: pass 2's skin already uses it, nothing keeps XMTRX across a batch, and KOS
       saves both banks on a context switch.
   - Pass 2 (non-library forms, all records):
     - No branch from ST to the record's F word.
     - The guard band becomes a flag (r2), tested at the vertex's end. The exit writes only the scratch record and
       registers that the exit path drops.
     - Fog = FTRC(fog x 16) clamped to [0, 4080] in integers, which equals FTRC(clamp(fog, 0, 255) x 16): x 16 is
       exact, and FTRC saturates with NaN -> 0x80000000 -> 0.
     - ADC is a masked OR.
     - Per vertex, 14 block-start memory operations become 6.
   - Pass 4 (`vu1n_ta_iv_s` / `_z`): the ZMIN test branches after the entry's stores, giving one block per entry (5
     -> 3). The rare path recomputes rq, u and v as the loop does, sets z = 0 + ZMIN (exact), and rewrites the entry's
     (y z) / (u v) pairs.
   - vstress -DDC_VU1N_SPROF, b144 -> this, in ns/v for objects / 1x / 4x:

     | Stage | b144 | This |
     |---|---|---|
     | Pass 2 | 915 / 899 / 891 | 880 / 864 / 857 |
     | Pass 3 | 544 / 514 / 521 | 496 / 470 / 477 |
     | Kick (pass 4 inside) | 1246 / 1244 / 1263 | 1231 / 1230 / 1249 |
     | dc_vu1_run total | 3115 / 3777 / 3769 | 3018 / 3683 / 3676 |

     The gains are below the cost model's estimate (pass 3: 7 block-start operations fewer, about 28 cycles, measured
     9 cycles).
   - Exactness:
     - vstress TA word hash (test-only) + every counter equal to b144, all phases.
     - tests/vu1/ta_iv_eq.c built for SH-4 (assembly converter, random packets incl. Q / z <= ZMIN, zero, negative,
       NaN): 4,000 packets, 84,898 entries, 0 differing.
     - meshview MV_TACMP: not run (wrap-up).

Why 1 us per vertex is out of reach bit-exactly on flycast: the arithmetic alone is ~0.45 us in pass 2 (L), ~0.25 in
pass 3, ~0.35 in pass 4 and ~0.2 for the UNPACK copies, about 1.25 us before skinning (S2 adds ~0.4) and the per-batch
costs. The rest of the gap needs structural or non-exact changes:
- lazy UNPACK: the kernels read the VIF source and VU memory is written only when something can read it (~0.29 us/v;
  analysis and the exact pair copies under "Pair copies" above);
- passes 2-4 fused, TA entries built without re-reading the GIF words (~0.2): needs a gs_pvr_vu_begin split ("Passes
  2-4 fused" above);
- S2 bone blend reuse: 65 % of S2 vertices repeat the previous vertex's bones and weight (~0.1 per S2 vertex):
  measured slower ("2-bone blend reuse" above);
- PVR side: gs_pvr_vu_begin 2.6 us and gs_pvr_vu_end 1.06 us per batch (0.26 us/v); DIRECT GIF state per mesh;
- FTRV (off: not exact) would turn pass 2's 24 transform operations into one.
On hardware the order may differ: flycast models neither FPU latency (3-4 cycles, the passes' dependent chains stall)
nor dual issue.

### Lazy register tail and fused strip joins (2026-12-20, ws-render; exact)
- Lazy tail (dc_vu1.h `dc_vu1_tail`, dc_vu1_native2.c `nc_tail_run`): the no-clip kernels (6acba9e3 / c515657b / db955cfa /
  fa46111f) no longer write the registers a batch ends with (the software pipeline's reads past the last vertex: ~100
  FP operations and loads per batch); they keep q X Y Z F S T / TOP / n and set `dc_vu1_tail`. Only TPC is written at
  once. `dc_vu1_sync()` runs the pending tail before anything else can read or write VU1 registers or VU memory:
  dc_vu1_run, dc_vu1_vifcode, EE access, reset, every stream-direct handler except the prelit no-clip ones (they read
  none of those registers and replace the pending record), dc_sd.c before it gathers input into VU memory, and
  dc_vu1_vif1_run's `tail_peek` (entry, after a program start / taken batch / vif1_one): a pending tail survives only
  NOPs and a STCYCL 4/4. Every batch writes the same register set from its own record plus VU memory that nothing
  changes before the sync, so a no-clip batch followed by a no-clip batch skips the earlier tail. Code reading
  `dc_vu1` directly (tests) calls `dc_vu1_sync()` first.
- Fused strip join (dc_vu1_ta.h `gs_pvr_vu_fuse` / `gs_pvr_vu_fuse_done`, dc_vu1_native.c `ta_iv_fuse`): a compact
  packet without ADC joining the open strip batch, when the caller's FPSCR is the VU mode (the game: src/main.c), the
  state is clean / on-target / STQ, the list header is in the segment and the packet fits the current pool chunk: no
  FPSCR switch, no `gs_pvr_vu_next`, no `dc_vu1n_ta_conv` run logic; the entries go out in one converter call. Any other
  case returns before anything changes and `ta_iv_run` decides as before. This is also the entry interface for kernels
  that write TA entries in their own vertex loop (next step).
- Checks: host sdtest / sdtest_ta on all 7 corpora (reference without the fused join: `ta_stub_nofuse`; TA entries, call
  sequence, registers after sync, memory, counters equal); meshrun -N corpus_nc / corpus_em against the reference
  interpreter 0 mismatching runs (every register). SH-4 flycast sdviewta with the game's FPSCR and 128-entry chunks:
  output hash (GIF, registers, VU memory, TA) equal to the previous tree on corpus_nc and dr, asm == C, sd-off 0.
  Real gs_pvr.c: meshview_0d (`make -f tests/vu1/sh4.mk MV_VARS=d MV_MODELS=0 MVXF=-DGS_PVR_VUSTATS meshview`, game
  FPSCR): direct vs GS parser 114 meshes x 2, 67,762 entries, 0 differing words, depth fit / VU1 state equal, with
  1,399 of 3,345 joins fused (the rest: untextured or ADC packets; since hw-sil untextured ones join too). "GS-PVR VU:" line: `next joined N (fused M)`.
- Measured (sdviewta, flycast, ns per vertex, SD assembly path): corpus_nc 2967 -> 2936, dr 4449 -> 4390; the per-code
  path (not the game's for these programs) 3592 -> 3709 / 6176 -> 6263. In-game DR: not measured (Deck link down).

### Fused no-clip kernel (2026-12-20, ws-render; exact, SH-4 only)
- Removed 2026-12-22 (hw-direct): the native strips below took over its batches. dc_vu1n_sd_ncf, dc_sd_ncf_PI / PI0 and
  dc_vu1n_fuse_begin / _slow / _finish / _end no longer exist; the entries about them further down are history. A single
  6acba9e3 batch goes through sd_nc.
- 6acba9e3 batches in the stream-direct path (dc_vu1_native2.c `nc_fuse`, sd_sh4.s `SD_NCF` -> `dc_sd_ncf_PI`): one
  assembly loop per batch reads the three VIF streams, writes the input to VU memory (as before), runs nc_batch's VU
  operations and vu1n_ta_iv_s's TA conversion in their order, and stores the TA entry at the pointer `gs_pvr_vu_fuse`
  gave; the packet scan (A minimum, Q > 0 extremes with their Z words, count) stays in registers. No compact record,
  no scan pass, no converter pass. Then `gs_pvr_vu_fuse_done`, the tag and the last vertex's GIF words into VU memory,
  `dc_vu1n_fuse_end` (fb_k sums, fb_keep, counters), the lazy tail, TPC.
- Fallback (runtime): anything but nc_batch's compact case, `dc_vu1n_fuse_k` NULL (no open strip batch, a fan batch,
  FPSCR not the VU mode, non-STQ state or colour tables that are not gs_pvr.c's), `gs_pvr_vu_fuse` NULL or
  `gs_pvr_vu_fuse_done` 0: nc_batch runs the batch whole as before. c515657b (V2-32 uv) always takes nc_batch: no
  corpus has it, so its form is not instantiated.
- Checks: tests/vu1/ta_stub.c now has gs_pvr.c's c8 table as c8 and alut, so sdviewta runs the assembly converters
  (before: the C converter on both sides). sdviewta corpus_nc (flycast, game FPSCR, 128-entry chunks): output hash
  (GIF, registers, VU memory, TA entries + call sequence) 4111b28a on the previous tree and with the fused kernel,
  asm == C 0 mismatches, sd-off 0; 3,162 of 3,858 6acba9e3 batches x REPS fused (the rest: a batch's first packet,
  chunk ends). Host sdtest / sdtest_ta / ta_iv_eq unchanged (the host runs the C path). Not run: the real gs_pvr.c with
  this kernel (meshview links neither dc_sd.c nor dc_vu1_native2.c; needs a game build).
- Measured (sdviewta corpus_nc, ns/v): all meshes 2607 -> 2567 (asm path); the SD-taken meshes 1909 -> 1831. The loop
  has about as many instructions as the three passes it replaces (~215); what it drops is ~16 memory operations per
  vertex. Per batch the glue costs more than a vertex: about 0.75 us/v at 17 vertices per batch is not arithmetic
  (call chain sd_try -> handler -> sd_nc -> dc_vu1n_sd_nc -> nc_fuse, the 40-word frame, fb_keep, bf_note).

### Per-batch trims and the per-code path (2026-12-20, ws-render; exact)
- Per-code regression of the lazy tail (off path +3 %): a kernel run through dc_vu1_run now writes its tail at once
  (only batches from the VIF streams are lazy), so dc_vu1_run, the program starts and vif1_one carry no tail test;
  dc_vu1_vif1_run looks at a pending tail on entry and after a taken stream-direct batch only.
- Fused kernel glue: sd_6acba9e3 calls `dc_vu1n_sd_ncf` directly (two call levels less); its frame is static and its
  constants are rewritten only when nk (dc_vu1_kgen) or the open batch (`dc_vu1n_fb_gen`, bumped when a strip batch
  opens) changed.
- sdviewta (flycast, game FPSCR, 128-entry chunks, gs_pvr.c colour tables; ns/v off / C / asm), tex-b57 9ac42693 ->
  this tree: corpus_nc 3231 / 2913 / 2607 -> 3240 / 2902 / 2551; dr 5720 / 4474 / 3992 -> 5652 / 4385 / 3917. Output
  hashes equal (corpus_nc 4111b28a, dr d6959ea7), asm == C, sd-off 0. Host sdtest / sdtest_ta pass (the host runs the
  eager tail and the C kernels: the lazy tail and the fused loop are SH-4 only, checked by the sdviewta hash).
- Finding: on flycast the vertex arithmetic is the cost. The fused loop (~215 instructions) saved 4 % on the SD
  6acba9e3 meshes, FTRV saved 5.8 % (above): exact per-vertex kernels are near their floor. Larger render gains need
  fewer vertices / batches (draw distance, detail) or the non-kernel path, ranked by a DR profile.

### TA output stage: ADC packets in the fused join (2026-12-20, ws-ta; exact)
- b190p DR profile (106 ms/frame): VU1 output -> TA about 11 ms/frame (ta_iv_run 3.44, vu1n_ta_iv_s 2.54,
  dc_vu1n_ta_conv 1.46, ta_iv_seq 0.73, bf_note 0.60, dc_vu1n_ta_iv 0.58, ta_run 0.54) + gs_pvr_vu_next 2.83. The
  programs' backface test marks 37 % of DR's triangles ADC (VU1BF), so most packets carry ADC vertices: the fused join
  above refused them after its scan, and `ta_iv_run` scanned them again behind an FPSCR switch and `gs_pvr_vu_next`.
- `ta_iv_fuse_adc` (dc_vu1_native.c): such a packet joins through `gs_pvr_vu_fuse` / `gs_pvr_vu_fuse_done` as well
  (one scan, ndraw from the F words, no FPSCR switch, no next), then `dc_vu1n_ta_conv` writes its strip runs at `k->d`
  (fuse checked room for n entries in the chunk, so next would not have grown; the runs grow the pool at a chunk end
  as after next). No gs_pvr.c change.
- Test corpora had no ADC triangle (cull sign 0 in mesh_corpus.py's constants): `tests/vu1/vmc_cull.py` makes
  `<corpus>_bf.vmc` with the cull sign +1 / -1 per mesh (sd.mk rule; dr_bf / corpus_bf / dr_close_bf / corpus_close_bf
  are in SD_CORPORA). dr_bf, host, 128-entry chunks: fused joins 1,779 -> 14,387 of 14,996.
- Checks: host sdtest_ta on 11 corpora (8-entry chunks) and the same loop with 128-entry chunks: 0 differing (TA
  entries, call sequence, registers, memory, counters); ta_iv_eq 0 differing. sdviewta (flycast, game FPSCR, 128-entry
  chunks): output hash dr d6959ea7, dr_bf 04232ca2, equal before / after; asm == C, sd-off 0.
- Measured (sdviewta, SDCHK on, ns/v off / C / asm): dr_bf 7032 / 5734 / 5257 -> 6692 / 5446 / 4968; dr (no ADC)
  6363 / 5055 / 4588 -> 6333 / 5075 / 4608. Real gs_pvr.c: see the next section. Not run: in-game DR.

### TA output stage: lazy unsent prefix, all-ADC packets, census fast path (2026-12-20, ws-ta; exact)
- Unsent prefix (`k->pfx`, pre == 2: the packet's last vertex is ADC): only `gs_pvr_vu_end` reads it, and a packet
  joining a strip batch is rarely the batch's last. `ta_conv(.., lazy)` for packets that leave the batch open
  (`ta_conv_fb`: ta_run / ta_iv_run / ta_iv_fuse_adc on fb_k) keeps the two records (`fb_pv`, 16 words) instead of two
  C conversions; `fb_end` converts them when that packet still is the last (fb_pfx && pre == 2), with fb_k's
  constants (fixed per batch) in the caller's FPSCR, as the packet was converted. `dc_vu1n_ta_conv` (public, local k,
  end at once) stays eager.
- A packet with ndraw 0 (every vertex from 2 on ADC; dr_bf: 76 % of the ADC packets) skips the colour-table check and
  the run loop. `bf_note` is inline for the same program as the last packet (`bf_note_prog` otherwise).
- tests/vu1/ta_stub.c hashes the prefix entries (words 1-7, what gs_pvr.c copies) at end when pre == 2, so the call
  sequence hash covers them (sdviewta hashes changed: dr_bf 8ca59993, corpus_bf 6430dc2f; dr d6959ea7 has no pre 2).
- Checks: host sdtest_ta 11 corpora + ta_iv_eq; the previous tree's per-code path against this tree's SD path (8- and
  128-entry chunks, 4 modes, 11 corpora): 0 differing. sdviewta dr_bf / corpus_bf / dr: hash equal before / after,
  asm == C, sd-off 0. Real gs_pvr.c, meshview_0d (MV_TACMP, game FPSCR): corpus 114 x 2 meshes, 67,762 entries, 0
  differing words, zfit / VU1 state equal; with corpus_bf linked as the corpus 54,292 entries and the same result on
  the tree before ws-ta, after the fused ADC join and after this item.
- meshview corpus_bf, real gs_pvr.c (before ws-ta as well): mesh 40 (entry count) and mesh 85 (word 0 of the last
  entry) differ from the GS parser. Cause: `post_drop`'s all-ADC drop (i12 above; cull_bf 2 / 1 on those meshes: both
  of mesh 40's packets, mesh 85's last). The parser, given such a packet, still (a) puts the list header in when the
  state is clean and the header is not in the segment (mesh 40: a header with no vertex) and (b) closes the open
  strip at the tag (prim_reset: EOL on mesh 85's last entry). The dropped packet does neither. Neither is visible:
  an empty header draws nothing, and the open strip gets its EOL at the next tag (parser prim_reset, `gs_pvr_vu_next`
  / `fuse_done`, begin's PRIM write) or at the flush (`strip_end`). Also not updated by a dropped packet: the GS
  registers of its last vertex (ST / Q, RGBA, FOG), read only by a later primitive that sends no RGBAQ / ST of its own.
- Measured (sdviewta, ns/v off / C / asm): dr_bf 6706 / 5432 / 4952 -> 6576 / 5378 / 4824; corpus_bf 3379 / 3070 /
  2689 -> 3299 / 3049 / 2662; dr 6344 / 5057 / 4589 -> 6305 / 5095 / 4553. Unrelated code moves shift these by up to
  ~60 ns/v on flycast (a neutral edit measured +79), so smaller steps are not resolved by the whole-corpus number.
- Tried, not kept: one converter call per packet over a run list (`vu1n_ta_ivr_*`, exact): dr_bf 4968 -> 4973,
  corpus_bf 2689 -> 2693. Two or more runs: 10 % of dr_bf's ADC packets, 62 % of corpus_bf's; within the noise above on both.

### TA output stage: scan in the converter loop, TA-stage bench (2026-12-20, ws-ta; exact, SH-4 only)
- Cost model (flycast, MMU on as in the game): a memory operation is 5 cycles, anything else about 1. A converter
  call is ~40 memory operations of register saves and constants (~1 us), a vertex ~15 (0.55 us); per packet the
  glue (frames, fb_keep's 24, the scan's 3 loads per vertex) weighs as much as the conversion.
- `vu1n_ta_ivf_s` (native_sh4.s, VU1N_TAIV fold): the STQ converter with the packet scan in its loop (min C word =
  A minimum, Q extremes as integer compares of positive floats with the Z words of their vertices, vertices with
  Q not > 0 counted out of line by FCMP) and an exit at the first ADC vertex i >= 2. `ta_iv_fuse_fold`: joined
  packets whose vertex 2 is drawn (STQ, alut == c8): entries 0 .. i - 1 are the first strip run in place; the records
  after i are scanned in C, then fuse_done, the remaining runs (`ta_runs`) and the tail (`ta_conv_tail`). Other
  packets (vertex 2 ADC, constant alut, mode 0, no open batch) as before.
- tabench (tests/vu1/sdview.c, sdviewta_*: "SDVIEW: tabench"): the packets dc_vu1n_ta_iv gets (-DDC_VU1N_TA_CAP in
  sd.mk's native.o) recorded and replayed alone, ns per packet and the stub's hash. ta_stub.c: next / fuse_done hash
  the packet's Q / Z extremes; sd.mk builds the stub with 128-entry chunks (gs_pvr.c's).
- Checks: tabench and sdviewta output hashes equal before / after on dr, dr_bf, corpus_bf (tabench 0f993fdb /
  9bc2c66b / c779387b; output 4449aa97 / dd412628 / d453b517); a build comparing every folded packet's scan and
  entries with the C scan / ta_ivert: silent on the three corpora. Real gs_pvr.c meshview_0d: corpus 67,762 entries
  0 differing, zfit / VU1 equal; corpus_bf as before. Host: unchanged paths (sdtest_ta 11 corpora, ta_iv_eq).
- Measured (tabench ns/packet, stub included): dr 8754 -> 8592, dr_bf 9322 -> 8837, corpus_bf 17112 -> 16069.

### TA output stage: per-packet glue (2026-12-20, ws-ta; exact)
- `fb_keep_iv`: a compact packet's last vertex is kept as its record (8 words in fb_pv + 8; none when the prefix was
  kept) instead of 12 GIF words; `fb_end` builds the words gs_pvr_vu_end reads (`fb_rec_gif`) until gs_pvr.c takes the
  record itself. The converter choice (colour tables, mode) is asked once per batch (`dc_vu1n_fb_gen`), and the
  non-fused path with its local k is out of line (`ta_iv_slow`), so `dc_vu1n_ta_iv`'s fused path has a small frame.
- ta_stub.c hashes of a last vertex what gs_pvr.c reads (`seq_last`: ST / Q, RGBA bytes, FOG).
- Checks: host sdtest_ta 11 corpora (8- and 128-entry chunks; the per-code path keeps GIF words, the SD path records),
  ta_iv_eq; tabench / sdviewta hashes equal before / after (dr ca971218 / 05aaa055, dr_bf 1ab20f98 / d871c621,
  corpus_bf cc28a616 / 93720474).
- Measured (tabench ns/packet): dr 8841 -> 8347, dr_bf 9068 -> 8721, corpus_bf 16299 -> 15960.
- `bf_join`: fused joins sum their census and the xgkick / ta_direct / ta_tris / ta_adc counts in `bfp` (one program)
  and `bf_flush` adds them at the batch's end, a program change or the VU1BF report; the VU1: counter line can lag by
  the open batch's joined packets. Same checks (the host counters compare included), hashes equal; tabench dr 8347 ->
  8248, dr_bf 8721 -> 8623, corpus_bf 15960 -> 15922.

### TA output stage on ws-gs's entries: end_iv, fgen, fuse2, dropped packets (2026-12-20, ws-ta; exact)
- `fb_end` ends a batch kept as a record through `gs_pvr_vu_end_iv` (`fb_rec_gif` is gone).
- `ta_fuse_d`: the fused join asks `gs_pvr_vu_fuse2` (need = n for the fold / one-piece strip, 1 when vertex 2 is ADC:
  strip runs grow the pool themselves). While `gs_pvr_vu_fgen` stands and the tag words are the last answered
  packet's, the call is skipped when the chunk itself holds fuse2's whole room (2 n + 16, not above the last answered
  one): d = k->d, the commit waits for the next call / grow / end.
- Dropped packets (`post_drop`, `lib_drop`, `dc_vu1n_sd_drop_iv`; `ta_drop`): with a strip batch open the packet joins
  as one without samples or entries (fuse2 + fuse_done, else `gs_pvr_vu_next`): EOL on the open strip, header, vertex
  count; its last two vertices are kept as the batch's unsent prefix and last vertex. Else `gs_pvr_vu_skip` (no
  strip history: pfx NULL). batch_k's lit / skinned drop runs pass 3 on the last two vertices for their colours.
  Not covered: `lib_cull` (dropped before pass 2: no vertex values exist) and the xy-out drops' entries themselves
  (the parser would emit them outside the drawn area).
- ta_stub.c: fuse2, fgen (moved by everything but fuse / fuse_done), end_iv, skip.
- Checks: host sdtest_ta 11 corpora, 8- and 128-entry chunks (the -w mode drops through both joins), ta_iv_eq;
  tabench / sdviewta hashes equal before / after. Real gs_pvr.c meshview_0d: corpus 67,762 entries, corpus_bf 54,294
  entries (2 more: the headers), both 0 differing words, 0 meshes differing: the mesh 40 / 85 differences are gone.
- Measured (tabench ns/packet): dr 8361 -> 7915, dr_bf 8730 -> 8176, corpus_bf 16033 -> 15875. Dropped packets cost
  a join each now (not in tabench: drops happen before dc_vu1n_ta_iv); in-game not measured.

### TA output stage: cost of dropped packets (2026-12-20, ws-ta)
- tabench drops (sdviewta "SDVIEW: tabench drops"): the stub's window narrowed on the right with a wide depth fit, so
  batches beyond that edge or all back-facing are dropped; dropped packets are recorded too (`dc_vu1n_ta_dcap`) and
  the stream is replayed with and without their joins. dr_bf: 3,914 of 7,783 packets dropped; dr: 1,191.
- Per dropped packet (stub's cost included; before 0858d61d a drop cost nothing here): 3534 ns (dr_bf) / 3778 ns (dr)
  as wired first. 45 % of the drops follow a drop of the same batch.
- A drop after a drop (same tag words, `gs_pvr_vu_fgen` unmoved, the batch's pre / fb_pfx still the drop's): no join,
  only the last two vertices are replaced (gs_pvr.c's vertex statistic misses those packets). The first drop's fuse2
  goes through `ta_fuse_d`. Now 2551 / 2723 ns per drop; dr_bf's 3,914 = 1,231 fused joins, 20 next joins, 906
  skips (no batch open or another tag), 1,757 after a drop.
- Checks: host sdtest_ta 11 corpora, ta_iv_eq; meshview_0d real gs_pvr.c corpus / corpus_bf 0 differing words (mesh
  40's two consecutive drops included). The stub's call-sequence hash changes with the coalescing (fewer joins);
  tabench without drops is unchanged (dr ca971218, dr_bf 1ab20f98).

### All-behind batches: no empty XGKICK (2026-12-20, ws-render; same TA entries)
- dc_sd.c `sd_behind` (every vertex behind the w plane, direct TA path on) no longer XGKICKs the library's empty packet
  (tag NLOOP 0), as `sd_near` already did not: the GS parser skips an NLOOP 0 tag before PRE / PRIM, so the kick only
  closed the open TA strip batch (gs_pvr_vu_end, then a gs_pvr_vu_begin instead of a join for the next packet) and
  ran the parser. The tag is still written to VU memory; registers as before. Not the same: the GIF stream (no empty
  packet), the begin / next / end call sequence and the xgkick counter.
- Checks: host sdtest_ta on 7 corpora (after a behind batch the TA pool + entry count, registers and memory are
  compared, as after a near-plane batch): equal, including corpus_turn / dr_close and the -w / -o / -r modes. sdviewta
  compares the TA pool (not the call sequence) against the per-code path: corpus_turn and dr 0 mismatches.
- Measured (sdviewta corpus_turn, ns/v asm): 1795 -> 1752. g169 DR: ~46 % of the prelit clipped batches are all-behind.
- Not done: a reject before the w pass. The VIF stream has no bounds; a bound cached per vertex-stream address needs a
  content check as expensive as the w pass (one dot product per vertex, ~5.5 vertices per DR batch), and mesh bounds
  live in the game's draw code (nncull), outside src/platform's VIF path.

### Shape P match memo (2026-12-20, ws-mem; exact)
- dc_vu1.c `sd_memo_p` / `sd_memo_fill` (in `sd_try`, ahead of `dc_sd_match_p`): two 32-byte entries, one per DBF state
  (64 bytes), each the six code words of the last fully matched batch in the game's layout (V4-8 colours, V2-16 uv, no
  NOP before the MSCNT; NUM cleared), topm, fmt and nmax (the largest n clear of the cached constants / memory end for
  that TOP). A batch hits when every word the matcher reads equals the entry's apart from NUM, the three UNPACKs carry
  the same n <= nmax and the MSCNT follows the uv payload inside the packet: the matcher's result is a function of
  those words, so the descriptor is the entry's with n. Misses (other layouts, shape L / S, NOPs, short packets) run
  the matcher as before and refill the entry.
- Checks: sdview / sdviewta with SDCHK (memo-or-matcher result vs `sd_match_c` per batch): dr 72,611 compared, corpus
  17,808, corpus_nc 14,083, 0 differing; output hashes unchanged (dr d6959ea7, corpus_nc 4111b28a); host sdtest /
  sdtest_ta on the 7 corpora pass (the host runs the memo too).
- Hit rate ("VU1SD memo:" line, dc_vu1_report): dr 70,045 / 72,611 (96.5 %); corpus_nc 2,086 / 14,083 (its batches are
  mostly shape L and V2-32 uv).
- Measured (sdviewta, local flycast, ns/v off / C / asm): dr 5916 / 4644 / 4177 -> 5866 / 4516 / 4049 (-0.70 us per
  batch at 5.5 vertices); corpus_nc 3311 / 3055 / 2731 -> 3401 / 3083 / 2759 (misses pay the compare). In-game: not measured.

### Shape S match memo (2026-12-20, ws-mem; exact)
- dc_vu1.c `sd_memo_s` / `sd_memo_s_fill`: as the shape P memo for the skinned programs' batches (STCYCL 4/4, NOP*,
  V4-32 2 + 3n -> TOP, NOP*, MSCNT): two 16-byte entries (per DBF state) with the NOP counts before the UNPACK and the
  MSCNT, the code without NUM, topm and the largest NUM clear of the cached constants; programs whose last match was
  shape S (`sd_sf`) try it before the P memo / matcher / `sd_match_s`. Both memos together: 96 bytes + 1 byte per program.
- Checks: SDCHK (memo result vs `sd_match_s` per hit) sdviewta corpus 0 differing, output hash d2698325 before and
  after; host sdtest / sdtest_ta pass; walkeq identical to the previous commit but the memo counter line.
- Measured (sdviewta corpus, 397 skinned batches a pass, ns/v off / C / asm): 3187 / 2929 / 2560 -> 3167 / 2904 / 2533
  (-2.3 us per skinned batch); hits 3,570 of 3,723. dr (no skinned batch) 4066 -> 4043.

### DMA walker: ref + DIRECT tags in one test (2026-12-20, ws-mem; exact)
- dc_ps2hw.c `dma_chain` (channel 1, TTE): a ref / refs tag with a count-only code + DIRECT / DIRECTHL n >= QWC > 0 in
  the normal state (the game's GS packets, 63 % of DR's tags) is taken at the top of the tag loop: counters, the
  packet to dc_gs_gif_stream in place, n - QWC owed. Every other tag as before (vif1_tag, dma_data).
- Checks: walkeq identical to the previous commit (host); tests/dma vifbench old vs new on SH-4: hash 84ab6fb0 and HW
  lines equal. Not in the chains: a ref DIRECT longer than its packet with TTE (the next tag's codes would land in
  the GIF data; same code path as before by construction: n - QWC owed).
- Measured (vifbench, flycast, stub consumers, 3,400-tag game mix): 2549 -> 2414 ns/tag best, 3608 -> 3474 mean.
- Tried on top, not kept: the fast tags' report counters summed per chain (eight read-modify-writes per tag in a stats
  build -> registers), vu1_ready tested once per chain, the DIRECT-owed store only when n != QWC. Exact (walkeq, vifbench
  hash / HW lines), but 2415 -> 2488 ns/tag: the extra live values cost more spills than the counters did.

### dc_vu1_vif1_run front loop: measured, not kept (2026-12-20, ws-mem)
- Tried: NOPs and stream-direct batches in a small loop of their own (`vif1_front`: tail peek, sd_try, counters summed,
  the snooped CL / WL of the last batch), every other code in the general loop (`vif1_gen`, a declined STCYCL 4/4 not
  attempted twice). Exact both ways (host sdtest / sdtest_ta / sdtest_batch, walkeq identical on host and SH-4, sdviewta
  hashes d6959ea7 / d2698325).
- Variant 1 (the front is the entry and calls the general loop): sdviewta dr asm 4043 -> 4001 ns/v, corpus 2533 -> 2512;
  walkbench dr 215.5 / 214.6 -> 220.4 / 221.9 ms per round (spans that are not batches pay a second frame).
- Variant 2 (entry = an assembly jump on the first code word to either loop, arguments in place): dr 4082, corpus 2522,
  walkbench 219.4 / 218.5. Between builds the same code moves by ~40 ns/v (dr asm 4043 / 4049 / 4066 for the same loop),
  so neither variant is a measurable gain and the dense chains get slower. The per-batch cost left in this function
  is the sd_try call and its memo compare, not the loop around it.

### Constant uploads in dc_vu1_vif1_run: measured, not kept (2026-12-20, ws-mem)
- Unchanged uploads skipped: a V4-32 UNPACK over the cached constants whose qwords already hold the same words left
  unwritten and dc_vu1_kgen not bumped. Exact (host sdtest / sdtest_ta / sdtest_batch, walkeq, sdviewta hashes), and
  99.6 % of those uploads are unchanged in the corpora (dr 10,224 of 10,260), but no gain: sdviewta dr asm 4043 -> 4056
  ns/v, corpus 2533 -> 2587, walkbench dr 215.0 -> 217.8 ms per round. The compare costs what the copy costs, and a
  kgen bump is cheap for the kernels (their constant checks already compare).
- qcopy without the FPSCR.SZ switch for uploads under 8 qwords (integer loop): dr 4047, corpus 2535, walkbench 215.1:
  no difference.
- Not tried: MOVCA.L / PREF block copies (no cache model in flycast: a hardware-only measurement).

### sd_try hit path and the per-batch calls of sd_prelit (2026-12-20, ws-mem; exact)
- Cycle model: tests/vu1/fcost.py over the P memo hit path of `sd_try` (handler excluded): 322 cycles, 262
  instructions, 13 blocks -> 291 cycles, 8 blocks: `sd_memo_p` one branch (a short packet and the second stage after a
  failed first one read a block of zeros), `sd_run` one branch before the handler (pending tail | FPSCR not the VU
  mode) and one after (declined | FPSCR to restore), the shape S hint looked at only after a P memo miss. Still C: the
  rest is instruction count (299, with spills), which only an assembly version would cut.
- dc_sd.c: `dc_vu1n_sd_guess` / `dc_vu1n_sd_offc` / `dc_vu1n_sd_done` inline (`sd_guess` / `sd_offc` / `sd_done`, the
  same statements on dc_vu1_native.c's variables through three aliases there): 77 model cycles in the callees per
  taken batch plus their call blocks.
- Checks: host sdtest / sdtest_ta (7 corpora), nntest, SDCHK 0 differing (dr 88,747, corpus 21,766, corpus_nc 17,213),
  walkeq identical but the memo counter line (shape S programs now count a P memo miss first); sdviewta hashes equal to
  the tree before both changes: dr 05aaa055, corpus 3676f8f6, corpus_nc 63b5b7a5, corpus_turn af814e9d.
- Measured (sdviewta asm ns/v, before -> sd_try -> both): dr 3845 -> 3796 -> 3736 (-0.60 us per batch); corpus 2264 ->
  2243, corpus_nc 2511 -> 2497, corpus_turn 1781 -> 1754 (both changes).

### sd_c7a466da: where its time is, and a behind-loop variant not kept (2026-12-20, ws-mem)
- b190p per-PC samples of sd_c7a466da (214 in the 10 s window, sd_prelit inlined; attribution is one block late): the w
  pass of every vertex 26 %, the all-behind test and near-plane decisions on those w 13 %, the entry (counters, shape
  checks, guesses, VF16 select, sk generation, guard-band constants) about 30 %, the rest spread over the tag copy, the
  pass-2 argument block, the decision code and the tail. The per-batch calls (guess / offc / done) are inline since
  dec045be; what dominates is per-vertex arithmetic done twice for a drawn batch (w here, then the pass's own clip w).
- Tried: the all-behind test two vertices per iteration without the per-vertex branch (same predicate on the same
  values). Exact (sdtest / sdtest_ta, nntest, sdviewta hashes) and no gain: dr 3736 -> 3730 ns/v, corpus_turn 1754 ->
  1752. Not kept.
- Not done: one pass that computes w and the clip-space values once and writes the packet only when every w is inside
  (the w pass folded into dc_sd_p2_*): that is the kernels' assembly, outside this workstream's files.
- Done since (next entry): the w test inside dc_sd_p2_PIv / Pv.

### The w pass inside the compact prelit pass (2026-12-20, ws-mem; exact)
- dc_sd_p2_PIv / Pv (sd_sh4.s SD_P2V iv 1) return `every w inside`: X(k) multiplies its clip.w by K[28] and ANDs
  (K[33] < w) & (w < K[34]) into r11 (FCMP/GT + MOVT, no branch; the three constants loaded beside the transform's FE
  instructions; b2's bits through a stack slot to free r11).  Same product of the same clip.w and the same strict
  compares as sd_prelit's C w pass, so the decision is the C one.  Vertex 0 outside: return before anything is stored
  (one branch shared with the |w| < FMIN test).  dc_sd_p2_PI / P (GIF vertices): unchanged instructions.
- sd_prelit: a batch that would be compact if every w is inside (ivc: relaxed, not library mode, USN colour, strip tag
  with NLOOP n, no cached constant under the packet; not F_GEN) runs that pass first into sd_iv (scratch).  1: tag
  copy, h[] taken, straight to the decision: no C w pass, wa[] not needed.  0: nothing is kept and the batch goes
  through the unchanged C path (w pass -> wa[], all-behind test, sd_near with that wa[], the GIF pass).  Batches after
  a library one come with the library guess (gm = 2: not ivc), so runs of behind batches do not pay for the attempt
  (corpus_turn: 9,248 behind batches, 70 compact).
- Checks: kdiff sw (tests/vu1/kdiff_sw.c, new): 12000 batches (wide / random windows, a bound equal to one vertex's
  w, w = +-0, |w| < FMIN, infinite / NaN / huge positions): flag == the C w pass, vertex 0 outside -> out and the
  argument block untouched, every w inside -> packet and h[] == 58267bf1's kernel, else nothing beyond the n records
  written; 0 mismatching.  kdiff sp2 12000, 0 mismatching (MMU on).  sdviewta dr 05aaa055, corpus 3676f8f6, corpus_nc
  63b5b7a5, corpus_turn af814e9d (unchanged), asm == C 0, sd-off 0; host sdtest / sdtest_ta (7 corpora), walkeq
  identical.
- Measured (flycast, MMU on): the loop block 99 -> 104 cycles per vertex (fcost), kernel 507 -> 532 ns per vertex; the
  C w pass it replaces 97 ns per vertex + ~450 per batch.  sdviewta asm ns/v: dr 3736 -> 3522, corpus 2243 -> 2135,
  corpus_nc 2497 -> 2490 (other path), corpus_turn 1754 -> 1758.  Not measured: the game (DR PROF), hardware.
- Not covered: F_GEN batches and library-guess batches (gm = 2) keep the C w pass; so do GIF-packet batches (the pass
  would write VU memory before the decision).

### DMA walker: the state asked where it changes (hw-onepath2, 2026-12-25; exact)
`dma_chain1` took about 75 instructions for a ref tag before its consumer. "Nothing owed" is asked after the consumers that can leave something (a DIRECT longer than its packet, `vif_stream`, `tag1_slow`), VU1 set up
once at the start, DIRECT first, a native mesh packet straight to `dc_nnmesh_run`; -Os, 0x32C bytes in a slot of 0x3A0. `tests/dma/walk_eq.c` on corpus, dr_n3 and dr_nc: 63 lines identical to ab2626a68's walker
(no upload calls and no native mesh packets in it).
Since hw-hdr (2026-12-28) the walk goes by rows: `row_read` decodes up to 12 simple tags, `row_run` hands them to their consumers in the same order; any other tag ends the row and goes through `tag1_slow`.
A tag form is added in both: `R_x` in `row_read`, its call in `row_run`, and its form behind a first code with an effect in `tag1_slow`.

### Chain-level VIF1 entry: measured, not kept; walker tests and the native-mesh hooks (2026-12-20, ws-mem)
- Tests: `make -f tests/vu1/sd.mk walkeq [WALK_REF=<commit>]` (host, tests/dma/walk_eq.c): the work tree's dc_ps2hw.c +
  dc_vu1.c + kernels + dc_sd.c against another commit's, the 7 corpora as random-form source chains through dc_hw_w32
  (ref / refs / cnt / call-ret / next / refe / end, count-only tag codes, ref NOP + DIRECT packets, streams cut at code
  boundaries, a quarter TTE-less with payloads split at any qword, a dense game-shaped round) plus vifbench's synthetic
  chain and edge chains (tag IRQ with / without TIE, calls three deep, ret on an empty stack); TADR, CHCR, VU1 state,
  every GIF qword and the HW / VU1 / VU1SD lines must be identical. `walkbench`: the same on SH-4 (flycast) with the dr
  corpus as dense chains (~14,000 tags and ~7,700 batches a round), the two ELFs' lines equal, plus the time inside
  the kicks. Not covered by the chains: scratchpad addresses, CHCR.ASP != 0 at the start.
- Tried: `dc_vu1_vif1_chain`, the channel-1 tag walk moved into dc_vu1.c with dc_vu1_vif1_run's body inlined (one call
  per kick). Exact (walkeq identical on host and SH-4; 5 mutants of the walk caught: call stack, TIE, ret TADR, DIRECT
  owed, refs address), but slower: walkbench dr rounds 1 / 2 213.3 / 214.9 ms -> 221.5 / 220.5 ms with the run inlined
  (GCC 15 spills the merged loop's state), 214.3 / 215.8 ms with the run out of line (no gain: the per-packet call is
  not where the time goes). Not committed; the walker stays in dc_ps2hw.c.
- Native mesh path hooks: now "Native mesh packets" below (the registry and its hooks A-D are gone).
### Mesh-set cull at the NN draw loops (2026-12-20, ws-render; src/platform/dc_meshcull.c)
- Where: rigid sub-objects are drawn mesh set by mesh set in func_00523640 (matrix palette; func_005239A0),
  func_005327C0 (one matrix; func_00532A40) and func_00532C40 (one matrix; func_00532F30 = CStageChip via
  func_000D9580 with flags 0x60). Each iteration calls the per-mesh reset func_00523900 / func_0052BEB0 (node status,
  sub-object flags); non-zero = node hidden, the mesh set is skipped before material setup. The game's own mesh-set
  cull (func_0052C270 -> 0x516560 -> 0x5160C0) exists only in 0x532C40 and only under draw flag 0x10, which the stage
  does not pass (and which also changes the program selection: the dropped "nncull flag-0x10" trial).
- What: `--wrap` of the three loops (context: object, sub-object, matrix) and the two resets. A mesh set whose sphere
  {centre, radius} x its matrix is wholly outside the frustum gets the original reset with status | 1. Test =
  func_005160C0's 0x10 case, natively: near / far (D_0089C794 / D_0089C790 and the projection's own, the wider range;
  far carries DC_GFX_FAR_SCALE) and the four side planes of func_00528C40, recomputed from the projection matrix
  D_0089C6E0 the draw multiplies with, the view centre and the clip rectangle (cached on those 24 words, compared
  per mesh set). Radius x Gershgorin bound of the matrix stretch x 1.02 + 1e-4 (|x| + |y| + |z|).
- Fallback to the uncut original: see the file header (projection form, orthographic, radius, primitive lists, repeat
  pass, state mismatch). Skinned 0x5233A0 / 0x52C2E0: "Skinned cull" below.
- Since hw-prep (2026-12-24) the four rigid loops 0x523640 / 0x5327C0 / 0x532C40 / 0x52C660 are native as a whole (`mc_next`: hidden and
  culled sets, one sphere test each, nothing written; `mc_draw`: a drawn set), the loop starts at the set the whole-object test stopped at, the
  camera words are compared once per loop, the wraps of 0x523900 / 0x52BEB0 and the census (`mc_census`, `mc_count`) are gone, and the instanced
  cull (0x533680 / 0x533220, below) is in GAME_WRAPS for the first time.
- Box (hw-box, 2026-12-27): a set whose sphere crosses a plane with the centre outside it is then asked by its box (`mc_box`: half sizes along the model's
  axes about the sphere's centre, near and side planes). The converter (sno-nm1-v16, `box_word`) stores them in the rigid vertex list's word + 0x10,
  the palette pointer of skinned lists, 0 and not relocated in every rigid one; without the word (0) nothing changes. No cost for a set with its
  centre inside. The recorded spheres are as small as they can be (median 0.994 of the smallest possible, 4 stages), so tighter ones gain nothing.
  Found in RAM images of play (ad0f411641a379bda): Dragon Road 1-3 more sets of 99-137, 0x06 0-3 early and 6 of 117 late (1.7 % of the vertices; the vertices
  themselves: 11 sets). Half sizes along the diagonals too: at most 2 sets more, not taken. Random camera directions (offline; DR, EGB, EUC, SEA): 9-14 % of the kept sets. Worth about 0.1 ms a set (estimate). Not measured in a game run.
- Hidden lists (hw-hid, 2026-12-27; src/platform/dc_hidden.c): course meshes that are behind other course from every place in the camera's cell of 5 units, in
  every direction, worked out once a stage from the disc's data (assets/tools/sno/hidden.py -> assets/hidden/MD5.hid), put behind the clip boxes in
  clip_cube.wcb by hidden_plugin.py, so the game loads and frees them with the stage.  `cd_draw` asks first of all (`dc_hid_part`: a part hidden whole is
  treated like one outside the view), `mc_walk` / `mc_next` test one bit a set before any arithmetic.  A list counts only while every part it uses as a
  hider is on (clip boxes, scripts, the pager); no record, another stage's names, a place off the route: nothing is hidden.  Animated parts, parts on a
  path and the sky are neither hiders nor hidden.  The record's eyes: corners, middles and random places of its cells, then 600 others; a record
  in which they still see 2 pixels or more is left out.  At exact places of play 24-54 of 44-83 meshes in view are hidden (3.8-10.4 ms, estimated from the
  vertices), over a whole cell about half of that.  Test: tests/asm_c/test_hidden.sh (th-hidden), 10 controls.  Not measured on the console.
- Rings behind course (hw-hidring, 2026-12-28; `dc_hid_ring` in src/platform/dc_hidden.c): the rings of the stage's set files that no camera place in the 5-unit
  cell sees, worked out like the hidden lists (assets/tools/sno/hidden_rings.py -> assets/hidden/MD5.rng, one bit a ring) and put behind their table; both together
  at most 8 KB.  Asked in the ring's draw 0x41D8B0 before its matrix.  A ring is known by its place (0.125 units), so one that was collected, dropped, is drawn to
  the player or belongs to a mission is always drawn.  Same condition as above: every hider is on, asked before the first part of the picture changes its switch.
  Only cells with a recorded camera place in them or right beside them hold rings (CAMS, NEARCAM=5); without camera logs a stage gets no ring table.
  Price of a drawn ring 0.124 ms (0x4E, trace; estimate about 0.085 with the row loop).  Rings hidden at logged cameras: see the tables' check
  (`hidden_rings.py check`).  Not measured in a game run.  Host tests: test_hidden, test_rings.
- Checks: tests/asm_c/test_meshcull.sh (th-meshcull): 400,000 cameras / matrices / spheres against an exact double
  frustum (fovy 10..170 deg, inset and oversize rectangles, shear), culled => original 0x516560 == 0x10, outside by
  the margin => culled; 60,000 loop runs, wrapped == original with the culled nodes hidden (call logs, globals pages,
  v0); 21 negative controls. tests/asm_c/meshcull_bounds.py: all 37,797 rigid mesh sets of the disc's 8,362 models
  contain their vertices. kos-cc -Wall -Werror -Wextra, no libcalls (FSQRT inline), disassembly read.
- Whole object (same file, `mc_object_skipped`): `--wrap` of the one-matrix object draws func_00532A40 / func_00532F30.
  When every mesh set their walk would reach (type mask, rigid sub-objects) is hidden by node status or culled, the
  draw is not called: no begin / end list entries (0x5371C0 PRMODECONT packet, 0x523B80), no light matrix / MVP upload,
  no per-set tests. The node status pass 0x5325B0 before it stays (0x5165D0 writes globals). Called unchanged with
  flags & 0x1101, a pending repeat pass, primitive-list sets, no camera. Host: 60,000 object runs (skipped => the
  original reaches no material setup or draw; else wrapped == original, logs / globals / v0), 7 more negative controls
  (30 in all). `meshcull:` line: `one-matrix object draws N, skipped whole M`.
  Makefile (lead): `GAME_WRAPS += func_00532A40 func_00532F30` (inert without it).
- Makefile (lead): `GAME_WRAPS += func_00523640 func_005327C0 func_00532C40 func_00523900 func_0052BEB0`; without it
  the file links and is inert (weak `__real_*`). PROF windows print `meshcull:` (tested / near / far / side).
- b193p DR (lead's PROF run): 12,342 mesh sets tested, culled 965 near, 0 far, 1,550 side (20 %).
  Kept: loop 2 (0x532C40) flags 0xA 6,494 sets / 2,205,393 qw; loop 1 flags 0xA 1,357 / 209,802, 0x9 114 / 15,314,
  0x5 1,862 / 116,888: prelit 0xA is 95 % of the kept quadwords. 0 far culls: the far test fires on host (13,006 of
  400,000 cases) and takes the larger of the cull far word and the projection's far; the `meshcull: last camera` line
  (near, far used, cull far word, projection far) shows at the next PROF run which far DR draws with.
- The census only sees the three wrapped loops, so it cannot say what 0x52CA90 (0x52C2E0 / 0x52C660) and the instanced
  0x5339B0 carry. Counting wraps of func_005239A0 / func_0052CA90 / func_005339B0 (calls, mesh sets of their objects;
  `meshcull: other object draws` line; `GAME_WRAPS += func_005239A0 func_0052CA90 func_005339B0`, inert without)
  decide it at the next PROF run.
- b194p DR (cumulative at the last window): 58,465 tested, culled 3,378 near, 0 far, 1,144 side; one-matrix object
  draws 8,174, skipped whole 5,588. Kept: loop 2 flags 0xA 32,079 sets / 10.84 M qw; loop 1 0xA 7,380 / 0.97 M, 0x9
  1,011 / 0.14 M, 0x5 13,473 / 0.84 M. Other object draws: 0x5239A0 4,242 calls / 27,228 sets of their objects,
  0x52CA90 1,598 / 2,866, 0x5339B0 261 / 261.
  - 0x5239A0 is not without a cull: its rigid sub-objects go through 0x523640, which is loop 1 above (21,864 kept
    sets). What it draws uncut is its skinned sub-objects (0x5233A0). Those cannot take this cull: a skinned set's
    sphere holds its vertices in the bind pose only (checked on the disc), and animated vertices follow several
    bones, so no one matrix carries the sphere. The report now splits the counts (sets in skinned sub-objects).
    Exact route (lead, not built): a skinned vertex is a convex combination of its bind-pose position under each
    influencing palette matrix, so a set whose bind-pose sphere lies outside the SAME frustum plane under every such
    matrix is outside it. Bones = the vertex list's palette index list {nmtx, mtxpal}. To check first: weights
    non-negative with sum 1 in the packets, and that the sphere is in the space the palette matrices map from.
    Disc check (tests/asm_c/meshcull_skin.py, all models): 1,908 skinned sets (vertex flags 0x11 2-bone 737, 0x31
    1-bone 1,156, 0x12 10, 0x32 5), 798,227 vertices. Weights: the 2-bone blend is A * (1 - w) + B * w with w =
    pos.w; all 576,692 lie in [0.0011, 1.0], none outside [0, 1]: convex. Sphere: every packet position lies inside
    its mesh set's sphere (0 outside), so sphere and positions share the space the uploaded bone matrices transform.
    Both open checks closed (round 3):
    (a) bone references: the programs read a bone's rows at VU qword 0x180 + ref (dc_vu1_native.c: 2-bone A = uv
    word 3, B = uv word 2; 1-bone pos.w as an integer). meshcull_skin.py, all 8,362 models: 1,374,919 references
    (flags 0x11 1,150,404, 0x31 220,626, 0x12 2,980, 0x32 909), every one a multiple of 4 below 4 x nmtx; nmtx 1..28
    (0x180 + 4 x 28 = 0x1F0, the material block); no palette index at or beyond the object's palette size (obj + 0x34).
    (b) bone upload: it is func_00522E50 (palette, mtxpal, nmtx), called first thing by the leaves func_00522F20
    (0x5233A0) and func_0052CD10 (0x52C2E0): one UNPACK V4-32 of 4 x nmtx qwords to 0x180, qwords 4 i .. 4 i + 3 =
    palette[mtxpal[i]] (read). func_0052F570 is NOT that: it is the leaf for primitive-list vertex lists (type &
    0xFF0000) and uploads the whole palette (obj + 0x34 matrices, 0x52F290 above 28); those sets are not culled.
    Both loops upload the projection D_0089C6E0 as the MVP (0x536A60 slot 1 -> 0x1FC) before the first set, so the
    bones map to view space as the rigid matrices do.
    Formats 0x12 / 0x32 (15 sets): key bit 0x1000 instead of 0x800, i.e. programs other than 51e3322a / 3c86d23c, not
    read: excluded (the original draws them).
- Skinned cull (round 3, dc_meshcull.c "skinned mesh sets"; `GAME_WRAPS += func_005233A0 func_0052C2E0 func_00522D50
  func_00522D90`, inert without):
  - Not at the reset. The render state is only final after the material setup (D_0089C934 |= D_0089C938), and state
    0x10000 selects the silhouette programs, which push vertices along the light direction: outside the bones' hull.
    (That pass is not built since hw-sil2, but the test costs nothing and keeps the cull right without that rule.)
  - At the return of the material setup instead (func_00522D50 in 0x5233A0, func_00522D90 in 0x52C2E0): its result 0
    is the game's own "skip this mesh set" path. For a culled set the wrap does the light matrix reload the loop
    would do next (D_0089C698: 0x523300 / 0x52BAA0) and returns 0, so the iteration runs complete except for the
    leaf: no bone upload, program select, MSCAL 0, packet REF. The leaf writes nothing a later draw reads (bones are
    uploaded per leaf; the key cache D_0089C954 keeps naming the program loaded).
  - Culled only with: loop state matching (object, sub-object type 0x200, index, node, vertex-list entry
    D_0089C890), no repeat pass, no primitive list, vertex flags exactly 0x11 / 0x31, render state D_0089C934 |
    D_0089C938 == 0 and no 0x2000 (D_0089C900 && D_0089C940): key 0x820 / 0x860, no environment matrix upload; in
    0x52C2E0 also D_0089C924 & 0xFE == 0 (0x52CD10's other programs / 0x529FC0). Anything else: the original result.
  - Since hw-skcull (2026-12-27) also with render state 1 and 3 (a second layer over the same positions) and, with one bone, 0x10 (environment
    map). There the loop would still do D_0089C934 |= D_0089C938 and upload the environment matrix (0x536A60, slot 3 or 2) before the leaf: the wrap
    does both, so the result is the original's without the leaf for these states too. th-meshcull compares it: 1,889 / 1,853 / 960 sets culled.
  - Test `dc_meshcull_skin_test`: the rigid sphere test per bone palette[mtxpal[i]], i < nmtx, as a plane mask; cull
    when one plane has the sphere outside under EVERY bone. Radius x Gershgorin stretch bound per bone (>= the largest
    axis scale) x 1.02 + 1e-4 L1. Kept: nmtx outside 1..28, palette index >= obj + 0x34, any non-finite value.
  - th-meshcull: E. 300,000 cases of 1-6 bones against an exact double frustum: culled => one half-space with every
    bone's ellipsoid outside (44,127 side / 11,343 near / 6,781 far), 373,506 blended points of culled sets all
    outside; outside by the margin => culled (41,890); 50,115 cases with one bone inside, 55,889 with a bone cutting
    the plane, 55,416 with every bone outside but no common plane: none culled. F. 60,000 runs of the translated
    0x5233A0 / 0x52C2E0 with the real resets and the real leaves 0x522F20 / 0x52CD10: wrapped == original with the
    leaf call suppressed for the culled sets (30,397; call logs, globals pages with D_0089C954, v0); eligibility is
    decided in the harness from the live loop state. 19 more negative controls (53 in all).
  - `meshcull: skinned mesh sets N after material setup: T tested, culled ...; not tested: render state, format, ...`.
  - In game (Deck build rsk1 PROF=1 of this tree, DR pad run rsk1dr, rc 0, 0 `GAME: MISSING`, cumulative at the last
    window): 1,591 skinned sets after material setup, 1,253 tested, 32 culled (all side, 2.6 %), 338 not tested for
    their render state, 0 format / mismatch / repeat. DR's skinned sets are mostly Sonic, who is on screen: the gain
    there is small; the cull pays where characters stand off screen (hubs, crowds: not measured). One in-stage frame
    viewed (field 7200): Sonic complete, nothing missing. Rigid counters in the same run: 14,573 tested, 978 near /
    1,143 side.
  - Far: the far used was 6000.0 = the cull far word D_0089C790 (func_005290F0, x DC_GFX_FAR_SCALE). "projection far
    0.0" in that line was the last camera BUILT, not necessarily the one drawn with, and it only means the z row of
    D_0089C6E0 was not func_00521160's (checked: the translated 0x521160 gives m10 = -n / (f - n), m14 = -f n /
    (f - n) as assumed; near 0.3 far 6000 -> -5.00025e-05, -0.300015). The far test then uses the cull far word alone.
    The line is now `last usable camera` with m10 / m14 and the depth the kept sets reach (largest centre depth and
    largest nearest-point depth), which says how close DR's drawn sets come to the far plane.
- Prepared for 0x52CA90: its rigid loop func_0052C660 (palette, reset 0x52BEB0, same loop state) is wrapped like
  0x523640 (`GAME_WRAPS += func_0052C660`, inert without; th-meshcull runs it with the other three loops, wrapped ==
  original with the culled nodes hidden). Its skinned loop 0x52C2E0 stays.
- Prepared for the instanced 0x5339B0: func_00533680 (obj, subobj, matrices, status lists, count, mode) draws each
  mesh set once per instance; per instance it stores the matrix in D_0089C898 and calls func_00533220 (status), whose
  non-zero result skips that instance of the set. Wraps of 0x533680 (context, kind 3) and 0x533220: the mesh set's
  sphere through the instance's matrix; a culled (mesh set, instance) pair gets 0x533220 with status | 1 (returns 1,
  writes nothing). The per-set reset 0x523900 (result unread there) passes through. `GAME_WRAPS += func_00533680
  func_00533220`, inert without. th-meshcull: 40,000 instanced runs (matrices in a row / pointer list with NULLs,
  with and without status lists), wrapped == original with bit 0 set in the instance's status list for the culled
  pairs (logs, globals, v0); 4 more negative controls (34 in all).
- Census for a native NN draw path (dc_meshcull.c `mc_census`): the mesh sets the three loops keep, per class (loop,
  vertex-list type, vertex-list flags, first VIF word), with their packet quadwords; `meshcull: kept class ...` lines
  in PROF windows. Disc data (all stg* models, 29,785 mesh sets, 10.2 M qw): rigid with vertex flags 0xA (prelit
  V3-32 / V4-8 / V2-32 streams) = 28,217 sets, 94.2 % of the quadwords; rigid 0x6 2.3 %; skinned 0x11 / 0x31 3.5 %. Every packet starts with STCYCL 4/4, so the flags word is the class key.

### Draw distance of the course and its scenery (hw-drawdist; src/platform/dc_nncull.c NC_DIST_A / _B)
- Rule: a model drawn by a CStageChip is drawn while the nearest point of its sphere is closer to the eye than 200 units +
  2 radii, in a straight line. One rule for every stage. It is an extra "outside" answer of the game's own sphere test
  (0x5160C0, called by 0x5169E0 / 0x516B50): a cut model is not set up at all, and it is drawn whole or not at all. The first
  version (2026-12-22) decided per mesh set by view depth; it left half models (roofs without walls) and changed when the
  camera turned. Draw only: activation, collision and logic as before.
- CStageChip (vptr 0x0084B070; dc_gfx_policy.c sets dc_nncull_chip around its displayer draw) owns course, terrain, scenery,
  sky and water. Rings, springs, dash panels, goal ring, hub gates, enemies and characters have their own classes: next section.
  Grind rails have no class: they are parts of 28 course models (radius 36-602), so they are in the rule and come into view
  at least 272 units ahead, about 3.5 s at boost speed (77 units/s), 7 s at a run. Sky models (radius 1,000 and more): always in.
- A longer lens than the play camera's (cutscenes) sees farther by the same factor; the boost's wider one does not count.
  No fog hides the edge: the course is drawn with fog off.
- No hysteresis. Dragon Road, 693 updates in a row: 10 state changes, all at a camera jump (countdown, respawn) or a model
  coming in once as it is approached (3 in play); none leaves and comes back. By view depth the same rule changes 16 times.
  Cool Edge: none at all. At 200 + 1 r one Cool Edge model (radius 209) goes out and comes back 2 updates later: that value
  would need a hysteresis band.
- Pop-in can be seen: the 3 Dragon Road models that come in during play do so with a bounding sphere of about 90 px radius (two, model radius 126,
  at 578 units) and 120 px (radius 371, at 1313 units) on the 640 x 480 picture; the model is smaller than its sphere.
- Share of the drawn mesh vertices cut (offline, from per-draw dumps):

  | stage | 200 + 2 r | 200 + 1 r | 100 + 1 r | per mesh set by depth: 200 + 2 r / 100 + 1 r |
  |---|---|---|---|---|
  | Dragon Road | 18.5 % | 29.1 % | 29.6 % | 23.5 / 42.7 % |
  | Windmill Isle | 1.9 % | 3.3 % | 5.8 % | 4.4 / 11.4 % |
  | Cool Edge | 0 | 5.7 % | 8.5 % | 7.2 / 15.0 % |
  | Arid Sands | 0 | 0 | 0 | 0 / 1.1 % |
  | boss 0x16 | 2.8 % | 6.5 % | 9.6 % | - |

  Rooftop Run and night 0x3C draw nothing past 250 units: no draw distance helps them.
- ms per game update (cache simulator, busy time, frame skip off, one ELF with the numbers poked, renderer of hw-b14 d22e2b169; same
  update and same random state in every pair; scenes over 9,000 (Dragon Road) or 5,000 TA vertices; medians of the pairs):

  | stage | pairs | none | 200 + 2 r | 200 + 1 r | 100 + 1 r |
  |---|---|---|---|---|---|
  | Dragon Road, TA vertices | 486 | 15,984 | 13,208 | 12,083 | 11,986 |
  | Dragon Road, ms | | 194.2 | 174.8 (-18.9 +-0.3) | 164.3 (-22.8 +-0.8) | 165.0 (-23.8 +-0.6) |
  | Windmill Isle, TA vertices | 265 | 15,283 | 14,331 | 13,574 | 12,747 |
  | Windmill Isle, ms | | 151.9 | 147.1 (-3.7 +-0.6) | 141.6 (-9.6 +-0.5) | 137.6 (-13.1 +-1.2) |

  (Per mesh set, on the renderer before hw-direct: -28.1 and -9.6 at 200 + 2 r, -43.5 and -17.9 at 100 + 1 r; not comparable.)
- Pictures (same update, none against 200 + 2 r): Dragon Road counts 900, 1020, 1260, 1400, 1850 differ in 0.05-1.2 % of the
  pixels, all in one small box at the horizon (parts of the far palace); Windmill Isle 840 in 0.1 % (far windmills), 1020 and
  1200 in none; Cool Edge 840, 1020, 1200 in none. Sonic and everything near are the same pixels.
- Holes in Sonic, water over the road and far rocks over the gate walls in the first version's pictures: not the draw distance
  but a mid-frame cut. When a scene outgrew its vertex buffer (396 KiB of input then), a new scene began without the old
  depth, so later geometry covered nearer geometry; the vertex count only moved the place of the cut. With the renderer of
  hw-b14 (640 KiB, stored bytes counted) Dragon Road and Windmill Isle have no such cut in play, with or without the rule.
- **Open: boss 0x16 still has that fault, in nearly every play frame** (240 cuts in 625 updates, no draw distance set). Cause: the
  128 KiB entry pool, not the vertex buffer (290-400 of 639 KB used): while the opaque list streams, 2,400-3,100 translucent and
  700-1,000 punch-through entries wait in the pool and fill all 32 chunks (gs_pvr.c pool_short -> batch_flush(1)).
- th-nncull: 400,000 cases of the rule (distance, radius, lens, another owner class, the chip's own test), 6 more negative
  controls. Release disc (hw-b14 fbbb96fe5 merged): vis_chip_tut.pad and a Dragon Road run with 33 pictures PASS, no
  mid-frame cut in play; no picture-to-picture jump and return at the horizon. Not run on a console.

### Small objects (hw-lod; src/platform/dc_nncull.c nc_small)
- Rule: an enemy or a gimmick (owner's RTTI name Enm* but EnmDarkGaia*, Gim*, StaticGim*), in game mode 4, is not drawn while the whole
  owner is under 3 px in radius and farther than 116 units, 1.5 s at boost speed. Whole owner: the sphere around all models it tested in the last
  picture, at the distance of the nearest one, so ropes, wheels and columns of many small models stay whole. Back in at 1 / 1.2 of the
  distance it left at; an owner without a last picture is drawn. Characters, Boss*, HUD models, menus, cutscene models, effects: never cut.
- Rings: each one under 1.5 px and farther than 116 units; one limit, no hold (0x41D8B0 / 0x41CD90 list only the rings in view, so a matrix slot is another
  ring in the next picture). At the play camera the 116 units decide.
- Where: the answer "outside" of the game's own object test, 0x5169E0 / 0x516B50 -> 0x5160C0. Its callers are the draw functions
  (0xD9580, 0xD9650, 0xD9720, 0xD9740, 0xD9B00, 0xD98A0, 0xD9CF0, 0xD9DD0, 0x16B270), which return at once, as for an object beside the
  picture: node status, view palette, blend and mesh sets are not computed. Effects at a bone (a distant enemy's shot) do not need them: the bone's
  matrix comes from the pose (0xDBC90 / 0xDBCD0 -> 0x527A30, model + 0xF0), never from the view palette (model + 0x10). Rings are one instanced draw (0x5339B0, only caller 0x41C2F0): the small
  ones leave its matrix list, the order stays; their matrices are still multiplied.
- Test: tests/asm_c/test_nncull.sh (classes, modes, both limits, the hold, several models, gaps, rings that change slots; negative controls).

### Native NN mesh path: finding and design (2026-12-20, ws-render; not implemented)
- A mesh cannot go to the TA at draw-call time and stay exact. Every NN draw function only appends to the DMA chain
  of the display list at gp-0x4028: the mesh is a REF to its prebuilt VIF packet (0x523060 / 0x52CF60 -> 0x537220 ->
  0x537A30), and the material (0x52AF30: GS register packets), PRMODECONT (0x5371C0 = GIF A+D 0x1A), light matrix and
  MVP uploads (0x52BAA0, 0x536A60) are chain entries too. The GS / VU1 state a mesh draws with exists only when the
  chain runs (dma_run -> dc_vu1_vif1_run -> gs_pvr.c), in chain order. So no gs_pvr.c "state clean / strip open" query
  helps at draw time; a draw-time path would need its own material -> PVR state translation (a second renderer).
- The transform is not skippable either: the kernel (dc_sd_nc / fused 6acba9e3 loop) is the per-vertex work.
- What a native path can drop is the per-batch decode at chain time. b190p DR (106.1 ms/frame, before the fused
  kernel), self time per frame: dc_vu1_vif1_run 3.84, dc_sd_match_p 2.17, sd_try 1.70, sd_c7a466da 2.28 (part),
  dma_run 2.12 (part): about 8 ms of 106 is VIF code walking and stream matching for packets that never change.
- Design (chain time, two hooks in ws-mem's files, nothing in gs_pvr.c):
  1. Registry (ws-render, new file): at the draw leaf (wrap of 0x52CF60 / 0x523060, vertex flags 0xA only: 94 % of
     stage quadwords) the packet {address, qwc} is entered once with a batch table parsed from its VIF codes: per
     batch {nvert, V3-32 / V4-8 / V2-32 stream addresses, the VIF state it leaves}. Table storage is bounded and
     dropped when the model's memory is freed (hook the NN object release) or the header words differ.
  2. Hook A, dma_run: a REF whose address is registered calls `dc_nnmesh_run(entry)` instead of feeding
     dc_vu1_vif1_run. Hook B, dc_sd.c: `dc_sd_batch(kind, nvert, pos, col, uv)` = the body of the matched handler
     without the match, so the runner calls exactly the code a matched batch runs today (kernel, cull decisions,
     counters, lazy tail). Preconditions checked per packet (else the interpreter runs it): VIF1 idle at a packet
     boundary, STCYCL / MASK / MODE as the packet expects, the loaded program one of the prelit family.
  3. Then per-batch bounds in the table (computed from the registered, immutable streams) give the all-behind / side
     reject before the w pass that the stream path could not have (no content check needed).
- Exactness gate: meshview_0d against the real gs_pvr.c (TA entries, depth fit, VU1 / VIF state equal to the
  per-code chain) plus sdviewta hashes, as for the fused kernel.

### Native mesh packets (NM1; 2026-12-21, hw-batch; assets/tools/sno/afs_plugin.py, src/platform/dc_nnmesh.h, exact)
The chain-time path of the design above with its tables built on the disc. It replaces the runtime registry (rn1 - g34:
dc_nnmesh.c, draw-leaf wraps, 70 KiB of tables, signature, eviction, free hooks), which parsed every packet it met.
- Converter: the AFS build plugin for `.sno` leaves. A rigid vertex list {flags 5 6 9 0xA, qwc, packet} gets, in place
  of the VIF1 codes, {magic, words, batches | format, vertices, sphere grid}, 16 bytes per batch {vertices << 26 | strip
  starts, sphere centre on a 16-bit grid, radius, largest strip radius}, before them (since sno-nm1-v14) one such entry for the
  whole mesh {smallest alpha (8 bits), largest |u| and |v| (12 bits each, x 256, rounded up; 0: not said), centre, radius / 2 of a sphere around the batches' spheres, smallest strip radius, largest batch
  radius} (`dc_nm1_all_t`; batches: `dc_nm1_batches`), and the batches' position / colour or normal / uv
  words, copied bit for bit. Dropped: per batch 17 words of codes, header and GIF tag plus alignment NOPs (the header and
  tag are functions of n: checked per batch, a packet with any other word stays VIF codes). The file is compacted: NOF0
  lists every pointer, no pointer reaches into a packet (checked), packets stay 16-aligned. Skinned lists: "Native strips".
- Disc facts (every .sno of the disc: 8,362 files, 2,906 distinct): 21,744 rigid packets, 542,152 batches, 4,279,613
  vertices, every one in the exporter's one layout (n 3-26, TOP alternating from 0x200). 7.7 vertices per batch over the
  disc, 5.8 in Dragon Road act files 3053 / 3059; 52 % of the flags 0xA batches have 4 vertices.
- Memory: models 136.6 -> 110.7 MB over the distinct files (-19 %: 48 bytes a batch, resident with the stage), 70 KiB BSS
  gone; added: 864 bytes of constant headers / tags and 928 bytes of code buffer (nm_codes).
- Runner: dc_ps2hw.c `vif1_packet` / `vif_stream` see the magic (a VIF NOP with a non-zero immediate, in no PS2 packet) and
  call `dc_nnmesh_run` (dc_vu1.c), dc_vu1_vif1_run's contract: one loop over the entries with the old table loop's one
  branch per batch, the handler with the streams in place. A strip its handler declines (or before the program's first
  run, natives off, MODE set, a buffer over a cached constant) runs as the VIF1 codes it stands for (nm_codes), TOP
  relative to TOPS.
- Per-batch sphere (dc_sd.c sd_prelit / sd_fast): `dc_sd_bound` {entry, grid} set while the handler runs, the sphere
  decoded by the handler (dc_nnmesh_sphere) only when it tests it; when the sphere proves every vertex behind with
  lib_behind's margin (w is linear in the position; float slack 2^-18 of the magnitudes, margin 2^-9 for the test's
  2^-10) sd_behind is taken without the w pass. Same exit, same state (sd_behind does not use the w values). Radius is
  measured from the decoded grid centre, so the grid error is inside it.
- Checks: `tests/vu1/nm1_check.py` (every model of the disc, a decoder of its own: strips, vertex words, order, spheres,
  pointers, the rest of the file): 0 differing. `tests/vu1/nntest.sh` (host, 7 corpora: GIF, VU1 registers, memory,
  counters, TA pool + call sequence with small window / off-target / refusals / poisoned input; stitched batches: the
  pool's triangles, every vertex word, in order): equal to the VIF1 packets
  through the same code, with the sphere drops of the no-clip programs off (every batch has a sphere now; before, only
  the 92 % of DR mesh draws the registry served).
- Stitched batches (hw-batch C2): consecutive strips of a packet share a batch while they fit 26 vertices (flags 6 and
  0xA; since hw-lit also the lit records of 5 and 9, "Native strips"). A packet is one material, format, program and draw order; the
  strips keep their order and no vertex is added or changed. Whole disc 529,275 -> 204,661 position / colour batches
  (7.8 -> 20.2 vertices per batch). The cut is the cheapest one by an estimate (afs_plugin.py groups: 4 vertices' worth
  per batch, the batch's vertices times the share of view distances at which its largest strip is over a pixel): packing
  as many strips as fit gives 194,005 batches, but a tiny strip beside a large one is never dropped, and in Dragon Road
  that lost 94 % of the screen-size drops (57,845 -> 3,669 batches) for 8.6 % more PVR vertices a frame. Packed so:
  Dragon Road 3059 4,194 -> 1,092, 3053 3,440 -> 936, 3056 3,031 -> 1,192; Windmill Isle
  2914 2,820 -> 999, 2916 3,709 -> 1,086. Models a further -5.2 MB (105.5 MB). At a strip start i the fused kernel's glue
  puts the TA's end-of-strip on entry i - 1 (the entries are those of the separate strips), nc_batch and sd_fast set the
  GS ADC bit on vertices i and i + 1 (the strip-run converter, or the GS parser, then draws exactly the separate strips).
  c7a466da / d8dd38e2 alternate the backface sign from a batch's first vertex: with the test on (506.z != 0) sd_fast
  runs its pass once per run of strips, a new run at each start on an odd vertex of the last (sd_run_end), with the
  sign that strip has alone; the records are one packet either way. Library mode (the batch before was behind the
  camera or near) does not decline a stitched batch: with every vertex inside, the library draws the same packet and
  leaves the mode, as sd_fast then does. Declined (a vertex behind the near plane, another
  state): strip by strip as before (nm_split).
- New strips (hw-strips 2026-12-27; sno-nm1-v17; afs_plugin.py `new_strips`, `recode`, strips.c). The strips are no longer the exporter's. Same triangles (each with its winding and its vertices' words),
  fewer entries: a strip costs its triangles + 2, a turned corner (a vertex sent again) 1.
  - Meshes that do not blend: strips.c links neighbouring triangles (the same edge the other way round, all words of both vertices equal) and anneals the links, each joined piece by itself; 60 moves a
    triangle, best of 3 runs (200 moves find under 0.1 % more). Its random numbers are its own and it uses no library functions: the same strips on every host. Order: by a strip's first
    triangle in the exporter's order, so neighbours still share batches. A mesh whose entries do not fall keeps the exporter's strips.
    Triangles that cover each other on one plane have the same depth there, the later one is seen: `layers` puts them on levels, drawn one after the other (17,153 such pairs on the disc).
  - Meshes that blend: the triangles keep their order (`recode`); the exporter's joins over up to four empty triangles go where a new strip costs less.
  - Whole disc (2,906 distinct models): flags 0xA 4,043,207 -> 3,838,747 entries (-5.1 %), 6 -9.2 %, 5 -4.2 %, 9 -8.8 %, 0x11 -4.9 %, 0x31 -6.1 %; strips +25 %.
    Models in RAM 100,561,488 -> 95,991,536 bytes, none larger; deflated 39,031,779 -> 38,650,931.
  - Meshes really drawn (host, RAM images; rigid ones, entries of the batches that the window's edges leave; before `layers`, which costs 0.1 %): 0x4E -3.1 / -3.2 %, 0x06 -2.0..-4.1 %; batches -1..-4 %, so they are not dropped less often.
    The gain in ms is an estimate only: 0.5 to 0.95 ms per 1,000 entries, 0.5-1.5 ms in 0x4E, less elsewhere.
  - What is left is the models': pieces of 4-5 triangles. No strips of the same triangles and vertices need less than triangles + 2 a piece, -12..-15 %. Seams: textures' first, then colours'; the limit of 26
    vertices costs 0.1-0.5 %. Pieces that differ by whole textures only: 0-1.6 %, not done.
- Mesh sets of one state follow each other (hw-parts 2026-12-27; sno-nm1-v18; afs_plugin.py `sort_sets`, strips.c `before`). In a picture 45-51 % of the mesh runs differ from another run of
  the same model in the texture only (0x4E 84-86 of 187, 0x06 96 of 202, 0x18 56 of 110), 1-6 % in nothing. So meshes are not merged; the runs go behind each other, for one opening for all of them.
  Order in a sub-object: the same material block but for the texture (+ 0x56, + 0x60-0x67), the same vertex-list flags & 0xB; among those the same texture. Not touched: skinned sub-objects, those with a
  set that blends, has two layers or does not write or test depth in the usual way. No set passes one of another node, nor one it covers on one plane. Hidden lists name vertex lists, not sets: no change.
  Sets that follow one of the same state, whole models: 0x4E 495 -> 587 of 817, 0x06 155 -> 171 of 275, 0x18 470 -> 506 of 687. `nm1_check.py` proves it for every model.
  - `tests/vu1/nm1_check.py` (every model: the triangles, in the same order where a mesh blends; `nm1_neg.sh`: its controls). `vmc_nm1.py` sets `NEW = False`: the corpora are compared with the exporter's packets.
- Order is free where the blend only copies (hw-replace 2026-12-27; sno-nm1-v19; afs_plugin.py `reads_back`). ABE on kept the triangles' order, but ALPHA 0xA8 with FIX 0x80 is Cs x 1.0 + 0: nothing behind is
  read, and with depth GEQUAL, written, no alpha test, the nearest triangle is seen in any order. 24 skinned lists and a rigid one of 15 models: Moray, Gaia Keeper, the night enemies. Fewer parts, so fewer vertices worked out twice:
  | model | vertices | bone runs | parts | strip entries | bytes |
  |---|---|---|---|---|---|
  | DarkMoray_h | 3900 -> 2325 | 309 -> 143 | 35 -> 22 | 5265 -> 4944 | 123312 -> 88912 |
  | DarkGaiaKeeper_h | 3893 -> 3387 | 282 -> 182 | 42 -> 38 | 5988 -> 5874 | 132816 -> 121504 |
  | recb_m | 1495 -> 958 | 256 -> 94 | 14 -> 9 | 1854 -> 1777 | 47680 -> 35728 |
  | titn_m | 1327 -> 686 | 165 -> 56 | 12 -> 7 | 1811 -> 1766 | 44016 -> 30384 |
  | nmag_m | 889 -> 533 | 93 -> 52 | 8 -> 6 | 1272 -> 1214 | 30560 -> 22880 |
  | nmar_m | 786 -> 474 | 104 -> 54 | 8 -> 5 | 1082 -> 1031 | 27360 -> 20544 |
  | msts_m | 612 -> 409 | 106 -> 59 | 7 -> 5 | 935 -> 871 | 24928 -> 20240 |
  Cost with the cycles of skin_two's timing model (a vertex 85 / 155, a run 250 / 400, a part 4,000, an entry 36; not hardware): Moray -33 %, recb -37 %, titn -39 %, nmag -29 %, Keeper -12 %; the seven other enemies of the 15 -14 to +15 % (a few thousand cycles). The players and Gaia 1 have no such material.
  - A weight for new bone pairs in `parts` (0 to 5 vertices a run) gave under 1.5 % and made some models worse: not kept.
- Batches turned away (hw-farskin 2026-12-28; sno-nm1-v20; strips.c `turn`, `away`, src/platform/dc_face.h). Materials without the double-sided bit (+ 0x40 bit 0) are drawn with the PVR's culling: two fifths
  of a picture's rigid vertices, half of their triangles face away. The strips of such a mesh that face one way now share a batch (greedy; what a batch costs by the cone of its normals, `groups`' costs
  otherwise; inside a `layers` level only, blending meshes keep their order), and the packet ends with 5 bytes a batch (DC_NM1_DIR in fmt): the cone's axis, its sine, the planes' offset. `faces` (dc_strip.c)
  finds the eye in the model from the rows, once a matrix, `dc_face_m` (some 35 cycles a batch) the batches of which no triangle can be seen: skipped like those beyond an edge, near ones too. The picture is
  the same: the PVR draws none of those triangles.
  - Pictures of 0x06 and 0x07 (c21b's RAM images, culled rigid meshes in sight, simulated on the host): 2,919 of 12,292 and 1,482 of 8,387 entries left out, batches as before (636 for 633, 454 for 425); with the old
    order it would be 404 and 462. None of the triangles nearest to the eye is among them. The ms (0.3 to 0.6 an update) are an estimate.
  - Models +1.1 % (30 models). Not for skinned meshes, two-sided ones, mirrored matrices (their other side is culled) and orthographic ones.
  - Checks: `tests/vu1/face_eq.c` (host: 200,000 random batches, matrices, eyes, the culling in double precision: 0 wrongly left out, 4 faults found), `tests/sh4/face_m.sh` (the SH-4 loop against the C one), `nm1_check.py`
    (every normal in its cone; four controls in `nm1_neg.sh`).
  - Skinned triangles that cover each other on one plane (a thin sheet's two sides; 14 models, the Phoenix's wings 129) go into later parts (`levels`), as the rigid ones' strips do; since v17 their order was open. Phoenix +5 % cycles for it.
- Each batch's box (hw-v21 2026-12-28; sno-nm1-v21; DC_NM1_BOX in fmt). Meshes of two batches or more end with 3 bytes a batch in front of the directions: half its size in the model's x y z about its
  sphere's centre, in 1/255 of the radius (`dc_nm1_boxes`); + 0.6 % of the models' bytes. Half of the stages' batches are thinner than an eighth of their sphere in one direction (18 models, 2,358 batches), so
  close to the eye the sphere crosses nearly every plane: late 0x06 181 of 293 near batches an update showed nothing, 4 of them outside by their sphere, 113 by a box (af4b, c21b). `boxed` (dc_strip.c) asks it
  only for a batch that would be looked at vertex by vertex (`near_look`, else before `near_batch`); no other batch reads it. tests/vu1/far_eq.sh: flat batches, with boxes and without, the same triangles.
  It also answers for a batch wholly in front of the near plane, inside the clipper's window and the depth range known (hw-near46 2026-12-28): that one joins the run like any other, without `dc_near_m` and its
  change of XMTRX. far_eq: 56 % of the test's near batches, 10 % shown to be out of sight. Such a batch has all its entries where near_batch would have trimmed some, so a run's room can end a batch earlier.
- Batches of neighbours (hw-compact 2026-12-28; sno-nm1-v22; strips.c `turn`, `settle`). `turn` weighed the distance between strips against the mesh's size, and two-sided meshes were cut in the
  strips' order, so batches of large meshes were spread out (Phoenix's arena: mean radius 26 units, of their largest strips 8) and their spheres crossed the near plane and the edges. Now `turn` weighs the growth of
  the batch's box in units, takes two-sided meshes too (without the normals), and `settle` moves strips to, or changes them with, the 8 nearest batches while both get cheaper together (each unit of the box's
  half diagonal: 0.25 vertices). Batches 1 to 5 % fewer in most stages (0x18 + 0.7 %); blending meshes and `layers` levels as before.
  Simulated (every model of the stage loaded, 30 camera places, 4 directions each; batches an update near the plane or the clipper's window, before / after): Phoenix 526 / 201, 0x18 337 / 211, 0x19 281 / 155,
  CHN day 304 / 176, 0x4E 764 / 480, 0x07 162 / 79. Recorded near_batch calls are 0.25 to 0.6 of the first number in stages, 1.0 in Phoenix. By that Phoenix -1.2 ms, stages -0.1 to -0.4 ms, beyond the boxes: an estimate.
- Models in particle leaves (hw-nep 2026-12-28; `assets/tools/sno/nep_plugin.py`): the 99 models (60 different ones, 28 of the 44 `.nep`) of effects - the bosses' barrier and shield, waves - kept the
  exporter's codes, so they went strip by strip through the kernels: 40 batches an update in the Egg Dragoon's fight, about 2.5 ms by the cache model.  Now they are converted like `.sno`; the chunk's data and
  total sizes follow.  A scan of all distinct leaves for the exporter's GIF tag finds such strips in `.sno` and `.nep` only.  Models 316,272 -> 242,160 bytes.  `nm1_check.py` on the 60: 0 differ.
- What a stitched batch does not keep is the per-strip granularity of the drops: a batch goes only when all of it is
  outside the drawn area; the screen-size cull needs every strip under its size (largest strip radius rs, bounded over the
  batch's sphere). So a few strips that were dropped are sent, none of them visible.
- Measured (flycast sdviewta, ns per vertex, assembly kernels; relative CPU only; the pool's triangle hash equal in every
  pair with the cull off):
  | corpus | VIF1 packets | NM1, single strips | NM1, stitched (final: tiny strips apart, sphere tests on) |
  |---|---|---|---|
  | dr (c7a466da, 5.5 v/strip) | 2848 | 2691 | 1989 |
  | dr_bf (backface test on) | 3241 | | 1970 |
  | dr with state 0x2000 (6acba9e3 fused) | 2631 | 2518 | 1650 |
  | corpus / corpus_close_bf / corpus_nc | 1874 / 2398 / 2467 | | 1792 / 2299 / 2212 |
- Batches outside the drawn area by their sphere (hw-batch C3; dc_vu1_native.c dc_vu1n_sph_out): the four edges of
  gs_pvr_vu_window (2 px margin) as planes in the sphere grid's units, set once per packet and window (dc_vu1n_sph_set /
  sph_planes), one FIPR per plane and batch. The whole sphere beyond one edge, in front (no-clip programs: w > 0; c7a466da /
  d8dd38e2: w inside the pass's own range), its Q inside the depth fit's range and a fresh window query equal to the
  cached one: the batch goes the way of a batch dropped after its transform (ta_drop). sd_fast runs its pass over the last
  four vertices only (registers, last vertex, strip history: identical to the full pass). The no-clip programs, which
  had no off-screen drop at all, compute the last two vertices (nc_small_skip) and write only those to VU memory. Behind
  the camera: sd_behind (sphere, before the transform) as before; the no-clip programs still have no such test (they do
  not clip, so what they draw there is the game's).
- Checks: `make -f tests/vu1/sd.mk build-vu1/sh4/sdviewsph_<native corpus>.elf` (SH-4, a 260 x 204 drawn area, 57 %
  (dr) to 69 % (corpus) of the vertices rejected): the same batches with and without the test. Clip programs (dr, dr_bf, corpus, corpus_close_bf): GIF,
  registers, VU memory and TA entries equal in every mesh. No-clip (corpus_nc, dr_nc): every triangle touching the area
  equal and in order, the rest gone; registers equal but for those the tail reads past the last vertex (VF20-22 25, ACC,
  Q: stale input in the game too).
- Measured there (ns per vertex, without -> with; relative CPU only): dr 1466 -> 1093, dr_bf 1682 -> 1325, corpus 1628 ->
  1191, corpus_close_bf 1968 -> 1552, corpus_nc 2202 -> 1845, dr_nc 1668 -> 1230. With the full area and nothing rejected
  the test costs 16-31 ns per vertex (1-2 %).
- In game (Flycast, dragon_road_a1.pad, PROF=1; base = cc29e8dd's vertex path, run pvr1d): batches per native packet
  18.7 -> 6.6; prelit batches per skinned batch (the same characters every update) 9.35 -> 4.56; 114.6 -> 107.6 ms per
  update over the 30 s run. PVR vertices per frame 12,938 -> 13,839 (+7 %): the strips no longer dropped one by one (screen
  size 57,845 -> 12,036 batches, outside the area after the transform 27,699 -> 11,382), none of them visible. Stage blocks:
  AREA1 681,984 -> 479,232 bytes, AREA2 811,008 -> 542,720 (460 KiB less resident). Still strip by strip: 17,318 of
  219,330 batches, those with a vertex across the near plane.
- What the registry measured (flycast): b196p 11.4 ms/frame of parsing and registering in DR, ~1.0 ms/frame since rn1 / rn3
  (parse once per packet, 0 in the steady state); dc_sd_table itself 3.4-4.0 ms/frame, ~1.9 us per batch, stays and
  falls with the batch count only.

### Native strips (hw-strip 2026-12-22; src/platform/dc_strip.c, dc_strip_sh4.c, dc_skin_sh4.c; not bit-exact)
Three mesh families go from the disc's records to TA vertex entries in one step: no VIF codes, no VU memory, no GIF vertices, no conversion pass.
- Rigid, vertex colours (6acba9e3 no clip, c7a466da near clip): packets with V2-16 uvs and no alpha above 0x80 are stored as DC_NM1_TA
  records {uv, x y z, PVR ARGB}, 20 bytes a vertex as before. Loop `dc_strip_f` / `_n`: one matrix (TA scale x viewport x MVP), 25 / 22 cycles in the timing model (29 / 27 until 1 / w became FSRRA(w * w)).
  Float uvs (vertex lists with flags 6: d8dd38e2 / c515657b, 149 models, 81,302 vertices; hw-uv 2026-12-24): the converter writes these lists as flags 0xA with uv / 4096
  (`short_uv`), so the game's own program table picks c7a466da / 6acba9e3; no runtime code.  Error <= 1/8192 uv, 0.0616 texel at most (512 x 256 textures of stg174_o_S01);
  a strip beyond +-8 moves by whole textures if the texture repeats.  Four sets of stg174_o_S01 (1,253 vertices, a strip over 16 textures long) stay with the kernels.
  Tests: `nm1_check.py`, `uv16_test.py` (the programs' output before and after).
- Skinned, lit (51e3322a flags 0x11, 3c86d23c flags 0x31; hw-skin2 2026-12-24): a vertex that several strips have (position, normal, bones, weight; the uv is not asked) is in
  the packet once: 39 % of the strips' vertices on five models (Sonic, Sonic the Werehog, Chip, Dark Gaia, a boy), 40-44 % with the parts below. `dc_nnmesh.h` DC_NM1_SKIN: parts of
  up to 128 vertices (256 kept 6 % fewer, but their entries, lights and records then push each other out of the cache), those of one bone together, then those of two; the strips are 6 bytes a vertex {24 x number, s16 uv / 2048}. The converter (`afs_plugin.py parts`) puts a mesh's
  strips in the order that reuses most (in the file's order a part of 256 has 60 %); a mesh whose material blends keeps its order. Those five models' packets: 859 -> 484 KB.
  `skin_run` / `skin_two`: `u_pos`, `u_nrm`, `dc_skin_cu` work the part out into U (24 bytes a vertex), by loops that go through the part's runs themselves (`dc_skin_p1`, `_p2`, `_n1`, `_n2`: 4 to 13 vertices a run; of two-bone runs all first bones go before all second ones), `dc_skin_e` copies the strips' entries from it.
  U, U2 and the lights `nl` are allocated with MOVCA.L (written whole each time). With nothing left to ask (`u_look` 0) all batches after the first go out in one row, cut only where a chunk ends;
  `ends` marks the ends of the strips behind it and sums `less` (`two_rest.sh`, host).
  A part whose vertices all lie beyond one edge of the drawn area, with depths inside the depth fit's range, ends after its positions (`u_off`; `u_off.sh`, host).
  `skin_run` goes on with the mesh's next parts itself (hw-skin28 2026-12-28, as `skin_two`): state, constants, bones, lights once a mesh.  Room is asked again before a next part if the
  row before it used the known chunks up; without any in the midst of one `dc_skin_mesh` bit 2 tells `nm_skin` to ask again instead of handing a batch to the program.  Test: `one_parts.sh` (host).
  Range tests are in `dc_skin_p1` / `_p2` (one FIPR a vertex); a part with a vertex that may lie outside gets the test batch by batch. 1 / w is FSRRA(w) ^ 2 as in `dc_strip_f`.
  The loops' orders: `tests/vu1/looporder.py`. Tests: `near_eq.sh` "skin" (each loop against 5b081e326's), `nm1_check.py`, `skinc_test.py`,
  `stripbench.sh` with SBCMP: a corpus through `vmc_nm1.py --keep` against the same through `--rigid` (the file's packets). SBCMP with two converted ones compares the strips with themselves.
  A set with a bone that scales unevenly (no light table): unit normals of the whole part first, then the light matrix over all of them.
- Rigid, lit (hw-lit 2026-12-23): db955cfa / fa46111f no clip, 41493c4e / 5914e443 near clip, 7b747471 / 61ab6261 environment map, 3948d9ad / 45920168 the same without clip (render state 0x10;
  each pair: float / ITOF12 normals, flags 5 / 9). DC_NM1_LIT records of 24 bytes {s16 uv / 4096 (DC_NM1_UV11: / 2048), x y z, s16 normal, 0}; every
  packet of the disc with flags 5 or 9 (762 distinct, 154,916 vertices) takes the form: the float normals are unit vectors (/ 32767), |uv| < 16.
  Loop `dc_lit_f` / `_n` (position, uv, fog), then `dc_lit_l` (light sums by one matrix) or `dc_lit_e` (and the environment map's u v: u is the 4th
  row of the same matrix, v one FIPR), then the skinned path's `dc_skin_c`. One alpha per mesh (the light program's), no word of it per vertex.
  E = mem[1008..1011] must give q = 1 for every normal (row 2 = 0 0 0 1; else the kernels: "strips:" line, "environment").
  The near-plane cut lights first and cuts the colours and u v, as the VU library does.
  3948d9ad / 45920168 (hw-strip3) have no batch handler: what the strips refuse goes to the translated program. They read E at the first batch
  after an init only (VF28-31), the clipping ones at each batch.
- Orthographic (w row 0 0 0 1; the night stages' c7a466da, about 20 batches an update; hw-strip3): 1 / w is 1 on every vertex, the depth is in the GS Z. `zdep`
  writes it after the loop as gs_pvr.c's parser converts it (depth fit solved and textured, or untextured: (Z - a) / b; no fit yet: 1). No samples go to the
  depth fit; a batch past the near limit or the window goes to the kernels. The parser's clamp to a 16-bit Z format is not done.
- Untextured (`k->flat`): u v are not used, the depth is 1 / w as for a textured mesh, in the strips and (hw-sil, gs_pvr.c `VU_STQ`) in every kernel packet:
  layers over the same triangles match whoever draws them. The next batches join the open TA batch (before hw-sil each one opened its own). Left on
  the depth fit, which approximates 1 / w: what the parser converts: packets of the translated programs
  (XGKICK) and those `gs_pvr_vu_begin` refuses (no room, orthographic, depth-fit samples that cannot be merged as a batch: `r_zhaz`), and all before the first fit.
  Textured with GS UV registers stays refused.
- Skinned with vertex colours (hw-vc 2026-12-24; 1a472631 flags 0x12 two bones, eb12b6d1 flags 0x32 one bone; the 15 mesh sets of the three Dark Gaia bodies, the
  eve heads and the tentacle).  Neither program has a light: colour and uv go through, only the position is blended.  Same parts with DC_NM1_TA set:
  in the normal's place the colour as in DC_NM1_TA records, and a table of the batches' smallest GS alpha (the alpha test's question, asked again when a batch goes under the last one).
  `skin_run` does `u_pos` and a colour store, no light set-up.  Tests: `nm1_check.py`, `skinc_test.py` (host: programs before / after, random bones, four controls),
  `stripbench.sh` on `mesh_corpus.py --flags 0x12,0x32 --bones-seed 7` (control: `stripbreak.sh vcol`).
- Skinned at the near plane (hw-nearskin 2026-12-24): the skinned programs' init stores 0 in mem[221].x, which turns the clip library's clipping off: a batch with a vertex behind the
  near plane or beyond the window keeps its triangles that are wholly inside, every other one is dropped, none is cut (meshrun: no clipped polygon in any skinned corpus; a version
  that cut them drew 161 pixels more than 1 px from an edge that the programs do not have).  `skin_in` finds those triangles, `skin_keep` closes up the finished entries in place: never
  more of them than vertices, so no more room, and a second layer keeps the same triangles.  Only a batch beyond the far plane still goes to the program ("far").  Both are cold functions
  of their own.  Corpora: `mesh_corpus.py --bones-seed 7 --dist 0.6` (and `--dist 0.9 --yaw 0.6`) with `--flags 0x11,0x31`, `--state 1`, `--state 3`, `--flags 0x12,0x32`, two of
  them through `vmc_cull.py`; controls `stripbreak.sh nlayer`, `nstart`, `nturn`.
- Skinned without the clip library (hw-nearskin 2026-12-24; render state 0x2000: 9e9caa29 two bones, a653623f one bone, vertex colours 45490dae, 6d14ad84; only a653623f has been seen:
  stages 0x58 and 0x2E).  Their init is the rigid no-clip programs' (the translations' text is the same), so it is noted as kind 3; uv as it is, no near plane, no window, no back faces.
  `skin_run` with `DC_STRIP_SKNC`: other constants (`rows`), start and resume addresses, the loop unchanged.  A batch with a vertex behind the camera, or past the GS range, goes to the
  program ("far").  The same with two layers (591f34d8, 1f170c66, c7cd6074, 2285cef2): not done, never seen.  Corpora: `mesh_corpus.py --state 0x2000 --bones-seed 7` with
  `--flags 0x11,0x31`, `--flags 0x12,0x32`, all four with `--dist 0.6`; controls `stripbreak.sh attr`, `vcol`; the init: `note_eq.sh`.
- Skinned with an environment map, one bone (hw-skinenv 2026-12-25; render state 0x10: b434991b, without the clip library aab5a9da; flags 0x31: Chip and brht_m are the only models): `skin_run`
  as for 3c86d23c / a653623f, then uv = E (n, 1), E = mem[1008..1011], over the records' (`env_uv`: a cold function, `dc_skin_n` with E in the lights' place as for the second layers).  E must give q = 1, else the program ("environment").  Their inits run (not noted).  Two bones (4aadfb89, 7b733ce4; resume at 206 / 157): no model of the disc has them, the converter makes such meshes (docs/PVR.md "One layer where one is enough").  The no-clip one (as 9e9caa29) does not make a blended normal a unit vector, the strips do: u v up to 0.02 and colour up to 6 / 255 off its picture (stripbench FAIL for that alone), and no step
  where an enemy goes from one program to the other.
  The programs without the clip library take the bone's normal as it comes, those with it make it a unit vector: `bones(..., 2)` keeps the scale (a653623f had been drawn with unit
  normals: other light only for a scaled bone).  Corpora: `mesh_corpus.py --flags 0x31 --bones-seed 7 --state 0x10` / `0x2010`, with `--dist 0.6`, with `--bones-scale 3`; controls `stripbreak.sh euv`, `escale`.
- Skinned with a second layer (hw-sean 2026-12-23; render state 3: 404d6534 + 641dc91d two bones, 4428160b + 44c00b88 one bone; the enemies of night stage 0x4E's
  battle): the program sends each batch twice, as 51e3322a / 3c86d23c do and then with uv = E (n, 1), E = mem[1012..1015], and other colour factors and caps
  (mem[500], [501], [503]), each after its PRMODE (mem[504..505]).  `skin_two` (hw-zam 2026-12-24) goes over the batches once and writes both layers' entries, the
  second one's from the same vertices with its own colours (in U's command words' place) and uv (one FTRV); position and lights are made once.  In the lists all batches of the first layer come before
  those of the second, as two runs: `gs_pvr_vu_two` keeps the first one's place before the second one's header, or in its own list; a run that ends early is closed up
  (at most 304 vertices of a layer at a time: room for both, 8 chunks, is asked first; tests/pvr/pvrtest_two.c: the same entries as one state after the other).  The game sets ABE on both; a first layer with vertex alpha 1 covers all but where its texels are translucent, and
  only there may the order of the batches show.  Not taken (the program does it): a first layer with less alpha, q not 1, the near plane, no depth
  test or a first layer that does not write the depth (the second may not: Dark Gaia's; `gs_pvr_vu_depth`: the last batch drawn is seen, hw-strip3).  All that is asked before the first layer is drawn (hw-sil; a second layer refused
  later had its first one drawn twice; "first layers without a second" on the strips: line must stay 0; `stripbreak.sh q` / `late`).  A batch of which only the first
  layer was taken is drawn again whole by the program.  82b9cf29 + 7600187b
  and dc3bcfb6 + e06fa48a (render state 1: Dark Gaia, Dark Phoenix) take the same way with uv = M (s, t, 1, 1), M = mem[1012..1015]; 3644da0e (uv from the position) is not done.
  A second layer that only tests (ZMSK 1; of all models only DarkGaia1 / 2's bodies, 6 sets) may be drawn after all first ones: its z are the first layer's words, so GEQUAL
  passes just where that pixel is still the nearest.  A first-layer texel rejected by the alpha test would let the order show (nothing holds the nearer depth); their textures have no
  such texel (dg_body_dif, dg_eye_dif: alpha 255 throughout).  Batches the first layer did not take are drawn whole by the program, both layers.
  The test asks the same rule (`dc_vu1_ta_depth2`) of the material's TEST and ZBUF, which mesh_corpus.py puts into the corpus, and fails when a batch of a two-layer program is
  refused (`stripbreak.sh depth`: 563 of 853); before, its stub always said yes, and Dark Gaia's strips passed without the game ever taking them.
  Stripbench corpus: `mesh_corpus.py --state 3` (the second layer's alpha cap bites, the first one's does not; `stripbreak.sh cap2`); per vertex, both layers: about 500 cycles.
- Rigid, lit, with a second layer (`strip_two`): 95a108bb / 03863a48 (render state 0x2001: uv = M (s, t, 1, 1)), bca5ca92 / 1ff34e24 (0x2003: uv = E (n, 1); each pair float / ITOF12
  normals).  Each batch goes out twice as above; here all batches of the first layer, then all of the second, with one GS state for each.  M may turn (the cross terms are added by
  `turn` after the loop, only if there are any).  The same questions as for the skinned ones come first (`two_ok`), room for both layers with them.  A run whose matrix or fog constants
  changed since the init stays with the program: it loads them at the init only.  The init is noted (kind 5).  The programs with near-plane clip (a93be28a, e3417525) are not done.
  Corpora: `mesh_corpus.py --state 0x2001` / `0x2003`, then `vmc_nm1.py --rigid`; skinned `--state 1`.
- Runner `dc_strip_run` / `dc_skin_run` (called by dc_nnmesh_run / nm_skin for a program's second and later runs): the rows, uv, fog, lights are
  rebuilt when dc_vu1_kgen changes. Rigid batches: 7 sphere tests by FIPR (4 window edges, depth range near / far, size). gs_pvr is asked
  (gs_pvr_vu_fuse_done) only for a lower alpha minimum or a depth outside the known range; the first / last depth samples are the
  sphere's ends. A batch across the near plane is cut here (`near_batch`: whole triangles stay strips).
- Back faces: VF16.z != 0 (the program sets ADC) is the PVR's culling by winding (`gs_pvr_vu_cull`): the run has a TA batch and a header of its own,
  the header goes back to "cull if small" after it. An odd triangle that starts a strip after a near-plane cut gets one repeated vertex.
- The old path keeps (dc_nnmesh_raw / nm_skin_codes give it its input back): a program's first run, natives off, MODE / MASK, no room or a state gs_pvr
  refuses, flags 6, a skinned batch beyond the far plane, light set-ups
  with a negative colour or a cap under 128.
- `near_batch` first leaves out the triangles whose three vertices lie beyond one edge of the drawn area + 2 pixels (hw-sil; x < edge * w, also across
  the near plane, no division); only the vertices of the others get their entry. One such triangle between two drawn ones stays, for the strip.
  hw-zam (2026-12-23): the tests are one loop (`dc_near_m`: a bit per vertex and edge), the entries come from the batch's own vertex loop (`S.fn`, then `light`) for
  the range of vertices needed, and go straight into the list's chunk (`shz_memcpy32_1`, `shz_dcache_alloc_line`); only a triangle that may not fit goes through
  `aside`. Entries as before but for the fog's rounding (one step in 6 of 96,404 entries). Test old against new: `tests/vu1/near_eq.sh`.
  hw-near (2026-12-24): triangles wholly in the window in a row are one copy; `dc_near_m` does a vertex's last two tests under the next FTRV; `cut` copies
  the batch's entry for an original vertex; the sphere planes are one loop (`dc_near_p`: FIPR lengths, FMAC,
  the divisions only when the drawn area changes) with a slack up to 6.6 times the old one. x y, 1/w, colours: the same bits; u v of an
  original vertex in a cut triangle up to 3 float steps, fog up to one step.
- Entries `tz_pass` need not read (`far_to`, pvr_ta.h `ta_far`): a run records all it wrote. Behind depth 1 (sphere: w > `TA_FAR_W`) they need no more; for batches that may be
  nearer `S.nq` keeps the largest depth they can have (1 / the sphere's nearest w, the near plane's at most; skins: the batch's own largest), and the list one bound for all
  (`ta_farz`), up to which `tz_pass` counts depth as written. The bound may only be too large: then a 2D run keeps a depth test it did not need. 2D meshes (`S.orth`) are not recorded.
  Tests: `tests/vu1/far_eq.sh` (every range and bound against the entries written; on the host, tests/sh4/sh4run.c), `tests/pvr/test_ta_pass.c` (the pictures).
- Cuts (`near_batch`, `cut`): as the game's clipper (dc_vu1_native.c c_near_isect, c_xy_isect).  First the near plane, uv and colour linear in
  space; then its window (2048 +- 2040 GS pixels) with s/w, t/w, 1/w and the colour linear on the screen; sent as its fan.  Both parts are needed:
  the GS shades linearly on the screen, the PVR in perspective, so without the window cut a ramp towards a vertex at the near plane covers the
  screen with that vertex's colour (tutorial ground: dirt at alpha 238 over the grass; old path 64); and a vertex beyond the GS range must not
  reach the CLX2 (`g_gs_out`; 556 at the tutorial's prompt, up to 5.5e6 px).  A batch is cut when its sphere may pass the window (`S.gk`, `inwin`);
  a skinned batch with a vertex over 2048 px keeps only its triangles inside the window.  Test with ramps and the camera inside: `mesh_corpus.py --eye`, stripbench's
  "another alpha" and "beyond the GS range" (uncut 10,032 and 303; now 0 and 0).
- Layers over the same triangles pass the PVR's depth test (GEQUAL) only on equal depth. The kernels round after every product and cut x y to
  1/16 px, the loop here does neither (FTRV): 1 / w is up to 7 float steps off, mostly to one side (28 % of Dragon Road's vertices nearer, 0.3 %
  farther). So no property that differs between layers should choose the path: the punch-through alpha table (`ptab`) and colours above 0x80 are
  done here too. A precaution from the numbers; the fault was not seen in the game. Pool room must not choose either: a run whose batch
  takes no more (too few free entries, the chunk just full, another tag's batch open) closes it, makes room as list_ready does (`gs_pvr_vu_room`) and goes on here; "strips:" prints it as "room made", and as "no
  room" what still went to the kernels (expected 0).  Left: flags 6 or MODE / MASK over one of these meshes; a batch `gs_pvr_vu_fuse_done`
  refuses ("depth fit / alpha"); a skinned batch that touches the far plane ("far").
- Differences to the kernels, whole corpora (tests/vu1/stripbench.sh with SBCMP): x y <= 0.03 px, 1 / w 2e-6, uv 0 (skinned 1/4096), colours 0 (skinned 1 of
  255); covered pixels of a 160 x 120 depth buffer: only rows an edge falls on exactly.
  dr_bf (2026-12-24, old and new strips alike): 106 of 19,081 pixels drawn by one side only, each within 1/32 px of an edge; 68 with another colour, u or v (rgb
  up to 13 where another triangle wins at an edge, else 3): the kernels' picture moved by at most 0.031 px has the same values. Not visible. stripbench.c prints both.
  Limits: pixels drawn by one side only 1 / 100 of all, those 1/8 px or more from an edge 1 / 1000 (from the 4,000th on every one counts as such); colour, u, v, fog and
  second layers 1 / 250 as before.  `stripbreak.sh` against them (2026-12-24): guard on lit_ml 24,308 of 118,478 (23,350 far from an edge), watch on lit_em_ml u 30,129 v 27,844 of
  152,032, attr on lit_ml v 104,903 of 112,704, cap2 on `--state 3` alpha 4,188 of 4,190, late alpha 3,026 of 4,190: all FAIL; q PASS, as it must; the code itself on lit_ml 34, on lit_em_ml 49, all < 1/32 px: PASS.
- Cycles per TA entry, cache simulator, set-up and stub gs_pvr included (285 Dragon Road meshes, 139 vertices each; sonic.sno with 28 turned bones):
  | | kernels + conversion | native | loop alone |
  |---|---|---|---|
  | 6acba9e3 | 373 | 170 | 34 |
  | c7a466da, back faces on or off (a vertex transformed; on: all entries are sent, 1.6 x the kernels') | 563 | 153 | 36 |
  | 51e3322a / 3c86d23c | 873 | 225 (11: the 2048-pixel check) | 52 + 34 + 28 |
  | db955cfa / fa46111f (24 lit object meshes, 90 vertices each, set-up of each included) | 1030 | 363 | 39 + 27 + 32 |
  | 41493c4e / 5914e443 (the same) | 1222 | 500 | 35 + 33 + 37 |
  | 61ab6261 / 7b747471 (the same; many of the kernels' batches go on to the translated VU library here; Dragon Road before: about 950) | 3599 | 569 | 34 + 39 + 34 |
- Lit and environment, stripbench SBCMP, nine lit corpora: x y <= 0.033 px, 1 / w 2 float steps, uv 0, colours 1 of 255; pixels 13-23 of 53,000-129,000. A double-sided
  mesh without culling has another environment u where its two sides tie in depth (either side may win there with the kernels too).
- Constants that change without an init: `STALE` rebuilds the rows when the generation moved (UNPACKs to 218-220, 730-731, 1008-1023; an init with new inputs) or
  the guard band qword 506 differs from the one they were made with (the programs' later batches read it from memory). Host: `make -f tests/vu1/sd.mk kgenwatch`,
  every UNPACK path against every kept qword. The kernels' caches (`kc`, `nk`, `sk`) hold registers an init sets and the watched qwords only; 506 they read per batch.
- stripbench's picture check covers depth, alpha, u, v, red, green, blue and fog of every pixel but those where two surfaces have one depth. Corpora `*_ml`
  (`vmc_light.py`): three lights, colour matrix, alpha and environment matrix of each mesh's own; a mesh again after an environment matrix or a cull sign alone.
  `vmc_cat.py` puts corpora into one run. `stripbreak.sh` makes broken copies: attributes off, 1008-1015 not watched, 506 not seen; each check shows its fault.
  Pixels that differ, 14 lit corpora (1,093 meshes, 1,658,712 pixels): depth 334, alpha 0, u 534, v 239, red 36, green 21, blue 29, fog 0 (172,760 with two surfaces left out).
- Checks: nm1_check.py (every model, all record forms), nntest.sh (old path on the undone records), stripbench.sh SBCMP (in the emulator, through tools/input/run_script.py).
- hw-direct's runner of the kernels (dc_vu1n_nc_run, dc_sd_ncr_PI / PI0: exact, 6acba9e3 only) is replaced by this one and gone, tests
  included; a batch the strips refuse goes to the batch handlers. Of hw-direct stay nc_init (tests/vu1/ncinit_eq.c), the function
  statics' guards, the code order.
- hw-direct measured, not kept: compact records for the lit no-clip programs (db955cfa, fa46111f): ta_run's time moved to
  ta_iv_run / ta_iv_fuse, net 0, +2 KB; ta_run's re-scan is mostly the near-plane fans (lib_emit) and the silhouettes. Constant loads
  whose UNPACK is in the DMA tag (0x536980) done from tag1_slow without staging, and mpg comparing a program's words once per transfer
  (dc_dma_chain_serial): exact (walkeq), VIF + DMA walk + MPG 5.43 -> 4.97 ms, ms per update not lower.
- One-bone skinned packets as VIF codes: words 2 and 3 of the uv qword are 1.0. 1 / w is Q times word 2 in a653623f; `nm_skin_codes` wrote 0 there from
  2026-12-22 (depth 0, u v infinite: the part vanished behind anything) until hw-strip3 (nm1_check.py checks it). 4428160b sets that word itself (pc 111):
  it was never affected.

**The usual mesh (hw-onepath2, 2026-12-25; not run yet).** `dc_strip_plain` takes a rigid mesh with vertex colours when no batch is open: `gs_pvr_vu_run`, rows / planes when they changed, a loop for the batches
plainly inside; `plain_rare` has everything else (first batch drawn, near plane, small, new alpha minimum, depth range, chunk end). 38 lines of code for a mesh against 107 of `strip_run` and its frame (counted in the
traces of b8999956d); `strip_run`'s entries to the bit, and it goes on from the first batch this one does not do. No state records as in hw-onepath: `build_state` changes three header words when only the
texture is another, so a record would hold what `cur` has. Check: `tests/pvr/run_eq.sh`, OLD = 9751a0714's sources against these.
A batch beyond an edge that is also near the eye is left out in `scan` (it went through `plain_rare`), and those at the head of a chain do not end it. `keep` asks the batches of a mesh
near the eye in `dc_near_k` (dc_strip_sh4.c; `tests/sh4/near_k.sh`): the nearest and the farthest depth, and the vertices of the batches that may be cut.
Why batches come to `near_batch` and show nothing (late 0x06, c21b's image, without the meshes that their box drops): 181 of 293, 158 of them with every vertex beyond one edge. The bounds in the packet
do not tell: the least sphere a batch can have rejects 13 of 206, sphere and mesh box together 4 of 181; a box a batch would reject 113 (another converter format).
In an open run of a program that cuts, `scan` looks at such a batch itself (`near_look`, with `dc_near_m`): one that shows nothing is left out, one wholly in front and inside the drawn area joins the chain,
only the others go to `plain_rare` and `near_batch`, which takes the masks from there (`NQ.o`, `NQ.r`). Before the run's first drawn
batch it only leaves out those wholly behind the eye (Phoenix c23b: 468 of 1,064 `plain_rare` calls an update found nothing but that, before and after the first one together). Egg Keeper (c23): 781 batches an update came to `near_batch`, 335 of them showed nothing.
`tests/vu1/far_eq.c` compares by the triangles that can be seen: the entries differ where `near_batch` trims a strip.

### Kernel pairing and vertex pipelining (2026-12-20, ws-kern; exact)
- Flycast's cycle model (core/hw/sh4/sh4_cycles.cpp) is the SH-4's dual issue without latencies: an instruction is free
  when it follows one of another group (FE / LS / EX / BR; MT pairs with anything; CO never), else 1 cycle; plus 5 cycles
  for each of a block's first 3 memory operations (MMU on). tests/vu1/fcost.py
  walks a path through `objdump -d` with that rule (cycles per block) and agreed with the measured ns per vertex.
- SD_NC (dc_sd_nc_*), VU1N_P2S (vu1n_p2_S2 / S1; VU1N_P2 keeps the other variants) and SD_P2V (dc_sd_p2_PIv / Pv; SD_P2
  keeps PI / P): every FE instruction beside an LS / EX / MT one where the code has one; one block with memory
  operations per vertex (the stores of vertex i after the back edge, kept in registers; P2S / P2V: the whole second
  half of vertex k - 1 after the transform of vertex k, which runs in the XF bank); FDIV issued as soon as w exists and
  the |w| < FMIN guard applied to its result afterwards (the division is unconditional: FPSCR enables are 0); P2S /
  P2V keep FPSCR.SZ = 1 in the loop (record written as T Q / S Z / X Y pairs, single moves through FPUL) and clamp
  the fog word in integers (as VU1N_P2 did).  Same float operations with the same operands per value.
- Every FMOV pair is on an 8-byte boundary (K / KP / c, VU memory, skin records, ta_ivb / sd_iv); the 4-byte aligned
  VIF streams (pos, uv, colour) are read with MOV.L / FMOV.S only.  Hardware raises an address error on a misaligned
  pair, Flycast does not.
- P2S takes a guard-band exit after the next vertex's skin: one more N record (index <= n - 1) than before.
- Checks: old vs new kernels linked in one ELF on random batches (|w| < FMIN, guard-band exits, fog beyond both
  clamps, odd stream alignment): nc 8000, p2s 5000, sd_p2 iv 6000 batches, 0 differing.  sdviewta hashes dr d6959ea7,
  corpus d2698325, corpus_nc 4111b28a, dr_bf 8ca59993, asm == C 0, sd-off 0; host sdtest / sdtest_ta pass.
- Measured (flycast, kernel alone, ns per vertex | ns per call): nc PIv 466 -> 340 | 286 -> 360; p2 S2 982 -> 817,
  S1 790 -> 641 | ~490 -> ~560; sd_p2 PIv 576 -> 462, Pv 556 -> 460 | 485 -> 533 / 581.  sdviewta asm ns/v: dr 4038 ->
  3887, corpus 2532 -> 2384, corpus_nc 2754 -> 2630, dr_bf 4135 -> 3985.  Not measured: the game (DR PROF), hardware.
- Hardware only (no latency or cache model in Flycast): FDIV's 12 cycles now overlap independent work; lanes are
  interleaved so that an operand is 3 cycles old where the order allows.  No PREF / MOVCA added.
- SD_NCF (dc_sd_ncf_PI), same design: X(k) in the XF bank (input copies through integer registers, the entry's
  command word by MOVCA.L and its colour word, the A minimum now in a + 148, transform, FDIV, uv ITOF12, the guard
  as a flag in r11), F(k-1) in the FR bank (F word, entry, scan last), clip / Q / S / T moved over as pairs; the two
  halves merged by tests/vu1 scratch DP over the pairing rule.  kdiff ncf: 6000 batches (|w| < FMIN, Q <= ZMIN, both
  scans, both colour modes, odd stream alignment), 0 differing (entries, input, the whole frame); corpus_nc hash
  4111b28a.  fcost: 169 -> 139 cycles per vertex; kernel 848 -> 697 ns per vertex (MMU on).
- kdiff runs with the MMU on since this entry (as the game and sdview: 5 cycles, not 2, for a block's first 3 memory
  operations).  MMU-on ns per vertex: nc PIv 557 -> 386, p2 S2 1072 -> 860, S1 882 -> 687, sd_p2 Pv 647 -> 507 (PIv
  669 -> 588 in that ELF: a 4 KiB page boundary inside the loop ends a block there).
- VU1N_P3KS (vu1n_p3kv_S; the other pass 3 variants keep VU1N_P3K / P3G), same design in one bank (FPSCR.SZ = 1 in the
  loop, no FRCHG): X(k) = N as two pairs, FSQRT, FDIV, n, l; F(k-1) = c = C * (l, 1) under X(k)'s FSQRT / FDIV, every
  constant loaded where it is used (one block holds all 16 memory operations); the C word of vertex k - 2 packed and
  stored there; the tail's branches (FMIN > s -> out of line: n = N * MAXF and l again; colour clamps; l max 0) have
  no memory operation.  fcost 97 -> 75 cycles per vertex (47 FE + 15 for the block, 13 for the tail); kernel 490 ->
  389 ns per vertex, 391 -> 457 per call (MMU on).  kdiff p3s: 6000 batches (FMIN > |N|, zero / denormal / NaN /
  infinite normals, both clamps, l <= 0, n 1..38), 0 differing.  sdviewta at cd56f09c with and without the kernel:
  dr 05aaa055, corpus 3676f8f6, corpus_nc 63b5b7a5, dr_bf d871c621 (the hashes above are older than the ws-ta / ws-gs
  merges), asm == C 0, sd-off 0.
- SD_P2 PI / P (the 48-byte GIF vertices) now SD_P2V with iv 0; the unpipelined SD_P2 macro is deleted.  S T and X Y
  as pairs, Q, Z and F | ADC through integer registers, the colour bytes and lane 3's 0 of vertex k - 1 beside the
  transform's FE instructions in X(k).  PIv / Pv: the same instructions as before.  fcost 139 -> 100 (PI), 134 -> 100
  (P) cycles per vertex; kernel PI 699 -> 499, P 678 -> 502 ns per vertex, per call 557 -> 732 / 572 -> 667 (MMU on).
  kdiff sp2: 12000 batches over Pv PIv P PI, 0 differing.  sdview (GIF path) dr 4360e8bd, corpus 9a468eb8 with and
  without, asm == C 0, sd-off 0, asm ns/v dr 4199 -> 4006, corpus 2709 -> 2574; sdviewta hashes as above.
  A kernel's ns in a kdiff ELF moves with its address (dc_sd_nc_P 407 -> 480 in the nc ELF, code unchanged: a page
  boundary inside the loop ends a flycast block).
- em_batch's vertex loop (dc_vu1_native2.c, 61ab6261 / 7b747471, k3) in assembly: dc_em_k3_I / dc_em_k3_F (native_sh4.s
  DC_EM; the general colour path and packets reaching mem[1008] keep the C loop).  One block per vertex, no pipelining
  (non-FE instructions outnumber FE ones, so pairing alone reaches the bound): constants loaded where used through
  three cursors (VF1-12 and mem[1008-1011] read in place in memory order, the scalars as a stream in dc_em_t), the
  screen history in a caller buffer, FMOV.S only (no alignment contract).  The body is written in its logical order
  and reordered at generation (tests/vu1/pairsched.py, called by gen_native_sh4.py on `! SCHED-BEGIN` .. `! SCHED-END`:
  dependency-preserving list scheduling under fcost's rule; I 362 instructions, 223 -> 184 slots, bound 181).
  fcost 201 cycles per vertex (C loop: 346, ws-ta); kernel against the C loop in the test: I 1667 -> 1009, F 1657 ->
  979 ns per vertex, per call 3065 -> 2117 (MMU on).  kdiff em: 12000 batches (|w| < FMIN, w / x / y outside, both
  clamps, l <= 0, NaN / infinite / huge positions and normals, backface == threshold), 0 differing (packet, flags, q,
  cs, history).  sdviewta corpus_em 284c98f6, sdview corpus_em cb94b16a with and without, asm == C 0, sd-off 0; its em
  batches average 8 vertices (1,630 of 33,197 vertices per pass): asm ns/v 3278 -> 3256.  Not measured: the game.
  FMOV pairs since (FPSCR.SZ = 1 in the loop; VF, E, pos, the constant stream, the ST store and the 16-byte history
  entries as pairs; contract: dc_em_t, hist, VU memory, VF1, mem[1008] 8-byte aligned; rcpb's |w| < FMIN compare on the
  bits; q stored from the body): 316 instructions, 173 slots (bound 158: the FE-rich matrix phases keep 27 FE alone),
  fcost 201 -> 190 cycles per vertex; I 1009 -> 952, F 979 -> 908 ns per vertex.  em_batch copies E into K[48..] only
  for its C loop.  kdiff em 12000 batches, 0 differing; corpus_em hashes as above.
- dc_vu1n_sd_ncf (the C around dc_sd_ncf_PI), per batch on the taken path, callees not counted (fcost, which now walks
  on behind a call through a register): 545 cycles in 24 blocks -> 377 in 12.  One branch for the entry / size / tag /
  cached-constant checks, one test for nk and the frame's constants (ncf_refresh out of line), the F clamp of the
  lazy tail left to nc_tail_run (nct.fq, fa, fb: no clamp branches per batch).  Same output: sdviewta hashes as
  above; asm ns/v dr 4553 -> 4492, dr_bf 4764 -> 4703.
- Its four calls are two: dc_vu1n_fuse_begin (dc_vu1n_fuse_k's checks, gs_pvr_vu_fuse as its tail call; the batch's k
  is dc_vu1n_fuse_kp) and dc_vu1n_fuse_finish (gs_pvr_vu_fuse_done, then dc_vu1n_fuse_end's body); the tag and the last
  vertex's GIF words are written before the join is decided (not joined: nc_batch writes them again).  gs_pvr.c
  unchanged.  dc_vu1n_sd_ncf 377 -> 357 cycles, 12 -> 9 blocks.  Left: gs_pvr_vu_fuse_done as a call (an inline fast
  path needs gs_pvr.c's batch state in a header: asked of ws-gs).
- ncf path per batch (b196p late DR: dc_sd_ncf_PI 5.7 %, dc_vu1n_sd_ncf 2.2 %, dc_vu1n_fuse_finish 1.1 % of 208 ms; about
  2,600 fused batches per frame from the wrapper's share, so ~6 vertices each): kernel 96 cycles per call + 135 per
  vertex (kdiff ncf n 3..6: 2563 / 3262 / 3957 / 4649 ns per call), wrapper 357, callees besides.  Vertex-bound inside
  the kernel (208 instructions per vertex: FE 61, LS 82, EX 51; the VU memory input copy about 19 of them, the TA
  colour word about 20), setup about 40 % of the path.
  - NCFX / NCFF bodies reordered by pairsched.py (gen_sd_sh4.py runs it now; it learned MOVCA.L, SWAP.W, NOT, the
    single shifts, FSRRA, FMAC): 68 -> 65 and 42 -> 38 slots; kernel 697 -> 662 ns per vertex, n 6 call 4649 -> 4457.
    kdiff ncf 6000 batches, 0 differing.
  - dc_vu1n_sd_ncf: the constants test shares the entry branch: 357 -> 336 cycles, 9 -> 8 blocks.
  - sdviewta hashes as above, asm == C 0, sd-off 0; asm ns/v dr 4391 -> 4173, dr_bf 4603 -> 4384 (with ws-mem's SD_P2
    change in between: not this change alone).  meshview_0d does not link dc_vu1_native2.c / dc_sd.c: it never runs
    dc_vu1n_sd_ncf, so the fused kernel has no real-gs_pvr.c test below the game.
  - meshview `s` variants (sh4.mk: dc_sd.c, dc_vu1_native2.c and the VIF1 run loop linked, MV_CORPUS): the fused
    kernel on the real gs_pvr.c, direct vs parser.  meshview_0ds corpus_nc 67,762 entries, dr 88,624: 0 differing
    words, depth fit and VU1 state equal.  Only corpus_nc reaches dc_sd_ncf_* (about 200 batches, 12 vertices each;
    a flipped entry word shows as 204 differing words); the dr corpus takes none.
  - dc_sd_ncf_PI0 for fogmask 0 (the entries' fog word is 0 then; every ncf batch of corpus_nc: PRMODE FGE off; the
    game's share not measured): no F word per vertex, the last vertex's by ftoi4f in the caller; chosen with the
    frame's constants (ncf_fn).  NCFF 38 -> 26 slots; 662 -> 600 ns per vertex, n 6 call 4464 -> 4169.  kdiff ncf:
    3017 of the 6000 batches through PI0 and the caller's F word, 0 differing.
  - Left, exact but not done: the input copy written lazily (needs a flush at the end of a VIF1 transfer: the streams
    are game memory), a fogless variant, the wrapper in assembly (5 of its 8 blocks are call or result boundaries).
  - dc_vu1n_sd_ncf after the kernel without a branch (the F word selected by the fogmask, the depth range written to
    k when npos else to a scratch: each branch was a flycast block), its float copies as words (MOV.L takes a
    displacement, FMOV none), the tag at TOP+112 and k->ndraw stored with the header before the kernel (it writes
    [TOP+2, TOP+2+3n) only): fcost on the taken path 381 -> 332 cycles, 10 -> 7 blocks (2026-12-20, ws-kern).
  - NCFSCAN (the depth-fit scan in dc_sd_ncf_PI / PI0): on the loop's path Q > ZMIN > 0 is known, so the vertex is
    counted and one branch (qlo > Q or Q > qhi; the first vertex: qhi = 0 < Q) goes to .Lfupd, which sorts it as
    before (first / smaller / larger); the rare path makes the Q > 0 test itself.  4 conditional branches per vertex
    -> 1 (fcost 132 -> 131 cycles: flycast charges branches little); kdiff ncf 6000 batches, 0 mismatching, 662 -> 657
    ns per vertex.
  - dc_vu1n_fuse_begin: the converter choice (ta_iv_fn) cached per batch (dc_vu1n_fb_gen, as ta_iv_fuse) and tested in
    the checks' one branch; gs_pvr_vu_fuse(tag, k) (= gs_pvr_vu_fuse2(tag, k, n)) asked through ta_fuse_d as
    ta_iv_fuse's fold path asks it (need n: the known answer, no call, while gs_pvr_vu_fgen and the tag words stand),
    ta_fuse_d's test as one branch: fcost 82 + ta_iv_fn ~45 + gs_pvr_vu_fuse ~100 -> 133 cycles, 4 blocks.
    dc_vu1n_fuse_finish: bf_join (the census and the xgkick / ta_direct / ta_tris / ta_adc counters summed to the
    batch's end, as ta_iv_fuse) for bf_note and the two counters: 155 -> 126 cycles, 5 -> 4 blocks.
- dc_vu1n_sd_drop_iv (sd_fast's and sd_prelit's compact drop test) is dc_vu1n_sd_drop_ta_iv now: the drop test, then
  (not dropped) dc_vu1n_ta_iv as its tail call (3 dropped, 1 taken, 0 neither: one call and one result branch less in
  dc_sd.c).  The entry checks as one branch, then a test with no branch that rejects most batches (xy_out_iv's mask
  over vertices 0 and 1 AND all_adc_iv's vertex 2: both 0 = neither test can pass; x0 x1 y0 y1 of the cached window
  kept as integers in wc.ri), no call on that path (win_pre's refresh, the full tests and ta_drop out of line): the
  test ~320 cycles in ~15 blocks -> 133 in 4 (fcost).
- dc_vu1n_ta_iv -> ta_iv_fuse (the compact packet's fused join): the wrapper's checks one branch (weak symbols' tests
  through an asm barrier), ta_iv_fuse's entry checks and NLOOP test one branch, ta_fuse_d's known-answer test one
  branch, `need` selected without a branch, the fold's zlo / zhi written to a scratch when npos = 0 (as
  dc_vu1n_sd_ncf): fcost on the fold path 86 + 343 -> 70 + 308 cycles, 6 + 18 -> 4 + 15 blocks.
- dc_vu1n_sd_ncf's post-kernel C (the last vertex's GIF words, k's scan fields and depth range, the fogless F word)
  moved into the kernel's end (sd_sh4.s NCFEND, scheduled; PI0 converts the last vertex's F with the fog path, whose
  entry fog word is 0 & fogmask = 0); the per-vertex stores of the colour and F words dropped (the colour bytes come
  from the input qword).  fcost per batch: glue 332 -> 241 cycles, kernel end +~45, loop 131 -> 130 (PI) / 119 -> 118
  (PI0) per vertex; kdiff ncf checks the new outputs against the old C on the reference kernel's frame.
- dc_sd.c sd_6acba9e3: its checks one branch, the taken batch's counters in dc_vu1n_sd_ncf (it returns -1 now; the
  failure paths marked unlikely so the taken path falls into the epilogue): wrapper 90 -> 56 cycles, glue 241 -> 257.
- batch_k after pass 2: dc_vu1_kgen += kc_hit (no branch); the TA attempt as one branch for the usual case (relaxed
  on, no full GIF packet: dc_vu1n_ta_iv), rx_on still read after the GIF words (they may cover mem[220] / mem[221]).
- em_batch (dc_vu1n_61ab6261 / 7b747471; b194p heavy window 2.4 %): every check one branch (gb_okb on the bits, the
  VF26 / VF27 == mem[730] / mem[731] tests as word XORs instead of two memcmp calls, VF16 selected without a branch,
  the program-entry test folded in: 0 still returned for it), em_batch's second nk_get dropped (its callers run it),
  the VF15 / ACC loops unrolled and VF13 / VF14 copied as words, the kernel's argument block and history static
  (per batch only cs, in, out, n, VF1, E, g0 / g1 / g3 written; nk's part again after each nk_build, nk_seq): k3
  assembly path (fcost, callees not counted) ~1440 cycles in ~57 blocks (1256 / 48 with the three 4-pass loops
  counted once) -> 1142 in 23.
- nk (dc_vu1_native2.c's constant block): nk_build without a branch or a copy (lanes and pairs as unrolled word
  copies, the k3 test on the words, gb_okb, a3 through ftoi0c): fcost ~650 (the transposes' 16 passes) -> 331 cycles
  in 5 blocks; a kernel change at the same dc_vu1_kgen rebuilds only the kernel's part (nk_key: fog, 61ab6261's
  viewport; the rest does not depend on the kernel).
- ta_run's scan of the GIF words (ta_scan): one branch per vertex, taken for a new depth extreme only (amin, ndraw,
  npos without a branch; the first / smaller / larger sort as before): the strip loop's conditional branches 9 -> 3
  (2 executed per vertex; fcost 64 -> 60 cycles, 7 -> 2 blocks per vertex).  ta_conv_fb: a joined packet (sum) takes the converter choice cached per batch
  (dc_vu1n_fb_gen, as ta_iv_fuse) instead of ta_iv_fn per packet.
- sd_try (dc_vu1.c) split: the memo hit paths alone (P: CL / WL / stride / UNPACK count constants; S: the shape S
  memo of a program whose batches are shape S), the matcher after both memos missed in `sd_try_miss` (its own frame:
  no miss-path values live across the handler call on a hit); `sd_memo_p` as two stages with a branch between (a
  packet under 20 words goes to the miss path first; the second stage's words are inside the packet once the first
  passed) instead of the pointer selects onto a block of zeros; the hit's length is known nonzero
  (`__builtin_unreachable`: the caller's miss test folds away).  fcost P hit path 291 -> 264 cycles (stats build),
  NOSTATS 288 -> 253 cycles, 12 -> 7 blocks.  SDCHK compares as before (sd_match_c's result kept in statics).
- dc_vu1_vif1_run: a STCYCL 4/4 is tested first at the loop top (one masked compare: the stream-direct attempt without
  the command dispatch's three blocks), and after a taken batch the tail peek is inline for its usual answers (the
  next code a STCYCL 4/4, or none: tail_peek would keep the tail) instead of a call per ncf batch.  Same order of
  effects: STCYCL 4/4 is a command < 0x60 that the old chain reached only at its STCYCL case.
- `dc_vu1_fp_same` inline (dc_vu1.h): the run state it reads (`dc_vu1_in_run`, `dc_vu1_run_fpscr`, set by dc_vu1_run /
  sd_run as before) exported, no call: ta_iv_fuse's fold path fcost 308 -> 300 cycles plus the call, fuse_begin
  133 -> 121 plus the call.  `dc_sd_stats` counters (dc_sd.c, dc_vu1_native2.c) under DC_STAT: NOSTATS (dist) builds
  drop them (sd_c7a466da's compact path 431 -> 393 cycles); the stats builds and tests/vu1/sdcmp.c's readers as before.
- `dc_vu1n_ta_iv` -> `ta_iv_fuse` as a tail call (no frame): ta_iv_fuse's "not this way" exits go on to ta_iv_slow
  themselves (as dc_vu1n_ta_iv did after it returned 0; DC_VU1_PROF's direct count at its joins).  fcost per compact
  packet 70 + 300 -> 39 + 315 cycles.
- `dc_vu1n_sd_drop_ta_iv` (sd_fast's and sd_prelit's compact packet): its usual answer in one frame (`ta_iv_go`): after
  the drop pretest, ta_iv_fuse's fold path inline when nothing is left to decide (fused join on, strip batch open, no
  fan, NLOOP n, FPSCR the VU mode, the batch's converter the ivf_s one -- `tif_fgen` / `tif_fok`, shared with
  ta_iv_fuse --, vertex 2 drawn, `ta_fuse_miss` 0: ta_fuse_d's cached room); else dc_vu1n_ta_iv from the start.  One
  call site (the fold inline once).  sdviewta dr asm 3809 -> 3755 ns/v, C 5019 -> 4964 (stats build).
- One branch on the prelit and fused entries: `sd_fast` (c7a466da / d8dd38e2) tests the handler's format and sk's state
  in its single check (`sd_fast_x` sorts a miss as before: another format -> sd_gen / 0, sk rebuilt -> the handler
  again, else sd_slow_*), fcost 393 -> 332 cycles per packet (NOSTATS); `dc_vu1n_fuse_begin` folds ta_fuse_d's cached
  room into its test (`fuse_begin_slow`: the former body), 121 -> 81.  The back-face census (VU1BF, report only:
  bf_join / bf_note) compiles out with the stats (DC_NOSTATS): fuse_finish 126 -> 108 in dist builds.  sdviewta dr asm
  3755 -> 3694 ns/v, dr_bf 4159 -> 4093.  (sdviewta dr: ~5.3 vertices per packet, so per-packet glue dominates ns/v:
  10 cycles a packet ~ 9 ns/v.)
- dc_sd_ncf_PI / PI0 loop 130 -> 125 cycles per vertex (fcost; kdiff ncf 653 -> 627 ns/vertex, 0 mismatching): the
  scan's new-extreme test is two BT (no memory operation in either flycast block) instead of MOVT / OR / TST and one
  BF; the colour SWAR's h >> 7 is one SHLD (-7 in r0) instead of four shifts; the F word's max(F, 0) is CMP/PZ + SUBC,
  its min(., 4080) SUBC instead of MOVT / NEG, ~F << 20 one SHLD; amin = min(amin, A) by CMP/HI + SUBC.  pairsched
  knows SHLD / SHAD.  kdiff_ncf: the reference's g / k / kalt are its own since a1214288 (ref_end only with
  -DKDIFF_NCF_PRE_END).  sdviewta's corpora barely run this kernel (dr asm 3694 either way); the game's DR does
  (b196p: 5.7 % of samples).
- The fused no-clip glue (dc_vu1n_sd_ncf) without the two calls around its kernel: dc_vu1n_fuse_begin's usual answer
  is tested in the glue's single branch (dc_vu1.h `dc_vu1n_fzc_miss` over dc_vu1_native.c's exported state:
  dc_vu1n_fb_k, dc_vu1n_fzc, dc_vu1n_fb_fgen / fok; a miss calls dc_vu1n_fuse_begin as before), and
  dc_vu1n_fuse_finish's body is the inline `dc_vu1n_fuse_end` (fuse_done, the census in stats builds through the
  exported dc_vu1n_bfp, the k updates, fb_keep into dc_vu1n_fb_last / fb_g / fb_n); dc_vu1n_fuse_finish wraps it.
  fcost glue + begin + finish 438 -> 330 cycles per packet (NOSTATS, gs_pvr_vu_fuse_done not counted).
- More single branches on the prelit path: dc_vu1n_sd_drop_ta_iv's pretest (sd_drop_iv_ok, the cached window wc.ok,
  sd_drop_iv_xy) is one test (wc.ri read whatever wc.ok; wc.ok -= ok), 202 -> 190 cycles to the ivf_s call; sd_fast's
  sphere test conditions (&dc_sd_bound, dc_sd_bound.t, top <= 528) one branch (the weak pointer read through its
  address: area 0 is readable).  The kernels' prologues (dc_sd_p2_*, dc_sd_ncf_PI / PI0: saves, frame loads, setup)
  are SCHED regions: the ALU setup pairs with the memory operations, p2 115 -> 108 and ncf 155 -> 153 cycles to the
  loop.
  The fused glue's quick-test miss calls `dc_vu1n_fuse_begin_slow` (dc_vu1n_fuse_begin without the test just made;
  same answer: its checks are a superset).  sdviewta corpus_nc: 1160 glue entries, 470 quick hits (a packet after
  another program's moves gs_pvr_vu_fgen; a batch's first packet has no cached room).
- sd_6acba9e3 tail-calls dc_vu1n_sd_ncf (no frame: ~45 -> ~15 cycles around the fused glue): the glue's declines
  return `dc_sd_ncf_decline` (dc_sd.c: sd_nc on the batch, as sd_6acba9e3 did after a 0), and the tests' dc_sd_iv_hook
  (weak; DC_SD_TEST builds of dc_sd.c) is called in the glue on a taken batch, one branch-free test.
- vu1n_ta_ivf_s: the amin scan's C word is loaded in the vertex's main flycast block (after the entry's stores; the
  rare / new-extreme stubs load it again before going back) instead of as the first memory operation of the .Lscc
  block: 66 -> 61 cycles per vertex (fcost; the loop's six blocks) on the prelit packets' TA conversion.  Tried: a
  branch-free amin update (cmp/hi, subc, sub, and, add) is 3 cycles worse per vertex in fcost (a serial T chain).
- Per-vertex floors after g25 (fcost, 2026-12-21): dc_sd_ncf_PI 125 cycles = one 116-cycle block of 185
  instructions, 74 of them LS group (53 memory, 6 FP register moves, 10 FPUL transfers), so it is LS-issue bound,
  plus 9 cycles in five branch blocks (the scan's two tests, NCFT, the out-of-BF-reach back edge).  dc_sd_p2_PIv 100
  = 98 + 2.  vu1n_ta_ivf_s 61 = 51 + 10 in five small blocks.  What is left per vertex is the memory traffic
  between the passes: the prelit fused kernel (plan below) removes ivf_s's record loads and its blocks.
- g26: NCFF keeps the scaled X in fr0 (a temporary after its copy fr3) instead of a copy in fr8: one LS move fewer,
  ncf_PI 125 -> 124 cycles per vertex (fcost).  g27: in the loop's NCFF (fw 0) fr1 / fr3 are dead after it (the rare
  and scan stubs read fr2, NCFT reloads fr0-fr3), so Y is scaled in place and X is not copied: 124 -> 123.
- g28: NCFX took each of the 3 position words through an integer register (MOV.L load, MOV.L store to VU memory,
  LDS, FSTS: 4 LS ops); now FMOV.S loads them and stores the input's copy down from in + 12 (@-R1) between two FSCHGs
  (SZ = 0 there: NCFX runs with SZ = 1 pair moves and the stream is only 4-byte aligned; FSCHG is FE group, which has
  slack; pairsched keeps FP operations on their side of it).  6 LS operations fewer per vertex: ncf_PI 123 -> 118
  cycles per vertex (fcost).  FMOV.S copies the bits as LDS / FSTS did.
- g29: the TA conversion loops (VU1N_TAIV: vu1n_ta_ivf_s / ta_iv_s / ta_iv_z) were hand-ordered, not SCHED regions:
  each arm's body from .Lloop to the ZMIN branch is one region now (the common entry-store tail copied into both
  arms; pairsched.py knows LDS.L @Rn+,FPUL).  pairsched: ivf_s 33 -> 28 issue slots, iv_s 28 -> 24, iv_z 30 -> 23;
  fcost ivf_s per vertex 61 -> 55.  ncf: the |w| copy is one pair move (FMOV DR2,DR0, SZ = 1; XF fr0 / fr1 free)
  instead of FLDS / FSTS through FPUL.
- g30: VU1N_P2 (vu1n_p2_* / p2l_*: the lit and prelit pass 2 of dc_vu1_run / batch_k) gets SCHED regions on its
  straight segments (Q to ST / colour, the guard band, the screen and fog words, the GIF stores): pairsched 31 -> 22
  issue slots on the ST / colour segment (P), 28 -> 21 (PI); fcost over ~2,000 instructions p2_P -5.5 %, p2_PI -6.7 %,
  p2_L -2 %, p2l -3.5 %.  Their memory classes hold: in (VU memory) and out (ta_ivb, or VU memory from TOP + 113) never
  overlap.  The other unscheduled loops: VU1N_P3KS's main block (P3SB) is already at pairsched's bound (47 -> 47,
  FE bound), VU1N_P3G / P3K's straight segments gain 0-1 slot between their clamp branches (left as they are), the
  FTRV variants' segment needs FTRV in pairsched.  SD_P2V's SDPX takes the position words as FMOV.S between two
  FSCHGs too (no VU memory copy there): p2 PI / P 100 / 97 -> 97 / 95, PIv / Pv unchanged (FE bound).
- dc_sd_table (now dc_nnmesh_run) per registered batch (fcost, NOSTATS, handler not counted) 257 -> 212 cycles: sd_run's pre-handler
  checks (no tail the handler must see written, FPSCR in the VU mode) join the loop's one per-batch branch (sd_run_fp
  with pre 0 and the loop's FPSCR word); `dc_sd_bound` = {table entry, grid}: the sphere is decoded
  (dc_nnmesh_sphere, the same float operations) only by the prelit handlers that test it, not per batch; *cl / *wl
  (3 / 1) written where the loop takes over or at the end, not per taken batch; one taken-batch counter.
- dc_vu1_vif1_run's STCYCL 4/4 dispatch is one branch (native on, TPC's program index in range, its handler: the
  table read at index 0 out of range; sd_find / native off the rare way), 73 -> 56 cycles to the sd_try call (fcost,
  NOSTATS).  Tried and dropped: sd_try taking sd_run's pre-handler checks into its first branch (memo hit 253 -> 244
  cycles) costs every memo miss 14 cycles in that block, and the sdviewta corpus is ~88 % shape P memo misses
  (corpus +41 ns/v, corpus_em +51 with it).  Without it (the dispatch and the branchless update below): sdviewta dr
  3677 -> 3650 ns/v, dr_bf 4086 -> 4059, the corpora within 6.  nntest's negative controls follow g22: the radius decode
  mutant is in dc_sd.c (it decodes), the end-count mutant drops the count with `nc = nt`.
- dc_vu1_vif1_run's taken stream-direct batch updates CL / WL and the counters for shape S or P without a branch
  (nz bit 31 selects 4/4 or 3/1): the post-batch path to the loop head 57 -> 54 cycles, one block fewer.
- Tried and dropped (g31, reverted): a fused prelit kernel for sd_fast's compact path (dc_sd_p2_PIv / Pv with
  vu1n_ta_ivf_s's entry and scan in the same loop).  Built exact.  Its parts:
  - glue: dc_vu1n_pf_set ran ta_iv_go's checks before the pass, and a copy of k's words per dc_vu1n_fb_gen took the
    scan; after the drop pretest, the join was ta_fold_join;
  - kernel: PFC in the XF bank after T(k), with the Q extremes and the A minimum branch-free;
  - rare cases: one branch out of line; at the first ADC vertex i >= 2 the kernel answered as ivf_s and went on in
    p2's plain loop;
  - test: tests/vu1/kdiff_pf.c, the 3995 joined batches equal.
  It loses per vertex.  p2 holds r1-r14 and both FP banks, and X(k+1) overwrites the whole XF bank, so the entry
  segment reloads every constant (5 FP pairs, 5 integers), the record's words and the scan state (in the frame) per
  vertex: about 120 instructions against ivf_s's 75.
  - Loop region: 277 instructions in 152 issue slots, against p2's 82 and ivf_s's ~40 (which keeps its constants in
    registers; the flycast block penalty shared is only 15).
  - kdiff_pf, PIv: ns/vertex 881 (the two calls) -> 928, per call 1349 -> 961.  At DR's 5.5 vertices per batch that
    is about -130 ns per batch.
  - The step-1 glue (pf_set call, checks moved before the pass) alone cost +566 ns per batch: sdviewta dr 3619 ->
    3722 asm ns/v, dr_bf 4041 -> 4292.
  Not worth more on this cost model.
  - What could still pay: one function that runs p2's loop then ivf_s's loop, sharing one prologue / epilogue
    (about 70 cycles per batch), with the checks kept after the drop pretest.
  - Bigger: sdviewta dr spends about 70 % of its 3,619 ns/v outside the two kernels (VIF walk, sd_fast's entry and
    sphere test, tag / GIF words, drop pretest, ta_iv_go, the fold join, gs_pvr's fuse_done / bf_join).
  - Host counts on the records reaching dc_vu1n_sd_drop_ta_iv:
    | corpus | batches | vertices | ADC at vertex 0/1 | ADC at a vertex >= 2 | Q extreme updates |
    |---|---|---|---|---|---|
    | dr | 15,566 | 85,204 | 0 | 0 | 57 % of vertices |
    | dr_bf | 15,566 | 85,204 | 65 % of batches | 54 % of batches | 57 % of vertices |
    | corpus | 2,572 | 51,562 | 0 | 0 | 40 % of vertices |
- g32, the per-batch path (PC samples of sdviewta dr on the table path, dc_sd_table as the game runs it; the harness's
  copies left out): kernels p2_PIv 22 % + ivf_s 14 %, sd_fast 20 % (fcost 470 cycles a batch: entry checks 118,
  sphere 76, tag / GIF words 60, state 57), dc_vu1n_sd_drop_ta_iv with the fold 12 % (339), dc_sd_table 10 %, the TA
  stub 12 %.  Of the joined packets ta_iv_go sent 31 % to dc_vu1n_ta_iv: ta_fuse_d's cache missed for 24 % (another
  gs_pvr_vu_fgen 2.5 %, a room above the cached one 10 %, the chunk's rest under 2 n + 16 entries 12 %), a closed batch
  3.7 %, the first packet after a begin (tif) 3.5 %.  Changes:
  - dc_vu1n_sd_drop_ta_iv's callers (sd_prelit, sd_fast) have checked n >= 3, NLOOP n of the tag they wrote and no
    cached constant under the packet: of sd_drop_iv_ok only rx_on stays (read after their writes); rx_on 0 goes to
    dc_vu1n_ta_iv (ta_iv_go's answer), so ta_iv_go no longer tests dc_vu1_ta_on, gs_pvr_vu_begin or NLOOP.  fcost of
    the pretest and ta_iv_go's checks 170 -> 148 cycles.
  - ta_iv_go: a cache miss with every other test passed goes on as ta_iv_fuse does after its own tests (ta_fuse_d:
    fuse2, the fold or ta_iv_slow) instead of dc_vu1n_ta_iv from the start (its tests, then ta_iv_fuse's).
  sdviewta asm ns/v (g30 -> g32): dr 3619 -> 3542, dr_bf 4041 -> 3986, corpus 2098 -> 2051, corpus_nc 2619 -> 2602,
  corpus_em 2993 -> 2942; hashes unchanged.
  The remaining cache misses called gs_pvr_vu_fuse2: g33 below.
- g33, fuse2's room rule shared (dc_vu1_ta.h dc_vu1_ta_fuse_room / _room_n, used by gs_pvr.c vu_fuse_n / vu_fuse_full
  and by dc_vu1.h dc_vu1n_fzc_miss): a packet asks max(need, 2 n) + 16 entries of room over the lists; when the unused
  pool chunks alone give that, fuse2's answer (same gate and tag words as an answer that was an entry pointer) is the
  list's write pointer iff its chunk has need entries left.  gs_pvr exports those chunks' entries (gs_pvr_vu_froom,
  set by every fuse / fuse2 answer, constant while gs_pvr_vu_fgen stands: the pool changes only where it moves); the
  cache keeps it with the answer (dc_vu1n_fzc.froom) and now also hits for a room above the cached one or a chunk rest
  under 2 n + 16 (22 % of sdviewta dr's joined packets went to fuse2 for those two).  The former rule (room <= the
  cached room, chunk rest >= 2 n + 16) stays: tests/vu1/ta_stub.c's room rule is its own (froom 0), and near a full
  pool it is the one that holds.  fcost pretest + checks 148 -> 157 cycles (the two terms).  meshview dr on the real
  gs_pvr.c (TA pass): gs_pvr_vu_fuse2 calls 9675 -> 8210 for the same 7262 joins, TA output equal; sdviewta (stub,
  froom 0) within noise (dr 3542 -> 3535 ns/v).  A call saved is ~90 cycles (ta_fuse_d, the call, the fill).
- g34, from the game profile (lap2b59dr: laptop PROF=1 tex-b57 2b59475e, dr_xl.pad; heavy window = updates 240-480,
  PROF windows 12-16, 149.6 ms/frame, 2 % idle).  By area (ms/frame): kernels and their per-batch path 61.4, submission
  (gs_pvr, dc_ps2hw DMA) 31.2, game 27.3, paging 11.7 (the peak window, updates 720-960: 249 ms/frame with 78 ms of
  disc waits for code pages, dc_lzp_decode 10.1), registry 1.0.  Top of this area: dc_sd_ncf_PI 6.55, dc_sd_table
  3.99, dc_vu1_vif1_run 3.67, dc_vu1n_sd_ncf 3.37, sd_c7a466da 2.94, dc_sd_p2_PIv 2.87, vu1n_p2_S2 1.93, ta_run 1.92.
  Reading the samples: flycast takes the timer interrupt only between blocks (rec_x64 slice_loop), so a sample sits on
  the first instruction of the block after the one that used the cycles: a function's entry carries its caller's
  call setup, a call's return address the callee's last block, a loop head the loop body.  Changes (loops that were a
  block per word or per vertex):
  - ta_drop: fb_pv's 16-word copy unrolled (both joins; 0.29 ms/frame over gameplay on the loop head).
  - win_now: the window copies unrolled.
  - sd_drop_iv_rest: after the fresh query, xy_out_iv / all_adc_iv are not run again when x0 x1 y0 y1 are the cached
    copy's bits (xy_out_iv reads only those; the usual case: the cache is the last fresh query).
  - ta_scan (ta_run) and ta_iv_run's scan: the depth-fit extremes by selects (scan_q): every Q compared is > 0 (the FPU
    compare decides that, as before), and for floats > 0 the value order is the unsigned order of the bits; one block
    per vertex (ta_run's scan was the loop body plus a block for the new-extreme branch, taken for ~45 % of vertices).
  Gates: sdviewta hashes unchanged (asm ns/v dr 3535 -> 3544, dr_bf 3984 -> 3943 (the drop path), corpus 2057 -> 2068,
  nc 2600 -> 2613, em 2950 -> 2966: noise but dr_bf), meshview_0ds dr / corpus_nc 0 differing (native us equal), pvrtest
  family equal to the e7578df2 reference.  The game effect needs the next PROF run (ta_run / ta_iv_run serve kicks
  sdviewta and meshview do not time).
- sd_c7a466da / sd_d8dd38e2 (dc_sd.c sd_prelit inlined; b196p late DR 2.1 %): sd_fast, the compact path alone (no
  guess, direct TA on, strip NLOOP n >= 3, no cached constant under the packet, VF16's guard-band words equal to the
  last batch's that passed gb_ok in K[29 31 33]); every check accumulated without a branch (an asm barrier per term:
  gcc otherwise splits the OR into branches and spills it), then the sphere test, the pass (static argument block),
  sd_prelit's compact decisions.  Anything else is sd_prelit's from the start (sd_slow_PI / P, noinline), a vertex
  outside with the compact attempt skipped.  fcost per batch on the taken path (callees not counted): 667 cycles, 22
  blocks, 321 memory operations -> 484, 15, 219.  sdviewta hashes unchanged (dr 05aaa055, corpus 3676f8f6, corpus_nc
  63b5b7a5, dr_bf d871c621, corpus_em 284c98f6), asm == C 0, sd-off 0; asm ns/v dr 3968, corpus 2295, corpus_nc 2656,
  dr_bf 4179, corpus_em 3093.  meshview_0ds corpus_nc / dr 0 differing.
- tests/vu1/pairsched.py: regions may hold nested `.if` / `.else` on macro arguments (`== != < >` too) and macro
  invocations (expanded; no labels): every argument combination is scheduled whole and emitted under `.if` per argument;
  an argument whose invocations give values other than 0 / 1 (VU1N_P2S skin 1 / 2) takes those values; FSCHG is a
  barrier like FRCHG.  Existing regions regenerate byte for byte.  fcost.py follows BRAF through its MOV.W offset.
- SD_P2V (dc_sd_p2_PIv / Pv / PI / P): X(k) + F(k - 1) of the loop, the prologue's X(0) and the last F as regions:
  loop 89 -> 83 / 81 / 82 / 79 slots (PIv / Pv / PI / P), fcost per vertex 104 -> 98, 104 -> 96, 98 -> 98, 98 -> 95.
- batch_k (dc_vu1n_sd_skin, dc_vu1n_sd_lit, the per-code batches): the checks as one branch (asm barrier per term, kc
  rebuilt only when stale and the rest passed), the cull history in a static block (bk_h, lib_path's h0) and copied as
  words into pass 2's arguments and back to VF16 / VF28 / VF29 / Q / I (MOV.L takes a displacement; FMOV none: gcc had
  spilled the addresses), the skin records and pass 2's arguments static (a VLA forced a frame pointer), the last
  vertex's skin out of line (bk_hist2 / 1), the cull history read from pass 2's block.  SKIN pass 1 (bone row pointers
  and the wrap check, 33 cycles per vertex in C) moved into vu1n_p2_S2 / S1 (P2SLA: vertex k + 1's rows computed in
  X(k), integer work beside the skin's FE operations; vertex 0 and the last by C; 0x4000 returned when a row wraps:
  declined as lib_path's TOP > 528 decline, after the tag store); the library path recomputes every record.  P2S loop
  and prologue as pairsched regions: S2 154 -> 152 slots with P2SLA (169 -> 168 fcost cycles per vertex), S1 119 -> 112
  (134 -> 128); per call +8 / +5 (the stack constants).  dc_vu1n_sd_skin per batch (fcost, taken path, callees not
  counted): ~950 + 33 per vertex -> 715 + bk_hist2 122.  kdiff p2s (its batches' bones in a VU memory image; rows > 1020
  for vertices >= 1 now and then): 5000 batches, 0 mismatching (1995 guard-band exits, 649 wrapping-bone declines);
  ns per vertex S1 689 -> 655, S2 864 -> 857, per call S1 679 -> 887, S2 686 -> 791 (the caller's 33 cycles per vertex
  gone instead).
- Not done: dc_sd_match_p (201 of its 305 instructions are EX, which do not pair with each other: fewer calls or fewer
  checks, not scheduling); vu1n_ta_iv_s (already paired); the other VU1N_P3 variants.
## Size
- b5 -> b6: +380 KB in the lead build. Cause: the static entry labels (correctness: MSCNT E+2, BAL/JALR returns, JR
  targets, fall-through; b5 translation in vu1bench: 15 of 364 cases abort on dispatch miss) multiplied by a code-shape
  flaw: every JR/JALR (233 sites) switched over all labels of its chunk. Now a JR switches over its constant targets
  (jr_constants) or the chunk's own BAL/JALR return labels; other targets leave through the dispatcher (`--jr-switch-all`
  restores the old shape). Switch cases: b5 6,667 -> b6 12,761 -> now 6,274.
- Now vs b5 with b5's flags (-O2): +50,098 B (+2.0%, `tests/vu1/gen_cmp.py build-vu1/head/gen build-vu1/gen --objs
  build-vu1/sh4/hd build-vu1/sh4/fm`; fit 40 B per added entry label). `-ffp-contract=off` adds 46 KB (+1.8%) and 1.9%
  flycast time for results identical on flycast (its FMAC is not fused): kept for exactness until FMAC is checked on hardware.
- -Os: -21.9% size, +13.5% time. Unit 0x74FB34 (unit 214, 8 chunks, 1,785 pairs; 91,328 B at -O2 now, 128 KB in the b6
  shape) has no static reference (program table or code): cold, and a removal candidate once VU1MPG traces never show it.

## Hot/cold (COLD=1, docs/MEMORY_FIT.md)
- The mem integration (src/mem/integration.patch, cold.ld rule) passes `--objdir build/obj/vu1` to coldsplit.py with no
  VU1 keep list: all 247 function sections, 2,570,860 B (40 pages of 64 KiB), are cold. That matches boot today: the b9
  boot uploads 4 programs (VIF1 `mpg 4`, 6,432 B) and runs none (`mscal 0`) before it stops.
- Run context: VU1 programs run synchronously inside the VIF1 DMA kick (dc_ps2hw.c dma_run -> MSCAL -> dc_vu1_run) on the
  kicking thread. The only hard-coded VIF1 kick in the game (sw D1_TADR 0x5377A0, sw D1_CHCR 0x537828, func_00537650) is
  in neither the masked set nor the interrupt-handler closure of tests/mem/pinned.py, so a page fault there can block.
  The pager restores the faulting context's FPSCR (VU RZ+DN mode survives a page-in).
- Measure before pinning: dc_vu1.c (vu1use.patch, in the tree) prints `VU1MPG vu1c_<key>` at each program's first upload
  (`VU1MPG unknown key` = upload without a translation), `VU1USE vu1c_<key>` at its first dispatch, and one `VU1CTX` line
  per distinct run context (thread, SR.IMASK, IRQ); tests build with `-DDC_VU1_NO_TRACE`.
  `python3 tests/vu1/vu1_hot.py --loaded --keep build/vu1/hot.txt build/run/serial.txt ...` turns the farthest runs
  into a coldsplit `--keep` list (section names `vu1c_<key>` match coldsplit's `.text.<name>` rule; no coldsplit change)
  and prints resident/cold bytes. Exit 2 = a program ran where a fault cannot block (imask, IRQ, prio-1 intc thread):
  then it must be pinned.
- Layout: coldsplit keeps object order, and vu1c emits chunks in key order, so the 31 multi-chunk units span 72 pages
  (47 if vu1c emitted in unit / EE-address order). That only costs first-use page-ins (~33 ms each), so it is not changed.
- 41,778 pairs but 2,097 unique pair words; 45% of 16-pair windows recur in other chunks: shared-code extraction is the
  remaining large size lever (not implemented).

## Wiring (Makefile / gamelink)
- Stage `build/stamps/vu1`: `python3 tools/vu1_extract.py build/vu1 && python3 tools/vu1c.py --out build/vu1/gen [--entries build/vu1/entries.txt]`
  (depends on `orig/SLUS_218.46`, tools/vu1*.py; ~30 s). Outputs `build/vu1/gen/vu1_gen_00..07.c`, `vu1_gen_tab.c`.
- Compile each generated file with the platform flags + `-O2 -ffp-contract=off -Isrc/platform` (build-vu1/integration.patch;
  objects depend on the generated file and dc_vu1_rt.h / dc_vu1.h) and link with `src/platform/dc_vu1.c`.
- `dc_ps2hw.c`: `dc_vu1_init()` at startup / VIF1 FBRST reset; VIF1 codes through `dc_vu1_vifcode`; EE 0x1100xxxx through
  `dc_vu_ee_ptr` (dc_vumem.h); `dc_gif_stream` non-static.
- Runtime diagnostics: `dc_vu1_stats` (mpg_unknown / dispatch_miss with last_unknown_key / last_miss_key / last_miss_pc);
  with build-vu1/vu1use.patch also `progs_used`, `dc_vu1_prog_calls[]` and the VU1MPG / VU1USE / VU1CTX serial lines.

## Constants sent once (dc_gspacket.c `gp_vu`, 2026-12-27)

A constant packet whose words are the ones sent last to the same VU1 address in the same chain is not built, so nothing of it is walked or compared either. In the c19 traces `put_const` found nothing
changed in 74 % of its calls at Dragon Road, 56 % at Eggmanland: about 110 packets and 80 materials an update. Materials go by reference (0x536980): below.

- **Known tags.** `dc_gp_at` follows the channel's tag pointer over every tag that leaves the constants alone. Any other tag leaves it behind and the next constant finds all slots unknown. The kick clears it.
- **Which addresses.** 0x1F0, 0x1F4, 0x1F8 (2), 0x1FA (2), 0x1FC, 0x3F8, 0x3FC, 0xDA (3), 0x2DA (2). Not 0x3F0-0x3F7: programs keep a stack at 1013-1015.
- **Do programs write them?** A flow analysis of all 247 translated chunks (constant addresses followed through every register) finds one store: 220.z, by the clip library 68b5f971, which only it reads.
  Not proven by it: 1,451 of 10,325 stores go through a register set in another chunk (92 chunks), about 200 in three chunks could not be followed. Native mesh packets hold at most 26 vertices a batch, so their GIF output ends below 218.
- **STCYCL.** The packets left out also set STCYCL 4/4; a native mesh leaves 4/4, a mesh in VIF codes makes all slots unknown.
- **Check.** Builds with statistics send such a packet marked `GP_SAME`; `dc_vu1_packet` compares it and prints "VU1-GUARD constant left out" if VU1 had other words. That line must never appear.
  `tests/asm_c/test_gspacket.sh`: random chains, originals against natives, walked with a model of VU1 memory.
- **Materials by reference** (0x536980 from 0x5363C0 / 0x5363D0, to 0x1F0 / 0x1F4). The game sends a material it changes as a copy (0x536390 / 0x5363A0) and one that stays by reference, read when the
  chain runs. The comparison is made at the draw, so it is right only while nobody writes to a material between its draw and the kick. That is not proven by reading. Builds with statistics send all of them,
  marked, and look at the kick (`dc_vu1_ref_check`): "VU1-GUARD material left out" = VU1 had other words, the picture would be wrong; "VU1 material ... written to between draw and kick" = the assumption is
  broken although nothing went wrong there: find the writer before a build without statistics.
- **What must have run** in a build with statistics, without a VU1-GUARD line and with counts above 0 in "VU1 constants left out" and "VU1 materials by reference": the chains A-F of
  `tests/stage/sweep_chains.txt` (all day, night, boss and entrance stages), Dragon Road, the tutorial with its results, title and menus, pause. The ten places' trace disc (NOSTATS) cannot show it.
