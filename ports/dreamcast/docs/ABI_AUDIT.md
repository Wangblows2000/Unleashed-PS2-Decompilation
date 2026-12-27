# Static ABI audit (MW/EE original vs GCC/SH-4 port)

Owner: ABI-audit workstream. Tools `tools/audit/`, tests `tests/audit/test_audit.py`, results `build-abi/` (machine-readable),
proposed lead-file changes `tools/audit/patches/*.patch` (apply from repo root: `git apply ports/dreamcast/tools/audit/patches/X.patch`).
Already-fixed classes are not re-reported: MW long 64-bit, >8-byte aggregates by reference / hidden return, 16-aligned locals,
lui/addiu across calls, missing returns, custom-delete dtors, family-instance vtables, weak/COMDAT merging (-fno-weak),
MW vtable CSV conflicts, 12-byte MW pmfs (mwabi `__mwpmf`).

## Rerun
```
. ./env.sh && tools/memguard.sh 1800 env SN=bNN sh tools/audit/run_all.sh   # SN = build label; heavy steps memguarded inside, -j2
tools/memguard.sh 1500 ~/src/venv/bin/python tests/audit/test_audit.py   # 78 checks + 1 info, 0 failures (b19, 2026-12-08)
# test_audit.py imports rabbitizer: without it, it re-executes itself under ~/src/venv/bin/python (or exits saying so)
~/src/venv/bin/python tests/audit/eediv/run.py     # plugin EE-division test (section 9), 0 failures
~/src/venv/bin/python tests/audit/sigshort/run.py   # class 1b (0xE9C00 case + force_bin_1b7.patch), 0 failures
~/src/venv/bin/python tests/audit/dshadow_link/run.py  # class 7 two-TU link + dshadow_rule.patch, 0 failures
tools/memguard.sh 1000 ~/src/venv/bin/python tests/audit/retabi/run.py   # section 11 return-value ABI, 56 checks, 0 failures
tools/memguard.sh 1000 ~/src/venv/bin/python tests/audit/layout/run.py    # section 12 layout fidelity, 35 checks, 0 failures
tools/memguard.sh 1000 ~/src/venv/bin/python tests/audit/tailpad/run.py   # section 13 tail padding, 14 checks, 0 failures
tools/memguard.sh 1000 ~/src/venv/bin/python tests/audit/recdiff/run.py   # section 14 record-layout equivalence, 19 checks, 0 failures
~/src/venv/bin/python tests/audit/stackarg/run.py [--run]   # section 15 incoming stack args, 17 checks (--run: 25, 2 flycast runs), 0 failures
~/src/venv/bin/python tests/audit/fpsem/run.py     # section 17 float semantics: probe reference model, scan, report, fpsem_flags, sqrt_eq
# section 17 data: fpsem_scan.py SNAP (static), fpsem/build_flycast.sh + run_flycast.sh (probe boot), fpsem_report.py --classes
tools/memguard.sh 1500 ~/src/venv/bin/python tests/audit/xlfail/run.py   # section 18 translation failures, 6 sections, 0 failures
tools/memguard.sh 1500 ~/src/venv/bin/python tests/audit/pmf/run.py      # section 19 data-only entry points + exit path, 0 failures
OVL_OUT=build-abi/ovl/out tools/memguard.sh 1500 ~/src/venv/bin/python tests/audit/ovl/run.py   # section 20 code overlays + FILEIO, 0 failures
~/src/venv/bin/python tests/audit/fwd/run.py   # section 21 implicit argument forwarding (0x125A300), 0 failures
~/src/venv/bin/python tests/audit/abort/run.py # section 22 game termination (stg031 mtc0 in InitTLB), 0 failures
~/src/venv/bin/python tests/audit/xargs/run.py # section 26 stack-arg callees called by a non-func_ name, 0 failures
~/src/venv/bin/python tests/audit/afsone/run.py # section 23 zero-length one. entries (0x8585916C), 0 failures
~/src/venv/bin/python tools/audit/bad_stack.py SERIAL [ELF]   # resolve HEAP_ALLOC BAD / abort / exit stack lines
```
Inputs are copied from `build/game` (objs.list, nmcache, argmask, funcaddrs, syms.ld, stubs.c) plus `sh-elf-nm` of
`build/unleashed.elf` (`build-abi/elf.nm`); `build/` is never written. Patches already integrated by the lead are detected
(reverse-apply, or >= 90 % of the added lines verbatim after later lead edits) and tested on the current files. The
eediv / layout / stackarg tests decide this from the file contents only (`tests/audit/patchstate.py`: >= 90 % of a
patch's significant added lines present in every target), since patches the lead lands together on mwret.cc invalidate
each other's hunk context; the stackarg baseline is the same plugin with `-fplugin-arg-mwret-no-stackarg`.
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
| 17 | PS2 float semantics (section 17): x/0, overflow, sqrt(-x), NaN compares, denormals, cvt.w.s, exp-255 data, fused madd, doubles; static sites + flycast probe with an EE / SH7750 reference model, b18 boot | 0 deviating ops in the fixed classes and 0 in compares; 1 exp-255 chain (uninitialised stack after a singular-matrix early-out, 18,051 ops, recomputed per call, harmless in boot); fused madd 33,737 of 1.1 M FMAC executions differ by 1-3 ulp | `fpsem_flags.patch` (accepted for b19: -ffp-contract=off, mips2c -fno-math-errno); detection for gameplay: probe / `fpu_detect.patch` |
| 18 | Translation failures (section 18): trap stubs and units that do not translate | b18: 124 symbols (41 final failures, 101 traps), 23 referenced from main-region code, 0 hit in boot; 110 are overlay-region code | `xl_link.patch` (13 resolved), `xl_mips2c.patch` (sweep: 1 of 24,711 functions and 1 of 1,724 asm units left, a non-function fragment); overlay link proposal |
| 19 | Data-only entry points (section 19): functions after a tail call `j` / computed `jr`, reached only through PMF constants {delta, -1, f} or function tables, so discovery misses them and the closure window skips them | b18: 181 (111 PMF, 70 table), 111 reachable from linked code and not linked; hit: 0x351C90 (`computed call to PS2 code 00351c90 not linked` in the attract movie), followed by a reset and a static-init fault on the reboot | `pmf_entries.patch` (gamelink `data_entries`), `pmf_test_rules.patch` (test_rules 16), `exit_halt.patch` (reset path: halt, no warm re-entry); integrated for b19 |
| 20 | Code overlays (section 20): overlay-region code linked as main code; the MWo3 BINs never loaded (b19 disc has no BIN/, func_0053B870 = mips2c copy); sceOpen failing before its RPC (FILEIO version handshake) | b19: 157 overlay-region functions in the main image (44,720 B), MActionSonic state 0 retries ENM_DAY.BIN every frame; no `FIO:` line in any log | `ovl_gamelink`, `ovl_overlays`, `ovl_makefile`, `ovl_platform`, `ovl_game`, `ovl_test_rules` .patch (11 per-overlay SH-4 images built at make time, `dc_overlay_load`); `fio_version.patch` (integrated) |
| 21 | Implicit argument forwarding (section 21): decomp C/C++ that matches the original bytes but calls a computed target with fewer arguments than the original forwards from its own entry registers (`void func_00108500() { D_00870A30(); }`); native-prototype narrowing then cut the forwarder's mask | b19+ovl / b20: the particle allocator trampolines 0x108500 (new) / 0x1084F0 (delete) narrowed 8 8 -> 0 0; 5 translated new callers pass no size, 1 delete caller no pointer; hit: `HEAP_ALLOC BAD: size 0x125A300` (stg041) / 0x125A680 (stg031) / 0x11AA040 (stg131) = TEMP_SMALL free block - 0x260, r4 left by func_000DCD20 in loadMem 0x100530, MActionSonic load sub-state 5 | `argmask_forwarder.patch` (gamelink `ind_forwarder` -> force_bin: 18 computed-tail forwarders translated from the binary), `force_bin_fwd.patch` (11 non-tail computed forwarders, `tools/audit/fwd_scan.py`), `force_bin_fwd_direct.patch` (21b: 4 direct forwarders, exact callee reads) |
| 22 | Game termination (section 22): the game ends only through EE newlib abort() 0x67B560 / _exit 0xD0218 / Exit 0x662B58; translated, Exit runs the PS2 TLB reset 0x662A98 -> 0x661F00 -> InitTLB 0x661F40 (mtc0) | b20+fwd stg031 (0x12): halt `PS2 instruction 'mtc0' in func_00661F40` at field 6918, after state 7 and the AREA allocations; the requester and the MSL fprintf(stderr) text are lost | `game_abort.patch` (sdk_map: abort -> `dc_game_abort`, Exit -> `dc_game_exit`, in dc_heapcfg.c: print caller + stack code words, halt) |
| 23 | Zero-length one. container entries (section 23): build_dc_afs.rebuild() gave a size-0 entry no slot, so its offset is the next entry's data; the original walker 0xFD750 reads every *.one child's count whatever the size | stg131 (0x3C) ms_load 3 and Dragon Road 2nd load cycle: `HEAP_ALLOC BAD TEMP 0x8585916C` = new(0x20202065 * 44 + 16), count = "e   " of "space   "; b21 stack new <- FD750+0x134 <- FD750 <- FD610 <- E9260; 75 walks in 4783 containers (e.g. AFS 772 stage_effect.one) | `afs_zero_entry.patch` (assets/tools/build_dc_afs.py: 32 zero bytes per size-0 entry, the original layout); AFS rebuild |
| 24 | Abort message (section 24): 318 of the 319 abort() sites print their MSL message with fprintf(stderr) 0x67D008 first; the DC build has no PS2 stderr, so dc_game_abort could not say which check failed | b22 Dragon Road abort: only the caller and stack were known (the message was found by hand: 0x7C3180 "vector::at index out of range") | `abort_msg.patch` (`--wrap func_0067D008` keeps the last stderr/stdout format; dc_game_abort / dc_game_exit print it) |
| 25 | Implicit forward into a vcall on `this` (section 25): the original calls `this->vslotN` with a declared parameter left in its register (MWCC); the decomp member call omits it (`self->unk_v9()`) and GCC reuses the register | b22 stages 0x18 / 0x12 / 0x3C: abort() in vector::at 0x1FF6F0, index = the CRigidBody vtable 0x850280: CPhysicsUnit_vfunc03 0x201E30 passed r5 = the vtable to SetCollisionFilter 0x1EFD40 (rb+0x2C filter info); the broadphase pair filter 583770 -> 1F30B0 -> 1EF830 -> 1FF1D0 looks it up at hkWorld addEntity | `force_bin_fwd_this.patch` (00201E30, 001EFFC0; fwd_scan section-25 rule, now also over units linked under SYMBOL names) |
| 26 | Stack-argument callee called by another name (section 26): xargs.h routed decomp calls of translated stack-arg functions through dc_xargs.c by `func_X` names only; a callee linked under its SYMBOL name is called by that name | static (named-unit sweep after section 25): std_exception_Destruct7_0022D050 -> CForwardPathControllerSingleOffset_Construct 0x22D450, 10 integer args; args 9-10 (Mtx*, void*) read from a stale dc_mips_argsp | `xargs_named.patch` (xargs.h define for the name, XARGS(func_0022D450), gamelink XARGS_NAMES takes any `#define NAME X__gcc`) |
| 27 | Implicit argument written by the original (section 27): the original writes an argument register after its last call (`lw a1,0(s0)`: p = *out, tested, then passed) and leaves it for the call; the decomp's matching call omits it (`o->v1()` for `o->v1(p)`) | b23 / b24 stages 0x18 / 0x12 / 0x3C at load (fields 12072 / 10785 / 9434): `FAULT evt 0040 pc func_0010C6C0 tea 0x74E02F86`: InvokeTargetByIdWithFileLine 0x10BBF0 passed r5 = the receiver's vtable 0x84E970 as the message; message dispatch 0x10C1A0 -> 0x539B80 read **(msg+0xC) = code bytes of slot 0x1CFC10 | `force_bin_fwd_def.patch` (41 functions) refined by `fwd_def_refine.patch` + `force_bin_fwd_def_trim.patch` (3 rows; 32 verified temporaries in tools/audit/fwd_def_fp.txt) |
| 28 | Data-window code pointer to an unlinked function: a record array walked by a pointer (formed base, `addiu r,r,0x54`) holds factory pointers whose targets the closure never pulled in; fnptr.c leaves the raw MIPS word | b25 Dragon Road field 11942: `FAULT pc 003fd670 tea 003fd670` in func_001F8480 (record +0x4C of GIM_SONIC_SPRING, table 0x7BFE10 walked by func_001F84C0) | `gamelink_walked_tables.patch` (closure rule) + `tools/audit/data_fnptr.py` (report; FAIL on walked tables) |
| 28b | Linked but unmapped: a SYMBOL-named instance of a multi-instance family unit is linked under its own name, but game_funcs has no address entry for it, so fnptr.c leaves vtable/data words raw | b25 0x3C: `FAULT pc 00255A30 pr func_0010C1A0`: vtable 0x8510F0 slot 1 = 0x255A30 (CMessageProcess_..._MsgResetForRestartStageBeforeSet_vfunc01) entered the handler map D_00880270 raw; b26: 614 such data words | `gamelink_addr_map.patch` + data_fnptr `unmapped` / `chain` FAIL classes |
| 29 | Function table with NULL holes: gamelink's whole-table rule stopped at the first NULL word, so entries after it stayed raw MIPS addresses | CRI cvFs device interfaces DVCI 0x791278 / MFCI 0x796EA0: +0x60 (0x6B9F58 / 0x6BE640) unlinked, called by the linked dispatcher func_006B6D98 (`handle->dev->+0x60`) | `gamelink_fn_table_holes.patch` + data_fnptr `table` FAIL class |
| 29b | Split lui/addiu function address: mips2c folded pairs at most 12 entries apart, and its lone-lui test looked only 9 ahead, so a far pair became `&func_XXXX0000 + lo` (wild SH-4 pointer) and the target was never linked | func_00583120 (lui a1 @0x583124 .. addiu @0x583164 -> 0x583450), 0x5840F0, 0x5F5A70, 0x601B90: 6 unlinked callbacks; 0x3D2BD0 / 0x43FC20 passed CVector_Destruct raw; 6 overlay chunks (ENM_DAY / ENM_NIGH included) | `mips2c_fold_window.patch` + `tools/audit/code_fnaddr.py` |
| 30 | Overlay function reached only through a pointer, sitting right after an indirect tail-call stub: the discovery sweep ran through the stub's `jr v0` (not `jr ra`), so the function had no fn_tab entry | b28 0x3C: `GAME: computed call to overlay code 008e6690, not resident` (ENM_NIGH 0x8E6690 behind stub 0x8E6680 `lw v0,0(a1); jr v0`, formed 170 times); the same stub + function in 8 of 11 overlays, ENM_DAY 0x8D9500 behind `jr t9` | `overlays_ptr_entries.patch` + `tools/audit/ovl_fnset.py` |
| 31 | EE preemption lost behind native waits: a wake from IRQ / INTC-dispatcher context only set `pending`, applied at the holder's next EE syscall; the holder (main) sat in KOS waits (cold pager, disc) and slow game code, so READY higher-priority threads never ran | b29 Dragon Road hangs at ms_state 7: `ps2k: cur 1 dispatch_off 0 pending 1`, thr 3 (func_006A5028, prio 16) / thr 4 (func_006A5130, prio 18) READY forever | `ee_preempt.patch` + `tests/audit/eesched` (host model) + `tools/audit/native_waits.py` |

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
Since 27 Dec 2026 the vtable words of the 8 targets (12 words; no other data word of the executable or the overlays and no lui/addiu pair of the executable holds
such an address) are patched to the adapters `W_func_X` themselves (gamelink.py), so a word >= 0x40000000 is called as it is once the
halves are published: inline at the sites of src/game/hot_indirect.txt (mips2c `mips_rs_w`), in the first line of mips_resolve_w
elsewhere. mips2c.py stops the build when code builds the address of one of the 8.
A matched C++ unit that calls such a virtual itself would hand its halves over in registers, not in dc_wide_hi: none does (virtuals
with a 64-bit or by-value parameter in src/ and include/: slots 3, 26, 46, 47); a new one has to call through mips_resolve_w.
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
  and nothing after it writes r0 (as a tail call the callee's r0 is the result all the more); `gcc_ret` re-verifies them on
  each run (it must read `jmp @Rn` as the end of such a body).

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

2026-12-25: `f0_read_after` followed the code only up to the first branch: a float result read behind one was dropped
and a stale f0 used. Now all paths up to the next call or return. SLUS (17,245 functions): 57 call sites, none lost; the
translated ones are in 0015EEA0, 001B8BE0, 001C5E50 (boost gauge without length), 0026EF00, 002ADCD0, 002AEE70, 002B82B0,
002D7A10 (3D camera), 002E0DD0, 00306E00, 003383F0, 003CCB50 (FOV), 003D81B0, 00421110, 00446D20, 0046FEB0, 00471400 (virtual
+0x84), 004EDD20, 004EF080, 004F40F0, 00540D10 and the libm units 00674888, 00675BD8, 006760B0; overlays: none.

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

## 17. PS2 float semantics, quantified (`fpsem_scan.py`, `fpsem/fpsem_probe.h`, `fpsem_report.py`, 2026-12-08)
Sections 8-10 fixed division, rounding and sqrt. This section measures every class of EE-vs-IEEE difference: static
sites, how many execute in a boot, and how many executed operations give a different result on SH-4 than on the EE.

### Method
- **Static** (`tools/audit/fpsem_scan.py SNAP`; SNAP = `build-abi/fpsem/gdi_b18`: b18 ELF, objs.list, nmcache, unitclass,
  GDI):
  - MIPS side: original instructions of every linked function, by link form (translated = mips2c from asm / bin2asm,
    decomp = GCC from C). The form decides each site's semantics.
  - SH-4 side: the linked ELF decoded by recursive descent from each function entry (`reach()`: bra / bt / bf targets,
    delay slots, casesi tables bounded by their `cmp/hi`, braf through a literal). Reached as code: translated 83.5 %,
    decomp 79.9 %, VU 84.8 % of the bytes; the rest is literal pools and switch tables. A linear sweep counted table data
    as FPU opcodes (VU: 11,131 "fmac", really 9; 2 translated "fdiv without literal", really 0).
- **Dynamic** (`tools/audit/fpsem/build_flycast.sh`): a private flycast core. Its interpreter runs every F-line opcode
  between `fpsem::pre()` and `fpsem::post()`; FLYCAST_INTERP=1 selects the interpreter, FPSEM_OUT the table. Per
  (pc, event): count, first operands, caller.
  - Occurrences: inf / NaN / denormal operands, results and FPU loads (with address); zero divisors; negative sqrt;
    NaN / inf compares; ftrc out of range; arithmetic under RM != 01 or DN = 0; PR=1; executions per pc.
  - Reference model: every executed fadd / fsub / fmul / fdiv / fmac / fsqrt / fcmp / ftrc is recomputed twice.
    EE: exp-255 operands -> sign|Fmax, denormals -> 0, chop, x/0 -> sign-xor|Fmax, sqrt |x|, product rounded before
    the add, cvt.w saturating by sign. SH7750 under the port's FPSCR: RM=01, DN=1 (denormal operands and results 0),
    IEEE inf / NaN, fused fmac, ftrc NaN -> 0x80000000. hw != EE is a deviation `d_*`; flycast != hw is `emu`.
  - `FPSEM_WATCH=w,...`: every 32-bit store (mov.l, movca.l, fmov) of a watched word, with its address.
- Boot: `FLYCAST_DIR=build-abi/fpsem/fly FLYCAST_INTERP=1 FPSEM_OUT=... tools/run_flycast.sh
  build-abi/fpsem/gdi_b18/disc.gdi 3600` (60 emulated s, 230 s wall). There was no pad script (no input) and the
  default flycast controller, so the boot ends at the AUTO_LOAD memory-card CAUTION window waiting for a press. No heap
  exhaustion occurred (26 TEMP allocations, no HEAP EXHAUSTED line). Gameplay is not covered. FPU code ran in 79
  translated and 69 decomp functions; no VU1 kernel ran. The b17 snapshot (14:27) gave the same classes (`ref3600.tsv`).

### Semantics per form
| EE op | EE | translated (mips2c) | decomp (GCC) | VU0 macro (mips2c) | VU micro (vu1c) |
|---|---|---|---|---|---|
| div.s / vdiv | x/0, 0/0 -> sign-xor Fmax | dc_ee_divf | eediv plugin (non-constant divisor) | dc_ee_divf | vu_div |
| rsqrt.s / vrsqrt | zero divisor -> sign(a) Fmax | dc_ee_rsqrtf | none in C | dc_ee_rsqrtf | vu_div(a, sqrtf(fabsf(b))) |
| sqrt.s / vsqrt | sqrt(abs x) | sqrtf(fabsf) | __wrap_sqrtf = sqrtf(fabsf) | sqrtf(fabsf) | sqrtf(fabsf), all 88 sites |
| add / sub / mul overflow | +-Fmax | FPSCR RM=01 | RM=01 | RM=01 | RM=01 |
| madd.s / vmadd; mul + add | product rounded, then the add | `acc + a*b` -> FMAC (fused) | a*b+c -> FMAC | `acc + a*b` -> FMAC | -ffp-contract=off: two roundings |
| c.eq / c.lt / c.le | ordered, no NaN | C compare (false on NaN) | C compare | vmax / vmini `a > b ? a : b` | - |
| cvt.w.s / vftoi | saturates by sign | (s32) = ftrc | ftrc | (s32)(x * 2^n) | vu_ftoi (saturates) |
| exp-255 operand | +-Fmax | IEEE inf / NaN | same | same | same |
| denormal operand / result | 0 | DN=1: 0 | same | same | same |

### Result (b18, `build-abi/fpsem/b18_3600.tsv`, `fpsem_report.py gdi_b18 b18_3600.tsv --classes`)
Game code = translated + decomp + VU. "hw != EE" = executed operations whose SH7750 result differs from the EE result
(pcs in parentheses). sqrt executes 0 fsqrt because every translated / decomp sqrt is a call to newlib's software
`sqrtf`, so its argument is protected by the fabsf before the call (static). The probe still sees the operands in
`__ieee754_sqrtf` (lib): only the exp-255 chain below reaches it.

| class | MIPS sites | SH-4 sites (game code) | executed pcs / ops (game code) | events (pcs) | hw != EE (pcs) |
|---|---|---|---|---|---|
| x/0 (div.s, rsqrt.s, vdiv, vrsqrt) | div 1,188 + rsqrt 168 + vdiv 18 + vrsqrt 5 | fdiv 1,138 | 56 / 374,468 | div0 0 (0) | d_div 0 (0) |
| overflow to inf | arith 26,643 + varith 2,051 | farith 98,561 | 954 / 3,688,781 | res_inf 0 (0) | d_rnd 0 (0) |
| sqrt / rsqrt of a negative | sqrt 114 + vsqrt 18 + rsqrt 168 + vrsqrt 5 | fsqrt 103 | 0 / 0 | sqrt_neg 0 (0) | d_sqrt 0 (0) |
| NaN / inf in compares | cmp 6,009 | fcmp 19,689 | 211 / 796,569 | cmp_nan 3,285 (2), cmp_inf 382 (2) | d_cmp 0 (0) |
| denormal operands | - | - | - | opnd_den 7,658 (10) | d_den 0 (0) |
| float -> int (cvt.w.s / ftrc) | cvtws 1,118 + vftoi 2 | ftrc 3,129 | 68 / 155,623 | ftrc_oor 0 (0) | d_cvt 0 (0) |
| exp-255 data in arithmetic | infnan_const 1 | - | - | opnd_nan 21,333 (7), opnd_inf 0 (0), load_nan 49,994 (61), load_inf 252,208 (160) | d_nan 18,051 (7), d_vec 0 (0) |
| fused madd (FMAC) | - | fmac 8,469 | 291 / 1,101,782 | - | d_fma 33,737 (26) |
| double precision (PR=1) | - | pr1 66 | 1 / 1 | pr1 1 (1) | - |

| class | harmful (boot) | fix | test |
|---|---|---|---|
| x/0 | 0 | integrated: ee_div (mips2c), mwret_eediv (decomp), vu_div | `tests/audit/eediv` (2.1 M vectors x 3 FPSCR modes), test_audit ee_div, probe_test x/0 |
| overflow | 0 | integrated: fpscr_round_zero (RM=01; IEEE round-to-zero overflow = +-Fmax) | `tests/audit/fpu_test`, probe_test Fmax*2, every boot table: rm_near 0 |
| sqrt of a negative | 0 | integrated: mips2c fabsf, ee_sqrtf, vu1c fabsf | test_audit ee_sqrtf, fpsem: 88 VU sqrt sites use fabsf, probe_test sqrt(-4) |
| compares | 0 (d_cmp 0) | none needed so far | probe_test: -1 pattern == -1 pattern (EE true), +NaN > 1 (EE true), -NaN > 0 (same) |
| denormals | 0 on hardware | integrated: DN=1 (KOS default, set again in main.c) | probe_test den * 2^30, every boot table: dn_off 0 |
| float -> int | 0 (d_cvt 0) | none: ftrc saturates by sign like cvt.w.s; only a +NaN pattern differs (EE 0x7FFFFFFF, SH-4 0x80000000) | probe_test ftrc +NaN, ftrc 3e9 |
| exp-255 data | 0 in boot: one chain, recomputed every call, no compare reads it | none in bulk (below); detection: this probe, `fpu_detect.patch` V trap on hardware | probe_test NaN + 1, inf * 0; store watch |
| fused madd | precision only: 1-3 ulp | `fpsem_flags.patch` (-ffp-contract=off; accepted for b19) | fpsem fx_madd (FMAC with gamelink FLAGS, none with the patch), probe_test fused vs two-step |
| double precision | not measured (1 op in boot) | none | - |

### Findings
- **Fixed classes stay fixed.** Over 49.4 M FPU operations, no division by zero, no inf result, no negative sqrt, no
  out-of-range ftrc. All arithmetic ran under RM=01 / DN=1, so no game FPU code runs on the exception-entry FPSCR.
  d_div, d_sqrt, d_rnd, d_den, d_cmp, d_cvt and d_vec are 0.
- **NaN / inf data is moved, rarely computed on.**
  - 56,558 NaN-pattern (49,994 in game code) and 252,208 inf-pattern loads into FPU registers; most are bit copies through FPU registers (exact
    on SH-4): integer words (-1, -10) in float-typed copies, 0x7F800000 words in the 0x286000-0x28D000 code and the libm wrapper
    0x67B168.
  - Compares on them: 3,285 NaN and 382 inf compares at 4 pcs, outcome identical on both (0x517F30 `s == 0`,
    0x2896A0 `640 == -1 pattern`, 0x50A760 / 0x2184A0 inf == inf).
- **The one exp-255 chain** (18,051 deviating ops at 7 game pcs, every call of the camera update 0x29DA80, about 27
  per second):
  - 0x29DA80 copies the 3x4 matrix of the camera object D_008775B8 (+0x100) to the stack and calls 0xD7AF0.
  - 0xD7AF0 (decomp) inverts it via 0xD7B90 (asm fallback, translated) into a local, then copies the local back. For
    a singular matrix (det == 0, `c.eq.s` at the top), 0xD7B90 returns without writing its output.
  - The local then holds stack words left by the MW soft-float double routines (0x6887A0 unpack_d stores 0xFFB38A00
    there: store watch). The pattern spreads as 0x7FF38A00 / 0xFFF38A00 into the frustum planes at +0x00..+0x8C of
    D_008775B8 and through the normalise 0x517F30 / rsqrt 0x516E20.
  - EE: the same garbage is a finite +-1.4e38-class number; results are finite garbage. SH-4: NaN.
  - Both are recomputed from the matrix on every call (no accumulation in 0x29DA80). No compare read the planes in this
    boot: d_cmp 0. In gameplay, culling would compare against them; a singular camera matrix there would cull
    differently (EE: garbage planes, SH-4: every NaN compare false).
  - Not a bulk fix: a load clamp (exp 255 -> sign|Fmax) on every FPU operand loaded from memory touches all of the
    26,643 + 2,051 VU0 arithmetic sites for one known chain. Detect instead: the probe for emulator runs, and
    `fpu_detect.patch` (V/Z/O traps, EE result, section 8) on hardware once gameplay runs. If gameplay shows the
    singular case, the targeted fix is in 0xD7AF0's caller chain (the camera matrix), not in float semantics.
- **Fused madd**:
  - GCC contracts a*b+c into FMAC. flycast models FMAC as `std::fma`, with one rounding, and the probe's hardware model follows it.
  - The EE rounds the product first (PCSX2 MADD.S); the VU micro code already uses -ffp-contract=off for this reason.
  - Static: FMAC sites, translated 7,938 and decomp 522 (VU 9).
  - Boot: 1,101,782 game FMAC executions at 291 pcs. 33,737 (3.06 %) differ from the two-step result, at 26 pcs, by
    1-3 ulp: CSD layout (0x28AA10-0x28DB90), the libm kernels (0x679C78, 0x679D70), the camera (0x29DA80).
  - `fpsem_flags.patch`: `-ffp-contract=off` in gamelink FLAGS, plus an OBJ_RECIPE bump (full recompile).
    `fpcontract_cost.py` measured it on the 20 + 20 units with the most FMAC: translated +0.31 B, decomp +1.18 B per
    removed FMAC. Fewer moves into fr0 offset the extra fadd. Total about +3 KiB. 0 real FMAC left; the 5 objdump
    shows are the 0x7F7FFFFF literal.
  - It buys bit-identity with the EE's rounding (physics drift as on the PS2), not a visible fix. Accepted for b19.
- **Double precision**:
  - Decomp f64 code (66 fcnvsd / fcnvds sites) runs on the SH-4 FPU under RZ. MW used soft-float doubles, which round to
    nearest.
  - 1 such op executed in boot. Platform / lib doubles (__ieee754_log for audio pitch, geometry) are port code.
- **Side finding (performance, not semantics)**:
  - Translated sqrt.s / vsqrt and the rsqrt helper call newlib `sqrtf`. Its `__ieee754_sqrtf` is software, with no
    fsqrt: about 37.6 k calls per 60 s boot.
  - `fpsem_flags.patch` also gives mips2c units `-fno-math-errno` (`M2C_FLAGS`; same OBJ_RECIPE bump): GCC inlines
    FSQRT. mips2c always emits `sqrtf(fabsf(x))`, so errno was never set. Decomp units keep the call, because their
    sqrtf goes through `__wrap_sqrtf` (the fabsf; section 10).
  - Same result bit for bit (`tests/audit/fpsem/sqrt_eq.cpp`): the linked newlib `__ieee754_sqrtf` machine code
    (232 B, from the ELF) runs on a small SH-4 interpreter. Its rounding step is a run-time float add of the globals
    `one` / `tiny`, so it follows FPSCR.RM. The interpreter result is compared with FSQRT (IEEE, RM=01, DN=1 operand
    flush):
    - every mantissa of 2 binades (both exponent parities), 4,098 mantissas of every other exponent, specials, and
      negatives through fabsf: 18.9 M inputs, 0 unexplained differences;
    - under RN the two are also equal (65,536 / 65,536), and newlib(RN) differs from FSQRT(RZ) on 32,668, so the
      check is sensitive to the mode;
    - one difference by design: a denormal |x| gives 0 under FSQRT with DN=1, which is the EE result; newlib gives
      the true root. The newlib `sqrtf` wrapper returns the `__ieee754_sqrtf` result unchanged for non-negative inputs
      (disassembly), and `__wrap_sqrtf` only adds the fabsf.
  - Measured on the 24 mips2c units with the most sqrt sites: .text 56,603 -> 55,991 B (-612 B), 42 sqrtf calls ->
    52 inline FSQRT (11.8 B per site). Estimated over all 296 translated sqrt / rsqrt sites: about -3.5 KiB, which offsets the +3 KiB of
    -ffp-contract=off.
- **Emulator only**: `emu` 1,641 at 0xD8000 (decomp). flycast computes denormal operands as non-zero (section 8);
  hardware with DN=1 matches the EE there.

Tools / files:
- `tools/audit/fpsem_scan.py` (static; `--sh4-only`), `tools/audit/fpsem/fpsem_probe.h` + `build_flycast.sh` (probe
  core, `FPSEM_WATCH`).
- `tools/audit/fpsem_report.py` (per event / kind / function, `_fn.tsv` with callers, `--classes` table).
- `tools/audit/fpcontract_cost.py` (-> `build-abi/fpsem/fpc/cost.tsv`), `tools/audit/patches/fpsem_flags.patch`.
- Test `tests/audit/fpsem/run.py`:
  - probe_test.cpp: 16 reference-model / event cases;
  - scan reach(): casesi, literal, padding;
  - report join;
  - fpsem_flags.patch: the fx_madd.cpp fixture (FMAC -> FMUL + FADD), the mips2c PRELUDE fixture (sqrtf call ->
    inline FSQRT, no FSRRA), decomp left without -fno-math-errno;
  - sqrt_eq.cpp: newlib sqrtf (linked code, interpreted) == FSQRT bit for bit under RM=01 / DN=1;
  - snapshot checks, and per boot-table guards: rm_near / dn_off / div0 / res_inf / sqrt_neg 0, and d_* 0 in the fixed
    classes.
- In test_audit as one check.

## 18. Translation failures (`xlfail.py`, `xlsweep.py`, `xlunits.py` -> `build-abi/xlfail/`, 2026-12-08)

PROGRESS item 2 ("~63 units still fail: rare EE ops, varargs builtins") is stale. Counted on the b18 link (snapshot
`build-abi/xlfail/b18`: report.txt, stubs.c, units.lst, nmcache):
- 143 unit failures in report.txt. 102 are rescued by gamelink's bin2asm fallback (linked, translated from the binary;
  exact): 70 units GCC rejects (34 "taking address of rvalue", 6 `u64` undeclared, 4 mips2c outputs with an
  undeclared `la D_X` symbol, the rest single cases), 16 mips2c `@label` branch targets, 14 mips2c `D_X` memory operands, 2 `@label`
  definitions. 41 fail for good.
- 101 trap stubs. Failed + trapped = 124 distinct symbols. No trap was hit in the b18 boots.
- No varargs-builtin failure exists in b18 or in the whole-binary sweep.

| class (xlfail.py) | symbols | from main-region linked code | fix | test |
|---|---|---|---|---|
| overlay-region function referenced by the main link (trap) | 72 | 8 (0x2F12C0 `j 0x8DDA30`, 0x2F12A0, 0x2F0CE0, 5 w13 `CC_` ctors) | overlay link (below) | census |
| bin2asm on an overlay-region address (reads past SLUS) | 35 | 3 (0x95CD40, 0x967320, `CC_008DD990`) | overlay link; gamelink no longer sends them to bin2asm (`in_code`) | xlfail 1 |
| overlay-region decomp unit does not compile | 3 | 0 | overlay link | census |
| family PMF placeholder not in the family table (trap) | 8 (5 instances) | 8 | instance recompiled from the binary (bin2asm fallback) | xlfail 1, 3 |
| C++-mangled free function vs C-linkage `func_` (trap) | 2 | 2 (p5_func_00272F40) | alias to the C definition (pointer / integer parameters only) | xlfail 1, 4 |
| `func_`/`lbl_` name for a data address (trap / bin2asm past the image) | 2 | 2 (`func_008867F0` dtor-chain node, `lbl_0086FF30`) | absolute symbol in syms.ld | xlfail 1, 2 |
| bin2asm on data in the text tail / switch-case fragment | 2 | 0 (data-only) | none needed (0x682298 fragment, 0x6FF200 data) | census |

Whole-binary sweep (`xlsweep.py`: every inventory function of [0x0D0000, 0x6FF1E4) through bin2asm + mips2c, and every
decomp asm unit through mips2c; translation only):
- current mips2c: 24,707 / 24,711 functions and 1,690 / 1,724 asm units translate. Failures: `padduw` (crt0 0xD0008),
  `pcpyh` (0x67E998 memchr, 0x67ECC8 memset; both SDK-aliased), 16 + 2 `@label`, 14 `D_X` operands, 0xE4BEC.
- with `xl_mips2c.patch` (patched copy run as tools/mips2c.py): 24,710 / 24,711 functions and 1,723 / 1,724 asm
  units translate (`build-abi/xlfail/sweep_rare/`). The 36 non-fragment failures and the 4 `la D_X` units also
  compile with gamelink's command (`xlunits.py`, 40 / 40).
- 0xE4BEC is not a function: a switch-case fragment the inventory lists (branch target before its entry; the asm
  unit holds a raw `.word` branch). Nothing links it.

Patches (lead-owned files):
- `tools/audit/patches/xl_link.patch` (gamelink.py):
  - `in_code()` over CODE_RANGES: bin2asm only for code addresses (force_bin, bin_fallback, no-source path);
  - `func_`/`lbl_` names of data addresses -> absolute symbols in syms.ld (no trap);
  - `_Z13func_X<pointer/integer params>` -> alias of the C-linkage `func_X`;
  - a family instance whose object still references a placeholder PMF member (`W\d+Pmf`) that mwmangle / names cannot
    resolve is recompiled from the binary (fail line `[-> bin2asm fallback]`).
  - Expected on b18: 13 symbols resolved; left: the 110 overlay-region symbols and the data-only 0x682298 fragment.
- `tools/audit/patches/xl_mips2c.patch` (mips2c.py):
  - MW inline-asm local labels: `@L<8 hex>` -> `L<8 hex>` (keeps the jump-table label form), other `@name` -> `at_name`;
  - `D_XXXXXXXX[+-off]` operands of loads, stores and `la` -> the PS2 address (syms.ld defines every D_ symbol
    absolute at its PS2 address and weakens object copies). MW assembles `lw rt, D_X` gp-relative or as
    `lui at` + `%lo(at)` (b18 0x53C3FC: `lui at` in a delay slot); which one is not in the source, so a function that
    also names `at` stays unsupported (bin2asm fallback). None of the 20 units does;
  - `move rd, rs` (rabbitizer's print of `or rd, rs, zero`) -> `or` (64-bit copy);
  - `pcpyh`, `padduw` (unsigned saturating word add).
  - Outputs of every unit that translated before are byte-identical (1,690 asm units + 1,500 sampled binary
    functions; only `CPlayerSpeedPosturePluginOnWater_vfunc00` changes: its `la D_0084A2C0` did not compile before).
- `tools/audit/patches/xl_test_rules.patch` (tests/translator/test_rules.py section 15): `@L` / `@name` labels, D_
  load / store / likely-slot store / `la` / `lwc1`, `move`, the `at` guard, sh-elf-g++ compile, pcpyh / padduw run on
  the host against the EE definitions (a non-saturating padduw fails it), xl_link rules when integrated. Sections
  skip with an info line when the patch is absent.

Overlay link (proposal, no patch: HANDOFF item 6). 110 of the 124 symbols are overlay-region code (ENM
0x8CEA00-0x983B00, boss 0x983B00-0x9A6980; 11 MWo3 overlays, one resident per region). 96 overlay-region objects
are linked into the main image today, although the overlay code proper is tools/overlays.py's. 11 symbols are
referenced from main-region code. Proposal: gamelink stops pulling overlay-region symbols into the main closure and
routes the 11 main-code references through `dc_overlay_resolve` (src/platform/dc_overlay.c), the same way unlinked
code pointers in data already keep their MIPS address.

Rerun:
```
. ./env.sh; ~/src/venv/bin/python tools/audit/xlfail.py build-abi/xlfail/b18          # census -> xlfail.tsv
XLSWEEP_TMP=/tmp/x tools/memguard.sh 1500 ~/src/venv/bin/python tools/audit/xlsweep.py build-abi/xlfail/b18   # current mips2c
XLSWEEP_MIPS2C=<patched mips2c.py> ... xlsweep.py build-abi/xlfail/sweep_rare           # with xl_mips2c.patch
tools/memguard.sh 1500 ~/src/venv/bin/python tests/audit/xlfail/run.py                   # 6 sections, in test_audit
```

## 19. Data-only entry points and the reset path (`pmf_census.py` -> `build-abi/pmf/`, 2026-12-08)

b18, about 20 s into the attract opening movie (M0_01):
`GAME: computed call to PS2 code 00351c90 not linked (caller 0x405b326c)`, inside func_00356A00 (CConverse_SqDispatch).
The system then reset, and the reboot faulted in static init (TLB miss va 0x185345c4, pc 8c215346).

How the target is formed:
- CConverse_SqDispatch 0x356A00 copies a 12-byte pointer-to-member from its argument to the stack.
- It then calls `__ptmf_scall` 0x53A030, which does `lw at, 0(t9); lw t8, 4(t9); lw t9, 8(t9)`; `bltz t8` takes the
  non-virtual path; `jr t9`.
- The PMF value comes from the constant {0, -1, 0x351C90} at 0x760370. It is the only data word holding 0x351C90.
  Squirrel registration 0x352350 copies these records into native closures with `ld` / `lwc1`.
- 0x351C90 is a 16-byte member thunk, `j 0x3444B0; nop; nop; nop`. It sits right after the previous thunk's `j`.

Why it is missed:
- Discovery adds starts from three sources: jal targets, the first word after `jr ra` + delay slot, and
  lui+addiu-built addresses. None of them sees a function that follows a tail call `j` or a computed `jr` and is
  reached only through data. So 0x351C90 is not in funcaddrs.
- The closure's existing PMF rule (a 32-byte window after each address a linked function forms, `w in inv_set2`)
  therefore skips it.
- It is the same class as the function-table runs: a frame-opening function after a `j` breaks the run of known starts.

Class census (`tools/audit/pmf_census.py`, b18 game_funcs and funcaddrs). 181 entry points outside discovery:

| kind | targets | linked | reachable (closure window from linked code) | reachable, not linked |
|---|---|---|---|---|
| PMF {delta, -1, f}, 0x754xxx-0x768xxx | 111 | 2 (by name) | 110 | 108 |
| function tables: task tables 0x7C0xxx (35), library 0x82xxxx-0x83xxxx (27), Squirrel class 0x75Axxx (5), 0x79xxxx (3) | 70 | 0 | 3 | 3 |

- Shapes: 96 frame-opening functions, 36 `j` thunks (19 16-byte member thunks + this-adjusting
  `j f; lw a0, N(a0)`), 35 MW virtual-call thunks (`lw t9, 0x1C(a0); lw t9, N(t9); jr t9`), 14 other.
- Each of the 111 reachable-unlinked targets is a potential `not linked` reset at runtime; 0x351C90 is the one b18
  hit.
- Excluded on purpose:
  - jump-table case labels: about 230 data words point right after a `jr reg` dispatch or into padding;
  - PMF-shaped words with a non-4-aligned delta (0x7A66D4 {-1, -1, 0xFA000});
  - targets with no terminator before them.

Fix: `tools/audit/patches/pmf_entries.patch` (gamelink.py, +28 lines).
- New `data_entries(img, word, known)`, called once in function discovery (the pickle key includes gamelink's
  source).
- A data-window word whose code target comes right after a function end (`j` / `jr rs` + delay slot, nop padding
  skipped) is a start when either:
  - it is the function word of a PMF {s32 delta, 4-aligned, |delta| < 64 KiB; -1; f}, or
  - the target opens a frame (`addiu sp, sp, -N`).
- On the real binary it adds exactly the 181 entries.
- The existing closure rules then link them: the PMF window, function-table runs, and SQRegFunction arrays.
  bin2asm / mips2c translate each as a direct tail call (`j` thunks) or a `jr t9` switch with a `mips_resolve`
  default (virtual thunks).
- Sample objects are 0.8-1.9 KB.
- Cost: `argmask_eff.txt` changes, so every asm unit is retranslated; objects recompile only where the C changes.

Tests:
- `tools/audit/patches/pmf_test_rules.patch` (test_rules section 16):
  - synthetic image: in are the PMF member thunk after `j`, the virtual-call thunk, and the task entry after `jr t9`;
    out are the jump-table label after `jr t0`, the bad-delta PMF, the mid-function word, and the known start;
  - real binary: 0x351C90, 0x16B4A0 and 0x32DA20 in; jump-table labels 0x64D748 and 0x5C3828 out.
- `tests/audit/pmf/run.py` (in test_audit) adds the census and the exit-path evidence.

Reset path:
- KOS `arch_exit` -> `exit` -> ARCH_EXIT_RETURN returns to the boot loader. Without dcload, the boot ROM re-enters
  1ST_READ.BIN with .data as the first run left it. KOS re-initialises and .bss is cleared, but in-place one-shot
  fixups are not idempotent.
- `sndfi_relocate` (irx2c) adds the image base to SNDFI.IRX's R_MIPS_32 words in the `sndfi_img` C array. The word at
  +0x12EB8 holds 0x12F44, the "SNDF Driver Ver 2.28(...)" format. After a second rebase it reads
  2 x 0x8c290b40 + 0x12F44 = 0x185345c4: exactly the faulting TEA (strlen from vfprintf in the [kernel] thread, right
  after "AICA-SD: SPU2 mirror").
- `tools/audit/patches/exit_halt.patch` (src/main.c):
  - an `atexit` handler halts every exit / arch_exit (the fatal port traps) when no dcload is attached
    (`irq_disable`, `sleep` loop) after printing `UNLEASHED-DC: exit -> halted (...)`. `tools/run_flycast.sh`'s
    `--until-serial` stops on that line;
  - a .data first-entry flag halts a warm re-entry (`arch_abort` from the fault handler skips atexit);
  - the trap stays the last line of the log.
- LoadExecPS2(self) keeps `arch_reboot` (a real reset, which reloads the disc).

b19 verification:
- `pmf_census.py` on the b19 link (base: b18 funcaddrs) finds 0 targets that are reachable and not linked:
  - PMF: 110 of 111 linked, including every reachable one;
  - tables: 8 of 70 linked, including all 3 reachable;
  - func_00351C90 is in .cold at 0x405b2fac.
- The lead's `build/run_b19_idle` (title_idle.pad) and `run_b19_title` (title_bgm.pad) PASS. M0_01 opens twice, so
  the attract movie loop completes. There is no `not linked` line and no reboot.
- test_audit has 0 failures on b19. The rows written as bug reproductions for patches the lead has since integrated
  now check the integrated behaviour:
  - class 1 0x4FE6E0: the caller is force_bin-routed, and the translated calls pass a2 as (lo, hi);
  - wide_indirect, ee_div: decided by behaviour, since the lead's later edits keep patch(1) from applying;
  - dshadow / eediv / retabi: decided by patchstate. retabi rebuilds the pre-patch baseline across the lead's
    `BZERO` insertion.
- wide_indirect is integrated, and b19's mips2c emits `mips_resolve_w` for the slot-10 site 0x2C6564. It is not an
  open bug.


## 20. Code overlays: per-overlay SH-4 images instead of overlay code in the main image (`tools/overlays.py`, `src/platform/dc_overlay.c`, 2026-12-08)

Section 18 found 110 of the 124 trap / failure symbols in the overlay regions. The main closure pulled overlay-region
symbols in as if they were main code: b18 links 157 overlay-region functions (44,716 B of SH-4 code). That code is only
valid while the matching overlay is resident, and a region holds one of several overlays at a time.

Load path (SLUS_218.46 disassembly; `test_rules` 17 and `tests/audit/ovl/run.py` check it):
- `func_000E8C10` (stage setup) calls `func_0053B870(path, buf)` twice:
  - at 0xE8C5C for ENM_DAY / ENM_NIGH.BIN (gp-0x7598 table, day / night flag from `func_000E7D50`), with buf =
    `func_000E8D90(1)` = 0x8CEA00;
  - at 0xE8D14 for the boss BIN (table 0x754640, index from the stage id), with buf = `func_000E8D90(2)` = 0x983B00.
- `func_0053B870` makes these calls in order:
  1. `jal 0x53B900` (open / size / read / close of header + text + data; `n <= 0` -> return 0);
  2. FlushCache(0) and FlushCache(2) (`jal 0x6584E0` x2);
  3. memset(buf + n, 0, hdr[+0x14]) (`jal 0x67ECC8`);
  4. `jal 0x539FB0`(hdr[+0x18], hdr[+0x1C], 0, 0), which runs the overlay's static-init table; then return 1.

Design:
- **gamelink** (`ovl_gamelink.patch`, +14 lines): `ovl_code(a)` (0x8CEA00-0x9A6980) symbols are not compiled or prefetched.
  The ones that linked main code names become 16-byte thunks in stubs.c (`ovl_thunk_asm`:
  `mov.l a, r1; mov.l &dc_ovl_tramp, r0; jmp @r0; nop`). Report: `overlay_refs N thunks M` and `ovlthunk <sym> <addr>`
  lines.
- **overlays.py** (`ovl_overlays.patch`): the 11 MWo3 BINs are discovered, translated (mips2c, gamelink's compile
  command and masks) and linked per overlay into a DCO1 image at base 0 and DELTA. The relocations are the words that
  differ by exactly DELTA.
  - The descriptor `dc_ovl_desc` comes first. It holds the function table sorted by PS2 address, the own-image code
    pointer words, and the main-data words that hold this overlay's function addresses (vtables of overlay classes).
  - Calls to main functions resolve to the main ELF's absolute symbols. A main function the main link lacks becomes a
    trap stub, and the stage fails unless `--allow-traps`; `src/game/overlay_roots.txt` (GAME_ROOTS) supplies them.
- **Runtime** (`ovl_platform.patch`): `dc_overlay_load` replaces `func_0053B870` (sdk_map, `ovl_game.patch`). It does
  the same steps: the original read `func_0053B900`, memset of the bss, the original init-table runner `func_00539FB0`.
  Between the read and the init it attaches `BIN/<NAME>.SH4`:
  1. detach the region's previous overlay (main-data words back to PS2 addresses);
  2. read, check sum32, relocate, `dcache_wback` / `icache_sync`;
  3. patch the own-image and main-data code pointers to SH-4.
  - Resolution: `dc_overlay_resolve(ps2)` looks up the resident overlay's table. `mips_resolve` uses it for computed
    calls, and SH-4 pointers into a resident image pass through. A thunk call reaches `dc_ovl_tramp`, which saves
    r4-r7 / fr4-fr11 / PR, resolves, and jumps.
  - A function that is not resident reports `GAME: call to overlay function ...` and halts.
- **Build** (`ovl_makefile.patch`):
  - `build/overlays/stamp` = overlays.py build, depending on gamelink's funcaddrs / argmask_eff;
  - `$(ST)/ovl` = overlays.py image against `$(TARGET)`, writing `$(DISC)/BIN/<NAME>.SH4` and the original `<NAME>.BIN`;
  - disc.gdi and dist depend on it.

Build-time translation (no runtime translation; MEMORY "build-time, not runtime"):
- `overlays.py build` runs at make time. It reads each MWo3 BIN from the original disc image (11 files, ENM_DAY /
  ENM_NIGH at 0x8CEA00, nine bosses at 0x983B00), splits the text into functions, and translates them with the same
  mips2c and compile command as gamelink (gamelink's argmask_eff for main callees). It compiles one object per
  function chunk: 218 chunks, 0 failures.
- `overlays.py image` links each overlay against the finished main ELF (`--just-symbols` on the main symbols plus
  `game_funcs`) and writes `BIN/<NAME>.SH4` (DCO1) next to the original `BIN/<NAME>.BIN` in `$(DISC)`. `make_gdi.py`
  stages `$(DISC)` as it does for every other file. The SH-4 image is plain data on the disc.
- At run time `dc_overlay_load` only reads, relocates (one add per relocation word) and patches pointers. No MIPS
  instruction is decoded or executed. The original BIN is still read to its PS2 address because the game reads its
  data (vtables, tables, the init table bounds at hdr+0x18/0x1C) there.
- Boundary rule: a main-code jal / j target counts as a function start of an overlay only where the target follows a
  function end (`jr` / `j` + delay slot, at most 9 nop padding words). 0x91A810 and 0x923280 lie inside ENM_DAY functions and
  are ENM_NIGH functions. Splitting ENM_DAY there made a nested copy branch back before its start ("unsupported
  branch target"). They are recorded as `main_mid` in the manifest.
- `game_funcs_map`: the image link takes the main ELF's `_func_X` addresses from `game_funcs` (the PS2 -> SH-4 table
  gamelink emits) when the symbol was renamed (e.g. `func_000DBD90` linked as `NNObject_Destruct`). A remaining
  miss is a trap stub and fails the stage.
- Memo exclusion (`dc_mips_rt.c`): `mips_resolve` results for overlay addresses and resident image pointers are not
  stored in `dc_rmemo`, because residency changes when the region's overlay is replaced.

FILEIO handshake (secondary finding, `fio_version.patch`):
- The read reaches the disc through sceOpen 0x65D770. Before its RPC, sceOpen calls 0x65D478, which does
  memcmp(0x8A8E28, "3100" @0x77BF5C, 4). On a mismatch it does memcmp(0x8A8E28, *(0x77C020) = "....", 4), then
  memcmp("3100", "....").
- 0x8A8E28 is reply word 0 of FILEIO init (fno 255, 0x65D270 -> 0x65D410). The native server replied 0, so every
  sceOpen returned -0x20004 without reaching `fileio()`. That is why no "FIO:" line appeared, and why MActionSonic state 0
  retried `func_0053B870` every frame.
- The fix replies "3100". The client reads the reply through the 0x20000000 alias, a cacheable view of the same pages
  (dc_psmem.c), so the read is coherent.

Results (namespace link of the current tree + the patches, `build-abi/ovl/`, 2026-12-08):
- `overlays.py build`: 11 overlays, 8,513 functions in 218 chunks, all translated and compiled.
- `overlays.py image`: 11 DCO1 images, 0 trap stubs. SH-4 / MIPS text ratio 1.87x-2.44x:

  | overlay | SH-4 image | functions | relocations |
  |---|---|---|---|
  | ENM_DAY | 1,023,872 B | 2,223 | 5,390 |
  | ENM_NIGH | 1,402,496 B | 2,951 | 8,154 |
  | bosses (9) | 84,704-284,032 B | 127-612 | 270-1,287 |

- Main ELF:
  - 26 thunks, all for main-code `jal` targets: 2 resolve in both ENM overlays, 24 only in ENM_NIGH;
  - 8,045 main-data words holding overlay function starts, each in its overlays' patch tables;
  - no overlay address in `game_funcs` / `fnptr`;
  - 2 overlay-region `func_X` names remain. They are 12-byte family forwarders: a family file defines main and
    overlay instances, and they jump to the family's shared main body.
- RAM against b19 (`build-snap/unleashed_b19.elf`):
  - freed: 157 overlay-region functions (44,720 B of SH-4 code);
  - added: 26 thunks (416 B), 172 main functions the overlay images call that b19 did not link (27,278 B), and the
    runtime (1,744 B);
  - net main-image code: -15,282 B.
  - While an overlay is resident, its image is on the KOS heap: ENM_DAY 1.0 MB, ENM_NIGH 1.4 MB, boss <= 0.28 MB.
  - The original BIN still occupies its PS2 region, as on the PS2.
- Disc: `BIN/` adds 11 MWo3 BINs (2.1 MB) plus 11 SH-4 images (4.3 MB). The private GDI is 495.6 MB used, and `validate_gdi` reports OK.
- Tests:
  - `tests/audit/ovl/run.py`: 0 failures. Sections: patches, loader + FILEIO evidence, boundary rule, chunks, 11 images,
    26 main-code targets, 8,045 main-data words, thunks / forwarders, RAM;
  - `test_rules` section 17: 0 failures in the namespace;
  - test_audit row 20 runs the ovl test.
- Boot (`build-abi/ovl/run_dr1`, private GDI = b19 tree + the patches, `tests/stage/dragon_road_a1.pad`, RAM32,
  FULLMMU, framebuffer emulation):
  - Attract and title are no worse than b19 (same pad path; poke at field 5399).
  - Sequence:

    | field | event |
    |---|---|
    | 5472 | mode 4 |
    | 5488 | MActionSonic state 0 |
    | 5522 | ENM_DAY MWo3 header read (`ovl_id` 1) |
    | 5573 | `OVL: ENM_DAY SH-4 image at 0x8de90080 ... 2223 functions, 5390 relocations` |
    | 5574 | `OVL: ENM_DAY resident (135 image + 2785 main-data code pointers, 0 unresolved)` |
    | 5582 | state 1 (stage files) |
    | 5583 / 5665 | AFS 4659 / 3050 read |
    | 5665-6080 | load sub-state 1 -> 5 |

  - The first fault comes at field 6112: `HEAP EXHAUSTED: game heap TEMP cannot satisfy 0x125A300 bytes`. The
    request comes through operator new (0xDD5A0 -> Heap_Alloc 0xD6550) in load sub-state 5 of `func_000E8DB0`.
    0x125A300 (18.4 MB) is more than the PS2's own TEMP under config 1 (24 MiB block minus 0xA60800 fixed,
    about 0xD9F700), so the size itself is suspect; this is not a budget shortfall. It is outside the overlay path:
    no overlay function is in the trace ring, which holds only vsync-handler entries.
  - No CHN.AIX, no countdown.
  - FILEIO now answers. The only `FIO:` lines are 3 x `open 'rom0:ROMVER': no such device` at boot. That call used
    to fail with -0x20004 before the RPC and now fails with -ENODEV; both are negative.

## 21. Implicit argument forwarding: register forwarders translated from the binary (`tests/audit/fwd/run.py`, `tools/audit/fwd_scan.py`, 2026-12-08)

The dr1 bench on b19+ovl stops at field 6112 with `HEAP_ALLOC BAD: size 0x125A300` (section 20). The size is a pointer,
not a stage or asset size. It lies inside TEMP_SMALL (0x01245200-0x01407200), 0x260 below that heap's free block.

The allocation path (SLUS_218.46):
- func_000DD5C0 runs in load sub-state 5 (func_000EA460, after the particle .one is found). Through func_00108510 it
  stores the particle library's allocators in two gp slots:
  - operator new 0xDD5A0 (`Heap_Alloc(a0, 0, 0, 0)`, `j 0xD6550`) at gp-0x7540;
  - delete 0xDD5B0 (`j 0xD6700`) at gp-0x753C.
- The library calls them only through two trampolines: 0x108500 `lw v0,-0x7540(gp); jr v0` and 0x1084F0
  `lw v0,-0x753C(gp); jr v0`. The caller's a0 (size or pointer) passes through the computed tail call untouched.
- func_000DD850 walks every .nep of particle_stage041.one. A type-0 (texture) or type-1 (model) chunk goes through
  func_001009C0 / func_000FF220 to the object's loadMem 0x100530. loadMem sets the name (func_000DCD20) and then
  calls `jal 0x108500` with `a0 = s0 = a3` (the chunk size) in the delay slot.

The defect:
- argmask.py marks both trampolines 8 int + 8 float (a computed jr: everything live). That is correct.
- gamelink then narrows native decomp callees to their declared prototype (PROTO_MASKS, native_proto). The decomp
  sources are `extern "C" void func_00108500() { D_00870A30(); }` and the same for 0x1084F0 with D_00870A34. Both
  rows become 0 0 in argmask_eff.txt.
- mips2c then emits `((u32 (*)(void))&func_00108500)()` in every translated caller. The SH-4 code never loads r4 for
  the call: in `_func_00100530`, r4 is whatever func_000DCD20 returned with (0x125A300 on dr1); in `_func_00102DC0`
  it is `mov #-15,r4`, the shift count of the srl.
- The native trampoline itself is correct. `sts.l pr; mov.l @D_00870A30,r1; jsr @r1` leaves r4-r7 / fr4-fr11 alone,
  so the forwarding works only when the caller has set them.

Affected callers (build/game/mips2c census):
- new without a size: func_00100020 (5 calls: 0xC0 / 0x60 / 0x40 / 0xA0 / 0x80), func_00100530 (loadMem),
  func_00100EB0 (0x58), func_00102DC0 (emitter: count x 192), func_00104E30 (emitter block);
- delete without the pointer: asm_m10 func_00106E70.

Native C++ callers (NepsModel_vfunc01 0xDDB10, NeParticle_Model_vfunc01 0x1005A0, NeParticle_Texture_vfunc02 0x100DF0)
declare an argument themselves and were correct.

The defect is not in the stage data or in the AFS converter. For AFS 3050 (the stage041 package), the raw PS2 entry and
the DC entry were compared:
- Every one. directory parses and agrees.
- Every NEP has the same chunk sequence. The type-1 / type-2 payloads are byte-identical; only texture chunks are
  re-encoded, with consistent offset, size and next fields.
- set_* / stg / sound .one files differ only in padding.

The failing request does not depend on any size field: the size is never passed. Every stage that loads a particle
library hits it at its first texture chunk.

Fix, part 1 (`tools/audit/patches/argmask_forwarder.patch`, gamelink.py): the computed-tail forwarders are translated
from the binary (`force_bin`). `ind_forwarder(a)` is true when the original function ends a path in `lw R,k(B); jr R`
(R != ra, at most one nop between) and the load's base B is not `addu/daddu B, index, table` right before it (that
would be a jump table). Every decomp C/C++ unit (not asm) whose address matches joins force_bin. mips2c then declares
the function with the full 8 + 8 parameter list and forwards every argument explicitly:
`mips_resolve_w(r_jt, ..)((u32)r_a0, .., f19)`. Nothing depends on GCC leaving r4-r7 / fr4-fr11 alone any more.
Because the function is no longer native, native-prototype narrowing does not apply and the argmask row stays 8 8.
The b20 relink matches 18 units:
- the two trampolines;
- 0x1E5820, an MW unit: `o->f12AC = clamp(f); o->v48();`, where the clamp uses the FPU;
- 15 MW virtual-call tail families (w19_vcall_tail_*, w13_*vcall*, w6_member_vslot1_tail).

Among the 2016 narrowed rows, the rule matches exactly func_001084F0 and func_00108500. The other 33 narrowed rows with a
computed jr are jump tables. The original binary has 216 such forwarders in all, and 198 of them were already
translated from the binary.

Part 2 (`tools/audit/patches/force_bin_fwd.patch`, src/game/force_bin.txt): non-tail computed calls.
`tools/audit/fwd_scan.py` runs a forward must-analysis over the original code of every natively linked decomp function
(8678 with a scalar extern "C" prototype). It handles delay slots, likely branches and jump tables, and treats a call as
making a0-t3 / f12-f19 undefined. For each call site it finds the argument registers that still hold the function's
entry value, that the callee may read, and that lie beyond the native prototype.

The callee's reads come from different sources by call type:
- jal: its argmask_eff row;
- MW virtual call: the slot union;
- other computed calls: every register.

The caller side then decides whether the forwarded value is real. Some jal caller must set the register in the
straight-line code before the call and not read it again before the call; a value that is read again is an MWCC
temporary. Delay slots of earlier calls, and of likely branches, do not count. Results:

| kind | real data | junk | indirect only |
|---|---|---|---|
| computed tail | 4 | 12 | 1 |
| computed non-tail | 11 | 194 | 160 |
| direct | 30 | 862 | 273 |
| direct tail | 7 | 71 | 5 |

The 11 non-tail computed rows go to force_bin.txt (`fwd_scan.py --force-bin` writes them). An example is 0x388EA0,
`if (o->v) o->v->v1();`. Four callers pass a1, for example `daddu a1, v0, zero` in the delay slot. The original forwards
a1 to slot 1; the native GCC code passes whatever is in r5. The scan is a pure function of the binary, build/game and
the decomp sources; test section 5c keeps the list equal to it.

Direct calls (21b, `force_bin_fwd_direct.patch`). The 37 direct / direct-tail DATA functions above use the callee's
argmask_eff row as its needs, and those rows are conservative: 8 8 for most translated callees. Re-checked against the
callee's EXACT original reads (build-abi/argmask_exact.txt, `tools/audit/argmask_exact.py`), 36 of the 37 are false:
the callee never reads the forwarded register (for example 0x53A070 reads a0-a1, the sites "forward" a3). Real, and
missed by passthru_scan because the callee's decomp declaration is itself narrow, or the callee is asm / bin2asm:

| function | site | callee | forwarded | callers |
|---|---|---|---|---|
| 0x1F86F0 (w4_store_vec4_result) | jal 0x1F8700 | 0x517030 (asm) | a1 | jal callers set a1 |
| 0x24B5B0 (h4) | jal 0x24B5C8 | 0x2745D0 `set(self, f32)` | f12 (the decomp passes `1` in an int slot) | vtable / pointer |
| 0x3228E0 (w4_member_call_or_zero_f32) | jal 0x3228F4 | 0x238880 (asm) | a1, f12, f13 | vtable / pointer |
| 0x490430 (w2_tail_call_member_addr) | j 0x490430 | 0x1FA490 (bin2asm) | a1 | vtable / pointer |

Rule (generic, in `fwd_scan.py --force-bin`, `fwd-direct:` rows): a direct or direct-tail site in a natively linked
decomp function where a register the function leaves at its entry value, outside its native prototype, is read by the
callee's original code; and the function's jal callers set it, or it has only vtable / pointer callers. Those
functions are translated from the binary. None of the four has a static call path to operator new 0xD6BE0. They are
not the source of the dr1 HEAP_ALLOC BAD 0x8585916C. Test section 5d keeps force_bin.txt equal to the rule.

Cost: argmask_eff.txt changes, so asm units are re-translated (content cache). 29 units move from native to
translated code. None of them is in the b19 profile (title / attract windows, 85 s).

`tests/audit/fwd/run.py`: 0 failures. Its checks:
1. Both patches apply, or are integrated.
2. Original evidence: the trampoline words, the DD5C0 -> 108510 registration and slot stores, operator new = Heap_Alloc,
   and loadMem's delay-slot a0.
3. The decomp `()` sources.
4. The rule: before the fix the natively linked forwarders are the 2 trampolines, 0x1E5820 and 15 vcall-tail families;
   after it, none. Of the narrowed rows, the forwarders are exactly the two trampolines; the 33 jump-table rows stay
   narrowed.
5. mips2c on build/game/bin2asm loadMem: with narrowed rows it emits `func_00108500()`, byte-identical to the build's
   translation; with the rows kept, `func_00108500((u32)r_a0, ...)`. Both trampolines translated from the binary have
   8 + 8 parameters and a `mips_resolve(r_jt)((u32)r_a0, ..., f19)` tail call.
6. Translated-caller census: after integration, no call to the trampolines without arguments.
7. force_bin.txt section 21 rows = `fwd_scan.py --force-bin`; rows the build already translates drop out of the scan.
   Section 21b rows (`fwd-direct:`) = the scan's direct rows, the same way (5d).
8. SH-4:
   - pre-fix: the native trampoline writes none of r4-r7 / fr4-fr11 before its jsr, and the callers without an r4
     setup are listed (_NeParticle_Model_vfunc03, _func_00100530, _func_00100EB0, _func_00104E30);
   - post-fix: `_func_00108500` is the translation (mips_resolve), and loadMem and the emitters set r4.

## 22. Game termination: abort / Exit (`game_abort.patch`, `tests/audit/abort/run.py`, 2026-12-08)

stg031 (0x12) with the section 21 fix halts at field 6918 with `GAME: PS2 instruction 'mtc0' in func_00661F40`.
0x661F40 is the SDK InitTLB. It is reached only like this (original code; the test checks every word):
- abort() 0x67B560: `jal 0x680FD0` (raise, a0 = 6) then `jal 0xD0218` (_exit, a0 = 1).
  raise -> _raise_r 0x680E70 -> _kill_r 0x681058 -> _kill 0x658A38 (pid 1 -> Exit).
- _exit 0xD0218 = `j 0x662B58`.
- Exit 0x662B58: `jal 0x662A98` then `j 0x657E80` (syscall 4 = Exit).
- 0x662A98 = `j 0x661F00`, which calls InitTLB when the memory size is 32 MiB.
- The other callers of 0x662A98 are the ExecPS2-family wrappers 0x662AA0 / 0x662B10 / 0x662B80. Nothing calls them
  or points to them.

So the game called abort() or exit. abort() has 319 call sites in 185 functions. Most of them are MSL range checks
that first run `fprintf(stderr, ...)`, for example `basic_string: out_of_range` (0x7A6AC0) in 0xDCE20 / 0xDD1C0. The DC
build shows neither that text nor the requester. An sdk_map no-op for InitTLB would hide the failure, and the PS2
never returns from Exit.

Fix (generic, platform side): sdk_map aliases abort -> `dc_game_abort` and Exit -> `dc_game_exit` (dc_heapcfg.c).
Both print `GAME: abort() called; caller PR` (or `GAME: Exit(n)`), then `GAME: abort stack:` with up to 24 code-address
words from the stack, innermost first. They share `dc_code_stack_scan` with `HEAP_ALLOC BAD stack:`, then call
`dc_trace_dump` and halt. `tools/audit/bad_stack.py SERIAL [ELF]` resolves a stack line to PS2 functions. For each
one it gives the unit (native / asm / bin2asm), argmask_eff vs exact reads, operator-new / Heap_Alloc calls, and its
fwd_scan rows. The aborting check (and so the stg031 root cause) is named by the next stg031 run on a build with
the patch.

`tests/audit/abort/run.py`: 0 failures. It checks:
- the patch applies;
- the original words of abort / _exit / Exit / 0x662A98 / 0x661F00, and the mtc0 in InitTLB;
- 0x662A98's callers, and that the ExecPS2 wrappers are unreferenced;
- the abort call-site count;
- the sdk_map rows;
- the patched dc_heapcfg.c builds with `kos-cc -Wall -Werror` and defines both symbols;
- after integration, the linked ELF has no translated abort / Exit body.

## 23. Zero-length one. container entries (`afs_zero_entry.patch`, `tests/audit/afsone/run.py`, 2026-12-09)

Symptom: `HEAP_ALLOC BAD TEMP 0x8585916C`, the same value on stg131 (0x3C) at ms_load 3 and in Dragon Road's second
load cycle. The b21 `HEAP_ALLOC BAD stack:` line (`tools/audit/bad_stack.py`) gives the chain:
new 0xD6BE0 <- func_000FD750+0x134 <- func_000FD750 (recursion, +0x2C8) <- func_000FD610 <- MActionSonic load
func_000E9260 (state at +0x24 = ms_load; state 2 loads with func_000FD460, state 3 polls with func_000FD610).

How the original works (0xFD750, the one. walker; FD610 calls it with a2 = the loaded buffer and t0 = "DATA"):
- it reads the count bytewise at a2+4 and allocates `new(count * 44 + 16)` (0xFD848);
- for each entry it recurses with a2 = buffer + entry offset (0xFD95C);
- the recursion parses every child whose name holds ".one" / ".ONE", whatever its size.

The original packer gives a size-0 entry its own zero-filled 32-byte slot. For example AFS 772 `stage_effect.one` is
at 0x90660 with size 0, and the next entry is at 0x90680. Its count reads 0.

`build_dc_afs.rebuild()` appended `sub + pad(len % 32)` per entry. A size-0 entry therefore got no bytes, and its
offset is the next entry's data. In 772 the next entry is `space.bin`, holding "space   ", so the count reads
"e   " = 0x20202065, and 0x20202065 * 44 + 16 = 0x8585916C mod 2^32.

A walk of all 4783 one. containers in the raw AFS finds 0 bad child headers in the original. The unpatched rebuild and
the built DC ONEPS2.AFS each have 75: stage_effect.one in the stage packages, plus ssonic_bcp_cla/cube.one at the very
end of a container, which reads past the buffer. The patched rebuild has 0.

The fault is in the asset repack, not the translator. The ABI chain is correct: FD610 and FD750 are translated exactly,
and E9260 passes all 5 arguments of FD460.

Fix: `afs_zero_entry.patch` makes `rebuild()` give a size-0 entry 32 zero bytes, which is the original layout. This is
generic: every container, every stage. The AFS stage then rebuilds; its per-entry cache is keyed on the rebuilt bytes.
Cost: 32 bytes per size-0 entry, before DEFLATE.

Converter sweep (`tools/audit/afs_layout.py [DC.AFS] [RAW.AFS]` -> `build-abi/afs_layout.txt`). It is a structural
diff of the whole DC AFS against the original. Each DC id is paired with the raw id it stores (language aliases
resolved through afs_langremap.csv). Both are decoded (DCZ1 / DCZ2 / raw) and walked in parallel:
- one. containers: count, names, order; entry inside the container; 32-byte alignment; size-0 `.one` child headers;
  recursion;
- `.svr`: the GBIX/PVRT header up to the payload is unchanged;
- `.nep`: func_000DD850's chunk walk (types, header sizes, non-texture chunks byte-identical, texture chunk header and
  GBIX/PVRT header outside the rewritten size fields, 32-aligned totals, end chunk);
