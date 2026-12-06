# Sonic Unleashed Dreamcast port. Build: . ./env.sh && make -j2
TARGET  = build/unleashed.elf
SRCS    = $(wildcard src/*.c src/platform/*.c)
OBJS    = $(patsubst src/%.c,build/obj/%.o,$(SRCS))
KOS_CFLAGS += -Isrc -Wall

all: $(TARGET)

build/obj/%.o: src/%.c
	@mkdir -p $(dir $@)
	kos-cc $(KOS_CFLAGS) -MMD -c $< -o $@

# Retained original game code (decomp ../../src), closure resolved by tools/gamelink.py from GAME_ROOTS.
GAME_ROOTS = func_004DEE60 func_004FF610 table:0x00849AF0:0x0084A0F0
build/game/objs.list: tools/gamelink.py src/game/sdk_map.txt Makefile
	python3 tools/gamelink.py $(GAME_ROOTS)
build/game/stubs.o: build/game/objs.list
	kos-cc -c build/game/stubs.c -o $@
	kos-cc -c build/game/fnptr.c -o build/game/fnptr.o

$(TARGET): $(OBJS) build/game/objs.list build/game/stubs.o
	kos-c++ -o $@ $(OBJS) @build/game/objs.list build/game/stubs.o build/game/fnptr.o build/game/syms.ld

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
