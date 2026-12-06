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
