# SH4ZAM adoption (Dreamcast port)

This page records where SH4ZAM (third_party/sh4zam, upstream gyrovorbis/sh4zam ccc83b3, MIT) is used in the port, where it was rejected, and why. The evidence is the b49d Dragon Road profile window, measured on Flycast, unless a number is marked est. (estimate).

## Evidence base
| quantity | value | label |
|---|---|---|
| Run | build-deck/b49d_dr/serial.txt + build/prof_b49d.elf, fields 7950-9750 (windows 13-14), PROF=1, Steam Deck | Flycast |
| Busy samples | 9,453 (excludes idle and profiler) | Flycast |
| Time | 11.3 s sampled, 20.4 s real (10 frames x 122.3 vblanks) | Flycast |
| IRQ-masked, unsampled time | about 45% of real time (zram/DTLB-miss service). Each masked span leaves one deferred sample at the faulting PC | est. |
| zram CPU | 364-478 ms/s (serial lines 5465-5963) | Flycast |
| Command | `python3 tools/prof/symbolize.py build-deck/b49d_dr/serial.txt build/prof_b49d.elf --fields 7950-9750 --top 80 --callers 6` (after `. ./env.sh`) | |

## Build recipe
| step | command / rule |
|---|---|
| Source | AGENTS.md option 3: the whole library in third_party/sh4zam, synced with third_party/sync_sh4zam.sh, upstream commit in third_party/sh4zam.UPSTREAM. Commit all three; no local edits. There is no kos-ports tree, so option 1 is not available |
| Makefile rule | `$(SHZ_LIB)` (build/obj/third_party/libsh4zam.a), rebuilt when third_party/sh4zam.UPSTREAM changes: `kos-cmake -S third_party/sh4zam -B build/third_party/sh4zam -DCMAKE_BUILD_TYPE=Release`, `cmake --build ... --target sh4zam -j2`, copy the archive. No install step (headers are read from the tree; an install would need explicit LIBDIR/INCLUDEDIR, since kallistios.toolchain.cmake otherwise targets the read-only $KOS_BASE/addons) |
| Consumers | Per object (Makefile `SHZ_CFLAGS`): `-isystem third_party/sh4zam/include -DNDEBUG` on dc_memfast.o and dc_ee_math.o; without -DNDEBUG the inline asserts pull in `___assert`. dc_memfast.o adds `-fno-builtin -fno-tree-loop-distribute-patterns` |
| Link | `OBJS += $(SHZ_LIB)`; the dependency include reads only the `.o` entries of OBJS (make would otherwise parse the archive as a makefile). Archive members stay in hot .text (coldsplit pages only game and vu1 objects) |
| Superseded, deleted | tools/audit/patches/sh4zam_wip.patch (stale Makefile hunk reverted the COLD rule; Debug cmake kept the asserts; site edit in iop_env.c), dc_memcpy_movca (src/dma, unused) |