- `.dat`: same size, first differing byte;
- any other leaf: byte-identical.

Results on the pre-fix AFS: 2728 ids compared, 23577 containers, 160790 leaves identical, 21186 svr headers kept,
514 nep walks kept, and 521 SE banks the same size with the first difference at or after 0x800 (the SPU sample
region; the header is untouched).

Findings:
- 88 size-0 `.one` children read a nonzero count. 34 read 0x20202065 (the HEAP_ALLOC BAD above). The other 54 read
  1 / 3 / 4 / 5 / 0xE / 0x3A / 0x260: phantom children. The walker re-registers the next container's entries under
  the empty one, so loads and new() calls happen that the PS2 never makes. These are silent, not fatal. All 88 are
  fixed by the same patch.
- 36 `.fco` / `.fte` leaves differ. These are the intended Dreamcast wording and prompt substitutions (vmutext /
  buttons), written by fcofte's round-trip-checked serializer.

No other discrepancy: the AFS entry count is unchanged, no entry lies past its container, no offset is unaligned, and
no top-level kind changed.

`tests/audit/afsone/run.py`: 0 failures. It checks:
- the patch applies;
- the FD610 / FD750 / E9260 instruction words, and the arithmetic;
- a synthetic container: the patched rebuild gives child count 0; the unpatched one gives 0x20202065;
- all raw containers walk with 0 bad headers, both original and patched (unpatched: 75);
- after integration and an AFS rebuild, the built DC AFS walks with 0 bad headers.
- after the AFS rebuild, afs_layout reports nothing but the `.fco` / `.fte` substitutions (section 6).



