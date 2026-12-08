# Standalone PVR backend test ELFs (src/pvr + tests/pvr). Independent of the game build; output in build-pvr/.
#   . ./env.sh && tools/memguard.sh 1200 make -C tests/pvr -j2
#   OUT=build-pvr/run WALL=60 TMO=100 tools/run_flycast.sh build-pvr/pvrtest.elf 450 'PVRTEST: never'
#   python3 tests/pvr/check.py build-pvr/run/last.png          (12 pixel probes, exit 1 on failure)
# Variants (all must pass check.py):
#   pvrtest.elf          release backend (no runtime texture converter) + build-time pack of the test's transfers
#   pvrtest_pressure.elf same + 24 KiB texture budget (LRU eviction / re-upload every frame) + CLUT copies
#   pvrtest_dev.elf      GS_PVR_DEV_CONVERT + GS_PVR_VERIFY: every record compared with the runtime converter output
#   pvrtest_conv.elf     GS_PVR_DEV_CONVERT without pack: the old runtime conversion (baseline measurements)
#   pvrtest_inl.elf      native leaves (PVN1): synthetic SVRs (mk_leaves.py) uploaded from the original bytes (pack),
#                        from native leaves, and from an overwritten staging copy, then released by GS overwrites,
#                        reloaded, re-uploaded in place and swapped (VRAM back to baseline, reuse without loads);
#                        check_inl.py compares the rows and checks the lifetime lines:
#   OUT=build-pvr/run_inl WALL=60 TMO=100 tools/run_flycast.sh build-pvr/pvrtest_inl.elf 300 'PVRINL: never'
#   python3 tests/pvr/check_inl.py build-pvr/run_inl
# The pack: dump_xfers (host) writes the test's IMAGE transfers, assets/tools/pvrtex/pvrtex.py converts them.
# Original SVR textures (game data) are embedded from assets/extracted when present (HAVE_SVR); generated headers and
# packs live in build-pvr/ (git-ignored by build-pvr/.gitignore).
ROOT := $(abspath $(dir $(lastword $(MAKEFILE_LIST)))/../..)
B    := $(ROOT)/build-pvr
UNP  := $(ROOT)/assets/extracted/oneps2/unpacked
SVR_FILES := $(wildcard $(UNP)/0011_ui_bootmenu_ps2.sncp/ui_bootmsg.svr) \
             $(wildcard $(UNP)/0002_sonic_icon.gif/ui_caution_window.one.d/ui_caution_txt.svr)
HAVE_SVR := $(if $(SVR_FILES),1,)
CFLAGS := $(KOS_CFLAGS) -Wall -Wextra -Wno-unused-parameter -I$(ROOT)/src/pvr -I$(ROOT)/src/platform -I$(B) $(if $(HAVE_SVR),-DHAVE_SVR)
PVRTEX := python3 -I $(ROOT)/assets/tools/pvrtex/pvrtex.py
DEV  := -DGS_PVR_DEV_CONVERT
SVRH := $(if $(HAVE_SVR),$(B)/svr_data.h)

all: $(B)/pvrtest.elf $(B)/pvrtest_pressure.elf $(B)/pvrtest_dev.elf $(B)/pvrtest_conv.elf $(B)/pvrtest_inl.elf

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
$(B)/obj/rel/%.o: $(ROOT)/src/pvr/%.c
	@mkdir -p $(dir $@)
	kos-cc $(CFLAGS) -MMD -c $< -o $@
$(B)/obj/dev/%.o: $(ROOT)/src/pvr/%.c
	@mkdir -p $(dir $@)
	kos-cc $(CFLAGS) $(DEV) -DGS_PVR_VERIFY -MMD -c $< -o $@
$(B)/obj/conv/%.o: $(ROOT)/src/pvr/%.c
	@mkdir -p $(dir $@)
	kos-cc $(CFLAGS) $(DEV) -MMD -c $< -o $@
$(B)/obj/dma.o: $(ROOT)/src/dma/dc_dma.c
	@mkdir -p $(dir $@)
	kos-cc $(CFLAGS) -MMD -c $< -o $@
$(B)/obj/t_%.o: $(ROOT)/tests/pvr/pvrtest.c $(ROOT)/tests/pvr/testtex.h $(SVRH)
	@mkdir -p $(dir $@)
	kos-cc $(CFLAGS) $(TFLAGS_$*) -MMD -c $< -o $@
TFLAGS_rel      := -DPVRTEST_PACK
TFLAGS_pressure := -DPVRTEST_PACK -DPVRTEST_PRESSURE=24576 -DPVRTEST_PALS
TFLAGS_dev      := -DPVRTEST_PACK -DPVRTEST_PRESSURE=24576 -DPVRTEST_PALS
TFLAGS_conv     :=

$(B)/pvrtest.elf: $(B)/obj/t_rel.o $(B)/obj/rel/gs_pvr.o $(B)/obj/rel/pvr_ta.o $(B)/obj/dma.o $(B)/obj/pack.o
	kos-cc -o $@ $^ -lm
$(B)/pvrtest_pressure.elf: $(B)/obj/t_pressure.o $(B)/obj/rel/gs_pvr.o $(B)/obj/rel/pvr_ta.o $(B)/obj/dma.o $(B)/obj/pack.o
	kos-cc -o $@ $^ -lm
$(B)/pvrtest_dev.elf: $(B)/obj/t_dev.o $(B)/obj/dev/gs_pvr.o $(B)/obj/rel/pvr_ta.o $(B)/obj/dma.o $(B)/obj/pack.o
	kos-cc -o $@ $^ -lm
$(B)/pvrtest_conv.elf: $(B)/obj/t_conv.o $(B)/obj/conv/gs_pvr.o $(B)/obj/rel/pvr_ta.o $(B)/obj/dma.o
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

clean:
	rm -rf $(B)/obj $(B)/pvrtest*.elf $(B)/svr_data.h $(B)/dump_xfers $(B)/test_xfers.bin $(B)/pvrtex_test.bin $(B)/inl

-include $(wildcard $(B)/obj/*.d $(B)/obj/*/*.d)
.PHONY: all clean
