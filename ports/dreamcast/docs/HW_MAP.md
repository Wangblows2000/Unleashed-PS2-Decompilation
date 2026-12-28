# PS2 -> Dreamcast hardware/service map

**Status (28 Dec 2026):** the port is considered finished at release 52676467f; later releases are bug fixes. The speed goal was not met in every stage: figures (console estimates) and open points are in HANDOFF.md.

Built from code (read-only survey). Ledger of retained/replaced systems: see `COMPATIBILITY.md`.
Status: **impl** = real behaviour; **partial** = works with listed gap; **stub** = accepts + no effect (TEMP-STUB if affects game); **missing** = traps/unmapped.
Verification: **T:x** = automated test x; **R** = flycast run observed; **-** = untested.
Paths are under `src/platform/` unless noted. Boot of original `main` 0x004FF610 reaches SEGA NN init (ledger).

> **Status (updated 2026-12-10).** This ledger was written 2026-12-07; rows and flags below are historical where they say
> "nothing renders", "silent", "no movie player" or "memory budget blocker". Since then: GS->PVR backend (src/pvr), native VU1
> path, AICA audio + ADX/AIX shim, Sofdec movie player, VMU save/load and stock 16 MiB (code + ANON paging) all work in the
> game (boot, title, attract, file select, stage loads). Speed: see the status line above and HANDOFF.md.

## Red flags (SH-4 doing DC-hardware work, or stubs that change behaviour)
| # | Flag | Where | Effect |
|---|---|---|---|
| F1 | **Rendering does not exist**: VIF1/GIF/GS packets are parsed for statistics only, nothing reaches PVR TA | `dc_ps2hw.c` `dc_vif1_stream`/`dc_gif_stream` | Game draws nothing. PVR only used by `showcase.c` test + `dc_tex.c` (texture upload, VQ). |
| F2 | ADX ADPCM decode + 48->32 kHz resample on SH-4, PCM fed to KOS `snd_stream` (AICA only plays PCM; AICA has no native ADX) | `dc_adx.c` | CPU cost; works for MENU/EGG tests only (not wired to game voice/BGM commands). |
| F3 | All game SFX/BGM/voice go through SPU2 libsd/SNDF/SFSV/DTX RPCs: every command is a TEMP-STUB (reply success, no AICA) | `dc_rpc_sound.c` | **Game audio silent**; SNDF voice mirror buffer 0x8B4F00 stays zero. |
| F4 | VU0 macro-mode (COP2) math is C on SH-4 with IEEE floats (no DC vector unit; SH-4 FIPR/FTRV not used) | `dc_mips_rt.c`, mips2c output | Correct-ish; EE clamp/no-NaN semantics differ. Perf only. |
| F5 | VU1 microprograms (MPG/MSCAL): MPG bytes copied to `dc_vumem`, **never executed**, no translation | `dc_ps2hw.c` cmd 0x4A; MSCAL/MSCNT counted only | Any VU1-transformed geometry is not produced. |
| F6 | EE DMAC runs synchronously on the SH-4 (chain walker); SH-4 store queues / PVR DMA unused | `dc_ps2hw.c dma_run` | Timing differs; fine functionally. |
| F7 | EE memory is RAM-backed through SH-4 MMU 1 MiB pages (UTLB) for 0x20000000/0x30000000 aliases + scratchpad; heap capped at <=16 MiB (vs ~22 MB PS2) | `dc_psmem.c` | Heap exhaustion risk (sbrk logs + trace). Original PS2 uses 32 MiB; DC has 16 MiB: **memory budget is a blocker for streaming assets**. |
| F8 | EE threads emulated by a CPU token over KOS threads; interrupt handlers run in one KOS thread, never IRQ context | `dc_ps2k_thread.c`, `dc_ps2k_intc.c` | No equal-prio time slicing; handler latency. |
| F9 | Timer interrupts (INTC 9-12) never raised | `dc_ps2hw.c` (see ledger stubs) | Alarm/timer-based game code (0x006893E0 handler) never fires. |
| F10 | Audio SFX paths not on AICA: no `snd_sfx`/AICA driver use at all | whole tree | see F3. |
| F11 | Movies: no Sofdec/SFD player exists (no grep hit in src); IPU (0x10002000) MPEG decoder unmapped | - | Cutscenes/movie calls would hit CRI SFD library (not decompiled) -> stub/trap. |

