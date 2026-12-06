# Compatibility ledger

| System | Status | Notes |
|---|---|---|
| Entry/boot | Retained | KOS `main` -> original main 0x004FF610 (asm, AOT-translated). Reaches SEGA NN library init. |
| Video | In progress | Original packet builders retained. PS2 DMAC/VIF1/GIF/GS registers -> `dc_ps2hw.c` (chain walker, VIF/GIF parsers, stats). GS -> PVR backend not yet written. |
| Input | Platform stub | Maple poll, START+A exit (test only). |
| File system (game side) | Retained (planned) | `PS2Skeleton_vfunc08` callback table + request queue (`func_000D4AE0/BE0`, worker `func_000D4810`) stay original. |
| CRI ADXF (library) | Replaced | `src/platform/cri_adxf_dc.c`. CRI is excluded from the decomp; same API, sector units, status codes, AFS ids. |
| Audio (ADX) | Replaced (platform) | `dc_adx.c` streaming decoder, v3/v4 loops; music resampled 48->32 kHz (loop points rescaled). |
| Textures (asset) | Converted | SVR (PS2 swizzle/CLUT) -> VQ; lossy, alpha preserved. Originals kept. |
| Languages | Reduced | DC AFS aliases language ids 1,3-6 to English base entries (size). |
| PS2 EE kernel (syscalls) | Replaced (platform) | `dc_ps2kernel.c`: intc handlers (vblank via KOS vblank -> top-priority thread), threads -> KOS threads, semaphores -> KOS semaphores, FlushCache -> dcache flush. Unknown syscalls trap with number. |
| COP0 Status / DI / EI | Replaced (platform) | EIE virtualised; DI/EI -> KOS IRQ mask (also blocks pre-emption, as on EE). Count derived from KOS ns timer at 294.912 MHz. |
| Static initialisation | Retained | Original sinit table 0x849AF0-0x84A0F0 run by original main; GCC init sections stripped from game objects. |
| SDK libc/libm | Replaced | newlib equivalents for functions identified by disassembly (`src/game/sdk_map.txt`). |
| IOP boot / SIF | Replaced (platform) | `dc_ps2iop.c`: InitRpc, CdInit, RebootIop, SyncIop, InitIopHeap, LoadFileInit, CdMmode, FsReset, LoadModule report success (no IOP on DC). kputs -> serial. |
| GS path / DMAC setup | Replaced (platform) | `dc_ps2gs.c`: sceGsResetPath, sceDmaReset no-ops; sceGsResetGraph keeps GParam (0x77F440) bookkeeping, skips CSR/IMR/SetGsCrt. |
| PS2 hardware registers | Replaced (platform, build-time) | mips2c constant-tracks lui/ori/addiu addresses; gamelink rewrites literal `(volatile T*)0x1...` in C. Both emit `dc_hw_r/wNN` calls (no runtime trapping). Unresolved accesses fault (pages unmapped). Timers COUNT derived from KOS ns clock per MODE.CLKS; GS CSR FINISH always set, FIELD = DC vblank parity. DMA completes synchronously. |
| Memory map | Replaced (platform) | Data window 0x600000-0xA00000 + original malloc heap above it (RAM-backed, currently 4 MiB vs ~22 MB PS2), aliases at 0x20000000/0x30000000 (EE uncached/UCAB), scratchpad 16 KiB at 0x70000000. EndOfHeap/SetupHeap syscalls. |
| VU0 macro mode | Translated (build-time) | mips2c: vector ops on CPU-global VU0 state; IEEE floats (EE VU clamps, no inf/NaN). |
| All gameplay | Not yet integrated | — |

## Temporary stubs (remove when the real implementation is needed)
| Entry | Current behaviour | Real implementation needed |
|---|---|---|
| sceSdRemoteInit (game prints "RPC bind error") | IOP sound RPC fails, game continues | AICA replacement at the libsd/sound driver entry points |
| PS2 timer interrupts (cause 9-12) | registered, not delivered | KOS timer-driven delivery if the game relies on them |
| dc_ps2hw VIF1/GIF consumers | statistics only | GS -> PVR renderer; VU1 microprograms (if MPG/MSCAL seen) translated at build time |
| dc_sceGsResetGraph | no video mode change | DC video mode follows game display settings |
| trap stubs (`GAME: MISSING ...`) | halt with trace | compile failures / unsupported ops to fix |

## Known behavioural differences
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
