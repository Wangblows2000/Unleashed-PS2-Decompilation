# Sonic Unleashed Dreamcast port. Build: . ./env.sh && make -j6 gdi   (make run: boot in flycast)
TARGET  = build/unleashed.elf
# DIAG=1: boot diagnostics (src/platform/dc_diag_cd.c wrappers, heap descriptor watch); off in normal builds
DIAG   ?= 0
# WATCH=0xADDR (dev): UBC operand-write watch on one longword, logs pc/pr/value (src/platform/dc_mips_rt.c)
WATCH  ?=
# ADXFTRACE=1 (dev): src/platform/cri_adxf_dc.c logs every file open/read (AFS id, size) -- maps HEAP_ALLOC buffers to entries
# HEAPLOG=1 (dev): game heap owner log, "HL" lines every 2 s (src/platform/dc_heapcfg.c -DDC_HEAPLOG, func_000D54F0
#   wrapped) for tests/mem/heapws.py; +286 KiB .bss = ~4.5 fewer ANON frames, so never in gate or PROF timing runs
# VU1PROF=1 (dev): -DDC_VU1_PROF on dc_vu1.c / dc_vu1_native.c / dc_mips_rt.c: per-program VU1 profile, "VU1PROF:" lines
#   once per second from the watchdog thread (runs, native / handed-back batches, direct TA share, ns per GS vertex; docs/VU1.md)
# GS->PVR backend (src/pvr, docs/PVR.md; API src/platform/dc_gs_pvr.h; the v1 src/platform/dc_gs_pvr.c is deleted); its TA and
# texture DMA use the shared queue of src/dma/dc_dma.c (already in SRCS below).
SRCS    = $(filter-out $(if $(filter 1,$(DIAG)),,src/platform/dc_diag_cd.c) $(if $(filter 1,$(BENCH)),,src/platform/dc_bench.c) $(if $(filter 1,$(NOSTATS) $(BENCH)),src/platform/dc_crumb.c),$(wildcard src/*.c src/platform/*.c src/mem/*.c)) \
          src/pvr/gs_pvr.c src/pvr/pvr_ta.c src/pvr/dc_gfx_policy.c
SRCS   += src/dma/dc_dma.c   # dc_disc: GD-ROM DMA straight into PS2-mapped memory (weak refs; docs/GDROM.md)
SRCS   += src/prof/dc_hud.c   # always-on perf line (src/prof/dc_hud.c; legend there)
SRCS   += $(if $(FPUDETECT),src/fpu/dc_fpu_ee.c)   # dev: EE float-semantics trap detector (docs/ABI_AUDIT.md)
SRCS   += $(wildcard src/aica/*.c)   # AICA audio (docs/AICA.md)
SRCS   += src/movie/m1v_dec.c src/movie/dc_movie.c src/movie/dc_mwsfd.c   # CRI Sofdec replacement (docs/MOVIE.md; sdk_map.txt MWSFD block)
# BENCH=1 (dev only): on-console autoplay benchmark over act 1 of every area (src/platform/dc_bench.c, docs/HW_DIAG.md).
# BENCH_STAGES=0x06,0x12: subset (stage ids); BENCH_STAGES=boss: the nine bosses.
BENCH  ?= 0
# PROF=1 (dev only): SH-4 sampling profiler, src/prof/dc_prof.c (TMU1 interrupt, started by a constructor; prints a
#   PROF window to serial every PROF_PERIOD ms, or every PROF_FRAMES rendered frames when set; host side
#   tools/prof/symbolize.py, docs/SH4_PERF.md). Optional PROF_HZ (default 997). Not for release.
PROF   ?= 0
SRCS   += $(if $(filter 1,$(PROF)),src/prof/dc_prof.c)
# One profile (stock 16 MiB; the dev profile was removed 2026-12-09: +11 frames, no longer fits): -DDC_RELEASE compiles
# out main.c's self-tests and boot diagnostics; the showcase and its dc_adx player (256 KiB bss) are not linked.
SRCS   := $(filter-out src/showcase.c src/platform/dc_adx.c,$(SRCS))
# EXPDISC=1: experimental slim disc I/O (experimental_disc/README.md): its cri_adxf_dc.c replaces src/platform's
# (ReadNw completes before returning, no inflate worker / read-ahead / busy boost, 2 MiB commands) + 32-sector streams.
EXPDISC ?= 0
EXPDISC_SRCS = experimental_disc/cri_adxf_dc.c
ifeq ($(EXPDISC),1)
SRCS   := $(filter-out src/platform/cri_adxf_dc.c,$(SRCS))
endif
OBJS    = $(patsubst src/%.c,build/obj/%.o,$(SRCS)) build/aica/sndfi_gen.o build/vmu/vmuicon_gen.o $(if $(filter 1,$(EXPDISC)),$(patsubst experimental_disc/%.c,build/obj/expdisc/%.o,$(EXPDISC_SRCS)))
# SH4ZAM (MIT): third_party/sh4zam = the whole upstream tree (third_party/sync_sh4zam.sh, commit in sh4zam.UPSTREAM),
# built by its own CMake through kos-cmake, Release (-DNDEBUG: no ___assert). The archive sits under build/obj so relink
# snapshots carry it; its members stay hot .text (coldsplit pages game and vu1 objects only). docs/SH4ZAM_ADOPTION.md.
SHZ_LIB = build/obj/third_party/libsh4zam.a
OBJS   += $(SHZ_LIB)
# -fno-ipa-reference: GCC keeps irq_disable as a function of its own in some files, finds that it writes no static variable, and uses values read before
# the mask after it (the 0x4E hang: LZ() in dc_ps2k_thread.c lost its second test)
KOS_CFLAGS += -Isrc -Wall -fno-ipa-reference $(if $(filter 1,$(DIAG)),-DDC_DIAG=1) $(if $(filter 1,$(BENCH)),-DDC_BENCH=1) $(if $(WATCH),-DDC_WATCH_ADDR=$(WATCH)u) $(if $(DBGRING),-DDC_DBGRING) $(if $(SQCHECK),-DDC_SQCHECK) $(if $(WDDUMP),-DDC_WD_DUMP=$(WDDUMP)u) $(if $(PAD),-DDC_PAD -DDC_PAD_STR='"$(PAD)"') $(if $(FPUDETECT),-DDC_FPU_DETECT) -DDC_RELEASE $(if $(NOSTATS),-DDC_NOSTATS) $(if $(filter 1,$(EXPDISC)),-DDC_EXPDISC) $(if $(DEVHEAP),-DDC_DEVHEAP) $(if $(ADXFTRACE),-DDC_ADXF_TRACE)

# Build-variable stamp: changing DIAG/WATCH/SQCHECK/TRACE/... rebuilds what they affect (platform objects, game link).
# TRACE=0: translated functions skip the per-entry dc_trace store (dc_trace_dump in fault reports then shows nothing
# useful); default 0 since 2026-12-09 (the shipped setting; TRACE=1 is a debugging instrument). dc_mips_argsp is published
# only before calls whose callee may read incoming stack args (MIPS2C_ARGSP=sel; src/prof/patches/mips2c_codesize.md).
# .cold paging (always on since 2026-12-09; default since b10): the PS2 heap keeps its original extent (EndOfHeap 0x01F30000, DIRECT dc_vmem regions)
# and every heap config gets its PS2 TEMP size; boots need real TLB misses (flycast: FLYCAST_FULLMMU=1, as `make run`).
TRACE  ?= 0
export MIPS2C_TRACE = $(TRACE)
export MIPS2C_ARGSP = sel
CONFIG_VARS = EXPDISC=$(EXPDISC) DIAG=$(DIAG) WATCH=$(WATCH) DBGRING=$(DBGRING) SQCHECK=$(SQCHECK) WDDUMP=$(WDDUMP) PAD=$(PAD) FPUDETECT=$(FPUDETECT) TRACE=$(TRACE) DEVHEAP=$(DEVHEAP) ADXFTRACE=$(ADXFTRACE) VU1PROF=$(VU1PROF) GSDISP=$(GSDISP) PROF=$(PROF) BENCH=$(BENCH) BENCH_STAGES=$(BENCH_STAGES) HEAPLOG=$(HEAPLOG) NOSTATS=$(NOSTATS) PROF_HZ=$(PROF_HZ) PROF_PERIOD=$(PROF_PERIOD) PROF_FRAMES=$(PROF_FRAMES)
ifneq ($(MAKECMDGOALS),dist)   # make dist: only its inner make (release variables) writes the stamps
$(shell mkdir -p build; echo '$(CONFIG_VARS)' | cmp -s - build/config.stamp || echo '$(CONFIG_VARS)' > build/config.stamp)
endif

all: $(TARGET)

# GS -> PVR backend: no runtime texture conversion; textures come from the PVN1 native AFS leaves (build-time
# converter assets/tools/pvrtex). An upload without a record is logged as PVRTEX MISS (build-coverage bug).
# GSDISP=N (dev): src/pvr/gs_pvr.c display log ("GS-DISP:" lines: DISPFB/DISPLAY values and render targets of the
#   first N DISPFB writes); off by default (serial volume, docs/SH4_PERF.md)
build/obj/pvr/%.o: KOS_CFLAGS += -Isrc/pvr -Isrc/platform $(if $(GSDISP),-DDC_GSDISP_LOG=$(GSDISP))

build/obj/platform/dc_vu1.o build/obj/platform/dc_vu1_native.o build/obj/platform/dc_mips_rt.o: KOS_CFLAGS += $(if $(filter 1,$(VU1PROF)),-DDC_VU1_PROF)
build/obj/platform/dc_heapcfg.o: KOS_CFLAGS += $(if $(filter 1,$(HEAPLOG)),-DDC_HEAPLOG)
# native VU0 macro code: every MUL / ADD a separately rounded fmul / fadd (no fmac), inlined helpers included
build/obj/platform/dc_drawsub.o build/obj/platform/dc_matobj.o build/obj/platform/dc_gspacket.o build/obj/platform/dc_motion.o: KOS_CFLAGS += -ffp-contract=off -mno-ieee
build/obj/platform/dc_particle.o build/obj/platform/dc_orb.o build/obj/platform/dc_trail.o: KOS_CFLAGS += -ffp-contract=off -fno-math-errno -mno-ieee
build/obj/platform/dc_csdfast.o: KOS_CFLAGS += -ffp-contract=off -mno-ieee
build/obj/platform/dc_csddraw.o: KOS_CFLAGS += -ffp-contract=off -fno-math-errno -mno-ieee
build/obj/platform/dc_nncull.o: KOS_CFLAGS += -ffp-contract=off -fno-math-errno -mno-ieee   # flags of the translated units
build/obj/platform/dc_gamecut.o: KOS_CFLAGS += -ffp-contract=off -mno-ieee
build/obj/platform/dc_hkasample.o: KOS_CFLAGS += -ffp-contract=off -mno-ieee
build/obj/platform/dc_hkachunk.o build/obj/platform/dc_hkpose.o: KOS_CFLAGS += -ffp-contract=off -fno-math-errno -mno-ieee
build/obj/platform/dc_island.o: KOS_CFLAGS += -Os -fno-strict-aliasing -ffp-contract=off -fno-math-errno -mno-ieee
build/obj/platform/dc_proxyrest.o: KOS_CFLAGS += -Os -fno-strict-aliasing -ffp-contract=off -fno-math-errno -mno-ieee
build/obj/platform/dc_cast.o: KOS_CFLAGS += -Os -fno-strict-aliasing -ffp-contract=off -fno-math-errno -mno-ieee
build/obj/platform/dc_msgmap.o: KOS_CFLAGS += -Os -fno-strict-aliasing
build/obj/platform/dc_gskfeat.o: KOS_CFLAGS += -Os -ffp-contract=off -fno-math-errno -mno-ieee   # small: it runs between callees in an 8 KB code cache
# game-function natives == the translation, which gamelink builds with -ffp-contract=off -fno-math-errno (madd.s: product
# rounded, then the add)
build/obj/platform/dc_gamefast.o: KOS_CFLAGS += -ffp-contract=off -mno-ieee -fno-math-errno
build/obj/platform/dc_proxy.o: KOS_CFLAGS += -ffp-contract=off -mno-ieee -fno-math-errno   # the broadphase keys of dc_gamefast.c
$(SHZ_LIB): third_party/sh4zam.UPSTREAM
	rm -rf build/third_party/sh4zam
	kos-cmake -S third_party/sh4zam -B build/third_party/sh4zam -DCMAKE_BUILD_TYPE=Release > /dev/null
	cmake --build build/third_party/sh4zam --target sh4zam -j2 > /dev/null
	@mkdir -p $(dir $@)
	cp build/third_party/sh4zam/libsh4zam.a $@
# SH4ZAM users: -DNDEBUG (the inline asserts would pull in ___assert). dc_memfast.c: no compiler-made memcpy/memset call
# (it would re-enter the --wrap).
SHZ_CFLAGS = -isystem third_party/sh4zam/include -DNDEBUG
build/obj/platform/dc_memfast.o: KOS_CFLAGS += $(SHZ_CFLAGS) -fno-builtin -fno-tree-loop-distribute-patterns
build/obj/platform/dc_ee_math.o build/obj/platform/dc_strip.o: KOS_CFLAGS += $(SHZ_CFLAGS)
build/obj/platform/dc_quad.o: KOS_CFLAGS += -Os -Isrc/pvr   # as dc_strip.o: 2.2 KB, not 2.7
# code that runs once a mesh, draw or packet: its size decides, not its instructions (docs/SH4_PERF.md "Size of the native code"); gs_pvr.c keeps its loops at -O2 (#pragma GCC optimize)
build/obj/pvr/gs_pvr.o build/obj/pvr/dc_gfx_policy.o build/obj/platform/dc_vu1.o build/obj/platform/dc_vu1_native.o build/obj/platform/dc_ps2hw.o build/obj/platform/dc_gamefast.o build/obj/platform/dc_meshcull.o \
build/obj/platform/dc_nncull.o build/obj/platform/dc_drawsub.o build/obj/platform/dc_nntex.o build/obj/platform/dc_csddraw.o build/obj/platform/dc_csdfast.o build/obj/platform/dc_motion.o: KOS_CFLAGS += -Os
# the kernel, sound, file and heap services: no loop of weight in them (36 KB less code, 0.15 ms of I-misses)
build/obj/platform/dc_ps2k_thread.o build/obj/platform/dc_ps2k_intc.o build/obj/platform/dc_mips_rt.o build/obj/platform/dc_sprintf.o build/obj/platform/cri_adxlock_dc.o build/obj/platform/cri_adxf_dc.o build/obj/platform/dc_rna.o build/obj/platform/dc_rpc_mc.o build/obj/platform/dc_rpc_pad.o build/obj/platform/dc_cridtr.o build/obj/mem/dc_heapshadow.o build/obj/mem/dc_csdmemo.o build/obj/mem/dc_pvrmem.o build/obj/mem/dc_heaprel.o build/obj/aica/iop_env.o build/obj/aica/cri_adxt_dc.o build/obj/aica/aica_ast.o build/obj/dma/dc_dma.o: KOS_CFLAGS += -Os
build/obj/platform/dc_strip.o: KOS_CFLAGS += -Os   # its two run loops, 7.1 KB at -O2, 5.7 so: they share an 8 KB code cache with what they call
build/obj/platform/dc_memfast.o build/obj/platform/dc_ee_math.o: third_party/sh4zam.UPSTREAM
# Blocks no traced frame ran go behind the others of their function (src/mem/blocks.txt, tools/gccplugin/blkpack.cc,
# docs/BUILD_PERF.md "Rare blocks"). Not in KOS_CFLAGS: that is exported to gamelink, which decides per game unit.
# build/blkpack.so is empty where the plugin does not compile: the build goes on in GCC's own order.
BLKPACK = $(if $(shell test -s build/blkpack.so && echo 1),-fplugin=$(CURDIR)/build/blkpack.so -fplugin-arg-blkpack-list=$(CURDIR)/src/mem/blocks.txt)
# The last scheduling pass finds more pairs for the two pipes when neighbours do not reuse one register: -4 % of the native drawing code's cycles, flow graphs
# unchanged (docs/BUILD_PERF.md "Register names"). Not in KOS_CFLAGS either: gamelink has it in its own flags.
RENREG = -frename-registers
build/obj/expdisc/%.o: experimental_disc/%.c build/config.stamp
	@mkdir -p $(dir $@)
	kos-cc $(KOS_CFLAGS) -Isrc/platform -MMD -c $< -o $@
build/obj/%.o: src/%.c build/config.stamp build/blkpack.so src/mem/blocks.txt
	@mkdir -p $(dir $@)
	kos-cc $(KOS_CFLAGS) $(RENREG) $(BLKPACK) -MMD -c $< -o $@
build/obj/platform/dc_bench.o: KOS_CFLAGS += -Ibuild/bench
build/obj/platform/dc_bench.o: build/bench/bench_tab.h
build/bench/bench_tab.h: tools/bench/gen_bench.py tools/input/run_script.py tests/stage/stage_pad.py tests/input/game/common/boot_to_title.pad tests/input/bench/play.pad tests/input/bench/route06.pad build/config.stamp
	python3 tools/bench/gen_bench.py $@ '$(BENCH_STAGES)'
build/obj/prof/dc_prof.o: KOS_CFLAGS += -O2 -DDC_PROF_AUTO $(if $(PROF_HZ),-DDC_PROF_HZ=$(PROF_HZ)) $(if $(PROF_PERIOD),-DDC_PROF_PERIOD=$(PROF_PERIOD)) $(if $(PROF_FRAMES),-DDC_PROF_FRAMES=$(PROF_FRAMES))

# AICA audio (src/aica, docs/AICA.md): Sega SNDF driver SNDFI.IRX translated ahead of time to C (IOP side of the
# game's SNDF/SFSV/libsd RPCs). Generated code: no strict aliasing (MIPS register file in memory), warnings off.
GAME ?= $(HOME)/Desktop/game
# tools that read the PS2 BINs directly (overlays.py, argmask.py) follow GAME (comment on its own line: make keeps the spaces before an inline comment)
export UNLEASHED_GAME := $(strip $(GAME))
build/aica/sndfi_gen.c: $(GAME)/PS2ROOT/MODULES/SNDFI.IRX src/aica/tools/irx2c.py
	@mkdir -p $(dir $@)
	python3 src/aica/tools/irx2c.py $< $@ sndfi
build/aica/sndfi_gen.o: build/aica/sndfi_gen.c src/aica/iop_rt.h build/config.stamp
	kos-cc $(KOS_CFLAGS) -Isrc/aica -O2 -fno-strict-aliasing -w -c $< -o $@
# VMU save presentation (docs/VMU.md): the VMS file icon (BIOS file manager) and the VMU LCD emblem, rendered at build
# time from the game's own memory-card icon model ICONS/ICON.ICO (src/platform/dc_rpc_mc.c uses the arrays).
build/vmu/vmuicon_gen.c: $(GAME)/PS2ROOT/ICONS/ICON.ICO assets/tools/vmuicon/vmuicon.py
	@mkdir -p $(dir $@)
	python3 -I assets/tools/vmuicon/vmuicon.py $< $@
build/vmu/vmuicon_gen.o: build/vmu/vmuicon_gen.c build/config.stamp
	kos-cc $(KOS_CFLAGS) -c $< -o $@
# host converters (build time only): SE banks -> AICA ADPCM blocks, ADX/AIX -> AST1 streams
build/host/vag2aica: src/aica/tools/vag2aica.c src/aica/vag_adpcm.c src/aica/vag_adpcm.h
	@mkdir -p $(dir $@)
	cc -O2 -DAADPCM_BEAM -Isrc/aica src/aica/tools/vag2aica.c src/aica/vag_adpcm.c -lm -o $@
build/host/adx2aica: src/aica/tools/adx2aica.c src/aica/vag_adpcm.c src/aica/vag_adpcm.h src/aica/aica_ast.h
	@mkdir -p $(dir $@)
	cc -O2 -Isrc/aica src/aica/tools/adx2aica.c src/aica/vag_adpcm.c -lm -o $@

# Retained original game code (decomp ../../src), closure resolved by tools/gamelink.py from GAME_ROOTS.
GAME_ROOTS = func_004DEE60 func_004FF610 func_0067CBF8 table:0x00849AF0:0x0084A0F0
# main functions the code overlays call (tools/overlays.py roots; the overlay images link against them)
GAME_ROOTS += func_0053B900 $(shell cat src/game/overlay_roots.txt)   # + the original read dc_overlay_load calls
# every game function the port's own sources call by name (src/ outside src/game): it stays in the closure when its
# last translated caller goes native or inlines it (tex-b57: thunk func_005363B0 of dc_nnmat.c was left undefined).
# Was a hand list (cri_adxlock_dc.c 0x6C4A28 / 0x6B47D0, dc_gamefast.c 0x5F38D0 / 0x5F38E0). A new name re-runs gamelink
# (GAME_VARS -> build/game.stamp).
GAME_ROOTS += $(shell python3 tools/platform_roots.py)
build/game/objs.list: src/game/overlay_roots.txt
# Original functions wrapped (ld --wrap): callers reach __wrap_<f> (platform), which calls the original __real_<f>.
GAME_WRAPS = func_000D61D0 Heap_Alloc func_000D6550 func_000D6BD0 func_000D6BE0 $(if $(filter 1,$(DIAG)),func_00670B98 StartupDump_UpdateLoad func_0010D150 func_00462890 func_000D54F0)
WATCH_WRAPS = memmove strcpy strncpy strcat sprintf func_0067EB10 func_0067EBC0 ADXF_ReadNw func_000E48A0
GAME_WRAPS += $(if $(WATCH),$(WATCH_WRAPS))
GAME_WRAPS += $(if $(filter 1,$(HEAPLOG)),$(if $(filter 1,$(DIAG)),,func_000D54F0))   # heap owner log (DIAG wraps it already)
GAME_WRAPS += memcpy memset   # exact SH4ZAM block copy/fill dispatch: src/platform/dc_memfast.c (WATCH= builds: dc_watchsw.c)
GAME_WRAPS += sqrtf   # EE sqrt.s = sqrt(|x|): src/platform/dc_ee_math.c (docs/ABI_AUDIT.md class 5)
GAME_WRAPS += func_0047DB50 func_00453DA0   # options 'Frame Skip' (vibration byte 0/1/N -> dc_fskip_mode, Left/Right cycle): src/platform/dc_fskip_menu.c
GAME_WRAPS += func_0040E680 CPadInfo_SqDispatch0031C860   # cutscene skip on Start (movie first viewing; talk fast-forward): src/platform/dc_cutskip.c
GAME_WRAPS += func_0066E500   # scePadRead: tells the pad server what the game has seen (button latch): src/platform/dc_padread.c, dc_padlatch.h
GAME_WRAPS += func_001F5A30 SquirrelObject_CompileScript   # script object left unwritten by a failed script: null object (func_001F5920 is a link-script alias): src/platform/dc_sqresult.c
GAME_WRAPS += func_00500E10   # the game's vblank wait, unchanged: timed for Auto frame skip (src/pvr/dc_gfx_policy.c)
GAME_WRAPS += func_0067D008   # fprintf: dc_heapcfg.c keeps the last stderr message for dc_game_abort (docs/ABI_AUDIT.md section 24)
# console: the interrupt-driven SCIF writer (src/platform/dc_dbgio.c) puts its queued text on the line before the CPU
# stops taking interrupts for good (abort / assert / panic / LoadExecPS2 reboot)
GAME_WRAPS += arch_abort arch_reboot
GAME_WRAPS += printf puts   # from an exception, an interrupt or with interrupts masked: to the console writer without newlib's stdout lock (dc_dbgio.c)
GAME_WRAPS += mmu_set_sq_addr mmu_init_basic   # store-queue retarget from P2 with the MMU on (src/platform/dc_sqmmu.c: KOS writes the UTLB from P1)
# graphics policy (src/pvr/dc_gfx_policy.h): the displayer draw dispatch 0x000D28B0 (syms.ld aliases func_000D28B0 to
# it) decides particle / decoration draws per owner class (fixed policy)
GAME_WRAPS += DisplayerBase_vfunc01 func_000D2E10   # and the displayer list walk around it (host test th-displist)
# and the character shadow pass 0x508660 (stencil volumes the backend does not draw): its caster list is emptied, nothing built
GAME_WRAPS += func_00508660
# and the Werehog radar: its full-screen window mask and its parts scissored to the window (src/platform/dc_gspacket.c)
GAME_WRAPS += func_004E4930 func_004E5E40
# and the draw distance: far x 0.75 at the NN perspective matrix 0x521160, the NN clip/cull far 0x5290F0 and the camera fog 0xF62A0
GAME_WRAPS += func_00521160 func_005290F0 func_000F62A0 func_0029DF20 func_00528C40 func_00521B10
GAME_WRAPS += func_000D57A0 func_000D56E0 func_000D5680   # game heap frees -> ANON frames (src/mem/dc_heaprel.c)
# game heap best-fit search + frees against a native free-list shadow (no header reads in the walk), heap inits drop
# it: src/mem/dc_heapshadow.c (the frees go through dc_heaprel.c's wraps above)
GAME_WRAPS += func_000D5BE0 func_000D59A0 func_000D5E20 func_000D5F50
# CSD find-by-name: bsearch with the strcmp comparators, memoised per (table, key); DIAG=1 checks every hit against the
# original search (src/mem/dc_csdmemo.c)
GAME_WRAPS += func_0067B5B0
# CSD scene map: lower / upper bound by scene name memoised per (tree, name, element count); node insert and the two
# erases flush it (src/mem/dc_csdmemo.c)
GAME_WRAPS += func_00285930 func_002859A0 RbTree_InsertNode_U32KeyScenePtr2 func_00285CC0 func_00285E60
# CsdmProject_GetSceneByKey 0x2843D0 (syms.ld aliases func_002843D0 to it) native: both bounds from one probe keyed by
# (tree, name pointer) with the name bytes verified, the decomp's RCPtr calls in order; trees and tables in the CSD
# arena are memoised too (src/mem/dc_csdmemo.c)
GAME_WRAPS += CsdmProject_GetSceneByKey func_002843D0
# the HUD's questions to a scene by name (hidden, motion, stop, colour) without a counted pointer each: dc_csdmemo.c
GAME_WRAPS += func_002173B0 func_00217440 func_002178B0 func_002191E0
# KOS heap full -> spill arenas carved from the ANON pool (src/mem/dc_kosspill.c; dc_psmem.c reserve 256 KiB smaller)
GAME_WRAPS += malloc free calloc realloc memalign
# KOS mm_sbrk prints on every refused increment: the same refusal, silent and counted (i24, src/mem/dc_kosspill.c)
GAME_WRAPS += mm_sbrk
# KOS maple_pcaps writes its name list into 64 bytes without a bound: in hex instead (src/platform/dc_maple_none.c)
GAME_WRAPS += maple_pcaps
# CSD library blocks bound for TEMP -> a never-paged 576 KiB arena (DIRECT, carved from the ANON pool) on a 13th heap
# descriptor with TEMP's lifetime: the HUD's per-frame project / scene / cast reads stop faulting (src/mem/dc_csdarena.c)
GAME_WRAPS += func_00222D40
# the end of a stage (MActionSonic_vfunc02, called through its vtable): the code pages of the teardown and the next load, read in disc order first (src/mem/dc_cold.c)
GAME_WRAPS += func_000E7DC0
# the last step of a stage's load: the pages the play runs first (src/mem/dc_cold.c)
GAME_WRAPS += func_000EBE40
# game behaviour policy (src/platform/dc_gamecut.c, host test th-gamecut; not exact, docs/ROADMAP_30FPS.md): HUD update
# CsdDisp_vfunc03 0x3B5FA0 every 2nd steady-play frame with the dt carried (HUD still drawn every frame; vfunc02 starts
# the full-rate run-in, an outside node rebuild 0x28E420 / 0x28E300 forces the next update); Havok pool GC 0x1F0DB0 1 in 16
# steady-play frames (page growth >= 2 forces a run)
GAME_WRAPS += func_003B5FA0 func_003A8470 func_0028E420 func_0028E300 func_001F0DB0   # 3A8470 = CsdDisp_vfunc02
# EE newlib sprintf 0x681230 / snprintf 0x681140: native exact integer path (c d i o u x X s %, flags, widths,
# precisions, h; arguments in registers), the rest to the originals (src/platform/dc_sprintf.c, host test th-sprintf)
GAME_WRAPS += func_00681230 func_00681140
# gamecut native exact replacements (src/platform/dc_gamefast_gc.c, host test th-gamefast-gc): 0x167170 parameter-set
# lookup up the parent chain (map<u32, any> find + map<u32, s32> index; not found anywhere: the original)
GAME_WRAPS += func_00167170
# draw submission native exact replacements (src/platform/dc_drawsub.c, host test th-drawsub): the NN node-matrix walk
# 0x51D6D0 with its matrix stack (0x51CD00 / 0x51CD20 / 0x51CD90) and VU0 helpers (copy 0x5182E0, translate 0x5188A0,
# scale 0x518850, quaternion rotate 0x518590) inline; the VU0 register file is left as the translation leaves it
GAME_WRAPS += func_0051D6D0 func_0051D960 func_00527500 func_0051CD00 func_0051CD20 func_0051CD90 func_005182E0 func_005188A0 func_00518850 func_00518590
# 0x518B00: the node tree of an object without motion; sine and cosine 0x5189D0, turns about x / y / z, inverses 0x518450 (of a rotation), 0x518310
GAME_WRAPS += func_00518B00 func_005189D0 func_00518650 func_005186D0 func_00518750 func_00518450 func_00518310
# the poses of a moving object from its key frames (src/platform/dc_motion.c, host test th-motion): all nodes 0x51D590, one 0x51D470
GAME_WRAPS += func_0051D590 func_0051D470 func_00518EE0 func_00517A20 func_00517B50 func_00517C80
# the game's matrix object wrappers over them: built in place, not in a frame and copied (src/platform/dc_matobj.c, host test th-matobj)
GAME_WRAPS += func_001FA490 func_001FA500 func_001FA2C0 func_001F9F50 func_001FA1B0 func_001F8A30 func_001F9E80
GAME_WRAPS += func_000FEE10 func_000FEE50 func_000FEE90 func_000FF060 func_000FF040 func_0051CD10 func_001EF2E0 func_002DADB0 func_000F60E0
# effect particles' draw preparation (src/platform/dc_particle.c, host test th-particle): camera facing quads 0x101890 / 0x101610, quads in space 0x101AB0, model draw 0x101120, particle update 0x1054A0
GAME_WRAPS += func_00101890 func_00101610 func_00101AB0 func_00101120 func_001054A0 func_00101E20
# the experience orbs: draw 0x3D32F0 (the quads of all orbs in one tag), update 0x3D2BD0 (src/platform/dc_orb.c, host test th-orb)
GAME_WRAPS += func_003D32F0 func_003D2BD0
# the ribbon behind something that moves 0x3F96B0 (src/platform/dc_trail.c, host test th-trail)
GAME_WRAPS += func_003F96B0
# CSD native exact replacements (src/platform/dc_csdfast.c, host test th-csdfast): per-node channel evaluation 0x28A0A0,
# node texlist state 0x28C620 (setters inline), scene frame update 0x2896A0 (getters inline)
# and the pattern-node setters 0x287DA0 / E30 / EE0 / F60 (an unchanged value no longer redraws the scene)
# the cast draw below the walk 0x28C0A0 (src/platform/dc_csddraw.c, host test th-csddraw): texlist state, batch change, quads
GAME_WRAPS += func_0028C2D0 func_0028C400 func_0028CA20 func_00525760 func_0034CDA0 func_0034DA10
GAME_WRAPS += func_0028A0A0 func_0028C620 func_002896A0 func_00287DA0 func_00287E30 func_00287EE0 func_00287F60 func_00280F70
# CRI DTR / SJ / server native exact replacements (src/platform/dc_cridtr.c, host test th-cridtr): DTR event scan of the
# ADX handles 0x6BF8B8, SJ chunk drain 0x6C4380, SJ GetChunk 0x6C3450 (+ 0x6C34B0 inline), server callbacks 0x6C5078,
# DTX exchange 0x6B8F98
GAME_WRAPS += func_006BF8B8 func_006C4380 func_006C3450 func_006C5078 func_006B8F98
# CRI server ticks only when they have work (src/platform/dc_critick.c, host test th-critick): vblank waker 0x6A61B8,
# main-side server wake 0x6A6310
GAME_WRAPS += func_006A61B8 func_006A6310
# the create functions of its handle tables (a slot was taken): ADXT, SJD, PS2RNA, DTR, DTX, SJX, AIXP, AIXT, CVFS device, disc file, ADXSTM
GAME_WRAPS += func_006AAE38 func_006A7298 func_006C0430 func_006B88E0 func_006B8D78 func_006C46B8 func_006B0C70 func_006B3738 func_006B4F18 func_006B9850 func_006A8E60
# message dispatch by type (src/platform/dc_msgmap.c, host test th-msgmap): lookup and call 0x10C1A0 with a memo that every map clear
# (0xFAF80) drops, ProcessMessage of the player's classes
GAME_WRAPS += func_000FAF80 func_0010C1A0 func_001BC3A0 func_00178AA0 func_00169BE0
# NN material setup native exact replacement (src/platform/dc_nnmat.c, host test th-nnmat): 0x52AF30 with its packet
# entry / GIF tag / GS state / 0x51E4D0 leaves inline
GAME_WRAPS += func_0052AF30 func_005246B0
# TEST and ZBUF of both contexts, set by the draw modes (same file and test)
GAME_WRAPS += func_00528130 func_00527F50 func_00527EB0
# (0x5242A0 / 0x52AAC0, the texture part of a material: src/platform/dc_nntex.c nx_tex, called by those two only; host test th-nntex)
# Havok animation sample-and-combine native exact replacement (src/platform/dc_hkasample.c, host test th-hkasample):
# 0x543FF0 (stack-allocator blocks, pose / weight clears, reference-pose fill inline)
GAME_WRAPS += func_00543FF0
# Havok pose passes around it (src/platform/dc_hkpose.c, host test th-hkpose): control step; bone transforms
GAME_WRAPS += func_00543E90 func_00542890
GAME_WRAPS += func_00545270 func_0054D6C0 func_0025E800 func_0025E3F0 func_002602E0
GAME_WRAPS += func_005432C0 func_0054D3C0 func_005436F0
GAME_WRAPS += func_00260250 func_005447E0
GAME_WRAPS += $(if $(filter 1,$(PROF)),func_00681890)   # PROF: strcmp callers of game code, "PROF SC" (src/prof/dc_prof.c)
# EE scheduling across KOS waits (src/platform/dc_ps2k_thread.c, docs/ABI_AUDIT.md section 31): a token holder that
# blocks in KOS (cold page-in, disc / DMA / RPC wait) is an EE interrupt window; a mutex wait hands the token on
GAME_WRAPS += pvr_begin_queued_render   # renders to a texture without the TV flicker filter: src/pvr/pvr_ta.c
GAME_WRAPS += __dreamcast_get_ticks   # KOS uptime clock: one read of the timer where KOS makes two (src/platform/dc_kosfast.c)
GAME_WRAPS += genwait_wait genwait_wake_one mutex_unlock
# func_00504520's payload cache copies GS-payload bytes; a native PVN1 leaf is longer: src/pvr/gs_pvr.c sizes the copy
# to the leaf (docs/PVR.md "Payload cache"; without it baked / PAL4 leaves upload heap bytes: title screen garbage)
GAME_WRAPS += func_005041B0
# ADXT/AIXP shim (src/aica/cri_adxt_dc.c, docs/AICA.md): the game's ADX/AIX streams play from the build-time AST1
# files on the AICA; any other handle or file falls through to the original (translated) CRI code.
# ADXT StartFname StartAfs Stop Destroy GetStat IsReadyPlayStart Pause SetOutVol
GAME_WRAPS += func_006AE8C8 func_006AE668 func_006AB8B8 func_006AB278 func_006AB9A8 func_006AD6E8 func_006AD750 func_006AC710
# AIXP StartFname StartAfs Stop Destroy GetStat Pause SetOutVol SetTrVol
GAME_WRAPS += func_006B1360 func_006B13D0 func_006B16B8 func_006B0F48 func_006B17A0 func_006B1E90 func_006B2CD0 func_006B2E70
# ADXT_Finish AIXP_Finish (the last Finish destroys objects without the wrapped Destroy: native slots released first)
GAME_WRAPS += func_006A4168 func_006B09C0
# libm kernels, sinf, tanf, rand (src/platform/dc_libmfast.c, host test tests/asm_c/test_libmfast.sh)
GAME_WRAPS += func_00679C78 func_00679308 func_00679D70 func_0067B2A0 func_0067B358 func_00680488
GAME_WRAPS += func_00698D90   # the EE takes over the sound driver's status block: src/aica/sndf.c (ticks left out, iop_env.c)
# native exact replacements of hot small game functions (src/platform/dc_gamefast.c, host test th-gamefast):
# 0x1FF820 bitset<128>x2 map comparator (with its per-bit test 0x1FF940), 0x28A8B0 CSD vertex colour tint
GAME_WRAPS += func_001FF820 func_0028A8B0 func_0028A380
# 0xE48A0 task-tree walk (WATCH= builds wrap the original with the tree check instead: WATCH_WRAPS, dc_watchsw.c)
GAME_WRAPS += $(if $(WATCH),,func_000E48A0)
# 0x1FF1D0 KeyTable pair test (bitset AND any), 0x1EF830 the pair filter on it, 0x1F3260 the collision filter virtual around that
GAME_WRAPS += func_001FF1D0 func_001EF830 func_001F3260
# 0x60C890 broadphase endpoint pair insert, 0x60CB60 its record index fix-up
GAME_WRAPS += func_0060C890 func_0060CB60
# 0x60A860 broadphase update of moved handles (3-axis insertion sort, pair add / remove calls)
GAME_WRAPS += func_0060A860
# 0x6093C0 the same update from float AABBs (quantise, then the three axes; b194p DR 1.2-1.4 % in the late windows)
GAME_WRAPS += func_006093C0
# moves of the player's proxy phantom that nothing sees (src/platform/dc_proxy.c, host test th-proxy): its position /
# transform / broadphase move, a fixed body's repeated pose (th-setpose), and every function that could see where it is
GAME_WRAPS += func_005DA130 func_005DAE10 func_005DAD30 func_005D1680
GAME_WRAPS += func_0060C120 func_0060D270 func_0060D610 func_0060DED0 func_0060D930 func_0060EB50 func_0060F360 func_00611A70 func_0060F370
GAME_WRAPS += func_0060F460 func_0060F490 func_0060FD70 func_0060D030 func_00614930 func_00614C00 func_00614E50 func_00610930 func_00610960
GAME_WRAPS += func_00611570 func_00612FA0 func_0060C290 func_006146E0 func_00609090 func_005D9570 func_005D8A50 func_005D9AC0 func_005DAF10
GAME_WRAPS += func_005DAEA0 func_005D9420 func_005D94C0 func_005D8B90 func_005D99C0 func_005D9BE0 func_005F0A80 func_005F1070 func_005F0BC0
GAME_WRAPS += func_005F11D0 func_005DA530 func_001FAF80 func_001FBF60 func_001EFD40
# 0x289BA0 CSD cast tree draw walk (native recursion, no per-node stack-argument copy), 0x289F10 its per-cast step
GAME_WRAPS += func_00289BA0 func_00289F10
# 0x28D560 / 0x28D5D0 CSD node stack push / pop (the push's vector insert 0xD71D0 fast path native)
GAME_WRAPS += func_0028D560 func_0028D5D0
# 0x5184C0 Matrix4_Multiply (VU0 macro code; syms.ld aliases func_005184C0 to it, callers use both names)
GAME_WRAPS += Matrix4_Multiply func_005184C0
# 0x1F7B00 per-task switch-state step with its leaf chain inlined (0x2EA850/860/8A0/8B0, 0x2D97D0, 0x1F7C00/60)
GAME_WRAPS += func_001F7B00
# 0x109E00 timer-owner tree update with 0xFEA60 / 0x10BBE0 and the no-expiry case of 0x10C0E0 inlined
GAME_WRAPS += func_00109E00 func_0010BFA0 func_00109F00   # the last two only note that there may be a timer
# 0x509500 / 0x5096A0 texture-swap list lookups (paged, 10 / 16 callers)
GAME_WRAPS += func_00509500 func_005096A0 func_0050A020 func_0050A0E0 func_0050A170   # erase / insert: the lookup memo is dropped
# 0x5465C0 / 0x5469F0 / 0x547380 Havok wavelet block decode / dequantise / inverse transform (bin2asm units; for what __wrap_func_0053FA20 leaves, and 0x53D510)
GAME_WRAPS += func_005465C0 func_005469F0 func_00547380
# 0x28C0A0 CSD scene update walk with 0x28C150 / 0x28C200 inlined; 0x28C810 texlist getter fast path (all paged)
GAME_WRAPS += func_0028C0A0 func_0028C810
# 0x537B60 DMA packet close (bin2asm unit, 5 draw callers)
GAME_WRAPS += func_00537B60
# 0x525A30 GS point / sprite packet build (bin2asm unit)
GAME_WRAPS += func_00525A30
# 0x363200 CIdPostOffice switch-box update (decomp, helpers inlined); 0x1F9760 vec3 copy (decomp: movmem call)
GAME_WRAPS += func_00363200 func_001F9760 func_00363030
# GSK closest feature (src/platform/dc_gskfeat.c, host test tests/asm_c/test_gskfeat.sh)
GAME_WRAPS += func_0061EFE0 func_0061E250 func_00634760 func_0059E4D0
# linear cast and other small physics natives (src/platform/dc_cast.c, host test tests/asm_c/test_cast.sh)
GAME_WRAPS += func_005826C0
GAME_WRAPS += func_0054A410 func_0054A4D0 func_0059AF10 func_00595A50
GAME_WRAPS += func_00631CE0 func_00592350
GAME_WRAPS += func_005D97D0 func_005DAAB0
# enemies that stand still keep the result of their last ground step 0x20F470 (src/platform/dc_proxyrest.c, host test th-proxyrest; not exact, bounded)
GAME_WRAPS += func_0020F470
GAME_WRAPS += func_0054F760 func_0054F7E0 func_001F9C50 func_0054EDA0 func_0059E640 func_001EFF10
# drivers of the physics step (src/platform/dc_island.c, host test tests/asm_c/test_cast.sh)
GAME_WRAPS += func_005DE980 func_005DDC30 func_005DF450 func_005D1490 func_001FBDD0
GAME_WRAPS += func_00549030 func_005489D0   # the hash map of 0x5DF450 (tests/asm_c/test_ddmap.sh)
GAME_WRAPS += func_00636540 func_005838C0 func_006461B0 func_00583840 func_00583770 func_00592E30 func_00592A40 func_005999E0
# 0x587280 Havok ray hit path (bin2asm unit; CCollisionFilter thunk chain 0x1F3360 / 0x1F3260 collapsed)
GAME_WRAPS += func_00587280
# 0x611EC0 hkp3AxisSweep::castRay (bin2asm unit; marking / scan / DDA native, collector + allocator calls computed)
GAME_WRAPS += func_00611EC0 func_00587470 func_005F37A0
# 0x1F2890 the game's closest-hit ray: misses proven from one box around the player's rays
GAME_WRAPS += func_001F2890
# 0xFE040 an animation by its name, without a regular expression (src/platform/dc_namefind.c, tests/asm_c/test_namefind.sh)
GAME_WRAPS += func_000FE040
# 0x39BAD0 NNOptMotionObject pose sample, rotation / translation / scale channel helpers and key advances inlined (P10)
GAME_WRAPS += func_0039BAD0
# poses nobody reads: 0x39C150 marks its sample, the readers 0x51D960 / 0x529110 / 0x39C9E0 ask for it (dc_gamefast.c)
GAME_WRAPS += func_0039C150 func_0039C9E0 func_00529110
# 0x5F3840 TtSimulate per-element buffer maximum; 0x5CABB0 batch entity AABB update (bin2asm units, MW -O0 Havok)
GAME_WRAPS += func_005F3840 func_005CABB0
# 0x636AB0 broadphase update of an entity batch (bin2asm unit, MW -O0 Havok; timer entries up to the mfc0 trap)
GAME_WRAPS += func_00636AB0
# 0x516C70 / 0x5160C0 / 0x5157C0 / 0x5165D0 / 0x516800 NN view culling (src/platform/dc_nncull.c, host test th-nncull): matrix
# scale, sphere and box against the view volume, per-node cull word; seven leaves inlined
GAME_WRAPS += func_00516C70 func_005160C0 func_005157C0 func_00516800 func_005165D0 func_005169E0 func_005325B0 func_00516B50 func_005339B0 func_0041C2F0 func_0041D8B0
# course / scenery model draw: displayer to object draw, empty passes left at once (src/platform/dc_chipdraw.c, host test th-chipdraw)
GAME_WRAPS += func_00113570 func_00113790 func_00113A20 func_000D9580
# model file bind: resident copy of the object's sphere, for the tests of both files above (src/platform/dc_nnsphere.c)
GAME_WRAPS += func_0029E220 func_00108680
# GS / VIF packet builder leaves of every draw set-up (src/platform/dc_gspacket.c, host test th-gspacket): open / close,
# packet copy, UNPACK, register shadow flush, VU program call, next / ref tags
GAME_WRAPS += func_00537960 func_005371A0 func_005371B0 func_00538210 func_00537D40 func_00536B00 func_005380D0
GAME_WRAPS += func_00536110 func_00537210 func_00537220 func_00536980
GAME_WRAPS += func_00537650   # the end of a chain and its kick: register values that still wait go before it
# the callers that only add constants to those, and the kick of a rigid mesh (0x523060 / 0x52CF60)
GAME_WRAPS += func_00536960 func_00536390 func_005363A0 func_005363C0 func_005363D0 func_00536410 func_00536420 func_00536460 func_00536940
GAME_WRAPS += func_00536CE0 func_00536A60 func_00537EA0 func_005371F0 func_00523B80 func_00527CE0 func_00523060 func_0052CF60 func_00523300 func_0052BAA0
GAME_WRAPS += func_00528A10 func_00509D80 func_0051EDE0   # a model's textures: the tags in one go
GAME_WRAPS += func_000DF3A0   # the fog of a draw
GAME_WRAPS += func_005381A0 func_00522E50   # a tag, the matrices of a skin part
# 0x540010 / 0x53FE40 wavelet animation sampling with decoded blocks kept between updates (src/platform/dc_hkachunk.c,
# host test th-hkachunk); 0x53FA20 the decode of a block in one go
GAME_WRAPS += func_00540010 func_0053FE40 func_0053FA20
GAME_WRAPS += func_00523640 func_005327C0 func_00532C40 func_0052C660 func_00532A40 func_00532F30 func_005239A0 func_0052CA90 func_00533680 func_00533220   # dc_meshcull.c: NN rigid mesh-set loops with their cull (docs/VU1.md "Mesh-set cull")
GAME_WRAPS += func_005233A0 func_0052C2E0 func_00522D50 func_00522D90   # dc_meshcull.c: skinned mesh-set cull at the return of the material setup (docs/VU1.md "Mesh-set cull", skinned)
GAME_WRAPS += $(if $(SQCHECK),func_0014B650 func_0014B7D0 func_00122000 func_0030A0C0 func_0030A2B0 func_00308580 func_0013EAD0)
# Stats discs: stubs in front of the functions pinned.py lets go to .cold, which look whether one is entered with interrupts masked or on the
# interrupt thread (src/platform/dc_maskwatch.c). Functions a native file wraps are left out: their callers come to the native one.
MASKWATCH := $(if $(filter 1,$(NOSTATS)),,$(filter-out $(GAME_WRAPS),$(shell grep -v '^\#' src/mem/unpinned.txt)))
OBJS += $(if $(MASKWATCH),build/obj/maskwatch.o)
build/maskwatch.S: src/mem/unpinned.txt tools/maskwatch.py Makefile build/game/objs.list   # (gamelink.py writes closure.txt with it: only names of this link)
	python3 tools/maskwatch.py $@ build/maskwatch.wraps build/game/closure.txt $(MASKWATCH)
build/obj/maskwatch.o: build/maskwatch.S
	@mkdir -p $(dir $@)
	kos-cc -c $< -o $@
# Variables gamelink (or mips2c under it) reads: only these re-run it. A new variable that reaches gamelink, exported
# ones included, goes here too. DIAG/WATCH/SQCHECK/FPUDETECT/DBGRING/WDDUMP/PAD change platform objects and the link
# line (GAME_WRAPS), never the game objects (docs/BUILD_PERF.md).
GAME_VARS = GAME_ROOTS=$(GAME_ROOTS) GAMELINK_BIN2ASM=$(GAMELINK_BIN2ASM) TRACE=$(TRACE)
ifneq ($(MAKECMDGOALS),dist)   # make dist: only its inner make (release variables) writes the stamps
$(shell mkdir -p build; echo '$(GAME_VARS)' | cmp -s - build/game.stamp || echo '$(GAME_VARS)' > build/game.stamp)
endif
# MWCC aggregate-return / aggregate-argument ABI for decomp objects (GCC plugin, loaded by tools/gamelink.py)
GCC_PLUGIN_DIR = $(shell sh-elf-g++ -print-file-name=plugin)
build/mwret.so: tools/gccplugin/mwret.cc
	@mkdir -p build
	g++ -shared -fPIC -fno-rtti -O2 -I$(GCC_PLUGIN_DIR)/include $(if $(wildcard $(HOME)/src/gmpdev/root/usr/include),-I$(HOME)/src/gmpdev/root/usr/include/x86_64-linux-gnu -I$(HOME)/src/gmpdev/root/usr/include) -o $@ $<   # gmp.h: local dev headers (no sudo)
build/blkpack.so: tools/gccplugin/blkpack.cc
	@mkdir -p build
	g++ -shared -fPIC -fno-rtti -O2 -I$(GCC_PLUGIN_DIR)/include $(if $(wildcard $(HOME)/src/gmpdev/root/usr/include),-I$(HOME)/src/gmpdev/root/usr/include/x86_64-linux-gnu -I$(HOME)/src/gmpdev/root/usr/include) -o $@ $<   || \
	  { echo 'blkpack: the plugin does not compile here: functions keep the block order of GCC'; : > $@; }

build/game/objs.list: build/psdata.bin build/mwret.so build/blkpack.so src/mem/blocks.txt tools/gamelink.py tools/passthru_scan.py tools/mips2c.py tools/argmask.py tools/bin2asm.py tools/mwabi.py src/game/sdk_map.txt src/game/mw_vtables.csv src/game/force_bin.txt src/game/wide_indirect.txt src/game/hot_indirect.txt src/game/unit_order.txt src/mem/hot.txt src/mem/demote.txt $(wildcard src/game/asm_c/*) build/game.stamp
	python3 tools/native_names.py   # names no unit will define: now, not at the link 50 minutes later
	python3 tools/gamelink.py $(GAME_ROOTS)
build/game/stubs.o: build/game/objs.list tools/audit/gen_wide_ind.py src/platform/dc_resolve_memo.h
	kos-cc -c build/game/stubs.c -o $@
	python3 tools/audit/gen_wide_ind.py src/game/wide_indirect.txt build/game/wide_ind.c   # docs/ABI_AUDIT.md class 2
	kos-cc -c -O2 build/game/wide_ind.c -o build/game/wide_ind.o   # -O2: memo probes and fill budget inline in dc_ic_miss[_w] (P3)
# fnptr.c (gamelink): game_funcs (PS2 -> SH-4 function, at the end of .cold) and game_fnptr (code pointers in the data window).
# game_fnptr goes to the non-loaded section .fnptr_build: the link resolves it (--wrap included), tools/make_psdata.py
# patches PSDATA.BIN from it, and it costs no RAM (was 166,808 B of .rodata plus a boot loop). make_psdata.py reads
# that section, so it is a prerequisite here.
# -u _game_fnptr (in KOS_LDFLAGS, so tools/prof/relink.sh links keep it too): the link's --gc-sections would drop the
# unreferenced section; as a gc root it also keeps every function it names, as the loaded table did.
build/game/fnptr.o: build/game/objs.list tools/make_psdata.py
	kos-cc -fdata-sections -c build/game/fnptr.c -o $@
	sh-elf-objcopy --rename-section .rodata.game_fnptr=.fnptr_build,contents,readonly $@
KOS_LDFLAGS += -Wl,-u,_game_fnptr

# VU1 microcode translated to C at build time (docs/VU1.md): tools/vu1_extract.py + tools/vu1c.py -> build/vu1/gen
VU1_UNITS = vu1_gen_00 vu1_gen_01 vu1_gen_02 vu1_gen_03 vu1_gen_04 vu1_gen_05 vu1_gen_06 vu1_gen_07 vu1_gen_tab
VU1_OBJS  = $(patsubst %,build/obj/vu1/%.o,$(VU1_UNITS))
build/stamps/vu1: tools/vu1_extract.py tools/vu1c.py tools/vu1dec.py tools/vu1flow.py ../../orig/SLUS_218.46
	@mkdir -p build/stamps build/vu1
	python3 tools/vu1_extract.py build/vu1 && python3 tools/vu1c.py --out build/vu1/gen $(if $(wildcard build/vu1/entries.txt),--entries build/vu1/entries.txt) && touch $@
# VU0 micro mode (vcallms / VIF0 MSCAL): tools/vu0_extract.py + tools/vu1c.py --vu0 -> build/vu0/gen
VU0_OBJS  = build/obj/vu0/vu0_gen_00.o build/obj/vu0/vu0_gen_tab.o
build/stamps/vu0: tools/vu0_extract.py tools/vu1_extract.py tools/vu1c.py tools/vu1dec.py tools/vu1flow.py ../../orig/SLUS_218.46
	@mkdir -p build/stamps build/vu0
	python3 tools/vu0_extract.py build/vu0 && python3 tools/vu1c.py --vu0 --files 1 --chunks build/vu0/chunks.json --out build/vu0/gen && touch $@
# Generated VU code: -ffp-contract=off keeps every VU MUL/ADD a separately rounded SH-4 fmul/fadd (the VU rounds the
# product; a contracted FMAC may not), i.e. bit-identical to the host-verified translation (docs/VU1.md, tests/vu1).
# Objects also depend on the runtime headers (dc_vu1_rt.h holds the inline VU ops).
VU_CFLAGS = $(KOS_CFLAGS) -O2 -ffp-contract=off -Isrc/platform
build/obj/vu0/%.o: build/stamps/vu0 src/platform/dc_vu1_rt.h src/platform/dc_vu1.h build/blkpack.so src/mem/blocks.txt
	@mkdir -p build/obj/vu0
	kos-cc $(VU_CFLAGS) $(BLKPACK) -c build/vu0/gen/$*.c -o $@
# tools/vu1c.py rewrites a generated file only when its content changes: objects depend on the file itself
# A missing generated unit (deleted by hand or by a tool) re-runs the vu1 stage: the pattern rule below has no recipe.
$(if $(strip $(foreach u,$(VU1_UNITS),$(if $(wildcard build/vu1/gen/$(u).c),,$(u)))),$(shell rm -f build/stamps/vu1))
build/vu1/gen/%.c: build/stamps/vu1 ;
build/obj/vu1/%.o: build/vu1/gen/%.c src/platform/dc_vu1_rt.h src/platform/dc_vu1.h build/blkpack.so src/mem/blocks.txt
	@mkdir -p $(dir $@)
	kos-cc $(VU_CFLAGS) $(BLKPACK) -c $< -o $@

# .cold paging (16 MiB, docs/MEMORY_FIT.md): game objects outside the measured hot set (src/mem/hot.txt, from
# tests/mem/covreport.py --hot) and the never-paged set (src/mem/pinned.txt, tests/mem/pinned.py: interrupt
# handlers, code that may run with interrupts masked) are linked at VMA 0x40000000 (.cold) and paged from COLD.BIN
# by src/mem/dc_cold.c.
# COLD.BIN = the .cold image (src/mem/tools/coldpack.py -> build/COLD.plain) packed per 64 KiB page by build/coldlz
# (src/mem/tools/coldlz.c, "CLZ1": LZ4-format pages decoded in place, 1.39x; a page-in reads only its compressed
# sectors into the frame and decodes them there, src/mem/dc_lzp.c; docs/MEMORY_FIT.md sections 12b, 18-19).
# Pinned set (never paged, tests/mem/pinned.py, docs/MEMORY_FIT.md section 8) from the current link, never a stale
# list. build/pinned.txt is a copy of src/mem/pinned.txt (again whenever that changes: an order-only copy kept each tree's
# first seed, so trees linked different layouts: g67 Deck 747 names, seed 1201). After every link, PINCHECK runs the link's own
# analysis (PS2 closure cached in build/pinned_ps2.pkl: ~8 s unless pinned.py, the inventory or the linked function
# set changed, then ~60 s). If a function that must stay resident landed in .cold, it rewrites build/pinned.txt
# with the link's set (exit 3) and the recipe regenerates cold.ld and relinks once. The set depends only on the
# objects, so the second link converges; a second miss fails the build and removes the ELF.
build/pinned.txt: src/mem/pinned.txt
	cp src/mem/pinned.txt $@
COLDSPLIT = python3 tests/mem/coldsplit.py build/game/objs.list build/hot_eff.txt build/cold.ld --objdir build/obj/vu1 --objdir build/obj/vu0 --pinned build/pinned.txt --order src/mem/cold_order.txt --textorder src/gametext/text_order.txt --gametext $(GAMETEXT) --sections build/native_secs.txt --hole build/hole.txt
PINCHECK  = python3 tests/mem/pinned.py $@ build/pinned.txt --cache build/pinned_ps2.pkl --report build/pinned.tsv --verify
# hot set actually used: src/mem/hot.txt minus src/mem/demote.txt (boot-only resident code, docs/MEMORY_FIT.md section 17)
build/hot_eff.txt: src/mem/hot.txt src/mem/demote.txt
	grep -vxFf src/mem/demote.txt src/mem/hot.txt > $@ || true
# Makefile is a prerequisite: the COLDSPLIT command is part of the split (b44 added --order; a cold.ld made before kept the objs.list order)
# cold.ld places the cold game objects through the symlink farm build/cold.lnk (one sorted pattern per tier segment; ld
# took ~150 s for one statement per object); build/cold.objs = objs.list naming each cold object by its link (link line)
# $(VU1_OBJS): coldsplit reads their .text.<fn> section sizes (--objdir build/obj/vu1); b91 ran it before the VU1
# objects were rebuilt and 5 VU1 programs straddled a page (coldcross)
# the pages each stage's plays ask the disc for (src/mem/dc_fileorder.c)
build/file_order.inc: src/mem/file_order.txt tools/file_order.py
	python3 tools/file_order.py $< $@
build/obj/mem/dc_fileorder.o: build/file_order.inc

# sizes of the native functions and objects for text_order.txt's fixed slots; written only when one changed, so an edit that
# keeps them does not make the split again
build/game/wide_ind.o: build/game/stubs.o ;   # made by the rule of stubs.o
# stubs.o last: a listed stub has a size too (unsized, two of them took 100 bytes of a slot of 64 and the link stopped)
# "make listcheck" before a long build: the objects text_order.txt names against the compiled hand-written files (about a minute); the link says the same 40 minutes later
.PHONY: listcheck
listcheck: $(OBJS)
	python3 tools/native_names.py
	python3 tools/place.py names src/gametext/text_order.txt $(filter build/obj/%.o,$(OBJS))
build/native_secs.txt: $(OBJS) $(VU1_OBJS) $(VU0_OBJS) build/game/wide_ind.o build/game/stubs.o tools/place.py Makefile
	python3 tools/place.py secs $@ $(filter %.o %.a,$^) $(KOS_BASE)/lib/dreamcast/libkallisti.a $(wildcard $(shell sh-elf-gcc -m4-single -ml -print-file-name=libc.a))
build/cold.ld build/cold.objs &: build/native_secs.txt build/game/objs.list build/hot_eff.txt build/pinned.txt tests/mem/coldsplit.py src/mem/cold_order.txt src/gametext/text_order.txt Makefile $(VU1_OBJS) $(VU0_OBJS)
	$(COLDSPLIT)
COLD_LD  = build/cold.ld
comma := ,
# highest _end of a release game ELF: a merge that passes it fails here instead of in play (docs/MEMORY_FIT.md "KOS heap"); a build with a dev option (below) only prints it
END_LIMIT = 8c237000
PLACECHECK = python3 tools/place.py check $@ build/cold.placed $(1) $(if $(filter 1,$(PROF) $(DIAG) $(BENCH) $(HEAPLOG) $(VU1PROF) $(DEVHEAP) $(DBGRING) $(SQCHECK) $(FPUDETECT)),,$(END_LIMIT))
# cold.hot.ld (.hotdata: the placed .data / .rodata objects) as the script in front, the KOS script with .cold as the default one
COLD_LDF = KOS_LDFLAGS="$(subst -T$(KOS_BASE)/utils/ldscripts/shlelf.xc,-Wl$(comma)-dT$(comma)$(abspath build/cold.ld) -Wl$(comma)-T$(comma)$(abspath build/cold.hot.ld),$(KOS_LDFLAGS))"
# The link keeps the relocations in the ELF (--emit-relocs; not in 1ST_READ.BIN or COLD.BIN): PINCHECK follows the SH-4
# references of pinned functions through them (a word scan would match float constants in the .cold range)
EMIT_RELOCS = -Wl,--emit-relocs
# MOVCA.L is the first store to its line (a console loses a store in front, Flycast does not). A target of its own: it needs only the hand-written
# objects and runs beside gamelink
build/movca.stamp: $(OBJS) $(VU1_OBJS) tools/movca_order.py
	python3 tools/movca_order.py --state build/movca.ok $(filter %.o,$(OBJS)) $(VU1_OBJS) && touch $@
# GAMETEXT: markers around the game objects: every resident game object's text lies between them (input-file order),
# the range dc_ps2k_thread.c preempts asynchronously (docs/ABI_AUDIT.md section 34; .cold: coldsplit.py __cold_game_end)
GAMETEXT = build/obj/gametext/dc_gametext_begin.o build/obj/gametext/dc_gametext_end.o
GAME_LINK = $(COLD_LDF) kos-c++ -o $@ $(OBJS) $(VU1_OBJS) $(VU0_OBJS) $(word 1,$(GAMETEXT)) @build/cold.objs $(word 2,$(GAMETEXT)) build/game/stubs.o build/game/fnptr.o build/game/wide_ind.o build/game/syms.ld $(foreach w,$(GAME_WRAPS),-Wl,--wrap=$(w)) $(if $(MASKWATCH),@build/maskwatch.wraps) $(EMIT_RELOCS)
$(TARGET): $(OBJS) $(VU1_OBJS) $(VU0_OBJS) $(GAMETEXT) build/game/objs.list build/cold.objs build/game/stubs.o build/game/fnptr.o build/config.stamp build/movca.stamp $(COLD_LD) tools/place.py tools/litpack.py tools/lit/elf_lit.py tools/lit/paste.py src/mem/lit_reads.xz tools/cold_head_check.py | build/coldlz build/litopt   # GAME_WRAPS
	python3 tools/native_names.py
	python3 tools/native_closure.py build/game/closure.txt --wrap "$(GAME_WRAPS) $(if $(MASKWATCH),$$(sed s/.*=// build/maskwatch.wraps))" $(filter %.o,$(OBJS) $(VU1_OBJS) $(VU0_OBJS))   # native func_ calls in the game link
	python3 tools/movca_order.py --state build/movca.ok $(filter %.o,$(OBJS)) $(VU1_OBJS)   # by content once more, a second: an object brought in by rsync -a may be older than the stamp
	$(GAME_LINK)
	$(PINCHECK) || { [ $$? = 3 ] && $(COLDSPLIT) && $(GAME_LINK) && $(PINCHECK); } || { rm -f $@; false; }
	$(call PLACECHECK,build/hole.txt) || { [ $$? = 3 ] && $(COLDSPLIT) && $(GAME_LINK) && $(call PLACECHECK,-); } || { rm -f $@; false; }   # the listed functions and objects lie at their cache indexes; the padding of .bss is used; _end below END_LIMIT
	cp -f $@ build/prelit.elf   # for make litcheck: one file, overwritten by every link
	python3 tools/litpack.py $@ src/mem/lit_reads.xz build/litopt || { rm -f $@; false; }   # the pool words a run reads side by side, near calls without a literal
	-python3 tools/prof/blkmiss.py $@   # names the hot functions without the block layout of src/mem/blocks.txt; ends no build
	python3 tools/cold_head_check.py $@ || { rm -f $@; false; }   # play..load tiers inside the pinned VRAM head (dc_cold.c L2_HEAD)
	printf '%s\n' $(foreach w,$(GAME_WRAPS),___wrap_$(w)) | LC_ALL=C sort -u > build/wraps.want; sh-elf-nm $@ | awk '{ print $$NF }' | LC_ALL=C sort -u | LC_ALL=C comm -23 build/wraps.want - > build/wraps.miss; \
	  [ ! -s build/wraps.miss ] || { echo "GAME_WRAPS nothing calls (vtable-only functions are named func_XXXXXXXX in fnptr.c):" `cat build/wraps.miss`; rm -f $@; false; }
	python3 tools/weak_undef.py $@ || { rm -f $@; false; }   # no unreviewed weak-undefined symbol (address 0) in the game ELF
	python3 tools/audit/argslots.py $(filter build/obj/%.o,$(OBJS)) || { rm -f $@; false; }   # no native writes into its caller's stack (more arguments declared than translated callers store)
	python3 tests/mem/coldcross.py $@ || { rm -f $@; false; }   # no .cold function may straddle a 64 KiB page (Flycast dynarec literal hazard)
	python3 src/mem/tools/coldpack.py $@ build/COLD.plain
	if [ -f build/COLD.plain ]; then mkdir -p $(DISC) && build/coldlz build/COLD.plain $(DISC)/COLD.BIN && python3 tools/coldsum.py build/COLD.plain $(DISC)/COLDSUM.BIN; else rm -f $(DISC)/COLD.BIN $(DISC)/COLDSUM.BIN; fi || { rm -f $@; false; }
# the linked game before and after tools/litpack.py is the same program (once a batch; about 1 GB of memory): ends with an error at any
# difference that tools/prof/blkcheck.py does not name as harmless
.PHONY: litcheck
litcheck: ; python3 tools/prof/blkcheck.py --litpack $(TARGET) build/prelit.elf
build/litopt: tools/lit/litopt.c
	@mkdir -p build
	cc -O2 -Wall -Wextra -o $@ $< -lm
# the COLD.BIN packer (host); a new packer repacks the current image (the GDI depends on it)
build/coldlz: src/mem/tools/coldlz.c src/mem/dc_lzp.c src/mem/dc_lzp.h
	@mkdir -p build
	cc -O2 -Wall -o $@ src/mem/tools/coldlz.c
	[ ! -f build/COLD.plain ] || $@ build/COLD.plain $(DISC)/COLD.BIN

clean:
	rm -rf build

-include $(patsubst %.o,%.d,$(filter %.o,$(OBJS)))   # OBJS also holds $(SHZ_LIB)
.PHONY: all clean

# Host-side tests (native cc): make test GAME=~/Desktop/game
GAME ?= $(HOME)/Desktop/game
build/test_adxf: tests/test_adxf.c src/platform/cri_adxf_dc.c src/platform/cri_adxf_dc.h src/platform/dc_inflate.c src/platform/dc_lzs.c
	@mkdir -p build
	cc -O2 -Wall -Isrc/platform tests/test_adxf.c src/platform/cri_adxf_dc.c src/platform/dc_inflate.c src/platform/dc_lzs.c -o $@
# SE bank pack host test: DCZ2 SKIP segments never written, partial reads zero them, pack bytes == converted SPU parts
build/test_sebank: tests/aica/host_sebank.c src/aica/sebank.c src/aica/sebank.h src/platform/cri_adxf_dc.c src/platform/dc_inflate.c src/platform/dc_lzs.c
	cc -O2 -Wall -Isrc/platform -Isrc/aica tests/aica/host_sebank.c src/platform/cri_adxf_dc.c src/platform/dc_inflate.c src/platform/dc_lzs.c src/aica/sebank.c -o $@
# reads the converted SE banks (assets/converted/aica, made by `make gdi`); no asset-stage prerequisite, so a host
# test never starts the asset pipeline
test_sebank: build/test_sebank
	python3 tests/aica/mk_sebank_test.py build/test_sebank.d 3 4723 3050 && build/test_sebank build/test_sebank.d 3 4723 3050
.PHONY: test_sebank
test: build/test_adxf
	build/test_adxf $(GAME)/PS2ROOT assets/extracted/oneps2/raw
.PHONY: test
# VU1 host tests (docs/VU1.md): dc_vu1.c unit test, reference interpreter vs translated chunks, EE-window run.
# Outputs in build-vu1/ only.
test_vu1:
	tools/memguard.sh 3000 $(MAKE) -f tests/vu1/Makefile -j2 test
.PHONY: test_vu1

# host regression test: VU0 macro translation (tools/mips2c.py) of the original Matrix4_Multiply
test_vu0: tests/test_vu0_matrix.cpp tools/mips2c.py
	python3 tools/mips2c.py ../../src/gameplay/Matrix4_Multiply_005184C0.cpp build/test_mm.cpp
	g++ -O1 -w tests/test_vu0_matrix.cpp build/test_mm.cpp -o build/test_vu0 && build/test_vu0

test_mmi: tools/test_mmi.py tools/mips2c.py
	python3 tools/test_mmi.py build/test_mmi.cpp build/test_mmi.exp
	g++ -O1 -w build/test_mmi.cpp -o build/test_mmi && build/test_mmi | diff - build/test_mmi.exp && echo "test_mmi: OK"

# Host test bundle (docs/TESTING.md): the host-side regression tests that need no emulator (translator rules, VU0/MMI,
# VU1 runtime, SE bank, ADXF/inflate, VMU fs, M1V decoder, heap release, zram codec, EE scheduler, COLD.BIN pages).
# Minutes, no game build (reads the converted assets and ~/Desktop/game). tools/gates.sh runs `make -k test-host`.
TEST_HOST = test_vu0 test_mmi test_sebank test th-vu1rt th-vif1 th-mem th-vmu th-gdrom th-movie th-rules th-eesched th-gamefast th-lzp th-meshcull th-sh4kern th-csd-node
test-host: $(TEST_HOST)
th-vu1rt:
	$(MAKE) -f tests/vu1/Makefile build-vu1/vu1_rt
	build-vu1/vu1_rt
# VIF1 code run (dc_vu1_vif1_run) == vif_stream's per-code path: random packet streams, both modes must print the same
th-vif1:
	@mkdir -p build-vu1
	cc -O1 -w -DDC_VU1_NO_TRACE -Isrc/platform tests/vu1/vif1run_eq.c src/platform/dc_vu1.c -lm -o build-vu1/vif1run_eq
	build-vu1/vif1run_eq 0 > build-vu1/vif1run_eq.0 && build-vu1/vif1run_eq 1 > build-vu1/vif1run_eq.1
	cmp build-vu1/vif1run_eq.0 build-vu1/vif1run_eq.1 && echo "th-vif1: OK"
th-mem:
	$(MAKE) -C tests/mem heaprel_host csdmemo_host kosspill_host csdarena_host zram_rt zvram_rt coldsum_host nowms_host peekmemo_host peekwant_host
	sh tests/mem/bgevict_host.sh
	sh tests/mem/filedrop_host.sh
th-vmu:
	$(MAKE) -f tests/vmu/Makefile host
th-gdrom:
	$(MAKE) -f tests/gdrom/Makefile host
	sh tests/gdrom/ovlstream_host.sh
	sh tests/gdrom/dischold_host.sh
# the M1V decoder check needs a real converted movie (MOVIES=1 conversion); MOVIES=0-only trees print SKIP
th-movie:
	@if [ -f assets/converted/movie/MOVIE1/M3_04.M1V ]; then $(MAKE) -C tests/movie hostcheck; \
	 else echo "th-movie: SKIP (no assets/converted/movie/MOVIE1/M3_04.M1V)"; fi
th-rules:
	$(VPY) tests/translator/test_ovlwrap.py && python3 tests/translator/test_rules.py && python3 tests/mem/test_family_index.py
	python3 tests/translator/test_inarg_copy.py
	python3 tests/translator/test_sq_result.py
	mkdir -p build && g++ -O2 -o build/ti_assign_eq tests/translator/ti_assign_eq.cpp && build/ti_assign_eq
th-eesched:
	python3 tests/audit/eesched/run.py --quick
# native game-function replacements (src/platform/dc_gamefast.c) == the translated originals (bin2asm + mips2c)
th-gamefast:
	sh tests/asm_c/test_gamefast.sh
# noted moves of the player's proxy and the repeated pose of a fixed body (src/platform/dc_proxy.c) == the originals
th-proxy:
	sh tests/asm_c/test_proxy.sh
th-setpose:
	sh tests/asm_c/test_setpose.sh
test-host: th-proxy th-setpose
# pad button latch (src/platform/dc_padlatch.h): no tap between two reads is lost; negative controls
th-padlatch:
	sh tests/input/test_padlatch.sh
test-host: th-padlatch
# Options 'Frame Skip' row (src/platform/dc_fskip_menu.c): one step per Left / Right tap, however short
th-fskiptap: ; sh tests/input/test_fskip_tap.sh
test-host: th-fskiptap
# Auto frame skip (src/pvr/dc_gfx_policy.c): the game's vblank wait is not work
th-fskipauto: ; sh tests/pvr/test_fskip_auto.sh
test-host: th-fskipauto
# CRI ring chunk queue (src/platform/dc_rna.c): full queue, no chunk lost
th-rnafull: ; sh tests/aica/host_rna_full.sh
test-host: th-rnafull
# enemies at rest (src/platform/dc_proxyrest.c) against a stand-in, with negative controls
th-proxyrest: ; sh tests/asm_c/test_proxyrest.sh
test-host: th-proxyrest
# game behaviour policy (src/platform/dc_gamecut.c) against stub originals, with negative controls
th-gamecut:
	sh tests/asm_c/test_gamecut.sh
test-host: th-gamecut
# VRAM allocator (src/mem/dc_pvrmem.c: placement, exact holes) and the L2 victim policy (src/mem/dc_cold.c: span, floor, margin), code frames filled by 4 KiB parts
th-vram:
	sh tests/mem/pvrmem_host.sh
	sh tests/mem/heaptake_host.sh
	sh tests/mem/l2span_host.sh
	sh tests/mem/l2policy_host.sh
	sh tests/mem/parts_host.sh
	sh tests/mem/rapass_host.sh
	sh tests/mem/fileorder_host.sh
test-host: th-vram
# native sprintf / snprintf integer path (src/platform/dc_sprintf.c) == the translated originals and their callees
th-sprintf:
	sh tests/asm_c/test_sprintf.sh
test-host: th-sprintf
# gamecut native exact replacements (src/platform/dc_gamefast_gc.c) == the translated originals (bin2asm + mips2c)
th-gamefast-gc:
	sh tests/asm_c/test_gamefast_gc.sh
test-host: th-gamefast-gc
# libm kernels, sinf, tanf, rand (src/platform/dc_libmfast.c) == the translated originals
th-libmfast:
	sh tests/asm_c/test_libmfast.sh
test-host: th-libmfast
# draw submission native exact replacements (src/platform/dc_drawsub.c) == the translated originals (bin2asm + mips2c;
# the VU0 helpers from their matched decomp asm)
th-drawsub:
	sh tests/asm_c/test_drawsub.sh
test-host: th-drawsub
# motion sampling native exact replacements (src/platform/dc_motion.c) == the translated originals
th-motion:
	sh tests/asm_c/test_motion.sh
test-host: th-motion
# particle draw preparation and update (src/platform/dc_particle.c) == the translated originals
th-particle: ; sh tests/asm_c/test_particle.sh && sh tests/asm_c/test_partupd.sh && sh tests/asm_c/test_fxlate.sh
test-host: th-particle
# the experience orbs (src/platform/dc_orb.c) == the translated originals
th-orb: ; sh tests/asm_c/test_orb.sh
test-host: th-orb
# the trail ribbon (src/platform/dc_trail.c) == the translated original
th-trail: ; sh tests/asm_c/test_trail.sh
test-host: th-trail
# its quad packet drawn without the VU1 kernels (src/platform/dc_quad.c) == the kernels' TA entries; needs the host objects of tests/vu1/Makefile
th-quad: ; if ls build-vu1/obj/vu1_gen_*.o >/dev/null 2>&1; then sh tests/vu1/quad_eq.sh; else echo "quad_eq: SKIP (no build-vu1/obj)"; fi
test-host: th-quad
# NN view culling native exact replacements (src/platform/dc_nncull.c) == the translated originals
th-nncull:
	sh tests/asm_c/test_nncull.sh
test-host: th-nncull
# rings: their draws in the same file == the translated originals
th-rings: ; sh tests/asm_c/test_rings.sh
test-host: th-rings
# chip draw (src/platform/dc_chipdraw.c) == the translated originals, but for passes with nothing to draw
th-chipdraw: ; sh tests/asm_c/test_chipdraw.sh
th-hidden: ; sh tests/asm_c/test_hidden.sh
test-host: th-chipdraw th-hidden
# creation of particle emitters (src/game/asm_c/emit_new_00106E70.cpp) == the translated originals
th-emitnew:
	sh tests/asm_c/test_emitnew.sh
test-host: th-emitnew
# marks of the night gauges (src/game/asm_c/pips*) == the translated originals
th-pips: ; sh tests/asm_c/test_pips.sh
test-host: th-pips
# places of new particles (src/game/asm_c/emit_*) == the translated originals
th-emitpos: ; sh tests/asm_c/test_emitpos.sh
test-host: th-emitpos
th-padclear: ; sh tests/asm_c/test_padclear.sh
test-host: th-padclear
# the hash map of the body collision (src/platform/dc_island.c) finds what the original's finds
th-ddmap: ; sh tests/asm_c/test_ddmap.sh
test-host: th-ddmap
th-hudname: ; sh tests/asm_c/test_hudname.sh
test-host: th-hudname
th-stripput: ; sh tests/asm_c/test_stripput.sh
test-host: th-stripput
th-places: ; sh tests/asm_c/test_places.sh
test-host: th-places
th-modeldraw: ; sh tests/asm_c/test_modeldraw.sh
test-host: th-modeldraw
th-bossshots: ; sh tests/asm_c/test_bossshots.sh
test-host: th-bossshots
th-ringmakers: ; sh tests/asm_c/test_ringmakers.sh
test-host: th-ringmakers
th-nodefind: ; sh tests/asm_c/test_nodefind.sh
test-host: th-nodefind
th-bvcast: ; sh tests/asm_c/test_bvcast.sh
test-host: th-bvcast
th-matanim: ; sh tests/asm_c/test_matanim.sh
test-host: th-matanim
th-mstate: ; sh tests/asm_c/test_mstate.sh
test-host: th-mstate
th-effectstep: ; sh tests/asm_c/test_effectstep.sh
test-host: th-effectstep
th-freeid: ; sh tests/asm_c/test_freeid.sh
th-hull: ; sh tests/asm_c/test_hull.sh build/game/argmask_eff.txt
test-host: th-freeid th-hull
# parameter lookups of the player states (src/game/asm_c/param*) == the translated originals
th-param: ; sh tests/asm_c/test_param.sh
test-host: th-param
# GS / VIF packet builder native exact replacements (src/platform/dc_gspacket.c) == the translated originals
th-gspacket:
	sh tests/asm_c/test_gspacket.sh
	sh tests/asm_c/gp_rec.sh   # the register records do what the packets they replace do
test-host: th-gspacket
# the matrix object wrappers (src/platform/dc_matobj.c) == the translated originals
th-matobj: ; sh tests/asm_c/test_matobj.sh; sh tests/asm_c/test_camset.sh
test-host: th-matobj
# CSD native exact replacements (src/platform/dc_csdfast.c) == the translated originals (bin2asm + mips2c, game masks)
th-csdfast:
	sh tests/asm_c/test_csdfast.sh
th-csdscene:   # what the CSD natives leave out (redraws that change nothing): whole scenes, drawn data against the original
	sh tests/asm_c/test_csdscene.sh
test-host: th-csdscene
test-host: th-csdfast
# a message's handler by name (src/game/asm_c/msg_find_0010C6C0.cpp) == the translated original
th-msgfind: ; sh tests/asm_c/test_msgfind.sh
test-host: th-msgfind
# CSD key track and range draw (src/game/asm_c/csd_track_0028B220.cpp, csd_range_002841E0.cpp, csd_step_00284150.cpp) == the translated originals
th-csdtrack: ; sh tests/asm_c/test_csdtrack.sh
test-host: th-csdtrack
# CSD per-node transform native (src/game/asm_c/csd_node_0028A380.cpp) == the decomp units it folds into one
th-csd-node: ; sh tests/asm_c/test_csd_node.sh
# PS2 libc memcpy alias (src/platform/dc_ps2mem.c, sdk_map 0x0067EB10) == the translated original, overlaps included
th-ps2mem: ; sh tests/asm_c/test_ps2mem.sh
test-host: th-ps2mem
# CRI DTR / SJ / server native exact replacements (src/platform/dc_cridtr.c) == the translated originals
th-cridtr:
	sh tests/asm_c/test_cridtr.sh
test-host: th-cridtr
# CRI server ticks only when they have work (src/platform/dc_critick.c): sessions and states, tick always == skip
th-critick:
	sh tests/asm_c/test_critick.sh
test-host: th-critick
# message dispatch by type (src/platform/dc_msgmap.c) == the translated originals
th-msgmap:
	sh tests/asm_c/test_msgmap.sh
test-host: th-msgmap
# NN material setup native exact replacement (src/platform/dc_nnmat.c) == the translated original
th-nnmat:
	sh tests/asm_c/test_nnmat.sh
test-host: th-nnmat
th-nntex:
	sh tests/asm_c/test_nntex.sh
test-host: th-nntex
# decoded wavelet blocks kept between updates (src/platform/dc_hkachunk.c): sampled tracks == the original without a cache
th-hkachunk: ; sh tests/asm_c/test_hkachunk.sh
test-host: th-hkachunk
# Havok's constraint solver 0x5B3F70 (src/game/asm_c/hk_solver_005B3F70.cpp) == the translated original with its VU0 micro program
th-hksolver: ; sh tests/asm_c/test_hksolver.sh

# capsule against triangle and capsule 0x6331D0 / 0x566950 / 0x632E60 / 0x564CC0 (src/game/asm_c/capsule_*.cpp) == the translated originals
th-capsule: ; sh tests/asm_c/test_capsule.sh
test-host: th-hksolver
# the solver's contact rows 0x5AFA40 (src/game/asm_c/hk_contact_005AFA40.cpp) == the translated original with its VU0 micro program
th-hkcontact: ; sh tests/asm_c/test_hkcontact.sh
test-host: th-hkcontact
# Havok's contact dispatch 0x5F4ED0, 0x5924C0, 0x5FFB40, 0x5FC650 (src/game/asm_c/hk_*.cpp) == the translated originals, callees logged
th-hkagents: ; sh tests/asm_c/test_hkagents.sh
test-host: th-hkagents
# Havok penetration depth 0061BD00 (src/game/asm_c/hk_depth_0061BD00.cpp) == the translated original with its helpers
th-hkdepth: ; sh tests/asm_c/test_hkdepth.sh
test-host: th-hkdepth
# bounding tree (MOPP) walks 00630FE0 (box), 0062F5E0 (ray) (src/game/asm_c/mopp_*.cpp) == the translated originals
th-mopp: ; sh tests/asm_c/test_mopp.sh
test-host: th-mopp
# Havok box bounds 00594AF0, box-box set-up 005F4700, island walk 006372C0 (src/game/asm_c/hk_box*.cpp, hk_island_*.cpp) == the originals
th-hkbox: ; sh tests/asm_c/test_hkbox.sh
test-host: th-hkbox
th-hkboxman: ; sh tests/asm_c/test_hkboxman.sh
test-host: th-hkboxman
th-sapout: ; sh tests/asm_c/test_sapout.sh
test-host: th-sapout
th-lights: ; sh tests/asm_c/test_lights.sh
test-host: th-lights
th-handle: ; sh tests/asm_c/test_handle.sh
test-host: th-handle
# proxy solver 005B1620, nearest-point parts 0061E8A0 / 00620900, turned ray 0059FF00 (src/game/asm_c) == the originals
th-simplex: ; sh tests/asm_c/test_simplex.sh
th-gsktri: ; sh tests/asm_c/test_gsktri.sh
test-host: th-simplex th-gsktri
# Havok hull step 0061AB00, support vertex 0061A8C0 (src/game/asm_c) == the originals
th-hkepa: ; sh tests/asm_c/test_hkepa.sh
test-host: th-hkepa
# Havok step of rigid motions 005D46C0, 005D66B0 (src/game/asm_c/hk_motion_*.cpp) == the originals
th-hkmotion: ; sh tests/asm_c/test_hkmotion.sh
test-host: th-hkmotion
# Havok contact manifold 0061C050, 006209F0, 00601490, 00615610 (src/game/asm_c/hk_{hullpair,gskpoint,manifold}_*.cpp) == the originals
th-hkmanifold: ; sh tests/asm_c/test_hkmanifold.sh
test-host: th-hkmanifold
# Havok's result pass after the solver 005B71C8 (src/game/asm_c/hk_export_005B71C8.cpp) == the translated original
th-hkexport: ; sh tests/asm_c/test_hkexport.sh
test-host: th-hkexport
# displayer list walk + DisplayerBase draw call (src/pvr/dc_gfx_policy.c) == the translated originals
th-displist: ; sh tests/asm_c/test_displist.sh
test-host: th-displist
# CSD cast draw 0028A380 (src/platform/dc_csdfast.c) == the translated original
th-csdplace: ; sh tests/asm_c/test_csdplace.sh
test-host: th-csdplace
# CSD cast draw 0028C2D0 / 0028C400 / 0028CA20 / 00525760 (src/platform/dc_csddraw.c) == the translated walk 0028C0A0
th-csddraw: ; sh tests/asm_c/test_csddraw.sh
test-host: th-csddraw
# GD-ROM commands (src/platform/dc_gdread.h) with a fake BIOS: failed, half, short, late, endless reads, disc change
th-gdread: ; sh tests/gdrom/gdread_host.sh
test-host: th-gdread
# text lines 0034CDA0 / 0034DA10 (src/platform/dc_csddraw.c): the same quads and registers as the originals, one packet a line
th-textline: ; sh tests/asm_c/test_textline.sh
test-host: th-textline
th-cardpage: ; bash tests/vmu/cardpage.sh
test-host: th-cardpage
# 2D quads of the GIF parser (src/pvr/gs_pvr.c quad_run) == packed_fast, quad by quad
th-quadrun: ; sh tests/pvr/quad_run.sh
test-host: th-quadrun
th-bits: ; mkdir -p build && cc -O2 -o build/bits_host tests/mem/bits_host.c && build/bits_host   # src/platform/dc_bits.c
test-host: th-bits
# Havok animation sample-and-combine native exact replacement (src/platform/dc_hkasample.c) == the translated original
th-hkasample:
	sh tests/asm_c/test_hkasample.sh
test-host: th-hkasample
# Havok pose passes (src/platform/dc_hkpose.c) == the translated originals
th-hkpose: ; sh tests/asm_c/test_hkpose.sh
test-host: th-hkpose
# COLD.BIN pages (src/mem/dc_lzp.c, coldlz.c): synthetic in-place hazards, the last link's .cold image if built, mutants
th-meshcull:
	sh tests/asm_c/test_meshcull.sh
# assembly kernels (dc_xfpoint.h, dc_drawsub.c, dc_meshcull.c) on a small SH-4 interpreter, no emulator
th-sh4kern:
	sh tests/sh4/kern.sh
	sh tests/sh4/maskwatch.sh
th-lzp:
	sh tests/mem/lzp/host.sh $(wildcard build/COLD.plain)
# BENCH=1 disc: ms per update averaging (src/platform/dc_bench_stat.h) on made-up update times
th-bench:
	mkdir -p build && cc -O1 -Wall -Isrc/platform tests/bench/stat_host.c -o build/bench_stat && build/bench_stat
test-host: th-bench
# easy builder (easybuild/): plans vs the Makefile targets, package.sh contents (no game data / build output / MW compiler)
th-easybuild:
	python3 tests/easybuild/test_easybuild.py
test-host: th-easybuild
.PHONY: test-host test_mmi th-vu1rt th-vif1 th-mem th-vmu th-gdrom th-movie th-rules th-eesched th-gamefast th-lzp th-meshcull th-sh4kern th-easybuild th-csd-node th-ps2mem th-bench

# ---------------- reproducible GDI pipeline (all translation/conversion at build time) ----------------
# make gdi   : extract -> convert assets -> translate+compile+link game code -> pack disc -> GDI -> validate
# make run   : boot the GDI in flycast-headless (serial -> build/run/serial.txt)
# Each asset stage is stamp-driven: reruns only when its script (or the original game files) change.
GAME   ?= $(HOME)/Desktop/game
A       = assets
DISC    = $(A)/converted/disc
ST      = build/stamps
PY      = python3 -I

$(ST)/extract: $(A)/tools/afs_extract.py
	@mkdir -p $(ST)
	$(PY) $(A)/tools/afs_extract.py $(GAME)/PS2ROOT/ONEPS2.AFS $(A)/extracted/oneps2 && touch $@
# .DT textures (converted/tex): not on the gdi path (the AFS carries native PVN1 leaves, below); kept for tools.
# Asset catalogue (format/category per extracted file): read by aica_convert.py, pvrtex.py and the button survey.
# Consumers take it order-only: they need it to exist; its content changes only with the extraction, which already
# reruns them through $(ST)/extract (sprint 2026-12-13: it was a manual step, so a fresh tree could not build).
$(A)/manifest.csv: $(ST)/extract $(A)/tools/build_manifest.py
	$(PY) $(A)/tools/build_manifest.py $(GAME) $(A)
$(ST)/textures: $(ST)/extract $(A)/tools/convert_textures.py $(A)/tools/svr.py
	$(PY) $(A)/tools/convert_textures.py $(A) --jobs 2 && touch $@
# converted/svr_index.tsv (sha1 -> path of every unpacked .svr; gen_buttons.py input) without the .DT conversion:
# same file and cache key as the textures stage (convert_textures.svr_index), reused while the extraction is unchanged.
$(ST)/svrindex: $(ST)/extract $(A)/tools/pvrtex/svr_index.py $(A)/tools/convert_textures.py
	$(PY) $(A)/tools/pvrtex/svr_index.py $(A) && touch $@
# Dreamcast button prompts (build time): PS2 prompt icons/glyphs/text rewritten in copies of the original leaves
# (converted/buttons/, keyed by original sha1; docs/BUTTONS.md), substituted into the AFS by the plugin below.
BTN = $(A)/tools/buttons
$(ST)/buttons: $(ST)/svrindex $(BTN)/gen_buttons.py $(BTN)/prompts.csv $(BTN)/dcglyphs.py $(BTN)/svrio.py $(BTN)/fcofte.py $(BTN)/survey.py | $(A)/manifest.csv
	$(PY) $(BTN)/gen_buttons.py $(A) && touch $@
# Dreamcast memory-card wording (build time, docs/VMU.md "Dreamcast wording"): the caution/save/telop message tables
# rewritten in copies (converted/vmutext/, keyed by original sha1; "VMU in Controller A, Expansion Socket N", sizes in
# VMU blocks from src/vmu/vmu_card.h's capacity mapping), substituted by the plugin below. Its leaves are disjoint from
# the buttons leaves (asserted against converted/buttons/map.csv, hence the dependency).
VMT = $(A)/tools/vmutext
$(ST)/vmutext: $(ST)/extract $(ST)/buttons $(VMT)/vmutext.py $(VMT)/fskip_menu.py $(VMT)/wording.csv $(VMT)/glyphs.csv $(BTN)/fcofte.py $(BTN)/fcorender.py $(BTN)/svrio.py src/vmu/vmu_card.h
	$(PY) $(VMT)/vmutext.py $(A) && touch $@
# Build-time PVR textures (assets/tools/pvrtex/afs_plugin.py, docs/PVR.md "Native leaves"): every .svr leaf and every
# SVR embedded in a .nep is stored in its PowerVR2-native form (PVN1: original GBIX/PVRT header, stub, native records);
# src/pvr binds the game's uploads by source address, nothing is converted at runtime. Replaces the converted/tex .DT
# outputs (no longer an AFS input). PVRTEX_OUT: VQ encode cache + inventory index (a cold build encodes ~3,300 T8
# textures, ~0.45 s each; seed it from build-pvr/pvrtex/vq to skip that).
PVRTEX_OUT ?= $(A)/converted/pvrtex
PVRTEX_DEPS = $(A)/tools/pvrtex/afs_plugin.py $(A)/tools/pvrtex/join.py $(A)/tools/pvrtex/join.tsv $(A)/tools/pvrtex/pvrtex.py $(A)/tools/pvrtex/pvrhash.c src/pvr/pvr_hash.h $(A)/tools/svr.py
# Plugin chain (fixed order, not in AFS_FLAGS): pvrtex first, vmutext just before buttons, buttons LAST. The buttons
# plugin substitutes the DC prompt leaf, then hands the substituted .svr to the pvrtex converter (through vmutext,
# which passes every leaf it does not reword unchanged), so its PVN1 records and identity come from the
# substituted pixels; prompt textures are never VQ (pvrtex class 'btn'). .nep: pvrtex only; .fco: buttons only.
# .dat SE banks: src/aica/tools/afs_plugin_aica.py (AICA ADPCM, docs/AICA.md). vmutext: memory-card message .fco/.fte
# and their glyph-atlas .svr (handed on to pvrtex like a prompt .svr); buttons passes them through unchanged.
AFS_PLUGINS = --plugin $(A)/tools/pvrtex/afs_plugin.py --plugin src/aica/tools/afs_plugin_aica.py --plugin $(VMT)/afs_plugin.py --plugin $(BTN)/afs_plugin.py --plugin $(A)/tools/sno/afs_plugin.py --plugin $(A)/tools/sno/nep_plugin.py --plugin $(A)/tools/sno/hidden_plugin.py
# AFS_FLAGS: --jobs N parallel entry compression (output identical for any N; entries cached in converted/afs_cache,
# converted leaves in converted/leaf_cache). --leaf-share writes DCZ2 entries (reader in src/platform/cri_adxf_dc.c).
# Leaves are shared by their bytes AFTER the plugins (PVN1 / substituted prompts), so a prompt never shares with a PS2
# copy, and identical PVN1 leaves of different entries are stored once. Streams are LZ4-sequence DCZ3/DCZ4 (build_dc_afs.py) (the only encoder:
# 7-Zip's DEFLATE was ~4-5% smaller but 19% slower to inflate on the SH-4, its many small blocks; build_dc_afs.py).
# --leaf-share MIN: a leaf group several entries contain is stored once only when that saves >= MIN bytes per extra
# read, since every other entry holding it then seeks to the owner's copy (70-200 ms on a GD-ROM). 4 MiB: no group
# of the AFS qualifies today, each entry reads one contiguous extent; repeats inside one entry stay shared (no extra
# read). 2026-12-20, LZ AFS rebuilt from its own entries (tests/gdrom/host_loadcount.c):
# 154.0 -> 211.7 MB, 378 -> 0 seeks inside whole-entry reads, 1146 DCZ4 reads 161.5 -> 122.5 s projected HW.
AFS_FLAGS ?= --jobs 2 --leaf-share 4194304
# RAM rule (docs/PVR.md "RAM rule"): no stored AFS entry may be larger in RAM (inflated) than its PS2 original.
# ram_plan.py measures every stored entry with the gates only and lists the T8 SVRs that take their VQ form below the
# gate (best PSNR first, class floors ui 26 / world, chr, fx 24 dB), written to PVRTEX_OUT/ram_plan.tsv and read by the
# pvrtex plugin (part of its cache tag); PVRTEX_OUT/ram_plan.txt reports what stays larger (PAL4 leaf overhead). Texture
# plugins only (the AICA SE-bank plugin keeps every size); unplanned leaves use their own cache tag (warm VQ cache:
# 177-235 s with 2 jobs, measured).
# t4_plan.py: palette RAM plan (4-bit textures of a stage whose distinct CLUTs exceed the palette budget are baked to
# direct colour / VQ at build time; afs_plugin.py reads $(PVRTEX_OUT)/t4_plan.tsv). Runs before ram_plan and the AFS stage,
# after buttons (button prompts, converted/buttons/map.csv, are class 'btn': never baked, their CLUTs never planned).
$(ST)/t4plan: $(ST)/extract $(ST)/buttons $(A)/tools/pvrtex/t4_plan.py $(PVRTEX_DEPS) | $(A)/manifest.csv
	@mkdir -p $(ST)
	PVRTEX_OUT=$(PVRTEX_OUT) $(PY) $(A)/tools/pvrtex/t4_plan.py $(A) $(PVRTEX_OUT)/t4_plan.tsv && touch $@
$(ST)/ramplan: $(ST)/extract $(ST)/t4plan $(ST)/buttons $(ST)/vmutext $(BTN)/afs_plugin.py $(VMT)/afs_plugin.py $(A)/tools/build_dc_afs.py $(A)/tools/pvrtex/ram_plan.py $(PVRTEX_DEPS) | $(A)/manifest.csv
	PVRTEX_OUT=$(PVRTEX_OUT) $(PY) $(A)/tools/pvrtex/ram_plan.py $(A) --jobs 2 --plugin $(A)/tools/pvrtex/afs_plugin.py --plugin $(VMT)/afs_plugin.py --plugin $(BTN)/afs_plugin.py && touch $@
# The AICA plugin also splits every SE bank: its wave data (SPU part) goes to $(DISC)/SEBANK.BIN, written by the same run
# (plugin PACK); the AFS leaf keeps a stub and DCZ2 SKIP segments the reader never writes (docs/AICA.md "SE bank pack").
$(ST)/afs: $(ST)/extract $(ST)/t4plan $(ST)/buttons $(ST)/vmutext $(ST)/aica $(ST)/ramplan $(BTN)/afs_plugin.py $(VMT)/afs_plugin.py $(A)/tools/build_dc_afs.py $(A)/tools/sno/strips.c $(A)/tools/sno/layers.py $(PVRTEX_DEPS) src/aica/tools/afs_plugin_aica.py $(A)/afs_order.txt $(A)/afs_grid.txt $(A)/tools/sno/afs_plugin.py $(A)/tools/sno/nep_plugin.py $(A)/tools/sno/hidden_plugin.py $(wildcard $(A)/hidden/*.hid) | $(A)/manifest.csv
	@mkdir -p $(DISC)
	PVRTEX_OUT=$(PVRTEX_OUT) $(PY) $(A)/tools/build_dc_afs.py $(A) $(DISC)/ONEPS2.AFS $(AFS_FLAGS) $(AFS_PLUGINS) --tags $@ && touch $@
# The stamp holds the converter tags the AFS was built with; AFS_TAGCHECK fails when they differ from the tree's (a seeded or
# copied build dir: 2026-12-21 a release GDI shipped an AFS from before the UI class fix fd761aa1, options labels and VMU
# text at 1/8). With --rm it also deletes the stamp, so the next make rebuilds the AFS (dist does that by itself).
AFS_TAGCHECK = PVRTEX_OUT=$(PVRTEX_OUT) $(PY) $(A)/tools/build_dc_afs.py $(A) $(DISC)/ONEPS2.AFS $(AFS_FLAGS) $(AFS_PLUGINS) --check-tags $(ST)/afs
# AICA build-time audio conversion (no runtime decode): SE banks -> converted/aica/se (packed into ONEPS2.AFS by
# the plugin above); every PS2ROOT/ADX ADX/AIX -> AST1 at the 32 kHz music policy, written to the disc tree at the
# original path and name (played by the ADXT/AIXP shim; replaces convert_audio.py's ADX re-encode: the original
# decoder cannot read AST1, so the shim wraps above and this stage go together).
$(ST)/aica: $(ST)/extract src/aica/tools/aica_convert.py build/host/vag2aica | $(A)/manifest.csv
	@mkdir -p $(ST)
	$(PY) src/aica/tools/aica_convert.py $(GAME) $(A) $(A)/converted/aica --only se --jobs 2 --tools build/host && touch $@
$(ST)/audio: src/aica/tools/aica_convert.py build/host/adx2aica | $(A)/manifest.csv
	@mkdir -p $(ST) $(DISC)
	$(PY) src/aica/tools/aica_convert.py $(GAME) $(A) $(A)/converted/aica --only adx --jobs 2 --tools build/host --rate 32000 --disc $(DISC) && touch $@
$(ST)/movies: $(A)/tools/convert_movies.py $(A)/tools/sfd_demux.py
	@mkdir -p $(ST)
	$(PY) $(A)/tools/convert_movies.py $(GAME) $(A) && touch $@
# Movie audio (src/aica/aica_movie.h, played by the movie player): every SFD's audio track -> one-shot AST1,
# 22,050 Hz, timing preserved, at $(DISC)/PS2_MOV/<dir>/<NAME>.AST next to <NAME>.M1V (replaces <NAME>.ADX on the disc)
$(ST)/movie_audio: src/aica/tools/aica_convert.py $(A)/tools/sfd_demux.py build/host/adx2aica
	@mkdir -p $(ST) $(DISC)
	$(PY) src/aica/tools/aica_convert.py $(GAME) $(A) $(A)/converted/aica --only mov --jobs 2 --tools build/host --disc $(DISC) && touch $@
build/psdata.bin: tools/make_psdata.py ../../orig/SLUS_218.46
	python3 tools/make_psdata.py ../../orig/SLUS_218.46 $@
# Code pointers in the data window (gamelink's fnptr.c game_fnptr list) are patched into PSDATA.BIN at build time from
# the linked ELF (fnptr.o's .fnptr_build: not loaded, resolved by the link itself), so PSDATA.BIN belongs to that link.
$(DISC)/PSDATA.BIN: build/psdata.bin tools/make_psdata.py $(TARGET)
	@mkdir -p $(DISC)
	python3 tools/make_psdata.py --z $< $@ --fnptr $(TARGET)   # DCZ1 on disc; build/psdata.bin stays raw (gamelink input)
# PS2 memory-card icon (MAutoSave 0x4FD250 loads it through ADXF at init and keeps it as the vew.ico save data;
# missing -> save state 0x4F9040 fails every save with -20 before any card call). Copied unchanged.
$(DISC)/ICONS/ICON.ICO: $(GAME)/PS2ROOT/ICONS/ICON.ICO
	@mkdir -p $(dir $@)
	cp $< $@
# MOVIES=1 only for the final build (after gameplay is confirmed at target frame rate). Development GDIs omit
# PS2_MOV/ (user directive 2026-12-06); if the game crashes without them, stage dummy movie files instead.
# MOVIES=0: the real PS2_MOV/ is excluded and dummy movies take its place (without them MAttract's SEGA logo
# fails, DCMV_ERROR, and the attract never reaches the title): one video-only M1V per SFD with the real
# conversion's frame rate and playback length (max of video and audio), dark picture + position bar, 58 files,
# 4,201 s, 6.9 MB; written outside $(DISC) (whose PS2_MOV/ holds the real files) and merged by make_gdi --overlay.
MOVIES ?= 0
MOVIE_DUMMY = $(A)/converted/movie_dummy
$(ST)/movie_dummy: $(A)/tools/make_dummy_movies.py $(A)/sfd_inventory.csv
	@mkdir -p $(ST)
	$(PY) $(A)/tools/make_dummy_movies.py $(GAME) $(A) $(MOVIE_DUMMY) && touch $@
ifeq ($(MOVIES),1)
ASSET_DEPS = $(ST)/afs $(ST)/audio $(ST)/movies $(ST)/movie_audio $(DISC)/PSDATA.BIN $(DISC)/ICONS/ICON.ICO
GDI_EXCL   =
else
ASSET_DEPS = $(ST)/afs $(ST)/audio $(ST)/movie_dummy $(DISC)/PSDATA.BIN $(DISC)/ICONS/ICON.ICO
GDI_EXCL   = --exclude PS2_MOV --overlay $(MOVIE_DUMMY)/disc
endif
assets: $(ASSET_DEPS)

# make_gdi.py reads $(DISC) in place (no tree copy) and updates build/gdi incrementally: only changed extents
# (normally just 1ST_READ.BIN) are rewritten; the image bytes equal a from-scratch build (docs/BUILD_PERF.md).
# Code overlays (tools/overlays.py, src/platform/dc_overlay.c): the 11 MWo3 BINs translated ahead of time into per-overlay
# SH-4 images linked against $(TARGET) -> $(DISC)/BIN/<NAME>.SH4, next to the original <NAME>.BIN the game reads. The image
# step proves no overlay code runs masked / in an interrupt handler (tests/mem/pinned.py overlay contexts, cached in
# $(OVL)/pinned_ovl.pkl) and that the MIPS text is never read ($(OVL)/textproof.json): the images are demand-paged, the
# hot functions of src/platform/dc_overlay_hot.txt (overlays.py hot, PROF samples) linked first in each window, the rest of the
# enemy images by enemy type (src/platform/dc_overlay_order.txt, tools/ovl_order.py).
OVL = build/overlays
# overlays.py imports rabbitizer (venv)
VPY ?= $(HOME)/src/venv/bin/python
$(OVL)/stamp: tools/overlays.py tools/mips2c.py build/game/objs.list build/game.stamp
	$(VPY) tools/overlays.py build --out $(OVL) --funcs build/game/funcaddrs.txt --masks build/game/argmask_eff.txt --jobs 4 && touch $@
$(ST)/ovl: $(TARGET) $(OVL)/stamp build/coldlz src/platform/dc_overlay.h src/platform/dc_overlay_hot.txt src/platform/dc_overlay_order.txt tests/mem/pinned.py
	@mkdir -p $(ST)
	$(VPY) tools/overlays.py image --out $(OVL) --elf $(TARGET) --disc $(DISC) && touch $@
build/gdi/disc.gdi: $(TARGET) build/coldlz $(ASSET_DEPS) $(ST)/ovl tools/make_gdi.py tools/validate_gdi.py
	$(AFS_TAGCHECK) --rm
	python3 tools/make_gdi.py $(TARGET) $(DISC) build/gdi $(GDI_EXCL)
	python3 tools/validate_gdi.py build/gdi $(DISC) $(GDI_EXCL)
	@touch $@
gdi: build/gdi/disc.gdi
# launcher only (stock flycast-headless frontend, no verdict, ~100-120 s); regression runs are tools/gates.sh
run: gdi
	FLYCAST_FULLMMU=1 tools/run_flycast.sh build/gdi/disc.gdi 1800
# Scripted controller (tools/input, docs/INPUT_TEST.md): drives the game through the Maple bus like a player, with a VMU
# in A1 and a vibration pack in A2, and checks serial markers. Exit status = pass/fail; output build-input/run_<name>/.
#   make play [SCRIPT=tests/input/game/options.pad] (default: the Dragon Road gate pad)
#   make input-regress: options.pad (changes + applies settings, options save) -> vmu_save_load.pad (reboot with that
#   card) on one system dir. title_menu.pad is manual only (covered by b19_reload + options); new_game.pad is parked
#   until gameplay runs at speed (it cannot reach playable within the 2-minute step cap)
#   make input-padtest: DS2 semantics of the pad path (src/platform/dc_rpc_pad.c) on a test ELF, stock pad and full
#   controller (Z/C/D -> Select/L2/R2); no game build needed
SCRIPT ?= tests/stage/dragon_road_a1.pad
INPUT_RUN = python3 tools/input/run_script.py $(1) build/gdi/disc.gdi   # stock 16 MiB only (2026-12-09)
play: gdi
	$(call INPUT_RUN,$(SCRIPT))
input-regress: gdi
	rm -rf build-input/regress_sys
	$(call INPUT_RUN,tests/input/game/options.pad) --system build-input/regress_sys
	$(call INPUT_RUN,tests/input/game/vmu_save_load.pad) --system build-input/regress_sys
input-padtest:
	tools/memguard.sh 1200 $(MAKE) -C tests/input -j2
	python3 tools/input/run_script.py tests/input/padtest.pad build-input/padtest.elf
	python3 tools/input/run_script.py tests/input/padtest_full.pad build-input/padtest.elf --out build-input/run_padtest_full
.PHONY: play input-regress input-padtest
# Distributable: the one profile (DC_RELEASE main.c, TRACE=0: no per-entry trace store in translated code, every dev
# switch off), movies included, compact track 3 (no padding to the end of the high-density area), category size report,
# whole-file content check, 700 MB cap (decimal, CD-R safe). Output build/dist/. Builds in build/ like a dev build: the
# next dev build re-keys the TRACE-dependent mips2c objects (object-store hits once both sets were built).
DIST_VARS = TRACE=0 MOVIES=1 DIAG=0 WATCH= DBGRING= SQCHECK= WDDUMP= PAD= FPUDETECT= DEVHEAP= ADXFTRACE= VU1PROF= HEAPLOG= GSDISP= PROF=0 BENCH=0 NOSTATS=1
dist:
	-$(AFS_TAGCHECK) --rm
	$(MAKE) $(DIST_VARS) $(TARGET) assets $(ST)/ovl
	$(AFS_TAGCHECK)
	python3 tools/make_gdi.py $(TARGET) $(DISC) build/dist --layout end
	python3 -I assets/tools/disc_budget.py $(DISC) --boot build/dist/1ST_READ.BIN
	python3 tools/validate_gdi.py build/dist $(DISC) --full --cap 1073741824
.PHONY: assets gdi run dist test_vu0
# CD-R self-boot DiscJuggler image of the same content as the GDI (tools/make_cdi.py; cdi4dc at $CDI4DC). Output build/unleashed.cdi.
cdi: $(TARGET) assets $(ST)/ovl tools/make_cdi.py
	$(AFS_TAGCHECK) --rm
	tools/memguard.sh 1500 python3 tools/make_cdi.py $(TARGET) $(DISC) build/unleashed.cdi $(GDI_EXCL)
.PHONY: cdi
# Release CDI (easybuild): the dist profile with dummy movies (the final CDI's content: 58 dummy M1V, real movies do not fit 700 MB). Output build/unleashed.cdi.
dist-cdi:
	$(MAKE) $(subst MOVIES=1,MOVIES=0,$(DIST_VARS)) cdi
.PHONY: dist-cdi
# Self-contained easy-builder zips (easybuild/package.sh; README-EASYBUILD.md): build-easy/SonicUnleashedDC-Builder-{Linux,Windows}.zip,
# regenerated from the current tree (toolchain + tools + python + source snapshot; never game data, build outputs, tools/local)
easybuild-zips:
	easybuild/package.sh build-easy
.PHONY: easybuild-zips