## 1. EE kernel syscalls (`dc_ps2kernel.c` dispatcher -> `_intc/_thread/_sys`)
`ps2_syscall(num)`: unknown number -> `dc_ps2k_fatal` (halts). Negative = i-variants.
| PS2 op (num) | DC replacement | DC hardware | Status | Verify |
|---|---|---|---|---|
| ResetEE 0x01 | `dc_ps2k_sys.c` | none (units not owned) | stub (no-op) | - |
| SetGsCrt 0x02 | `dc_ps2k_sys.c` records request | PVR video mode set by KOS elsewhere (not driven by game setting) | partial | - |
| KExit/Exit 0x04, LoadExecPS2 0x06, ExecPS2 0x07, ExecOSD 0x7B, PSMode 0x7D | `dc_ps2k_sys.c` -> halt/arch_exit | n/a (no DC equivalent: process replacement) | impl (halts) | - |
| Entry trampoline end (-8) 0x08 | `dc_ps2k_sys.c` | CPU | impl | R |
| AddIntcHandler 0x10, RemoveIntcHandler 0x11, Enable/DisableIntc 0x14/0x15/0x1A/0x1B, Enable/DisableIntcHandler 0x5C/0x5D | `dc_ps2k_intc.c` handler tables, delivered by top-prio KOS thread | SH-4 + KOS vblank IRQ | partial (VBLANK 2/3 only; causes 9-12 timers never raised, GS/SBUS/VIF/VU never raised) | R (vblank) |
| AddDmacHandler 0x12, RemoveDmacHandler 0x13, Enable/DisableDmac 0x16/0x17/0x1C/0x1D, 0x5E/0x5F | `dc_ps2k_intc.c`; `dc_ps2k_dmac_complete(ch)` raised by `dc_ps2hw.c` for ch1 (VIF1), ch2 (GIF) only | SH-4 (sync DMA model) | partial (SIF0/1/2, IPU, SPR channels never complete) | - |
| SetAlarm 0x18/0x1E/0xFC-FE, ReleaseAlarm 0x19/0x1F/0xFF | `dc_ps2k_intc.c` alarms in HSYNC units | KOS timer | impl | - |
| SetCPUTimer 0x6D, SetCPUTimerHandler 0x6C | `dc_ps2k_intc.c` COP0 compare model | KOS ns timer | impl | - |
| Set/GetVTLBRefill 0x0D, SetVCommon 0x0E, SetVInterrupt 0x0F | vector table store | none | stub (stored, never invoked) | - |
| AddSbus/RemoveSbusIntc 0x0A/0x0B, Interrupt2Iop 0x0C | register OK, never raised | none (no IOP) | stub | - |
| GsGetIMR 0x70, GsPutIMR 0x71 | shadow GS IMR (`dc_hw_*`) | none | stub | - |
| SetVSyncFlag 0x73 | `dc_ps2k_intc.c` writes flag+CSR each vblank | PVR/KOS vblank | impl | R |
| SetPgifHandler 0x72 | stored | none (PS1 mode) | stub | - |
| CreateThread 0x20 .. TerminateThread 0x25/0x26, DeleteThread 0x21, Start 0x22, Exit 0x23/0x24, ChangePriority 0x29/0x2A, Rotate 0x2B/0x2C, ReleaseWait 0x2D/0x2E, GetThreadId 0x2F, ReferStatus 0x30/0x31, Sleep 0x32, Wakeup 0x33/0x34, CancelWakeup 0x35/0x36, Suspend 0x37/0x38, Resume 0x39/0x3A, Enable/DisableDispatch 0x27/0x28, SetupThread 0x3C | `dc_ps2k_thread.c` | KOS threads, SH-4 (F8) | impl (no equal-prio time slice) | R (boot threads) |
| CreateSema 0x40, DeleteSema 0x41/0x49, Signal 0x42/0x43, Wait 0x44, Poll 0x45/0x46, ReferSema 0x47/0x48 | `dc_ps2k_thread.c` | KOS semaphores | impl | R |
| Event flags 0x50-0x53 | not implemented | - | missing (game does not use; fatal if hit) | - |
| SetupHeap 0x3D, EndOfHeap 0x3E, GetMemorySize 0x7F | `dc_ps2k_sys.c` -> `dc_psmem.c` | DC RAM (16 MiB) | partial (F7) | R |
| Get/SetOsdConfigParam 0x4A/0x4B/0x6E/0x6F | `dc_ps2k_sys.c` fixed English/4:3/NTSC | none (VMU/flash settings not read) | stub (consts) | - |
| Get/SetGsHParam 0x4C/0x4E, Get/SetGsVParam 0x4D/0x4F, _GetGsDxDyOffset 0x80 | `dc_ps2k_sys.c` records values | none | stub | - |
| TLB: PutTLB 0x55, SetTLB 0x56, GetTLB 0x57, ProbeTLB 0x58, InitTLB 0x82, SetSyscall 0x74, xlaunch 0x54, FindAddress 0x83, GetEntryAddress 0x5B | `dc_ps2k_sys.c` recorded, not applied | SH-4 MMU owned by `dc_psmem` | stub | - |
| ExpandScratchPad 0x59 | scratchpad pre-mapped 16 KiB at 0x70000000 | SH-4 RAM page (not a real SPR; no 1-cycle) | impl | - |
| Copy 0x5A | memcpy | SH-4 | impl | - |
| KSeg0 0x60, Enable/DisableCache 0x61/0x62, FlushCache 0x64/0x68, CpuConfig 0x66/0x6A | `dc_ps2k_sys.c` (dcache writeback only) | SH-4 caches | partial | - |
| Get/iGetCop0 0x63/0x67 | Count/Status/PRId synthesized | KOS ns timer | impl | - |
| sceSifSetDma 0x77, DmaStat 0x76, SetDChain 0x78, StopDma 0x6B, Set/GetReg 0x79/0x7A | `dc_ps2k_sys.c` (SetDma returns id, delivers nothing: pad act data polled separately) | none (no IOP) | stub | - |
| _print 0x75, Deci2Call 0x7C (KPuts 0x10) | serial printf | SCIF/dcload | impl | R |
| MachineType 0x7E | const 0 | - | impl | - |
| COP0 Status DI/EI | `dc_ps2kernel.c ps2_di/ps2_ei` | KOS irq_disable | impl | R |

