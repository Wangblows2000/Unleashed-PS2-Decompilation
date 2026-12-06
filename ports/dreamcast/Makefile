# Sonic Unleashed Dreamcast port. Build: . ./env.sh && make -j2
TARGET  = build/unleashed.elf
SRCS    = $(wildcard src/*.c src/platform/*.c)
OBJS    = $(patsubst src/%.c,build/obj/%.o,$(SRCS))
KOS_CFLAGS += -Isrc -Wall

all: $(TARGET)

build/obj/%.o: src/%.c
	@mkdir -p $(dir $@)
	kos-cc $(KOS_CFLAGS) -MMD -c $< -o $@

$(TARGET): $(OBJS)
	kos-cc -o $@ $(OBJS)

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