## Constraints
| constraint | SH4ZAM rule | port fact (source) | verdict |
|---|---|---|---|
| FPSCR PR/SZ | FMOV.D routines need SZ=0 and PR=0 on entry, toggle SZ with fschg and restore it | EE threads run 0x00040001 (src/main.c:46). KOS C exception/IRQ handlers run with FPSCR=0 (entry.s: `lds 0x300000`, then frchg and fschg; verified). GCC -m4-single code has SZ=0 at every call. SZ=1 asm (vram_copy, VU1 kernels) never calls C | OK |
| FPSCR FR | Memory routines only move bits. xmtrx/FTRV routines need FR=0 | FR=0 in threads and in handlers | OK |
| RM/DN, precision | Moves are bit-exact. FSQRT follows RM/DN. FTRV/FIPR are fused (up to 3.8 ulp of sum\|Mv\|, 120-164 of 364 cases differ; docs/VU1.md "FTRV bound"). fsca: 2^-16-turn quantisation, 4.77e-7. fsrra: relative error under 2^-21 | Translated code uses -ffp-contract=off with separately rounded RZ mul/add (EE rule). Physics must match the current build | memory ops and shz_sqrtf: OK. FTRV/FIPR/fsca/fsrra: not used |
| XMTRX ownership | memcpy128_sh4_ saves and restores XD0-14 on an 8-aligned stack. memcpy32 and memset8 use the front bank with declared clobbers. `*_xmtrx` variants do not save | irq_context_t holds fr[16] + frbank[16], saved on IRQ, exception and thdswitch. dc_ps2k async preemption copies the whole context. VU1 native skinning uses the XF bank | OK. Never use `*_xmtrx` variants or cache XMTRX across calls |
| Alignment | memcpy32/128: dst 32-aligned (the dispatcher prelude handles this), src 8-aligned. memcpy4: src 4-aligned. memset8: dst 8-aligned, n % 8 == 0 | Enforced by the dc_memfast predicate (memcpy: src AND dst 4-aligned, so after the prelude src is 8- or 4-aligned; other relative alignments would end in SH4ZAM's 16-bit/byte loops); otherwise newlib | OK |
| FPSCR at run time | fschg with PR=1 is undefined | dc_memfast reads FPSCR (`sts`) after the address checks: FR, SZ or PR set -> newlib | OK (memfast_eq FPSCR cases) |
| Address class | movca.l writes garbage to a line, then the routine fills it. FMOV.D makes 64-bit accesses | Every P0 mapping in the port is RAM (dc_psmem.c direct/anon/alias/SPR, .cold). P1/P2 area 3 = RAM. VRAM (area 1), TA (area 4), G2/AICA/registers (area 0), P3 and P4/SQ are excluded | Fast path only for P0, or P1/P2 with (a & 0x1C000000) == 0x0C000000 |
| Overlap, store order | Overlapping buffers are not allowed. memcpy128 copies 128 B blocks from the end, downwards | VA-overlapping ranges go to newlib. Aliased psmem views cannot be detected (undefined for newlib too). The SIF copy runs in iop-timer (PRIO_DEFAULT-2), above ps2 threads (PRIO_DEFAULT), so EE readers never see it half done | OK |
| PREF reach | memcpy128 prefetches up to 128 B below src. memcpy32 prefetches one line past the src end when fewer than 128 B remain | If PREF translates through the UTLB on P0 (believed from the SH7750 manual, not verified; Flycast does not model it), a prefetch could page in a neighbouring ANON page or fault on an unmapped VA | For a P0 src, require (S & 0xFFF) >= 128 and S+n+31 on the same 4 KiB page as S+n-1. Drop this guard once real hardware shows it is unnecessary |
| Residency | Out-of-line code must be present at run time | zram copies run inside the DTLB-miss handler (IMASK=15). cold_fill and the IRQ paths call memcpy | Wrapper and libsh4zam must be hot .text (0x8c...). Check with nm |
| Debug interplay | none | WATCH= builds already define __wrap_memcpy/__wrap_memset (src/platform/dc_watchsw.c, Makefile WATCH_WRAPS) | dc_memfast's __wrap_* are weak; the watch wrappers call dc_memfast_cpy/set |

## Adoption table
| # | item | where | measured share | SH4ZAM API | constraint check | decision | test | A/B status |
|---|---|---|---|---|---|---|---|---|
| P1 | Library build + link (enabler) | Makefile; third_party/sh4zam (option 3) | n/a | libsh4zam.a + headers | Hot .text; -DNDEBUG; whole-library copy | integrate | Clean build from empty build/obj/third_party; nm shows shz_* at 0x8c...; no ___assert reference | n/a |
| P2 | Shared memcpy/memset dispatch (`--wrap`) | new src/platform/dc_memfast.c; GAME_WRAPS += memcpy memset | 8.31% busy = memcpy 6.44% + memset 1.87% (Flycast) | shz_memcpy (memcpy32 / memcpy128_sh4_ / memcpy4), shz_memset8 | All rows above. Predicate (src/platform/dc_memfast.h): memcpy src and dst 4-aligned, n>=256 when (s-d)%8==0 (FMOV.D blocks), n>=512 when (s-d)%8==4 (memcpy4), no overlap, RAM class, P0 PREF guard; memset n>=64, dst 8-aligned, n%8==0, RAM class; FPSCR FR/SZ/PR clear | integrate | memfast_eq (SH-4, Flycast): 2.13 M cases, 0 mismatches; memfast_pred (host): 174 table + 40 M random, 0 fails | see Results |
| P3 | Translator: VU0 4-term MULA/MADDA chains to FTRV | tools/mips2c.py vu0() | 0.05% busy for all 70 VU0-user units (Flycast) | shz_xmtrx_load_4x4 + shz_xmtrx_transform_vec4 | Not RZ-exact; XMTRX is per thread while VF registers are global | reject (share, inexact) | — | — |
| P4 | Translator: 3-term chains and FIPR dot shapes | mips2c VU0 units (35 three-term, 4 dot3, 0 dot4) | inside P3's 0.05% (Flycast) | shz_fipr, shz_vec4_dot | Fused, inexact; upstream also leaves SHZ_SH4_DOT_FIPR off | reject | — | — |
| P5 | Translator: lqc2/sqc2/qmtc2/qmfc2 as fmov.d pairs | mips2c.py:762-772 | inside 0.05% (Flycast) | none for 16 B | Exact, but already inlined | reject (no gain) | — | — |
| P6 | Translator: vdiv/vsqrt/vrsqrt to fsrra | mips2c.py:777-784 | 0 samples (Flycast) | shz_inv_sqrtf_fsrra, shz_divf_fsrra | Approximate; feeds Q in physics | reject | — | — |
| P7 | Scalar COP1 chains and decomp vector math to FIPR/FTRV | mips2c COP1; decomp -ffp-contract=off | FP arithmetic 0.33% busy (est., density-weighted); 0.98% in functions with >=10% FP instructions (Flycast) | shz_vec4_dot, shz_xmtrx_* | Inexact against RZ separate rounding; would change physics | reject | — | — |
| P8 | Translator: 64 B incoming-args memcpy (`memcpy(frame+208, dc_mips_argsp, 64)`) | mips2c emit, 70 units | 0.08% busy (func_00289BA0, 8 samples; Flycast) | shz_memcpy4_16 | Exact, 4-aligned | reject (share; tools/mips2c.py is in flight) | — | — |
| P9 | Translated VU1 programs vu1c_* with FTRV | build/vu1/gen (vu1c.py --ftrv) | 0 samples (Flycast) | XMTRX/FTRV | Inexact (docs/VU1.md) | reject | — | — |
| P10 | __wrap_sqrtf to shz_sqrtf | src/platform/dc_ee_math.c | 0 samples (Flycast); per call 1.64 us to 0.12 us (Flycast shzbench) | shz_sqrtf (inline FSQRT) | Exact under RZ/DN: sqrt_eq; shzbench 6,640,982 inputs, 0 unexplained diffs. A denormal \|x\| now gives 0 (the EE result) | integrate | tests/audit/fpsem/run.py sqrt_eq | batch gate (no-regression only) |
| P11 | FSCA/FSRRA libm (sin/cos/rsqrt/div) | game libm, platform math | 0 samples (Flycast) | shz_sincosf, shz_*_fsrra | Approximate on gameplay paths | reject | — | — |
| P12 | Store-queue copies | gs_pvr TA paths, dc_dma | 0.05% busy ta_* (Flycast) | shz_sq_memcpy32 | Needs QACR and sq_lock (KOS PVR owns the SQs) | reject | — | — |
| S1 | SIF status-block copy, 12,416 B per call | src/aica/iop_env.c:247 IMP(sifman_7) | 3.96% busy (374 samples, Flycast); copy part about 180 samples (est.) | via P2: memcpy128 (src 64-aligned, dst 256-aligned, 97 x 128 B) | P1 src, so the PREF guard does not apply. Descending order is invisible to EE threads (priority) | integrate via P2 (no site edit) | P2 tests | batch gate |
| S2 | DTX packet copy, 0x880 B | src/platform/dc_rna.c:333 | 1.52% busy (Flycast) | via P2: memcpy128 (pk aligned(32)) | src is P0 ANON: alignment and PREF guard checked at run time | integrate via P2 | P2 tests | batch gate |
| S3 | DTX reply clear, 0x840 B | src/platform/dc_rna.c:335 | 0.96% busy (Flycast) | via P2: memset8 | Needs ee 8-aligned (eewk 64-aligned per log, est.) | integrate via P2 | P2 tests | batch gate |
| S4 | inflate fast-table fill, `memset(h->fast, 0xFF, 0x800)` | src/platform/dc_inflate.c:48 (build) | 0.62% busy (59 samples, Flycast) | via P2: memset8 | dc_inflate_huf is 2,720 B (multiple of 8); fast is at offset 0, so the ctx must be 8-aligned (guaranteed in the header) | integrate via P2 + alignment guarantee | Inflate output hash on every DCZ stream / COLD page | batch gate |
| S5 | zram gather/scatter, about 19 KB per op | src/mem/dc_zram.c:312/:323 (DTLB-miss context) | unsampled; about 2.7% of real time (est.: 185 ops/s x 19 KB x 7.55 ns/B) | via P2: memcpy128 (2 KiB blocks, aligned scratch) | FPSCR 0, all FP registers saved at entry, P1 buffers, +80 B kernel stack; wrapper must be hot | integrate via P2 (no edit to the owned file) | P2 tests | batch gate (zram "store/restore us avg") |
| S6 | Cold-code L2 VRAM-to-RAM copy | src/mem/dc_cold.c:90 vram_copy | 5.62% busy (531 samples, Flycast) | memcpy128 | Already does 64-bit FMOV.D with IRQs masked per 256 B. memcpy128 does not mask, costs about 45 instructions to enter and exit, and its PREF does nothing on uncached VRAM | reject (no Flycast gain; breaks the mask contract) | — | — |
| S7 | VU1 native pass 2 (vu1n_p2l_PI 0.38% + vu1n_p2_PI 0.12%) | src/platform/dc_vu1_native_sh4.c | 0.50% busy (Flycast) | FTRV, FSRRA | Hand asm; FTRV disabled for exactness (DC_VU1N_FTRV) | reject (reopen if VU1 kernels reach >=2% busy, or after FTRV is measured on hardware) | — | — |
| S8 | VU1 library-path C drivers | src/platform/dc_vu1_native.c lib_path/lib_emit/lib_clip | 0.77% busy (Flycast) | none | Integer, compare and copy work | reject | — | — |
| S9 | strcmp (newlib byte loop for unequally aligned strings, call setup) | src/platform/dc_strfast.c: the link's only strcmp (defined before libc; the EE alias sdk_map 0x00681890 lands on it) | 0.88% busy DR (Flycast); 5.7% of the b51 title (2,866 of 49,868 samples, a third in the byte loop) | none (no string API): hand SH-4, CMP/STR zero test, shifted word loop for unequal alignment | Exact (newlib's unsigned byte difference); reads only aligned words up to the NUL | integrate (2026-12-13, sh4zam batch 4) | tests/mem strfast_eq (SH-4, 2.56 M cases + link check), strfast_host (algorithm, guard pages, 20 M) | batch gate |
| S10 | Game struct copies, 24-64 B | func_0028D690, func_001FF1D0, func_00289BA0, func_00538210, ... | 0.58% busy (55 samples, Flycast) | none useful | n < 128 goes to newlib in P2 | reject | — | — |
| S11 | VIF UNPACK qcopy | src/platform/dc_vu1.c:367 | 0.34-0.5% busy (Flycast) | shz_memcpy8 (identical code) | VIF src only 4/8-aligned, so memcpy32/128 cannot be used | reject | — | — |
| S12 | libgcc 64-bit integer division and shifts | IMP_thbase_34/40, timer_main, __lshrdi3 | 0.47% busy (Flycast) | none (integer) | n/a | reject (handed to the timer owner) | — | — |
| S13 | Hot code with no SH4ZAM operation: dc_ps2k_thread 12.1%, inflate_lin 4.7% (overlapping LZ copies), ps2_syscall 3.5%, build self 2.8%, sndfi_call 2.1%, dc_ps2k_intc 2.1% | platform | as listed (Flycast) | none | Control and integer work | reject | — | — |