## 2. EE hardware registers (`dc_ps2hw.c`, `dc_ps2gs.c`, `dc_psmem.c`)
Access through `dc_hw_r/wNN` generated at build time; unmapped pages fault.
| PS2 register/unit | DC replacement | DC hardware | Status | Verify |
|---|---|---|---|---|
| Timers T0-T3 0x10000000-0x1800 COUNT/MODE/COMP/HOLD | `dc_hw_*` COUNT from KOS ns clock per MODE.CLKS | KOS timer (TMU) | partial (no COMP/overflow interrupt, F9) | - |
| DMAC ch1 VIF1 (0x10009000), ch2 GIF (0x1000A000): chain walker, tags ref/cnt/next/call/ret/end | `dma_run` | SH-4 CPU (F6) | partial | R (stats) |
| DMAC ch0 VIF0, ch3-4 IPU, ch5-6 SIF0/1/2, ch8-9 SPR | shadow regs, **no transfer** | none | missing (SIF fine: no IOP; IPU/SPR transfers silently no-op) | - |
| D_CTRL/D_STAT 0x1000E000/E010 | shadow + CIS bits | - | partial | - |
| VIF1 stream: MPG, DIRECT/DIRECTHL, UNPACK, STMASK/STROW/STCOL | `dc_vif1_stream` parser, UNPACK skipped (not applied to VU1 mem), MSCAL/MSCNT counted | none | **stub (F1,F5)** | R (stats only) |
| VIF0 FIFO 0x10004000, VU0 micro | dropped | - | stub | - |
| VIF1 FIFO 0x10005000, GIF FIFO 0x10006000 128-bit writes | parsed (stats) | none | stub (F1) | - |
| GIF tags PACKED/REGLIST/IMAGE, PRIM, A+D regs | `dc_gif_stream` counts only | **PVR2 TA not fed** | **stub (F1)** | - |
| GS privileged regs 0x12000000 (PMODE, DISPFB, DISPLAY, CSR, IMR...) | shadow; CSR.FINISH=1, FIELD=vblank parity | PVR vblank | partial | - |
| GS drawing regs (TEX0, TEXA, ALPHA, ZBUF, FRAME, XYZ...), GS local memory / BITBLT image upload | counted, discarded (no texture/framebuffer state) | none | **missing (F1)**; textures only via `dc_tex.c` converted VQ assets | - |
| GS Z/alpha/fog/AA, CLUT, PSMT4/8 palette, texture swizzle | converted offline (SVR -> VQ) | PVR texture memory (VQ) | partial (asset path only) | R (39 textures) |
| VU0 vi/vf state (COP2 macro mode) | `dc_mips_rt.c` globals | SH-4 FPU (F4) | impl | T:test_vu0_matrix |
| VU1 micro/data mem 0x11008000/0x1100C000 | `dc_vumem[64K]` plain RAM | SH-4 RAM | partial (data only, F5) | - |
| Scratchpad 0x70000000 | 16 KiB RAM mapped by MMU | SH-4 RAM | impl | - |
| EE uncached 0x20000000 / UCAB 0x30000000 aliases | MMU 1 MiB pages (`mmu_page_map_static`) | SH-4 MMU/UTLB | impl | R |
| INTC_STAT/MASK 0x1000F000 | (shadow; INTC handled by syscalls) | - | partial | - |
| SIF regs 0x1000F2xx, SBUS | `dc_hw_*` shadow + syscall 0x79/0x7A | none | stub | - |
| SIO / debug UART 0x1000F100 | not mapped | - | missing (faults if used) | - |
| IPU 0x10002000 (MPEG2/Sofdec decode) | none | none (no DC equivalent; needs SH-4 MPEG-1 decode) | **missing (F11)** | - |

