# Standalone PVR backend test ELFs (src/pvr + tests/pvr). Independent of the game build; output in build-pvr/.
#   . ./env.sh && tools/memguard.sh 1200 make -C tests/pvr -j2
#   OUT=build-pvr/run WALL=60 TMO=100 tools/run_flycast.sh build-pvr/pvrtest.elf 450 'PVRTEST: never'
#   python3 tests/pvr/check.py build-pvr/run/last.png          (12 pixel probes, exit 1 on failure)
# Variants (all must pass check.py):
#   pvrtest.elf          release backend (no runtime texture converter) + build-time pack of the test's transfers
#   pvrtest_pressure.elf same + 24 KiB texture budget (LRU eviction / re-upload every frame) + CLUT copies
#   pvrtest_dev.elf      GS_PVR_DEV_CONVERT + GS_PVR_VERIFY: every record compared with the runtime converter output
#   pvrtest_conv.elf     GS_PVR_DEV_CONVERT without pack: the old runtime conversion (baseline measurements)
#   pvrtest_flush.elf    release backend with a 48-entry TA pool of 8-entry chunks and a 1-scene table: every frame
#                        of the test scene is submitted in several mid-frame batches (batch_flush on both limits),
#                        strips cross pool chunks; no benchmarks. Same check.py probes:
#   OUT=build-pvr/run_flush WALL=60 TMO=100 tools/run_flycast.sh build-pvr/pvrtest_flush.elf 300 'PVRTEST: never'
#   pvrtest_inl.elf      native leaves (PVN1): synthetic SVRs (mk_leaves.py) uploaded from the original bytes (pack),
#                        from native leaves, from an overwritten staging copy and from the game's payload cache copy
#                        (func_005041B0 through __wrap_func_005041B0; row D), then released by GS overwrites,
#                        reloaded, re-uploaded in place and swapped (VRAM back to baseline, reuse without loads);
#                        check_inl.py compares the rows and checks the lifetime lines:
#   OUT=build-pvr/run_inl WALL=60 TMO=100 tools/run_flycast.sh build-pvr/pvrtest_inl.elf 300 'PVRINL: never'
#   python3 tests/pvr/check_inl.py build-pvr/run_inl build-pvr/inl   (2nd arg: $(B)/inl, host-decode reference)
# The pack: dump_xfers (host) writes the test's IMAGE transfers, assets/tools/pvrtex/pvrtex.py converts them.
# Original SVR textures (game data) are embedded from assets/extracted when present (HAVE_SVR); generated headers and
# packs live in build-pvr/ (git-ignored by build-pvr/.gitignore).
ROOT := $(abspath $(dir $(lastword $(MAKEFILE_LIST)))/../..)
B    := $(ROOT)/build-pvr
UNP  := $(ROOT)/assets/extracted/oneps2/unpacked
SVR_FILES := $(wildcard $(UNP)/0011_ui_bootmenu_ps2.sncp/ui_bootmsg.svr) \
             $(wildcard $(UNP)/0002_sonic_icon.gif/ui_caution_window.one.d/ui_caution_txt.svr)
HAVE_SVR := $(if $(SVR_FILES),1,)
# PVRSRC: backend sources (and headers) under test; WIP copies: make PVRSRC=$(ROOT)/build-pvr/wip B=<own output dir>
# (src/pvr holds tested states only)
PVRSRC ?= $(ROOT)/src/pvr
CFLAGS := $(KOS_CFLAGS) -Wall -Wextra -Wno-unused-parameter -I$(PVRSRC) -I$(ROOT)/src/pvr -I$(ROOT)/src/platform -I$(B) $(if $(HAVE_SVR),-DHAVE_SVR)
PVRTEX := python3 -I $(ROOT)/assets/tools/pvrtex/pvrtex.py
DEV  := -DGS_PVR_DEV_CONVERT
SVRH := $(if $(HAVE_SVR),$(B)/svr_data.h)

