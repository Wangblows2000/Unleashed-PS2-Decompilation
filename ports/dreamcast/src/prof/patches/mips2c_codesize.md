# Code-size wins in the build (proposals for the lead; build-snap 93fa61db)

.text is 12.21 MiB (tools/prof/codesize.py). mips2c translations are 7.87 MiB of it (64.5 %, 12,326 functions);
VU code 2.50 MiB; decomp 1.41 MiB.

Measured on 308 units: every 40th file of build/game/mips2c, compiled with gamelink's flags for translated units
(tools/prof/csz_sample.sh), base 155,931 bytes.
| change | sample | applied to 7.87 MiB | speed (soft-float bench, emulator) |
|---|---|---|---|
| drop the prologue `dc_trace[dc_trace_i++ & 31] = ADDR` store | -6.39 % | ~0.50 MiB | part of -10 % |
| drop `dc_mips_argsp = (u32)r_sp;` before calls | -6.70 % | ~0.53 MiB | part of -10 % |
| both | -13.11 % | ~1.03 MiB | -10 % time |

1. **dc_trace: implemented, `mips2c_trace_argsp.patch` (Makefile `TRACE`, default 1).**
   - `TRACE=0` drops the per-function `dc_trace[dc_trace_i++ & 31] = ADDR` entry store. dc_trace_dump in fault
     reports then has no entry trace.
   - Plumbing: Makefile exports `MIPS2C_TRACE`. gamelink writes build/game/mips2c_cfg.txt, rewritten only when it
     changes, and every translated unit depends on it, so a flip re-translates and recompiles the translated units only.
2. **dc_mips_argsp, selective: implemented, same patch (Makefile `ARGSP`, default `sel`; `all` = old behaviour).**
   - mips2c skips `dc_mips_argsp = (u32)r_sp;` before a direct call when two conditions hold:
     - the callee's mask row has column 4 = 0 (argmask's port of mips2c's inoffs rule over the callee's extent);
     - the callee is not an xargs.h name.
   - Indirect calls, PTMF helpers, computed tail calls and callees without a row always publish.
   - gamelink's argmask_eff keeps 0 only for callees the link uses as translations (bin2asm or asm decomp units).
     SDK aliases (dc_sifrpc.c reads arg 9 through dc_mips_argsp), decomp C/C++ units and asm_c replacements get 1.
   - Callee guard: a translated body that copies incoming stack args while its own row says 0 emits `#error`, so the
     two sides cannot drift silently.
   - Current build/game/mips2c: 68 functions copy stack args; all 68 have column 4 = 1, and 0 rows disagree.
   - Test: tests/asm_c/run_argsp.sh, using real code. The caller is func_008424B0, which passes args 9-13. The callee
     is func_00553B30, which reads arg 9 at incoming +0.
     - Selective and always-publish builds both give the right args.
     - Negative control: the callee row forced to 0 makes the caller skip the store, and the callee reads the poison
       area 0xDEAD0009. The test detects this, so it catches a wrong omission.
     - A lying row trips the guard. TRACE=0 removes exactly one line.

Measured on the 308-unit sample, re-translated by the patched mips2c from the original sources (tools/prof/csz_m2c.sh:
tree mips2c + float_return + struct_spill + this patch; link-aware masks from tools/prof/eff_linkaware.py; gamelink
flags), base 158,903 B:
| variant | sample .text | applied to 7.87 MiB of translations |
|---|---|---|
| TRACE=0 | -6.21 % | ~0.49 MiB |
| ARGSP=sel | -2.32 % (dc_mips_argsp stores 1594 -> 986) | ~0.18 MiB |
| both | -8.63 % | ~0.68 MiB |
Speed, SH-4 soft-float bench (flycast, emulator ns per call; tests/asm_c/sh4_bench_softfp.sh, VARIANT=base vs fast).
The translated original fp-bit library and callers get 4-16 % faster:
- add 2299 -> 2119;
- cmp 1266 -> 1058;
- caller 003CFDD0 2998 -> 2523;
- floatdidf 11650 -> 10707.
Their .text is 5388 -> 4304 B.

Why the selective gain is small: of the whole build's 85,091 stores (build/game/mips2c), 14,857 are indirect or
unmasked, and the patch skips 23,941 (28 %). The other 46,293 target callees linked as decomp C/C++.
- **Proposed next step (not in the patch):** also skip the store before decomp C/C++ callees. That would skip 60,619
  stores (71 %). On the sample (410 stores left instead of 986): .text -4.37 % instead of -2.32 % (~0.34 MiB), so
  with TRACE=0 about -10.6 %.