## Results (2026-12-13)
### Differential tests (exactness)
| test | scope | result |
|---|---|---|
| tests/mem/memfast_eq.c + memfast_probe.s (SH-4 ELF, Flycast; `make -C tests/mem memfast`) | P1, P2 and P0 views; memcpy n 0-512 x src/dst offsets 0-31 (P1; 32x9 on P2/P0), n 0x880, 12,416, 2048+-40, 32 KiB, 64 KiB, random log-uniform n up to 64 KiB (20,000 P1, 2,000 P2/P0); memset same sizes, c 00/FF/A5/random; guards 160 B before, 64 B after, return value. Probe: FPSCR, fr12-15 and the XF bank unchanged; path (fr0-11 touched) == predicate. FPSCR 0x00040001/0/1/0x40000 fast, PR/SZ/FR set newlib. Overlap, VRAM, AICA, TA, P3, SQ, P4, registers: newlib. All of it again under TMU1 at 10 kHz (handler: fschg/fmov.d + 256 B memcpy + 128 B memset through the dispatch, self-checked) | Final floors (256/512 B): 2,129,667 cases (59,025 on the FP block path), 0 byte mismatches, 0 path, 0 register errors; 572,668 IRQs, 0 bad. First run (128 B floors): same cases, 79,602 FP-path, 0 errors |
| tests/mem/memfast_pred.c (host) | 174 named rows (hot sites incl. P0 0x008B4F00, PREF page edges, area-3 edges, devices, overlap, wrap) + 20 M random (dst, src, n) near class edges vs an independent 64-bit byte-range model | 0 fails |
| sqrt_eq (W3; `tests/audit/fpsem/run.py` section 6 on the baseline ELF's linked newlib `__ieee754_sqrtf`, 232 B, on an SH-4 interpreter vs FSQRT under RM=01/DN=1) | every mantissa of 2 binades, 4,098 per other exponent, specials, NaN, negatives via fabsf, denormals | 18,887,080 inputs, 0 unexplained differences (fpsem test 0 failures). Only differences: 8,195 denormal \|x\| give 0 (FSQRT, = EE) instead of newlib's sqrt(denormal). New `__wrap_sqrtf` = `fabs; fsqrt; rts` (no errno call) |
| inflate (W4, `_Alignas(8)` on dc_inflate_huf.fast) | sizeof stays 2,720 (`_Static_assert`); host build of the new dc_inflate.c/.h, tests/gdrom/host_inflate.c: synthetic raw-deflate streams + every DCZ1 entry of a DC ONEPS2.AFS vs zlib | ALL OK (2,938 entries). Layout users: dc_inflate.c (stack ctx), cri_adxf_dc.c (static `ictx`): alignment only, no field moves |

### Dispatch cost against newlib (memfast_eq BENCH, Flycast, P1, src 32-aligned, ns per call)
| n | (s-d)%8 == 0 newlib -> memfast | %8 == 4 | %4 == 2 (newlib both) | memset 8-aligned |
|---|---|---|---|---|
| 16 | 232 -> 285 | 230 -> 285 | 385 -> 440 | 320 -> 365 |
| 64 | 590 -> 648 | 590 -> 645 | 685 -> 740 | 530 -> 503 |
| 128 | 1,070 -> 1,159 | 1,073 -> 1,865 | 1,089 -> 1,150 | 814 -> 620 |
| 256 | 2,035 -> 1,395 | 2,035 -> 2,325 | 1,890 -> 1,954 | 1,370 -> 864 |
| 512 | 3,959 -> 1,883 | 3,960 -> 3,248 | 3,494 -> 3,558 | 2,498 -> 1,341 |
| 2,048 | 15,507 -> 4,759 | 15,511 -> 8,790 | 13,091 -> 13,187 | 9,245 -> 4,224 |
| 12,416 | 93,453 -> 24,349 | 93,458 -> 46,060 | 78,100 -> 78,204 | 54,611 -> 23,848 |
| 65,536 | 492,667 -> 123,872 | 492,970 -> 237,910 | 410,245 -> 411,147 | 288,100 -> 123,337 |

First run used a 128 B floor for both memcpy paths: 128 B (both) and 256 B (%8==4) lost, so the floors are now 256 B / 512 B
(dc_memfast.h). Every call pays the wrap: about +55 ns for a call that ends in newlib (Flycast).

### A/B on the shared DR workload
Not run: the code-first sprint (docs/AGENT_RULES.md, 2026-12-13 16:20) replaced per-change A/B with the batch gate.
The dispatch reaches the hot sites with no site edits (S1-S5); the batch DR profile (bench.py + symbolize.py) shows
the copy-family split (memcpy/memset/fast_cpy/fast_set/shz_memcpy128_sh4_).

### Gates (variant)
Batch gate (lead): DR, stage 0x12, VMU save->reload, title_bgm.

## Below threshold
- adxf_refill memset 64 KiB (cri_adxf_dc.c:224), 0.20% (Flycast): covered by P2 (memset8); the file is not edited.
- rd_adxf memcpy (cri_adxt_dc.c:134), 0.16% (Flycast): covered by P2 when n >= 256 (512 if (s-d)%8==4) and src/dst are 4-aligned.
- nibcpy (aica_ast.c:70), 0.19% (Flycast): byte/nibble-aligned, so P2 falls back to newlib.
- tables memset 0.06%, upl_release 0.02%, func_0067EB10 0.06% (Flycast): no action. Sdk_map aliases resolve in syms.ld and bypass `--wrap`:
  the EE memset alias (0x0067ECC8, 1.9% of DR in b49) now names `__wrap_memset` (sdk_map; gamelink takes its argument
  row from the one C definition, dc_watchsw.c), so the translated callers reach P2 too.
- VU1 asm clipper 0.19% (Flycast): reject; no shared primitive; exact VU DIV order.
- GS-to-PVR vertex conversion 0.18% (Flycast): reject; already FSRRA(q*q). shz_invf_fsrra lacks the underflow guard.
- VU1 direct-TA pass 4, 0.06% (Flycast): reject; already FSRRA and MOVCA.
- MW soft-double fp-bit 0.31% (Flycast): reject; SH4ZAM has no double API.
- Translated fdlibm sin/cos, 0.04% (Flycast): reject; FSCA quantisation would reach physics and camera.
- Matrix4_Multiply 0.02% and VU0 micro programs 0.01% (Flycast): reject (see P3, P9).
- libm atan2f/asinf/atanf/powf/log10f, 0 samples (Flycast): reject; script-visible values.

## Scout claims corrected (checked 2026-12-13)
| claim | correction |
|---|---|
| build() memset is h->count (shz_memset2_16) | Disassembly at 8c015dda-de4 shows `memset(h->fast, 0xFF, 0x800)`, so the API is shz_memset8 |
| Handlers run FR=1 | KOS C handlers run with FPSCR = 0 (entry.s) |
| shz_memcpy goes straight to memcpy128 | It uses memcpy32 for the leading lines, then memcpy128 descending |
| Scout wrapper ram() accepts the hot sites | It rejected P0 window VAs (0x008b4f00): fixed in the predicate above |
| gdi_zam/gdi_zbase are ready for A/B | They are build-sh4/v48 images, older than b49d: rebuild |

## Survey 2026-12-23 (timing model of the retail console, ms an update: DR / EGB / CHN / TUT)
Where the time is: all FP arithmetic of an update is 5-6 ms and every vertex loop already uses FTRV; cache misses are ~45 of ~95 ms. What the
library can still give is mostly its way of moving and ordering data (MOVCA.L, SZ = 1 copies, loads under the latency), not its formulas.
Savings below are the estimates of the survey; results under the table.

| # | place | now | estimate | exact? |
|---|---|---|---|---|
| 1 | dc_strip.c near_batch + cut: masks in one asm loop, entries straight into the TA chunk (shz_memcpy32_1, shz_dcache_alloc_line) | 4.2 / 6.9 / 4.6 / 4.8 | -1.0 / -1.6 / -1.1 / -1.1 | drawing only, bounds in tests/vu1/near_eq.c |
| 2 | src/pvr ta_pass.h tz_pass, pvr_ta.c ta_opb_est (src/pvr owner: measured, no gain, not taken, PERF_STUDIES.md) | | -0.9 / -1.6 / -0.9 / -0.4 | |
| 3 | (dropped) dc_strip.c planes: FSRRA for 8-10 FSQRT a packet, only with a proof that no strip drawn today is dropped | 1.3 / 1.1 / 1.0 / 0.5 | -0.3 / -0.3 / -0.25 / -0.1 | culling |
| 4 | dc_skin_sh4.c dc_skin_p, dc_skin_c: order | | -0.3 each | yes |
| 5 | dc_strip.c tests(): next plane loaded under the FIPR | | -0.25 / -0.3 / -0.25 / -0.15 | yes |

Results, items 1, 4, 5 and the vertex loops dc_strip_f / _n put in order for the manual's FLOAT lock (hw-zam).  Cycles a TA entry, whole bench
(tests/vu1/stripbench.sh in the cache simulator with the corrected FPU stages; g0 g1 h1 j0: stage meshes with the camera inside):

| corpus | g0 | g1 | h1 | j0 | lit | skinned |
|---|---|---|---|---|---|---|
| before | 599 | 559 | 747 | 424 | 334 | 240 |
| after | 527 | 485 * | 682 | 346 | 295 | 234 |

(* before the last fix of the vertex loops.)  A run holds a broken number of rounds: +- 3 %.

In a scene (Deck, 780beb498 against ac97e71be, tools/prof/ab.py --state, timing model with the old FPU stages; ms an update, median of the pairs):

| scene | pairs | game thread | busy | issue | latency | I-cache | D-cache |
|---|---|---|---|---|---|---|---|
| Dragon Road | 278 of 279 | -3.03 +-0.07 (mean -1.93 +-0.74) | -2.98 | -0.33 | -0.40 | -0.78 | -1.55 |
| EGB | 146 of 146 | -3.03 +-0.03 (mean -3.07 +-0.18) | -3.31 | -0.28 | -0.57 | -0.95 | -1.53 |

- Count on 1.7 - 2.1 ms of it: dc_strip*, dc_skin*, near_batch, cut and dc_near_m together 11.50 -> 9.44 (Dragon Road) and 13.84 -> 12.19 (EGB, both means of the run).  The
  rest is code nobody changed (-2.7 / -1.7): another layout, which the next text order can take back; only the chunk copy that is gone (shz_memcpy128 -0.16 / -0.25) is real.
- near_batch + dc_near_m + putp: 3.17 -> 1.92 in EGB.  Part of that work went to the vertex loops, which near_batch now calls: 16,541 -> 18,540 vertices an update.
- The old model has no FLOAT lock, so it shows the reordered vertex loops 3 cycles a vertex slower where the manual gives 2 - 3 less.  The new build in EGB on the
  corrected stages (fast emulator, ~/src/flycast-cachesim-f3/keep-lr): game thread 0.54 ms less than on the old ones, dc_strip_n 33.1 -> 29.2 cycles a vertex (issue + latency; the old loop
  30.0 on the old stages, more on the corrected ones), dc_skin_p -0.11 ms.  Both builds in EGB on the corrected stages: game thread
  -3.63 +-0.04 ms (median of 147 pairs; latency -1.27, I-cache -0.95, D-cache -1.47).
- Item 1: near_batch + cut + dc_near_m 154 -> ~105 cycles an entry (g0).  The entry loop now writes to the chunk, so its cache misses count there, not in the copy.
- Item 4: dc_skin_p 45 -> 32 and dc_skin_c 25 -> 13.5 cycles a vertex in the pipeline alone; with the cache 52 -> 48 and 28 -> 23: latency
  -12 and -10, but cache stalls +7 and +5.  dc_skin_n: 25 -> 21 possible, 0.07 ms, not done.
- Item 3 dropped: the FSQRTs cost 0.05 - 0.25 ms of latency; not worth a culling proof.
- Bytes of code (-O2): near_batch 1484 -> 1396, cut 1936 -> 1504, new spill 152, putp 124, dc_near_m 256; dc_strip_run (with tests()) 4072 -> 4112; skin and vertex
  loops the same.  .bss -1352.
- Same results: tests/vu1/near_eq.sh, old code against new on the SH-4 under both roundings, with and without a 10 kHz interrupt that uses the FP banks and purges
  the cache: sphere tests, skin and vertex loops bit for bit; near-plane entries bit for bit but the fog byte, one step in 6 of 96,404 (drawing only).
- Room: a cut triangle has at most 19 points (a plane leaves at most 3 n / 2 of n, whatever the coordinates and the rounding), 35 entries; `cut` counts its fan
  before it writes and goes to `aside` when that does not fit into the chunk.  A batch stays within NEAR_MAX (12 entries a triangle, a convex cut's most): a fan
  over that uses what the triangles before it left, or is not drawn.  9 and 10 points came only rounded to nearest, at the window's corners; rounded toward zero
  (the game) 8 at most in 9 x 10^8 random cuts there.
- MOVCA.L must be the first store to its line (a store in front is lost if the line leaves the cache in between): tools/movca_order.py checks our objects
  before each link (build/movca.ok keeps the contents found good).  Flycast has no operand cache; that the lines come out whole under interrupts is for a console to show.
- dc_skin_p reads 8 bytes past the last record, as before the reordering.

## Second batch 2026-12-24 (hw-zam; base hw-c17, corrected FPU stages, no stats, ab.py --state, game thread, median)
| change | EGB | Dragon Road |
|---|---|---|
| tz_pass (ta_pass.h) skips strips whose writer knows them to be far (w > 1.002: behind the largest depth the pass looks for, once 1.0 is found) | -1.99 +-0.10 ms (147 pairs; tz_pass 3.07 -> 1.36) | -2.23 +-0.08 |
| the rest of this list together, on top of it | -0.35 +-0.09 (I-cache -0.71, D-cache +0.73) | -0.51 +-0.14 (I-cache -1.16; dc_strip_run 3.46 -> 2.68, dc_strip_f 2.53 -> 1.98) |
| both together | -2.37 +-0.13 (147 pairs) | -2.76 +-0.13 |

- Vertex loops dc_strip_f / _n, dc_lit_f / _n: 1 / w = FSRRA(w w) (shz_invf_fsrra) for FDIV: 29 / 27 -> 25 / 22 cycles a vertex in the pipeline.  x, y, 1 / w within 3 float
  steps of the divide's in Flycast; a console's FSRRA may be one more step off.  All four loops and near_batch use the same, so layers over the same triangles still tie.
- Strip units of a batch (TA storage bound) come from the converter (upper byte of the packet's `z`), not from less() a batch.
- ta_opb_est: an object's box in pixels, four conversions an object for two a vertex; the loop in assembly: 41 -> 17 cycles a vertex.  It reads two entries ahead.  Same results on all finite coordinates.
- The room for a batch is asked of gs_pvr.c only when the last answer less the chunks taken since is below ROOM.
- dc_strip.c at -Os, range() and light() once, entries from a table: dc_strip_run 4444 -> 3036 bytes.  Code lines run per mesh, Egg Base: 82.8 -> 75.7.
- Not taken: the command word by SUBC without FSRRA (27 -> 27, 29 -> 28 cycles: the divide sets the pace); FSRRA in dc_skin_p (32 -> 28 cycles a vertex, 0.07 ms an update).  Earlier PREF of the vertex records
  (strip_run) and of the entry's line before MOVCA.L in the vertex loop: 517.7 -> 517.7 and 704.1 -> 704.1 cycles an entry on two corpora.
- A FSRRA of a console may differ from Flycast's in the last step: compare the picture of layered meshes (decals, two-pass glass) there.

## Third batch 2026-12-24 (hw-zam, same model)
| change | measured (game thread, median) |
|---|---|
| init of 61ab6261 / 7b747471 (environment map, near clip) native and noted (cf5368c33) | EGB -1.08 +-0.15 ms, Dragon Road -1.04 +-0.05, both bit-equal |
| skinned meshes with two layers: one pass writes both (0db40d6ba, `skin_two`) | boss mission 105 -3.16 +-0.06 (97 pairs matched by random state, none bit-equal); night fight 0x37: the runs went apart, no figure |

- `skin_two`: 5,205 second-layer vertices an update in that boss window, about 120 cycles saved for each: transform, lights and a third of the normals go.  Bench (42 meshes, mesh_corpus.py --state 3, functions of the strips only): 226 -> 114 cycles an entry, the same words.
- Not taken: the second layer made in a pass of its own from the first one's entries (188 - 201 cycles an entry against 185: they have left the cache by then); the first layer's lights
  kept for the second one (177 against 185, for 6 KB of .bss).
- The boss programs with a uv matrix (82b9cf29, dc3bcfb6) go the same way: 184 -> 106 cycles an entry, the same words (--state 1; pool 23c9a630 both).
  stripbench's `total` does not show this: a translated program of the corpus moves by 35 - 60 cycles between the two (the window is 2.8 rounds, not whole ones), and the stub's memmove adds 15.
- Final state (slices of 184 vertices a layer, matrices and constants kept between the slices of a mesh, all four skinned programs), 3caf59d24 against hw-c18 95d94d08f:

| scene | game thread, median | busy, median | pairs |
|---|---|---|---|
| stage 0x2E | -15.9 +-0.65 ms | 213.5 -> 195.2 (window) | 33 |
| boss mission 105 | -10.0 +-1.33 ms | 63.3 -> 51.4 (window) | 74, none bit-equal, 44 updates apart |
| Dragon Road | -0.05 +-0.02 ms | -0.21 +-0.09 | 296 bit-equal |
| Egg Base | +0.19 +-0.02 ms (I-cache -0.38, D-cache +0.50) | +0.01 +-0.14 | 146 bit-equal |
| night fight 0x37 | no comparable pairs | | |

  The base already had the environment-map programs in one pass (skin_env).  Egg Base's +0.19 was not traced (runs +0.22, dc_strip_n +0.18, D-cache).  4d628250f (matrices made again when the target's scale or offset
  changed) came after these discs: tests only, no run of the game.
- Read on 2026-12-24, no go below 1 ms in total: dc_skin_n 25 -> 21, dc_skin_p by FSRRA 32 -> 28, planes by FIPR + FSRRA, mc_next / nc_sphere: together about 0.3 ms
  at Dragon Road / Egg Base, 0.9 at 0x4E (estimates).

Rejected: Matrix4_Multiply 0.1 (game state, exact only); mc_planes 0.15; memcpy size floors 0.05; the P0 guard of dc_memfast.h stays (PREF
on a UTLB miss does nothing, so the copy would only lose its prefetch, but MOVCA.L does fault); FIPR / FTRV / FSRRA / FSCA in physics,
collision, scripts and animation the game reads: not exact.  Left out because the direct draw path (docs/PVR.md "Direct mesh draw") removes them:
nm_skin, mpg, VIF, nc_init, the packet builders.
