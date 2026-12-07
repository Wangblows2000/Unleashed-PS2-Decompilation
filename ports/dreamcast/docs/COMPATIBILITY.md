# Compatibility ledger

| System | Status | Notes |
|---|---|---|
| Entry/boot | Retained | KOS `main` -> original main 0x004FF610 (asm, AOT-translated). Reaches SEGA NN library init. |
| Video | In progress | Original packet builders retained. PS2 DMAC/VIF1/GS registers -> `dc_ps2hw.c`; GIF -> `dc_gs_pvr.c` (GS -> PowerVR2: prims to OP/PT/TR lists, GS uploads converted to twiddled PVR textures, CLUTs to palette RAM, ABE/ATST/ZTST mapped; overbright, subtractive blend, framebuffer textures, small render targets not reproduced). VU1 microcode translated at build time (`tools/vu1c.py`, `dc_vu1.c`), not linked yet. Untested on screen. |
| Input | Platform stub | Maple poll, START+A exit (test only). |
| File system (game side) | Retained (planned) | `PS2Skeleton_vfunc08` callback table + request queue (`func_000D4AE0/BE0`, worker `func_000D4810`) stay original. |
| CRI ADXF (library) | Replaced | `src/platform/cri_adxf_dc.c`. CRI is excluded from the decomp; same API, sector units, status codes, AFS ids. |
| Audio (ADX) | Replaced (platform) | `dc_adx.c` streaming decoder, v3/v4 loops; music resampled 48->32 kHz (loop points rescaled). |
| Textures (asset) | Converted | SVR (PS2 swizzle/CLUT) -> VQ; lossy, alpha preserved. Originals kept. |
| Languages | Reduced | DC AFS aliases language ids 1,3-6 to English base entries (size). |
| PS2 EE kernel (syscalls) | Replaced (platform) | Full EE syscall table (~130 numbers used by the binary). `dc_ps2kernel.c` dispatcher -> `dc_ps2k_intc.c` (INTC/DMAC handlers, alarms (HSYNC units), CPU timer, IMR, vsync flag; one top-priority KOS thread delivers all handlers, never in IRQ), `dc_ps2k_thread.c` (threads + semaphores; strict-priority EE scheduling emulated with a CPU token over KOS threads, no equal-priority time-slicing; stacks 4x requested, 64-512 KiB), `dc_ps2k_sys.c` (cache, heap bounds, OSD config: English/4:3/NTSC, GS params, SIF regs, TLB/kernel-patch calls recorded but not applied, exec -> halt). Event flags 0x50-0x53 unused by the game. |
| COP0 Status / DI / EI | Replaced (platform) | EIE virtualised; DI/EI -> KOS IRQ mask (also blocks pre-emption, as on EE). Count derived from KOS ns timer at 294.912 MHz. |
| Static initialisation | Retained | Original sinit table 0x849AF0-0x84A0F0 run by original main; GCC init sections stripped from game objects. |
| SDK libc/libm | Replaced | newlib equivalents for functions identified by disassembly (`src/game/sdk_map.txt`). |
| IOP boot / SIF | Replaced (platform) | `dc_ps2iop.c`: InitRpc, CdInit, RebootIop, SyncIop, InitIopHeap, LoadFileInit, CdMmode, FsReset, LoadModule report success (no IOP on DC). kputs -> serial. |
| SIF RPC (IOP services) | Replaced (platform) | `dc_sifrpc.c` replaces sceSifBindRpc/CallRpc/CheckStatRpc; original EE client libraries retained, native DC servers registered by RPC id: padman 0x80000100/101 -> Maple (`dc_rpc_pad.c`), libsd/SNDF/SFSV -> AICA (`dc_rpc_sound.c`), mcserv 0x80000400 -> VMU (`dc_rpc_mc.c`), cdvd 0x800005xx -> GD-ROM (`dc_rpc_cdvd.c`), fileio/iopheap/loadfile (`dc_rpc_iop.c`). Calls complete synchronously. Unknown ids stay unbound (logged). |
| GS path / DMAC setup | Replaced (platform) | `dc_ps2gs.c`: sceGsResetPath, sceDmaReset no-ops; sceGsResetGraph keeps GParam (0x77F440) bookkeeping, skips CSR/IMR/SetGsCrt. |
| PS2 hardware registers | Replaced (platform, build-time) | mips2c constant-tracks lui/ori/addiu addresses; gamelink rewrites literal `(volatile T*)0x1...` in C. Both emit `dc_hw_r/wNN` calls (no runtime trapping). Unresolved accesses fault (pages unmapped). Timers COUNT derived from KOS ns clock per MODE.CLKS; GS CSR FINISH always set, FIELD = DC vblank parity. DMA completes synchronously. |
| Game heaps (size table) | Modified (data) | `dc_heapcfg.c` wraps `func_000D61D0` (ld --wrap): the original per-mode heap size table is scaled to the real DC block before the unchanged original lays the heaps out (PS2 configs exceed the block; the original has no bounds check). Proportional, TEMP keeps >= 1/4 of the block. Allocation logic untouched. Behavioural difference: heaps are smaller than on PS2 (allocation failures possible until RAM is freed). |
| Memory map | Replaced (platform) | Data window 0x600000-0xA00000 + original malloc heap above it (RAM-backed, currently 4 MiB vs ~22 MB PS2), aliases at 0x20000000/0x30000000 (EE uncached/UCAB), scratchpad 16 KiB at 0x70000000. EndOfHeap/SetupHeap syscalls. |
| Call ABI of translated code | Translated (build-time) | mips2c universal 8 int + 8 float args; `tools/argmask.py` (whole-binary argument-register liveness, least fixed point, delay slots as superset edges, jump tables from rodata, virtual calls as vtable-slot unions) lets direct calls pass/declare only the live prefix. Indirect calls keep 8+8. Stack args via `dc_mips_argsp` (always published). Indirect tail calls (`jr reg` outside the function's own jump table) call through mips_resolve. |
| Aggregate return ABI (decomp C/C++) | Modified (compiler) | MWCC returns every aggregate through a hidden result pointer passed as the first argument (before `this`; verified at 0x00225E10). sh-elf-gcc returns <=8-byte structs in r0:r1 and the address in r2, which shifted arguments when decomp callers spell the result as an out pointer (crash in func_00109F00 -> func_0010AA10). Decomp objects build with `-fpcc-struct-return` + GCC plugin `tools/gccplugin/mwret.cc` (struct_value_rtx = NULL -> invisible first arg in r4). mips2c objects unaffected. |
| Decomp sources not layout-faithful | Replaced by binary translation (per function) | `src/game/force_bin.txt` lists functions whose matched source hides a frame-layout bug under GCC (e.g. 0x00504B80: memset 0x18 over a 0x14-byte local zeroed the saved PR -> return to 0). They are translated from the original binary (bin2asm + mips2c), which keeps the original frame. |
| Code pointers built in code (lui/addiu) | Retained | gamelink links every function whose address a linked function materialises with lui+addiu/ori (leaf functions after `j`/`jr` terminators included), so runtime calls through mips_resolve find them (e.g. 0x006BDDB0 passed to 0x006B4F18). |
| VU0 macro mode | Translated (build-time) | mips2c: vector ops on CPU-global VU0 state; IEEE floats (EE VU clamps, no inf/NaN). |
| All gameplay | Not yet integrated | — |

## Temporary stubs (remove when the real implementation is needed)
| Entry | Current behaviour | Real implementation needed |
|---|---|---|
| Sound RPC servers (TEMP-STUB fnos logged by `dc_rpc_sound.c`) | protocol-correct replies, no audio for unrouted commands | AICA playback per command |
| PS2 timer interrupts (cause 9-12) | `dc_ps2k_raise_intc()` exists; dc_ps2hw timers do not raise it yet | raise from timer compare/overflow model if the game relies on them |
| dc_ps2hw VIF1/GIF consumers | statistics only | GS -> PVR renderer; VU1 microprograms (if MPG/MSCAL seen) translated at build time |
| dc_sceGsResetGraph | no video mode change | DC video mode follows game display settings |
| trap stubs (`GAME: MISSING ...`) | halt with trace | compile failures / unsupported ops to fix |

## Known behavioural differences
- EE stack arguments (9th+ int arg) are passed through `dc_mips_argsp` (caller sp published at each translated call; callees reading their incoming area copy 64 bytes at entry). Decomp-C callers of translated functions with >8 args still do not supply them.
- EE thread scheduling has no time slicing between equal priorities; KOS time-slices. PS2 timer interrupts (cause 9-12, e.g. handler 0x006893E0) are registered but not delivered yet.
- Interrupt handlers run in a KOS thread (priority 1), not in interrupt context.
- ADXF_ReadNw is synchronous: GetStat reports READEND on first poll. Callers poll, so results match; load time differs.
- ADXF ptinfo buffer (game allocs 0x4BDC) is not written; partition table is kept inside the replacement.

- Music 32 kHz vs 48 kHz original; movies 320x176/22 kHz vs 512x360/48 kHz.
- Non-English languages not on disc (ids alias to English).

## Regression tests
- `tests/test_adx.c`: decoded PCM vs `vgmstream-cli` max diff 0 (MENU.ADX, EGG ADX). `tests/test_inflate.c`: 183/183 entries vs zlib.
- `make test` also run against compressed DC AFS (all ids byte-equal after inflate).
- flycast GDI run: AFS read+inflate, 39 textures rendered (screenshot checked), audio.wav rms 2872.
- Boot test in flycast-headless: serial selftest lines, sizeof checks (int/long/ptr 4, double 8 with `-m4-single`).
- `make test`: ADXF vs real ONEPS2.AFS — 4,783 files, 10 ids byte-compared to extracted entries (incl. language copies, first/last), sector seek/tell, out-of-range id rejected, name open of disc file. ALL OK.
- SH-4 compile survey: 9,323 / 9,355 non-asm decomp sources pass `sh-elf-g++ -fsyntax-only` standalone. Failures listed in `docs/sh4_compile_failures.txt` (128-bit `TI` types, `__builtin_args_info` varargs, C++ jump-over-init).

## MWCC destructor contract (verified, disasm 0x000F6C90)
`__dt(this, short flag)`: if this: vptr = own vtable; body; vptr = base vtable (per base level); if ((short)flag > 0) __dl__FPv(this) (0x000D6BF0, game heap); return this.
GCC destructors lack the flag/delete/vptr stores, so slot-called destructors need generated wrappers (vtable addresses from the binary). Not yet implemented.

## Memory budget fixes (2026-12-07)
| Change | Kind | Reason / behaviour |
|---|---|---|
| Heap_Alloc failure is fatal (`ld --wrap=Heap_Alloc`, dc_heapcfg.c) | platform guard | Original never fails on PS2 heaps; no caller checks NULL. The "thread-6 / random corruption" failures were all `FileIoSyncManager` ctor memsetting 0x1580 bytes at a NULL/garbage result once STATIC was exhausted (main stack bottom at 0x8cff0000, 0x1000, ...). Now stops with heap name, size, descriptor dump. Original allocator unchanged. |
| Window page [0x600000,0x700000) unmapped except 4 KiB at 0x6FF000 (dc_psmem.c) | platform memory | Holds only MIPS .text (ends 0x6FF1E0, never executed/read: AOT translated) + 3.5 KiB data at 0x6FF200. Its 1 MiB RAM becomes PS2 heap page 0 (0xA00000). Stray access = TLB miss fault. fnptr patch table no longer scans text (14,426 bogus entries, ~115 KB). |
| Game code built `-Os` (gamelink OBJ_RECIPE 2026-12-07.1) | build | Code is the largest RAM consumer (7.45 MB); -Os measured -18% translated / -8% decomp. Same semantics. |
| ADXF partition tables sized by real entry count | platform | 4 x 64 KiB fixed BSS -> nfiles x 8 bytes. |
| Game code built `-fno-optimize-sibling-calls` (OBJ_RECIPE 2026-12-07.2) | build / ABI | SH-4 GCC passes int args 5-8 on the stack in the CALLER's outgoing area. Translated functions use the universal 8-int signature; decomp callers declare them with fewer args and reserve no area. A sibling call (e.g. AddIntcHandler stub 0x657F40 -> ps2_syscall, 6 args) rewrites its incoming arg slots = the caller's locals/saved PR (func_00502660: PR <- stale stack word -> jump into the stack). Without sibcalls, translated code only reads its incoming stack args (mips2c never writes or takes the address of parameters). |
| MW pointer-to-member-function ABI (tools/mwabi.py pmf pass) | ABI | MWCC pmfs are 12 bytes {this delta, vtable offset (<0 non-virtual), function / vptr offset}; GCC's are 8 bytes. Every `R (C::*x)(A)` declarator in decomp C++ becomes `__mwpmf<R (C::*)(A)>` (same 12-byte layout, so class layouts and values shared with retained MIPS code match); `o->*p` calls follow __ptmf_scall exactly; `&C::vf` of a formerly virtual method -> its `__mw_vf` slot dispatcher (same dispatch result; the stored pmf words are {0,-1,dispatcher} instead of {0,vtoff,vptroff}). Found by a translated caller reading a GCC pmf (SH-4 address in the delta word). |
| __ptmf_scall / __ptmf_scall4 hidden $t9 input (src/platform/dc_ptmf.c, tools/mips2c.py PTMF) | ABI | The MW helpers take &pmf in $t9, which the universal 8+8 translated ABI drops (GCC folded the null read into abort()). Translated call sites pass $t9 explicitly to native equivalents with the original instruction logic. |
| mips2c branch-likely delay slot that is also a jump target (tools/mips2c.py) | translator fix | The not-taken path re-ran the annulled delay slot (678 sites / 75 functions). Found via the file manager (0xD4810) opening AFS id 0xC8D91C (its name pointer) instead of 3 -> boot looped in the startup loader. Fall-through now always skips the re-emitted slot. |
| MW virtual delete / explicit virtual destructor (tools/mwabi.py) | ABI | `delete p` of a class with a virtual dtor calls the dtor vtable slot with flag 1 (deleting, dynamic type); explicit `p->~T()` calls the slot with flag -1 (verified 0x0050A108). After the virtual-removal rewrite GCC would call the static D1 non-virtually, so both become slot calls. Template-dependent `delete` goes through `__mw_delete` (expression SFINAE on the class's `__mw_dtor`). |
| GCC-only C++ allocation entry points (src/platform/dc_cxxrt.c) | ABI | Sized delete, `delete[]` and aligned `new` have no MWCC form: they forward to the game's operator new/delete (0x000D6BD0 / 0x000D6BF0; `__dla__FPv` 0x000D6C10 is byte-identical to `__dl__FPv`). |
| Vtable words for members linked under GCC names (tools/gamelink.py) | Link fix | Data-window code pointers are patched to SH-4 only for addresses with a linked symbol. Members compiled only under their C++ name (e.g. CSwapTexList dtor 0x00509950) left the MIPS address in the vtable (fault at the first virtual destroy). Each such address now gets an MW-ABI entry (ctor returns this, dtor takes the MW flag). |
| Decomp `.c` units | Build fix | Compiled as C (`-x c`); g++ had mangled their names, so C-name references (CPathDatabaseWrapper_Construct) were unresolved. |
| ADXF open/sector-count queries (src/game/sdk_map.txt, cri_adxf_dc.c) | Replaced (native ADXF) | 0x006A16B8 (open-done poll) and 0x006A2C98 (ADXF_GetNumReadSct) mapped to the native ADXF, which owns the handles; the original bodies read CRI-internal handle fields the native handle does not have (file manager state 2 looped). CRI-internal entry points (ADXT/Sofdec) remain original and unverified. |
| sdr VoiceTrans status (src/platform/dc_rpc_sound.c) | Stub (TEMP) | fno 0x80F0/0x8100 reply "transfer done" (1). No AICA voice transfer behind it yet; SE playback is not implemented. |
| STATIC heap floor (src/platform/dc_heapcfg.c) | Modified (data) | STATIC fixed at 0x3A0000 from the measured boot demand (resources + CRI player work areas); other heaps scale into the rest. Provisional until the RAM budget frees space for original sizes. |
| Texture data in the DC AFS (assets/tools/build_dc_afs.py) | Retained (reverted replacement) | `.svr` leaves were replaced by pvrtex `.DT`; the original texture code (0x5099B0/0x509A40 -> 0x528330 size, 0x528530 packet build) parsed VQ bytes as SVR, computed 0-byte image packets and overran every upload block into the next heap header (STATIC free list destroyed, bad frees). The AFS now carries the original `.svr`; GS uploads reach PowerVR2 through dc_gs_pvr. `.DT` only with DC_AFS_TEX=dt once a loader hook binds them. |

## Outstanding
- Standalone syntax passing does not validate struct layouts; shared headers still needed before linking.
- ~1,714 MIPS `asm` fallbacks need C translation (only those on the first-milestone path).
- PS2 non-IEEE float behaviour; EE 128-bit register usage.
