# SH-4 hot paths: profiler, measurements, optimisations

**Status (28 Dec 2026):** the port is considered finished at release 52676467f; later releases are bug fixes. The speed goal was not met in every stage: figures (console estimates) and open points are in HANDOFF.md.

*Note 2026-12-24: console estimates written as "x 1.14" below are low; the calibration factor is now x 1.22 (traces of `NOSTATS=1` builds, docs/HW_33MS_PLAN.md).*

All timings below are **flycast emulator numbers** (flycast-headless, `reicast_emulate_framebuffer=enabled`, 2026-12-08 runs used the since-removed RAM32 dev
mode; stock 16 MiB only now, `RAM32=1` is a hard error) unless marked otherwise. They rank CPU time; absolute frame times need physical-Dreamcast confirmation.

## Profiler (src/prof/, tools/prof/)
- `src/prof/dc_prof.c`: TMU1 underflow interrupt (KOS leaves TMU1 unused; registers programmed directly, no KOS timer
  API) at 997 Hz, priority 15. The ISR stores the
  interrupted context's PC, the (PC, PR) pair and the KOS thread id into fixed open-addressing tables (16384 entries
  each, 24 probes; overflow counted as `dropped`). A priority-1 thread prints and clears the tables every
  `period` ms (a *window*); the dump raises the SCIF to 1.5625 Mbaud (flycast models the baud rate: 115200 costs
  ~85 us per byte of output) and pauses sampling, so dump time belongs to no window. Measured overhead (build-sh4/selftest/ovh.c, emulator):
  2.2 us per sample including KOS interrupt entry/exit = 0.22 % at 997 Hz, 1.1 % at 4999 Hz.
- Watchdog timer: rejected, flycast never raises its interval interrupt (self-test: 0 samples).
- Blind spots: code running with IMASK 15 (irq_disable) or inside other ISRs is attributed to the first instruction
  after the unmask / to the interrupted code.
- `tools/prof/inject.py IN.elf OUT.elf [--hz N] [--period MS]`: adds the profiler to an already linked game ELF (no
  relink, no source change): links dc_prof.c into the alignment gap between `__bss_start` and `.bss`, patches
  arch_main's literal pool (&main -> dc_prof_main, `__bss_start` -> end of the blob). Then `tools/make_gdi.py` (only
  1ST_READ.BIN is rewritten) and run_flycast. Use `--period 2000` when the run ends abruptly (the window in progress
  is lost).
- `tools/prof/symbolize.py SERIAL ELF [--map MAP] [--windows a-b] [--per-window] [--demangle] [--csv]`: self time and
  code size per function (exact PC -> enclosing ELF symbol), class from the link map object path, or without a map
  from DWARF aranges (platform/KOS/newlib/VU carry debug info) + libgcc.a's symbol list + the mips2c file names
  (build/game/mips2c and build/game/bin2asm/asm); game code with no debug info and no translation = decomp.
  sqcheck, idle and profiler are excluded from the ranking. PS2 address from func_ name / config/symbols.txt.
  Callers from PR (exact for leaf functions).
- `tools/prof/codesize.py ELF [--top N]`: .text by class and the largest functions.
- `tools/prof/link_game.sh`: copies the lead's compiled objects (build/ read only) into build-sh4/snap, links them
  with the profiler (constructor start) mirroring the Makefile link line plus `-Wl,-Map`, packages build-sh4/gdi.
- Self-test (`build-sh4/selftest/proftest.c`, 4.5 s): spin_a / spin_b split 2289 / 754 samples (loop work 3:1),
  leaf spin_c attributed 100 % to its caller via PR, 997 Hz measured, 0 dropped.
- Integration into the main build: `src/prof/integration.patch` (`make PROF=1 [PROF_FRAMES=N | PROF_PERIOD=ms]`;
  also part of build-sh4/perf/b19/b19_platform.patch).
- Frame windows (2026-12-08): `inject.py --frames N` / `PROF_FRAMES=N` dump a window every N rendered frames (KOS
  pvr_get_stats frame_count = completed on-screen renders), or after PROF_PERIOD ms when fewer frames came (static
  screens). Each window ends with `PROF F <frames> <vblanks>`; symbolize.py prints ms/frame per function and class
  (classes: mips2c, decomp, sdk = src/game/sdk_map.txt aliases, platform, kos, libgcc, libc = newlib incl. its SH
  assembly string routines, stubs, idle). `--fields A-B [--vbl-offset N]` keeps the windows inside harness fields
  A..B (running vblank sum). `tools/prof/framestat.py RUN_DIR...`: ms per changed picture per pad-script phase
  (frames.csv + input.log marks), runs side by side, for before/after numbers without the profiler.
- Idle attribution (2026-12-13): at every sample in the KOS idle thread the profiler records each blocked EE / IOP
  kthread ([kernel] = EE main, "ps2", "iop*") with its genwait message, its EE state (dc_ps2k_prof_ee: id, status,
  sema id, native wait / io / token) and up to 10 return addresses scanned from its stack (resident .text words after a
  call instruction, plus .cold addresses: a page-in in progress shows the faulting function). `PROF IN` / `PROF I`
  lines; `tools/prof/idlewhy.py SERIAL ELF --fields A-B`: per thread the share of idle samples in each blocking call
  chain, and the .cold pages / functions on blocked stacks.
