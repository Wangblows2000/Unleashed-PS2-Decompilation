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