all: $(B)/pvrtest.elf $(B)/pvrtest_pressure.elf $(B)/pvrtest_dev.elf $(B)/pvrtest_conv.elf $(B)/pvrtest_inl.elf $(B)/pvrtest_flush.elf \
     $(B)/pvrtest_adc.elf $(B)/pvrtest_adc_ref.elf $(B)/pvrtest_adc_c8.elf $(B)/pvrtest_disp.elf $(B)/pvrtest_scan.elf

$(B)/svr_data.h: $(ROOT)/tests/pvr/mk_svr.py $(SVR_FILES)
	@mkdir -p $(B)
	python3 $< $@ $(B) $(SVR_FILES)

# ---- build-time pack of the test's transfers
$(B)/dump_xfers: $(ROOT)/tests/pvr/dump_xfers.c $(ROOT)/tests/pvr/testtex.h $(SVRH)
	cc -O1 -Wall -I$(B) $(if $(HAVE_SVR),-DHAVE_SVR) -o $@ $<
$(B)/test_xfers.bin: $(B)/dump_xfers
	$< $@
$(B)/pvrtex_test.bin: $(B)/test_xfers.bin $(ROOT)/assets/tools/pvrtex/pvrtex.py $(ROOT)/assets/tools/pvrtex/pvrhash.c $(ROOT)/src/pvr/pvr_hash.h
	$(PVRTEX) xfers $< $@
$(B)/obj/pack.o: $(B)/pvrtex_test.bin
	@mkdir -p $(dir $@)
	printf '\t.section .rodata\n\t.balign 32\n\t.global _pvrtest_pack, _pvrtest_pack_end\n_pvrtest_pack:\n\t.incbin "%s"\n_pvrtest_pack_end:\n' $< > $(B)/obj/pack.S
	kos-cc -c $(B)/obj/pack.S -o $@

# ---- objects: backend in three configurations, test in four
$(B)/obj/rel/%.o: $(PVRSRC)/%.c
	@mkdir -p $(dir $@)
	kos-cc $(CFLAGS) -MMD -c $< -o $@
$(B)/obj/dev/%.o: $(PVRSRC)/%.c
	@mkdir -p $(dir $@)
	kos-cc $(CFLAGS) $(DEV) -DGS_PVR_VERIFY -MMD -c $< -o $@
$(B)/obj/conv/%.o: $(PVRSRC)/%.c
	@mkdir -p $(dir $@)
	kos-cc $(CFLAGS) $(DEV) -MMD -c $< -o $@
FLUSH := -DTA_CHUNK_SHIFT=3 -DTA_POOL_ENTRIES=48 -DSCN_MAX=1
$(B)/obj/flush/%.o: $(PVRSRC)/%.c $(ROOT)/tests/pvr/Makefile
	@mkdir -p $(dir $@)
	kos-cc $(CFLAGS) $(FLUSH) -MMD -c $< -o $@
$(B)/obj/dma.o: $(ROOT)/src/dma/dc_dma.c
	@mkdir -p $(dir $@)
	kos-cc $(CFLAGS) -MMD -c $< -o $@
$(B)/obj/t_%.o: $(ROOT)/tests/pvr/pvrtest.c $(ROOT)/tests/pvr/testtex.h $(SVRH) $(ROOT)/tests/pvr/Makefile
	@mkdir -p $(dir $@)
	kos-cc $(CFLAGS) $(TFLAGS_$*) -MMD -c $< -o $@
TFLAGS_rel      := -DPVRTEST_PACK
TFLAGS_pressure := -DPVRTEST_PACK -DPVRTEST_PRESSURE=24576 -DPVRTEST_PALS
TFLAGS_dev      := -DPVRTEST_PACK -DPVRTEST_PRESSURE=24576 -DPVRTEST_PALS
TFLAGS_conv     :=
TFLAGS_flush    := -DPVRTEST_PACK -DPVRTEST_NOBENCH $(FLUSH)

$(B)/pvrtest.elf: $(B)/obj/t_rel.o $(B)/obj/rel/gs_pvr.o $(B)/obj/rel/pvr_ta.o $(B)/obj/dma.o $(B)/obj/pack.o
	kos-cc -o $@ $^ -lm