## 3. SDK libs replaced at entry (`src/game/sdk_map.txt`, 27 entries)
| PS2 addr | Replacement | DC hw | Status | Verify |
|---|---|---|---|---|
| strcmp 0x681890, memset 0x67ECC8, memchr 0x67E998, memcmp 0x67EA78, strchr 0x681700, strcpy 0x6819D8, strlen 0x681AF0, strncat 0x681C28, strncmp 0x681DD8, strncpy 0x681F90 | newlib | SH-4 | impl (disasm-identified) | - |
| asinf 0x6767D0, atan2f 0x676B68, log10f 0x6772D8, powf 0x6773B0 | newlib libm | SH-4 FPU | impl (precision may differ) | - |
| dc_ps2_sbrk 0x658960 | `dc_ps2libc.c` same semantics + logging | DC RAM | impl | R |
| GetTimerSystemTime 0x68A3B8, TimerBusClock2USec 0x68A170, InitTimer 0x689280 | `dc_ps2timer.c` (147.456 MHz units) | KOS ns timer | impl | - |
| sceSifInitRpc 0x65B9A8, CdInit 0x670698, RebootIop 0x661B18, SyncIop 0x661AC8, InitIopHeap 0x660D78, LoadFileInit 0x65D508, CdMmode 0x671270, FsReset 0x660698, LoadModule 0x6615E8 | `dc_ps2iop.c` report success | none (no IOP) | impl | R |
| kputs 0x659750 | `dc_kputs` -> stdout | serial | impl | R |
| sceGsResetPath 0x671E10, sceDmaReset 0x6715A8, sceGsResetGraph 0x671C70 | `dc_ps2gs.c` no-op / GParam bookkeeping | none (video mode not set from game) | stub-by-design | - |
| sceSifBindRpc 0x65C150, CallRpc 0x65C330, CheckStatRpc 0x65C530 | `dc_sifrpc.c` table of native servers; sync completion | SH-4 (dispatch) | impl | R |
| ADXF_LoadPartitionNw 0x6A03A8, GetPtStat 0x6A0D90, Open 0x6A15C8, OpenAfs 0x6A1BF0, Close 0x6A1D38, ReadNw 0x6A2370, GetFsizeSct 0x6A29F8, GetStat 0x6A2D00 | `cri_adxf_dc.c` over the async GD-ROM reader thread (`dc_disc.c`) + inflate worker (`dc_inflate.c`), boot read-ahead | GD-ROM (G1 DMA via KOS cdrom; PS2-mapped destinations by physical address via src/dma) | impl (async Nw, docs/GDROM.md) | T:test_adxf, tests/gdrom host_adxf/host_inflate 4783 files, gdbench verify + P0 on DC |