- GCC-compiled decomp code never reads dc_mips_argsp. The only readers are src/platform/dc_sifrpc.c (SDK alias, still
  forced), dc_xargs.c (sets it itself) and dc_ps2k* (save/restore).
- **Now a patch: `argsp_native.patch`** (gamelink only, on the merged b6 tree).
  - `argsp_reader(a, ss, sdk)` forces column 4 = 1 only in three cases: SDK aliases, addresses with no unit (trap
    stubs), and native units whose source names dc_mips_argsp.
  - Translations and decomp C/C++ keep argmask's value.
- **Proof** (tools/prof/argsp_readers.py, over 25,279 linked objects of the current build):
  - 9,101 translated objects reference `_dc_mips_argsp`.
  - 5 platform objects reference it, each with a known role: dc_mips_rt defines it; dc_xargs publishes its own slot;
    dc_sifrpc reads arg 9 (an SDK alias, so its row is forced); dc_ps2k_intc and dc_ps2k_thread save and restore it.
  - 0 native decomp or asm_c objects reference it.
  - 0 decomp or port game sources name it outside comments.
- **Test** (tests/asm_c/run_argsp_native.sh, PASS):
  - The rule gives the right answer on real inputs: an SDK alias, a missing unit, a bin2asm unit, 267 decomp units,
    16 asm_c units, dc_sifrpc.c and two stand-ins.
  - At runtime the real translated caller func_008424B0 calls func_00553B30 linked as a native unit.
    - A decomp-like callee: the store is skipped and the register args are intact.
    - A dc_sifrpc-style reader: its row is forced, so the caller publishes and arg 9/10 arrive correctly.
    - Negative control: the same reader with the row left unforced reads the poison value 0xDEAD0009, and the test
      detects it.
3. **VU1 microcode at -Os instead of -O2.** On vu1_gen_03.c: 271,680 -> 222,040 bytes (-18.3 %, ~0.46 MiB over
   2.5 MiB).
   - Speed is not measured: VU1 does not run yet in the reachable boot window (GS-PVR frames 0).
   - Decide this with tools/prof/inject.py once gameplay renders. Hot transform loops may prefer -O2.
4. **Unchanged.** Keep decomp at -Os. On the soft-float bench, -O2 for translated code was 11 % slower and larger.

Hot code is small, so size work does not trade against the hot paths found so far:
- view_convert: 3,488 bytes (+68 with the division patch).
- fp-bit parts: 112-628 bytes.
- Squirrel helpers: under 0.5 KB each.
- SQVM_Execute: 88 KB, the only large hot function.

## Round 3 (2026-12-08): where the translated bytes go, and three behaviour-identical patches

Sample: the same 308 units (build-sh4/csz/list.txt), re-translated by tools/prof/csz_m2c.py with the tree mips2c,
masks build-sh4/am/argmask_b6_eff.txt, MIPS2C_TRACE=1 MIPS2C_ARGSP=sel, gamelink flags: **155,067 B** .text.

### Attribution (tools/prof/csz_attr.sh; each variant removes one construct, NOT behaviour-preserving)
| construct | variant | units (base B) | delta | share |
|---|---|---|---|---|
| 8+8 marshalling at full-arity call sites: float args f12-f19 (passing them + keeping them live / spilled) | nof | 77 (38,852) | -8,064 B | -20.8 % |
| same, floats + stack ints t0-t3 | args4 | 77 (38,852) | -13,112 B | -33.7 % |
| 64-bit register shadows in compares / slt / movz (patch 1 below) | p1 | 308 (155,067) | -5,384 B | -3.5 % |
| sign extension of 32-bit results `(u64)(s64)(s32)` | zext | 77 (38,852) | -788 B | -2.0 % (after patch 1: -0.25 %, 14 units) |
| run-time resolve call per indirect call | resolve | 66 (19,404) | -352 B | -1.8 % (~0.6 % of the sample) |
| delay-slot re-emission at ds labels (212 in the sample, all in 6 units) | nods | 6 (27,264) | -700 B for 159 removed | <= 0.45 % of the sample |
Spill / reload of r_* across calls has no separate variant: the dominant spill is f12-f19 kept alive for 8+8 calls
(base: 2,413 `fmov.s @(r0,r15)` loads), already inside nof. Whole build (build/game/mips2c): 77,852 direct call
sites, 35,120 of them pass 8+8 (full row, no row, or named callee).