## 24. Abort message (`abort_msg.patch`, `tests/audit/abort/run.py` section 5, 2026-12-09)

318 of the 319 jal sites of abort() 0x67B560 follow a jal of fprintf 0x67D008, with the MSL message on stderr
(`_impure_ptr` 0x77F760: reent + 0xC = stderr, + 8 = stdout). The patch wraps fprintf (`GAME_WRAPS += func_0067D008`). The
wrapper keeps the last format pointer written to stderr or stdout, then calls the translated original. dc_game_abort and
dc_game_exit print it as `GAME: last stderr message (fprintf 0x67D008, fmt at 0x...): "..."`. The format is printed
unformatted (it is a constant PS2 string). The test checks the call-site count, the 0x7C3180 string, the patch applying
to the tree, and that the patched dc_heapcfg.c compiles with -Wall -Werror and defines `__wrap_func_0067D008`.

## 25. Implicit forward into a vcall on `this` (`force_bin_fwd_this.patch`, `tests/audit/fwd/run.py` 5e, 2026-12-09)

b22: stages 0x18, 0x12 and 0x3C abort at load with the same chain. func_001FF6F0 is vector::at of the collision-filter
table D_00872F90 (gp-0x4FE0), with 32-byte {group mask, collide mask} entries. It is called by 1FF1D0 <- 1EF830 <-
1F30B0 <- thunk 1F32E0 <- broadphase pair filter 583770 <- 5E6B40 (hkWorld addEntity 5EEF60, from the CRigidBody
vtable slot 0x1EFA70). The words after 5E6B40 in the stack line are stale stack contents, not frames.

