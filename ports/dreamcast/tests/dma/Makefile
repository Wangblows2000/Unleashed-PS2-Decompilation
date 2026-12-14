# DMA workstream tests. Run from ports/dreamcast:  . ./env.sh && make -C tests/dma -j2
# Output: build-dma/. Run: OUT=build-dma/run_test tools/run_flycast.sh build-dma/dmatest.elf 3000
PORT  := $(abspath ../..)
B     := $(PORT)/build-dma
CFLAGS_T := $(KOS_CFLAGS) -O2 -Wall -I$(PORT)/src -I$(PORT)/src/platform
# translated original EE memcpy 0x0067EB10 (tools/mips2c.py output, compiled with the game-unit flags of tools/gamelink.py)
GAME_MEMCPY_SRC ?= $(PORT)/build/game/mips2c/func_0067EB10.cpp
GAME_MEMMOVE_SRC ?= $(PORT)/build/game/mips2c/func_0067EBC0.cpp
GAMEFLAGS := -Os -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -w

all: $(B)/dmatest.elf $(B)/viftest_new.elf

$(B)/obj/dc_dma.o: $(PORT)/src/dma/dc_dma.c $(PORT)/src/dma/dc_dma.h
	@mkdir -p $(B)/obj
	kos-cc $(CFLAGS_T) -c $< -o $@
$(B)/obj/dmatest.o: dmatest.c $(PORT)/src/dma/dc_dma.h
	@mkdir -p $(B)/obj
	kos-cc $(CFLAGS_T) -c $< -o $@
$(B)/gen/func_0067EB10.cpp: $(GAME_MEMCPY_SRC)
	@mkdir -p $(B)/gen
	cp $< $@
$(B)/obj/game_memcpy.o: $(B)/gen/func_0067EB10.cpp
	kos-c++ $(KOS_CFLAGS) $(GAMEFLAGS) -c $< -o $@
$(B)/obj/dc_gmem.o: $(PORT)/src/dma/dc_gmem.c $(PORT)/src/dma/dc_dma.h
	@mkdir -p $(B)/obj
	kos-cc $(CFLAGS_T) -c $< -o $@
$(B)/gen/func_0067EBC0.cpp: $(GAME_MEMMOVE_SRC)
	@mkdir -p $(B)/gen
	cp $< $@
$(B)/obj/game_memmove.o: $(B)/gen/func_0067EBC0.cpp
	kos-c++ $(KOS_CFLAGS) $(GAMEFLAGS) -c $< -o $@
$(B)/dmatest.elf: $(B)/obj/dmatest.o $(B)/obj/dc_dma.o $(B)/obj/dc_gmem.o $(B)/obj/game_memcpy.o $(B)/obj/game_memmove.o
	kos-cc -o $@ $^

# chain walker / VIF stream test against the tree's dc_ps2hw.c
$(B)/obj/viftest.o: viftest.c
	@mkdir -p $(B)/obj
	kos-cc $(CFLAGS_T) -c $< -o $@
$(B)/obj/ps2hw_new.o: $(PORT)/src/platform/dc_ps2hw.c
	kos-cc $(CFLAGS_T) -c $< -o $@
$(B)/viftest_new.elf: $(B)/obj/viftest.o $(B)/obj/ps2hw_new.o
	kos-cc -o $@ $^

# VIF1 walker equivalence / timing (vifbench.c); PS2HW_OLD=<dc_ps2hw.c> builds vifbench_old.elf from another version:
# the two ELFs' "VIFBENCH hash" and "HW:" lines must match
vifbench: $(B)/vifbench_new.elf $(if $(PS2HW_OLD),$(B)/vifbench_old.elf)
$(B)/obj/vifbench.o: vifbench.c
	@mkdir -p $(B)/obj
	kos-cc $(CFLAGS_T) -c $< -o $@
$(B)/vifbench_new.elf: $(B)/obj/vifbench.o $(B)/obj/ps2hw_new.o
	kos-cc -o $@ $^
$(B)/obj/ps2hw_old.o: $(PS2HW_OLD)
	@mkdir -p $(B)/obj
	kos-cc $(CFLAGS_T) -I$(PORT)/src -I$(PORT)/src/platform -c $< -o $@
$(B)/vifbench_old.elf: $(B)/obj/vifbench.o $(B)/obj/ps2hw_old.o
	kos-cc -o $@ $^

.PHONY: all vifbench