$(B)/pvrtest_pressure.elf: $(B)/obj/t_pressure.o $(B)/obj/rel/gs_pvr.o $(B)/obj/rel/pvr_ta.o $(B)/obj/dma.o $(B)/obj/pack.o
	kos-cc -o $@ $^ -lm
$(B)/pvrtest_dev.elf: $(B)/obj/t_dev.o $(B)/obj/dev/gs_pvr.o $(B)/obj/rel/pvr_ta.o $(B)/obj/dma.o $(B)/obj/pack.o
	kos-cc -o $@ $^ -lm
$(B)/pvrtest_conv.elf: $(B)/obj/t_conv.o $(B)/obj/conv/gs_pvr.o $(B)/obj/rel/pvr_ta.o $(B)/obj/dma.o
	kos-cc -o $@ $^ -lm
$(B)/pvrtest_flush.elf: $(B)/obj/t_flush.o $(B)/obj/flush/gs_pvr.o $(B)/obj/flush/pvr_ta.o $(B)/obj/dma.o $(B)/obj/pack.o
	kos-cc -o $@ $^ -lm

# ---- ADC equivalence (pvrtest_adc.c): every build prints the same PVRADC lines (TA list hashes per frame)
#   for v in adc adc_ref adc_c8; do OUT=build-pvr/run_$v WALL=60 TMO=100 tools/run_flycast.sh build-pvr/pvrtest_$v.elf 200 'PVRADC: done'; done
#   grep -h '^PVRADC: frame' build-pvr/run_adc*/serial.txt | sort | uniq -c   (each line 3 times)
ADCFL_adc    := $(DEV)
ADCFL_adcref := $(DEV) -DGS_PVR_FAST=0
ADCFL_adcc8  := $(DEV) -DTA_CHUNK_SHIFT=3
$(B)/obj/adc/%.o: $(PVRSRC)/%.c $(ROOT)/tests/pvr/Makefile
	@mkdir -p $(dir $@)
	kos-cc $(CFLAGS) $(ADCFL_adc) -MMD -c $< -o $@
$(B)/obj/adcref/%.o: $(PVRSRC)/%.c $(ROOT)/tests/pvr/Makefile
	@mkdir -p $(dir $@)
	kos-cc $(CFLAGS) $(ADCFL_adcref) -MMD -c $< -o $@
$(B)/obj/adcc8/%.o: $(PVRSRC)/%.c $(ROOT)/tests/pvr/Makefile
	@mkdir -p $(dir $@)
	kos-cc $(CFLAGS) $(ADCFL_adcc8) -MMD -c $< -o $@
$(B)/obj/adc_t_adc.o: $(ROOT)/tests/pvr/pvrtest_adc.c $(ROOT)/tests/pvr/Makefile
	@mkdir -p $(dir $@)
	kos-cc $(CFLAGS) $(ADCFL_adc) -MMD -c $< -o $@
$(B)/obj/adc_t_adcref.o: $(ROOT)/tests/pvr/pvrtest_adc.c $(ROOT)/tests/pvr/Makefile
	@mkdir -p $(dir $@)
	kos-cc $(CFLAGS) $(ADCFL_adcref) -MMD -c $< -o $@
$(B)/obj/adc_t_adcc8.o: $(ROOT)/tests/pvr/pvrtest_adc.c $(ROOT)/tests/pvr/Makefile
	@mkdir -p $(dir $@)
	kos-cc $(CFLAGS) $(ADCFL_adcc8) -MMD -c $< -o $@
$(B)/pvrtest_adc.elf: $(B)/obj/adc_t_adc.o $(B)/obj/adc/gs_pvr.o $(B)/obj/adc/pvr_ta.o $(B)/obj/dma.o
	kos-cc -o $@ $^ -lm
