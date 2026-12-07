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

## Outstanding
- Standalone syntax passing does not validate struct layouts; shared headers still needed before linking.
- ~1,714 MIPS `asm` fallbacks need C translation (only those on the first-milestone path).
- PS2 non-IEEE float behaviour; EE 128-bit register usage.