## 4. IOP services via SIF RPC (`dc_sifrpc.c` + `dc_rpc_*`)
Unknown ids stay unbound; clients poll forever (logged once).
| IOP service (RPC id) | Replacement | DC hardware | Status | Verify |
|---|---|---|---|---|
| padman 0x80000100/0x80000101 (init, open, mode, act align, info) | `dc_rpc_pad.c` | Maple controller | impl: digital+analog stick, buttons, 2 ports; per-frame tick | R(?) / - |
| pad pressure bytes (12 pressure) | derived from DC analog triggers? only L/R | Maple | partial (no pressure on face buttons) | - |
| pad actuator (scePadSetActDirect, buffer 0x8AD780) | polled from buffer in tick; target = Jump Pack/rumble | Maple vibration (purupuru) | partial/untested | - |
| mcserv 0x80000400 (GetInfo, Open/Close/Seek/Read/Write, Flush, Chdir, GetDir, SetFileInfo, Delete, Format, GetEntSpace, Init) | `dc_rpc_mc.c` + `src/vmu/` (vmu_card/vmu_fs/vmu_util): PS2 memory-card model over per-directory A/B atomic VMS files, LZ + checksums, worker thread (calls never reorder), Maple hot-plug reset | Maple storage (VMU, `vmufs`) | impl + verified in flycast (docs/VMU.md): save/load/overwrite/delete, 7 slots, 2 VMUs (PS2 port 1 = A2), full/no VMU (-10), corruption detected, kill sweep over overwrite: 0 lost, persistence across restarts; host power-loss tests 0 lost. Game-side save not yet exercised | - (no persistence test seen) |
| cdvd 0x592/593/595/597/59A/59C (Init, S-cmd, N-cmd Read/Seek/Break, SearchFile, Ready) | `dc_rpc_cdvd.c`; LSN = absolute GD LBA | GD-ROM | impl (sync) | - |
| FILEIO 0x80000001 (open/close/read/write/lseek/getstat) | `dc_rpc_iop.c` | GD-ROM `/cd`; write -> ? | partial (`FIO: fno not implemented` default) | - |
| IOP heap 0x80000003, LOADFILE 0x80000006 | `dc_rpc_iop.c` | none | impl (fake) | - |
| sceSd remote (libsd) 0x80000701 | `dc_rpc_sound.c sdr_rpc` zero reply | **none, should be AICA** | **stub (F3)** | - |
| SNDF 0x534E4446 (Sega sound driver: voice on/off, pitch, vol, bank/BD transfer) | `sndf_rpc` zero reply, fake IOP base | **none, should be AICA** | **stub (F3)** | - |
| SFSV 0x53465356 (per-frame batch fno 0x8000) | `sfsv_rpc` zero reply (= no events) | **none, should be AICA** | **stub (F3)** | - |
| CRI DTX 0x90000200 (IOP<->EE data transfer; used by ADX/SFD streaming, create/destroy ch) | `dtx_rpc` hands out handles, no data | none | **stub (F3,F11)** | - |
| CRI ADX streaming via IOP, CRI SFD (Sofdec) | only ADXF file access + `dc_adx.c` test player | AICA PCM stream (F2) | partial | T:test_adx PCM == vgmstream (history; dc_adx.c is not linked, the test was removed 2026-12-13) |
| sceSd SPU2 ADPCM (VAG) voices / reverb / effects | none | none (AICA ADPCM + DSP exist) | **missing** | - |
| USB/keyboard/network/HDD/DVD-video IOP modules | `LoadModule` reports ok, no service | none | stub | - |