In the Dragon Road RAM dump at the halt (run_script `dump`, build-abi/abort22) the table is healthy: n = 39. Two
hkCollidables have m_collisionFilterInfo (collidable+0x1C, hkTypedBroadPhaseHandle +8) = 0x00850280, which is the
vtable of their owning CRigidBody (hkWorldObject userData). That CRigidBody has +0x24 = 0x850280 and +0x14 = 0x26.

The writer is CPhysicsUnit_vfunc03 0x201E30 (families/w19_vcall_then_store_s9.cpp). Its original code is
`daddu s1,a0; lw t9,0(a0); lw t9,0x2C(t9); jalr t9; daddu s0,a1; sw s0,0x14(s1)`. It calls vtable slot 9
(SetCollisionFilter 0x1EFD40: rb+0x2C = a1, this+0x24 = a1) with a1 untouched. The decomp writes `self->unk_v9()`;
the GCC object loads the vtable into r5 (`mov.l @r4,r5`) and jumps with it.

Section 21 never saw this:
- fwd_scan skipped every unit linked under a non-func_ SYMBOL (CPhysicsUnit_vfunc03) as "no scalar extern C prototype";
- its rules flag only registers outside the declared prototype, and a1 is declared here.

New rule (fwd_scan section 25):
- Units linked under another symbol are analysed too, through the instance block's single extern "C" definition
  (`--no-named` turns this off). This adds no rows to the section-21/21b rules.
- An MW vcall counts as a call on `this` when the vtable is loaded from 0(a0) with the entry a0, or from an s-register
  whose every definition copies the entry a0.
- Its targets are slot N of the vtables that hold the function itself.
- Registers past a0 that still hold their entry value and are read by one target's exact original are forwarded. A
  register is a row (`fwd-this:`) unless every member call of the decomp body passes that many integer arguments.

Result: 2 functions, 0x201E30 and 0x1EFFC0 (`s->v2()` with a1 forwarded to slot-2 targets 1F0C10 / 649AE0). They go
to force_bin.txt.

Not rows (checked): declared-forward candidates at direct calls and at non-`this` vcalls. The direct ones are
hidden-return CVector calls and member calls (textual arity is off by one). For non-`this` vcalls the class is unknown,
and the union over every vtable slot gives false positives.

Better long-term home: emit the forwarded register at the native call (mwabi / gamelink), so the unit stays native.
That needs the member-call rewrite to add an argument to the decomp's virtual declaration. Two units do not justify
it; force_bin is exact.


## 26. Named-unit blind spots in the other rules (`xargs_named.patch`, `tests/audit/xargs/run.py`, 2026-12-09)

Section 25 was missed because fwd_scan keyed on `func_XXXXXXXX` definitions. The same sweep over the other rules:
- PROTO_MASKS narrowing (`native_proto`, func_ names only): named units keep their full argmask row. This is
  conservative (callers pass more registers): perf only, no defect.
- 64-bit return flag (`native_ret64`, func_ name plus every name at the address): 4 native `w` rows, 0 named 64-bit
  definitions.
- ind_forwarder, argsp_reader, bin_fallback, custom_delete: keyed by address, so they cover named units.
- fwd_scan sections 21 / 21b over the named units: no new rows (section 25).
- xargs (stack arguments 9+) is a DEFECT. xargs.h #define-renames `func_X` to `func_X__gcc`, and gamelink force-includes
  it only where a unit names a `func_X`. std_exception_Destruct7_0022D050 calls the translated asm unit 0x22D450 as
  `CForwardPathControllerSingleOffset_Construct(p, a, b, ad, an, bd, bn, f, m, s)`: 10 integer arguments. The original
  stores args 9-10 at 0(sp) / 8(sp); the callee (0xB0 frame) reads 0xB0(sp) / 0xB8(sp). GCC put them in stack words 4-5
  and never set dc_mips_argsp, so the callee read m / s from a stale slot area.

The patch adds `#define CForwardPathControllerSingleOffset_Construct func_0022D450__gcc` and `XARGS(func_0022D450)`.
gamelink's XARGS_NAMES now takes every `#define NAME X__gcc`.

The test sweeps 52 translated callees with exact ni = 8, the stack column set, and a read of the caller's outgoing area.
6 of them have native decomp callers. Every name a caller's source uses for such a callee must be routed through
xargs.h and dc_xargs.c.


## 27. Implicit argument written by the original (`force_bin_fwd_def.patch`, `tests/audit/fwd/run.py` 5f, 2026-12-09)

