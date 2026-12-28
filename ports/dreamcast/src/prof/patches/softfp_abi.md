# P0: translated PS2 soft-float (libgcc fp-bit) loses the high word of every double

Patch files named here that are not in this directory are in git history (9a988fe64).

Owner of the fix: lead (tools/argmask.py, tools/mips2c.py, tools/gamelink.py, src/game/force_bin.txt).
Replacements: src/game/asm_c/softfp_*.cpp + softfp.h (moved there 2026-12-08, linked with ASM_C=1; was asm_c/softfp/)
plus tests/asm_c/run_softfp.sh (host differential test), tests/asm_c/sh4_bench_softfp.sh (SH-4 benchmark).

## What is wrong
The PS2 game does double arithmetic in software: the libgcc fp-bit routines at 0x00686000-0x0068A000 (no decomp
source, translated from the binary by bin2asm + mips2c). Under the MW/EABI ABI a double travels in ONE 64-bit GPR
(argument a0/a1, result v0). The translation keeps only 32 bits:
- argmask.py does not mark the double arguments wide. __adddf3 (00688A58) spills a0/a1 with `sd a0,0x60(sp)`,
  `sd a1,0x68(sp)`, below its s0/ra save slots (0x70/0x78), and the save_lo rule treats such stores as outgoing
  stack-argument writes. argmask.txt today: `func_00688A58 8 0 0 -` (should be wide `a0,a1`). Same for
  00688AB0, 00688B18, 00688D68, 00688FB8 and the other entry points below.
- mips2c has no 64-bit return: every call site is `r_v0 = (u64)(s64)(s32)f(...)`, so the high word of v0 (sign,
  exponent and the top 20 mantissa bits of a double) is replaced by the sign extension of the low word.