## 5. Runtime support (`dc_mips_rt.c`, `dc_ps2k_sys.c`)
| PS2 | DC | hardware | Status | Verify |
|---|---|---|---|---|
| MIPS `syscall`/mfc0 etc. in translated code | `mips_trap_insn` fatal, `ps2_syscall` | - | partial | - |
| Computed calls into PS2 code | `mips_resolve` (sorted `game_funcs`) | SH-4 | impl | R |
| Code ptrs in data (vtables) | `game_fnptr` patch at `dc_psmem_init` | - | impl | R |
| EE 9th+ stack args | `dc_mips_argsp` | - | partial (decomp-C callers with >8 args miss them) | - |
| MW destructors / `__register_global_object` | `dc_mips_rt.c` | - | impl; ~100 `D1Ev/D2Ev` wrapper still missing | - |
| 64-bit/128-bit EE regs, MMI (`pmfhl`, `mult1`, `madd`), `c1 0x...` COP1 specials | mips2c emit or `asm` fallback | SH-4 | partial (~1,714 asm fallbacks) | T:test_vu0_matrix |
| EE FPU non-IEEE (clamp, no NaN/inf, round-to-zero) | IEEE SH-4 | SH-4 FPU | known diff | - |

## 6. Unresolved symbols that trap (`build/game/report.txt`: 223 missing; `stubs.c` `trap()` -> "GAME: MISSING")
Report likely predates platform link: `dc_hw_*`, `dc_vu0_*`, `dc_trace*`, `mips_*`, `memcpy/memset/memmove/abort` are provided by platform/newlib (reported missing at gamelink stage only).
| Group | Symbols | Library / identification (disasm) | Status |
|---|---|---|---|
| C++ ABI | `_Znw..align_val_t`, `_ZdaPv(j)`, `_ZdlPvj`, `__cxa_atexit`, `__cxa_guard_acquire/release`, `__dso_handle`, `abort` | GCC runtime (decomp C) | src/platform/dc_cxxrt.c (guards: MWCC's plain flag; no libstdc++ exception runtime in the link) |
| libgcc | `__lshrdi3 __sdivsi3_i4i __udivsi3_i4i __unordsf2 __movmem_i4_even/odd` | SH-4 libgcc, provided at link | resolves at final link |
| C++ destructor wrappers | ~75 `_Z*D1Ev/D2Ev` (UnkVirt_*, W*Poly*, ...) + `CPathDatabaseWrapper_Construct`, `CSonicPathCamera_BuildMessageTable`, `hkpWorld_Construct2` | game code (MWCC dtor contract, `__mwdt__` wrappers in stubs.c) | missing: trap if object freed/constructed (Havok + camera = gameplay) |
| Game asm funcs, 0xD0000-0x65xxxx | ~120 `func_00xxxxxx` (e.g. 0x2A73E0, 0x53B310, 0x5AD148 ..., 0x63C2E0) | original game, `asm` fallback untranslated | missing: trap on first call |
| libm/stdio (SDK, 0x66xxxx-0x6Fxxxx) | `func_00679C78` (float->int, cvt.w.s round/clamp: **rintf/lrintf**), `func_00679458` (large frame 0x1B0, calls 0x67B090/0x67B1F0: **printf/vfprintf-class formatter**), `func_0067F0C0`, `func_00686250` (stdio FILE-style struct +0x54/+0x38 ops, calls 0x67CF88/0x67D150) | newlib stdio / libm | missing: map to newlib or translate |
| 64-bit math (libgcc) | `func_00686360`, `func_006C6BD8`, `func_006D33E0` (dsll32/dsra32/mult1/madd/pmfhl: **__muldi3/__divdi3/__moddi3** class) | EE libgcc | missing: map to SH-4 libgcc (add to sdk_map) |
| tiny SDK helpers | `func_0068DE90` (v-(v>>4)*6 = **sceCdCtoI/BCD->int**), `func_006FF170` (table flag test `*(a0+a1*40+0x24)&4`), `func_00663FE0` (u64 clock * 0x8CA0000 = timer bus-clock helper, calls 0x687780), `func_0069E6F0` (float/COP1 "c1 0x" math, calls 0x67AFC8/0x67B548), `func_008867F0` (data address, not code) | libkernel/libcdvd/libm | missing: trivial to add |

## 7. Not mapped at all (PS2 features game libs may reach, none seen as symbols but unmapped)
Sofdec/SFD (CRI Movie): no decoder, no DTX data path; Sound: all SPU2 voice/streaming; GS drawing; VU1; IPU; HDD/network/USB IOP modules; DVD-video drivers; SPR DMA (ch 8/9) transfers; PS2 memory-card icon/save UI (VMU icon not authored).

## Counts (rows above, approx.)
impl 38, partial 17, stub 21, missing 11. TEMP-STUB group with gameplay effect: sound RPC (F3), GS/VIF1/GIF consumers (F1), VU1 (F5), IPU (F11), timer IRQ (F9).

## Prioritised blockers boot -> render -> gameplay (historical 2026-12-07; items 1-3, 9-12 are done, see the status note above)
1. GS packet consumer -> PowerVR TA (GIF PRIM/XYZ/RGBAQ/ST/TEX0/ALPHA/ZBUF/CLAMP state machine, strips, textures from GS upload); nothing renders (F1).
2. VU1 microprogram handling (MPG/MSCAL/UNPACK): decide translate-at-build-time vs replace transform in a native PVR path (F5); required for geometry/skinning.
3. 16 MiB RAM budget: PS2 heap 22+ MB -> streaming/asset footprint plan (F7).
4. Missing `asm` game funcs (~120 traps) on the first-frame path: translate/run `closure_survey.py` for the boot->title closure.
5. C++ destructor wrappers (MWCC `__dt(this, flag)`) + `CPathDatabaseWrapper_Construct`/`CSonicPathCamera_BuildMessageTable`/Havok `hkpWorld_Construct2` (gameplay).
6. Timer interrupts (INTC 9-12) delivery and Timer COMP/overflow (F9): `0x6893E0` alarm handler and any timing logic.
7. libgcc/libm mappings: 64-bit mul/div (`0x686360 0x6C6BD8 0x6D33E0`), `rintf` 0x679C78, printf core 0x679458, stdio 0x686250/0x67F0C0 into `sdk_map.txt`.
8. C++ ABI shims: `__cxa_atexit`, `__cxa_guard_*`, `operator new/delete[]` variants, `abort`.
9. Sound: SNDF/SFSV/sdr -> AICA (voices, volume/pan/pitch, ADPCM bank upload, BGM stream); silent now (F3).
10. ADX BGM/voice hooked to game commands via DTX/SFSV (not only test player) with loop points (F2).
11. Movies: Sofdec SFD (MPEG-1 on SH-4 + DTX/ADX); no player or IPU path (F11).
12. VMU: done in tests (docs/VMU.md). Open: real game save size vs 200 blocks (7 incompressible slots = 278 blocks), deferred NOWAIT RPC patch applied (2026-12-13: the patch file is removed), pad rumble/pressure untested in game.
13. FILEIO 0x80000001 `default: not implemented` fnos and unknown RPC ids (bind polls forever): audit by running boot with log.
14. Decomp-C >8 arg callers lacking stack args (`dc_mips_argsp`), EE FPU clamp semantics (correctness).
15. Video mode: SetGsCrt/ResetGraph ignored; DC video set independent of game display config (pal/interlace, 4:3 vs 16:9).
