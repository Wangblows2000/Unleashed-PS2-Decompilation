# Sonic Unleashed Dreamcast port. Build: . ./env.sh && make -j6 gdi   (make run: boot in flycast)
TARGET  = build/unleashed.elf
# DIAG=1: boot diagnostics (src/platform/dc_diag_cd.c wrappers, heap descriptor watch); off in normal builds
DIAG   ?= 0
# WATCH=0xADDR (dev): UBC operand-write watch on one longword, logs pc/pr/value (src/platform/dc_mips_rt.c)
WATCH  ?=
# GS->PVR backend v2 (src/pvr, docs/PVR.md) replaces src/platform/dc_gs_pvr.c (same API, dc_gs_pvr.h); its TA and
# texture DMA use the shared queue of src/dma/dc_dma.c (already in SRCS below).
SRCS    = $(filter-out src/platform/dc_gs_pvr.c $(if $(filter 1,$(DIAG)),,src/platform/dc_diag_cd.c),$(wildcard src/*.c src/platform/*.c)) \
          src/pvr/gs_pvr.c src/pvr/pvr_ta.c
SRCS   += src/dma/dc_dma.c   # dc_disc: GD-ROM DMA straight into PS2-mapped memory (weak refs; docs/GDROM.md)
SRCS   += $(if $(FPUDETECT),src/fpu/dc_fpu_ee.c)   # dev: EE float-semantics trap detector (docs/ABI_AUDIT.md)
OBJS    = $(patsubst src/%.c,build/obj/%.o,$(SRCS))
KOS_CFLAGS += -Isrc -Wall $(if $(filter 1,$(DIAG)),-DDC_DIAG=1) $(if $(WATCH),-DDC_WATCH_ADDR=$(WATCH)u) $(if $(DBGRING),-DDC_DBGRING) $(if $(SQCHECK),-DDC_SQCHECK) $(if $(WDDUMP),-DDC_WD_DUMP=$(WDDUMP)u) $(if $(PAD),-DDC_PAD -DDC_PAD_STR='"$(PAD)"') $(if $(FPUDETECT),-DDC_FPU_DETECT) $(if $(DEVHEAP),-DDC_DEVHEAP)

# Build-variable stamp: changing DIAG/WATCH/SQCHECK/ASM_C/... rebuilds what they affect (platform objects, game link).
# ASM_C=1: link the hand-written C replacements in src/game/asm_c/ (opt-in until they pass a boot; see HANDOFF).
# TRACE=0: translated functions skip the per-entry dc_trace store (dc_trace_dump in fault reports then shows nothing
# useful); dev default 1. ARGSP=all: publish dc_mips_argsp before every translated call (default sel: only before
# calls whose callee may read incoming stack args; src/prof/patches/mips2c_codesize.md).
TRACE  ?= 1
ARGSP  ?= sel
export MIPS2C_TRACE = $(TRACE)
export MIPS2C_ARGSP = $(ARGSP)
CONFIG_VARS = DIAG=$(DIAG) WATCH=$(WATCH) DBGRING=$(DBGRING) SQCHECK=$(SQCHECK) WDDUMP=$(WDDUMP) PAD=$(PAD) ASM_C=$(ASM_C) FPUDETECT=$(FPUDETECT) TRACE=$(TRACE) ARGSP=$(ARGSP) DEVHEAP=$(DEVHEAP)
$(shell mkdir -p build; echo '$(CONFIG_VARS)' | cmp -s - build/config.stamp || echo '$(CONFIG_VARS)' > build/config.stamp)
export ASM_C

all: $(TARGET)

# PVRTEX=1 (default): release backend, no runtime texture conversion; textures come from the PVN1 native AFS leaves
# (assets/tools/integration_afs_full.patch). An upload without a record is logged as PVRTEX MISS (build-coverage bug).
# PVRTEX=0 (development): the runtime converter is compiled in again and converts such uploads (docs/PVR.md).
PVRTEX ?= 1
build/obj/pvr/%.o: KOS_CFLAGS += -Isrc/pvr -Isrc/platform $(if $(filter 1,$(PVRTEX)),,-DGS_PVR_DEV_CONVERT)

build/obj/%.o: src/%.c build/config.stamp
	@mkdir -p $(dir $@)
	kos-cc $(KOS_CFLAGS) -MMD -c $< -o $@

# Retained original game code (decomp ../../src), closure resolved by tools/gamelink.py from GAME_ROOTS.
GAME_ROOTS = func_004DEE60 func_004FF610 func_0067CBF8 table:0x00849AF0:0x0084A0F0
# Original functions wrapped (ld --wrap): callers reach __wrap_<f> (platform), which calls the original __real_<f>.
GAME_WRAPS = func_000D61D0 Heap_Alloc $(if $(filter 1,$(DIAG)),func_00670B98 StartupDump_UpdateLoad func_0010D150 func_00462890 func_000D54F0)
WATCH_WRAPS = memcpy memmove memset strcpy strncpy strcat sprintf func_0067EB10 func_0067EBC0 ADXF_ReadNw func_000E48A0
GAME_WRAPS += $(if $(WATCH),$(WATCH_WRAPS))
GAME_WRAPS += sqrtf   # EE sqrt.s = sqrt(|x|): src/platform/dc_ee_math.c (docs/ABI_AUDIT.md class 5)
GAME_WRAPS += $(if $(SQCHECK),func_0014B650 func_0014B7D0 func_00122000 func_0030A0C0 func_0030A2B0 func_00308580 func_0013EAD0)
# Variables gamelink (or mips2c under it) reads: only these re-run it. A new variable that reaches gamelink, exported
# ones included, goes here too. DIAG/WATCH/SQCHECK/FPUDETECT/DBGRING/WDDUMP/PAD change platform objects and the link
# line (GAME_WRAPS), never the game objects (docs/BUILD_PERF.md).
GAME_VARS = GAME_ROOTS=$(GAME_ROOTS) ASM_C=$(ASM_C) GAMELINK_BIN2ASM=$(GAMELINK_BIN2ASM) TRACE=$(TRACE) ARGSP=$(ARGSP)
$(shell mkdir -p build; echo '$(GAME_VARS)' | cmp -s - build/game.stamp || echo '$(GAME_VARS)' > build/game.stamp)
# MWCC aggregate-return / aggregate-argument ABI for decomp objects (GCC plugin, loaded by tools/gamelink.py)
GCC_PLUGIN_DIR = $(shell sh-elf-g++ -print-file-name=plugin)
build/mwret.so: tools/gccplugin/mwret.cc
	@mkdir -p build
	g++ -shared -fPIC -fno-rtti -O2 -I$(GCC_PLUGIN_DIR)/include $(if $(wildcard $(HOME)/src/gmpdev/root/usr/include),-I$(HOME)/src/gmpdev/root/usr/include/x86_64-linux-gnu -I$(HOME)/src/gmpdev/root/usr/include) -o $@ $<   # gmp.h: local dev headers (no sudo)

build/game/objs.list: build/mwret.so tools/gamelink.py tools/passthru_scan.py tools/mips2c.py tools/argmask.py tools/bin2asm.py tools/mwabi.py src/game/sdk_map.txt src/game/mw_vtables.csv src/game/force_bin.txt src/game/wide_indirect.txt build/game.stamp
	python3 tools/gamelink.py $(GAME_ROOTS)
build/game/stubs.o: build/game/objs.list
	kos-cc -c build/game/stubs.c -o $@
	kos-cc -c build/game/fnptr.c -o build/game/fnptr.o
	python3 tools/audit/gen_wide_ind.py src/game/wide_indirect.txt build/game/wide_ind.c   # docs/ABI_AUDIT.md class 2
	kos-cc -c -Os build/game/wide_ind.c -o build/game/wide_ind.o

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
build/obj/vu0/%.o: build/stamps/vu0
	@mkdir -p build/obj/vu0
	kos-cc $(KOS_CFLAGS) -O2 -Isrc/platform -c build/vu0/gen/$*.c -o $@
build/obj/vu1/%.o: build/stamps/vu1
	@mkdir -p $(dir $@)
	kos-cc $(KOS_CFLAGS) -O2 -Isrc/platform -c build/vu1/gen/$*.c -o $@

$(TARGET): $(OBJS) $(VU1_OBJS) $(VU0_OBJS) build/game/objs.list build/game/stubs.o build/config.stamp   # GAME_WRAPS
	kos-c++ -o $@ $(OBJS) $(VU1_OBJS) $(VU0_OBJS) @build/game/objs.list build/game/stubs.o build/game/fnptr.o build/game/wide_ind.o build/game/syms.ld $(foreach w,$(GAME_WRAPS),-Wl,--wrap=$(w))

clean:
	rm -rf build

-include $(OBJS:.o=.d)
.PHONY: all clean

# Host-side tests (native cc): make test GAME=~/Desktop/game
GAME ?= $(HOME)/Desktop/game
build/test_adxf: tests/test_adxf.c src/platform/cri_adxf_dc.c src/platform/cri_adxf_dc.h src/platform/dc_inflate.c
	@mkdir -p build
	cc -O2 -Wall -Isrc/platform tests/test_adxf.c src/platform/cri_adxf_dc.c src/platform/dc_inflate.c -o $@
test: build/test_adxf
	build/test_adxf $(GAME)/PS2ROOT assets/extracted/oneps2/raw
.PHONY: test

# host regression test: VU0 macro translation (tools/mips2c.py) of the original Matrix4_Multiply
test_vu0: tests/test_vu0_matrix.cpp tools/mips2c.py
	python3 tools/mips2c.py ../../src/gameplay/Matrix4_Multiply_005184C0.cpp build/test_mm.cpp
	g++ -O1 -w tests/test_vu0_matrix.cpp build/test_mm.cpp -o build/test_vu0 && build/test_vu0

test_mmi: tools/test_mmi.py tools/mips2c.py
	python3 tools/test_mmi.py build/test_mmi.cpp build/test_mmi.exp
	g++ -O1 -w build/test_mmi.cpp -o build/test_mmi && build/test_mmi | diff - build/test_mmi.exp && echo "test_mmi: OK"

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
$(ST)/textures: $(ST)/extract $(A)/tools/convert_textures.py $(A)/tools/svr.py
	$(PY) $(A)/tools/convert_textures.py $(A) --jobs 2 && touch $@
# converted/svr_index.tsv (sha1 -> path of every unpacked .svr; gen_buttons.py input) without the .DT conversion:
# same file and cache key as the textures stage (convert_textures.svr_index), reused while the extraction is unchanged.
$(ST)/svrindex: $(ST)/extract $(A)/tools/pvrtex/svr_index.py $(A)/tools/convert_textures.py
	$(PY) $(A)/tools/pvrtex/svr_index.py $(A) && touch $@
# Dreamcast button prompts (build time): PS2 prompt icons/glyphs/text rewritten in copies of the original leaves
# (converted/buttons/, keyed by original sha1; docs/BUTTONS.md), substituted into the AFS by the plugin below.
BTN = $(A)/tools/buttons
$(ST)/buttons: $(ST)/svrindex $(BTN)/gen_buttons.py $(BTN)/prompts.csv $(BTN)/dcglyphs.py $(BTN)/svrio.py $(BTN)/fcofte.py $(BTN)/survey.py
	$(PY) $(BTN)/gen_buttons.py $(A) && touch $@
# Build-time PVR textures (assets/tools/pvrtex/afs_plugin.py, docs/PVR.md "Native leaves"): every .svr leaf and every
# SVR embedded in a .nep is stored in its PowerVR2-native form (PVN1: original GBIX/PVRT header, stub, native records);
# src/pvr binds the game's uploads by source address, nothing is converted at runtime. Replaces the converted/tex .DT
# outputs (no longer an AFS input). PVRTEX_OUT: VQ encode cache + inventory index (a cold build encodes ~3,300 T8
# textures, ~0.45 s each; seed it from build-pvr/pvrtex/vq to skip that).
PVRTEX_OUT ?= $(A)/converted/pvrtex
PVRTEX_DEPS = $(A)/tools/pvrtex/afs_plugin.py $(A)/tools/pvrtex/pvrtex.py $(A)/tools/pvrtex/pvrhash.c src/pvr/pvr_hash.h $(A)/tools/svr.py
# Plugin chain (fixed order, not in AFS_FLAGS): pvrtex first, buttons LAST. The buttons plugin substitutes the DC prompt
# leaf, then hands the substituted .svr to the pvrtex converter, so its PVN1 records and identity come from the
# substituted pixels; prompt textures are never VQ (pvrtex class 'btn'). .nep: pvrtex only; .fco: buttons only.
AFS_PLUGINS = --plugin $(A)/tools/pvrtex/afs_plugin.py --plugin $(BTN)/afs_plugin.py
# AFS_FLAGS: --jobs N parallel entry compression (output identical for any N; entries cached in converted/afs_cache,
# converted leaves in converted/leaf_cache). --leaf-share writes DCZ2 entries (reader in src/platform/cri_adxf_dc.c).
# Leaves are shared by their bytes AFTER the plugins (PVN1 / substituted prompts), so a prompt never shares with a PS2
# copy, and identical PVN1 leaves of different entries are stored once.
AFS_FLAGS ?= --jobs 2 --encoder 7z --leaf-share 65536
$(ST)/afs: $(ST)/extract $(ST)/buttons $(BTN)/afs_plugin.py $(A)/tools/build_dc_afs.py $(PVRTEX_DEPS)
	@mkdir -p $(DISC)
	PVRTEX_OUT=$(PVRTEX_OUT) $(PY) $(A)/tools/build_dc_afs.py $(A) $(DISC)/ONEPS2.AFS $(AFS_FLAGS) $(AFS_PLUGINS) && touch $@
$(ST)/audio: $(A)/tools/convert_audio.py
	@mkdir -p $(ST)
	$(PY) $(A)/tools/convert_audio.py $(GAME) $(A) --aix-rate 32000 && touch $@
$(ST)/movies: $(A)/tools/convert_movies.py $(A)/tools/sfd_demux.py
	@mkdir -p $(ST)
	$(PY) $(A)/tools/convert_movies.py $(GAME) $(A) && touch $@
build/psdata.bin: tools/make_psdata.py ../../orig/SLUS_218.46
	python3 tools/make_psdata.py ../../orig/SLUS_218.46 $@
$(DISC)/PSDATA.BIN: build/psdata.bin tools/make_psdata.py
	@mkdir -p $(DISC)
	python3 tools/make_psdata.py --z $< $@   # DCZ1 on disc; build/psdata.bin stays raw (gamelink input)
# MOVIES=1 only for the final build (after gameplay is confirmed at target frame rate). Development GDIs omit
# PS2_MOV/ (user directive 2026-12-06); if the game crashes without them, stage dummy movie files instead.
MOVIES ?= 0
ifeq ($(MOVIES),1)
ASSET_DEPS = $(ST)/afs $(ST)/audio $(ST)/movies $(DISC)/PSDATA.BIN
GDI_EXCL   =
else
ASSET_DEPS = $(ST)/afs $(ST)/audio $(DISC)/PSDATA.BIN
GDI_EXCL   = --exclude PS2_MOV
endif
assets: $(ASSET_DEPS)

# make_gdi.py reads $(DISC) in place (no tree copy) and updates build/gdi incrementally: only changed extents
# (normally just 1ST_READ.BIN) are rewritten; the image bytes equal a from-scratch build (docs/BUILD_PERF.md).
build/gdi/disc.gdi: $(TARGET) $(ASSET_DEPS) tools/make_gdi.py tools/validate_gdi.py
	python3 tools/make_gdi.py $(TARGET) $(DISC) build/gdi $(GDI_EXCL)
	python3 tools/validate_gdi.py build/gdi $(DISC) $(GDI_EXCL)
	@touch $@
gdi: build/gdi/disc.gdi
run: gdi
	tools/run_flycast.sh build/gdi/disc.gdi 1800
# Distributable: movies included, compact track 3 (no padding to the end of the high-density area), whole-file
# content check, 700 MB cap (decimal, CD-R safe). Output build/dist/.
dist: $(TARGET)
	$(MAKE) MOVIES=1 assets
	python3 tools/make_gdi.py $(TARGET) $(DISC) build/dist --layout compact
	python3 tools/validate_gdi.py build/dist $(DISC) --full --cap 700000000
.PHONY: assets gdi run dist test_vu0
