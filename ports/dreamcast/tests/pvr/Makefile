# Standalone PVR backend test ELF (src/pvr + tests/pvr). Independent of the game build; output in build-pvr/.
#   . ./env.sh && tools/memguard.sh 1200 make -C tests/pvr -j2
#   OUT=build-pvr/run WALL=60 TMO=100 tools/run_flycast.sh build-pvr/pvrtest.elf 450 'PVRTEST: never'
#   python3 tests/pvr/check.py build-pvr/run/last.png          (12 pixel probes, exit 1 on failure)
#   same with build-pvr/pvrtest_pressure.elf (texture budget + palette-bank exhaustion; must also pass check.py)
# Original SVR textures (game data) are embedded from assets/extracted when present (HAVE_SVR); the generated
# header lives in build-pvr/ (git-ignored by build-pvr/.gitignore).
ROOT := $(abspath $(dir $(lastword $(MAKEFILE_LIST)))/../..)
B    := $(ROOT)/build-pvr
SRCS := $(ROOT)/tests/pvr/pvrtest.c $(ROOT)/src/pvr/gs_pvr.c $(ROOT)/src/pvr/pvr_ta.c
OBJS := $(patsubst $(ROOT)/%.c,$(B)/obj/%.o,$(SRCS))
UNP  := $(ROOT)/assets/extracted/oneps2/unpacked
SVR_FILES := $(wildcard $(UNP)/0011_ui_bootmenu_ps2.sncp/ui_bootmsg.svr) \
             $(wildcard $(UNP)/0002_sonic_icon.gif/ui_caution_window.one.d/ui_caution_txt.svr)
HAVE_SVR := $(if $(SVR_FILES),1,)
CFLAGS := $(KOS_CFLAGS) -Wall -Wextra -Wno-unused-parameter -I$(ROOT)/src/pvr -I$(ROOT)/src/platform -I$(B) $(if $(HAVE_SVR),-DHAVE_SVR)

all: $(B)/pvrtest.elf $(B)/pvrtest_pressure.elf

$(B)/svr_data.h: $(ROOT)/tests/pvr/mk_svr.py $(SVR_FILES)
	@mkdir -p $(B)
	python3 $< $@ $(B) $(SVR_FILES)

$(B)/obj/tests/pvr/pvrtest.o: $(if $(HAVE_SVR),$(B)/svr_data.h)

$(B)/obj/%.o: $(ROOT)/%.c
	@mkdir -p $(dir $@)
	kos-cc $(CFLAGS) -MMD -c $< -o $@

$(B)/pvrtest.elf: $(OBJS)
	kos-cc -o $@ $(OBJS) -lm

# pressure variant: 24 KiB converted-texture budget (LRU eviction every frame) + 6 PAL8 CLUTs per frame (palette bake)
$(B)/obj/tests/pvr/pvrtest_pressure.o: $(ROOT)/tests/pvr/pvrtest.c $(if $(HAVE_SVR),$(B)/svr_data.h)
	@mkdir -p $(dir $@)
	kos-cc $(CFLAGS) -DPVRTEST_PRESSURE=24576 -DPVRTEST_PALS -MMD -c $< -o $@
$(B)/pvrtest_pressure.elf: $(B)/obj/tests/pvr/pvrtest_pressure.o $(filter-out %/pvrtest.o,$(OBJS))
	kos-cc -o $@ $^ -lm

clean:
	rm -rf $(B)/obj $(B)/pvrtest.elf $(B)/pvrtest_pressure.elf $(B)/svr_data.h

-include $(OBJS:.o=.d)
.PHONY: all clean