### The patches (each alone against the tree; they stack: all three = -11,380 B, -7.34 %, ~0.58 MiB)
| patch | sample .text | applied to 7.87 MiB | whole build |
|---|---|---|---|
| mips2c_cmp32.patch (mips2c) | 149,683 B, -5,384 B, -3.47 % | ~0.27 MiB | all translated compares on proven sign-extended registers |
| argmask_proto.patch (gamelink, on argsp_native.patch) | 150,067 B, -5,000 B, -3.22 % | ~0.25 MiB | 1,883 decomp rows narrowed + 35 SDK rows; 6,000 8+8 sites narrowed |
| mips2c_named.patch (mips2c) | 154,063 B, -1,004 B, -0.65 % | ~0.05 MiB (sample has 80 named direct sites; the build has 5,872, so likely ~0.1 MiB) | 870 named 8+8 sites narrowed, named definitions get their row |
| all three | 143,687 B, -11,380 B, -7.34 % | ~0.58 MiB | |
Dropped: mips2c_sxhi.patch (hi/lo pseudo-registers in the sign-extension dataflow): +12 B on 167 units.

1. **mips2c_cmp32.patch: 32-bit compares on proven sign-extended registers.**
   - mips2c keeps every GPR as u64. For a sign-extended value, 64-bit ==, != and signed < equal their 32-bit forms,
     and unsigned < equals (u32) <. On SH-4 the 64-bit forms cost a pair compare (subc / cmp/hi chains).
   - `sx_states()`: forward must-dataflow over the function body (meet = AND). A bit per GPR and hi/lo pseudo
     registers says "provably sign-extended here". It models delay slots, likely annulment, ds labels, jump tables
     and calls (v0 sign-extended unless a WRET callee). Entry: every argument register except WIDE (64-bit) params.
   - Narrowed: beq/bne/beqz/bnez/blez/bgtz/bltz/bgez conditions, slt/sltu/slti/sltiu (immediate in s32 range),
     movz/movn. MIPS2C_CMP32=0 restores the 64-bit forms.
   - Instruction mix on the sample: subc 402 -> 146, compares 3390 -> 2832, branches 4710 -> 4247.
2. **argmask_proto.patch: native-prototype argument masks (gamelink).**
   - argmask rows come from MIPS liveness of the original binary. A decomp callee whose MIPS body reaches a computed
     jalr gets the full 8+8 row, but the GCC definition linked for it reads only its declared parameters.
   - Rule: for a row whose address links the decomp C++ unit (one `extern "C"` definition of func_<addr>, every
     parameter and the return a 32-bit scalar), the row becomes min(row, prototype) per class. Rejected: asm / MW /
     family units, xargs names, structs or unknown typedefs by value, aggregate returns (hidden result pointer),
     64-bit types, varargs, function pointers.
   - SDK aliases had no row at all (argmask.py omits them, so every call to strcmp / memset / dc_sceSif* passed 8+8;
     724 sites in the build). They get the replacement's prototype: ISO C for the libc names, the src/platform C
     definition otherwise. Column 4 = 1 (always publish dc_mips_argsp, as argsp_reader requires).
   - SH-4 ABI property this relies on (tests/asm_c/abi_prefix_check.py, kos-c++ -Os -m4-single -ml): the k-th int /
     k-th float parameter of ANY declared order sits where the universal (u32 x8, f32 x8) list puts it
     (i0-3 = r4-r7, i4-7 = @(0..12,r15), f0-7 = fr5 fr4 fr7 fr6 fr9 fr8 fr11 fr10). 481 prototypes (all grouped
     (ni, nf) plus 400 random interleavings), 3,966 parameters: PASS. So the narrowed call fills every location the
     callee reads with the same value.
   - Guard: after the closure the address must still link that native object (first strong definition of func_<addr>
     and of its symbols.txt names). A data-shadow / no-entry-symbol bin2asm fallback or an earlier duplicate
     definition is written to build/game/argmask_proto_excl.txt, and gamelink re-runs once (translations depend on
     argmask_eff.txt; GAMELINK_PROTO_RERUN bounds it at 3). Simulated: 2,034 rows narrowed at eff time, 17 excluded
     once. Against the link of 2026-12-08 06:43 (tools/prof/argmask_proto_eff.py): 1,881 decomp rows narrowed (1,624
     of them from 8+8), 113 rejected (prototype not 32-bit scalar), 35 SDK alias rows added, 9 SDK rejected.
   - GAMELINK_PROTO_MASKS=0 disables it. Offline application to any argmask file: tools/prof/argmask_proto_eff.py.
