# Static ABI audit (MW/EE original vs GCC/SH-4 port)

Owner: ABI-audit workstream. Tools `tools/audit/`, tests `tests/audit/test_audit.py`, results `build-abi/` (machine-readable),
proposed lead-file changes `tools/audit/patches/*.patch` (apply from repo root: `git apply ports/dreamcast/tools/audit/patches/X.patch`).
Already-fixed classes are not re-reported: MW long 64-bit, >8-byte aggregates by reference / hidden return, 16-aligned locals,
lui/addiu across calls, missing returns, custom-delete dtors, family-instance vtables, weak/COMDAT merging (-fno-weak),
MW vtable CSV conflicts, 12-byte MW pmfs (mwabi `__mwpmf`).

## Rerun
```
. ./env.sh && tools/memguard.sh 1800 env SN=bNN sh tools/audit/run_all.sh   # SN = build label; heavy steps memguarded inside, -j2
tools/memguard.sh 1000 ~/src/venv/bin/python tests/audit/test_audit.py   # 72 checks + 1 info, 0 failures (2026-12-08)
# test_audit.py imports rabbitizer: without it, it re-executes itself under ~/src/venv/bin/python (or exits saying so)
~/src/venv/bin/python tests/audit/eediv/run.py     # plugin EE-division test (section 9), 0 failures
~/src/venv/bin/python tests/audit/sigshort/run.py   # class 1b (0xE9C00 case + force_bin_1b7.patch), 0 failures
~/src/venv/bin/python tests/audit/dshadow_link/run.py  # class 7 two-TU link + dshadow_rule.patch, 0 failures
tools/memguard.sh 1000 ~/src/venv/bin/python tests/audit/retabi/run.py   # section 11 return-value ABI, 56 checks, 0 failures
tools/memguard.sh 1000 ~/src/venv/bin/python tests/audit/layout/run.py    # section 12 layout fidelity, 35 checks, 0 failures
tools/memguard.sh 1000 ~/src/venv/bin/python tests/audit/tailpad/run.py   # section 13 tail padding, 14 checks, 0 failures
tools/memguard.sh 1000 ~/src/venv/bin/python tests/audit/recdiff/run.py   # section 14 record-layout equivalence, 19 checks, 0 failures
~/src/venv/bin/python tests/audit/stackarg/run.py [--run]   # section 15 incoming stack args, 17 checks (--run: 25, 2 flycast runs), 0 failures
```
Inputs are copied from `build/game` (objs.list, nmcache, argmask, funcaddrs, syms.ld, stubs.c) plus `sh-elf-nm` of
`build/unleashed.elf` (`build-abi/elf.nm`); `build/` is never written. Patches already integrated by the lead are detected
(reverse-apply, or >= 90 % of the added lines verbatim after later lead edits) and tested on the current files.
Pipeline: `abidump.cc` (GCC plugin: decl/call/type/feature records per decomp TU) <- `abi_sweep.py` (-S -O0 replay of
gamelink's compile, 12,943 objects, 0 failures) -> `abi_link.py` (link model) -> per-class scanners.
`argmask_exact.py` = argmask.py with exact liveness (return edges after jal/jalr, likely-branch delay slots, per-syscall
arity, varargs spills not reads): 1.73 int + 0.06 float args per function on average, 0 all-live
(the superset argmask.txt gives 8+8 to 15,009 functions). Peak RSS of argmask_exact is about 580 MB; jalr_wide takes 18 s.

## Classes ranked by runtime impact

| # | class | count | status / fix |
|---|---|---|---|
| 1 | Pass-through / slot-shape argument mismatch (decomp caller vs linked callee) | 363 sites, 244 owner functions | `force_bin_abi.patch` (+244 owners, +003051A0) |
| 2 | FPU rounding: EE rounds toward zero, KOS boots FPSCR 0x00040000 (round to nearest) | every float op in game threads | `fpscr_round_zero.patch` (one line in main.c) |
| 3 | Indirect calls (universal 8+8 ABI) to wide-signature targets | 8 targets; 4,176 / 6,907 jalr sites can reach one | `wide_indirect.patch` + `tools/audit/gen_wide_ind.py` |
| 4 | sqrtf of a negative value: EE sqrt.s = sqrt(abs(x)), newlib = NaN | 9 calls in 6 decomp functions, including Squirrel sqrt() | `ee_sqrtf.patch` (--wrap=sqrtf) |
| 5 | MW data-member pointers (offset+1, null 0) vs GCC (offset, null -1) | 1 function (0x3051A0) | in `force_bin_abi.patch` |
| 6 | Same-named classes with different layouts across TUs via strong symbols | 219 refs / 79 classes, all dtors, size-only | 0 field-offset conflicts: none |
| 1b | Decomp/family signature drops argument registers the original body passes on (callee or tail target reads them) | 153 functions: 140 already routed, 8 open harmful/possible | `force_bin_1b7.patch` (+8) |
| 7 | Decomp data that cannot bind to the original storage | 626 plain `D_` defs / 250 objects: all overridden; 2 units keep GCC vtables (virtual bases) | `force_bin_1b7.patch` (+2), rule `dshadow_rule.patch` |
| 11 | Return values across the translated/native boundary: f0 returns dropped, f0 read past labels, void/int/float decls vs original v0/f0 use | 323 float-returning functions (106 linked translated u32, 16 executed); 1,400 call pairs, 321 executed | `ret_abi.patch` (FRET + mips2c f0 rules + gamelink 64-bit rule), `ret_abi_forcebin.patch` (+15) |
| 12 | Decomp layout fidelity: a local / struct the decomp declares shorter than what the original code (or the callee it is passed to) writes | 12,157 decomp functions compared; 16 linked functions confirmed (15 write past a GCC local, 1 reads a split object), 0 executed in boot coverage; 0x504B80 already routed | `layout_forcebin.patch` (+16), build-time check `layout_check.patch` |
| 13 | Heap blocks smaller than the original allocation; MW base-class layout (GCC reuses non-POD base tail padding) | 466 linked alloc-smaller (1 executed) + 17 more layout-only functions: 483 total, all boost sp_counted_impl_p; 12 heap-callee fp | `mw_tailpad.patch` (gamelink tailpad(), root cause); `abi_b8_forcebin.patch` not needed (0 rows) |
| 14 | Record layout mwccps2 vs GCC (sizeof, alignof, every base / field offset, bit positions) of every record in every linked unit; rule probe per layout class | 12,680 units, 25,603 records (25,592 compared), 355 records alignof-probed: 1 size diff (unused zero-size Sb) + 16 alignof-only (invisible packing), all harmless, 0 bugs, 0 fp. Rule probe: 7 classes differ with 0 linked instances | `mw_reclayout.patch` (gamelink reclayout(): guard, changes no linked code today); sweep guard in run_all.sh |
| 15 | Incoming stack-argument slots: callee stores into / loads from the caller's outgoing area that a shorter declaration did not reserve; class B (MW stack args 9+, `this` included, variadic) from translated callers | b11: 2 decomp + 5 platform + 3 lib writers, all with full callers (0 corrupt); 71 translated writers -> 15 corrupt sites (b12 with mips2c volatile: 0 / 0); 4,138 short reads, 1 lost-argument callee (0x536000) and 4 class B callees, all routed in b12; 5 class B safe | `mwret_stackarg.patch` (pass `mw_stackarg`: 0 slot stores in 456 units, +932 B), guards in test_audit section 16 |

### 1. Pass-through and shape (`passthru_exact.py`, `sitecls.py` -> `build-abi/passthru_exact.tsv`, `.txt`)
For each linked decomp call: GCC slots passed vs slots the callee reads (translated: argmask_exact; decomp: declaration).
Original call sites are classified as set / incoming / clobbered / nosite. Clobbered means garbage in the original too, so it is dropped.
Result: 363 short or shape sites (definite 245, shape 114). Callee kinds: decomp 123, translated 146, translated* 38.
Original sites of short rows: incoming 187, set 2, nosite 3. Fixed point: 4 iterations. Owners: 244 (208 first order, 36 cascade);
all 244 are new relative to passthru_scan. A further 43 are possible-only and not routed.
Top callees: func_00538270 56 sites (shape), LoadNcpFilesFromArchive 16, func_0067A730 12 (double vs wide a0),
func_001FA490 11, func_00688688 10, TObject_Construct 10.
Verified examples (tests 5):
- 0x4FE6E0 -> 0x538270. The decomp declares `(int,int,int,u64)` but the definition is `(char*,s32,s64,s64)`.
  Original: `addiu a2,zero,0x44` / `sd a2,0x18` (64-bit, high word 0). GCC: the caller sets `mov #68,r6` and leaves r7 unset,
  while the callee stores r6/r7 to +24/+28. Result: E.a gets a garbage high word.
- 0x33BAD0 -> LoadNcpFilesFromArchive 0x223130. The original jal passes the caller's incoming a1 untouched, and the callee reads it
  (`daddu s1,a1,zero`). The decomp caller declares one argument, so r5 holds garbage.
- 0x1FA230 -> 0x520CF0: a0 set, a1 incoming (sitecls), callee reads 2 registers.
Fix: translate the owners from the binary (force_bin), which keeps the original register semantics exactly.

### 2. FPU rounding mode (`fpscr_round_zero.patch`)
KOS `startup.S` loads FPSCR 0x00040000 (DN=1, RM=nearest). New threads copy the creator's FPSCR (KOS irq.c thread context init).
The EE COP1 rounds toward zero (docs/HW_MAP.md "known diff"). dc_vu1 already switches to RM=zero for VU code.
The patch sets RM=01 at the top of main(), before any thread exists. Codegen checked: FR/SZ/PR are preserved (`and 0x380000`).
Needs a reference-trace comparison (player movement) to quantify the drift that is removed.

### 3. Wide indirect targets (`jalr_wide.py` -> `jalr_wide.tsv`, `wide_targets.tsv`, `wide_indirect.txt`)
mips2c sends every jalr through `MIPS_FN_I/F(8 x u32, 8 x f32)`, which drops upper halves. 90 linked functions have a non-universal
signature. Eight of them are vtable entries; five of those are reached only through MI secondary vtables
`{rtti, -delta, slots}`, which the scan now includes:
- `std::basic_streambuf` 0x852E10 slot 6 xsgetn 0x2CD010 and slot 10 xsputn 0x2CCEF0. streamsize is 64-bit
  (`sd a2`; `slt at,v0,a2`; `ld`): a3 lands in the high half, so min(n, avail) is corrupted.
- CPlayerSpeed MI vtable 0x84C200 (delta -0x20) slot 13: 0x17A780 takes an 8-byte pair by value (`sd a1`).
- CSonicAnimation MI vtables: 0x1612C0 (iWf) slot 1 and 0x15E840 slot 2. Also 0x16ABF0, 0x1C4F40, 0x49AAF0 at slot 13.

There are 6,907 translated jalr sites. 4,176 have a wide target in their slot union (3,785 vtable, 391 callback).
No site has only wide candidates, so none is proven to reach one: this is latent, at superset precision.
Decomp-side indirect calls with l/W/d: 2. One is sqstd_printcallstack (variadic print with a double, debug only). The other is the
w19 vcall26 {f32,0} pair, which is benign because a non-wide target ignores r6.
Fix: candidate sites call `mips_resolve_w(addr, hi(a1)|0, hi(a2)|0, hi(a3)|0)`. For the 8 targets it publishes `dc_wide_hi[]` and
returns a universal adapter that calls the real slot layout. Any other target resolves exactly like mips_resolve.
Targets are weak references, so nothing is pulled into the link closure. Measured on 6 sample units: 33 sites cost +204 B of text,
about 6.2 B per site, so about 26 KB over 4,176 sites. wide_ind.o is 592 B. The adapter disassembly is checked in tests 6.

### 4. sqrtf (`ee_sqrtf.patch`)
Builtin sqrtf in decomp compiles to a call to newlib `_sqrtf`. Original users of sqrt.s: 0x3094B0 Standard_SqSqrtf (script-visible),
0x159B00, 0x280E70, 0x435F70, 0x4E8DF0, 0x504100. The patch links with `--wrap=sqrtf`, where `__wrap_sqrtf(x) = __real_sqrtf(fabsf(x))`.
No recompilation is needed. Translated code already uses `sqrtf(fabsf())`.

### 1b. Signatures shorter than the original body (`sig_short.py` -> `build-abi/sig_short.tsv`, `sig_short_forcebin.txt`)
Class 1 compares a decomp CALLER with its callee. 1b checks every linked decomp/family DEFINITION: GCC signature
(abidump `D` record: params incl. this / hidden return) against the registers the original body reads before writing
(argmask_exact: a0-a3/t0-t3, f12-f19, delay slots, tail jumps). A lost register is traced forward through the original
CFG (`explain()`): consumed at `jal`/`j` (pass-through), by an indirect call, or as an ldl/ldr/lwl/lwr merge destination
(argmask counts those as reads: false positive). The consumer as linked decides the verdict: translated callee or
universal ABI reads it -> harmful; decomp callee -> its signature; native SDK alias -> its prototype arity
(strcpy 2, dc_TimerBusClock2USec 3). `gcc_treatment()` disassembles the object: the SH register is `preserved` until the
first call (works by accident today) or `clobbered` (garbage). Exclusions: MW dtor flag a1 (consumed by gamelink's
stubs.c wrapper, 328), `_ZZ` local classes, symbols the object does not emit, 3 variadics.
Result (snapshot = last complete link, objs.list 01:04, 12,155 functions with an exact mask): 153 rows.
- 140 already routed by force_bin.txt (the class 1 `force_bin_abi.patch` owners: 139 harmful, 1 possible).
- 13 open: 7 harmful, 1 possible -> `force_bin_1b7.patch`; 2 false positive (0x1F4B60 SqObject_GetSize, 0x2907C0: ldl/ldr
  merge); 3 benign (0xE3130 / 0xE3190: a3/t0 into dc_TimerBusClock2USec which reads 3 registers; 0x39B6B0: a2 into decomp
  0x399D50 which ignores it).
- Open harmful: 0x22CA80 CPathRigidBodyCollision_Construct (a1 -> translated 0x214780), 0x48FBA0 (a1 -> translated
  0x1FA490), w2_tail_call_member_addr instances 0x23BD20 / 0x2C2760 / 0x2C2770 / 0x4F7920 (a1 = src of a tail-jumped
  strcpy 0x6819D8), all r5 `preserved` (accidental); 0x521DD0 (f12-f14 -> tail 0x521160, GCC clobbers fr5/fr4/fr7:
  garbage today). Possible: 0x2B9840 (a1 -> 0x3172D0, not linked).
- Fix class: all 8 are both translator-fixable (force_bin, proposed: decomp sources stay untouched) and signature-fixable
  (one forwarding call, register arguments only); none needs stack arguments.
- The 0xE9C00 case (w3_call1_return_arg instance 0, `void *f(void *a) { g(a); return a; }`, original `jal 0xE9C30`
  passes a1 on) is linked from the binary today (passthru_scan). `tests/audit/sigshort` compiles that instance with the
  gamelink command and checks: GCC signature `i`, argmask 2 ints, lost a1, consumed at `call:000E9C30`, verdict harmful,
  r5 preserved, plus the classifier edge cases and that the patched force_bin.txt routes every open harmful/possible row.

### 7. Decomp data definitions (`dshadow.py` -> `build-abi/dshadow.tsv`; `tests/audit/dshadow_link`)
Every data symbol a linked decomp object defines (761 in 250 objects with `D_`):
- 626 plain global `D_XXXXXXXX`: compile_one weakens them, syms.ld assigns the absolute address; all 626 final values equal
  the address, 0 section-relative relocations onto their storage. The two-TU test links this exactly (both literal pools
  hold the absolute address). Their weak storage (24,088 B) stays in the image unused (no --gc-sections): reclaimable.
- 0 local/mangled `D_` (file static, function local, class static: split state, the test shows tu_a keeping its copy),
  0 config/symbols.txt data names defined by decomp.
- 2 function-local statics (0x3AD600 `inst()::obj` + guard): `ok-singleton`. The original stores the shared pointer
  D_00872CC0 only at its 243 guard sites (guard 0x872C34 stored 243x) and never resets it, so the first constructed copy
  (decomp private or original 0x874C40) is the one every caller uses.
- 126 info: weak operator new/delete copies (nm W), keep-alive pointers (`w12_ref_X = func_X`, `keep_X`), CSWTCH tables.
- BUG gcc-vtable, 7 symbols in 2 one-function family units: 0x2CFCA0 `std_basic_ostream` dtor
  (w16_dt_vbase_stream_base) and 0x2CFA30 `boost_io_basic_oaltstringstream` dtor (w16_dt_vbase_sp_stream). Virtual bases
  keep GCC vtables (mwabi does not rewrite them). The MW-flag wrapper (stubs.c) calls GCC D1, which stores
  `_ZTV+12` at +0 (the MW vbase-pointer member; MW vptr at +4 = 0x852EE0 is not set) and always destroys the virtual base.
  The original honours MW flag 0 = keep it: 8 original call sites of 0x2CFCA0 (0x2CF420, 0x2D0540 x2, 0x2D0BB0 x2,
  0x2D5000, 0x3106B0 x2, all translated asm units) pass `a1 = 0`, then destroy the virtual base themselves through the
  vbase pointer the GCC D1 has just overwritten. Writers on the decomp side: the D1 / D4 dtors; MW tables 0x852EE0 /
  0x852F10 used by 3 / 5 original functions. Fix: force_bin both (`force_bin_1b7.patch`).
- Gamelink rule (`dshadow_rule.patch`, tools/gamelink.py): `data_shadow(obj)` flags a local/mangled `D_`, a symbols.txt
  data name, or a `_ZTV/_ZTT/_ZTC` definition; a flagged one-function decomp unit is swapped for the bin2asm translation
  (same path as the compile-failure fallback, logged in report.txt); a multi-function unit is only reported. On the current
  snapshot it flags exactly the 2 units above. Plain `D_` keep the weaken + syms.ld rule (proven by the test). Localizing
  is not an option: relocations to local symbols are section-relative and cannot be redirected.

### 5. Other MW-vs-GCC checks (`mw_probe.py` -> `build-abi/mw_probe.txt`, `abi_layout.py` -> `features.tsv`, `layout_w64.tsv`)
Identical under both compilers:
- enum size and signedness, bool, plain char signedness;
- bitfield allocation (3 unions, byte-compared);
- f2i / f2u / f2u8 / f2s16 truncation and saturation;
- 64-bit shifts and multiplies (fix 157 sites / 98 units, fixu 93 / 46, i64shift 44 / 13: exact two-word ops);
- 8-byte struct return (memory on both sides).

Differences, all handled: zero-width bitfield `bf{u4,:0,u4}` (MW 4 vs GCC 8) has 0 uses in decomp.
The 29 misaligned 64-bit members are all explicitly `packed` Squirrel/H6 records and get the same layout on both sides.
There are 2 variadic decomp definitions, with int varargs only.
Data-member pointers: MW `&C::a` = offset+1 (orig 0x305244 `li v0,1`, 0x305268 `li v0,5`, callee subtracts 1). GCC passes -1 and 3.
This has 1 instance (0x3051A0, Squirrel CameraControlParameter registration) and goes through force_bin.

## Integration (lead)
1. `git apply ports/dreamcast/tools/audit/patches/force_bin_abi.patch` (src/game/force_bin.txt; objs.list depends on it).
2. `git apply .../fpscr_round_zero.patch` (src/main.c).
3. `git apply .../ee_sqrtf.patch` (Makefile GAME_WRAPS, new src/platform/dc_ee_math.c).
4. `git apply .../wide_indirect.patch`. It touches mips2c.py, gamelink.py (asm unit deps), Makefile (gen + link wide_ind.o),
   dc_ps2k_intc.c (save/restore dc_wide_hi with dc_mips_argsp), and adds src/game/wide_indirect.txt.
   Translated units re-translate because mips2c.py changed.
   To refresh the table later: copy `build-abi/wide_indirect.txt` to `src/game/`.
5. `git apply .../ee_div.patch` after 4 (mips2c EE division; translated units re-translate once together with 4).
6. Optional dev: `git apply .../fpu_detect.patch` after 2; build with `make FPUDETECT=1` on SH-4 hardware.
7. `git apply .../mwret_eediv.patch` (tools/gccplugin/mwret.cc only; section 9). The plugin bytes are in every decomp
   unit's content key: all decomp units recompile once.
8. `git apply .../force_bin_1b7.patch` (src/game/force_bin.txt, +10: class 1b and the 2 GCC-vtable units).
9. `git apply .../dshadow_rule.patch` (tools/gamelink.py: data-shadow units -> bin2asm; guards future units).
10. `git apply .../ret_abi.patch` (tools/mips2c.py, tools/gamelink.py, new src/game/fret.txt; section 11) and
    `git apply .../ret_abi_forcebin.patch` (src/game/force_bin.txt +15). mips2c.py and fret.txt are asm-unit deps: every
    translated unit re-translates once. To refresh the table later: copy `build-abi/fret.txt` to `src/game/`.
11. `git apply .../layout_forcebin.patch` (src/game/force_bin.txt +16; section 12). Optional guard for future decomp
    edits: `git apply .../layout_check.patch` (mwret.cc layout pass, gamelink.py MWRET_LAYOUT_EXT + `mwret-layout:`
    lines / `<obj>.layout`, new src/game/layout_extent.txt). Diagnostic only, objects unchanged; the plugin bytes are
    in the content key, so every decomp unit recompiles once. Refresh: copy `build-abi/layout_extent.txt` to src/game/.
12. `git apply .../mw_tailpad.patch` (tools/gamelink.py; section 13). The rewrite stamp changes, so every decomp unit
    regenerates its text once. Only the 483 units whose code changes recompile; the others match their content key.
    It stacks with `layout_check.patch` in either order. If gamelink.py has moved, regenerate the patch first:
    `python3 tools/audit/tailpad_patch.py`. There are no b8 force_bin rows: every heap row is either
    tail padding (fixed here) or a false positive.
13. `git apply .../mw_reclayout.patch` (tools/gamelink.py; section 14), after mw_tailpad. reclayout() runs on every
    decomp C / C++ unit after tailpad and is in the rewrite stamp. Every unit regenerates its text once. Only
    gameplay/s38_func_00156A50 changes text (an unused zero-size record gets `char __mw_z;`), and no object code changes.
    Regenerate it if gamelink.py has moved: `python3 tools/audit/reclayout_patch.py`.
14. `git apply .../mwret_stackarg.patch` (tools/gccplugin/mwret.cc only; section 15). It applies to the current mwret.cc
    (eediv integrated) and stacks with layout_check.patch in either order (checked, the stacked plugin builds). The plugin bytes are in every decomp unit's content key, so all decomp units
    recompile once. Only units with stack-passed parameters change code: 161 of 456, +932 B net. Together with the
    mips2c volatile stack parameters (b12), no GCC-compiled game function stores into its incoming argument words.
Then do one full game link (exclusive) and run a flycast smoke test.

## 8. EE float semantics vs SH-4 IEEE (2026-12-08)

### EE behaviour (sources)
No EE Core manual is available locally, so the behaviour comes from PCSX2. PCSX2 is an emulator, not hardware
documentation; it is used because it reproduces game behaviour. Facts taken from its source:
- `pcsx2/FPU.cpp`:
  - `fpuDouble`: exponent-0 operands become signed zero (denormals flushed); exponent-255 operands become +-Fmax
    (0x7F7FFFFF).
  - `checkOverflow`: an inf result becomes +-Fmax (O flag on add/sub/mul).
  - `checkUnderflow`: a denormal result becomes signed zero (U flag).
  - `checkDivideByZero`: the divisor test uses the exponent only. x/0 and 0/0 both give `((a^b)&sign)|Fmax` (D or I
    flag), never NaN.
  - `SQRT_S`: exponent-0 input gives +0; a negative input gives sqrt(|x|) (I flag).
  - `RSQRT_S`: a zero divisor gives `(a&sign)|Fmax`.
  - `CVT_W`: |x| >= 2^31 saturates to 0x7FFFFFFF / 0x80000000.
  - `MADD`: the product is rounded first (two steps, not fused).
- `pcsx2/Pcsx2Config.cpp`: the EE FPU and VU defaults are `ChopZero` rounding with DaZ+FtZ. The EE divide alone uses
  `Nearest`, with the comment "to match old behavior" and a TODO.
  The round-toward-zero setting for EE division is therefore **unproven**.
- `pcsx2/VUops.cpp`:
  - `vuDouble` (operands): denormals become zero; inf/NaN become +-Fmax when overflow clamping is on.
  - `_vuDIV`: x/0 and 0/0 give +-Fmax with sign = xor.
  - `_vuSQRT` uses |x|.
  - `_vuRSQRT`: a zero divisor gives +-Fmax with the numerator's sign.
  - Unproven: the output clamp of VU add/mul. The macros that would do it are not in the excerpt read.
- Original binary: 1,252 div.s, 169 rsqrt.s, 18 vdiv, 5 vrsqrt; 6,183 c.*.s compares. The only FCR31 write is
  `ctc1 zero,$31` in crt0 (0xD0118). The game never selects a rounding mode, which is consistent with a fixed EE mode.

### SH-4 side (KOS, measured)
- KOS `startup.S` sets FPSCR 0x00040000: DN=1 already, RM=nearest.
- New threads copy the creator's FPSCR (`irq.c` thread context init).
- `thdswitch.s` saves and restores FPSCR per thread.
- Exception entry (`entry.s`) runs on FPSCR 0x00300000 (FR/SZ only: enables off, DN=0) and restores the interrupted
  FPSCR on `rte`.
- DN=1 matches the EE flush-to-zero. `fpscr_round_zero.patch` now sets RM=01 and DN=1 explicitly, before the first
  thread.
- flycast (`build-abi/fpu_run/serial.txt`, informational checks):
  - RM is honoured (1 + 0.75 ulp gives 0x3F800001 under nearest, 0x3F800000 under zero);
  - DN flushes denormal results;
  - denormal **operands** are computed as non-zero (SH7750 hardware treats them as zero);
  - **no FPU exceptions are raised and no sticky flags are set**.

### Detector (dev only, `src/fpu/dc_fpu_ee.c`, `fpu_detect.patch`, `make FPUDETECT=1`)
- Enables V/Z/O traps.
- The EXC_FPU handler decodes the instruction (fadd/fsub/fmul/fdiv/fmac/fsqrt/ftrc/fsrra/fipr/ftrv/fcmp) and writes the
  EE result.
- For a delay-slot fault (SPC = the branch) it emulates the FPU op plus bra/bsr/bt.s/bf.s/jmp/jsr/braf/bsrf/rts.
- It logs each site once: SH-4 pc and PS2 function+offset (from the gamelink `game_funcs` table), operands, EE result.
- Unhandled cases (PR=1, unknown op) re-execute natively with traps off; `dc_fpu_ee_tick()` re-arms them every game
  flip, and a summary prints every 600 flips.
- Standalone test `sh tests/audit/fpu_test/run.sh`: flycast, 0 failures.
  - Part A: EE helpers, plus synthetic-context emulation including rts/bsr delay slots.
  - Part B, live traps: needs real SH-4. It prints EMU-NO-TRAP on flycast.
- Patch order: `fpscr_round_zero.patch`, then `fpu_detect.patch`.

### Static scan (`fdiv_scan.py` -> `build-abi/fdiv_sites.tsv`, ranked)
- Each EE division / rsqrt gets: divisor source (sqrt = normalisation, load, arith, arg, call, const) and guard
  (heuristic backward CFG walk: a compare of the divisor, or of its sqrt operand, feeding a branch).
- 1,444 sites in 661 functions. Linked: 797 unguarded, 22 partial, 296 guarded, 269 constant divisor.
- Linked and not fully guarded: **819 sites in 412 functions**, of which 61 are normalise/rsqrt patterns.
  By form: translated 640, decomp 179.
- Top of the ranking:
  - 0x63504C in func_00634D30 (fan-in 12): `sqrt.s` of a dot product, then `div.s`, no guard.
    A zero vector gives +Fmax on the EE and NaN on SH-4. NaN then poisons positions permanently (NaN*0 = NaN,
    while Fmax*0 = 0 on the EE).
  - VU0 vrsqrt in 0x5AFA40 / 0x5AAB38.
  - Rsqrt helper 0x516E20 (asm fallback: `1.0 rsqrt.s x`, fan-in 4).
  - Decomp 0xD9040 (fan-in 29): `1.0/(float)D_0087C330[0]`.
- Fix for translated code, `ee_div.patch` (mips2c, applies after `wide_indirect.patch`):
  - div.s / rsqrt.s / vdiv / vrsqrt become `dc_ee_divf` / `dc_ee_rsqrtf`: exact EE zero-divisor and saturation rules.
  - This also fixes a translator bug: vdiv of x/0 always gave +Fmax, losing the sign xor.
  - Measured on 29 units / 120 sites: +2,708 B of text (22.6 B per site), about 25 KB in total.
- Decomp (179 linked sites): `mwret_eediv.patch`, section 9.

## 9. EE division in decomp units (`mwret_eediv.patch`, 2026-12-08)
- Pass: PLUGIN_PRE_GENERICIZE walk in tools/gccplugin/mwret.cc. It runs for decomp C++ and C units; mips2c units do not
  load the plugin.
- Every single-precision `a / b` whose divisor is not a constant with a normal encoding becomes the `dc_ee_divf`
  sequence from the mips2c prelude:
  - zero divisor (exponent field 0, so denormals count): `((a ^ b) & sign) | Fmax`;
  - otherwise `q = a / b`, and an inf/NaN `q` becomes `sign(q) | Fmax`.
- `a / sqrtf(x)` becomes `dc_ee_rsqrtf`: the zero test is on `x`, the result `(a & sign) | Fmax`, else `a / sqrtf(|x|)`.
  No decomp unit spells rsqrt this way; the path is covered by the test only.
- Every other `sqrtf(x)` becomes `sqrtf(fabsf(x))`.
- Operands are evaluated once, before the branch.
- The RDIV_EXPR node is rewritten in place (to a COMPOUND_EXPR), so shared references see the rewrite.
- Left alone:
  - constant normal divisors (`a / 4.0f` is byte-identical);
  - double divisions.
- Constant zero divisor: folds to `sign(a) | Fmax`.
- Plugin args:
  - `-fplugin-arg-mwret-no-eediv`: baseline;
  - `-fplugin-arg-mwret-eediv-stats`: counts;
  - `-fplugin-arg-mwret-eediv-nosat`: drops the quotient saturation. With RM = round-to-zero, a finite quotient
    cannot overflow to inf, so the saturation only acts on inf/NaN operands. The default keeps parity with mips2c.
- Test: `tests/audit/eediv/run.py`, 0 failures. It applies the patch to a copy and builds it with the Makefile command
  plus -Wall (no warnings), then checks:
  - sem.cpp disassembly: one fdiv per site, the 0x7F800000 and 0x7F7FFFFF literals, no fsrra. Constant divisor and
    double are byte-identical to the baseline. Constant zero folds. A C unit gets the same rewrite.
  - Host semantics: the plugin's own GIMPLE (`-fdump-tree-gimple` -> C by `gimple2c.py`) is run against the mips2c
    prelude, bit-exact for every input including inf/NaN/denormals, in RZ/RN with and without DAZ+FTZ.
    It is also run against the EE rules written out independently (finite inputs, DAZ = SH-4 DN):
    2,097,777 vectors per mode, 0 failures. Operands are evaluated once; compound assignment, nesting and the
    0xD9040 shape are covered.
  - Decomp sites, compiled with the exact gamelink command on the prepared unit text. Disassembly is in
    `build-abi/eediv/*.dis`.

    | site | text bytes | per site |
    |---|---|---|
    | 0xD9040 (`1.0f / (f32)D_0087C330[0]`) | 184 -> 240 | +56 |
    | 0x5145D0 (2 sites) | 108 -> 212 | +52 / site |
    | 0x51A7E0 | 96 -> 164 | +68 |
- Cost (`tools/audit/eediv_cost.py`): every linked decomp unit (12,943, 0 failed, 112 s at -j2) was compiled with the
  patched plugin. Units with no `/` or `sqrtf` after comment stripping cannot have a site; no shared header contains one.
  - 126 units have sites: 163 divisions, 0 rsqrt, 9 sqrtf. 77 constant divisors were skipped.
  - Text of those units: 33,553 -> 43,335 B, **+9,782 B (60.0 B per division)**. That is +0.074% of the 13.24 MB game
    text.
  - With `eediv-nosat`: +6,858 B (42.1 B per division).
  - Hot path: about 10 extra integer instructions per division (bit move, tst/bf, then and/cmp/eq/bf on the quotient),
    no calls. The zero branch is out of line.
  - At -Os the bigger body can change inlining. Example: 0x503FA0's helper `ax` is now called 4 times instead of
    inlined, and the size change is counted in the totals.
- Coverage of the 179 linked unguarded/partial decomp-form sites from `fdiv_sites.tsv`:

  | handled by | sites | notes |
  |---|---|---|
  | rewritten by the plugin | 130 | 9 of them sit in inline helpers (0x503FA0: 1 source division, 4 original div.s) |
  | mips2c `dc_ee_divf` (`ee_div.patch`) | 42 | the linked object is bin2asm/translated, not the decomp file |
  | left alone (constant divisor in source) | 7 | `/0.1f`, `/0.15f`, `/0.4f`, `/60.0f`, `/360.0f`, `/2.0f`, `/26.0f` |

  The constant-divisor sites have no zero divisor. Only overflow saturation for |c| < 1 is not applied there.
- sqrtf: with gamelink's flags (-Os, math-errno on) sqrtf stays a call to `__wrap_sqrtf` (`ee_sqrtf.patch`). The
  plugin's fabs (usually in the jsr delay slot) makes decomp code correct without the wrap.
  Option for the lead, not in this patch: `-fno-math-errno` in DECOMP_FLAGS (measured in section 10).

## 10. `-fno-math-errno` for DECOMP_FLAGS (measurement only, `matherrno_cost.py` -> `build-abi/matherrno/cost.tsv`)
Every linked decomp unit whose stripped text names a libm function (6 of 12,943; no other libm entry point is called by
decomp code) compiled with the gamelink command, 4 variants, patched plugin build-abi/eediv/mwret.so:

| variant | .text of the 6 units | fsqrt | fabs | sqrtf relocs |
|---|---|---|---|---|
| v0 today (math-errno) | 916 B | 0 | 0 | 6 |
| v1 v0 + -fno-math-errno | 824 B (-92) | 8 | 0 | 0 |
| v2 mwret_eediv | 1,252 B | 0 | 2 | 6 |
| v3 v2 + -fno-math-errno | 1,180 B (-72) | 8 | 2 | 0 |

- Units: 0x504100, 0x159B00, 0x280E70, 0x3094B0 Standard_SqSqrtf (Squirrel sqrt), 0x435F70, 0x4E8DF0. 9 source sqrtf
  sites are calls through one sqrtf literal per unit (v0) and become 8 inline fsqrt (0x280E70 and 0x4E8DF0 have 2
  each; Standard_SqSqrtf's two calls merge into one).
- fabs + fsqrt sites (v3): 2, 0x159B00 and Standard_SqSqrtf. At the other 6 the argument is a sum of squares and GCC
  drops the plugin's fabs as provably non-negative.
- Without mwret_eediv (v1) no fabs is emitted: the 2 sites lose the `__wrap_sqrtf` (ee_sqrtf.patch) protection and return
  NaN for a negative argument, where the EE returns sqrt(|x|). So the flag is safe only together with or after
  mwret_eediv. With it, the flag removes every decomp call into newlib's sqrtf (errno path) for -72 B.

## 11. Return-value ABI across the translated/native boundary (`ret_abi.py` -> `build-abi/ret_abi.tsv`, 2026-12-08)
Inputs: b5 argmask (`argmask_w.txt` = build/game/argmask.txt, `argmask_eff.txt`), the snapshot link with b5 routing
(force_bin 260, passthru 2,409, fp-bit users 81 -> bin2asm), abidump D/C records, and every original jal/j site
(129,014, cached in `ret_sites.pickle`). Executed = DMA-agent coverage `build-mem/hot_boot1_final.txt` (3,433 symbols).
Evidence for "X returns float": an original caller reads f0 after `jal X` before writing it (`f`; labels pass,
branches stop), propagated through `jal X .. jr ra` / `j X` pass-through (MW keeps nothing in f0/v0 across a call, so
a value handed back after the call is X's result), or every return block of X leaves an unconsumed f0 (`bf`).
323 functions (166 f, 102 f+bf, 55 bf), 0 with v0 evidence too -> `build-abi/fret.txt`.

Root causes in mips2c (verified on the snapshot ELF):
- **f0 returns dropped.** A translation is f32 only for `float_ret` (gamelink never passes it) or `extern "C" asm f32`
  (bin2asm always emits void), so 2 of 12,513 generated files return f0. func_0067B168 (`lui t7,0x7F80; jr ra;
  mtc1 t7,f0` = +inf) links as `rts; mov #0,r0` with fr0 untouched. The MW libm wrappers at 0x67AFC8-0x67B530 and
  0x689188 run in the boot coverage. Example: 0x67B4B8 = `j atan2f`, 53 executed translated callers.
- **f0 read past a label is lost.** `f0_read_after` stops at labels. Jump-table functions label EVERY instruction,
  delay slots included, so none of their calls capture a float result. Class 3e: 24 pairs, 7 executed, e.g.
  0x65A048 -> 0x689188, 0x250770 -> 0x67B4B8, 0x24D370 -> 0x516E00.
- **Pass-through.** An f32 translation ending `jal X .. jr ra` or `j X` never assigns f0 from the call.

| class | what | pairs (executed) | callees (executed) | status |
|---|---|---|---|---|
| 1 | 'w' dropped for a C/C++ callee (argmask vs argmask_eff): 64-bit value truncated? | 4 (1) | 4 (1) | 1 real: 0x2CFDB0 `extern "C" long` returns 0x7FFFFFFFFFFFFFFF (GCC: r0 = -1) -> force_bin; 0xE3200, 0xEAF00 (v0 = 32-bit), 0x1F4B60 (= sq_getsize int) ok |
| 2 | native caller of a translated u64 (WRET) function | 3 (0) | 1 (0) | all 3 call 0x654FF0 declaring 32-bit: ok. 0 callers declare 64 bits |
| 3a | translated caller reads r0/fr0, decomp callee declares void/int/float otherwise | 306 (91) | 73 (15) | 247 accidental (GCC object: r0/fr0 still holds the last callee's value at rts: 216 r0, 31 fr0); 59 open (13 void callees, r0 garbage) -> force_bin |
| 3b | native caller vs translated callee: reads fr0 of a u32 translation / reads r0 of a float function | 275 (70) | 36 (7) | 274 fixed by fret; 1 open: 0x18B3B0 (w15 decl `s32 func_0067B358`, a tan wrapper; 5 translated callers read fr0) -> force_bin |
| 3c | translated caller reads f0 of a translated u32 callee | 788 (152) | 74 (15) | all fixed by fret |
| 3d | f32 translation passes a callee f0 through | 0 | - | only 2 DECL f32 translations today; covered by f0_pass_after after fret |
| 3e | f0 read after the call only past a label | 24 (7) | 14 (4) | fixed by the f0_read_after change |
| 4 | aggregate via hidden pointer (mwret r4 = MW a0) vs the original body | 0 open | - | 0x190210 forwards a saved a0 copy and 0x54B7D0 stores through a0+0x20; both consistent. 0 SDK-alias S calls |

Fixes (`tools/audit/ret_patch.py` writes both patches against the current lead files):
- `ret_abi.patch`:
  - mips2c `FRET` (src/game/fret.txt plus symbols.txt names) -> f32 definitions.
  - `f0_read_after` skips the delay slot and its labels, then passes labels; branches still stop it.
  - `call()`: a tail `j` in an f32 function takes `f0 = callee`. A non-f32 tail `j` no longer copies f0 from
    unreachable code, which used to return a stale r_v0. `jal X .. jr ra` with f0 intact takes f0 from X (`f0_pass_after`).
  - gamelink: asm units depend on fret.txt. `native_ret64()` keeps the argmask 'w' for a C/C++ callee whose definition
    returns s64/u64/long long, because GCC returns those in r0:r1. MW `long` is excluded since long64() leaves return types 32-bit.
    Today it changes 0 rows: no linked decomp definition returns 64 bits.
- `ret_abi_forcebin.patch`: force_bin +15, all translated from the binary with the f32 table:
  - 0x2CFDB0 (class 1);
  - 0x18B3B0 (3b/3a);
  - the 13 void-declared callees whose original callers read v0. Executed: 0x525A30, 0x537AE0.
    The others: 0x16E230, 0x16E260 (32 callers), 0x16E290, 0x16E480, 0x16E820, 0x16E830, 0x16EB70, 0x182E40, 0x1F7C90,
    0x34B8B0, 0x3E43E0.
- Not proposed: the 247 accidental 3a rows. They work because the decomp body ends in the same call as the original
  and gamelink compiles with -fno-optimize-sibling-calls; `gcc_ret` re-verifies them on each run.

Test `tests/audit/retabi/run.py` (53 checks, 0 failures):
- both patches apply to copies of the current files;
- 0x67B168: current mips2c u32 and no fr0 write in the SH-4 object; patched f32 and fr0 written;
- 0x67B4B8: f0 = tail callee;
- pass-through 0x67AFC8 -> 0x679C78 (executed);
- 3e label 0x2347F0 and jump-table 0x65A048 (executed);
- the patched mips2c is byte-identical on 51 untouched executed-first functions;
- native_ret64: synthetic, family-cut and the 4 b5 rows;
- GCC long long in r0:r1;
- v0_prov, gcc_ret and hidden_ok cases;
- every open tsv row is covered by a proposal.

## 12. Decomp layout fidelity (`memdump.cc`, `layout_sweep.py`, `layout_audit.py` -> `build-abi/layout.tsv`, 2026-12-08)
Decomp files redeclare class layouts per file. MW gives every aggregate local its own 16-byte slot, so matching code
can write past a local the decomp declared too short and still be correct on the EE. Under GCC the local is packed
and the extra bytes land on a neighbour or a saved register (0x504B80: memset 0x18 over a 0x14-byte struct zeroed the
saved PR). The audit compares each linked decomp function's memory-access signature with the original MIPS function.

Compiled side: `tools/audit/memdump.cc`, a GIMPLE pass after "optimized", run by `layout_sweep.py` on the exact
gamelink decomp command (`-S -o /dev/null`; 12,943 units, 0 failures, about 22 min at -j2; cache key = command + text +
plugin bytes). It emits these records:
- A: each access with base kind (parameter value, aggregate parm, `<retval>`, local, global, absolute), byte offset,
  width, r/w, flags (inlined, bit-field, aggregate copy);
- K: mem* calls (builtin and the SLUS aliases);
- L: local aggregate sizes;
- E: addresses passed to calls, as MW argument GPRs (hidden aggregate result = a0, float args skipped). gpr 0 also
  names the object a call's aggregate result is stored in.

Original side: `layout_audit.analyse`, a worklist dataflow over each original function.
- Registers hold (argument k | entry sp | constant | global array with an index) + offset. Copies, spills and
  pointers stored into the argument object and reloaded (0x28E300) are followed. Likely branches, tail `j` and memsets
  are handled.
- Switch tables are read from the binary: a `jr` whose target was loaded from a global table goes to the table's
  in-function targets, not to every block start.
- Varying offsets (loops, indexed arrays) keep only the displacement.
- `extent(f, k)` = bytes f writes / reads through GPR k, following addresses it passes on 3 levels deep. Excluded:
  operator delete and free paths, and SDK str* word reads.

Classes (`build-abi/layout.tsv`, ranked linked > routed, by class, executed, write before read):

| class | meaning | linked functions (executed) | verdict |
|---|---|---|---|
| memcall-overflow | constant mem* over a GCC local beyond its size | 0 (+0x504B80 routed, executed) | calibration hit |
| callee-overflow | a local passed to a callee whose ORIGINAL write extent through that GPR exceeds the GCC object | 15 (0) | 15 bug |
| callee-overread | the same, for reads | 6 (1) | 4 bug, 2 fp (0x51F680 reads per light type; the original slot is also 0x30) |
| global-read | uncovered constant global read | 1 (1) | fp (0xE3B60 string walk: GCC folds the first p+1) |
| local-overflow, memsize, addr-offset, addr-global, field-*/global-write | | 0 | |
| partial / varidx / noorig / inlined | low confidence: store merging over padding, index loops, args the original never touches, GCC-inlined bodies | 4 / 115 / 1 / 35 (2 / 20 / 0 / 3) | not proposed |

False positives on hand-verified samples:
- hard classes: 3 of 19 functions (16 %). Writes 0 of 15; reads 3 of 7.
- low-confidence classes: 9 functions checked (0x40B430, 0x4AB6B0, 0x10D550, 0x28F820, 0x266910, 0xE3D60, 0x107C60,
  0x0DCC90, 0x28C770): 0 bugs.
- known-good units (`CLEAN` in the test, 10 functions): 0 hard rows.

Twelve earlier false positives were removed by generic rules, not by verdicts:
- 0x1EDDE0 / 0x368390: switch-table blocks merged with every jr target;
- 4 x SDK str* quadword reads;
- 6 x stack string lists, where the original loads the argument per iteration and GCC folds the constant
  (forwarded args that are unknown in the original suppress the addr-* checks);
- 0x1EEE70: GCC loop-distribution memcpy (memsize now only for explicit SLUS mem* calls);
- 0x185C20: the deleting path through operator delete 0x0D6BF0.

Confirmed (`build-abi/layout_confirmed.tsv`, routed to bin2asm by `layout_forcebin.patch`, +16):
- 0x201EA0 -> 0x1F2890 (both bin) fills a 40-byte hit record; it stores a float at +0x24.
  - 0x18FBD0 (Pr 32 B, 8 B past), 0x191E20, 0x2BF7C0 (36 B);
  - 0x2BFAB0 via 0x2021E0 -> 0x1FD630 -> 0x1F13B0 (decomp, also stores +0x24). CBoxCastColumn raycasts.
- CVector_Construct49 0x2F36C0 writes 48 B (vtable +0x2C): 0x351300, 0x45F0D0, 0x464D20, 0x465B80 (32-byte S).
- 0x243490: M{f32[15]} 60 B, but 0x0D7A30 stores 16 words.
- 0x3EDEC0: Obj{a,b} 8 B; 0x194770 stores the union word at +8.
- 0x3F8670: B30 48 B; asm 0x5182E0 copies 64 B (the original slot sp+0xB0..0xF0 is 64 B).
- 0x4A4D10 (MCredit): O 68 B; 0x0E5EE0's union constructors reach +0x50.
- 0x4DBEA0 (air boost state): X{char[8]} used as a 12-byte MSL string (0x0DCC90 zeroes 3 words).
- 0x508070: Loc116 40 B; 0x0FE1A0 memcpy 0x2C. Same s116 author pattern as 0x504B80.
- 0x30AB90: T{char[8]} used as a 12-byte SquirrelObject (hidden-result write by 0x1F45E0, reads of +8).
- 0x16C760 (read): q, v, mat are one 96-byte object at sp+0x1C0 in the original. The decomp splits them, so
  0x16EA60 reads src+0x10 / +0x20 from unrelated stack.

None of these 16 functions appears in the boot coverage. They run in gameplay: collision casts, Sonic states, credits, Squirrel glue.

Build-time check (`layout_check.patch`, `tools/audit/layout_patch.py`): the mwret plugin gains a diagnostic GIMPLE
pass (objects byte-identical, 7/7 units in the test). It prints `mwret-layout: FILE:LINE: FN: ...` for two cases:
- a constant mem* call or constant-offset access past a GCC local;
- a local smaller than the original callee's write extent for that GPR. The table is src/game/layout_extent.txt:
  13,076 addresses with an extent above one word, plus C aliases. gamelink sets `MWRET_LAYOUT_EXT`.

gamelink echoes the lines and keeps `<obj>.layout`. The expected output on the current tree is the rows above,
0x504B80 included, until they are routed.

Test `tests/audit/layout/run.py` (32 checks, 0 failures):
- analyser cases: 0x504B80, 0x190210, 0x28E300, 0x28C770, 0x5220B0, 0x1EDDE0 / 0x368390 tables, 0x3E7110 unknown
  args, 0x0E1480, 0x0E6360;
- extent rules: SDK str* reads, 0x201EA0 40 B;
- memdump on synthetic C: A / K / L / E records, including the hidden-result E record;
- calibration and the clean list;
- every confirmed bug is proposed;
- both patches apply; the patched plugin builds, is byte-identical and reports 0x504B80, 0x191E20 and 0x351300.

## 13. Heap allocation sizes and MW base-class tail padding (`layout_audit.py heap_rows`, `tailpad.py`, 2026-12-08)
Question: does a linked decomp function allocate a block smaller than the original does at the same call site? If it
does, a constructor (translated or decomp) writes past the block, and the heap corruption only shows in gameplay.

Method (same sweep as section 12; `memdump.cc` adds two records, `layout_sweep.py` exports `$MEMDUMP_ALLOC`):
- `H fn id callee size` for every allocation: operator new / new[] (also aligned), plus the game allocators in
  `build-abi/alloc_names.txt`. size is `c<N>` (constant), `m<M>+<B>` (array: n*M+B) or `?`. The result is base `h <id>`,
  so the A / E records show what the function and its callees store into the block.
- `N fn callee gpr value`: integer constants passed to calls (element sizes for `__construct_new_array` 0x539830).
- Original side: the constant (`li a0,N`) at the allocator call, or a computed size. Allocators: 0xD6550 Heap_Alloc,
  0xD6BD0 __nw, 0xD6BE0 __nwa, 0xD66E0, 0xD6690 calloc, 0x552A30 Havok pool (size in a1: the inlined class operator new
  of Hd), plus 4 wrappers (<= 0x40 bytes, j/jal to an allocator, a0 untouched): 0xDD5A0, 0x11C850, 0x13EAD0, 0x1F0C30.
- Classes, hard: alloc-smaller (constant decomp size not among the original's constants, and an original one is
  larger), array-elem-smaller (multiplier not an element size of the original / decomp construct_new_array and smaller
  than the largest), heap-self-overflow (own constant access past the block), heap-callee-overflow (a callee's original
  write extent through the block is larger than the block). Soft: alloc-larger, alloc-computed, alloc-noorig,
  heap-*-overread. Callee extents stop at the callee's exact arity (`build-abi/argmask_exact.txt`): a register past the
  last argument is stale.

Result (11,906 decomp functions compared; hand verdicts in `build-abi/heap_confirmed.tsv`):

| class | linked functions | executed | verdict |
|---|---|---|---|
| alloc-smaller | 466 | 1 | 466 real: tail padding (below), fixed at the root by `mw_tailpad.patch` |
| heap-callee-overflow | 12 | 0 | 12 fp: 0x1F4D40 a2 -> sq_pushuserpointer 0x116E00 a1 |
| heap-self-overflow, array-elem-smaller, soft classes | 0 | 0 | - |

- False positives: 12 / 478 hard-class functions (2.5 %). All 12 share one path. sq_pushuserpointer copies the
  pointer into a stack SQObjectPtr whose release path (refcount at +4) runs only when type & 0x08000000. The type is the
  constant OT_USERPOINTER 0x800, so the path never runs and the block is pushed only as a value.
- Rules that removed false positives during the hand pass: exact arity (SqCtor via 0x1F4D40 a2 -> 0x119AD0, 1 argument),
  element sizes (0x403400), and the Havok seed (0x4CE220: Hd::operator new is inlined as 0x552A30 with the size in a1).

**Root cause: Itanium tail-padding reuse.** GCC puts a derived class's first own field at the data size (dsize) of a
non-POD base. mwccps2 puts it at sizeof(base). Example: boost `sp_counted_base` is {s64 use_count_ @0, s64 weak_count_ @8,
__mwvp @0x10}, dsize 0x14, sizeof 0x18.
- GCC: `sp_counted_impl_p<T>::px_` @0x14 in new(0x18).
- MW: px_ @0x18 in new(0x20). Original 0x0F7610: `li a0,0x20`, `sw px,0x18(v0)`.
- The MW vtable 0x84ACD0 slot dispose 0xFBE30 (delete_member18_vslot14) deletes the word at +0x18, which is past the GCC
  block. So every shared_ptr created by decomp code frees garbage on its last release.
- Scope: 456 `operator new(0x18, align_val_t)` plus 10 `func_000D6BD0(0x18)` (class operator new), across about 40
  families (boost_shared_ptr_new 134, w9_..._heap_arg_ovl 28, w2_..._heap_inline3 28, w10_sp_new_inline2_ovl 23, ...).
  Hand-checked: 0x0F7610, 0x0F4E20, 0x198E20, 0x2ED3F0, 0x197190.

Fix (`tools/audit/patches/mw_tailpad.patch`, tools/gamelink.py): `tailpad()` runs on every decomp C++ unit after the
hw / long64 / sync rewrites. Each `struct|class N [<..>] [final] : BASES {` gets, after its `{`:
`typedef char __attribute__((aligned(MAX alignof(BASES)))) __mw_tpt; __mw_tpt : 0;`
- An unnamed zero-width bit-field is not a member, so aggregates, emptiness (EBO), standard-layout and the
  `__mwvp` position are unchanged. It aligns the next field to alignof(base), which is sizeof(base) rounded: MW placement.
- Skipped: enum bases, packed classes, virtual bases. Headers (src/game/include, include/) declare no derived classes.
- Dependent bases resolve at instantiation.
- Measurement (`tools/audit/tailpad.py` -> `build-abi/tailpad.tsv`): every linked decomp unit compiled with and without
  the rewrite, functions compared. 1,977 units declare a derived class; 483 units change code, 0 compile failures:
  - the 466 alloc-smaller functions;
  - 14 out-of-line `sp_counted_impl_p` constructors (w13 / w19_sp_counted_impl_ctor). The originals store px at +0x18
    (0x162B20, 0x0E9EC0); the decomp stored +0x14, so a block allocated by translated code kept px at +0x18 unset;
  - 0x310C60 / 0x2D0AF0 (`C_00852F50 : sp_counted_base`, px_ +0x18 and a flag byte +0x1C). The block is 0x20 in both
    layouts, so the size check could not see them;
  - overlay 0x98D6E0. Overlay addresses are outside the heap audit's range.
  No other class changes code. 1 of the 483 is in boot coverage: 0x4829C0 (w2_boost_shared_ptr_ctor_ptr_nvdtor #12).
- Re-sweep of the 483 rewritten units (`layout_sweep.py --tailpad` -> `layout_tp.tsv`): 0 heap rows. Only 0x4DBEA0's
  section-12 rows remain, and that function is already routed (b7).
- The rewrite stamp includes tailpad's source. Only units whose text changes recompile. Tail-padded units get their own
  `hw/<rel>.<inst>.cpp`, because family instances share a basename.

Executed low-confidence rows of `layout.tsv` (varidx 20, inlined 3, partial 2 rows; 24 functions): all hand-checked,
0 bugs. Verdicts are in `layout_confirmed.tsv`:
- varidx: loop / table indices bounded by the original;
- inlined 0x0D28B0 / 0x502A30: the 12-byte `__mwpmf`, the mwabi pmf rewrite;
- partial 0x504870 / 0x1E8710: the original moves the same bytes through a loop (walked pointer, unrolled u64 compare).

`abi_b8_forcebin.patch`: no rows. No heap row needs bin2asm: the 466 real rows are fixed by mw_tailpad, and the rest
are fp. `layout_patch.py` writes the patch only when `heap_forcebin.txt` has `bug` rows.

Test `tests/audit/tailpad/run.py` (14 checks, 0 failures):
- the patch applies, `layout_check.patch` still stacks on it, and the patched gamelink block is the measured `tailpad()`, in the stamp, after the sync rewrite;
- synthetic layouts with the exact decomp command:
  - before: the GCC baseline reuses tail padding;
  - after: sp_counted_impl_p is 0x20 with px_ @0x18; a non-POD {int,char} base, a dependent template base, two bases
    in both orders, a base-only class used as a base, `final`, `class ... public`, and `::` in template arguments all get MW offsets;
  - unchanged: POD bases, EBO, aggregate init, enum bases, comments / strings, packed;
- real unit families/boost_shared_ptr_new.cpp #0: only CFreeCamera_MakeSharedPtr changes, to new(32) and px_ @+24.

`test_audit.py` section 14 runs it and checks that every `tailpad` verdict is in `tailpad.tsv` and has no alloc-smaller row in `layout_tp.tsv`.
`tools/audit/tailpad_patch.py` regenerates the patch against the current gamelink.py.

## 14. Record-layout equivalence, mwccps2 vs GCC (`recdiff.py`, `dwarf1.py` -> `build-abi/recdiff*.tsv`, 2026-12-08)
Goal: catch layout classes by comparison, not by symptom, as tail padding was. Every record type in every linked decomp
unit is laid out by both compilers and compared.
- GCC: the unit's text exactly as gamelink compiles it (`build-abi/msrc`: mwabi `__mwvp`, W64, long64, hw), plus the b9
  tailpad rewrite. Built with the decomp command + `-g -fno-eliminate-unused-debug-types`; layouts are read from DWARF 5
  (`sh-elf-readelf`). Anonymous union / struct members are flattened into their owner. Local types and port-generated
  `__mw*` records are skipped.
- MW: the ORIGINAL text compiled by mwccps2 (wibo, config/compiler.json flags) with `-g`, plus one `T* __mw_rp_i;` per
  GCC record name, so MW describes every type GCC saw. Its DWARF 1 (`.debug`, several sections linked by `.rel.debug`) is
  read by `tools/audit/dwarf1.py`. MW numbers bit-field bit offsets from the LSB of the storage unit.
- Compared: sizeof, every base offset, every named field offset, and bit-field absolute bit positions and widths.
  MW names template instances without their arguments, so dwarf1 keeps each definition (`P`, `P#2`). An instance is
  matched by identical layout, or else by its member names and kinds.
  `__mwvp` is GCC-only, and MW DWARF does not describe the vptr: its position is checked through the fields around it.
- Harm: memdump gains `T fn record field` and `U fn record` records (fields / whole records each function accesses, at
  -Os after inlining). A difference is "touched" when a function of the unit accesses a moved field, or the whole record.
  Verdicts go in `build-abi/recdiff_confirmed.tsv`.
- alignof: `char a[__alignof__(T)]` records (`recdiff.py --align`), one per complete record of every unit whose ORIGINAL
  text has explicit alignment controls (aligned / packed / pack / mode(TI)) or a 64-bit template
  argument (common.h has none). Elsewhere a record's alignment is the max of its members' on both compilers, and every base type's alignment is in the rule probe.

Rule probe (`tests/audit/recdiff/probe_classes.cpp`, 77 records, both compilers, after the b9 rewrites):

| class | MW vs GCC | linked instances | fix |
|---|---|---|---|
| bit-fields, 32-bit and smaller containers: order, straddle, mixed types, bool / enum bit-fields (BF1-6, 8-13) | equal | all compared, 0 diffs | none |
| u64 bit-field crossing a 64-bit unit (BF7) | b @64 MW, @96 GCC | 0 (the 8 decomp files with 64-bit bit-fields are equal) | guard: recdiff sweep |
| wchar_t | not a type under the project mwccps2 flags (`declaration syntax error`) | 0 possible | none |
| enum size (SE, AE) | equal, 4 bytes | all compared | none |
| `#pragma enumsalwaysint off` enum (AES) | MW 1 byte, GCC 4 (pragma ignored) | 0 uses | reclayout: `__packed__` on those enums |
| packed enum attribute | MW rejects it | 0 possible | none |
| polymorphic / derived polymorphic (V1-V4, mwabi `__mwvp`) | equal | all compared | none |
| virtual bases | 0 decomp uses (outside templates) | 0 | none |
| one empty base (DE, DE4) | equal | all compared | none |
| 2nd empty base (DE2) | MW gives it a byte (size 8 / 4) | 0 | guard |
| empty member of the empty base's type (DE3) | MW +0, GCC +1 | 0 | guard |
| 2nd non-POD base in the 1st base's tail padding (MD, ME) | GCC reuses it (MB @6 / MW @8) | 0 | guard |
| `#pragma pack(push, N)` / `pop`, record-level `packed` / `__packed__` (PK1-3, PK7, PK8, PC) | MW ignores them: layout, alignment and code are identical with and without (probe + disassembly) | 0 layout diffs; 16 alignof-only (below) | reclayout: dropped where visible |
| plain `#pragma pack(N)`, member-level `packed` (PA, PB, PK4, PK5) | equal | all compared | none |
| long double (ALD, ALDS) | 8 bytes both; MW 8-aligned, GCC 4 | 0 uses | reclayout: f64 (8-aligned double) |
| record of only zero-length arrays (ZL, ZM) | MW 1 byte, GCC 0 | 1 (Sb, unused) | reclayout: `char __mw_z;` |
| 64-bit members, MW long (W1-W5, AL, ALL, AD, AWX) | equal (W64 / long64) | all compared | none |
| 64-bit template argument (TPA<s64>, TPA<f64>, TPU) | GCC drops the typedef's aligned(8) in a template argument: T = long long / double, 4-aligned (a @4, size 12 / MW @8, 16) | 1 unit uses one (v09_func_00139240 `VT<u64>`): T only behind a pointer, equal | guard |
| 128-bit (Q1, Q2, AQ, mode(TI)) | equal (aligned(16) value struct) | 355 records alignof-compared | none |
| alignof of bool, short, int, float, pointer, pmf, pdm, empty, char-only, polymorphic, bit-field records | equal | | none |

Sweep (b9 text, tailpad integrated): 12,680 linked decomp units (12,678 ok, 2 ok-partial); GCC records 25,603. 25,592 were
compared, including template instances (matched by layout / member kinds) and 2 nested records that MW names unqualified.
The other 11 are port-generated 128-bit value structs (`V`, `u128`, `dc_q128`), which are scalar TImode types in MW.
Their size and alignment (16 / 16) are covered by the alignof sweep and by Q1 / AQ. 1 size difference (Sb).
alignof: 108 units with explicit alignment controls or a 64-bit template argument, 355 records, 16 differ. Verdicts (`build-abi/recdiff_confirmed.tsv`, all
hand-checked; class report `build-abi/recdiff_class.tsv`):
- `Sb` (gameplay/s38_func_00156A50, `struct Sb { char x[0x0]; };`): size MW 1 / GCC 0. Declared, never used (no T/U
  access; object code identical with the `__mw_z` byte). Harmless.
- `H6Pk` x3 (h6_func_001F5020 / 5280 / 52E0, `#pragma pack(push, 1) struct H6Pk { s64 v; };`) and `U` x13 (Squirrel
  glue, `struct U { int p; u64 b __attribute__((packed)); } __attribute__((packed));`): alignof MW 8 / 4, GCC 1. Offsets
  and size are equal. Only used through pointers: `(H6Pk*)(self + 4)` and `U*` parameters. GCC's alignment of 1 gives
  byte loads, which are unaligned-safe. MW itself emits ldl/ldr there: for H6Pk because the pointer comes from a `u8*`
  (MW output is identical with the pragma removed), and for U::b because the member is packed. Harmless. Dropping the
  packing would turn the loads into `mov.l` pairs at self+4 / x+4: correct for 4-aligned objects, but no gain. So
  reclayout keeps invisible packing.
- 0 bugs, 0 false positives: every reported difference is real (checked by probe), and none is harmful.

`mw_reclayout.patch` (tools/gamelink.py +101, after mw_tailpad): `reclayout()` runs on every decomp C / C++ unit right
after tailpad and is in the rewrite stamp. Rules:
- `#pragma pack(push, N)` / `pop` and record-level packed are blanked, unless they are invisible. Invisible means: a struct
  of known-size fields, offsets and size equal packed and natural, used only through pointers.
- zero-size records get `char __mw_z;`.
- `long double` becomes `f64` (or an aligned(8) double when common.h is not included).
- enums under `#pragma enumsalwaysint off` get `__packed__`.

Linked today it changes the text of one unit (s38, Sb) and the code of none. It is a guard: a future decomp edit with a
visible pack, a zero-size member record, a long double or a small enum gets the MW layout at build time. The classes
with no rewrite (BF7, DE2, DE3, MD / ME, 64-bit template arguments; 0 linked instances) are caught by the sweep (`run_all.sh` section 14,
`recdiff.tsv` must stay empty except the verdict rows).

Residual: MW DWARF does not describe the vptr. Its position is covered by the fields around it (every field after a
vptr compared equal) and by the mwabi disassembly checks. 2 units are `ok-partial` (the MW probe needed fewer names;
1 of 2 types compared in each).

Test `tests/audit/recdiff/run.py` (20 checks, 0 failures). `test_audit.py` section 15 runs it, requires a verdict for
every difference, requires `recdiff_proposed.tsv` to be empty, and requires every remaining alignof row to be invisible
packing with a harmless verdict.

## 15. Incoming stack arguments (`stackarg_scan.py`, `stackarg.cc`, `stackarg_audit.py` -> `build-abi/stackarg/b11/*.tsv`, 2026-12-08)
Class: on SH-4, GCC passes some arguments on the stack at the callee's entry sp:
- int arguments 5+;
- float arguments 9+;
- a 64-bit pair or a 5..8-byte aggregate that no longer fits in r4-r7. It goes to the stack whole, and r7 stays free for
  later words. Doubles take even FP pairs.

These words are in the CALLER's outgoing area (the bottom of its frame, sized for its largest call). The callee owns
them, and GCC writes into them in four ways:
- a stack parameter's pseudo is REG_EQUIV to its slot and spills there;
- out-of-SSA coalescing puts other variables into the slot (`r_t0 = (s32)t0_` in translated code);
- an assigned or address-taken parameter lives in the slot;
- a sibcall rewrites the slot.

A caller that declares fewer arguments reserves less. This happens with per-file decomp declarations, translated
callers with argmask masks, and function-pointer / vtable calls. The callee's store then lands in the caller's frame.
This was the boot stop pc = 0x10 in MAutoSave: translated func_004FDCE0 wrote its t0 slot, which was the saved PR of
decomp FC550 (1 declared argument, no area).

A LOAD past the bytes passed reads garbage where MIPS had t0-t3. That is a lost argument if the original caller set
the register and the original callee reads it.

Method:
- **Binary scan** (`stackarg_scan.py ELF [--only NAMES]`) covers every function label of the linked ELF. It runs a CFG
  dataflow over sp, sp-derived registers, constants and words loaded from incoming slots (also through the function's
  spill slots). It follows delay slots, call clobbers, `mova` + `braf` switch tables, literal pools and `mova` float
  data, and long branches (`braf Rn`). It records every load (R), store (W) and address (A) at entry sp + k, k >= 0.
  A store of the word just loaded from the same slot is P (pass-through: memory unchanged). This replaces
  tests/vmu/stackarg/inarg_scan.py, which had false positives on shrink-wrapped frames and pool data.
- **GCC facts** come from `stackarg.cc`, an audit plugin run by `stackarg_sweep.py` with the exact gamelink decomp
  command. It records:
  - per definition (D): the incoming stack bytes and the slot of each parameter, emulated with the target hooks
    (INIT_CUMULATIVE_ARGS, by-reference rules, promote_function_mode, function_arg / arg_partial_bytes /
    function_arg_advance, hidden result pointer);
  - per function (R): crtl->args.size and outgoing_args_size;
  - per call (C): the stack bytes passed and the call kind (direct, function pointer, mwabi vtable slot `vt:<record>:<off>`);
  - stores to parameters (W).

  2,529 units were swept at b11, with 2,832 definitions. The emulation equals crtl->args.size on every one.
  `sh4_slots()` (Python) gives the same bytes and per-parameter offsets as the plugin. On all 2,812 swept callers the
  largest site equals outgoing_args_size. Units that were not swept use the b5 abidump class strings through
  `sh4_slots()`.
- **Join** (`stackarg_audit.py`):
  - Writers are non-translated functions that store W into their slots. A function's kind comes from its defining
    object: an `asm` unit anywhere counts as translated. Non-FUNC labels count as labels.
  - Sites are the calls to every function that reads or writes its slots. Callers are found four ways:
    - decomp callers come from the plugin C rows (exact);
    - mwabi vtable dispatch maps the slot word of the class's MW vtable to the original callee;
    - translated direct callers use the callee's argmask slots. PTMF helpers take 20 bytes;
    - translated `jalr` uses the universal 16 bytes, against every function in a game_fnptr data slot.
  - The verdict is "corrupt" when a store ends past the caller's outgoing area, and "garbage" when a load ends past the
    bytes passed.
  - For garbage, two things are checked for the MIPS registers behind the slots. At the ORIGINAL call site, `sitecls`
    gives set / incoming / clobbered / nosite. In the original callee, `build-abi/argmask_exact.txt` says whether the
    register is inside the exact mask.
  - Class B: decomp definitions with MW EE stack arguments, joined with their translated callers. These are integer
    args 9+ (`this`, the hidden result pointer and 64-bit values count as one GPR each), float args 9+, or variadic
    definitions (including C++ `f(...)`).
    - Direct translated callers come from the binary.
    - Indirect ones come from game_fnptr slots and from the original `lui`+`addiu` builds and data words.

Results (game_b11.elf, the 09:23 lead build: 30,795 labels; slot accessors: translated 6,394, decomp 245,
platform/lib 295):

| what | count | verdict |
|---|---|---|
| decomp writers | 2: func_0022CCF0 (`n = -n` on its 5th word, hidden result + 4 args), func_00224CF0 (MSL string replace, address-taken arg) | their callers pass the full area (0x22CCF0: translated 0x1DC7F0; 0x224CF0: decomp 0x224B20 8 B, translated 0x53C180): 0 corrupt |
| platform writers | 5: chan_cmd and IMP_libsd_17 (sibcalls rewriting their 5th word), sndfi_call and 2 statics of the generated IRX driver | prototype-checked platform callers: 0 corrupt |
| KOS / newlib writers | 3: vmufs_setup, __ssvfiscanf_r, __gethex | library-internal callers: 0 corrupt |
| false positive | 1: ic_entry_mask (KOS data word in .text, not a FUNC) | excluded |
| pass-through stores (P) | 19 functions: 12 ADX/AIX `__wrap_func_006A*/6B*` forwarders, dc_inflate_ex, sdr_rpc, dc_sndf_rpc, 2 libstdc++ dyncast helpers, ... | benign: the same word goes back. This holds even for decomp callers of the ADXT wrappers, which pass 0 bytes |
| translated writers (b11, before the mips2c volatile fix) | 71 | 15 corrupt sites from decomp callers that pass 0 bytes (func_00526050 x3, func_0050B770 x3, func_004BC870 x2, func_002BD1C0 x2, func_001E1910, func_0036C300, func_003E8900, func_00487EA0, func_004A9F20, func_004B2CE0). `tools/mips2c.py` volatile stack params (b12) removes them. Verified on the b12 ELF (`build-abi/stackarg/b12`, 30,300 functions scanned): 0 translated writers, 0 corrupt sites; 4,505 short reads (translated callees 4,103, platform 402, decomp 0); lost arguments 0; class B 5 definitions, all safe |
| reads past the passed bytes | 4,138 sites, 1,037 callees: translated 3,714 (decomp callers), platform stubs / dc_ptmf 402, decomp 7 (translated callers) | MIPS caller regs: clobbered 11,951, incoming 3,051, nosite 226, set 31. In the original callee's mask: 82 (all at clobbered sites except below). The rest are universal calls forwarding t0-t3 that the original callee never reads |
| lost arguments | 2 sites, 1 callee: func_00536000 <- 0x506010 / 0x508430. Its s64 args a3-a5 sit on the SH-4 stack, while the translated callers pass u32 slots, so t0 / t1 are set and read | routed by force_bin (args9 rows, b12) |
| class B (MW stack args 9+) | 9 decomp definitions. 4 are routed in b12 (0x289BA0, 0x395F70, 0x3D6660, 0x1F3180). 2 read args 9+ but have only one decomp caller, which passes all args: 0x32D6D0 MakeSharedPtr3 (20 B, jal 0x32CEF0) and 0x226670 (28 B, jal 0x226A30); neither has a translated caller, and the address is never taken. 3 are variadic and read no slot (0x15E530 is `rts; mov #0,r0`, plus 0xE9D30 and 0x2DAB00). Members: 7,760 member definitions, at most 7 int-class args with `this` | 0 new force_bin rows |

Fix, decomp callees: `mwret_stackarg.patch` (tools/gccplugin/mwret.cc, new GIMPLE pass `mw_stackarg` after "cfg").
- The pass decides stack-ness with the same target-hook emulation as the audit plugin.
- For every stack-passed by-value parameter it does four things:
  - replace the parameter by a local in the whole body;
  - insert `local = parm` on the entry edge;
  - mark the PARM_DECL volatile;
  - clear its addressable flag.

  The parameter is then read once, never a pseudo, never coalesced, never written.
- By-reference parameters (the callee only reads the pointer) are skipped. So are DECL_BY_REFERENCE parameters and
  parameters with a value expression.
- Plugin flags: `-fplugin-arg-mwret-no-stackarg` (off, for measurement) and `-fplugin-arg-mwret-stackarg-stats`
  (lists the rewritten parameters).

The pass was measured on every linked decomp unit that defines a function with stack parameters (456 units, built
with the gamelink command, objects scanned):
- 0 functions store into an incoming slot;
- text 98,466 -> 99,398 bytes (+932): 150 units grow (at most +32 B, s121_func_00536000), 11 shrink.

On b11 it changes no linked hazard (0 corrupt decomp sites). It is the guard for what the audit cannot see:
- 12 decomp function-pointer calls that pass stack bytes to unknown targets;
- future decomp edits and routes;
- vtable slots whose callee changes.

Translated callees are covered by the mips2c volatile stack parameters. Platform code needs no change: its writers have
prototype-checked callers, and its forwarders only pass words through.

Test: `tests/audit/stackarg/run.py` (17 checks, with `--run` 25, 0 failures):
- emulation == crtl->args.size on the fixtures;
- site bytes and call kinds (short declaration 0, full 8, variadic 12, function pointer 12, vtable slot 4);
- the unpatched fixtures store into their slots: int 5 address-taken, pair, float 9, aggregate, hidden result,
  `this` + 4, and the func_004FDCE0 coalescing pattern;
- with the pass, none stores, and exactly the expected 12 parameters are rewritten;
- the sibcall fixture (`fx_sib.c`, kos-cc -O2) gives P for re-stored words and W for a changed word;
- `--run` (flycast) calls each fixture from an asm caller that reserves no area, with canary words at the callee's entry
  sp. Unpatched, 5 fixtures change the caller frame; patched, 0. Results equal the full-argument calls.

`test_audit.py` section 16 runs that test and checks:
- the sh4_slots cases;
- emul.tsv is empty;
- fix_writers.tsv is empty;
- args9.tsv has no ROUTE row. A future candidate gets a ready row in `args9_forcebin.txt`; "ROUTE + xargs" means decomp
  callers pass args 9+ and need a dc_xargs.c entry;
- every lost-argument callee in sites.tsv is force_bin-routed;
- the newest snapshot (bNN with writers.tsv, now b15) has no corrupt writer site and no translated writer.

## 16. Full rerun on b13 / b15 (2026-12-08)
Sections 1-11 ran on the b13 link (objs.list 12:05, `tools/argmask.py` with the overlay / MI-secondary-vtable soundness
patch; argmask_def / argmask_exact now peak at about 1.2 GB, so run_all.sh caps them at 1500 MB). Sections 12-14 ran on the
generated sources of the b15 tree. Section 15 ran on the b15 ELF (`build-abi/stackarg/b15`). Command:
`tools/memguard.sh 1800 env SN=b15 sh tools/audit/run_all.sh` (run_all.sh now requires SN).

| class | b13 / b15 result | open harmful | fix |
|---|---|---|---|
| 1 pass-through / shape | 54 short or shape sites, all at original sites where the registers are clobbered; 0 definite or shape owners, 44 possible-only | 0 | force_bin_abi integrated |
| 1b signatures | 11,804 linked decomp functions with an exact mask; 5 OPEN rows: 3 benign, 2 false positive | 0 | force_bin_1b7 integrated |
| 3 wide indirect | 103 non-universal signatures, 8 indirect targets (3 decomp, 5 translated); `build-abi/wide_indirect.txt` == `src/game/wide_indirect.txt`; 4,144 of 6,847 jalr sites can reach one, 0 reach only wide targets | 0 | integrated |
| 7 data shadows | 745 definitions: 626 ok-overridden, 117 info, 2 ok-singleton, 0 BUG | 0 | dshadow_rule + the 2 vtable units integrated |
| 11 return values | 339 float-returning functions (was 323). New class 3f: 273 pairs (82 executed) read f0 only in the delay slot of the next branch / call; mips2c b15 handles those sites. 3a 249 accidental, 3b 273 / 3c 857 fixed by fret, 3e 24 fixed, force_bin proposals 0 | 2 callees: func_0018AF10, func_0054F320 (translated, 0 executed). b15 types their callers' calls f32, but the callees are not in src/game/fret.txt, so they are still defined u32 and fr0 is stale | `ret_abi.patch` = src/game/fret.txt refresh (+16 functions, 12 evidence updates) |
| 12 layout | 11,806 functions compared. The confirmed classes have 0 open (0x504B80 routed). 12 heap-callee-overflow false positives. Low confidence, not proposed: partial 4, varidx 115, noorig 1, inlined 35 | 0 | layout_forcebin integrated; `layout_check.patch` (optional guard) applies |
| 13 tail padding | integrated: 1,974 units rewritten, 480 change code (466 functions by symbol + 14 by unit address), alloc-smaller 0 in layout.tsv | 0 | mw_tailpad integrated |
| 14 record layout | 12,580 units, 25,480 records compared: 0 size / offset diffs, 16 alignof-only (invisible packing) | 0 | mw_reclayout integrated |
| 15 stack args (b15) | 0 translated writers, 0 corrupt sites. 12 other writers: 6 platform (new: `unpack`, static in dc_vu1.c, every caller sees the prototype), 3 lib, 2 decomp, 1 label. 4,592 short reads, 0 lost arguments; class B: 5 safe | 0 | `mwret_stackarg.patch` (guard: 240 units, 0 stores left, +920 B) |

Class 3f, the audit gap closed here. `ret_abi.f0_read_lab` stopped at the next branch, as mips2c did before b15. A read of
f0 in that branch's delay slot (`jal X; nop; jal Y; mov.s $f12, $f0`) runs before the branch and is X's result. Only
direct `jal func_` sites are scanned. The mixed f/v function is 0x53A030 (`__ptmf_scall`): its callers read v0 or f0
of the target, and mips2c emits `dc_ptmf_scall_f` per site.

Patch status against HEAD (5dd7ed2b):
- Integrated: force_bin_abi, force_bin_1b7, layout_forcebin, ret_abi_forcebin, dshadow_rule, mwret_eediv, ee_div,
  mw_tailpad, mw_reclayout, ret_abi (mips2c / gamelink part).
- Integrated in the lead's own form: fpscr_round_zero (main.c), ee_sqrtf (dc_ee_math.c), wide_indirect.
- Ready: `mwret_stackarg.patch` and `ret_abi.patch` (fret.txt refresh; fret.txt is an asm-unit dependency, so every
  translated unit re-translates once).
- Optional: `layout_check.patch`. It stacks with mwret_stackarg in either order, and the stacked plugin builds. Also
  optional: `fpu_detect.patch` (dev).

The tests now accept the integrated state:
- sigshort: an integrated force_bin_1b7 counts as routed.
- retabi: the f0_read_after hunk superseded by b15 is reconstructed from the pre-patch function. Added checks: the fret
  refresh applies, and the f0_read_lab delay-slot cases.
- tailpad: `tailpad.py` measures integrated units by stripping the inserted bit-fields; round trip checked on
  boost_shared_ptr_new #0.
- test_audit: tail-padding functions now translated from the binary (force_bin) count as covered.
