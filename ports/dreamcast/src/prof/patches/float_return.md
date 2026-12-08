# P0: float returns (f0) of binary-translated functions are dropped; make_dp loses the double fraction

Patches (against the current tree incl. the lead's uncommitted soft-float edits; apply in this order):
1. `float_return.patch` — tools/argmask.py column 6 `f` + tools/mips2c.py FRET.
2. `argmask_struct_spill.patch` — tools/argmask.py local-spill rule (on-stack struct).
Then `mips2c_trace_argsp.patch` (size/speed, mips2c_codesize.md) and `softfp_asm_c.patch` (ASM_C=1 soft-float
replacements, softfp_abi.md). All four apply in sequence with `patch -p1` from ports/dreamcast (checked).

## 1. Float returns
mips2c types a definition's return from source declarations (DECL_FLOAT_RET) or a float_ret argument only.
- bin2asm files have no declarations. A function translated from the binary that returns its result in f0 is
  defined `u32`, and the local f0 is lost.
- Call sites guess with f0_read_after. The guess stops at any branch, including `jr ra`. It also has false positives
  on delay-slot reads, e.g. func_000ED2F0.
- In build/game/mips2c, 78 functions with 1544 call sites disagree between definition and call. Examples:
  __truncdfsf2 0x00689188 (43 sites) and func_00167660 (393).

Fix:
- argmask marks a function `f` (column 6) when a caller reads f0 after `jal X` before writing it. The scan is linear
  through conditional branches, over the whole extent.
- It propagates the mark through `jal g ... jr ra` when f0 is still intact, and through tail `j g`, to a least fixed
  point.
- mips2c then defines `f` functions as `f32` and types every direct call to them as a float call. If argmask knows a
  callee and does not mark it `f`, the call is not a float call; this removes the delay-slot false positives.
- Result: 295 functions are marked `f`.

Evidence (tests/asm_c/run_softfp.sh, real code from the binary, host):
- Callers 003CFDD0 and 00689188 translated by the tree's mips2c: 63,748 of 126,000 f0-return results differ from the
  original.
- With the patch: 0 differ.

## 2. Struct spill (make_dp 0x00689158)
The lead's local-spill rule treats `sd aN, off(sp)` below save_lo as a local spill only in two cases: the exact
offset is read back, or its address is taken.
- fp-bit make_dp builds an fp_number at sp+0: `sd a3, 0x10(sp)` stores the 64-bit fraction, and `daddu a0, sp, zero`
  passes the struct to pack_d.
- Only offset 0 is address-taken, so a3 is not marked wide and the call passes `(u32)r_a3`.
- As a result, the original __extendsfdf2 returns ±0 for every nonzero float. Before the fix the host test showed
  85,201 mismatches and 1,249 wrong results in caller 003CFDD0.
- **Without ASM_C this is the code the game runs in b5:** every float->double conversion through 0x00688688 gives 0.

Fix: once an sp address is taken at t, every slot at or above the lowest taken t is local. Changed rows over the
whole binary (argmask.txt diff):
- `func_00689158 8 0 0 - w` becomes `a3 w` (make_dp).
- `func_006E5DE8 8 8 0 -` becomes `a2`: the same pattern, a {u8, u64 a2, u64} struct at sp+0 passed in a1.

## Result
Masks: argmask (both patches) + gamelink's eff link decisions. Translator: mips2c with float_return. Host
differential test, 2,000,000 pairs: 24,586,009 comparisons, **0 mismatches**. Coverage:
- every replaced routine;
- the original fp-bit through its real generated callers 00539510, 005395E0, 006D9010 and 003CFDD0.
