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
- Cross-chunk control flow: chunk function returns the next absolute pc; `dc_vu1_run` dispatches via `seg_at[pc & 0x7FF]`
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
Conditions: flycast-headless (saturncast), RAM32=1, `reicast_emulate_framebuffer=enabled`, one emulator. Flycast time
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
pass 2, direct TA path ("Direct TA path" below). Tests build against `VU1_SRC` (default src/platform).

Why: on flycast the translated programs cost 4.5 us per corpus vertex (kick), so VU1 + GS takes 10-12 us per vertex.
That is about 3,000 vertices per 30 fps frame. The kernels cover the 6 programs the Ninja mesh draw uses.

Dispatch (dc_vu1.c):
- `dc_vu1_run` looks up the program's key once per program slot in `dc_vu1_natives[]` (weak, sorted).
- At each dispatch it calls `fn(&dc_vu1, pc)` before the translated chunk. Return values:
  - -1: the batch is done. GIF packet in VU memory, XGKICK, and VF16 / VF28 / VF29 / Q / I / VI6 / VI7 / TPC as the program leaves them.
  - 0: pc is not a batch entry (e.g. the MSCAL 0 init). The translated program runs.
  - 1: the kernel hands the batch back. The translated program (and the library clipper) runs it, and nothing it reads was changed.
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

Kernel = batch(), parameterised per program:
- Prechecks hand the batch back (1) when any of these holds:
  - the vertex count is outside 1-26, or the header is not `n*208`;
  - the output or clip area does not fit;
  - a guard-band limit is outside the exact direct-compare range (`gb_ok`);
  - VF0.w != 1;
  - a colour cap is >= 2^30;
  - a bone's 4 rows wrap VU memory;
  - any vertex is outside the guard band. The program would call the clipper for this case.
- Constant cache (`kc`): the prechecks above that read constants (upper guard band, VF0.w, caps) and the pass-2 /
  pass-3 constant tables are built once and reused while `dc_vu1_kgen` and the kernel are unchanged. dc_vu1.c bumps
  `dc_vu1_kgen` on every translated run (all VF / VI changes outside the kernels), reset, EE access to VU1 memory, and
  any UNPACK that reaches qwords 218-219, 730-731 or 1016-1019 (upper bound of the CL / WL pattern, no division); the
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
- Pass 3 (SH-4 asm `vu1n_p3_*`, lit only): clamp(C * max(L * (n, 1), 0)), the cap, then FTOI0.
- Then XGKICK of the packet, or pass 4 (SH-4 asm `vu1n_ta_s` / `vu1n_ta_z`): the packet straight into the TA pool
  ("Direct TA path" below).
- Exactness:
  - Every float operation is the program's, in its order, under the VU1 FPSCR (RZ + DN set by dc_vu1_run).
  - There is no FMAC in passes 1-3: the file has `#pragma GCC optimize("fp-contract=off")` and passes 2 / 3 have no
    fmac. Pass 4 (direct TA) is GS -> PVR conversion, not VU arithmetic: it uses fmac exactly where gs_pvr.c's compiled
    conversion does (`__builtin_fmaf` / asm fmac), in the caller's FPSCR.
  - `fsqrt` is inline, because sqrtf would be a libm call.
  - Products by VF0.w = 1 are dropped, which is exact.
- Not written: the skinned programs' in-place vertex rewrite and the clip array at TOP+192. Only the program and its
  clipper read them; a handed-back batch reruns the program from the untouched input.
- Asm source: `tests/vu1/native_sh4.s`. `python3 tests/vu1/gen_native_sh4.py [VU1_SRC]` writes `dc_vu1_native_sh4.c`
  (a top-level `__asm__`, so no Makefile rule). Host builds use the C passes, with the same operations.
- `-DDC_VU1N_ASM=0`: C passes on SH-4 too.
- `-DDC_VU1N_FTRV=1` (not the default): the pass-2 clip transform uses FTRV, with XMTRX loaded once per batch. This is
  not exact; see the tolerances below.

Exactness evidence:
- Host `make -f tests/vu1/Makefile mesh` (meshrun -N): native vs reference interpreter on every batch. 1,868 native runs,
  0 mismatches, and GIF bit-identical to the translation.
- Host `mesh_close`: corpus_close.vmc, camera at 0.8 radii, yaw 0.6.
  - 1,350 native and 518 handed back (clipper), 27,630 GIF vertices, bit-identical.
  - Also identical with all VU memory poisoned (-P). The clipper's 1,536 "uninit" reads are the w lane of clip-array
    entries the program stored as xyz, and they are discarded.
- SH-4 flycast `meshview_<n>` measures every mesh both ways from the same VU1 state:
  - 33,197 vertices, 0 differing GIF words; meshcheck 114/114 hashes equal to the host.
  - Close variant `c`: 0 differing words, 518 handed back.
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

UNPACK fast path (dc_vu1.c `unpack`): STMOD 0, vl != 3, CL >= WL, which covers every mesh UNPACK. It uses an element
counter instead of `/` and `%`, per-format loops, and a decoded write mask. The corpus UNPACK cost drops from 103 ms to
20 ms per pass on flycast, which helps the translated path too.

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
- Pass 4 writes the entries (asm `vu1n_ta_s` STQ modes 1 / 2, `vu1n_ta_z` mode 0; C on the host and with
  `DC_VU1N_ASM=0`). At a pool chunk end the asm returns and C does that vertex with `gs_pvr_vu_grow`.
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
- last.png direct vs parser (`_` vs `u`, `x` vs `xu`): 0 differing pixels for Sonic and stg174, untextured and textured
  (`x`: 64x64 RGB565 checker bound at TEX0, MV_TBP). Also 0 against HEAD's phase-1 build.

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

Findings:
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