- [kernel] thread profile (2026-12-13): `PROF K pc n` = the samples of each PC taken in tid 1 (the thread that ran
  main() = EE thread 1, the game's main loop; not KOS internals). `tools/prof/kthread.py SERIAL > OUT` turns them into
  the P records of a copy, then symbolize.py OUT ELF gives the main thread's functions / classes. Interrupt handlers
  are never sampled: KOS does not nest interrupts, so a tick inside a handler or a masked section is taken at the next
  unmasked instruction and charged there (b52 DR: samples arrive at the full 997 Hz, so no handler or masked stretch
  swallows a whole tick period; their time shows up at the code that unmasks, e.g. after a context switch).
- CRI lock syscalls as one call (2026-12-13, integration9). b54 title window: the five CRI fast entry points 2351
  samples (2.9 % of busy; dc_ps2k_ee_change_prio alone 1136, 94 % of its samples at the irq_restore after the masked
  part), plus the four wrappers 908. dc_ps2k_ee_cri_lock / _unlock now make each nest-0 sequence (lock: GetThreadId,
  ChangeThreadPriority, the two stores, ReferThreadStatus, ResumeThread; unlock: ReferThreadStatus, SuspendThread,
  GetThreadId, ChangeThreadPriority) in one masked step through the same fast-path cores (fc_prio / fc_suspend /
  fc_resume), and stop at the first call that needs dc_ps2k_thread_call (the caller makes the rest). Exactness:
  test_ps2k_fastcalls.sh pseudo-calls 0xC0 / 0xC1 against all-general-path sequences (+2 mutants),
  test_cri_adxlock.sh second pass (no perturbation, random stop point; +1 mutant).
- The DR audio hot list in the b54 gate (memcpy 12 %, aica_sd_voice_trans 11.8 % of busy) was the b54 SE bank reload
  loop (sysmem at 0x7C000000, reverted in b56: 837 reloads of bank bbac3d3e), not gameplay. Healthy title window:
  sndfi_call 1.0 %, IMP_sifman_7 0.9 %, dc_rna_setdma 0.4 %, voice_trans ~0. integration9 also: voice_trans copies a
  block's 14 code bytes inline (7 halfwords, 2-byte aligned source; else memcpy) and sif_copy compares two 32-byte
  groups an iteration (~45 -> ~41 SH-4 instructions a group; the compare cannot go below 2 loads + 1 xor a word
  exactly). Identity: tests/aica/host_eq.sh OLD NEW (sound-RAM write stream of VoiceTrans, EE mirror after every
  status copy; +1 mutant each).
- EE scheduler in Dragon Road (b55 gate, bench fields 8704-10504, windows 14+15, 16 s, 9775 busy samples; integration10).
  Bucket 11.0 % of busy: CRI fast entries 592 (change_prio 241, resume 124, refer 95, suspend 77, get_tid 55) + CRI
  wrappers ~250, KOS switch resumes (sem_wait_timed sem.c:80, the unmask after a context switch) 113, thread_slow 165.
  ps2k counters, per 10 s: ~260k fast calls, ~1.75k handoffs (= 3 EE switches a vblank: holder -> CRI server 3 -> 4 ->
  holder; ~2 frames a second here, so ~90 a frame), SleepThread / iWakeupThread ~1.18k each. Window 15 alone: 6291
  ChangeThreadPriority + 3145 ResumeThread general-path calls: while an EE thread waited for a KOS mutex (pager:
  idlewhy "ee4 READY native-wait mutex"), calm() failed for every CRI lock / unlock call, each then ran sched_locked +
  pick_slow (thread_slow 138 samples in window 15 against 27 in window 14; the samples at its two irq_restore points,
  lines 599 / 645 in b55, are those passes). integration10: the CRI fast paths and the general path's keep tests hold
  under mutex waits too (mw_keep / mw_resume: waiters are READY, so outranked() sees their priorities; inherited keys
  are never below them). Exactness: test_ps2k_fastcalls.sh with native mutex waits (pseudo-calls 0xC2 / 0xC3) and
  BASE_SRC = the previous file's general path, 2 new mutants. Switch count: per vblank wake the INTC dispatcher costs 2
  of the 5 KOS switches (holder -> dispatcher -> holder, which then hands the token on); KOS switch resumes total ~7
  ms/s here, so running EE handlers in the holder's context would save at most ~3 ms/s (0.3 %): not done.
- Lazy CRI ADXPS2 lock (integration11). A nest-0 lock whose calls would all be fast only records its changes (holder
  priority + sequence, server resume) in `lz`; the matching unlock (same holder and server) then makes just the net
  change of both sequences -- the sequence numbers the eager calls take, in their order, the holder's final priority,
  the server suspend when it was not the lock's -- with its own fast-path tests evaluated on the state the lock would
  have left. Anything else applies the record first: every masked section of dc_ps2k_thread.c opens with ee_lock(),
  the unmasked readers (dc_ps2k_thread's read-only path, ReferThreadStatus, the state report) call LZ(), so syscalls,
  interrupt-side i-calls, the INTC dispatcher's calls, native / mutex waits, I/O brackets and the async preemption all
  see the eager state. Not applied for: dc_ps2k_prof_ee (profiler thread labels: a pending lock's server may show
  SUSPEND for the window). The ps2k line shows "lazy CRI cancelled/recorded". Exactness: test_ps2k_fastcalls.sh,
  seeds >= 100 a CRI-like world (lock / unlock pairs with sleep / wakeup / semaphore / status / priority / mutex-wait
  calls from holder, foreign and interrupt contexts inside the windows; B's state printed as the game would see it,
  the pending lock applied on a copy), against the eager module's general path; 5 lazy mutants (no server resume on
  apply, dispatcher without LZ, no lock sequence number on cancel, cancel without the priority test, masked sections
  not applying).
- IOP side (integration12; g55 DR: about 3.8 % of busy samples). Most of it is the original SNDFI driver running at its
  own timer rate: the status-block rebuild (F_0a8c8) and its SIF copy at 100 Hz, and the handler at 200 Hz. Per-vblank
  batching would move SE key-on and envelope steps, so it is not done. Two exact cuts:
  1. Tick duty (src/aica/iop_env.c). The sound thread waiting in SleepThread / DelayThread runs the due timer ticks
     itself, at the timer's KOS priority. That is one KOS thread switch fewer per tick, and no semaphore wakeup. The
     iop-timer thread only runs ticks while no IOP thread holds the duty. Checked by tests/aica/host_iop_tick.c (POSIX
     threads; base and new must pass; 4 mutants must fail).
  2. DTX reply clear (src/platform/dc_rna.c). Only the part that can be non-zero is cleared: the last reply's entries
     and the EE packet's count + entries. The EE send callbacks 0x6C4380 / 0x6BF8B8 write nothing else. Before, all
     0x840 bytes were cleared per packet. Checked by tests/aica/host_dtx_eq.c (byte-identical work area; 2 mutants).
- Serial rate switch (fixed 2026-12-08): writing SCBRR2 while another thread's byte was in flight wedged flycast's
  SCIF for the rest of the run (b17: no serial output after the dump preempted a GS-PVR report mid-line; the game
  ran on). The dump now drains the FIFO, waits for TEND and changes the rate with TE/RE off (KOS scif_init order).
  Verified on b18: 10 windows of 60 frames, serial alive to the end of the run (build-sh4/prof/b18/run_prof).
- inject.py gap: b19 leaves 2944 bytes between `__bss_start` and .bss; the thread table is malloc'd at start like
  the PC tables (blob 3144 -> 2780 bytes).
- inject.py end mode (2026-12-09, the gap is a link-layout accident and shrinks as builds grow): when the blob does
  not fit the gap (or `INJECT_AT_END=1`), `.prof` is placed after `end` (32-aligned) and KOS mm_init's literal for
  the heap start is moved past it (GCC folds `end` as `end+3`, then `& ~3`: the patch keeps the +3; exactly one
  pool word must match). The heap starts ~3 KB later, nothing else moves. Verified on b21 (`.prof`
  8c3f17a0-8c3f2298, mm_init 8c3f17a3 -> 8c3f22a3): title_bgm.pad run PASS, 35 windows dumped
  (build-sh4/prof/b21/run_title).
- Overhead in game frame time (b18, autoload.pad, AUTO_LOAD span 1950 fields, framestat ms per changed picture;
  flycast is deterministic: two base runs give identical 591 frames): base 55.0, sampler without dumps (`--period
  600000`) 54.9 (ISR cost below measurement), sampler + 60-frame dumps 64.2 ms. Each dump is ~27 KB (~1900 PC
  entries) and stalls the game ~0.18 s; the windows exclude the dump, so in-window per-function numbers are not
  affected, but wall-clock before/after comparisons must use builds without the profiler.
- `tools/prof/relink.sh snap DIR` / `link DIR OUT.elf [OVERRIDE_DIR]`: relinks a snapshot of the lead's objects with
  replaced platform objects (link line from the Makefile itself, printed in a scratch copy); OUT.cold = COLD.BIN.

## Measurements (flycast, 997 Hz; RAM32 dev mode at the time, now removed: stock 16 MiB only)
### Boot to TEMP heap exhaustion, build-snap 93fa61db (build-sh4/run_snap2, 2 s windows 0-4, 9.8 s)
22 % idle. Non-idle 7635 samples: platform 30 %, libgcc 27 %, kos 17 %, decomp 17 %, mips2c 8 %.
| % non-idle | function | class | bytes | note |
|---|---|---|---|---|
| 23.9 | __udivsi3_i4i | libgcc | 208 | all from view_convert |
| 16.3 | view_convert | platform | 3488 | GS upload -> PVR texture conversion (dc_gs_pvr.c) |
| 14.1 | scif_write | kos | 108 | serial logging at 115200 baud, + scif_flush 2.3 % |
| 5.4 | dc_stack_check | platform | 312 | guard scan of every stack on each ps2_syscall (diagnostic) |
| 4.6 | codes | platform | 1530 | dc_inflate (AFS entry decompression) |
| 3.4 | __sdivsi3_i4i | libgcc | 852 | all from view_convert |
| 2.8 | func_0014A580 | decomp | 408 | Squirrel (string table) |
| 1.2 | SQVM_Execute | mips2c | 88396 | Squirrel VM |
view_convert and its divisions = 43.7 %; per source line: map4() (PSMT4 swizzle: pn / pv, pn % pv), index_at's
`% U->bytes`, the `x / mn + y / mn` block offset. Diagnostics (serial + stack check) = 21.8 %.

### Startup wait loop, build before the GD-ROM fix (build-sh4/run_cur, 84.9 s, 71 % idle; not representative)
Non-idle 24522: scif_write 12.0 %, fp-bit unpack_d 10.1 %, __udiv_qrnnd_16 8.0 % + __udivdi3 5.7 % (callers
dc_GetTimerSystemTime / dc_TimerBusClock2USec), pack_d 5.4 %, func_000D4810 3.5 %, _fpadd_parts 3.4 %, __floatsidf
2.7 %, __floatdidf 2.2 %, _fpmul_parts 2.1 %, dc_GetTimerSystemTime 2.0 %, func_000D0D10 2.0 %. The loop computes with
the translated soft-float library, whose results are wrong under the current ABI (src/prof/patches/softfp_abi.md).

### SQCHECK snapshot (build-snap of 2026-12-07, 63.6 s): dc_sqcheck 76-90 % of samples; of the rest scif_write+flush
30-53 %, then dc_inflate, dc_stack_check, VIF unpack, Squirrel VM.

### b17 AUTO_LOAD (mode 0x12 before the no-card dialog; build-sh4/prof/b17, windows 2-6 = fields ~670-1650)
300 frames in 15.3 s: 50.8 ms/frame (3.22 vblanks), 49.2 ms/frame non-idle (CPU-bound). By class (ms/frame):
platform 25.7, kos 9.7, mips2c 6.7, decomp 3.6, libc 2.7, idle 1.6, sdk 0.35, stubs 0.29, libgcc 0.2.
| ms/f | function | class | note |
|---|---|---|---|
| 12.24 (+0.63 chk_lo, 0.30 dc_stack_quick) | dc_stack_check | platform | 64 guard words x every stack on each EE syscall / sceSifCallRpc / sbrk (dev diagnostic) |
| 7.52 (+0.71 scif_flush) | scif_write | kos | polled 115200-baud console: GS-DISP per-flip lines, WD per second, GS-PVR every 120 frames (~15.5 KB / 10 s) |
| 2.50, 1.64, 0.84, 0.76 | dc_gs_gif_stream, gs_write, pf_3_2_1_0_1_4_2, vif_stream | platform | GS/VIF emulation |
| 2.12 | memcpy | libc | half from IMP_sifman_7 (SIF DMA) |
| 1.32, 0.96 | dc_ps2k_thread, mips_resolve | platform | |
| 0.92, 0.81, 0.32 | func_0034D150, func_00525A30, func_00525760 | mips2c | |
| 0.29 | dc_ee_divf (out of line) | mips2c | 215 out-of-line copies of the prelude's EE division helpers in b17 |
Debug output + stack checks = ~22 ms of the 50.8 ms frame; game code (mips2c + decomp + sdk + stubs + libgcc) ~11.
Fixes: build-sh4/perf/b19/b19_platform.patch (stack checks round robin + compiled out of RELEASE, serial volume),
build-sh4/perf/eeinline/eeinline.patch (always_inline EE helpers).

### b19 attract (dummy SEGA logo movie) and title (build-sh4/prof/b19, tests/aica/title_bgm.pad, 120-frame windows)
b19 = b18 + b19_platform + eeinline, built with ADXFTRACE=1. Tables: build-sh4/prof/b19/{attract2_w9-11,title_w13-20,all_w1-22}.txt.
- Attract after AUTO_LOAD (w9-11): 20.5 ms/frame (1.46 vblanks), 31 % idle. check_one (stack guard, dev only) 3.54
  ms/f + dc_stack_check/chk_lo/dc_stack_quick 0.74; dc_ps2k_thread 1.31 (time under irq_disable in the EE scheduler
  emulation, attributed to the irq_restore lines 272/331: ChangeThreadPriority 0x29, ReferThreadStatus 0x30,
  Suspend/ResumeThread 0x37/0x39, GetThreadId 0x2F from the movie / CRI threads); mips_resolve 0.55.
- Title (w13-20): 28.8 ms/frame (1.98 vblanks), 5 % idle. platform 19.5 ms/f, mips2c 2.2, kos 2.1, decomp 1.6,
  libc 1.2, sdk 0.45. gs_write 7.69 ms/f, of which 6.8 in the DT-view scan per IMAGE upload (gs_pvr.c:492, `for k <
  nviews`, 80-byte stride over up to 384 views); upl_release 2.91 (its own scan of all views, gs_pvr.c:273);
  dc_gs_gif_stream 1.86; view_get 1.46. Uploads: 139170 (2.8 GB) by the end of the run.
- Whole run w1-22: 34.0 ms/frame; game code (mips2c 4.50 + decomp 2.69 + sdk 0.39 + stubs 0.14 + libgcc 0.16)
  7.9 ms/f; largest translated functions func_0034D150 0.94 (bzero, b20), func_00525A30 0.58, func_00525760 0.31.

## Optimisations (all bit-exact; emulator timings)
| change | where | check | gain |
|---|---|---|---|
| view_convert strength reduction (history: patch applied; dc_gs_pvr.c deleted 2026-12-21, bench removed 2026-12-13) | src/prof/patches/dc_gs_pvr_view_convert.patch | tests/asm_c/sh4_bench_view_convert.sh: 335 conversions (all PSM paths, 8..512 sizes), VRAM checksums identical | total 7119 -> 3918 ms (1.82x); PSMT4-swizzled 2.56x, PSMT8-swizzled 2.40x, CT32 1.70x, CT16 1.52x |
| timer without 64-bit division | src/prof/patches/dc_ps2timer.patch | tests/asm_c/test_ps2timer.c: 40.2 M cases, 0 mismatches | removes __udivdi3 (13.7 % of busy in the wait loop) |
| soft-float: all 10 fp-bit entry points | src/game/asm_c/softfp_*.cpp (ASM_C=1; moved for b6) | prototypes = merged-tree mips2c (fret.txt, native_ret64); host 24.6 M comparisons 0 mismatches under RN and RZ; SH-4 3584 ops 0 mismatches (game FPSCR RZ+DN) | add 2.7x, sub 2.5x, mul 2.5x, div 5.8x, cmp 1.8x, floatsidf 4.9x, fixdfsi 1.7x, truncdfsf2 3.1x, extendsfdf2 3.7x, floatdidf 5.5x; real callers 1.6-2.5x |
| mips2c TRACE=0 + selective dc_mips_argsp | src/prof/patches/mips2c_trace_argsp.patch | tests/asm_c/run_argsp.sh (arg 9 at incoming +0, negative control, callee guard) | translated fp-bit 4-16 % faster; sample .text -8.63 % |
| mips2c 32-bit register images (i25) | tools/mips2c.py `dc_sx`: a register sign-extended after EVERY write and at entry (sx_states, with entry-valued restores and the dsll32 / dsra32 pair as one sign extension) is stored as u32 and read sign-extended | test_rules sx32; run_m2cdiff b132 vs i25: hot top-60 (g97) 158 seeds, 3655 byte-exact runs; csz sample 100 seeds, 21335 byte-exact runs in 303 functions, 0 mismatches | .text hot top-60 -1.60 % (115239 -> 113391 B), sample -0.50 % (82835 -> 82419 B); 81 % of the used registers of the hot set qualify; the rest hold ld / lq / zero-extended values |
-O2 instead of -Os for translated code = +11 % time on the soft-float bench, so keep -Os.

## Code size (build-snap 93fa61db, tools/prof/codesize.py)
.text 12.21 MiB: mips2c 7.87 MiB (64.5 %, 12326 functions, avg 669 B), vu 2.50 MiB (249, avg 10.5 KB), decomp 1.41 MiB
(15444, avg 95 B), stubs 0.12, platform 0.10, kos 0.10, libc 0.08, libgcc 0.02. Largest: func_0024D370 232 KB,
SQVM_Execute 88 KB, func_00685300 79 KB, func_005AAB38 69 KB (all mips2c). Hot functions are small (view_convert
3.5 KB, fp-bit parts 112-628 B) except SQVM_Execute.
mips2c output patterns (tools/prof/csz_sample.sh, 308 units = every 40th of build/game/mips2c, gamelink flags,
155,931 B): no dc_trace prologue store -6.39 %, no dc_mips_argsp stores -6.70 %, both -13.11 % (~1.03 MiB of the
7.87 MiB). Implemented (mips2c_trace_argsp.patch, re-translated sample tools/prof/csz_m2c.sh, 158,903 B): TRACE=0
-6.21 %, ARGSP=sel -2.32 % (link-aware: decomp C/C++ callees still publish), both -8.63 % (~0.68 MiB). VU1 at -Os instead of -O2: vu1_gen_03 -18.3 % (speed unmeasured). Proposals: src/prof/patches/mips2c_codesize.md.

Round 3 (sample re-translated with masks argmask_b6_eff, TRACE=1 ARGSP=sel: 155,067 B; details and attribution
table in src/prof/patches/mips2c_codesize.md). Largest construct: the universal 8+8 argument list at full-arity
call sites, up to 33.7 % of a 77-unit subset (floats alone 20.8 %); 35,120 of the build's 77,852 direct call sites.
| patch | sample .text | of 7.87 MiB |
|---|---|---|
| mips2c_cmp32.patch: 32-bit compares on proven sign-extended registers | -5,384 B (-3.47 %) | ~0.27 MiB |
| argmask_proto.patch (gamelink): native-prototype masks for decomp callees + SDK alias rows | -5,000 B (-3.22 %) | ~0.25 MiB |
| mips2c_named.patch: symbols.txt names take their address's row | -1,004 B (-0.65 %) | ~0.05 MiB (build has ~1.8x the sample's named-site density) |
| all three stacked | -11,380 B (-7.34 %) | ~0.58 MiB |
Proofs: test_rules sections 11-13 (argsp_native + all three stacked: 80 ok, 0 failures); SH-4 ABI prefix property
(tests/asm_c/abi_prefix_check.py: 481 prototypes, 3,966 parameters); byte-exact host differential harness
(tests/asm_c/run_m2cdiff.sh, 300 random states per function, sample translated by reference vs patched mips2c):
self-control 167 fns 0 mismatches; cmp32 167 fns 0 (29,550 runs compared byte-exact); named 17 fns 0 (2,603);
proto 52 fns 0 (9,481); all three 177 fns 0 (32,119); negative controls zext 27 and protoneg 1,316 mismatches
(FAIL as required). 68 / 65 runs of func_004D6FE0 where only the reference faults reading the null page (a load
the narrowing made dead) are counted apart (mips2c_codesize.md). run_softfp.sh (cmp32, all three): 24.6 M
comparisons, RN and RZ, 0 mismatches; run_argsp.sh PASS (cmp32, named, all three); run_argsp_native.sh PASS.

Round 4 (indirect-call target sets; src/prof/patches/mips2c_codesize.md "Round 4"): target sets alone narrow
nothing. Every vtable-slot union and the callback union is FULL: union members really read t3/f19, overlay code
reaches the full row, and variadic spills count as reads. argmask_clobber.patch (in the tree since 1ffa222b) closes
two soundness gaps the FULL unions hid: MI secondary vtables, and the 11 MWo3 overlays as code (43 of 56 slots hold
overlay methods). Default mode: 29 rows wider, 0 narrower. It also adds two opt-ins:
- ARGMASK_CLOBBER=1: MIPS caller-saved convention, semantic delta documented; lead decision.
- ARGMASK_FIXED: natively linked functions read only their prototype row; exact.
Measured against the b6 baseline masks (308-unit sample, 143,687 B), with argmask_tail.patch (rows for the 59 `j`
targets outside funcaddrs, which bin2asm translates as functions; exact):
- FIXED: 7,602 of 35,868 direct 8+8 sites narrowed; sample -2,076 B (-1.44 %), about -0.10 MiB of the translated
  text. m2cdiff 14,700 runs, 0 mismatches.