b23 Dragon Road, b24 0x12 and 0x3C all fault during the NOW LOADING phase with the same line,
`FAULT: evt 0040 pc 4029d866 (func_0010C6C0) pr 4004e734 (func_0010C1A0) tea 74e02f86`. The RAM dump at the fault
(build-abi/load23, run_script `dump`) gives the chain:
- The SH stack slot of the key k (10C1A0's local) holds 0x74E02F86. k = **(msg + 0xC) (0x539B80).
- The message pointer is 0x84E970: the secondary vtable (offset -0x20) of the receiver. msg+0xC is that vtable's
  slot 1 = 0x40556C7C (the DC code of func_001CFC10), and its first word is the SH-4 code `mov.l r8,@-r15;
  add #-32,r4` = 0x74E02F86. That is why the tea is identical on every stage: it is a code word, not data.
- Stack return addresses: 0x1CFC10 (thunk, a0 -= 0x20) -> 0x1BC360 -> 0x1BC3A0 (ProcessMessage) -> 0x10C1A0
  (handler map D_00880270, keyed by message type name) -> 0x10C6C0 (map find, strcmp) faults.
- The native caller is InvokeTargetByIdWithFileLine 0x10BBF0. The original does `lw a1,0(s0)` (p = *out), tests p,
  fills p[0..2], and calls `o->vslot1` with a1 = p untouched. The decomp writes `return o->v1();`, so GCC loads the
  vtable into r5 and the receiver gets its own vtable as the message.

This is a third forwarding class. Sections 21 / 25 track entry registers; here the register is written in the
function after its last call.

New rule (fwd_scan section 27): a second must-analysis tracks argument registers written since the last call
(DEFMODE; a call leaves a0-t3 / f12-f19 undefined). At a call:
- Candidates are the written registers past a0 that the callee reads (exact reads for a direct call; for a vcall,
  the union of the exact reads of every vtable's slot N).
- A candidate is a row (`fwd-def:`) when the decomp's matching call passes fewer integer arguments.
- Pairing must be unambiguous: one original call to the target (one jalr) and one decomp call (one member call).
- Struct-by-value returns are skipped: mwabi handles the hidden pointer, and textual arity is off by one there.

Result: 41 functions, all to force_bin.txt. Some are conservative: the slot union reads a1 where the actual class
may not (e.g. SQ Release). A force_bin row runs the exact original, so a false positive costs only native speed.

Not rows: sites whose pairing is ambiguous (multiple calls). The textual-arity probes over all sites were too noisy
(inline helpers outside the body, ldr/ldl pairs counted as reads), so this rule stays at unique pairings.

### 27b. Refinement and multi-call pairing (`fwd_def_refine.patch`, `force_bin_fwd_def_trim.patch`, fwd test 5g)

The first rule over-flagged. Hand review of all 41 rows plus the multi-call sites it skipped found three problems:
- Arity was counted before mwabi. An explicit virtual `p->~T()` and `delete p` reach GCC as slot calls with this +
  the MW flag (-1 / 1), and a non-scalar return adds the hidden pointer in a0 (declarations inside `extern "C" { }`
  blocks were missed). The rule now counts arguments as GCC passes them. That drops 17 rows, e.g. 0x474608, where a1 = 1
  is the delete flag mwabi passes, and 0x4D4FBC, where a0 = the hidden CVector return.
- The vslot union over-approximates. "Written since the last call" includes temporaries MWCC leaves in a1-t0. The
  survivors were checked one by one and 32 are temporaries. Each is listed with a reason in tools/audit/fwd_def_fp.txt
  and reported as `def-arg-fp`:
  - SQRefCounted::Release() idiom (no parameters);
  - SQCollectable::Mark(chain) (one parameter, passed);
  - MW destructor flag;
  - own-vtable slots whose exact reads are a0 only (FadeAdaptor 0xD33E0 / 0xD3380, CSonicEffectInvincible 0x483E40);
  - the D_00872CAC slot-10 getter (7 of its 15 call sites reach it with a1 clobbered);
  - address bases.
- Multi-call sites are now paired by count. The decomp body must show at least as many matching calls as the original
  makes (inline helpers hide calls otherwise), and every one must be short.

Rows kept:
- 0x10BBF0 (confirmed by the fault).
- 0x3B39B0 (a1 = flag byte; receiver class unknown).
- 0x2862A0 (case 4 `o->x->v0()` while a1 = p: a deleter functor may take p). New, from the multi-call pairing.
Unverified sites stay rows: a false row only costs native speed.

Hand-checked and excluded by the count rule (inline helpers hide the call): shared_ptr dispose (0x164CD0, 0x278190),
the allocator `v3(size, file, line)` sites (0x219810, 0x284F30, all arguments passed), the delete-flag sites
(0x22D050, 0x2C06B0, 0x3998C0) and the 0x18EAC0 UnkSharedPtr v51 (hidden return).

## 28. Data-window code pointers outside the link closure (`gamelink_walked_tables.patch`, `tools/audit/data_fnptr.py`, `tests/audit/datafn/run.py`, 2026-12-09)

b25 Dragon Road faults at field 11942 with `FAULT pc 003fd670 tea 003fd670`:
- func_001F8480 calls `o->f(a0)` with f at record +0x4C, where o = func_001F84C0(id).
- func_001F84C0 walks the gimmick type table 0x7BFE10 (145 records x 0x54, `lui v0,0x7C; addiu v0,v0,-0x1F0` ...
  `addiu v0,v0,0x54; slti v1,a2,0x91`).
- Record 0x7C0C80 "GIM_SONIC_SPRING" holds the factories 0x3FD5F0 / 0x3FD670 / 0x3FD6B0. None of them is linked.
- fnptr.c rewrites only words whose target is linked, so the raw MIPS address stayed and the call jumped to it.

Nothing names the table's entries:
- No code or data word holds an address inside it. Only the base is formed, then walked.
- The closure's data rules cover 32 bytes after a formed address (library range only), {name, fn} 16-byte arrays and
  runs of consecutive starts within 256 bytes. None reaches record 44.
- Following every game-range data word costs ~2 MB of code (gamelink note), so that rule stays off.

Rule (gamelink, per scanned address, iterated with the closure):
- When the original function forms a data address c into register r and advances r by `addiu r, r, S`
  (8 <= S <= 0x100), it walks an array of S-byte records.
- Every function start at a fixed record offset that holds in >= 3 consecutive records is linked.
- On b25 this adds 200 functions (199 gimmick factories plus one vtable-adjacent slot), about 84 KB of MIPS with
  their jal closure.
- Larger strides (0x380, 0xC38) are object sizes, not tables, and are excluded.

Check `tools/audit/data_fnptr.py` classifies every data-window word equal to an unlinked inventory start (frame
fragments skipped, as fnptr.c does):
- FAIL `walked`: inside such a table walked by linked code. b25: 200 rows, including 0x7C0CCC -> 0x3FD670.
- WARN `addressed`: within 0x100 bytes after an address linked code forms. b25: 2 rows, 0x75A304 -> 0x11C890 and
  0x85D778 -> 0x53CEA0, for review.
  - 0x75A304 is sqstd base lib "collectgarbage" 0x11C890. The {name, fn} walk stopped at the entry before it,
    "dummy" 0x11C880 (`jr ra; v0 = 0` after a tail call, not an inventory start). The same patch lets the walk pass
    a code entry that is not an inventory start; dummy itself stays unlinked.
- note `vtable`: 647 slots of classes no linked code constructs.
- note `jumptable`: the addressing function's own switch.
- note `other`: 208 words that no linked code addresses.

The datafn test expects the 0x3FD670 FAIL row before a link with the rule, and no FAIL row after it.

Not covered: pointers reached only through data-to-data chains, and overlay data images (the patcher rewrites the main
data window).

### 28b. Linked but unmapped functions; data chains; overlays (`gamelink_addr_map.patch`, data_fnptr / datafn update)

b25 0x3C faults at `pc 00255A30, pr func_0010C1A0` (message dispatch): the handler map D_00880270 holds a raw MIPS
handler. It is not a data-to-data chain:
- func_00243A80 (CEvilSonic message table builder, linked) stores vtable 0x8510F0 = {0x7C90D8, 0, 0x2547F0, 0x255A30}.
- 0x255A30 is LINKED: ptmf_invoke_base20.cpp is one unit with 453 instances, and the b25 ELF defines
  `_CMessageProcess_CMessageCallImp_CEvilSonic_Message_MsgResetForRestartStageBeforeSet_vfunc01`.
- gamelink records an address -> symbol entry (game_funcs, fnptr.c) only for the address a unit was built for. The
  other instances are linked but unmapped, so data words pointing at them stay raw.
- On b26 (walked-table rule linked) data_fnptr finds 614 such words (FAIL `unmapped`). Most are vtable slots of
  message-handler classes; b25 reported them as `note vtable`.

Fix (`gamelink_addr_map.patch`): when a unit is linked, every text symbol it defines whose name maps to an original
address (gamelink index: func_X, SYMBOL names) gets an address entry. force_bin / bin2asm addresses are skipped.
No code is added: the functions are already linked. The cost is about 600 game_funcs entries and fnptr patches, 8 bytes each.

Size of the walked-table rule (section 28), measured b25 -> b26 ELF (b26 also carries the ANON set): .cold +65.5 KB,
.text +2.0 KB, .rodata +6.2 KB, total +116 KB.

Data-to-data chains: data_fnptr follows pointers from every address linked code forms, through data, depth 1-3,
0x40 bytes per object. Any unlinked function start found is FAIL `chain`. b25 and b26: 0 rows.

Overlays: no MWo3 overlay data part holds a main-code pointer.
- In all 11 BINs, the only words equal to a main function start are 4 per ENM overlay, and they sit in the text part.
- overlays.py already roots and patches any such pointer (own_tab kind m) through game_funcs. The address-map fix
  covers the unmapped case there too.
- b25 serial: ENM_DAY / ENM_NIGH report 0 unresolved patches.

The datafn test reads which rules the current fnptr.c was linked with (0x3FD670 / 0x255A30 in game_funcs). It
expects the matching FAIL rows to be gone, or the known rows to be present before the link, and never a chain row.

## 29. Function addresses behind a NULL hole or a split lui/addiu (`gamelink_fn_table_holes.patch`, `mips2c_fold_window.patch`, `tools/audit/code_fnaddr.py`, `tests/audit/fnaddr/run.py`, 2026-12-09)

Review of the b27 data_fnptr notes (1 WARN, 33 `vtable`, 208 `other`) for classes the static scans miss.

Overlays and Squirrel: no row is reachable that way.
- No overlay text forms a main-data address within 0x400 before any note row (1955 overlay-formed main addresses
  checked), and no overlay data word points into a note region.
- Squirrel bindings: no note row sits next to a C-string pointer (an unwalked {name, fn} table).
- Script-bound native classes are constructed by code that forms the function addresses (sq_newclosure, class
  registration). That path is the mips2c fold, see 29b.

Real rows (both fixed by the patch below):
- 0x7912D8 -> 0x6B9F58: CRI DVCI interface 0x791278, entry +0x60.
- 0x796F00 -> 0x6BE640: MFCI interface 0x796EA0, entry +0x60.
- The tables are CRI cvFs device interfaces, returned by func_006B93D8 / func_006BDDB0 (both linked).
- Unsupported operations are NULL: DVCI has 7 NULL words before +0x60, MFCI has 9.
- The linked dispatchers func_006B6D98 and func_006B6B38 call `dev->+0x60` (ioctl codes 0x12D / 0x12E, and 0x64).
- gamelink's whole-table rule ended a table at the first NULL, so these entries stayed raw MIPS addresses. The first
  cvFs ioctl on a CD or memory file handle would fault.
- The +0x38 / +0x40 entries (and all of HTCI 0x792108) are called only by unlinked dispatchers today. The same rule
  links them; they cost little.

Fix (`gamelink_fn_table_holes.patch`):
- `fn_table_runs` lets up to FN_TABLE_HOLE = 16 NULL words sit between two function starts in a table.
- The whole-table consumer skips the NULL words.
- With HOLE = 0 the result is exactly the old run list (2567 runs).
- Measured on b27 (one closure level): 11 new functions, 1632 MIPS bytes. They are the 7 CRI entries plus 4
  abstract-vtable slots (next paragraph).

Benign rows, with evidence:
- WARN 0x85D778 -> 0x53CEA0 and the MW vtable notes 0x84A26C, 0x84A4D4, 0x84F4E0, 0x85034C, 0x850450, 0x8505AC,
  0x851F5C: each target is a slot after a pure-virtual 0 in an abstract class's vtable.
  - 0x85D760 is hkaSkeletalAnimation: slot +0x14 = 0, +0x18 = 0x53CEA0. The only derived vtable, 0x85D7A0,
    overrides +0x18 with 0x53D9F0.
  - Each target word occurs exactly once in the data image, so no concrete vtable inherits it. No code calls it with
    `jal`.
  - The storers of each abstract vtable (ctors and dtors, 11 for 0x85D760) make no virtual call at that slot offset.
    The one hit, func_00281F80 at +0xC, calls through 0x851F30, not 0x851F50.
  - So the slot runs only while the vptr is the abstract one, inside construction, and nothing calls it there. The
    holed-table rule links 0x53CEA0, 0xD8EE0, 0xE36E0 and 0x2292D0 anyway, at 352 bytes.
- 0x75CFE8 -> 0x1F25E0: an MW pointer-to-member constant {0, -1, fn} at 0x75CFE0. No code forms it or points to it.
  func_001EE3F0 / func_001EE180 copy only 15 words (to 0x75CFDC) from 0x75CFA0.
- 0x839480..0x8394BC (16 rows) and 0x836C50/54: tables of unlinked CRI code. Their only storers (func_006F47C0,
  func_006D4B00) are unlinked.
- `other`: 82 rows are gimmick table field +0x50 (records 15+).
  - The table's only base former is func_001F84C0, called only by func_001F8480, which calls +0x4C only.
    func_001F84C0 itself reads +0x0 / +0x4 / +0x44.
  - The remaining 126 rows are library data (0x77Cxxx, 0x82Bxxx, 0x836xxx-0x839xxx). Their nearest formers are all
    unlinked library functions, and chain FAIL = 0.

data_fnptr now has a FAIL `table` class (same rule as gamelink; a local copy, so it judges any tree).
- `note jumptable` also requires a register `jr` in the forming function. Without that check, CRI interface getters
  near their tables were taken for switch users.
- On b27: FAIL table 11 (the 11 above), WARN 0, vtable 23, jumptable 37, other 208.

### 29b. Split lui/addiu function addresses in translated code (`mips2c_fold_window.patch`, `tools/audit/code_fnaddr.py`)

The coordinator asked about classes constructed through script bindings. That led to a check of code-formed function
addresses in linked translated code.

mips2c folds `lui r,hi .. addiu r',r,lo` into `&func_X`, but only within fixed windows:
- fold_addr walked back 12 body entries;
- the lone-lui test (`lui` alone builds a 64 KiB-aligned function address) looked 9 ahead.

EE scheduling hoists callback luis further than that. In func_00583120 the `lui a1,0x58` at 0x583124 is 16
instructions above `addiu a1,a1,0x3450`. mips2c then:
1. emitted `r_a1 = &func_00580000` (the lui looked lone);
2. added 0x3450 to that SH-4 address, a wild callback pointer stored at 0x20(sp);
3. never referenced func_00583450, so it stayed unlinked.

Affected on b27, all main and overlay units (old vs new mips2c, identical inputs):
- Main units:
  - 0x583120: 0x583450, 0x583480.
  - 0x5840F0: 0x5840C0, with the same `&func_00580000` misfold.
  - 0x5F5A70: 0x5F5B80.
  - 0x601B90: 0x601C80 and 0x6020B0, plus linked 0x601140 / 0x6013F0 left raw.
  - 0x3D2BD0 and 0x43FC20: CVector_Destruct 0xDB3D0 passed raw.
  - 0x83A330: 0xFEBA0.
- 6 overlay chunks: BEETLE_009, ENM_DAY_055, ENM_NIGH_001, GAIA_1ST_005, LANCER_011, RAYBIRD_000. These are own
  overlay functions left raw.
- Every other unit translates byte-identical.

Fix: one span, FOLD_WIN = 64, for both walks. The backward walk still stops at labels, branches and any writer of the
base. The lone test can only grow more conservative, since a found completion means no lone fold.

`tools/audit/code_fnaddr.py` checks every lui/addiu|ori pair in the original code of each linked translated function
that forms a function start (register-tracked, not adjacency):
- FAIL: the unit has no `&func_X` and the target is unlinked.
- WARN: the target is linked, so a translated jalr resolves it through game_funcs.
- b27: FAIL 6, WARN 58. With the patched mips2c: FAIL 0, WARN 54.
- The WARN rows have a label between lui and addiu. All-address jump-table units such as func_000D08A0 label every
  instruction, so mips2c correctly does not fold there.

Tests:
- tests/translator/test_rules.py 2b: a synthetic 16-instruction pair.
- tests/audit/fnaddr/run.py:
  - patch states;
  - SLUS words of DVCI / MFCI / func_006B6D98 / func_00583120;
  - the patched rule's runs over both +0x60 entries, with the old rule shown to miss them;
  - the patched translation of func_00583120;
  - data_fnptr and code_fnaddr against the rule in effect in the current fnptr.c (0x6B9F58 / 0x583450 in game_funcs).

## 30. Overlay functions reached only through a pointer (`overlays_ptr_entries.patch`, `tools/audit/ovl_fnset.py`, `tests/audit/ovlfn/run.py`, 2026-12-09)

b28 0x3C (ENM_NIGH resident, 2951 functions, 0 unresolved) halts with `GAME: computed call to overlay code 008e6690,
not resident (caller mips_resolve)`. 0x8E6690 is a real function: it opens a frame (`addiu sp,sp,-0x40`) and the
overlay's own code forms its address 170 times (`lui a0,0x8E; addiu a0,a0,0x6690`, a callback argument).
- It sits right after 0x8E6680, an indirect tail-call stub (`lw v0,0(a1); jr v0; nop; nop`).
- tools/overlays.py discover() ends a function only at `jr ra` or an outward `j`. A register `jr` may be a switch, so
  the sweep took 0x8E6680 .. 0x8E6720 as one function.
- Entries inside an extent get their own copy only for jal targets and boundary main-call targets. Pointer words were
  deliberately never entry evidence (they may be case labels), and formed addresses were not considered at all.
- So 0x8E6690 had no fn_tab entry. mips2c could not fold the formed address (not in FUNCS), and the raw MIPS address
  reached mips_resolve, which found nothing.
- The same stub and function exist in 8 of the 11 overlays: BEETLE 0x98D390, DRAGOON 0x992680, ENM_DAY 0x8DF200,
  ENM_NIGH 0x8E6690, GAIA_1ST 0x98C3B0, GAIA_2ND 0x992400, LANCER 0x993BE0, MORAY 0x99E550.
- ENM_DAY 0x8D9500 follows a vtable tail call (`lw t9,0x70(t9); jr t9`). Only its data part points to it.

Not the wrong overlay and not a mid-function target: 0x8E6690 is in ENM_NIGH's text, at a function end (padding after
`jr v0`), with a prologue.

Fix (`overlays_ptr_entries.patch`): two more kinds of entry evidence, each kept only after a function end (the same
`boundary()` test that main-call targets pass).
- Own-text addresses the overlay's code forms with lui + addiu/ori. Register-tracked: a write or a call
  (caller-saved) drops the register.
- Code pointers in the overlay's data part or the main data window [0x6FF200, ..) whose target opens a frame. A case
  label never opens a frame.
- Such entries get their own function, through the existing nested-entry copy.
- Measured over all 11 overlays (old vs new discover, identical inputs): exactly the 9 functions above are added; no
  start is lost and no extent changes.
- With the new starts in FUNCS, mips2c folds the 170 ENM_NIGH sites to `&func_008E6690`.

`tools/audit/ovl_fnset.py` checks every address into an overlay's own text against fn_<NAME>.txt.
- Classes:
  - FAIL jal / formed / frame: a jal target, a formed address, or a frame-opening data pointer.
  - WARN pointer: a data pointer outside any function that dispatches through a register.
  - note label: a switch case label.
- b28 overlays: FAIL formed 8, frame 2 (the 9 functions; BEETLE's is also pointed to from main data), WARN 30,
  labels 478.
- With the patched discover: FAIL 0.
- The 30 WARN rows are main-data words equal to padding addresses (nop after `jr ra`). No overlay of the region has
  them as a start; they look like code-range ends (e.g. 0x862BD0 -> ENM_NIGH 0x93DF28, between functions).

## 31. EE preemption across native waits (`ee_preempt.patch`, `tests/audit/eesched/run.py`, `tools/audit/native_waits.py`, 2026-12-09)

b29 Dragon Road hangs at ms_state 7. Late dumps: `ps2k: cur 1 dispatch_off 0 pending 1`; thr 3 (func_006A5028, prio
16) and thr 4 (func_006A5130, prio 18) READY, never dispatched.
- Wakers: both are CRI server thread bodies, woken by func_006A5480 (WakeupThread after ReferThreadStatus says
  WAIT / WAITSUSPEND) <- 0x6A4DE8 <- callbacks 0x6A4ED0 / 0x6A4EF8, registered through func_006C4F70 (slots 6 / 7,
  table 0x8BC880) and run by the INTC dispatcher (dc_ps2k_intc.c, a prio-1 KOS thread: foreign context).
- dc_ps2k_thread.c: a wake from IRQ / foreign context sets `pending` only; the holder applied it at its next EE
  syscall. Main (thr 1) spent the time in native KOS waits (pager_entry -> dc_cold -> dc_disc_wait cond_wait_timed,
  holding pager_mtx) and syscall-free game code. A native block is no EE scheduling point, so on the EE the woken
  servers (higher priority) would have run at the next interrupt return; here they never did.

Options (the token holder must never be stopped at an arbitrary pc: it may hold KOS locks: malloc, pager_mtx):
- (a) safe-pc trampoline / game-text range table: an IRQ would redirect the holder when its pc is in game text. Needs
  a full context save + resume path and a text table covering .text, .cold (0x40000000) and overlays, and still
  cannot tell whether a native caller up the stack holds a lock. Main was blocked in KOS, not spinning, so it would
  not have fixed b29. Not implemented.
- (b) INTC dispatcher return: subsumed. The dispatcher's wake preempts a holder blocked in a native wait at once
  (below), and a running holder takes it at its next poll point.
- (c) EE syscalls / SDK entries: kept (ps2_syscall return), plus EI (ps2_ei).
- (d) chosen: a native wait of the holder is an EE interrupt window, as the EE's own interrupt return.
  - `--wrap genwait_wait` (every KOS sem / cond / mutex / genwait block goes through it): a holder that blocks with a
    wake pending, or that a wake reaches while blocked, gives the token up; it takes it back at the wait's end through
    its gate, like a preempted EE thread. dc_mips_argsp / dc_wide_hi / dc_ee_sa are saved and restored around it.
  - Unless the holder's EE interrupts are off: ps2_di / ps2_ei track EIE of the holder (dc_ee_run_di); EI is a poll
    point. DisableDispatchThread likewise defers.
  - Non-mutex native waits keep the token (no lower priority runs where the EE would not). Deadlock-free only if no
    such wait depends on an EE thread waiting for the token: every one must be signalled by an IRQ, a timeout or a
    non-EE KOS thread. `tools/audit/native_waits.py` enforces it against `tools/audit/native_waits.txt` (15 sites
    today; an unclassified site FAILs).
  - Mutex waits (`mutex_lock*`, an EE mutex owner may need the token): the token goes to the best READY thread, and
    the waiter's priority is inherited (transitively) by the EE thread owning the mutex. `--wrap mutex_unlock` makes
    a release a poll point. Inside DI / DisableDispatch (mlost) only the mutex's EE owners may run, never other game
    code, and the waiter gets the token back first.
  - Terminate / SuspendThread of a thread preempted inside native code (it may hold KOS locks, or be parked in a
    hook) is deferred to its next poll point (zap / dsusp); ReferThreadStatus reports the new state at once.
  - Also fixed: a preempted holder always went to the front of its queue, undoing Rotate / ChangeThreadPriority
    order (it now keeps its place when the new holder is an equal-priority thread queued ahead of it).

Cost (sh-elf-gcc -O2): ps2_di +7 instructions (load dc_ee_run_k, compare, store), ps2_ei +9 (plus the poll call when
`pending`); ps2_syscall one load + branch; the mutex_unlock wrapper one load + branch when no mutex wait / pending
exists; pick() takes the inheritance path only while a native mutex wait exists. dc_ps2k_thread.o text 6108 -> 10519 B,
bss +2836 B. DI / EI call rates in game were not measured.

Test (`tests/audit/eesched/run.py`, test_audit row 31): harness.c runs dc_ps2k_thread.c on the host against a
ucontext coroutine model of KOS (sem / mutex / genwait / irq semantics as in kernel/thread/*.c, the wraps as linked).
- Scenarios b29 (main loops in pager / disc waits, the dispatcher wakes two servers), pager, di, zap, cond, plus a
  randomized mix (sleep / wake / sema / priority / rotate / suspend / terminate / DI sections / mutex sections / native
  IO) over 24 seeds x 300k steps.
- Checks: only the holder executes game code; one RUN thread; `pending` set => a better thread is selectable, and a
  better selectable thread with `pending` 0 is a FAIL (lost preemption); no pending outlives a poll point with EIE on;
  DI holds across native waits; registers survive; liveness.
- The unpatched module must reproduce the b29 starvation (it does). Also runs native_waits.py.
- If ee_preempt.patch is not integrated the test applies it to a temporary copy; when integrated it reverse-applies it
  for the unpatched build.

Residuals:
- Pure game code looping with no syscall, EI, native wait or page fault is still not preempted (would need (a)).
- TerminateThread of a thread inside native code returns at once but the thread exits at its next poll point.
- ee_init binds EE thread 1 to the first caller: the first EE kernel call must come from KOS main (it does: crt0).
- b29 rerun: expect thr 3 / 4 to run during main's pager / disc waits; `ps2k:` state lines now show nwait / mutex /
  mlost / zap / di per thread.

## 32. vcall on `this` through a vptr at this+K (`fwd_this_vptr.patch`, `force_bin_fwd_b34.patch`, `tests/audit/fwd/run.py` 5e, 2026-12-09)

The stage hot-set build (b34 objects, build-sh4/stage/c.elf) reaches Dragon Road gameplay. At field 8344 it faults:
`TLB miss va 00000005` in NeParticle_Model_vfunc05 0xFF6E0, pc 4001be8e, `fmov @r12,fr6` with r12 = 5.

vfunc05 is a vertex-fill method. It takes `(this, color*, uv*, n)`: a1 -> s2, a2 -> s1, a3 -> a0. Its type-3/4 paths
read `lwc1 f0,0(s1)`, so the uv pointer arrived as 5.

The caller is func_000FFD20 (gameplay/h4_func_000FFD20.cpp, matched). It is slot 8 of NeParticle::Model (vtable
0x84ADA0) and of a derived class (0x84A3A0). Original code:
- `lw v1,0x10(a0)` / `lw v1,0x18(a0)`;
- `lw t9,0x24(a0); lw t9,0x18|0x1C(t9); jalr t9`;
- nothing writes a1-t3. The caller's (color, uv, n) pass through to slot 4 / 5.

The decomp writes `self->v4()` / `self->v5()`. In the GCC object (`_func_000FFD20`), r5 holds the vptr and r6 the slot
index for dc_mw_null_slot: `mov #5,r6` sits in the bf.s delay slot. vfunc05 therefore gets uv = 5.

Section 25 already covers this shape, but only for a vptr at offset 0. MW places the vptr after the data members of
the first class that declares a virtual function. NeParticle::Model's constructor 0x1006F0 stores 0x84ADA0 at +0x24.
The FFD20 rows were classed "computed / indirect" (vtable callers only), which no rule flags.

Rule change (fwd_scan.py, section 25):
- `on_this` returns the vptr offset K for `lw Y,K(this)`, with the same entry-a0 / s-register-copy test.
- For K != 0, the targets are slot N of those vtables holding the function whose constructors install them at K.
  VPTR_AT is built from `lui/addiu vt; sw vt,K(obj)` within 12 words; 2261 of 2401 vtables have a known offset.
  If no vtable is known at K, there is no row.
- K = 0 is unchanged.

Result on the b34 build/game: one new row, 0x0FFD20. Slot 4 -> 0xFFB30 reads a1-t0 and slot 5 -> 0xFF6E0 reads a1-a3
(exact reads); the decomp member calls pass 1. The row goes to force_bin.txt, so the function is translated from the
binary and mips2c forwards a0-t3 / f12-f19 explicitly.

Test (fwd/run.py 5e) checks:
- the row;
- the FFD20 words: two vptr+0x24 vcalls and no write of a1-t3;
- vtable slots 4/5;
- the constructor store at +0x24;
- vfunc05's a1-a3 copies;
- info line: the c.elf pre-fix `mov #5,r6`.

Not covered: the "computed / indirect" vcalls on a non-`this` object (390 functions). Their receiver class is unknown
statically, and every slot union is FULL.

The same b34 scan also brought the earlier rules up to date. force_bin_fwd_b34.patch carries those rows too, and test 5d/5f
require them:
- 14 section-21b rows (`fwd-direct:`), all w20 Gim*/Obj* constructor families plus GimSonicSpring2_Construct 0x42BB60.
  Example: 0x419060 `jal 0x41B470; daddu s0,a0` leaves a1 alone, and the base constructor 0x41B470 keeps it
  (`daddu s0,a1`). The callers set a1, and the decomp wrapper declares only `this`.
- 0x0FC220 is a section 27 candidate but a verified temporary (fwd_def_fp.txt). Its `delete p` sits in the inline
  ~W10OwnPtr, outside the function body, so the arity count misses it. The a1 = 1 in the original is the MW delete
  flag, and the native code passes `mov #1,r5`.

## 33. lui-built addresses over the control flow: never `&func_X + offset` (`mips2c_lui_flow.patch`, `tools/audit/code_fnaddr.py` FAIL wild, `tests/audit/fnaddr/run.py` 8, `tests/translator/test_rules.py` 2c, 2026-12-09)

Symptom: wild SH-4 pointers built as `&func_X + off`. A `lui r, hi` whose value hi<<16 is a 64 KiB-aligned function
start was emitted as `&func_X` (the lone-lui rule) whenever no completing addiu/ori was found within FOLD_WIN straight-
line entries; a completing addiu the window missed then added its low half to the SH-4 address. 28 sites in 14 units
of the b35 translation (code_fnaddr FAIL wild rows on build/game/mips2c), e.g.:
- func_00190900: `lui a1,0x2C` @0x190940 .. `addiu a1,a1,0x2570` @0x19094C -> `&func_002C0000 + 0x2570` passed as the
  dtor to __register_global_object (func_00539F80); 20 such sites in 10 units (TItemGet_VFunc03, func_004C65A0,
  asm_m08_* / asm_m09_* / asm_v11_*, func_00442980).
- func_006FE9E0 / func_006FEE60: `lui 0x84` then loads / addiu at -0x60C0 / -0x6070 / -0x6088 / -0x60A0: data at
  0x839F40.. addressed as `&func_00840000 - 0x60C0`.
- func_0038CF30 (`&func_00240000 - 0x4670`), func_005F23E0 hkpWorld ctor (`&func_00580000 + 0x2DD0`, the real
  target func_00582DD0 unlinked from that site).

Why FOLD_WIN = 64 still missed them: not the distance (all pairs are 3-16 instructions apart) but labels.
- A function with a computed `jr` (jump table) gets a synthetic label A<addr> on every instruction (any address may
  be a case target). The forward lone-lui scan and the backward fold walk both stopped at the first label, so in a
  jump-table function no lui/addiu pair 2+ instructions apart was ever folded, and every 64 KiB-aligned lui was lone.
  This is the 0x2C2570 family and func_005F23E0.
- Real branch labels between the halves (a loop reusing the base: func_006FEE60) did the same.
- A lui shared by several addiu: not a cause by itself (the lone test only needs one), but a shared base behind a
  label falls in the cases above.

Rule (mips2c `lui_states`, `jt_target_labels`): `&func_X` is emitted only for a value that IS the function address.
- Facts (reg, hi) = "register holds exactly the lui value hi<<16", carried through register copies (move / addu /
  daddu / or with zero), killed by any other write; a call kills caller-saved registers.
- Must-dataflow over the function's control flow: fold_addr turns addiu/ori into `&func_X` when the base holds the
  same lui value on every path, at any distance and across labels. The pre-branch copy of a delay slot uses its
  branch's state, also when another branch targets the slot (it was never folded before).
- May-dataflow: a lui is emitted as the lone `&func_X` only when no path carries its value (in any register) into an
  arithmetic or addressing use (addiu/ori/daddiu operand, load/store base, any ALU operand). Otherwise the raw value.
- Computed `jr R` (R != ra): the jump table is read from the original binary (lw R,off(x) <- addu x,idx4,base <-
  sll idx4,idx,2, bound sltiu _,idx,N before the sll or between it and the addu, base lui/addiu found by a backward
  definition walk, every entry an instruction of this function). The jr then reaches exactly those labels; the
  other A-labels are straight-line code. A table that is not recognised (233 of 341 computed-jr functions: tail
  calls through a pointer, other shapes) keeps the old meaning: every label is a jr target (conservative).
- Unreached code (a second entry of an inventory-merged body, dead code after an unconditional branch) starts with
  no facts, as the old linear walk saw it. FOLD_WIN is gone.

Effect on the b35 sources (all 11762 asm units re-translated with gamelink's environment, byte-compared with
build/game/mips2c): 28 units change, every other unit is byte-identical. The changed lines are only:
- 28 lone `&func_XXXX0000` -> raw `(hi << 16)` (0x2C x20, 0x84 x4, 0x24 x2, 0x22, 0x58);
- 61 raw `(u32)r + lo` completing a lui -> `&func_X` (0x2C2570 x20, 0x0D02D0 x9, 0x4F9220 x6, 0x0E16E0 x6, 0x2AF400 x4,
  0x683380 x3, 0x683110 x3, 0x5E5160 x2, 0x0E4CE0 x2, 0x0D4640 x2, 0x68BAF0, 0x582DD0, 0x23B990): each is exactly
  lui hi<<16 + lo of the original;
- the matching extern declarations.
Units: the 14 wild units plus asm_func_0050BE30 / 0050CB80, asm_m09_func_0036C300, asm_m10_func_0046A5B0,
asm_v01_func_000D4810, asm_v13_func_0036F910, GimSonicShrineRobo_vfunc03, func_000D08A0, func_0041D3F0,
func_00478B00, func_005E51C0, func_00685300, func_0068C148, t125_func_004FAB60 (WARN raw rows that now fold).

code_fnaddr (tools/audit/code_fnaddr.py):
- New FAIL wild class: a register holding a lui function start, or a lui+addiu|ori folded function start, is the
  base of a non-zero offset (addiu/ori/daddiu, load/store) in the original code (linear register tracking, a call
  ends caller-saved registers), and the unit emits that `&func_X`. Any row is a translator regression.
- Report sections `# FAIL wild`, `# FAIL raw`, `# WARN raw`; `--out` writes the report elsewhere.
- b35 build/game/mips2c: FAIL wild 28, FAIL raw 0, WARN raw 54. Patched translation: FAIL wild 0, FAIL raw 0,
  WARN raw 2 (func_0068BAF0: the pair at 0x68BB64 belongs to func_0068C148's unit, which now folds it; func_0033FCD0
  t125: the decomp source unit does not hold the SLUS pair `lui a1,0x51; addiu a1,a1,-0x6E40`; both pre-existing
  scanner/unit mismatches).

Tests:
- test_rules 2c: jump-table function with the table in a synthetic SLUS image (lui / addiu across A-labels fold to
  &func_002C2570, no &func_002C0000); table unreadable (pair stays raw, no &func_002C0000); lui as a data base behind
  a label (no &func_00840000); copy then addiu (&func_00582DD0); a true lone lui stays &func_00580000. All but the
  last fail on the pre-patch mips2c.
- fnaddr 8: SLUS evidence for func_00190900; the patched mips2c on asm_func_00190900 / func_006FEE60 /
  func_005F23E0; code_fnaddr on those translations 0 FAIL wild; the current build 0 FAIL wild once built with the
  rule, else the func_00190900 -> &func_002C0000 +0x2570 row present. fnaddr 1/5: mips2c_fold_window.patch is
  superseded once this patch is integrated.

## 34. Asynchronous EE preemption of a holder in game code (`ee_async_preempt.patch`, `tests/audit/eesched/run.py` spin, 2026-12-09)

Symptom: b36 title_idle and title_bgm hang at about field 4500 (b35 passed both). State report:
`ps2k: cur 2 ... pending 1`; thread 2 RUN, prio 8, func_006A4F38, flag dsusp, nwait 0, pc inside
006A4F38 / 006A4F20; threads 1, 3, 4 READY, 5 WAITSUSPEND, 6 SLEEP (prio 0).
- func_006A4F38 is a CRI idle loop: `while (!*(u64 *)0x784D98) func_006A4F20();`. There is no syscall, EI, native
  wait or page fault in the loop.
- The game SuspendThreads thread 2 while it is preempted inside native code (nat). Section 31 defers that (dsusp:
  the thread may hold a KOS lock) to its next poll point.
- Thread 2 takes the token back, returns into the loop, and never reaches a poll point: the section 31 residual
  ("pure game code that loops without a syscall ... is not preempted"). The b36 layout shift made the timing
  deterministic. On the PS2 the interrupt return preempts the spinner.

Fix: preempt the holder asynchronously, as the EE's interrupt return does, but only at a game-code pc.
- **Game-code ranges.** `src/gametext/dc_gametext_{begin,end}.c` are linked right before and after
  `@build/game/objs.list` (Makefile GAME_LINK). The KOS script places `*(.text .stub .text.* ...)` input sections
  in input-file order, so every resident game object lies in [dc_gametext_begin, dc_gametext_end). coldsplit.py
  writes `__cold_game_end` after the cold game objects and before the VU1 sections: [__cold_start,
  __cold_game_end). Overlays count through `dc_overlay_contains` (weak). Platform objects come before, and
  stubs / fnptr / wide_ind / libraries after, so native code is never matched.
- **Kick** (`async_kick`, irqs disabled). It needs `pending`, a holder in TH_RUN that is not DI (dc_ee_run_di),
  dispatch enabled, and not nat or nwait. The caller must be an IRQ, or a KOS thread other than the holder.
  - It runs after every scheduler pass that leaves `pending` (sched_locked wrapper: wakes from IRQ or the
    dispatcher).
  - It runs at every DC vblank (`dc_ps2k_async_check` in vblank_irq) and every INTC dispatcher pass, so a deferred
    dsusp / zap or pending state the holder carried back into game code is applied within one vblank.
- **Inject** (SH-4). The holder's saved `irq_context_t` (KOS saves the full set there on an IRQ: r0-r15, both FP
  banks, fpscr, fpul, mach, macl, pr, gbr, sr, pc) is used only when its pc is in a game range and SR.BL / IMASK
  are clear.
  - A voluntary KOS switch saves pc = pr, a KOS address, so it is never in game text.
  - The context is copied below the holder's r15, 32-byte aligned (SH has no red zone). The saved pc becomes
    `async_entry`, with r4 = the copy, r5 = the thread id, r15 below the copy, pr = 0, and fpscr = the C-level
    FPSCR from ee_init.
- **Run** (`dc_ps2k_async_run`, the holder's own thread, a clean point: game code holds no KOS lock). It saves
  dc_mips_argsp, dc_wide_hi, dc_ee_sa and errno. If it still holds the token it applies zap, then dsusp, and then
  calls resched while `pending` (and not DI / dispatch-off). Then it restores the globals.
- **Resume.** `trapa #0xCA` (dc_vmem's pager uses 0xC9). The handler copies the whole saved context back over the
  trap context, and the rte resumes the interrupted game instruction with every register intact.
- **Re-entry.** async_entry and the poll are native code, so the pc test refuses a second injection until the
  game resumes. A second kick before the holder runs sees pc = async_entry and does nothing. No per-thread flag is
  needed.
- **Stack.** sizeof(irq_context_t) plus about 0x60 bytes of alignment and pad, plus the poll frame, all on the
  holder's own stack. The EE floor is 8 KiB after ee_stack_clamp (measured high water at most 3,192 B), and the
  canary bottom still catches overflow.

Claim checked: native code never calls game code under a KOS mutex. KOS mutex users: cri_adxt_dc.c (g_mx),
cri_adxf_dc.c, dc_disc.c, dc_rpc_mc.c, dc_rpc_pad.c, iop_env.c (iop_mtx), dc_cold.c (zlock), dc_vmem.c (pager_mtx).
- Every lock region calls only native code: KOS / AICA / lookup helpers, printf, cond_wait.
- cri_adxt_dc.c's `__real_func_*` calls (fallback, start) are made after `mutex_unlock(&g_mx)`, as its header
  says ("no __real_ call is made while holding it").
- dc_vmem releases pager_mtx before resuming the faulting game code.
- Callers into game code (dc_ps2k_intc.c dispatcher: irq_disable regions only; dc_sifrpc.c end_func;
  dc_ptmf.c; dc_mips_rt.c; thread_entry; main.c, dc_mwsfd.c, gs_pvr.c, dc_ps2libc.c, dc_overlay.c, dc_heapcfg.c,
  dc_watchsw.c) hold no KOS mutex at the call.
- So a holder at a game pc holds no KOS lock. The one exception class, native code calling back into game code
  under a mutex, does not exist; if it is added, section 31's mutex-owner inheritance covers the waiters.

nblock_end question (apply dsusp / zap at the end of a native wait when it is the thread's outermost native
frame): not done.
- nblock_end cannot tell whether an outer native frame holds a lock: a pager_mtx fault inside a native wrapper.
- The asynchronous kick applies the deferred dsusp / zap within one vblank of the thread's return to game code,
  which is the same point the EE would reach.

Model (`tests/audit/eesched/harness.c`).
- `game()` marks the coroutine as preempted in game code. The vblank IRQ event and each dispatcher pass call
  dc_ps2k_async_check. The host injection (`dc_host_async_inject`, under DC_EESCHED_HOST) marks the coroutine,
  which runs dc_ps2k_async_run before game code resumes (translated-call globals checked).
- Invariant `async`: after a check, a holder preempted in game code with `pending` (EE interrupts and dispatch
  enabled) has been redirected.
- Scenario `spin`. S (prio 8) spins `while (!flag) game()` with no poll point and sometimes enters through a native
  wait, so the Suspend is deferred (dsusp). H (prio 4) is woken by the dispatcher and SuspendThreads S. Main
  (prio 24) runs only while S is suspended; it sets the flag and resumes S.
  - NOASYNC (same module, every injection refused) reproduces the b36 starvation: main 0, H 6, S rounds 0, pending
    1, cur = S.
  - Patched: 0 failures over 3 seeds (main / H / S all progress, about 3,000 async redirects per 150,000 steps).
- Random / b29 / pager / di / zap / cond: 0 failures, async coverage > 0 in all of them.

Test infrastructure fix. Since ee_stack_clamp (and the later Makefile wraps), `ee_preempt.patch` no longer
reverse-applies to the live tree, so run.py (and test_audit's row) failed. The unpatched reference is now frozen in
`tests/audit/eesched/orig/`: git c80f29fd with ee_preempt.patch reverse-applied.

## 35. v0 kept across a call to a function that never writes it (`tools/argmask.py` column 6 `k`, `tools/mips2c.py` KEEPV0)

Symptom. Stage 0x12 (Spagonia day) faulted about 600 fields into gameplay. The fault was a write TLB miss at va 0 in
func_005B3F70 at MIPS 0x5B4418, `sw t0,0(v0)`. The loop sets `v0 = s1 + 12`, then calls func_005B6DE8 (a
hand-written VU0 leaf that adds a vec3), then stores through v0. The callee never writes v0, so on the EE v0 survives
the call. The translation emitted `r_v0 = func_005B6DE8(...)`. The translated callee returns its own zero-initialised
r_v0, so the caller's pointer became 0.

Fix (generic). argmask marks a function `k` (keeps v0) when no instruction of its extent writes v0 and every call,
jump or fall-through out of it reaches only `k` functions (greatest fixed point). Overlays, unknown targets, syscall,
jalr and non-table computed jr disqualify it. `k` is exclusive with `w`. mips2c emits a direct jal or tail j to a `k`
callee without `r_v0 =`, and sx_states treats v0 as unchanged. b38: 709 functions keep v0. The outregs audit
(`tools/audit/outregs.py`) finds 5 call sites that read v0 after such a call, in func_0043A6B0, func_005AA050,
func_005B2E90, func_005B3F70 and func_005B5738.

Inverse case (a callee returns a result in a register other than v0/v1/f0 that the caller reads). outregs finds
12 candidate sites. 11 of them name a register the callee itself never writes: they are artefacts of unknown control
flow. The one real write is func_0053B540 -> func_0053A210 a0: a register-context save that ends in a jal with no
return. It is not a call-return contract, so no change. Residual: an indirect jalr to a `k` function still assigns
r_v0, because the target is unknown statically.

## 36. GCC callers of translated functions that read args 9+ through dc_mips_argsp (`tools/audit/argsp_edges.py` -> `build-abi/argsp_edges.tsv`, 2026-12-13)

Symptom. b56 and b57 faulted at boot in every run, about 3.8 s in: `FAULT pc 8c0f6414 (memcpy) pr 401be9b0 tea 0`.
- The decomp static initialisers (171 units: src/sinit/func_0083E5D0.cpp and the families w5_sinit_rec4*_cc553b30 /
  w5_hk_*) build Havok class records with `CC_00553B30::CC_00553B30(...)`, 12 arguments plus `this`.
- syms.ld aliased that C++ name straight to the translated func_00553B30. A #define in xargs.h (section 26) cannot
  rename a constructor.
- The translated body copies args 9-13 from `*dc_mips_argsp`, which no GCC caller sets.
- Up to b55 the stale pointer of an earlier translated call gave the records garbage members / counts.
- From translator round 5 (MIPS2C_ARGSP=sel) the pointer is still 0 at the first static initialiser, so the copy reads
  page 0.
- Fix (carve integration12fix, b57a): `XARGS(func_00553B30)`, and gamelink points syms.ld aliases of C++ names at the
  NAME__gcc entry of a callee listed in xargs.h.

The audit covers every GCC-compiled -> translated edge.
- Callee set R: translated functions with the entry copy of their incoming area (mips2c `uses_inargs`: stack args 9+,
  varargs spill, or a split entry that reads its parent's frame).
- R also takes the closure over B56-S forwarders (`argsp_in_`) whose direct tail callee is in R. A forwarder with an
  indirect forwarding tail call is R?.
- Edges, with arguments counted in MIPS EABI slots (GPR: int / pointer / 64-bit / aggregate / soft double plus the hidden
  return pointer; FPR: float):
  - decomp: every abidump call row of every linked decomp unit. Callee names resolve through syms.ld; bridged names
    (xargs.h renames, the alias redirect) are dropped.
  - native: platform objects, plus decomp units without dumps, by their undefined symbols.
  - pointers: address-taken R functions (data-window words of the original image, `&func_X` in translated code, decomp
    references without a call row).
- Classes:
  - LOST: a call with more than 8 GPR or FPR slots to R without the bridge.
  - FWD: the same into an R? function.
  - IND: a GCC indirect call with stack arguments.
  - NATIVE: a platform reference to R.
  - READ: a call with 8 or fewer slots to R.
  - PTR: address-taken R.

Result on the laptop build (b56 objects; abidump sweep of all 12,968 linked GCC decomp units, fresh):
- 11,753 translated functions. R holds 70 (the forwarding closure adds none); R? holds 423.
- With bc97464d's xargs.h: LOST 267 call sites in 171 units, all to func_00553B30 (the crash).
- With d98d0940 (i12fix): LOST 0, FWD 0, IND 0, NATIVE 0, READ 0.
- PTR 64:
  - jump-table split entries (0x7B9AC0, 0x7FC390, 0x7FDF68, 0x7CB810 tables);
  - Havok vtable slots (0x85E774, 0x85EF74, ...);
  - addresses built in translated code.
  - Their callers are translated jalr sites, which publish dc_mips_argsp. No GCC indirect call passes stack arguments
    (IND 0), and native code calls game code with at most 8 slots (MIPS_CALL_, the 16-register ABI).
- fwd 161: GCC calls with 8 or fewer slots into R? forwarders. No stack arguments are involved; listed with --all.
Exit status 1 on LOST / FWD / IND. `run_all.sh` runs it after abi_sweep.py.

## 37. setjmp / longjmp across translated code (`tools/mips2c.py` SETJMP, `src/game/sdk_map.txt`, `src/platform/dc_mips_rt.c`, 2026-12-14)
EE newlib setjmp 0x00680CC0 (sq s0-s7/fp, swc1 f24-f31, sq sp/ra into a0, v0 = 0) and longjmp 0x00680D18 (restores them,
v0 = a1 ?: 1, jr ra) were translated like any other function: the setjmp stored its own zeroed register locals, and the
longjmp returned to its caller. So no error path that leaves through longjmp worked.
- Squirrel compiler: SQCompiler::Compile 0x00135630 setjmp(_errorjmp at this+128); SQCompiler::Error 0x00126960 formats
  the message and longjmps. On the port every compile error returned into the parser, which kept going. Stage 0x0D
  (build-sweep S0D): Statement 0x0012B1A0 popped the target stack past empty (_targetstack.size 0 -> -639030) and then
  faulted on a wild read (pc 4036b65a, tea 0a65d92c). On the PS2 the error leaves Compile through its own error branch,
  which calls the compiler error handler, sets _lasterror, and returns false.
- sqstd_rex_compile 0x0015BE80 (decomp C, 0xD0-byte buffer) with the longjmps in 0x0015A2F0 / 0x0015ACF0.
Fix: translated call sites of setjmp get a native setjmp in the caller's own frame (`setjmp_call()`). The registers the
EE setjmp saves are copied to a volatile local first and reloaded on the second return, as the EE longjmp restores them.
GCC keeps locals that cross a setjmp in memory, so without the reload they would hold their latest values instead.
Decomp C callers link to newlib setjmp (sdk_map; `setjmp` is in gamelink's LIBC set, so the generated reference gets
no trap stub). longjmp is `dc_mips_longjmp` (sdk_map): a native longjmp that passes the
value as given, with 0 -> 1, through `dc_mips_ljval` for translated sites (a C setjmp result may only be tested). The
native jmp_buf (80 bytes) lives in the game's own buffer. No overlay or paging state is unwound: overlay thunks jump
rather than call, and code pages fault back in on return. Only the units calling setjmp change (SQCompiler::Compile).

## 38. 64-bit results of the GCC runtime: libgcc2 DImode helpers, libm through tail calls (`tools/argmask.py` DI64, GCC_RT, 2026-12-14)
EE GCC (newlib, libm, libgcc2) has 64-bit `long` / `long long`, and doubles live in GPRs. The R5900 has no 64-bit
multiply or divide, so those go through libgcc2. The EE passes each DImode / DFmode value in ONE 64-bit register and
returns it in v0. argmask's rules were narrower than that:
- An argument was wide only when stored (sd/sq) or used by `dsrl32` / `dsra32`.
- A return was wide only when a caller did the same to v0 before its next call.
- `j` tail-call entries were not scanned at all.

What this missed:
- __udivdi3 0x687780 -> core 0x687798 (`j`) and __umoddi3 0x687E60 ran on 32 bits (b112 rows `5 0 0 -` / `a0,a1`,
  no `w`). newlib _vfprintf_r 0x683A68 converts through `_uquad / 10`, `% 10`, so %u >= 2^31, %d INT_MIN and %l
  printed wrong digits or ran past the buffer (`r_v0 < 10` compared 32 bits). asm_func_002D4230 has the same loop.
- 0x663FE0 (sec, usec -> 147.456 MHz bus cycles: usec * 147456000 / 1000000) truncated the product for usec >= 15.
  The other callers lost the upper half too: 0x65A048, 0x67DE20, 0x67ED88, 0x67F0C0, 0x683110, 0x683380.
- __fixunsdfdi 0x686510 returned u32: its caller 0x65A048 `dsubu`s the result.
- __floatdisf 0x686448 took a 32-bit operand.
- The libm double wrappers 0x67B3C8..0x67B470 (`j __ieee754_*`) are 64-bit returns, but their tail targets were not.
  Every result kept only its low word. These are acos, asin, atan2, exp, fmod, log10 and pow of the Squirrel math
  library 0x159C70..0x15A070. With the b112 masks every wrapper returned garbage (NaN or denormal results).
- __ieee754_acos / __ieee754_asin mask __ieee754_sqrt's v0 with `and x, x, 0xFFFFFFFF00000000` and pass it on after
  further calls, so sqrt 0x6760B0 was narrow as well.

Fix:
- DI64 forces the libgcc2 rows (identified by code in its text 0x686360-0x688050):
  - __muldi3 0x686360, __divdi3 0x686798 + core 0x6868C0, __moddi3 0x686F88 + 0x6870B8, __udivdi3 0x687780 +
    0x687798, __umoddi3 0x687E60 + 0x687E80: a0, a1 and v0 wide.
  - __fixunsdfdi 0x686510, __fixdfdi 0x686618, __floatdidf 0x6863B0 (native softfp, unchanged): a0 and v0 wide.
  - __floatdisf 0x686448: a0 wide; its result is a float.
  - Not needed: DI shifts, negation and compares are native EE instructions. 0x686688 and the inner entries
    0x687288 / 0x687968 / 0x688050 have no caller.
- Tail-call entries are scanned like inventory entries (columns 5-6). `j g` returns g's v0, so g inherits a wide
  return from the function that jumps to it.
- Wider return evidence, used only inside the GCC runtime: GCC_RT 0x673328-0x688548 minus sdk_map. A callee there also
  returns wide when its v0 reaches a 64-bit sink through 64-bit bitwise / add / dsll ops, through a right shift, or
  through a callee-saved copy that survives later calls. Outside that range, MW game code does the same arithmetic on
  32-bit ints, and decomp C / native callees return 32 bits. Compares are never evidence.

Rows changed: the DI64 rows; callers forwarding an operand (0x663F38, 0x664050, 0x68A218 a0); the seven
__ieee754 tail targets; sqrt 0x6760B0 and _malloc_r 0x67E280 (`w`; a translated callee returns its exact
64-bit v0, so an extra `w` costs nothing).

Tests: all three FAIL with the b112 masks and PASS with the new ones.
- `tests/asm_c/test_di64.sh`: the helpers in the m2cdiff harness against Python arithmetic, 10,302 vectors.
- `run_sprintf_host.sh`: the translated newlib sprintf closure, 306 integer conversions, against the host snprintf.
  It also passes with b112 masks plus only the DI rows (attribution).
- `run_libm_host.sh`: the seven wrappers against host libm, 70 cases, within 2 ulp.

Open: 64-bit arithmetic on ARGUMENTS outside DI64 is still not evidence. An A64 scan lists about 50 argument rows,
mostly SDK, to check against their callers.

## 39. 64-bit arguments: right shifts, dsll'ed copies, code past `b` (`tools/argmask.py` wider evidence, i23, 2026-12-14)
This triages the 64-bit-arithmetic argument candidates that section 38 left open. An A64 scan flagged 29 rows: any
daddu / dsubu / dsll / right shift of an argument copy. Most of them are 32-bit idioms: MW `daddu` address arithmetic,
or the `dsllv` shift amount (6 bits). Others have no translated caller. Three kinds of evidence hold up:
- a right shift (`dsrl` / `dsra` / `dsrlv` / `dsrav`) of an argument copy, which moves upper bits into the low word.
- a right shift of a `dsll`'ed copy. 0x659DE0 takes a double and reads its exponent with
  `dsll v0, a1, 1; dsrl32 a2, v0, 21`.
- `sd` / forwarding in the code past an unconditional `b`. The old scan stopped at the first `b`; the callee-saved
  copies are kept past it (0x5496A0 stores its key and value with `sd s2` / `sd s1` behind `b`).

Fixed. The callers pass values that mips2c's SX analysis cannot prove sign-extended 32-bit, and all of them are
translated:
- u64-keyed open-addressing map: insert 0x5496A0 (a1 key, a2 value) and find 0x5495C0 (a1). Its user 0x5838C0 keys
  edges by `max << 32 | min` and stores `(index * 2 + 1) << 32`. With b127, 195 edge keys collapsed into 5 entries,
  every stored value was 0, and every lookup returned the wrong slot.
- sce printf float path: 0x65A048 -> 0x659E70 a3 -> 0x659DE0 a0 (double -> rounded int). With b127, 1.0 -> 0.
- 0x2D4230 a1 (game number formatter): its caller 0x2D3CC0 negates with `dsubu`, so INT_MIN arrives as 2^31.
- 0x3115B0 a1 (a double; %e / %f of the game's string formatting) from 0x310E80.
- 0x65FDD8 a1 and 0x663DA8 a1: rows only (see open).

Guards:
- The wider evidence marks only functions that are not indirect-call targets (argmask's address-taken set). An
  indirect call passes one u32 slot per register unless src/game/wide_indirect.txt lists the target.
- It is not forwarded to callers. A forwarder passes its own exact register image. Forwarding would have widened
  0x2D3D90 / 0x2D3E10, which decomp C (s29_func_002D3B10 / 2D3B80) calls with an `int`, and a wide row there would shift
  the C call's slots.
- Rows that change with no translated definition are unreachable: 0x663B80, 0x6642C0, 0x689A8C, 0x689CE4, 0x689FC4,
  0x68A7A8, 0x68AD40.

Tests:
- tests/asm_c/run_hashmap_host.sh: the map closure with 195 edge keys sharing their low word. FAIL with b127, PASS
  with the new masks.
- tests/asm_c/test_di64.sh also runs 0x659DE0 on 217 doubles against Python. 210 of them fail with b127; all pass
  with the new masks.

Forwarders that still truncated (the PS2 alarm chain, 0x311A10, 0x6B81C8) were fixed in section 40, together with the
decomp-caller check.

## 40. Forwarded 64-bit arguments; decomp-caller check (`tools/argmask.py`, `tools/audit/wide_callers.py`, i24, 2026-12-14)
Section 39 kept the wider evidence inside each function, so forwarders still truncated what they passed on:
- PS2 alarms: 0x6592D8 converts its delay into bus cycles with 0x663FE0 (seconds * 147456000 + microseconds *
  147456000 / 10^6, via __udivdi3) and passes them to 0x664190 a0 -> 0x663EB8 a1 -> 0x663DA8 a1. In b130,
  0x663FE0 returned only the low word and the forwarders passed one sign-extended word. Any alarm of 2^31 cycles
  (14.6 s) or more fired at the wrong time.
- 0x311A10 -> 0x3115B0 a1: a double (%e / %f in the game's string formatting).
- 0x6B7968 -> 0x6B81C8 a1 -> 0x65FDD8 a1 (the path taken when the word at 0x78FE08 is 1).

Rule: forwarding now propagates the wider evidence to callers (least fixed point together with the section 39
sinks). The evidence never enters indirect-call targets or `DECOMP_NARROW`. `DECOMP_NARROW` holds the functions that
decomp C/C++ calls with a 32-bit parameter where forwarding would make it 64-bit: 0x2D3D90 and 0x2D3E10, which
s29_func_002D3B10 / 2D3B80 call with an `int` t0 that they forward to 0x2D4230 a1. Rows changed vs b130: 0x664190 a0,
0x663EB8 a1, 0x311A10 a1, 0x6B81C8 a1, plus 0x663FE0 `w`, whose v0 is now passed on as a wide argument. maydef and
vsites are unchanged.

Decomp-caller check (ABI class 1 for wide rows): `tools/audit/wide_callers.py ARGMASK [UNITS_LIST] [FUNC ...]`.
- It scans the original `jal` / `j` sites of every wide row that lie in units linked as decomp C/C++. A unit counts
  as decomp when its units.list path is outside bin2asm and src/asm and it has no MW `asm` body.
- It reads the callee's declaration in that unit, counting the hidden return pointer of an aggregate return as a0.
- Verdicts: ok (declared 64-bit); MISMATCH (a 32-bit scalar or pointer, or too few parameters; exit 1); unknown (an
  8-byte aggregate by value, which takes two registers, or no declaration: the call goes through a header, a symbol,
  or a reimplementation).
- b132 units.list with the new masks: the 20 rows changed since b127 have no decomp caller site. All 149 wide rows:
  2 ok, 0 MISMATCH, 323 unknown.
- Widening 0x2D3D90 / 0x2D3E10 gives MISMATCH at their 3 sites.
- Rerun the check when decomp work adds callers of wide rows; argmask cannot see them, because it runs before
  units.list exists.

Tests: tests/asm_c/test_di64.sh runs the m2cdiff harness on fixed vectors.
- M2CDIFF_POKE forces the free-alarm list 0x8AC9C0 and the flag 0x78FE08 so that the paths are taken.
- Each forwarder gets 60 random 64-bit values whose high word is never the low word's sign extension. The callee's
  call record must hold the (lo, hi) pair.
- 0x663FE0 gets 120 (seconds, microseconds) pairs. Its v0 must be seconds * 147456000 + the division, and __udivdi3
  must get the 64-bit microseconds * 147456000 and 1000000.
- With the b130 masks: 124 failures (all 4 forwarders and the 120 0x663FE0 vectors). With the new masks: PASS.
- run_hashmap_host.sh, run_sprintf_host.sh and run_libm_host.sh still PASS.

## 41. Implicit constructors of (formerly) polymorphic classes (`tools/mwabi.py` implicit, integration11, 2026-12-14)

Symptom: newgame -> M0_06 -> talk (tests/movie/newgame_to_play.pad) faulted at about 282 emulated s with a call
through null+8. The faulting call was in CSoundSq's Squirrel release hook, and the CSoundSq object 0x01844860 had
vptr 0. The address was the same on b67, b97 and b132.

Cause: there was no writer at all.
- A software diag (alloc / free / memset / memcpy / hook on 0x01844860, local MAIN run ngcs1) logged
  `alloc 01844860 n 4` (the `new CSoundSq()` in t107_func_0035FAF0). Nothing touched the word after that until the
  hook read `00000000`.
- CSoundSq has virtuals and no user-declared constructor. Rewrite 1 turns it into `struct { void *__mwvp; }`, so GCC
  value-initialises the vptr to 0 for `new CSoundSq()`. MWCC's implicit constructor stores `__vt__8CSoundSq`
  (0x00854D20, which is in mw_vtables.csv).
- mwabi only emitted vptr stores in constructors / destructors defined in the file. For implicit default construction
  it printed `NEEDS_VTABLE` to stderr, which gamelink discards.

Rule: a class gets the injected default constructor `X() { __mwvp = (void*)<__vt__X>; }` when all of these hold:
- it is defined in the unit, has virtuals and has no user-declared constructor;
- it is default-constructed in the unit: `new X()`, `new X`, `X x;`, `new X[n]`, or as a base or member (arrays
  included) of such a construction, or of a constructor defined in the unit. Plain structs are searched for
  polymorphic members;
- its default constructor is definable: no reference member, and every base / member either has a default constructor
  or has no user-declared constructor and is itself definable (recursively). A class that can only be copied keeps no
  injected constructor; its copy takes `__mwvp` from the source.

A class without a `__vt__` row prints `mwabi: NO_VTABLE_ADDR ... (implicit constructor)` and gets nothing. In b143
that is only `Bv`, the stand-in base of SquirrelObject in 3 Squirrel units: SquirrelObject's own constructor stores
`__vt__14SquirrelObject` right after the base, so Bv's store would be dead in MWCC too.

Audit (i11 audit.py: the fixed mwabi over every MW decomp `.cpp` of b143 units.list that contains `virtual`, then
kos-c++ -fsyntax-only with the gamelink + decomp flags on each changed output):
- 4386 unit instances scanned; 518 get injections, 14 classes in all. Most are std_exception (488) / std_bad_alloc
  (483): the `std_bad_alloc()` temporary that the family templates' inlined operator new passes to 0xD15C0.
- The rest: CVector 15, CMessageTypeSet 13, CMessage 9, CMessageTypeGet 7, boost_any_placeholder 3, and 1 each for
  CSoundSq, CCameraController, CStateMachine_CPlayerContext_CState, CStateMachine_TObjCamera_CState,
  Message_MsgGetMaxSpeed, Message_MsgGetBoostMaxSpeed and Message_MsgGetBattleChain.
- Before the definability rule there was 1 compile failure: w16_cc_vobj3_str2 (CVector whose member CC_001F9760 has
  only a copy constructor). With the rule: 0 compile failures, 0 mwabi failures (the 522 listed units rerun).

Tests: tests/translator/test_rules.py section 18 runs mwabi on a host unit:
- Snd0 via `new Snd0()`, Derv via `new Derv` (and its base Base), and Memb as an array member of `new Hold()` and as a
  member of User(int) get constructors.
- User (user constructor), Copy (copy only), Hold (not polymorphic) and Vec (member without a default constructor)
  get none.
- Host g++ runs the output and reads the vptrs `854d20 800020 800030 800030 800030`.
- With the b143 mwabi: 2 failures (all vptrs 0). With the fix: PASS.

## 42. Argument registers held across a call (`tools/mips2c.py` E1 / E2 guard `E1X`, `tools/audit/e1_held.py`, 2026-12-20)

E1 / E2 (mips2c `x_analyse`): after any call a0-a3 t0-t3 f12-f19 are leftovers and are no longer forwarded to later
callees, unless the function's own code reads the register later or the next callee's own code reads it at entry
(may-def file column 3). That is the EE convention, which MWCC / GCC output follows; hand-written asm need not.

Static scan, per translated body, on the same analysis the rule uses: a call after which the body's OWN code reads an
argument register without writing it first (own liveness at the return point; an adjacent `ldr`/`ldl` or `lwr`/`lwl`
pair into one register is a definition, as in argmask) means the unit relies on a callee leaving that register alone.
mips2c does this for every unit it translates and keeps such a unit out of E1 / E2 entirely (may-def rule only, the
b189 behaviour, at every call site of that unit); nothing is listed by hand. `tools/audit/e1_held.py` prints the list.

Result over all 11,825 translated units of the b172 link (decomp asm fallbacks and bin2asm units, SDK code included;
argmask of this tree): 17 units. Before the pair rule the scan showed 122; the other 105 were MWCC units reading an
8-byte SquirrelObject with `ldr a1 / ldl a1` after a call.

| unit | callee (registers its caller reads afterwards) |
|---|---|
| clOneFileSp_SqAt | func_002E4660 (a1); jalr (a1); func_000D6BF0 (a1) |
| func_00106950 | func_00106950 (a0,a1,a2,a3,t0,t1,t2,t3); func_000FF320 (t0,t1,t2,t3); func_000FF120 (t0,t1,t2,t3); func_00100AD0 (t0,t1,t2,t3); func_00106390 (t0,t1,t2,t3); func_00106090 (t0,t1,t2,t3) ... |
| func_0016C100 | jalr (a1) |
| func_00368010 | func_00420340 (a1,a2,a3,t0) |
| func_003B39B0 | func_00364F90 (a2); func_003654E0 (a2); func_003653E0 (a2); jalr (a1,a2); func_003DF3A0 (a1,a2); func_003E4B70 (a2) ... |
| func_00501EA0 | func_00501CA0 (t1) |
| func_0052FD70 | func_0052FD30 (a0,a2,a3); func_0052FCB0 (a0,a2,a3) |
| func_00546DE0 | func_00546D90 (a3) |
| func_0059AC20 | func_0059A9C0 (a0,a2) |
| func_005A7950 | func_005A7570 (a3,t0) |
| func_005A79C0 | func_005A77F0 (t2) |
| func_005B3F70 | func_005B6DE8 (t3) |
| func_0061BD00 | func_0061BCC0 (a1) |
| func_00655AC0 | func_00655A80 (a1) |
| func_006B0140 | func_006AB9A8 (a0) |
| func_006B94E0 | func_006B72B0 (a0) |
| func_006BAFD8 | func_006B72B0 (a0) |

Known among them: func_005B3F70 -> the VU0 leaf func_005B6DE8 (section 35 keeps v0 over the same leaf); func_003B39B0
is a section 27b force_bin row; func_00106950 holds a computed `jr v0` (the scan gives a computed jump every label as
successor, so its rows may be path artefacts). The other rows were not inspected one by one: the guard does not
depend on why a unit is listed.
Not covered by the guard: a unit that holds a register across a call without reading it itself and hands it to a
callee that only forwards it. The scan cannot see that case; column 3 covers it since section 43.
Rerun after a link: `MIPS2C_MASKS=build/game/argmask_eff.txt MIPS2C_MAYDEF=build/game/maydef.txt
MIPS2C_FUNCS=build/game/funcaddrs.txt MIPS2C_INLINE=build/game/inline.txt MIPS2C_ARGSP=sel MIPS2C_TRACE=0 python3
tools/audit/e1_held.py` (about 15 minutes on the laptop).

## 43. Leftovers a callee forwards into a call (`tools/argmask.py` column 3 forwarding, mips2c NATNEW, 2026-12-20)

Defect (E1 review). Column 3 was the callee's own entry reads: own[] reads nothing at a `jal` / `jalr` and resumes at
the return point. A register the callee passes on unwritten into a call was missing, so E1 dropped it at the
callee's call sites where the may-def rule passed it. Confirmed: func_004CFE60 (MWCC -O4) keeps its entry f12 over
`jal func_004CE7C0` (delay slot `mov.s f20, f12`; the callee leaves f12 alone) and calls func_0016F6D0 (inline thunk
-> func_001F9670) -> 0x517FD0 `mul.s f0, f0, f12`. c9e9baf1 emitted `func_001F9670(a0, a1)`; now `(a0, a1, f12)`.

Rule. Column 3 = own reads plus, for every call reachable in the own flow, what the call reads at its target minus
what is defined on every path from the entry to it (backward liveness over the own graph; the delay slot runs
first). At the target: the callee's column 3 (ARGMASK_FIXED: its prototype; SDK alias: FULL), an overlay entry's own
column 3, a vtable-slot call the slot row (members' column 3, forwarding included); FULL for any other computed call
(the address-taken union is FULL too), a call out of the text or into the middle of a function. One least fixed
point over the node liveness, column 3 and the slot rows. Column 4 `f` marks a row taken from ARGMASK_FIXED.
Natives: gamelink writes this link's natives to build/game/argmask_fixed.txt before translating (an asm unit's
cache depends on it and on maydef.txt, so it re-translates in that link); mips2c (load_tables) gives a
callee listed there whose may-def row lacks `f` (new in this link, column 3 from its MIPS body) every register
(NATNEW, x_calluse). Natives never in ARGMASK_FIXED (no scalar prototype) keep the MIPS body's
column 3, forwarding included: equivalent code reads what the original reads.

Effect (b172 tables). 13,927 of 29,347 rows read more; 5,690 rows are FULL (was 265); 49 of 56 slot rows FULL.
Main sources: __ptmf_scall 0x53A030 (computed `jr t9`), vtable-slot calls, computed callback calls (a cb call
treated as reading only the address-taken union gives the same rows: that union is FULL). The exact rule passes
most of what E1 dropped. 308-unit code-size sample (gamelink flags): may-def rule 82,651 B, c9e9baf1 E1 78,115 B
(-5.49%), this rule 82,319 B (-0.40%): 7% of E1's saving is left. All 11,825 units of the b172 link: 2,000 units and
3,613 of 84,033 call sites change; every 3rd changed unit compiled: +59,152 B over 667 units (about +177 KB in all).

Tests.
- tests/translator/test_rules.py 19b: argmask on a synthetic image (F jal G; FD writes t0 first; slot 0 = {M reads t1,
  M2 jal G}; FC computed call), then mips2c call sites after a preserving leaf. c9e9baf1 argmask: 8 FAIL; fixed: PASS.
- m2cdiff (tests/asm_c/m2cdiff_gen.py): under M2CDIFF_S1 each executed call site poisons each argument register with
  its own value and XGI / XGF are a third value, so forwarded and dropped leftovers trace differently;
  M2CDIFF_MAYDEF=<may-def file> records only what the callee's column 3 reads (64-bit slots mapped through VIEW
  column 5). 308-unit sample, LAZYP off, 100 seeds, view = fixed column 3: may-def rule vs c9e9baf1 E1: 47
  functions, 1,403 mismatches (FAIL); vs this fix: 17 functions, 1,064 byte-exact runs, 0 mismatches (PASS).

## 44. Unaligned doubleword loads (`tools/mips2c.py` ULD_L, 2026-12-20)

Defect: mips2c's `ldl` macro kept the n + 1 low bytes of the old register (n = ea & 7). The EE (PCSX2 `LDL_MASK`) keeps
the 7 - n low bytes. The two agree only at n = 3 and n = 7. A lone `ldl` was wrong at the other six offsets. The usual
`ldl 7(x)` / `ldr 0(x)` pair was wrong when x & 7 = 5, 6 or 7, where the old register's bytes were ORed into the result.
argmask PAIR, E1 and E2 treat the pair as a definition, so they did not pass the old register. In the game the result
was the unaligned doubleword ORed with whatever the register held before. Found because tests/asm_c/test_drawsub.sh
00518590 (quaternion `ldl` / `ldr` at any byte offset) failed with a count that varied by how the process was started:
the translation read the host's uninitialised argument registers t0 / t1.
Fix: keep the 7 - n low bytes. Tests: test_rules 14a checks ULD_L / ULD_R against byte-level LDL / LDR, lone at 40
addresses and as pairs at every alignment with a nonzero old register (old macro: 30 lone and 36 pair failures).
test_drawsub calls the translation with the full signature and poison in a3 / t0-t3: the old macro fails
deterministically (3,253 mismatches) and the fix passes (0).

## 45. Local rules against all paths (`tools/audit/flow_audit.py`, 2026-12-25)

After the boost gauge (section 11, `f0_read_after`): every value the translation keeps or drops by a local look, compared
with a look along all paths. 29,347 functions of the SLUS image, 0 unread; plus the 116 assembly files of the overlays
(their jump tables are not loaded, so each computed jump counts as reaching every label).
`~/src/venv/bin/python tools/audit/flow_audit.py SLUS_218.46 BUILD/game OUT` (about 9 min, one process).

Defect A: a function whose float result only vtable or pointer callers read was defined with a u32 result, and f0 was
lost. ret_abi.py takes a function without a caller that reads f0 only if every RETURN BLOCK leaves f0; these eleven set it
before the last branch or in a tail. Now in `fret.txt` (evidence `va`): CPyramidCollision::vfunc01 0x2AC900,
CPyramidColumn::vfunc01 0x2BEA70, CBoxCastColumn::vfunc00 0x2BFAB0, CPyramidCatch::vfunc01 0x31DB20 (called at 0x248354,
0x2483BC, 0x248450, 0x2484D8, 0x2BF498: result compared with 0), Havok 0x5A31F0 (height field sample, called at
0x5A0DF4, 0x5A0E48, 0x5A1744, 0x5A1760) and 0x5BD0D0 (0x229C30, 0x5BE044), and 0x21DA10, 0x30B140, 0x31B6A0, 0x3228E0,
0x4ADC20 (pointer callers not known). The other 31 of the 42 candidates are C with an f32 result or fragments.

Closed, 0 real differences:
- register, HI / LO, float condition or accumulator leftover read after a call: 63 functions flagged, all computed jumps
  without a table, unaligned pairs or `pmfhl`; overlays 6 flagged, all behind a jump table;
- call results v0 / f0 behind a branch, removed or kept (classes B, R): 0;
- uninitialised registers at entry: infeasible paths and fragments inside jump tables;
- f12-f19 and f0 of f32 functions: only code not reachable from the function;
- stack arguments: varargs prologues, own frame;
- HI1 / LO1, SA, branch-likely slots, f20-f31, jump-table targets: locals of the C function, exact by construction.

Defect B: the scans for 64-bit arguments and results in `tools/argmask.py` ended at the first `jr` and at the ends of the
function list, which cuts at code behind an early return. `__kernel_sin` 0x678CB8 and `__kernel_tan` 0x678E88 (doubles) got
their second argument as 32 bits; `copysign` 0x67A610 returned 32 bits (read only in `scalbn` 0x67A9E0, on overflow and
underflow). Callers: sin 0x67AB60, cos 0x67A650, tan 0x67AC40, for arguments beyond pi / 4. Used by the ease curve 0xF6AF0
(25 callers: cameras, gimmicks), CSonicPathCamera::vfunc05 0x3017A0, 0x3CCB50 (FOV), 0x1D8B80 and Lua sin / cos / tan.
Fix: `flow64`, the same evidence along the control flow, for functions in the GCC runtime only (`GCC_RT`). In the game's own
code it finds only ints and pointers spilled with `sd` / `sq`, where a wide row would shift the arguments of C callers.
Rows changed: these three and 0x673E9C, 0x67A694, 0x67ABA8 (pieces of acos, cos, sin; no translation of their own).
Host run (the translated functions, 200,000 arguments in -20..20 each, soft-float helpers and the pi / 2 reduction replaced by
host arithmetic), NaN results old -> new: sin 17,137 -> 0, cos 35,333 -> 0, tan 52,470 -> 0; the rest within 2.3e-16.

## 46. Our natives' calls and prototypes against the original (`tools/audit/native_calls.py`, 2026-12-27)

Occasion: the native 0x615610 made a computed call with seven arguments, the original with eight (b88f1170e). The sections above cover
translated and decomp code; this one covers `src/game/asm_c` and the C files of `src` that define or call `func_XXXXXXXX`.
- Compared: registers and incoming stack words the original callee reads before it writes them (over all paths, through direct calls;
  registers no prototype names included) against the prototype in force at each of our direct calls; our definitions against what the original
  reads; result registers the original's direct callers read; the number of floats at computed calls; the stubs of `tests/asm_c`.
- Integer arguments of the 404 computed calls: compared by a88 (not by this tool).
- Result at hw-c21 690f3a1ec and later merges (198 files, 458 natives, 771 functions looked at): no further fault. Read by hand: 17 CALL, 21 CALL~, 10 DEF, 5 RET, 30 VCALL.
- What it still prints and why it is right: a syscall is taken to read a0-a3 and t0 (0x65D770 family); stack words go through `dc_mips_argsp`
  (0x619B60, 0x289BA0); 0x39B6B0 reads a2 only for a key kind that does not occur (note in the native); CALL~ = leftovers in a register at a computed call.
- Not covered: results that only virtual callers read, by tool (17 `void` natives in tables read by hand: the originals leave scratch there);
  stubs behind function pointers in the tests; overlay code.
- Controls: a dropped int, a dropped float, a missing stack word and an int taken from a float function are each reported.
Run (about 20 minutes on a busy laptop, `NC_CACHE=file` keeps the original's half, `NC_ONLY=regex` a few files):
`tools/memguard.sh 1500 ~/src/venv/bin/python tools/audit/native_calls.py FUNCADDRS.txt` (`build/game/funcaddrs.txt`).

## Uninitialised-read class: audited, empty (2026-12-21; moved from docs/handover/stab.md)
- All 12,894 decomp units (ws-stab plugin + GCC late warnings, MAINSTORAGE/dcport/tmp/stab_un): 0 definite reads.
  Maybe reads in 19 functions (switch / if without the default path, undefined on MW too); no force_bin entry.
- 79 bool parameters rewritten to whole-register tests, 0 written or address-taken, so that class has no gap.
- `tools/audit/void_ret.py` does not cover `src/overlays` (translated anyway).
- c657aae4: the object store keeps `<obj>.uninit` / `.layout`; entries stored before it show as `.noside` (not covered).

## 46. Arguments no caller gives (`tools/argmask.py` `given`, mips2c x_analyse, 2026-12-27)

A computed call makes all 8 + 8 argument registers live in the function around it, and through it in every caller: 13,994 of
29,322 rows were 8 / 8. Most of these parameters are leftovers that nobody set. Three rules, together with the liveness:

1. Return edges keep only what E1 passes on: what the function's own code reads after the call, or what the next callee reads
   (column 3). A function with such an own read (E1X, hand-written) keeps all the call cannot write.
2. `given`, per function: (a) what no call site holds is no parameter. A site holds what was written on some path since the last
   call, what a call in between cannot write, and the caller's own parameters still in their registers. (b) A direct call passes
   every parameter, so what one direct site does not hold is none. (c) Arguments fill a0.. and f12.. in order: a gap ends them.
   Exceptions: what the function's own code, or a direct callee it hands the register on to, reads stays; an address-taken
   function gets a0-a3 and what its vtable slots' sites hold, one with a pointer elsewhere or without a call site what any
   computed call holds.
3. mips2c: a register beyond the function's own row starts as a leftover, so a computed call gets no made-up 0 for it, and
   nothing above the first gap at a computed call is passed (last column `g....` of the may-def file).

Call sites no entry reaches (391 direct ones, 270 targets) say nothing under (b): `this` thunks no list names (0x1F32B0:
`j func_1F2170 / addiu a0,-0xC`) looked like callers that pass a0 alone. Their targets count as reached by any computed call.

Check against the 3,367 natives with a prototype: no declared parameter lost. Without the exception for reads seven are:
0x534E70, 0x67EB10, 0x67ECC8 (read by the own code), 0x6B47A0, 0x6B4888, 0x6C4808, 0x6C4868 (universal 8 + 8 lists).