- Decomp callers declare doubles as s32 (s19_func_00539510: `extern "C" s32 func_00688A58(s32, s32)`;
  w15_func_005395E0 passes only p0 to func_00688FB8 and drops the caller's `16.6` argument).
Measured on the host with the translated original code (tests/asm_c/run_softfp.sh, 2,000,000 random operand pairs
plus specials): with normal operands the current ABI gives a wrong result for 1,896,551 of 1,905,702 adds (99.5 %)
and 1,879,172 of 1,905,702 multiplies (98.6 %). Any game logic that depends on a double result (timers converted
with __floatsidf/__floatdidf, compares against constants such as the 16.6 ms frame-time test in func_000D0D10's
wait loop) currently works on garbage.

Entry points (callers among the translated units in build/game/mips2c / decomp files referencing them):
| addr | function | translated caller files | wide args | wide return |
|---|---|---|---|---|
| 00688A58 | __adddf3 | 29 | a0,a1 | yes |
| 00688AB0 | __subdf3 | 32 | a0,a1 | yes |
| 00688B18 | __muldf3 | 40 | a0,a1 | yes |
| 00688D68 | __divdf3 | 33 | a0,a1 | yes |
| 00688FB8 | compare (__cmpdf2 family) | 28 | a0,a1 | no (int) |
| 00689008 | __floatsidf | 21 | - | yes |
| 006863B0 | __floatdidf | 2 | a0 (already wide) | yes |
| 00688688 | __extendsfdf2 (float in f12) | 39 | - | yes |
| 00689188 | __truncdfsf2 | 25 | a0 | no (float) |
| 006890B8 | unidentified, 1 argument | 19 | check | check |
| 006886C8 | pack_d (internal) | fp-bit only | - | yes |
| 00689158, 00688658 | make_dp / make_fp (internal) | fp-bit only | check | check |
86 translated files call at least one entry point. 24 linked decomp units reference them; 20 are already in
force_bin.txt (ABI audit), the other 4 are 00238770, 003FC110, 00539510, 00539600 (add them to force_bin.txt with
reason "passes doubles as s32").

## Proposed fix (translator, all build-time)
1. argmask.py: a `sd/sq aN, off(sp)` below save_lo is a local spill, not an outgoing argument write, when the same
   function later reads the slot (`ld x, off(sp)`) or takes its address (`addiu/daddiu x, sp, off`): fp-bit spills
   the doubles and passes &slot to unpack_d. Cheap fallback: a curated wide-argument table for the rows above.
2. Wide returns (new): a set WRET of functions whose v0 is 64-bit. Detect callers that read the upper half of v0
   after `jal f` (sd/sdl/sq v0, dsrl32/dsra32 v0, v0 forwarded as a wide argument), least fixed point like the
   argument propagation; or curated = the rows marked "yes". mips2c then defines `u64 func_X(...)` returning r_v0 and
   emits `r_v0 = ((u64 (*)(...))&func_X)(...)` at call sites (exactly what tests/asm_c/softfp_wret.py does for the
   test build). Indirect / decomp callers of a WRET function keep working through the low 32 bits in r0 (GCC SH-4
   returns a u64 in r0:r1, low word in r0, so 32-bit callers see the same value as today).
3. force_bin.txt: the 4 decomp units above.
4. Then move src/game/asm_c/softfp/*.cpp to src/game/asm_c/ (gamelink picks asm_c replacements by address, top
   level only; they are in a subdirectory now so they cannot link against the current 32-bit ABI). Their prototypes
   use the wide convention the fix produces: each wide register = two u32 slots (lo, hi), u64 return.

## Replacement code (src/game/asm_c/softfp_*.cpp) and its validation
- add/sub/mul/div: hardware double result, then an error-free transformation (TwoSum; Dekker TwoProduct, splitter
  2^27+1; exact division remainder) gives the exact rounding error, and the result is stepped one ulp toward zero
  when round-to-nearest went away from zero. That reproduces fp-bit's pack_d exactly (truncation of the 8 guard
  bits, i.e. round toward zero). Guarded to operand and result exponents 128..1920 (no overflow/underflow in the
  transformation); everything else (zero, denormals, inf, NaN, huge/tiny) calls the original unpack_d / _fp*_parts /
  pack_d translations, so fp-bit's flush-to-zero, its NaN choice and the "exponent gap >= 64 returns the larger
  operand" rule of _fpadd_parts are kept bit for bit. Independent of FPSCR.RM, and correct with KOS's FPSCR.DN=1.
- compare: native compare when both operands are normal or zero, else the original __fpcmp_parts path.
- __floatsidf: exact by construction ((double)(s32)i).
- Host differential test vs the translated original with the wide ABI: 12,003,655 comparisons (2,000,000 pairs x
  add/sub/mul/div/cmp, specials cross product, __floatsidf), 0 mismatches; 85.6 % of add/sub/mul/div cases take the
  FPU path.
- SH-4 (flycast, emulator numbers), per call, original translated code (gamelink -Os flags) -> replacement:
  add 2077 -> 731 ns (2.8x), sub 2086 -> 813 (2.6x), mul 2036 -> 754 (2.7x), div 5183 -> 829 (6.3x),
  cmp 1269 -> 716 (1.8x); bare FPU double add in the same loop 305 ns. On-target check: 1280 operations, 0
  mismatches against the translated original.
- Not yet replaced: __extendsfdf2, __truncdfsf2, __floatdidf, 006890B8 (correct once the ABI is fixed, just slow).

## Physical-DC checks
- Double precision FPU results with FPSCR.PR switching under KOS (the replacement uses GCC's double code paths).
- Timings above are emulator numbers.

## b5 follow-up (2026-12-08): prototypes, tests, the move, the remaining 4 routines
Checked against the lead's tree (argmask local-spill rule, 'w' column, mips2c WRET, argmask_eff) plus two patches it
still needs (float_return.md):
- `float_return.patch`: __truncdfsf2 returns f32 in f0. Without the patch, mips2c defines it u32 and its callers'
  f0 is garbage. Translated 003CFDD0/00689188 differ from the original in 63,748 of 126,000 results.
- `argmask_struct_spill.patch`: make_dp's fraction a3 is wide. Without the patch, the ORIGINAL __extendsfdf2 is wrong
  for nonzero floats. That is the code b5 runs when ASM_C is off.

Prototypes:
- All 10 replacements (add/sub/mul/div/cmp, floatsidf, floatdidf 006863B0, fixdfsi 006890B8, extendsfdf2 00688688,
  truncdfsf2 00689188) are compiled with `-include sig_new.h`. That file holds the declaration mips2c generates for
  each address from the masks, so any prototype difference is a compile error. **All match.**
- Masks: argmask + both patches + eff link decisions.

Host differential (tests/asm_c/run_softfp.sh, 2 M pairs + specials):
- Under round-to-nearest: 24,586,009 comparisons, 0 mismatches.
- Under round-toward-zero (`SOFTFP_RM=rz`, the game's FPSCR.RM since b4, src/main.c): 24,586,009 comparisons, 0
  mismatches.
- Coverage: the replacements and the real generated callers 00539510, 005395E0, 006D9010 and 003CFDD0, linked once
  against the original and once against the replacements.
- A Python model with exact rationals also confirms the TwoSum / Dekker / remainder truncation stays exact under RZ.
  Under RZ the FPU result is already truncated and the error terms keep their sign.

SH-4 (tests/asm_c/sh4_bench_softfp.sh, flycast, **emulator** ns per call, game FPSCR 0x00040001 = RZ + DN, gamelink
-Os):
- On-target check: 3,584 operations, 0 mismatches.
- Original translated -> replacement, VARIANT=base (tree defaults TRACE=1, ARGSP=all):

| routine | original | replacement | speedup |
|---|---|---|---|
| add | 2299 | 827 | 2.7x |
| sub | 2296 | 909 | 2.5x |
| mul | 2210 | 852 | 2.5x |
| div | 5370 | 920 | 5.8x |
| cmp | 1266 | 693 | 1.8x |
| floatsidf | 1597 | 325 | 4.9x |
| **fixdfsi** | 788 | 459 | 1.7x |
| **truncdfsf2** | 1291 | 410 | 3.1x |
| **extendsfdf2** | 1237 | 330 | 3.7x |
| **floatdidf** | 11650 | 2097 | 5.5x |

- Real callers, whole call: 00539510 8550 -> 4605 ns; 005395E0 1433 -> 881; 006D9010 4973 -> 2021; 003CFDD0 2998 ->
  1198.
- With TRACE=0 + ARGSP=sel (mips2c_trace_argsp.patch) the originals are 4-16 % faster and the ratios change little,
  e.g. add 2119 -> 827, extendsfdf2 1072 -> 330.

Answers:
- **The remaining 4 routines need replacements for speed: yes, and they are done.** They give 1.7x to 5.5x;
  floatdidf (11.7 µs) and extendsfdf2 (39 call-site files) matter most.
- **Moving to src/game/asm_c/ (ASM_C=1 opt-in) needs two things:**
  1. `float_return.patch`, so callers type truncdfsf2 as f32.
  2. `softfp_asm_c.patch` for gamelink. Today argmask_eff drops 'w' for any callee linked as a C/C++ unit, so callers
     would keep only the low word of an asm_c replacement's u64 result. The patch keeps 'w' when the asm_c unit defines
     `extern "C" u64 func_X(`.
- After that, the move is `mv src/game/asm_c/softfp/* src/game/asm_c/`, with softfp.h going along. I own that
  directory and will do it when the lead says so.
- The struct-spill patch is needed by the original code path, not by the replacements: they never call make_dp.

## b6 (merged tree: ret_abi.patch + struct_spill + trace_argsp), 2026-12-08
- In the merged tree, f32 returns come from src/game/fret.txt (ret_abi; 0x00689188 is listed, 0x006890B8 is not and
  returns u32). The 64-bit return flag is kept for native units defining `u64 func_X(` (native_ret64), which covers
  these files.
- Masks: tools/argmask.py of the merged tree, then link-aware column 4 (build-sh4/am/argmask_b6_eff.txt).
- **All 10 prototypes match** what tools/mips2c.py now generates; each replacement is compiled against the generated
  declaration.
- run_softfp.sh, 2 M pairs: 24,586,009 comparisons, 0 mismatches, under round-to-nearest and under round-toward-zero.
- The tree translator's own callers (003CFDD0 + 00689188): 0 of 126,000 f0-return results differ (ret_abi fixed it).
- **Moved:** `src/game/asm_c/softfp/*` is now `src/game/asm_c/softfp_*.cpp` + `softfp.h`. The move is opt-in, so
  the default build is unchanged.
  - The 10 files compile with gamelink's native-unit flags (mwret plugin, DECOMP_FLAGS) against the generated
    prototypes.
  - softfp.h has no address, so gamelink ignores it.
  - tests/asm_c/run.sh now skips softfp_* files. It also gained mips_resolve_w for the merged mips2c and still reports
    0 mismatches.
