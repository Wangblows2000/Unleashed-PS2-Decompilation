# Input harness tests. Output only in build-input/.
#   . ./env.sh && tools/memguard.sh 1200 make -C tests/input        -> build-input/padtest.elf + the input frontend
#   python3 tools/input/run_script.py tests/input/padtest.pad build-input/padtest.elf --out build-input/run_pad
ROOT := $(abspath $(dir $(lastword $(MAKEFILE_LIST)))/../..)
B    := $(ROOT)/build-input
CFL  := $(KOS_CFLAGS) -I$(ROOT)/src -I$(ROOT)/src/platform -Wall -Wextra -O2
FLYCAST_SRC ?= $(HOME)/src/flycast
FRONTEND_C  ?= $(HOME)/Downloads/saturncast-linux-x64/tools/flycast/frontend.c

all: $(B)/padtest.elf $(B)/flycast-headless-input

$(B)/obj/dc_rpc_pad.o: $(ROOT)/src/platform/dc_rpc_pad.c $(ROOT)/src/platform/dc_sifrpc.h
	@mkdir -p $(dir $@)
	kos-cc $(CFL) -c $< -o $@
$(B)/obj/padtest.o: $(ROOT)/tests/input/padtest.c $(ROOT)/src/platform/dc_sifrpc.h
	@mkdir -p $(dir $@)
	kos-cc $(CFL) -c $< -o $@
$(B)/padtest.elf: $(B)/obj/padtest.o $(B)/obj/dc_rpc_pad.o
	kos-cc -o $@ $^
# host tool: private frontend copy with the scripted controller (tools/input/mkfrontend.py)
$(B)/flycast-headless-input: $(ROOT)/tools/input/mkfrontend.py $(ROOT)/tools/input/input_engine.c $(FRONTEND_C)
	@mkdir -p $(B)
	python3 $(ROOT)/tools/input/mkfrontend.py $(FLYCAST_SRC) $(FRONTEND_C) $@
.PHONY: all