- CLOBBER + FIXED: 9,577 sites; -8,216 B (-5.71 %), about -0.42 MiB. m2cdiff with S1 poison 27,300 runs, 0
  mismatches; without poison 3 functions differ (the semantic delta).
- Negative control FAIL as required (3,369). Indirect (jalr) sites stay 8+8: per-site receiver classes would be
  needed.

## Patches / proposals (applied or dropped; the patch files are in git history)
- softfp_abi.md: P0 correctness, translated soft-float loses the high word of every double (fixed by the lead for b5;
  b5 follow-up section: prototypes, RZ, SH-4 numbers, move conditions).
- float_return.patch + argmask_struct_spill.patch (float_return.md): P0, f0 returns of binary-translated functions
  dropped; make_dp's 64-bit fraction truncated (original __extendsfdf2 wrong for nonzero floats).
- mips2c_trace_argsp.patch, argmask_struct_spill.patch: applied for b6. float_return.patch and softfp_asm_c.patch
  are superseded by ret_abi.patch (fret.txt, native_ret64).
- argsp_native.patch (on the merged tree): also skip dc_mips_argsp before decomp C/C++ callees (71 % of stores
  instead of 28 %, sample .text -4.37 % instead of -2.32 %). Proof: tools/prof/argsp_readers.py. Test:
  tests/asm_c/run_argsp_native.sh.
- dc_gs_pvr_view_convert.patch (history, applied; dc_gs_pvr.c deleted), dc_ps2timer.patch: exact hot-path fixes (tables above).
- diagnostics.md: serial logging 16.4 % and per-syscall stack check 5.4 % of the boot window.
- mips2c_codesize.md: code-size wins.
- argmask_clobber.patch (argmask + test_rules section 14; applied as 1ffa222b): overlay / secondary-vtable soundness,
  ARGMASK_CLOBBER and ARGMASK_FIXED opt-ins (round 4 above).
- argmask_tail.patch (argmask + test_rules section 14, against the tree after 1ffa222b): rows for tail-call
  entries; exact. With FIXED it is what makes the FIXED proof pass (round 4).
- argmask_w2k.patch (argmask + test_rules section 14 mode L; P0 correctness, main-path blocker after b16): argmask's
  64-bit v0 / 64-bit argument scans stopped at +0x800 from the entry, so newlib _strtod_r (0x6821A8) never marked
  ratio() 0x6802B8 (read at +0x950) or __fixdfdi 0x686618 (+0xAB0) as 64-bit returns; the translated ratio returned
  the low word and strtod("32.73333") looped forever in its correction loop (MAttract subtitle times, AFS 2265).
  Whole extent (<= 0x10000): +3 'w' functions (2 translated; 0x1F5230 is linked natively, flag dropped), 0 changes
  in 64-bit arguments. tests/asm_c/run_strtod_host.sh (original strtod closure translated and run on the host): b16
  masks 19 of 98 subtitle numbers hang, patched 98/98 bit-exact.
- mips2c_cmp32.patch, mips2c_named.patch (mips2c, each against the tree), argmask_proto.patch (gamelink + test_rules,
  stacked on argsp_native.patch; all four rebased on the tree of 2026-12-08 06:57; plain-tree variant
  build-sh4/tp/proto7/argmask_proto_tree.patch): round 3 code size, table above. mips2c_sxhi.patch dropped (+12 B).

- b19_platform.patch (build-sh4/perf/b19; platform files dc_stackguard.c/.h, dc_mips_rt.c, dc_ps2kernel.c,
  dc_ps2libc.c, dc_sifrpc.c, src/pvr/gs_pvr.c, Makefile): (1) hot-path stack checks round robin, DC_STACK_RR = 2
  stacks per call (watchdog and the computed-call check keep the all-stacks scan, dc_stack_check_all), all hot-path
  calls compiled out of RELEASE builds; tests/asm_c/test_stackguard.sh (the real file on the host, 30 stacks, every
  breach position: original detects at call 1, 3766 ns/call; patched within 15 calls (bound 15), 505 ns/call;
  non-advancing mutant FAILs). (2) serial volume: GS-DISP display log off unless `make GSDISP=N`; GS-PVR report at
  most once per 10 s (any caller); watchdog's periodic lines every 10 s (one-shot hang dumps at 5/6/20/21 s kept).
  (3) `make PROF=1` wiring (= src/prof/integration.patch). Perf runs: build without ADXFTRACE.
- eeinline.patch (build-sh4/perf/eeinline; tools/mips2c.py prelude): always_inline on dc_ee_f/u/sat/divf/rsqrtf.
  At gamelink's -Os GCC kept 215 out-of-line copies of dc_ee_divf/rsqrtf (b17, b18: a call + PR save per float
  divide). Size with gamelink's exact compile (sh-elf-g++, FLAGS + M2C_FLAGS, b18 flags) of the 178 units whose
  reference translation reproduces b18's object byte for byte: .text 250582 -> 259910 B (+9328 B, +3.7 %), copies in
  them 61 -> 0. csz: 308 units differ only in the 14 prelude lines. m2cdiff 308 functions x 200 seeds: 0
  mismatches (applied for b19).
