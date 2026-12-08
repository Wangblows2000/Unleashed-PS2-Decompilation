# VU1-path stress test with real content (tests/vu1/vstress.c): the stg174 Egg Dragoon scene through the game's
# path (native VU1 kernels + direct TA, translated programs, src/pvr release backend, PVN1 textures). Data and ELFs
# go to $(B) (game-derived: build-vu1/, git-ignored).
#   python3 -B tests/vu1/mesh_corpus.py $(B)/s174.vmc --json $(B)/s174.json $(cat tests/vu1/vstress_models.txt)
#   PVRTEX_OUT=$PWD/$(B)/pvrtex python3 -B tests/vu1/vstress_data.py build-pvr/afs/pvn_zlib.AFS \
#       $(B)/s174_tex.bin $(B)/s174_bnd.bin $(B)/s174.json          (any AFS with PVN1 leaves)
#   . ./env.sh && tools/memguard.sh 2000 make -f tests/vu1/vstress.mk -j2      (needs build-vu1/sh4/O2: tests/vu1/sh4.mk)
#   OUT=build-vu1/run_vs RAM32=1 FLYCAST_FULLMMU=0 WALL=800 TMO=900 tools/run_flycast.sh $(B)/vstress.elf 8000 'STRESS: done'
#       (flycast through the FIFO emulator-slot harness; tests/stress/run.sh gives one PNG per phase but takes no slot)
#   SRC=<dir>: dc_vu1*.c from a work-in-progress copy of src/platform (headers there first)
# Objects are compiled like the game's (plain KOS_CFLAGS, as the game Makefile's build/obj rule): src/pvr, src/dma,
# src/platform/dc_vu1.c + dc_vu1_native.c + dc_vu1_native_sh4.c, the O2 translated microcode (build-vu1/sh4/O2),
# tests/vu1/vmc.c.  vstress_p.elf: -DDC_VU1_PROF on dc_vu1.c / dc_vu1_native.c / vstress.c (VU1 time split; timer
# reads inflate the totals, ~7 %).
#   V = ELF / test object suffix, QF = flags for vstress.c only (V=_q QF='-DPHASE_FRAMES=10 -DWARM=3 -DSTRESS_PHASES=7')
#   OV = object dir suffix for an XFLAGS variant (V=_big OV=_big XFLAGS=-DTA_POOL_ENTRIES=65536: no mid-frame flushes)
HERE := $(abspath $(dir $(lastword $(MAKEFILE_LIST))))
ROOT ?= $(abspath $(HERE)/../..)
SRC ?= $(ROOT)/src/platform
B    ?= $(ROOT)/build-vu1/stress
VB   := $(ROOT)/build-vu1/sh4/O2
GEN  := $(foreach i,00 01 02 03 04 05 06 07,$(VB)/vu1_gen_$(i).o) $(VB)/vu1_gen_tab.o
XFLAGS ?=
V ?=
QF ?=
OV ?=
CF := $(KOS_CFLAGS) -Wall -I$(SRC) -I$(ROOT)/src -I$(ROOT)/src/pvr -I$(ROOT)/src/platform -I$(HERE) -I$(ROOT)/tests/vu1 $(XFLAGS)
O := $(B)/obj$(OV)
all: $(B)/vstress$(V).elf $(B)/vstress$(V)_p.elf
$(O)/pvr_%.o: $(ROOT)/src/pvr/%.c
	@mkdir -p $(O)
	kos-cc $(CF) -MMD -c $< -o $@
$(O)/dma.o: $(ROOT)/src/dma/dc_dma.c
	@mkdir -p $(O)
	kos-cc $(CF) -MMD -c $< -o $@
$(O)/%.o: $(SRC)/%.c
	@mkdir -p $(O)
	kos-cc $(CF) -MMD -c $< -o $@
$(O)/%_p.o: $(SRC)/%.c
	@mkdir -p $(O)
	kos-cc $(CF) -DDC_VU1_PROF -MMD -c $< -o $@
$(O)/vmc.o: $(ROOT)/tests/vu1/vmc.c
	@mkdir -p $(O)
	kos-cc $(CF) -MMD -c $< -o $@
$(O)/vstress$(V).o: $(HERE)/vstress.c $(HERE)/vstress.mk
	@mkdir -p $(O)
	kos-cc $(CF) $(QF) -MMD -c $< -o $@
$(O)/vstress$(V)_p.o: $(HERE)/vstress.c $(HERE)/vstress.mk
	@mkdir -p $(O)
	kos-cc $(CF) $(QF) -DDC_VU1_PROF -MMD -c $< -o $@
$(O)/blob.o: $(B)/s174_tex.bin $(B)/s174_bnd.bin $(B)/s174.vmc
	@mkdir -p $(O)
	printf '\t.section .rodata\n\t.balign 32\n\t.global _stress_blob, _stress_bnd\n_stress_blob:\n\t.incbin "%s"\n\t.balign 32\n_stress_bnd:\n\t.incbin "%s"\n\t.section .data\n\t.balign 32\n\t.global _stress_vmc, _stress_vmc_end\n_stress_vmc:\n\t.incbin "%s"\n_stress_vmc_end:\n' $(B)/s174_tex.bin $(B)/s174_bnd.bin $(B)/s174.vmc > $(O)/blob.S
	kos-cc -c $(O)/blob.S -o $@
COM := $(O)/pvr_gs_pvr.o $(O)/pvr_pvr_ta.o $(O)/dma.o $(O)/dc_vu1_native_sh4.o $(O)/vmc.o $(O)/blob.o $(GEN)
$(B)/vstress$(V).elf: $(O)/vstress$(V).o $(O)/dc_vu1.o $(O)/dc_vu1_native.o $(COM)
	kos-cc -o $@ $^ -lm
$(B)/vstress$(V)_p.elf: $(O)/vstress$(V)_p.o $(O)/dc_vu1_p.o $(O)/dc_vu1_native_p.o $(COM)
	kos-cc -o $@ $^ -lm
-include $(wildcard $(O)/*.d)
.PHONY: all