$(B)/pvrtest_adc_ref.elf: $(B)/obj/adc_t_adcref.o $(B)/obj/adcref/gs_pvr.o $(B)/obj/adc/pvr_ta.o $(B)/obj/dma.o
	kos-cc -o $@ $^ -lm
$(B)/pvrtest_adc_c8.elf: $(B)/obj/adc_t_adcc8.o $(B)/obj/adcc8/gs_pvr.o $(B)/obj/adcc8/pvr_ta.o $(B)/obj/dma.o
	kos-cc -o $@ $^ -lm

# ---- present rule (pvrtest_disp.c): DISPFB rewritten with the same FBP every frame (front buffer, offscreen + copy)
#   OUT=build-pvr/run_disp WALL=60 TMO=100 tools/run_flycast.sh build-pvr/pvrtest_disp.elf 300 'PVRDISP: done'
#   python3 tests/pvr/check_disp.py build-pvr/run_disp
$(B)/obj/disp_t.o: $(ROOT)/tests/pvr/pvrtest_disp.c $(ROOT)/tests/pvr/Makefile
	@mkdir -p $(dir $@)
	kos-cc $(CFLAGS) $(ADCFL_adc) -MMD -c $< -o $@
$(B)/pvrtest_disp.elf: $(B)/obj/disp_t.o $(B)/obj/adc/gs_pvr.o $(B)/obj/adc/pvr_ta.o $(B)/obj/dma.o
	kos-cc -o $@ $^ -lm

# ---- native leaves
INL := $(B)/inl
$(INL)/stamp: $(ROOT)/tests/pvr/mk_leaves.py $(ROOT)/assets/tools/pvrtex/pvrtex.py $(ROOT)/assets/tools/pvrtex/pvrhash.c $(ROOT)/src/pvr/pvr_hash.h
	python3 -I $< $(INL) && touch $@
$(B)/obj/inl_blob.o: $(INL)/stamp
	@mkdir -p $(dir $@)
	printf '\t.section .rodata\n\t.balign 32\n\t.global _inl_blob, _inl_pack, _inl_pack_end\n_inl_blob:\n\t.incbin "%s"\n\t.space 65536\n\t.balign 32\n_inl_pack:\n\t.incbin "%s"\n_inl_pack_end:\n' $(INL)/inl_blob.bin $(INL)/inl_pack.bin > $(B)/obj/inl_blob.S
	kos-cc -c $(B)/obj/inl_blob.S -o $@
$(B)/obj/t_inl.o: $(ROOT)/tests/pvr/pvrtest_inl.c $(INL)/stamp
	@mkdir -p $(dir $@)
	kos-cc $(CFLAGS) -I$(INL) -MMD -c $< -o $@
$(B)/pvrtest_inl.elf: $(B)/obj/t_inl.o $(B)/obj/rel/gs_pvr.o $(B)/obj/rel/pvr_ta.o $(B)/obj/dma.o $(B)/obj/inl_blob.o
	kos-cc -o $@ $^ -lm
# upload / view tables (gs_pvr.c compiled into the test, GS_PVR_DEV_CONVERT): digests must match between backend
# versions (check_scan.py RUN_A RUN_B); time per upload start and per view_get with the tables full
$(B)/obj/t_scan.o: $(ROOT)/tests/pvr/pvrtest_scan.c $(PVRSRC)/gs_pvr.c
	@mkdir -p $(dir $@)
	kos-cc $(CFLAGS) $(DEV) -MMD -c $< -o $@
$(B)/pvrtest_scan.elf: $(B)/obj/t_scan.o $(B)/obj/rel/pvr_ta.o $(B)/obj/dma.o
	kos-cc -o $@ $^ -lm

clean:
	rm -rf $(B)/obj $(B)/pvrtest*.elf $(B)/svr_data.h $(B)/dump_xfers $(B)/test_xfers.bin $(B)/pvrtex_test.bin $(B)/inl

$(B)/obj/%.d: ;   # dependency files are only read (no implicit rule may try to "remake" them)
-include $(wildcard $(B)/obj/*.d $(B)/obj/*/*.d)
.PHONY: all clean
