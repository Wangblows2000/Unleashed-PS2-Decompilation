# VU1 (PS2 vector unit) on SH-4

Build time: `tools/vu1_extract.py` finds MPG uploads in `orig/SLUS_218.46` -> `build/vu1/chunks.json`;
`tools/vu1c.py` translates every unique chunk to C (`build/vu1/gen/vu1_gen_NN.c` + `vu1_gen_tab.c`).
Runtime: `src/platform/dc_vu1.c` (VU1 data memory, VIF1 UNPACK/regs/MPG/MSCAL, XGKICK->`dc_gif_stream`).

## Facts
- 254 MPG sites, 247 unique chunks (41,567 instruction pairs), all in the static DMA packets at 0x6FF200-0x753F00 (`ret`
  tag packets, pointer table at 0x76BC80 = SEGA NN per-material program table; 0x6FF200 is the empty E-stub). 216 units
  (chunks of one packet at contiguous addresses, e.g. 256@0 + n@0x100). No MPG tags are built by code (lui/ori scan: none).
- Upload identity: key = FNV-1a over (imm addr, 32-bit words) computed in dc_vu1.c `mpg()`; translated chunk functions are
  `vu1c_<key>`. Unknown upload -> `dc_vu1_stats.mpg_unknown/last_unknown_key` (program skipped, never interpreted).
- MSCAL entries are not in the binary (built at runtime). Labels: 0, branch targets, E-bit+2, BAL/JALR returns. Unknown
  entry -> `dispatch_miss`, `last_miss_pc`; list `<chunkid> <pc>` lines in an entries file and pass `vu1c.py --entries`.
- Cross-chunk control flow: chunk function returns the next absolute pc; `dc_vu1_run` dispatches via `seg_at[pc]`.
  An upload overlapping a loaded chunk invalidates that whole chunk.

## Pipeline model
1 pair/cycle, no vf/vi interlock stalls (results visible immediately); both slots read pre-pair state (lower-first or
snapshot when a pair's lower reads what its upper writes). MAC flag: FMAC writers add/sub/mul/madd/msub/opmula/opmsub only
(not max/mini/ftoi/itof/abs); reader (FMAND) takes the latest writer >=4 cycles older, resolved per reader on the CFG
(delay slots, loops); every reader resolved to exactly one writer (build error otherwise). Clip: immediate (checked for
in-flight reads). Q: latency 7 (DIV/SQRT) / 13 (RSQRT), WAITQ stalls; chunks that read Q while a divide is in flight
(1 chunk) use a cycle counter + pending-Q model, others plain immediate Q. P likewise (3 readers, none premature).
Not modelled: stall cycles, MAC underflow bit, status flag (no readers exist), R register (unused), D/T/M bits.

## Float
vu_div clamps to +-MAXF (no inf), ftoi saturates. SH-4 runs with FPSCR RM=zero + DN (set in `dc_vu1_run`) to mimic VU
truncation/flush; overflow clamp after ordinary ops is NOT emulated (no inf/NaN from data seen in transforms).
4x4 chains `MULAx/MADDAy/MADDAz/MADDw` (w-term from V.w or vf0.w) -> `dc_ftrv()` (SH-4 FTRV via KOS mat_load) when ACC is dead.

## Test
`python3 tests/vu1_ref.py --n 40 --seed N`: Python pair-interpreter (cycle-based MAC/Q pipelines, independent of the static
resolution) vs host-compiled generated C on random state; compares vf/vi/acc/q/p/mem/clip/rc (NaN payloads ignored).

## Wiring (Makefile / gamelink)
- Stage `build/stamps/vu1`: `python3 tools/vu1_extract.py build/vu1 && python3 tools/vu1c.py --out build/vu1/gen [--entries build/vu1/entries.txt]`
  (depends on `orig/SLUS_218.46`, tools/vu1*.py; ~20 s). Outputs `build/vu1/gen/vu1_gen_00..07.c`, `vu1_gen_tab.c`.
- Compile each generated file with the platform flags + `-Isrc/platform` (`-O2`; ~45 s/file single-threaded; incremental,
  independent of game objects, rebuild only when the stage reruns) and link with `src/platform/dc_vu1.c`.
- `dc_ps2hw.c`: call `dc_vu1_init()` at startup / VIF1 FBRST reset; in `dc_vif1_stream` handle every code except
  NOP(0)/DIRECT(0x50,0x51)/unknown through `int n = dc_vu1_vifcode(code, w, nwords)` (n>=0 = data words consumed; -1 =
  not handled); make `dc_gif_stream` non-static.
- Runtime diagnostics: `dc_vu1_stats` (mpg_unknown / dispatch_miss with last_unknown_key / last_miss_key / last_miss_pc).
  Add `<chunkid> <pc>` lines to an entries file for missed MSCAL entries and rerun vu1c.py.
- Tests: `python3 tests/vu1_ref.py --n 30 --seed N` (reference vs generated C), `gcc ... tests/vu1_rt_test.c src/platform/dc_vu1.c`.
