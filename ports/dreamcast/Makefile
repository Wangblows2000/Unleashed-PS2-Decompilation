# Sonic Unleashed Dreamcast port. Build: . ./env.sh && make -j6 gdi   (make run: boot in flycast)
TARGET  = build/unleashed.elf
# dc_vu1.c needs the generated microcode tables (build/vu1/gen, tools/vu1c.py): linked once the VU1 stage is wired
# DIAG=1: boot diagnostics (src/platform/dc_diag_cd.c wrappers, heap descriptor watch); off in normal builds
DIAG   ?= 0
SRCS    = $(filter-out src/platform/dc_vu1.c $(if $(filter 1,$(DIAG)),,src/platform/dc_diag_cd.c),$(wildcard src/*.c src/platform/*.c))
OBJS    = $(patsubst src/%.c,build/obj/%.o,$(SRCS))
KOS_CFLAGS += -Isrc -Wall $(if $(filter 1,$(DIAG)),-DDC_DIAG=1)

all: $(TARGET)

build/obj/%.o: src/%.c
	@mkdir -p $(dir $@)
	kos-cc $(KOS_CFLAGS) -MMD -c $< -o $@

# Retained original game code (decomp ../../src), closure resolved by tools/gamelink.py from GAME_ROOTS.
GAME_ROOTS = func_004DEE60 func_004FF610 func_0067CBF8 table:0x00849AF0:0x0084A0F0
# Original functions wrapped (ld --wrap): callers reach __wrap_<f> (platform), which calls the original __real_<f>.
GAME_WRAPS = func_000D61D0 Heap_Alloc $(if $(filter 1,$(DIAG)),func_00670B98 StartupDump_UpdateLoad func_0010D150 func_00462890 func_000D54F0)
build/game/objs.list: tools/gamelink.py tools/mips2c.py tools/argmask.py tools/bin2asm.py tools/mwabi.py src/game/sdk_map.txt src/game/mw_vtables.csv src/game/force_bin.txt Makefile
	python3 tools/gamelink.py $(GAME_ROOTS)
build/game/stubs.o: build/game/objs.list
	kos-cc -c build/game/stubs.c -o $@
	kos-cc -c build/game/fnptr.c -o build/game/fnptr.o

$(TARGET): $(OBJS) build/game/objs.list build/game/stubs.o
	kos-c++ -o $@ $(OBJS) @build/game/objs.list build/game/stubs.o build/game/fnptr.o build/game/syms.ld $(foreach w,$(GAME_WRAPS),-Wl,--wrap=$(w))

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
$(ST)/textures: $(ST)/extract $(A)/tools/convert_textures.py $(A)/tools/svr.py
	$(PY) $(A)/tools/convert_textures.py $(A) --jobs 2 && touch $@
$(ST)/afs: $(ST)/textures $(A)/tools/build_dc_afs.py
	@mkdir -p $(DISC)
	$(PY) $(A)/tools/build_dc_afs.py $(A) $(DISC)/ONEPS2.AFS && touch $@
$(ST)/audio: $(A)/tools/convert_audio.py
	@mkdir -p $(ST)
	$(PY) $(A)/tools/convert_audio.py $(GAME) $(A) && touch $@
$(ST)/movies: $(A)/tools/convert_movies.py $(A)/tools/sfd_demux.py
	@mkdir -p $(ST)
	$(PY) $(A)/tools/convert_movies.py $(GAME) $(A) && touch $@
build/psdata.bin: tools/make_psdata.py ../../orig/SLUS_218.46
	python3 tools/make_psdata.py ../../orig/SLUS_218.46 $@
$(DISC)/PSDATA.BIN: build/psdata.bin
	@mkdir -p $(DISC)
	cp $< $@
# MOVIES=1 only for the final build (after gameplay is confirmed at target frame rate). Development GDIs omit
# PS2_MOV/ (user directive 2026-12-06); if the game crashes without them, stage dummy movie files instead.
MOVIES ?= 0
ifeq ($(MOVIES),1)
assets: $(ST)/afs $(ST)/audio $(ST)/movies $(DISC)/PSDATA.BIN
GDI_DATA = $(DISC)
else
assets: $(ST)/afs $(ST)/audio $(DISC)/PSDATA.BIN
GDI_DATA = build/disc_dev
endif

build/gdi/disc.gdi: $(TARGET) assets tools/make_gdi.py
ifneq ($(MOVIES),1)
	rm -rf $(GDI_DATA) && cp -al $(DISC) $(GDI_DATA) && rm -rf $(GDI_DATA)/PS2_MOV
endif
	python3 tools/make_gdi.py $(TARGET) $(GDI_DATA) build/gdi
	python3 tools/validate_gdi.py build/gdi $(GDI_DATA)
gdi: build/gdi/disc.gdi
run: gdi
	tools/run_flycast.sh build/gdi/disc.gdi 1800
.PHONY: assets gdi run test_vu0