- bzero.patch (build-sh4/perf/bzero; tools/mips2c.py `bzero_loop`, MIPS2C_BZERO=0 disables): MWCC's inline byte
  clear `L: sb zero,0(P); addiu C,C,-1; addiu P,P,1; bnez C,L; nop` -> `if ((u32)C && no wrap) { memset(P, 0,
  (u32)C); P = sext32(P + C); C = 0; goto L_bz; }` before the unchanged loop (fallback for C = 0 / address wrap).
  112 loops in 88 units. Hot: func_0034D150 (b18 AUTO_LOAD 1.18 ms/frame, mips2c #1) spends 59 % of its samples in
  two such loops (80 and 48 bytes per call). Size (exact gamelink compile, 84 units): .text 181826 -> 185990 B
  (+4164 B, +2.3 %). m2cdiff 78 functions x 300 seeds: 0 mismatches; control with memset length n-1 FAILs (492
  mismatches in 13 functions incl. func_0034D150: the random states reach the fast path there). A control with P off
  by one passes: P is dead after these loops, so it is not a valid control.
- rmemo.patch (build-sh4/perf/rmemo; dc_mips_rt.c + new dc_resolve_memo.h): 512-slot direct-mapped memo in front
  of mips_resolve's lookup (body unchanged as resolve_slow). Stores only nonzero addresses whose answer is not
  dc_bad_call_stub; the store is an interrupt-masked key=0/fn/key step and the reader takes key/fn/key, so it is
  exact under preemption (the answer is a pure function of the address). tests/asm_c/test_resolve_memo.sh (the real
  header vs a bsearch model over b19's 24776 functions; 44876 fnptr words in PS2 and SH-4 form, 4M random mixed
  incl. bad/unlinked addresses, 2M hot-set queries): 6179042 queries, 0 mismatches; key-ignoring mutant FAILs.
  AUTO_LOAD (autoload.pad, fields 550-2500, windows 1-4; b19 and b19+memo relinked from build-aica/snap19, same
  injected profiler, COLD.BIN repacked per ELF): mips_resolve 0.70 -> 0.17 ms/frame (+ resolve_slow 0.00).
- sgown.patch (build-sh4/perf/sgown; dc_stackguard.c): dc_stack_check also checks the CALLING thread's own stack
  (found from sp; 8-entry cache keyed by the KOS thread, validated by the sp range test, so stale entries after
  unregister/re-register only cost the scan) on every call, then DC_STACK_RR = 2 round robin as before; the watchdog
  and the computed-call check keep dc_stack_check_all. Guard test is a branch-free XOR-OR over the 64 guard words
  (8 per step, tail loop for stacks shorter than the guard) before the unchanged reporting loop.
  tests/asm_c/test_stackguard.sh (extended): 30 stacks (one shorter than the guard), every guard word, sp outside
  all stacks / in another stack / in the breached stack (with colliding and stale cache entries) / after slot
  shuffles: 9480 cases; own stack at call 1, others within 15 calls (bound 15, unchanged), all-stacks first call,
  clean 2e6 calls never reported. Mutants FAIL: one XOR term dropped, tail one word short, own check off.
  SH-4 inner loop 9 -> ~3.3 instructions per guard word. AUTO_LOAD (as rmemo, b19+memo vs b19+memo+sgown):
  check_one + dc_stack_check + chk_lo 1.89 -> 1.78 ms/frame while checking 3 stacks per call instead of 2.
- tools/prof/relink.sh: link line from the snapshot's own Makefile (saved by `snap`; RELINK_MAKEFILE for older
  snapshots, e.g. `git show 124303b0:ports/dreamcast/Makefile` for snap19), and every input checked before linking
  (the tree's Makefile gained build/vmu/vmuicon_gen.o after snap19: ld failed after an 18-minute lock wait).
- Serial wedge (profiler runs; b19 title w23, sgown first AUTO_LOAD run w0): KOS scif_flush clears TEND, then waits
  for it. If the writer is preempted after its last byte for longer than the FIFO drain time, TEND is set during the
  preemption and then cleared with the transmitter idle; it is never set again, the wait times out and scif_write/
  scif_flush set serial_enabled = 0 for the rest of the run (game keeps running, no serial). The dump's fast rate
  (6.4 us per byte, ~100 us per FIFO) makes the window ~14x more likely than at 115200 (seen: an ADXF trace line
  written mid-dump was the last output). Not a rate-switch problem; scif_rate's masking does not cover it. Fix
  belongs in the console writer, not in the profiler. A rerun with frame-only windows (--period 60000) did not wedge.
  Fixed by src/platform/dc_dbgio.c (dbgio device "dc_scif", selected first in main by
  tools/audit/patches/dc_dbgio.patch): a byte is queued only while the TX FIFO count < 16 and TEND is cleared in the
  same irq-masked step right after it (its own completion sets TEND again, so TEND is never cleared with the
  transmitter idle); flush waits for FIFO count 0 + TEND and clears nothing; a timeout drops that one call and never
  disables the console. Semantics confirmed against flycast's SCIF (~/src/flycast core/hw/sh4/modules/serial.cpp:
  TEND set only by txDone with the FIFO empty; a status write clears a flag only if the last read saw it set).
  tests/asm_c/dbgio/run.sh (flycast, FIFO harness): fast rate + 2 printf threads x 6000 lines + a TMU1 interrupt
  every 140-340 us busy 70-130 us: dc_scif delivers all 12000 lines intact and survives a flush with the transmitter
  idle; KOS scif (control) delivers the stress lines but its idle flush wedges the console (FAIL as required; the
  random preemption alone did not hit KOS's few-instruction window in flycast). In game: b19+memo+sgown+dc_dbgio
  with the wedging profiler config (--period 10000, window 0 closed by the period during AUTO_LOAD loading, as in
  run_ms_wedged): all 6 windows dumped, serial alive to the end (build-sh4/dbgio/run_game). Serial cost unchanged
  (put_byte 3.89 + flush 0.51 ms/f vs scif_write 3.74 + scif_flush 0.29, different window sets; TX-bound at 115200).
- ps2kt.patch (build-sh4/perf/ps2kt; dc_ps2k_thread.c): thr_hi = one past the highest thread slot ever allocated
  (set in CreateThread, never lowered) bounds the 64-slot scans of pick() (every scheduling point, under
  irq_disable), sema_wake_one, sema_waiters and RotateThreadReadyQueue. Exact: slots >= thr_hi were never used and
  every changed loop requires thr[i].used. tests/asm_c/test_ps2k_thread.sh (the file included in a host driver,
  stub KOS; random EE thread/sema syscalls from holder/foreign/interrupt contexts, live-thread cap 9..56 by seed;
  traces compared as streams): 6 seeds x 200k calls, return values and the full scheduler state identical after
  every call; mutant without the thr_hi update diverges at call 83. AUTO_LOAD (b19+memo+sgown+dc_dbgio vs + ps2kt,
  frame windows, fields 550-2500): dc_ps2k_thread 0.49 -> 0.35 ms/frame (295 -> 212 samples). The rest is time
  under irq_disable outside the scans (sem_signal, deferred interrupts land on irq_restore).
- EE scheduler "spin" (2026-12-13; dc_ps2k_thread.c, build-sched/): no busy-wait. Dragon Road makes ~26.6k EE thread
  syscalls/s, all from CRI ADXPS2 lock/unlock (func_006A4CF0 / func_006A4D78; per pair GetThreadId x2,
  ChangeThreadPriority x2, ReferThreadStatus x2, Suspend + ResumeThread; ~3.3k pairs/s, ~2/3 from EE thread 3, 1/3
  from thread 4, both woken once per vsync). Token switches only ~175/s, none from IRQ context, EE idle 0 ms in the
  run window; holders' paging / disc / mutex waits (~25 per 2 s, 0.2-0.6 s per s) block in KOS genwait with the token
  handed on, and KOS idle is 100 % arch_sleep (thd_schedule / thd_pass ~0 samples): nothing spins during them.
  The cost was per call, mostly irq-masked sched_locked0 + pick (b49: 630 of 1131 dc_ps2k_thread samples on the
  shared irq_restore tail). Fix (exact): pick() inline fast scan, slow mutex/mlost path split off; calm-holder
  shortcuts skip sched_locked when the holder raises its own priority, lowers it with no other selectable thread
  at or above the new priority, or resumes a thread that cannot outrank it; GetThreadId without holder();
  GetThreadId / ReferThreadStatus answered before the general path's frame when no zap / suspend / zombie /
  preemption is owed; thread syscalls dispatched before INTC (integration.patch, dc_ps2kernel.c). Checks:
  tests/asm_c/test_ps2k_thread.sh (stub updated to the current module) 6 seeds x 200k identical, all four mutants diverge;
  tests/audit/eesched/run.py 0 failures. DR run window (relink of b49p, Flycast, ~14.3 s of profile windows):
  dc_ps2k_thread + ps2_syscall + dc_ps2k_intc 1654 -> 972 samples (112 -> 68 ms/s; ps2[17] 15.7 -> 13.1 %,
  ps2[18] 6.0 -> 4.2 %), update p50 3820 -> 3670 ms, load 22.9 -> 22.1 s (build-sched/run_dr3). Open: the CRI
  callbacks also pay mips_resolve_w + mips_resolve (~15 ms/s, dc_mips_rt.c); what is left is ~2.5 us of call path
  per syscall. Per lock/unlock pair the CRI code makes 8 syscalls (func_006A4CF0 lock: GetThreadId,
  ChangeThreadPriority, ReferThreadStatus + ResumeThread of *0x784D78 via func_006A54E8; func_006A4D78 unlock:
  ReferThreadStatus + SuspendThread via func_006A5550, GetThreadId, ChangeThreadPriority): done natively, next entry.
- Native CRI ADXPS2 lock / unlock + DTX packet copy (2026-12-13; src/platform/cri_adxlock_dc.c, dc_ps2k_thread_call in
  dc_ps2k_thread.c, dc_rna.c; build-sched/integration2.patch = sdk_map lines + gamelink game_funcs hunk). The four CRI
  functions (0x6A4CF0 lock, 0x6A4D78 unlock, 0x6A54E8 / 0x6A5550 server resume / suspend) issue the same EE thread
  syscalls, in the same order, with the same read arguments and global reads/writes, straight into the scheduler
  (no syscall stubs, no ps2_syscall marshalling). Exactness: tests/asm_c/test_cri_adxlock.sh runs gamelink's mips2c
  translation and the native code side by side against one thread model whose syscalls change globals / thread
  states (other EE threads): 20000 scenarios x 40 ops, 582k syscalls, streams + returns + globals identical; two
  mutants (no nest reload, saved priority read early) detected. gamelink hunk: SDK aliases named by code get
  game_funcs rows (lock / unlock are reached only through code-built pointers at 0x8BC8C0 / 0x8BC8C8; without a row
  mips_resolve applied its return-address test to whatever precedes the native function). dc_rna.c: a DTX packet is
  copied only as far as its parsers read (count + n entries, same clamp) instead of 0x880 bytes, and the 0x840-byte
  reply area is zeroed with movca.l (no line fetch per write miss); output bytes unchanged. Each descriptor's ring
  lookup reads only live rings (bitmask kept with rmt[].used, same index order) instead of 32 entries 224 bytes apart
  (41 of the remaining 87 samples; not in the laptop numbers below). Laptop DR run window
  (relink of b49p, wrappers instead of sdk_map, vs run_dr3): lock path (syscall stubs + ps2_syscall + scheduler +
  CRI functions) 772 -> 553 samples (54.0 -> 38.1 ms/s), dc_rna_setdma + its memcpy / memset 295 -> 87 (20.6 -> 6.0
  ms/s); idle 49.3 -> 52.6 %, ps2[17] 13.1 -> 10.1 %; DR PASS; audio events = baseline (analyze_game_audio.py).
  Left: the scheduler calls themselves (dc_ps2k_thread + dc_ps2k_thread_call 391 samples, ~27 ms/s for ~26k
  calls/s); mips_resolve_w +
  mips_resolve ~15 ms/s for the CRI callback calls (func_006C4808 / 4868); the IOP-side SNDFI status DMA
  (IMP_sifman_7, iop_env.c: memcpy of 0x3080 bytes per tick to the EE) is the top memcpy caller (~25 ms/s).
  Batch 3 (integration3.patch): the CRI SJ lock / unlock wrappers 0x6C4808 / 0x6C4868 (the only callers of the lock
  callbacks, ~3.3k calls/s each) are native too (dc_cri_sj_lock / unlock: same reads, owner / nest updates, error
  report, callback arguments incl. the a2 = a0 copy; a callback slot holding the native lock / unlock is called
  directly, anything else takes the translated mips_resolve_w path), removing the per-call universal frame and the
  mips_resolve_w + mips_resolve lookup (~15 ms/s with the lock path above). test_cri_adxlock.sh covers both wrappers
  (third mutant: unlock passing a2). Dispatcher wake latency (dc_ps2k_intc.c intc_kick): a wake from interrupt
  context (vblank IRQ, IRQ-side raise / DMAC hooks) now switches to the INTC dispatcher at the interrupt's exit
  (thd_schedule(true), as dc_dma.c irq_done); before, the interrupted thread -- or KOS idle -- kept the CPU until the
  next 10 ms KOS tick, so vblank handlers (VSync semaphores, CRI server wakes) ran up to 10 ms (avg ~5) late.
  Batch 4 (integration4.patch): the five thread syscalls of the native lock go to dedicated scheduler entry points
  (dc_ps2k_ee_get_tid / refer / change_prio / suspend / resume): when nothing is owed and the call needs no scheduling
  pass (the cases thread_call already skips sched_locked for) the state change is one masked step without the
  argument block, dispatch and general-path frame; otherwise dc_ps2k_thread_call. tests/asm_c/test_ps2k_fastcalls.sh:
  the scheduler harness routed through both, 5 seeds x 200k calls identical, two mutants detected.
  Batch 5 (integration5.patch): selectable-thread bitmask (selm: used, RUN / READY, not nio), kept at every write of
  those fields; pick() and outranked() walk its set bits in ascending id order instead of scanning every slot (DR
  laptop profile: the unlock's priority-restore outranked() scan was the largest block inside thread_slow, 189 of its
  496 samples). The lock's ReferThreadStatus calls pass no buffer (status only: same word, 24 fewer stores per pair).
  Checks: test_ps2k_thread.sh 8 seeds x 200k identical with the mask compared to the table after every call,
  tests/audit/eesched/run.py --quick 0 failures (io sections, mutex inheritance, zap, DI, async), make_ready mutant
  without the update caught; test_cri_adxlock.sh now translates the units itself when the game link no longer does.
- dbgio async (2026-12-09; src/platform/dc_dbgio.c + tools/audit/patches/dbgio_async.patch): b21 profile (title_bgm.pad,
  build-sh4/prof/b21/{autoload,title}.txt) top non-PVR SH-4 function = the console writer: KOS scif_write 3.29 ms/f
  in AUTO_LOAD (~40 KB of console text in 31 s at 115200, 87 us per byte busy-waited on the printing thread), 0.47
  in title; b22's polled dc_dbgio moves it to put_byte. Now an 8 KB ring: writers copy in under irq_disable and
  return, the SCIF TXI interrupt (TDFE, priority 2) refills the FIFO in the background; bytes, order and xlat as
  KOS. TEND cleared in the masked step that queues bytes (no wedge, as before). Synchronous (on the line before
  returning) with interrupts masked / inside an interrupt, before init and after dc_dbgio_sync: atexit, dc_halt
  (main.c) and -Wl,--wrap=arch_abort/arch_reboot (abort, assert, panics, LoadExecPS2 reboot). dc_prof's dump flushes
  before restoring the baud rate. Host test tests/asm_c/test_dbgio.sh (dc_dbgio.c included in a model of flycast's
  SCIF + interrupt delivery; 8 KB and 256-byte rings; thread / masked / nested interrupt-context writes, idles,
  flushes, every byte checked as it leaves the shift register, dead-transmitter bounds, exit sync): 6 seeds x 20k
  calls x 2 rings OK; mutants no-TEND-clear, no-sync-in-interrupt, no-TIE each FAIL. Flycast:
  tests/asm_c/dbgio/run.sh adds an abort tail (6.4 KB queued then abort()): complete with the wrap, cut without it.
  Measured (b21 snapshot relinked: + polled dc_dbgio = b22 baseline vs + async; inject end mode, 120-frame windows,
  build-sh4/dbgq/{pol,async}_{autoload,title}.txt): AUTO_LOAD (fields 550-2450) kos class 4.46 -> 1.25 ms/f
  (put_byte 2.80 + dc_scif_flush 0.44 -> dc_scif_write_buffer 0.01); title (MTitle span) kos 1.62 -> 0.97, idle
  0.69 -> 1.68 ms/f, non-idle 19.9 -> 19.5 ms/f; boot to the AUTO_LOAD dialog 516 -> 471 fields. TXI handler time
  is a profiler blind spot (inside an ISR): ~one interrupt per 8 bytes, ~5000 in AUTO_LOAD. Console text: same line
  set apart from timing-dependent counters; in the polled run report lines were cut by a profiler dump mid-line
  (byte-level interleaving between threads; symbolize "bad lines" 35), whole in the async run (bad lines 1: a write
  that fits the ring is contiguous).
- Idle in play (2026-12-14, integration16; tools/prof/idlewhy.py): what the CPU waits for.
  - g57 DR play (fields 6282-8191, b57): 21% idle (48 ms/f).
    - The [kernel] game thread is blocked in dc_disc_wait <- cond_wait_timed in 99.4% of idle samples;
      pvr_wait_ready is 0.6%.
    - Its stack holds a cold-code fault PC (func_000E48A0@pg0), so most of these waits are code page-ins; AFS reads
      make up the rest.
    - [io] lines: the drive is busy 36% of the time (cold 295, afs 104, stream 83, other 69 commands).
  - g62 night (PROF windows 8-11): 76% idle, all of it in dc_disc_wait.
    - "cold:" shows 18-21 code page-ins/s at 39 ms each, L3 hits 0/s.
    - The drive is busy 82% of the time (1224 cold commands in 60 s).
  - No vblank or frame-pacing wait, SIF RPC reply, sound-thread handoff or TA wait appears in any idle chain. The IOP
    and CRI threads idle in their own sleeps.
  - The EE token is not the obstacle either: sched_locked hands it on while the holder is in a native wait.
  - So the idle time is code paging and AFS reads (L2/L3 code cache, ADXF), not a platform sync wait.
  - The g62 DR bench window has no PROF data. integration14's fast console rate never reached the hardware: KOS's
    dbgio "scif" init is scif_init_fake, so dumps ran at 115200 (7-12 s each) and window 7 never closed.
    integration16 re-runs scif_init from the profiler's start (src/prof/dc_prof.c).
- Repeated CRI pairs (2026-12-14, integration15; src/platform/dc_ps2k_thread.c): g57 (b57, before integration11's
  lazy lock) dc_ps2k_ee_cri_lock + _unlock 4.6 ms/f in DR play (fields 6282-8191; 603 samples / 29.9 s = 2.0% CPU) and
  12.9 ms/f at night (6000-9650; 1026 / 50 s = 2.1%), plus the SJ wrapper layer (night: sj_lock / _unlock / owner
  thunks / adxps2_unlock 579 samples); callers func_006C3450 and func_006B47A0 (most), func_006A9A98, func_006C5400.
  The CRI server makes pairs back to back with no scheduler operation between them. A lazy unlock whose pair is "pure"
  (holder back at its old priority, server status unchanged: only ready-order sequence numbers move) stays pending
  (lz.on = 2); the next lock with the same holder, server and lock priority only re-arms it, and its unlock with the
  same saved priority only counts the pair: each is one interrupt-masked section of a few compares and stores, no
  outranked()/refer_status()/sequence work. Applied by the next scheduler operation as n pairs: back_seq advances by
  (n - 1) x the pair's count and the last pair's numbers are assigned, so counters and sequence numbers equal n eager
  pairs (test_ps2k_fastcalls.sh: identical full-state traces, seeds 1-3 / 100-102, and against b61's file as A; up to 86
  repeated pairs per 200k calls; mutants 13-16: re-arm without the parameter test, repeat unlock without the saved-priority test, apply without
  the earlier pairs' numbers, a server-suspending pair kept pending, each differs). "ps2k:" line: "lazy CRI u/l repeat r".
- IOP / SNDFI / CRI per-frame cost (2026-12-14, integration18; g67 DR play, PROF windows 10-11, 147 frames at 133.8 ms):
  all of it scales with time, not frames (vsync / 100 Hz timer work), so ms/s is the fair unit: ~34 ms/s, 3.4% of
  the CPU (about 1.1 ms of a 33 ms frame).
  - CRI ADXPS2/SJ lock chain 12.7 ms/s (250 samples: ee_cri_lock 78, ee_cri_unlock 77, sj_lock 42, adxps2_unlock
    35, adxps2_lock 13, poll 5) for ~3.25k pairs/s (ps2k: lazy CRI 32475/1207, repeat 31869 per 10 s): ~3.9 us a
    pair. Per-PC (PROF P records): the masked sections' samples land on the first block after `ldc rN,sr`.
    flycast costs (abd micro-bench): ~7 ns per instruction, an irq_disable/irq_restore pair ~60 ns, a call ~40 ns.
    integration18 shortens the repeat path: the re-arming lock and the repeat unlock are small entries (no 76-byte
    frame, no lz_unlock call; the rest is out of line and repeats their tests), and the SJ lock wrapper no longer
    spills fr4-fr11 on every call (the computed-call path for other callbacks is out of line). dc_ps2k_ee_cri_lock
    956 -> 92 objdump lines, dc_cri_sj_lock 128 -> 56. test_ps2k_fastcalls.sh: identical full-state traces (seeds 1-3 /
    100-101, and seeds 4 / 102-103 with b75's file as A), mutants 1-18 differ; test_cri_adxlock.sh PASS (1.6M ops).
  - sceSifSetDma (IMP_sifman_7) 6.9 ms/s: the 12416 B SNDFI status block compared with its shadow 100 times a second
    (~69 us each, two 12 KiB streams: at the SH-4's load rate). sndfi_call (translated SNDFI) 7.2 ms/s.
  - CRI library code (PS2 0x6A0000-0x700000, translated) 9.4 ms/s, no function above 1 ms/s.
  - Not blocking the game: ADXF_ReadNw is asynchronous. In play, "caller blocked" grows only by the aica-adxt
    worker's ADXF_DcReadSync of the BGM (30 x 32 KiB, ~27 ms each, its own thread); GetStat busy-wait boosts and
    open waits stay flat.
  - Main-thread idle in the same windows: 12.5 ms/f, all disc: cold_fill 9.3, ovl_fill 1.3, ADXF refills of
    dropped ANON file pages (rf_read) 1.2, file_refill mutex 0.6.
  - g84 DR (b84, windows 8-12, 2026-12-14, integration20): the "3.8-10.3 ms/f" is the same per-second cost over slower
    frames. Per window, ms/s: sndfi_call 5.1-10.6, IMP_sifman_7 3.5-8.9, CRI lock chain 17-23, CRI library 11-18;
    flat from window 8 (21 ms/f) to 12 (278 ms/f), and the same in g75 (w8-12: 5.7-8.0 / 4.3-8.2 / 19-21 / 9-14). The
    frames got slower on the main thread (w12: dc_vu1_vif1_run 1380 samples, VU1 kernels, ta_run, gs_pvr upl_release /
    xfer_start memmove 241), so 17 vblanks of server work land in one frame. Off the main thread (P minus K records,
    w10-12): 114 ms/s, of it the audio servers ~55 (sndfi 8.0, sif_copy 6.9, CRI lock chain ~22.5 for ~3.23k lazy
    pairs/s: ~7 us a pair, CRI library ~10) and ANON (anon_evict 8.0, lz_compress_n 7.7) plus re-read inflate 8.4.
  - Where the pairs come from: CRI 0x6B4888 (once per server tick) runs 0x6B47A0 8 times over each of 4 handles at
    0x78F0A8 (0x32C bytes each): SJ lock, 0x6B47D0 (handle byte 0 != 1: return), SJ unlock -- 32 pairs of the ~54
    per vsync, the handles idle in DR (0x6B4070 / 4258 / 46A0: no sample in windows 9-12). integration20:
    0x6B47A0 is native (dc_cri_adx_step, cri_adxlock_dc.c): with both SJ callbacks native, both nests 0, an idle
    handle and the scheduler's repeated pure pair pending, the pair is one masked step in the scheduler
    (dc_ps2k_ee_cri_idle: the lock's re-arm then the unlock's repeat entry) plus the net stores (SVPRIO / SVTID,
    SJ owner 0), the poll and the clamped nest read the unlock makes after them; else the original sequence through
    the native lock / unlock (out of line). Estimated ~12-14 ms/s off the ~22.5 (an idle step: ~100 SH-4
    instructions instead of the 8-call chain). test_cri_adxlock.sh: op 6 against the translated 0x6B47A0 + 0x6B47D0
    (SJ slots now also hold the native callback addresses), mutants 6-9 (no idle test, no SJ / ADX nest test, owner
    kept) differ; test_ps2k_fastcalls.sh: pseudo-call 0xC4 (whole pair) against route 1's sequences, mutants 19-21.
- Serial never waits (2026-12-13, i14; src/platform/dc_dbgio.c, src/prof/dc_prof.c): g55 DR PROF (16 x 10 s windows,
  152.8 s): dc_scif_write_buffer 26,393 samples = 21.3% of busy, 6.70 ms/f overall, 48-67% of windows 0/1/6/11/12
  (loads), all in the kernel thread. The writers were busy-polling a full 8 KiB ring: non-PROF census is 65-110 KB
  per 10 s window in loads (HL A 50-91 KB, HL F, anon, GS-PVR) against 11.5 KB/s at 115200, and writes with
  interrupts masked or from exceptions were synchronous. Now: 64 KiB ring (KOS heap at dc_dbgio_init, taken from the
  ANON pool, agreed with carve; static 8 KiB + a "dbgio:" note if the heap has no room); every write from any
  context is queued whole or dropped whole in one masked step (no wait), drops counted and reported by the next
  thread write / flush as "\r\nserial: dropped N bytes in W writes\r\n"; nothing dropped = same bytes. Synchronous
  only before init and after dc_dbgio_sync (exit, dc_halt, abort/reboot wraps). PROF builds run the console at
  SCBRR2 = 0 for the whole run (scif_set_parameters before dc_dbgio_init's scif_init) instead of switching per dump,
  which waited for 115200-queued census (paused 553/554 in windows 0/11); the dump sleeps (thd_sleep(1)) while the
  ring has < 2 x line + 8 KiB free, so a ~100 KB window goes out whole while the game runs; last_frames/last_vbl are
  re-read at the end of a dump (frames during it belong to no window, like its ticks). Host test
  tests/asm_c/test_dbgio.sh: 64 KiB / 256 B / no-heap rings x 6 seeds x 20k calls, each write <= 60 register
  accesses (thread, masked, interrupt context), drop accounting and report text checked byte by byte; mutants
  no-TEND-clear, no-TIE, sync-in-int, wait-when-full, drop-uncounted, no-report each FAIL.
- m2cdiff_gen.py: parameter types ignore top-level qualifiers (b18's `volatile u32 t0_` stack-argument guard broke
  the run-wrapper declarations).
- Computed-call resolve v2 (P3, build-plan/nonrender_plan_b94.md #7; exact). g84 b84 PROF, DR + night n3c summed:
  mips_resolve 280, mips_resolve_w 277, dc_ic_fill 187 + its dc_rmemo_get 113, resolve_slow 57, dc_ic_miss[_w] 45,
  dc_overlay_contains 25 samples. (a) src/game/hot_indirect.txt regenerated from g84 by tools/prof/hotind.py (from
  build-xlate/b56; now several serials, dc_ic_* samples counted, listed functions kept): +22 functions / 50 sites
  (611EC0, 587280, 543E90, 5EE440, 55C830, 583770, 5D9080, 5DAAB0, ...). (b) dc_ic_miss[_w] answer a memo hit
  themselves (dc_rmemo / dc_wmemo probe inline, no second dc_rmemo_get, no call) and refill a site at most 8 times per
  window of 4096 budget checks (all sites), so the 5 megamorphic sites listed since b56 (67B5B0, 6B8F98, 6B5988,
  6C5078, the task walk) stop paying irq_disable + stores per call; wide_ind.c at -O2 (+632 B text, +1 KiB bss).
  (c) dc_rmemo 512 direct-mapped -> 1024 entries 2-way (+4 KiB bss): resolve_slow's samples are the SH-4 entry search
  of memoisable addresses (no overlay resolve samples), i.e. conflict misses. Tests: test_resolve_memo.sh (old and
  new header PASS; mutants key-ignored, way-1 returns way 0, move stores new fn FAIL); test_resolve_w.sh (new; old
  generator PASS too; 3M calls on 96 sites incl. shared budget words, W_ adapters called and dc_wide_hi checked,
  overlay answers flip every 997 calls; megamorphic refills 3.6% of misses vs 70% without the budget; 6 mutants incl.
  overlay answer cached FAIL); run_m2cdiff.sh on the 22 newly listed units, 1000 seeds: 0 mismatches (5349 byte-exact
  runs in 17 functions).

## Game-code codegen census (ws-cg 2026-12-21, b196p Dragon Road heavy window, 209 ms/frame)
Game code 30 ms/frame: __wrap natives 14.7, mips2c-translated units 8.8, matched decomp C 6.3 (scratch tool
build-cg/gamems.py over symbolize.py). Per lever (ms/frame of that window):
- universal 8+8 call ABI residue: float-argument spills / argsp stores 2.6 % of translated instructions (~0.3);
  direct sites are already narrowed (argmask, FIXED, E1, devirt). __wrap_* are ld --wrap natives (no thunk);
  overlay thunks 0.01. Computed-call dispatch 0.42 (mips_resolve 0.20, _w 0.15, ic miss 0.04, slow 0.02); __mw_ 0.01.
  FPSCR / FSCHG switches ~0.03. libgcc 64-bit division 0.28.
- -O level: 85 % of decomp + translated samples run from .cold head pages at -Os; -O2 there grows paged code (open).
- platform sync: sem_wait_timed 1.37 is deferred interrupt time (247 of 254 samples on the instruction after the
  dispatcher's SR unmask), not semaphore cost; IMP_sifman_7 1.2 = sif_copy's 12,416 B status compare at 100 Hz;
  sndfi_call 1.45 = the translated SNDFI driver's own work.
- call overhead to tiny leaves (Flycast: a call costs ~3 block boundaries, the first 3 memory ops of each block 5 cycles
  with the MMU on): callee self time of straight-line leaves <= 8 instructions called from translated code 0.99
  (decomp-C callee 0.53, translated 0.46); branchy leaves 0.09 (not worth inlining). Implemented: B56-L inlining of
  decomp C/C++ callees (docs/COMPATIBILITY.md): 11,859 more translated call sites expand the callee's original words.

- tex-b57 2b59475e DR PROF, windows 13-15 (updates 242-422, 179.6 ms/frame): game code 26.5 ms/frame over 756
  functions = __wrap natives 10.1, translated / decomp code executed from .cold pages (0x40xxxxxx) 14.1, resident 2.3;
  plus l2_get 8.5 (cold page-ins from the VRAM L2) and dc_vm_peek 2.3. Flat: top items 0x611EC0 castRay 1.13, 0xE48A0
  task walk 1.13, 0x537B60 packet close 0.82, 0x509500 0.59, func_0028A380 (cold decomp) 0.57, Matrix4_Multiply 0.56,
  DisplayerBase_vfunc01 0.44, 0x28A8B0 0.44, 0x62F5E0 0.38, 0x52AF30 0.35. The biggest game-code lever is where it runs
  (cold pages + page-ins), not single functions. ws-game2: 0xE48A0 / 0x509500 / 0x28A8B0 block-count cuts
  (docs/COMPATIBILITY.md).

## Waste by kind in the game's small functions (hw-codegen 2026-12-24, analysis, nothing built)
Cache model, ELF t18 (9bdc4d9cb), Dragon Road / Egg Base, raw ms an update (x 1.14 for the console). Every executed instruction of game: other, draw preparation, physics,
HUD and animation: 22.3 / 22.3 ms, of it translated + decomp 10.7 / 11.7 (2,977 functions, the 40 largest hold 2.7), natives 11.6 / 10.6.
Translated + decomp: issue 3.30, latency 1.34, I 3.49, D 2.60 (Dragon Road). Natives: 4.78, 2.39, 2.02, 2.38. Half of the group is cache stall.

| kind | ms, both parts, Dragon Road / Egg Base | note |
|---|---|---|
| direct calls merged into their caller | 0.32 / 0.34 one call site; 0.41 / 0.40 two or three; 0.98 / 1.07 more | translated + decomp only; the last class would copy code into every caller |
| order of instructions | 0.59 / 0.55 | list schedule in a simple model against the present order: ceiling |
| literal loaded again, or an address within 60 bytes of one loaded | 0.32 / 0.35 | |
| float copied through a float register; add for its address | 0.38 / 0.44; 0.21 / 0.24 | cost of the instructions, most of the copy stays |
| saved register not needed on the path taken | 0.21 / 0.22 | |
| dead loads and computations, slot read back, frame aligned by hand, address mask | 0.21 / 0.21 | |
| stack store not read in the function (arguments) | 0.16 / 0.16 | |
| empty delay slots; sign extension; FPSCR | 0.13; 0.16; 0.02 (Dragon Road) | |
| registers saved although no callee touches the scratch ones | 0.11 / 0.11 | only code that ran was looked at: ceiling |

No kind that can be built reaches 1 ms. fmac / fipr / ftrv change results (rounding) and are not counted.

**Same code run together** (replay of the op1 traces through an 8 KiB direct-mapped I-cache, 3 updates, raw ms of I-stall an update, Dragon Road / Egg Base; call tree rebuilt
from the trace, 3 % of the runs could not be placed). All misses 13.7 / 19.3; every line missed once an update: 1.1 / 1.3. Game code 5.6 / 7.1, once: 0.8 / 0.9.

| order | draw walk 0xDEB10 (1.32 / 2.52 now) | task walk 0xE48A0 (3.59 / 4.04 now) |
|---|---|---|
| objects sorted by class | -0.08 / -0.11 | -0.26 / -0.21 |
| phases over all objects, split at the first call level | -0.14 / -0.15 | -0.34 / -0.31 |
| the same, three levels deep | -0.48 / -0.53 | -0.61 / -0.80 |
| every function once for all objects (not possible, bound) | -1.18 / -2.34 | -2.97 / -3.40 |

The misses are made inside one object's own calls, so another order of objects or coarse phases does not remove them. Renderer: all `build_state` calls together -1.42 / -1.45,
which is what the kept states of hw-onepath aim at; do not count it twice.

## Cache simulator (hw-icache 2026-12-22)
Flycast charges nothing for cache misses, uncached reads or bus occupancy, so its milliseconds hide most of a console frame.
The fork branch `hw-cachesim` (clone `~/src/flycast-cachesim`, `core/hw/sh4/cachesim.cpp`) runs short windows in the
interpreter with the SH7750's cache tags, a bus occupancy model and the stalls charged to the emulated clock.
Constants and sources: head of that file (SH7750 hardware manual section 4 caches, 13 SDRAM timing; MCR 0xC00A0E24;
uncached access costs = Flycast's measured `sh4_cycles.cpp` tables). Not modelled: DMA / PVR bus contention, FPU and
load-use latencies (branch `hw-model` has them, below), disc and PVR waits beyond what Flycast has. Read the figures as counts and as a lower bound of time.

Run (stock pads, any GDI + its ELF; about 1-3 minutes extra per window):

    FLYCAST_DIR=<dir with flycast-headless + the fork's flycast_libretro.so> \
    FLYCAST_CACHESIM='mark=bench:run_start@300;updates=20;trace=2' \
    python3 tools/input/run_script.py tests/stage/dragon_road_a1.pad GDI --out OUT
    python3 tools/prof/cachesim.py OUT/cachesim_0.txt ELF [--base OTHER.txt OTHER.elf] [--lines N]

`mark=` text of a pad mark line `@` fields after it; several `mark=` give several windows (cachesim_0, _1, ...). `trace=N` also
writes the instruction and data traces of the first N updates (.trc / .dtr). Deck: the core is in
`~/Downloads/saturncast-linux-x64/flycast-cachesim`. Self test with hand-computed counts: `tests/cachesim/run.sh FLYCAST_DIR`.

### Which code a stage runs: block log and cold order (hw-thrash 2026-12-22)
Page-in logs and PROF samples name only code that faulted first or was sampled; 283 of 461 disc page-ins of stage play were functions in
no tier of `src/mem/cold_order.txt`. Two complete sources instead: the `P` lines of the simulator above (short windows, entries per
update) and, for whole stages, `tests/mem/flycast_blocklog.patch` (Flycast fork, core/hw/sh4/dyna/driver.cpp): `FLYCAST_BLOCKLOG=FILE.blk`
empties the block cache every emulated second (`FLYCAST_BLOCKLOG_MS=N`: every N ms) and writes each block compiled again (u32 address,
u32 emulated ms).

    FLYCAST_DIR=<patched core> FLYCAST_BLOCKLOG=$PWD/OUT.blk python3 tools/input/run_script.py PAD GDI --out OUT

    # a hundredth of the size: one record a function and interval (first ms of the interval, the function's start) instead of every block
    python3 tests/mem/blockfn.py OUT.fn ELF build/overlays/img/*.elf      # function starts of .cold and the overlay images
    FLYCAST_BLOCKLOG_FN=$PWD/OUT.fn FLYCAST_BLOCKLOG_MS=100 FLYCAST_BLOCKLOG_FROM=94000 FLYCAST_BLOCKLOG_DUTY=2000/8000 ...   # nothing before 94 s (the boot); steps in 2 of every 8 s, what ran in the rest in OUT.blk.off

    python3 tests/mem/coldexec.py ELF OLD_ORDER NEW_ORDER --day 18=W0.txt,OTHER.elf:OUT.blk ... --night 4E=... --head 20.2 --fault SERIAL...

`OTHER.elf:` matches a dump of another build by function name. `--head` is below the 22 pages of dc_cold.c L2_HEAD because
coldsplit.py ranks whole objects: the linked tiers end 1.4-1.7 pages later than the estimate; tools/cold_head_check.py checks it.

Pinned play is not all: a stage load and a talk scene run without pins, and their code goes round between VRAM and RAM when it lies on
more pages than there are frames. `--keep` leaves the tiers as they are and only puts the code of one scene (day load, night load, each
`--scene 'NAME:A..B=FILE.blk'` between two pad marks) side by side inside them:

    python3 tests/mem/coldexec.py ELF ORDER NEW --keep --night 3C=OTHER.elf:3C.blk ... --day 18=... --scene 'talk:Chip talk..first stage=TUT.blk'
    python3 tests/mem/coldreplay.py --table build/game/objs.list OBJS
    python3 tests/mem/coldreplay.py ELF ORDER,NEW OTHER.elf:3C.blk ... --objs OBJS --frames 25,29 --stages

coldreplay.py places an order as coldsplit.py does and replays the log through the frame clock, the pins and the VRAM slots: copies and
disc reads per stage load and play. **Replay every order against the loads and the plays before a build.** Load of 0x3C: 2717 copies
measured, 2453 replayed from a log of 20 ms steps, 1351 from 1 s steps (enough to compare orders, not a forecast).

Last step after coldexec.py / coldload.py: `tests/mem/coldnext.py` puts the stage play code outside the pinned tiers into the `next` tier and
sorts the rare tier by source file (docs/MEMORY_FIT.md 20.8). Give it every block log and the serial of every run at hand:

    python3 tests/mem/coldnext.py ELF build/game/objs.list build/psdata.bin ORDER NEW --log OTHER.elf:3C.blk ... --fault OTHER.elf:SERIAL ...

**All stages at once** (hw-l2all): `tests/mem/coldall.py` puts what only some stages need in every update (bosses, mission objects) side by side, stage by stage, and
moves what many need to play / day / night. Input: block logs with steps of 100 ms; the first run of each function per step is enough (30 KiB per second of play).

    python3 tests/mem/coldall.py ELF ORDER NEW --objs OBJS OTHER.elf:BOSS.blk ... --extra f4e=night:NAMES --hot DIR
    ~/src/venv/bin/python tools/overlays.py hot --out DIR_WITH_img DIR/ovl_*.txt      # images of the build that made the logs (each log with its own; also cache simulator dumps)
    python3 tests/mem/coldall.py ... --leave 'BOSS#0'                                 # what a stage without a log gets

### Placement of the hot functions, .bss and .data objects
`src/gametext/text_order.txt` (generated) lists the resident functions of the frame loop and the .bss, .data and .rodata objects they touch in
the order that gives the fewest simulated misses; `tests/mem/coldsplit.py --textorder` puts them in front of .text / .bss, each
on a 32-byte line (~5 KiB of padding in total; `.sub0-9`'s empty 8 KiB alignment behind .text is dropped in exchange).
Items keep their section offset (`@`) whatever happens to the ones in front: one that outgrew its slot (`build/native_secs.txt`, sizes of
all native objects) goes behind the list and nothing else moves (it, or unlisted functions, fill the empty slot: 54-71 KB otherwise); every 12th has a free line behind it. Before (until 2026-12-24) it pushed all that followed: 359 of
457 items were off by up to 4.5 KiB after two weeks of merges. An unlisted function never moves a listed one.
**Initialised data** (`data:FILE.o:NAME @INDEX`): the hot .data / .rodata objects (VU0 registers, `vifs`, GS state, small variables packed into shared lines with `+`)
lie in `.hotdata`, an output section that ends where `.bss` starts, on 16 KiB. `@` is the operand cache index, so no change of .text, .rodata or .data moves
them; before, 16 bytes of new code gave all of them other neighbours in the cache. `.hotdata` is a second linker script (`build/cold.hot.ld`, `-T`, with the KOS script as `-dT`).
**Padding of .bss** (`.holebss`): what the 16 KiB alignment would waste in front of `.hotdata` takes cold .bss objects, as zeroes in the image; `tools/place.py check`
measures it after the link and, when more than 2 KiB are free, has the split and the link done once more (`build/hole.txt`). So the end of RAM use follows the sizes byte
by byte, not in steps of 16 KiB. The same check fails the link when an item is not at its place, and when `_end` passes `END_LIMIT` (Makefile); its line in the log:
`order_check: N items at their place ..., M behind the list: NAME size/room, ...; _end X: N KiB of RAM behind it`. Regenerate after a merge that changes many hot functions. Input: windows of the same release-flag ELF, one or more pads; ~8 minutes:

    tools/prof/neworder.sh ELF native_secs.txt "TRACES" "HELD BACK" OUT [SECONDS] [SEEDS]     # once a batch, after newblocks.sh and a link: the order in the file is its head
    python3 tools/prof/order_text.py ELF OUT_DR/cachesim_0 OUT_TUT/cachesim_0 OUT_TUT/cachesim_1 --seconds 600 --seeds 3
    ... OTHER_ELF:OUT/cachesim_0        # a window of another ELF of the same sources, moved by symbol name
    python3 tools/prof/order_text.py ELF OUT_DR/cachesim_0 ... --check     # ELF's own layout against the order file
    python3 tools/prof/order_text.py ELF OUT_DR/cachesim_0 ... --data --seconds 120      # only the "data:" lines again (needs build/native_secs.txt of the tree)

**The search** (`ilayout.cpp`, 2026-12-27): first a graph of line pairs (references to one with the other in between, each worth the chance that nothing else has hit the
set already), where a move costs microseconds: 9 million moves in 600 s of processor time against 41,000 of the exact count alone. The exact count then judges the result and polishes it.
Seven windows of c21b's traces (3 of them late): instruction misses 1,019k -> 733k, data cost -9 %. Held back: Egg Base 354k -> 252k (-29 %; the search before: -24 %), Spagonia -23.5 % (-17.6 %).
Three starts end within 1 %: one is enough. What is left is nearly all code that comes back after more than 256 other lines: only less code a mesh helps there, not a better order.
**Running the stages of the mesh path over groups of meshes** (all packets, then all state, then all strips) was replayed on late 0x06 with 64 bytes a mesh in a queue: with this order
strips apart from the rest save 8.6k instruction misses an update and cost 11.9k data misses, all nine stages apart -23k and +22k. Not worth writing: each stage loads the mesh's data again.

### Code lines a mesh (hw-state 2026-12-24)
An ordinary mesh runs ~330 lines of code (32 bytes each) against 256 in the instruction cache, so nearly every line is missed again at the next mesh. Count **lines a mesh**, not instructions:

    python3 tools/prof/meshlines.py ELF OUT/cachesim_0.trc [--only build_state,view_get --lines]     # ~25 s, trace=3, sh-elf tools in PATH

Per function: lines and bytes run in a mesh, misses, lines run in at least half of its meshes; `--lines` lists every line with its share of the meshes, the bytes run and the source line. Bytes per line far
below 32 = rare code between hot code. Traces (laptop): `runs/hw-top/{drt,egbt}_hs5/cachesim_0.{trc,dtr}` (Dragon Road, Egg Base, f1745fb99, 3 updates), ELF `../hs5.unleashed.elf`.
Judge a change by a replay with the function order searched anew on both sides (`order_text.py --keep`, `-o` to a copy), then by one `ab.py` pair.

### Size of the native code (hw-tight 2026-12-25; estimates, nothing measured in a run yet)
Traces of ~/order-traces/fr (Deck; the tree before hw-pgo2), 3 updates, today's function order, raw ms of I-stall an update (18.7 cycles a miss; console x 1.22), Dragon Road / Egg Base.

**Blocks that few calls run.** `blocks.py ELF --few 0.25` marks the blocks that run in less than a quarter of their function's calls, `blkpack.cc` puts
them between the others and the ones that never ran. Replay (tools/prof/blkest.py) with every function of the update laid out so (literal pools and longer branches not counted):

| layout | misses | ms |
|---|---|---|
| as traced | 349,181 / 363,007 | 10.88 / 11.31 |
| never-run blocks behind (what hw-pgo2 aims at) | 313,184 / 313,555 | 9.76 / 9.77 |
| and those under 10 % of the calls | 293,486 / 305,525 | 9.15 / 9.52 |
| **under 25 %** | 285,047 / 304,906 | **8.88 / 9.50** |
| under 50 % | 293,325 / 310,824 | 9.14 / 9.69 |

1,505 functions that run at least 6 times in the two windows have no line in blocks.txt; `--few` adds them.

**-Os.** gs_pvr.c, dc_gfx_policy.c, dc_vu1_native.c, dc_ps2hw.c, dc_gamefast.c, dc_meshcull.c, dc_nncull.c, dc_drawsub.c, dc_nntex.c, dc_csddraw.c, dc_csdfast.c are built -Os (Makefile), gs_pvr.c's loops at -O2 (`#pragma GCC optimize`:
upload sets, hashes, IMAGE data, PACKED vertices, ta_pack). gs_pvr.c 138.6 -> 117.0 KB; build_state 5,448 -> 4,240 bytes, list_ready 1,024 -> 596, fk_build 592 -> 428, gs_pvr_vu_end 624 -> 352. If the misses follow the sizes: -1.2 / -1.1 ms
over these files, of it gs_pvr.c -0.69 / -0.59: an upper estimate, the extra instructions are not in it. gs_pvr.c: pvrtest_adc's lists are the same. The other files: bit-equal output is **still to be shown by ab.py**.
gamelink's `hot_o2` units at -O2 are not worth a change: about 2,000 of 116,000 misses an update.

### Literal pools after the link (tools/litpack.py, hw-litpack 2026-12-27)
Pc-relative loads cost 5.0 / 6.7 ms of an update (Dragon Road / Egg Base, lod4h dumps), 3.6 / 4.9 ms of it operand cache misses: a pool lies in the order of the code, so words of paths
nobody takes stand between the used ones. The step after PINCHECK / PLACECHECK works on the linked ELF, no address, size or section changes:
- words that `src/mem/lit_reads.xz` (tools/prof/litprof.py, from cache simulator traces) shows as read close together change places so that they share lines; equal words are read from one place. A word stays
  in reach of its loads and, in .cold, in its 4 KiB page.
- `mov.l lit,Rn / jsr @Rn` (jmp) with a target within 4 KB becomes `nop / bsr` (bra), only when the target does not read Rn and nothing behind the call counts on it. libgcc's `___moddi3` calls twice through one r3
  because its helper leaves r3 alone, GCC's -fipa-ra does the same: the first version missed that and the disc crashed at boot.

Before that, tools/lit/paste.py works on the calls themselves, again without moving anything:
- a function of one or two instructions goes into the place of the call to it (`mov.l lit,Rn / jsr @Rn / slot`); one that starts with a constant takes over the load and its pool word.
- a function that only passes the call on is skipped: the pool word gets the place it goes to, when every load of that word is a call.
c20: 4,188 calls replaced, 2,107 sent on. **Estimate, not measured in a run** (replay of the five traces, instruction side only): 1,800-2,400 instructions and 190-260 missed lines
an update less, 0.037-0.051 ms in every stage. `__vfprintf_r` is left out: too many ways to prove.
The link rule keeps the ELF from before the step (build/prelit.elf); `make litcheck` runs `blkcheck.py --litpack` on the pair and fails on every difference that is not a known kind. Whole c20: 7,712 changed functions
the same program, none left over (1,127 of them leave the address of a function called before in r0 / r1 at a return, counted and allowed). 120 functions damaged on purpose: 107 refused, the other 13 read by hand: the
damaged instruction's register is not read again, no result changes. Stretches that differ only in where equal constants are read are compared word by word, the others on symbols: `JOBS=5 make litcheck`, 1.5 minutes on the busy Deck
(up to 350 MB a process). It also compares symbols, sections, data and every byte outside the functions, and plants 15 faults (instruction, constant, branch or call) that it must refuse. c25: 5,377 changed functions the same program, the rest equal byte for byte.
Three refusals since: a word that code outside the functions taking part may load stays (c20: 5), a function some table enters in the middle stays (2), and only words that were free to move may change.

Looked at and left: filling the empty delay slots (0.6 % of the instructions run are nops, about 0.02 ms could be had); Matrix4_Multiply for matrices whose last column is 0 0 0 1 (~30 of its
145 cycles, and zeros would change sign); func_00172120 as a native (its own 781 instructions run once an update, 0.01-0.02 ms: the time under it is the character proxy's and the ray casts').

Functions tools/lit/elf_lit.py does not understand completely stay as they are (84 of 31,413 in c20). The tool compares every load of the result with the ELF it got and writes nothing after a difference.
`make litcheck` (above) proves the same independently, registers kept over calls included; the version with the `___moddi3` fault is caught. coldpack.py and coldsum.py copy bytes and run afterwards.
pinned.py follows relocations: run it on the ELF before litpack (the Makefile does), a bsr has none.

**Estimate, not measured in a run**: replay of the five traces of 24 Dec: 14 % fewer missed literal lines on their own (c20: 101,218 -> 87,225), 0.2-0.35 ms an update.
The profile names functions and values, so it survives a rebuild; litpack prints how many of its reads it found (c20: 55 %, the tree it was traced in: 95 %). Make it again when a new trace set exists:
`tools/prof/litprof.py src/mem/lit_reads.xz sym.elf dr.trc:3 egb.trc:3 n3.trc:4 m60.trc:2 tut.trc:2`
Remade from ten c21b traces (dr:3 egb:3 n3:4 m60:2 tut:2 euc:4 ptr:4 s07:4 k18:4 i18:16). Missed literal lines on c21b's ELF, the last 400,000 runs of each trace, layout as linked / the file before / this file:
dr 14791 / 13122 / 10955, egb 13483 / 12236 / 10302, m60 15776 / 14516 / 13122, tut 16491 / 14845 / 12116, euc 8677 / 7787 / 6703, s07 13963 / 12730 / 11019; traces it was not made from: j18 6803 / 5776 / 5293,
k07 14157 / 12819 / 10728, l06 15763 / 14179 / 12179, ptr.1 16073 / 14610 / 12599, s06 15395 / 13766 / 11737. **Replay only, not run.**

### Tables, hw-int 2026-12-22 (release flags; ms per game update at 200 MHz)
| Window | instructions | issue | I-stall (misses) | D-stall (read / write misses, write-backs) | uncached | busy |
|---|---|---|---|---|---|---|
| Dragon Road start (195 fields, 20 updates) | 21.6 M | 67.5 | 52.0 (562k) | 41.8 (275k / 88k, 155k) | 1.4 | 162.6 |
| tutorial at the prompt | 3.1 M | 9.9 | 6.9 (75k) | 6.1 (42k / 12k, 20k) | 0.1 | 22.9 |
| tutorial, run forward | 4.8 M | 15.6 | 10.5 (116k) | 9.8 (68k / 21k, 32k) | 0.1 | 36.0 |

Most of a Dragon Road update is stall, not work. The misses are spread: no function has more than 5 % of them.
A fully associative cache of the same size would miss 38 % less (prompt window): the bound for placement. 84 % of the bytes of a
missed resident line are used, so splitting error paths out of the hot functions would gain little.

Same traces (hw-int 201d12f4) replayed on the linked layouts before and after (`order_text.py --check`; after = hw-int 348f6222 linked
with this order file, all 444 items at their offsets). Code changes between the two builds are not in the numbers, only the layout:

| Trace | I-misses | D cost (misses + 0.5 write-backs) |
|---|---|---|
| Dragon Road start, 2 updates | 620,651 -> 513,752 (-17 %) | 661,116 -> 589,820 (-11 %) |
| tutorial at the prompt, 3 updates | 383,784 -> 320,317 (-17 %) | 346,206 -> 287,104 (-17 %) |
| tutorial, run forward, 3 updates | 407,558 -> 323,095 (-21 %) | 377,808 -> 334,546 (-11 %) |

Refreshed for hw-direct 22a39ad6 (457 items; Dragon Road, night and tutorial, two windows each, 2 updates a window): I-misses 3,457,514 -> 3,085,491,
D cost 2,917,126 -> 2,723,686; the order before it still listed four removed functions, which shifted the items behind them. Paired: docs/PERF_STUDIES.md, hw-direct.

Refresh on the final sources, no emulator run needed: the traces of an older ELF are moved by symbol name (`OLD_ELF:PREFIX`).
A new item set repacks the unlisted functions behind it, which costs about a third of the predicted gain; `--keep` then rearranges
the same items in an ELF linked with the order file, so everything else stays where the search saw it. ~6 minutes each, relink after each:

    python3 tools/prof/order_text.py NEW_ELF OLD_ELF:DR OLD_ELF:TUT0 OLD_ELF:TUT1 --seconds 300          # items changed a lot
    python3 tools/prof/order_text.py NEW_ELF OLD_ELF:DR OLD_ELF:TUT0 OLD_ELF:TUT1 --seconds 300 --keep   # after the relink

All of it on the Deck (build, three traces, search, link and check; pads in tests/input/order), started on the laptop in the port root of the tree:

    tools/prof/reorder.sh TAG                 # the new text_order.txt is there at "ORDER READY" (build-order/TAG.log); TAG 3 goes on at step 3
    tools/prof/reorder.sh TAG 1 OLDTAG tut    # the tutorial's trace from an earlier TAG, moved by symbol name; the other two are run
    tools/prof/reorder.sh TAG 5               # the --keep pass and another link; TAG 6: the paired runs of old and new order

A trace run stops behind its 3 traced updates; the paired runs need the whole pads. Traces and the ELF's symbols stay in ~/order-traces/TAG on the Deck.

Left (Dragon Road, per update): 30k write misses on `dc_vu1` and 19k on the stack page. dc_sd_nc_PIv writes whole
32-byte lines of VU memory in order: `movca.l` for the full lines would save the read of each line.
Page-in of a 64 KiB cold page from the VRAM L2: 3.5 ms of uncached reads (0.43 us per 8 bytes) + 0.4 ms of instructions; as 32-byte
line fills ~1.2 ms (0.59 us per line measured in copy64 with the next line prefetched, against 1.73 us).

### Before / after of the same updates (hw-model 2026-12-22)
The fork branch `hw-model` (commit 2008a1aff in `~/src/flycast-cachesim`; Deck: `~/Downloads/saturncast-linux-x64/flycast-model`) adds to the simulator:
register and FPU result latencies and taken-branch bubbles (charged), busy time per thread, DMA and ITLB counts, a render time for
the PVR given from outside (`FLYCAST_PVRMS`, pvr_fill's estimate) and one log line per game update (`cachesim_K.upd`) with the cost
of the update and what it drew. `tools/prof/ab.py` pairs the updates of two runs that sent bit-equal vertices to the TA from the
same random state, whatever their number or moment (`--near PCT`: also a slightly different vertex count, `--vtx MIN MAX`: only full or only empty scenes), and gives the difference of their busy time (no vertical blank, PVR or disc wait).

    tools/prof/updrun.sh TAG PAD GDI ELF 'mark=bench:run_start@0;updates=150'       # in the Deck port root, one run per build
    python3 tools/prof/ab.py build-deck-run/A/cachesim_0.upd build-deck-run/B/cachesim_0.upd [--rows]

Error, f88a662d against itself in Dragon Road: the same run twice is identical to the cycle (proves only that the emulator repeats).
With another disc speed (`FLYCAST_GDLAT=0`), which moves everything by 52 updates, 95 of 96 pairs draw the same vertices; busy
-0.09 +-0.26 ms, game thread -0.04 +-0.03 ms (median, 95 % interval), mean -0.14 +-0.91. Updates with a page-in or a burst of
decompression are up to 100 ms apart: they widen the mean, not the median. In the full run scene (24,000 vertices, two runs of
f88a662d 115 updates apart) 22 of 22 pairs are bit-equal: busy +0.03 +-0.77 ms, game thread -0.03 +-0.20 ms. In the Chip talk (18 page-ins an update) the median is
only good to +-2.9 ms. A build is a different code layout: caches move by some tenths of a ms for that alone.
`--state` pairs builds that send other vertices by design (back faces left to the PVR): the shift with the most equal random states. It is
only sharp when the scene draws random numbers often: Dragon Road with `FLYCAST_GDLAT=0`, 210 of 213 pairs at one shift, about 100 beside it.
Night 0x3C never repeats a state between two runs: compare the runs' medians (the base against itself there: -0.5 +-0.6 ms).
Two builds must have different md5 sums: `DECK_REF=... deck.sh build` stamps the sources with the commit's time, so make can take the
older build's objects for new ones (happened here: "0.00 ms" between two copies of one ELF). `touch` the changed files, then build.

Used once: hw-direct 535e2415d against its base f88a662d, Dragon Road, `FLYCAST_GDLAT=0`, 148 updates, `--near 0.1`:

| scene | pairs | busy | game thread |
|---|---|---|---|
| running, 24,000 TA vertices | 51 | 194.6 -> 184.6: -9.5 +-0.7 | 174.7 -> 165.4: -9.1 +-0.2 |
| before the run, 3,400 TA vertices | 96 | 68.6 -> 69.5: +1.2 +-0.2 | +1.0 +-0.1 (all of it cache misses, no instructions) |

(median of the pairs; the first two columns' figures are means.) In the full scene issue is -5.2 and I-cache -3.2. Night, tutorial and
the final build: docs/PERF_STUDIES.md, hw-direct.

### Upload sets (hw-uplid 2026-12-22)
Base 81a57a1af against 9e77acba2 (docs/PVR.md "Upload sets"), both PROF=0 NOSTATS=1, laptop simulator, frame skip off, ab.py; ms per drawn update:

| scene | pairs, bit-equal | busy, median | game thread, median | upload functions, mean |
|---|---|---|---|---|
| Dragon Road, first 58 updates of the run | 53 | -3.92 +-2.04 | -3.03 +-0.76 | 7.5 -> 4.8 |
| Dragon Road, running (700 fields on) | 51 | -7.90 +-0.58 (208.3 -> 200.1) | -7.60 +-0.10 | 22.1 -> 15.6 |
| Night 0x3C, more than 6,000 vertices | 19, not bit-equal (random state pinned by a poke, vertex counts within 0.5 %) | -7.03 +-0.81 (147.2 -> 141.6) | -5.97 +-0.18 | 18.6 -> 13.2 |
| Tutorial prompt, same scene (base with `FLYCAST_GDLAT=0`) | 6, not bit-equal (vertex counts within 0.5 %) | -6.28 +-2.65; all 58 updates, unpaired means 116.0 -> 109.9 | -4.89 +-1.33 | 10.4 -> 7.4 |
| Tutorial prompt, base in its other state (198 vertices more) | 58, not bit-equal | -5.69 +-0.46 | -5.18 +-0.13 | |

Upload functions = xfer_*, upl_*, park_*, view_get, clut_upl, GIF parsing and the chain walk (all of these, not uploads alone). What is left: gs_pvr_upl_run
and run_diff (packet and stub compared, 2.7 ms at night), dma_chain1, view_get. `text_order.txt` was changed by hand
for the new functions: run order_text.py again at the next integration.

The tutorial prompt has two states of the game, by timing alone: Sonic stands in one of two spots and 7,802 or 7,604 vertices are drawn
(a windmill solid or fading, one ground strip culled). The base draws either, by `FLYCAST_GDLAT` 1 or 0. Pair only runs in the same state. A poke of the
random state (0x0077F518, 0x0077F51C) at the window's mark lets runs of the night stage pair at all.

How far to trust it: only Dragon Road is proven on bit-equal updates. The tutorial figure rests on 6 near pairs against a base run at another disc
speed. All of it is simulator time, none from a console. The night figure was taken with the record table overflowing (RC_MAX 192, RS_N 96); the
tables have been larger since, not timed again.

### Model of the disc seen on a console 2026-12-22 (hw-model)
Build f88a662d (7 commits after the disc's 623e9018). ms per game update at 200 MHz; PVR = pvr_fill estimate (worst case), docs/PVR.md.

| part (error: my estimate) | title menu | Chip talk, skip off | same, Auto | tutorial prompt, skip off | tutorial run, skip off | tutorial, Auto |
|---|---|---|---|---|---|---|
| issue (+-5 %) | 3.8 | 15.9 | 11.1 | 38.4 | 40.4 | 8.1-11.1 |
| register latency, branches (+-30 %) | 2.1 | 4.4 | 2.9 | 21.8 | 22.1 | 4.6-5.7 |
| I-cache (+-15 %) | 4.6 | 6.0 | 3.9 | 27.9 | 30.0 | 5.3-7.9 |
| D-cache incl. VRAM read as lines (+-20 %) | 3.0 | 36.4 | 26.0 | 22.1 | 23.3 | 5.3-7.0 |
| uncached VRAM, G2, registers (+-20 %) | 0.1 | 4.7 | 3.4 | 0.3 | 0.4 | 0.1 |
| busy | 13.6 | 67.4 | 47.3 | 110.5 | 116.1 | 23.4-31.8 |
| of it code pages from the VRAM L2 | 0 | 46 (23.6 pages) | 33 (17.1) | 0 | 0 | 0 |
| of it sound, IOP, threads, interrupts | 1.1 | 4.1 | 2.8 | 5.8 | 6.1 | 2.3 |
| PVR beside it, build 13 | 44.5 (122) | 19.4 (39) | - | 19.4 (37) | 25.8 (52) | - |
| who waits | CPU for the PVR | PVR | PVR | PVR | PVR | vertical blank |
| elapsed | 44.5 | 67.4 | 47.3 | 110.5 | 116.1 | 38-40 |
| perf line: updates/s, pictures/s | 22, 22 | 14-21 by the second, same | 21, 2.6 | 9, 9 | 8.6, 8.6 (5-11 by the second) | 25.5, 3.2 |
| console | 17.9 | 19.9 | 19.9 | 5.9-10.9 | 5.9-10.9 | 5.9-10.9 |

The console ran with Frame Skip off (or drew every update for another reason): the tutorial's 5.9-10.9 is the model's 5-11 with
the skip off, and neither 25.5 updates nor 3.2 pictures per second with Auto. With the skip off "updates" and "pictures" are the same number.
Why it was off is not known: Auto is the default, but the setting lives in the save's old vibration byte (dc_fskip_menu.c), so a save
with vibration off, or the menu, turns it off.
Auto cannot find a fit where an update takes two fields (33.37 ms > its 33.0 ms limit, `fs_auto_n`): it always ends at 1 of 8.
Chip talk: the 46 ms of page copies are the largest single cause in any window (hw-adstall2).

Where the model is short: the title. 55.7 ms measured against 44.5 estimated: the PVR needs about 1.25 times pvr_fill's estimate there.

### Ranking, ms per drawn update, skip off (hw-model; f88a662d)
Function groups of four windows (24 updates each; Dragon Road 900 fields into the run, night = 0x3C):

| group | tutorial prompt | tutorial run | Dragon Road | night 0x3C |
|---|---|---|---|---|
| mesh vertex kernels | 31.0 | 30.3 | 47.8 | 30.8 |
| per-batch glue: constants, sphere, tail | 4.9 | 5.1 | 10.3 | 8.0 |
| near-plane clipping | 6.1 | 5.9 | 5.6 | 4.6 |
| VIF1 parse, native mesh packets | 6.6 | 7.3 | 10.7 | 7.9 |
| converted vertices to TA lists | 12.0 | 11.3 | 24.2 | 17.3 |
| GS state to PVR header | 2.8 | 2.4 | 5.7 | 4.8 |
| GIF / GS packet parse | 4.7 | 4.0 | 6.8 | 5.3 |
| texture and CLUT uploads, views | 5.8 | 5.2 | 12.3 | 12.7 |
| DMA chain, packet building | 3.7 | 2.8 | 5.9 | 4.8 |
| sound, IOP, threads, interrupts | 5.8 | 6.1 | 11.3 | 9.3 |
| paging: zram, L2, peeks | 0.8 | 0.8 | 5.0 | 6.3 |
| game code | 14.7 | 22.3 | 22.8 | 21.9 |
| memcpy, mesh cull, perf line, other | 11.6 | 12.5 | 19.0 | 16.2 |
| total | 110.5 | 116.1 | 187.3 | 149.9 |
| TA vertices | 9,350 | 8,570 | 24,300 | 12,200 |

No function costs more than 10 ms, and stalls and latency are two thirds of every group: single functions do not add up to the goal.
What could (estimates, not measured):

| cut | tutorial prompt | tutorial run | Dragon Road | night 0x3C |
|---|---|---|---|---|
| now | 110 | 116 | 187 | 150 |
| meshes stored as PVR strips at build time, one transform and light loop straight into the TA (guess: 250 cycles a vertex with its stalls), instead of the first six groups | -52 | -52 | -74 | -58 |
| no texture upload in a steady scene (hw-upload2) | -5 | -4 | -11 | -12 |
| no PS2 packets built and parsed for those meshes | -5 | -4 | -8 | -6 |
| sound and threads: cost per second, shrinks with the update (hw-sys took 0.5) | -3 | -3 | -7 | -5 |
| paging | 0 | 0 | -3 | -3 |
| half of the game code as native C | -7 | -11 | -11 | -11 |
| left | 38 | 42 | 73 | 55 |

So 33 ms with every update drawn is out of reach in Dragon Road and night 0x3C even with all of it, and just missed in the tutorial;
Dragon Road also needs about half the vertices. A skipped update costs 10-13 ms at the prompt and 21-24 ms in the run today: drawing one of two
would bring the tutorial to about 33 ms on average.

### Calibration on the bench-disc photos, 2026-12-22 (disc b3ae3c91)
Model = cache simulator with OVERHEAD 4, runs `t_*_base` (hw-int before hw-direct); 200 MHz; ms per game update. Console CPU = U - P - C of the photo's perf line. Stages: DR Dragon Road, CE Cool Edge, WI Windmill Isle, RR Rooftop Run, AS Arid Sands.

**One rule for page copies:** C is taken out of the console time and the copies out of the model, in every photo. Model copies = 8.7 ms per ms of uncached stall above the stage's copy-free level; 8.7 comes from two CE perf lines of the same emulator run (C127, C177),
single page-ins suggest 11, which would lower the two CE rows and WI 1.47 s by up to 4 ms more.

| photo | console CPU | model | copies taken out of the model | model without copies | raw error | fitted (OVERHEAD 10) |
|---|---|---|---|---|---|---|
| DR title card (rows picked by scene) | 101.1 | 82.1 | 0 | 82.1 | -19 % | -7 % |
| DR countdown "1" | 210.3 | 189.3 | 0 | 189.3 | -10 % | +3 % |
| DR GO!, 0.23 s | 225.8 | 196.1 | 0 | 196.1 | -13 % | 0 % |
| DR 2.43 s by race clock (not in the fit) | 229.5 | 182.1 | 0 | 182.1 | -21 % | -9 % |
| DR 2.43 s by scene (not in the fit) | 229.5 | 201.6 | 0 | 201.6 | -12 % | +1 % |
| CE countdown "2" | 68.0 | 60.1 | 0 | 60.1 | -12 % | 0 % |
| CE GO!, 0.33 s | 131.7 | 117.3 | 0 | 117.3 | -11 % | +1 % |
| CE 3.93 s | 111.4 | 106.3 | 13.1 | 93.2 | -16 % | -5 % |
| CE 4.70 s | 105.6 | 98.6 | 13.8 | 84.8 | -20 % | -9 % |
| WI countdown "2" | 92.9 | 83.5 | 0 | 83.5 | -10 % | +3 % |
| WI GO!, 0.40 s | 173.4 | 155.9 | 0 | 155.9 | -10 % | +2 % |
| WI 1.47 s | 169.6 | 175.3 | 12.8 | 162.5 | -4 % | +9 % |

DR 2.43 s: the photo has Sonic under the red gate (24,000 vertices in the model there); at that clock the emulator run is already past it (20,700). No emulator picture shows the gate, so the scene match is a judgement: both figures are given, neither is fitted.

**Fit:** the model is 4-20 % low. OVERHEAD about 10 (9-12, depending on the photos used) removes the mean error, rms 5.0 % over 10 photos (5.5 % with DR 2.43 s by clock). It is an effective factor for the total, not a measured latency: one uniform factor of 1.14, or 1.7 x
the FPU / register latency, fits equally well (rms 5.1 %). `cachesim.cpp` keeps 4.

**Code layout is not the cause.** The traces of hw-int 201d12f4 replayed on the disc's own ELF (its .text, .rodata and .data are byte-equal to the disc's 1ST_READ.BIN) and on the ELF of the model runs (`order_text.py --check`, no emulator run):

| trace | I-misses: disc / model ELF | D cost: disc / model ELF |
|---|---|---|
| Dragon Road start | 545,114 / 549,839 (-1 %) | 613,646 / 631,501 (-3 %) |
| tutorial at the prompt | 322,965 / 348,144 (-7 %) | 302,028 / 316,579 (-5 %) |
| tutorial, run forward | 343,459 / 370,993 (-7 %) | 346,724 / 355,331 (-2 %) |

The disc's older order file is no worse than the refreshed one on the newer code; it would make the gap 1-2 ms larger, not smaller. Limits: layout only (functions moved by name, 5-8 % of the instructions in functions of another size), no CE or WI trace. Of the older code, only
hw-sys has a figure: about 1.2 % (0.46 of 37.5 ms), used in place of the guessed 2 %. Left as candidates: memory latency, FPU latency, bus contention by DMA / PVR, page-fault work outside C. The photos cannot tell them apart.

**ms per update at GO! (RR 2.0 s, AS 0.6 s).** Issue, latency, I, D = raw model shares scaled by the fit, NOT calibrated groups. "TA wait" and C are read from the photo.

| stage | issue | latency | I | D + uncached | TA wait (P) | C | disc: sum (photo) | hw-int b8e72cc41 | all streams, no page copies | page copies on top |
|---|---|---|---|---|---|---|---|---|---|---|
| DR | 68 | 38 | 70 | 49 | 8 | 25 | 258 ±26 (259) | 235 ±28 | 147 ±30 | 0-25 |
| WI | 57 | 32 | 54 | 35 | 6 | 0 | 183 ±18 (179) | 170 ±20 | 118 ±25 | 0-11 |
| CE | 43 | 25 | 38 | 27 | 5 | 4 | 142 ±14 (140) | 133 ±16 | 93 ±18 | 0-8 |
| RR, no model | 51 | 28 | 48 | 32 | 6 | 60 | made to equal the photo, 224 | 213 ±30 | 106 ±35 | up to 60 |
| AS, no model | 59 | 33 | 55 | 37 | 6 | 28 | made to equal the photo, 217 | 205 ±30 | 123 ±35 | 16-28 |

RR and AS: the photo's CPU time split by WI's shares, so they check nothing; their stream gain is WI's (31 %). hw-int: only DR's hw-direct gain is paired (-17.3 raw); WI -10, CE -6, RR / AS -8 are estimates; C is kept from the photo. Streams in DR: hw-strip -56.5 raw (it replaces
hw-direct's A1) and half of hw-drawdist's -28.1. **33 ms is not reached in any stage.** CE's page copies may be worse now: the newer build copies 12-22 ms per update in the emulator where the disc's photos show 0-8.
C is wall time in `cold_fill`, preemption included; it overlaps D, never add them. RR: C 267 ms/s, D at most 128 of it, so about 139 is copying and decoding (not a lower bound). TA wait: about 0.3 us per TA entry fits DR and WI, but is low for CE (1.4 against 3.8 ms at 4.7 s).

**Largest items after the streams (estimates, ±30 %; DR / WI / CE / RR / AS):** vertex path the strips leave 40 / 31 / 26 / 31 / 34; game code 26 / 16-25 / 17 / 21 / 23; code page copies 0-25 / 0-11 / 0-8 / 60 / 16-28 (first in RR, second in AS); PS2 packets and GS state 21 / 12 / 12 / 15 / 15;
texture upload identification 11 / 5 / 5 / 8 / 8. CE's countdown also waits 22 of 90 ms for the PVR (disc without hw-fill).
**Error:** totals ±10 % (single photos -9 to +9 % after the fit), groups at least ±20 %. To settle it: the page-in count beside C on the next disc, and a RAM / VRAM line-fill timing on the console.

## Physical-DC checks needed
TMU1 sampling rate and ISR overhead; SCIF at SCBRR2 = 0 (profiler dumps); FPU double results under KOS FPSCR (DN=1,
PR switching) for the soft-float fast path; all timings and ratios above (emulator); serial busy-wait cost.

## Translator code size and float returns (from src/prof/patches/*.md)

Patch and note files named in this document that are no longer in the tree are in git history (9a988fe64).

**Code-size wins in the build (proposals for the lead; build-snap 93fa61db)** (mips2c_codesize.md)

.text is 12.21 MiB (tools/prof/codesize.py). mips2c translations are 7.87 MiB of it (64.5 %, 12,326 functions);
VU code 2.50 MiB; decomp 1.41 MiB.

**P0: float returns (f0) of binary-translated functions are dropped; make_dp loses the double fraction** (float_return.md)

Patches (against the current tree incl. the lead's uncommitted soft-float edits; apply in this order):
1. `float_return.patch` — tools/argmask.py column 6 `f` + tools/mips2c.py FRET.
2. `argmask_struct_spill.patch` — tools/argmask.py local-spill rule (on-stack struct).
Then `mips2c_trace_argsp.patch` (size/speed, mips2c_codesize.md) and `softfp_asm_c.patch` (ASM_C=1 soft-float
replacements, softfp_abi.md). All four apply in sequence with `patch -p1` from ports/dreamcast (checked).

**Diagnostic overhead in the measured windows (proposals, owner: lead/platform)** (diagnostics.md)

Boot window of build-snap 93fa61db (docs/SH4_PERF.md, flycast RAM32, 7635 non-idle samples): 21.8 % of non-idle
CPU goes to diagnostics. These numbers are emulator-measured. Both costs also exist on hardware, because
scif_write busy-waits on the FIFO at the programmed baud whether or not a cable is attached.