3. **mips2c_named.patch: symbols.txt names take the row of their address.**
   - mips2c keyed MASKS by func_<addr> only (WIDE and WRET were already aliased), so `jal sq_pushobject` and every
     other named callee got the universal 8+8 call and always published dc_mips_argsp. Named definitions declared
     8+8 parameters.
   - Now names alias the row (call site and definition). It is the same row every func_<addr> caller already uses,
     so it is the existing masked-call assumption, not a new one. MIPS2C_NAMED=0 restores the old output.

### Proofs
- test_rules (tests/asm_c/run_rules_patched.sh, GAMELINK= for the gamelink patch): new sections 11 (cmp32, 13
  checks), 12 (named, 6), 13 (proto: rule accepts / rejects 19 prototype shapes, SDK rows on the real platform
  sources). Rebased on the tree of 2026-12-08 06:57 (gamelink warm start, test_rules section 10): tree 42 ok; cmp32
  55, named 48, proto 61, argsp_native + all three stacked 80 ok, 0 failures each. The tree translator fails the
  named checks. argmask_proto.patch is stacked on argsp_native.patch (both touch the argmask_eff loop); the variant
  against the plain tree is build-sh4/tp/proto7/argmask_proto_tree.patch (61 ok).
- Byte-exact differential harness (tests/asm_c/run_m2cdiff.sh): the sample translated by the reference and the
  patched translator, both rewritten identically for the host, run from 300 random register / memory states per
  function; return, call trace (callee, every argument, dc_mips_argsp), memory, MIPS frame and dc_* globals compared.
  - Harness fix found by the first run: the MIPS frame region was committed memory, so a wild store of one run
    leaked into the next (func_005EB550 heap sift with a random index). It is now lazy like all other memory.
    Self-control (A against A, M2CDIFF_SELF=1): 50,100 runs, 0 mismatches.
  - Callee view (M2CDIFF_VIEW): for narrowed callees the stubs record the arguments the callee reads (its
    prototype / row), so a narrowed call compares equal iff those values are equal.
  - Reference-only null-page read faults: narrowing drops the computation of arguments the callee never reads,
    including their loads. On a random state where such a load reads the null page (unmappable on the host) the
    reference faults and the patched code completes (func_004D6FE0: `lw a0, 0(v0)` for func_000FCCB0(void)). These
    runs are counted separately, not compared; on every state where the reference itself is defined the two agree.
    A one-sided fault of the PATCHED side, or a write fault, still fails, and the reference's call trace up to its
    fault must be a prefix of the patched trace. The other seeds of the same function still compare byte-exact.
  - Results (300 seeds per function; logs build-sh4/m2cdiff/*.log, *.final.log):
    | run | functions | mismatches | compared byte-exact | ref-only null reads |
    |---|---|---|---|---|
    | self-control (base vs base) | 167 | 0 | 29,550 in 164 functions | - |
    | cmp32 | 167 | 0 | 29,550 in 164 functions | 0 |
    | named (callee view) | 17 | 0 | 2,603 in 17 functions | 0 |
    | proto, decomp + SDK (callee view) | 52 | 0 | 9,481 in 50 functions | 68 (func_004D6FE0) |
    | all three (callee view) | 177 | 0 | 32,119 in 173 functions | 65 (func_004D6FE0) |
    | negative control zext (drops a needed sign extension; 50 seeds) | 77 | 27 in 5 functions: FAIL | | |
    | negative control protoneg (rows narrowed one below the prototype; 50 seeds) | 65 | 1,316: FAIL | | |
    All 68 / 65 classified runs are func_004D6FE0 (filtered rerun, argv[2]); the same function compares byte-exact
    on 86 / 70 other seeds.
    The remaining runs per function are inconclusive with EQUAL outcomes on both sides (fault, page / time / call
    caps): mostly random pointers into unmapped memory.
- SH-4 ABI prefix property: tests/asm_c/abi_prefix_check.py PASS (above).
- run_softfp.sh with cmp32 and with all three stacked (proto masks): 24,586,009 comparisons each under RN and RZ,
  0 mismatches. run_argsp.sh: PASS for cmp32, named and all three. run_argsp_native.sh with the rebased
  argsp_native.patch: PASS.

### What is left in 8+8 marshalling (next lever, not in these patches)
After the three patches 28,162 of the 35,120 8+8 sites remain: callees linked as translations whose original MIPS
body reaches an unknown jalr ("everything live" in argmask.py). Narrowing those needs indirect-call target sets
(vtable slot unions are already used; function-pointer tables are not). On the 77-unit subset the full 8+8 list
costs up to 33.7 %, so this is the largest remaining construct.
