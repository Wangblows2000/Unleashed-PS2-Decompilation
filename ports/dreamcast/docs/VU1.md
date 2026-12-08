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
- Trace a divergence: `make -f tests/vu1/Makefile trace ONLY=<chunk>`, `build-vu1/vu1diff_tr ... -u U -e E -x R3 -t`,
  `python3 tests/vu1/trcmp.py`.
- Variants: `make -f tests/vu1/Makefile B=build-vu1/x VU1C_FLAGS="--ftrv --acc-cfg --ftrv-ext --ftrv-cache" all`.

## SH-4 benchmark (tests/vu1/sh4.mk, flycast)
`vu1diff -D` records the R-mode cases (registers, non-zero data words, the host translation's result hashes, VU pairs
executed); `vu1bench.c` replays them on the SH-4 build (min of 5 timed runs per case, GIF output only hashed) and checks
the result hashes. `bench_report.py` -> per-chunk ns, ns per VU pair, A/B ratios, sizes.

## Wiring (Makefile / gamelink)
- Stage `build/stamps/vu1`: `python3 tools/vu1_extract.py build/vu1 && python3 tools/vu1c.py --out build/vu1/gen [--entries build/vu1/entries.txt]`
  (depends on `orig/SLUS_218.46`, tools/vu1*.py; ~30 s). Outputs `build/vu1/gen/vu1_gen_00..07.c`, `vu1_gen_tab.c`.
- Compile each generated file with the platform flags + `-Isrc/platform` (`-O2`) and link with `src/platform/dc_vu1.c`.
- `dc_ps2hw.c`: `dc_vu1_init()` at startup / VIF1 FBRST reset; VIF1 codes through `dc_vu1_vifcode`; EE 0x1100xxxx through
  `dc_vu_ee_ptr` (dc_vumem.h); `dc_gif_stream` non-static.
- Runtime diagnostics: `dc_vu1_stats` (mpg_unknown / dispatch_miss with last_unknown_key / last_miss_key / last_miss_pc).
