# src/pvr stress test with real game content (tests/stress/stress.c). Output in build-pvr/stress/.
#   python3 -B tests/stress/mk_stress.py DC.AFS build-pvr/stress/scenes.bin --vmc build-vu1/meshes/corpus.json
#   cp build-vu1/meshes/corpus.vmc build-pvr/stress/      (VU1 agent's corpus, tests/vu1/mesh_corpus.py)
#   . ./env.sh && tools/memguard.sh 1500 make -C tests/stress
#   tests/stress/run.sh                                   (flycast, one PNG per phase)
# The VU1 path links src/platform/dc_vu1.c with the native kernels (dc_vu1_native.c + dc_vu1_native_sh4.c: direct TA
# into the src/pvr pool, as the game; without them dc_vu1.c's weak native table is empty and every batch runs the
# translated program), tests/vu1/vmc.c and the translated microcode objects of the VU1 agent's SH-4 build
# (build-vu1/sh4/O2, tests/vu1/sh4.mk).
ROOT := $(abspath $(dir $(lastword $(MAKEFILE_LIST)))/../..)
B    := $(ROOT)/build-pvr/stress
VB   := $(ROOT)/build-vu1/sh4/O2
GEN  := $(foreach i,00 01 02 03 04 05 06 07,$(VB)/vu1_gen_$(i).o) $(VB)/vu1_gen_tab.o
# Variants: V = name suffix (objects in obj$(V)/, ELF stress$(V).elf), XFLAGS = extra -D for every object, e.g.
#   make -C tests/stress V=_big XFLAGS='-DTA_POOL_ENTRIES=32768 -DDC_GS_PVR_VBUF=1835008'
#        (1 MiB TA pool: no mid-frame flushes up to 1,184 KiB of input per scene; the vertex buffer must hold the pool
#        x 3/2 + 160 KiB of streaming + 16 KiB (gs_pvr.c asserts), here 1,792 KiB per buffer set, ~3 MiB texture RAM
#        left. A 2 MiB pool would need 3,328 KiB, past the 4 MiB half with the OPBs and the framebuffer.)
#   make -C tests/stress V=_p0 XFLAGS='-DSTRESS_PHASES=1 -DPHASE_FRAMES=12 -DWARM=4'
# PVRSRC: where gs_pvr.c / pvr_ta.c (and their headers) come from; WIP copies: PVRSRC=$(ROOT)/build-pvr/wip
# (src/pvr holds tested states only)
PVRSRC ?= $(ROOT)/src/pvr
V ?=
XFLAGS ?=
# BLOB: scene blob (mk_stress.py output)
BLOB ?= $(B)/scenes.bin
O := $(B)/obj$(V)
CFLAGS := $(KOS_CFLAGS) -O2 -Wall -Wextra -Wno-unused-parameter -I$(PVRSRC) -I$(ROOT)/src/pvr -I$(ROOT)/src/platform -I$(ROOT)/tests/vu1 $(XFLAGS)
all: $(B)/stress$(V).elf
$(O)/%.o: $(PVRSRC)/%.c
	@mkdir -p $(dir $@)
	kos-cc $(CFLAGS) -MMD -c $< -o $@
$(O)/dma.o: $(ROOT)/src/dma/dc_dma.c
	@mkdir -p $(dir $@)
	kos-cc $(CFLAGS) -MMD -c $< -o $@
$(O)/dc_vu1.o: $(ROOT)/src/platform/dc_vu1.c
	@mkdir -p $(dir $@)
	kos-cc $(CFLAGS) -MMD -c $< -o $@
$(O)/dc_vu1_native.o: $(ROOT)/src/platform/dc_vu1_native.c
	@mkdir -p $(dir $@)
	kos-cc $(CFLAGS) -MMD -c $< -o $@
$(O)/dc_vu1_native_sh4.o: $(ROOT)/src/platform/dc_vu1_native_sh4.c
	@mkdir -p $(dir $@)
	kos-cc $(CFLAGS) -MMD -c $< -o $@
$(O)/vmc.o: $(ROOT)/tests/vu1/vmc.c
	@mkdir -p $(dir $@)
	kos-cc $(CFLAGS) -MMD -c $< -o $@
$(O)/stress.o: $(ROOT)/tests/stress/stress.c $(ROOT)/tests/stress/Makefile
	@mkdir -p $(dir $@)
	kos-cc $(CFLAGS) -DSTRESS_VU1 -MMD -c $< -o $@
$(O)/blob.o: $(BLOB) $(B)/corpus.vmc
	@mkdir -p $(dir $@)
	printf '\t.section .rodata\n\t.balign 32\n\t.global _stress_blob\n_stress_blob:\n\t.incbin "%s"\n\t.section .data\n\t.balign 32\n\t.global _stress_vmc, _stress_vmc_end\n_stress_vmc:\n\t.incbin "%s"\n_stress_vmc_end:\n' $(BLOB) $(B)/corpus.vmc > $(O)/blob.S
	kos-cc -c $(O)/blob.S -o $@
$(B)/stress$(V).elf: $(O)/stress.o $(O)/gs_pvr.o $(O)/pvr_ta.o $(O)/dma.o $(O)/dc_vu1.o $(O)/dc_vu1_native.o $(O)/dc_vu1_native_sh4.o $(O)/vmc.o $(O)/blob.o $(GEN)
	kos-cc -o $@ $^ -lm
-include $(wildcard $(O)/*.d)
$(O)/%.d: ;
