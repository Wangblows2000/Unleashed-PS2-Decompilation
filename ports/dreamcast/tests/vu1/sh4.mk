# SH-4 (KOS) build of the VU1 chunks + on-target benchmark/check ELFs. Outputs only under $(B)/sh4.
#   . ./env.sh && tools/memguard.sh 3000 make -f tests/vu1/sh4.mk -j2          (needs $(B)/gen from tests/vu1/Makefile)
#   OUT=$(B)/run_O2 WALL=300 TMO=330 tools/run_flycast.sh $(B)/sh4/vu1bench_O2.elf 100000
#   python3 tests/vu1/bench_report.py $(B)/run_O2/serial.txt [$(B)/run_Os/serial.txt]
# Variants (object dir = name; translation from $(B)/gen = vu1c defaults (tests/vu1/Makefile), $(B)/gen_<t> = vu1c flags):
#   O2  game default: scalar chains, -O2 -ffp-contract=off (Makefile patch)   Os  same, -Os
#   fm  scalar, -O2 (gcc contracts a*b+c into FMAC)                            f   --ftrv, -O2
#   xe  --ftrv --acc-cfg --ftrv-ext, -O2                                       x   xe + --ftrv-cache, -O2
#   hd  $(B)/head/gen: committed tools/vu1c.py (git HEAD, lead build b5 translation), -O2
# REPS = timed runs per case (minimum reported).
B     ?= build-vu1
S     := $(B)/sh4
# VU1 runtime sources (as tests/vu1/Makefile; VU1_SRC=<dir> for a work-in-progress copy)
VU1_SRC ?= src/platform
# headers the generated VU objects depend on (GENHDR=src/platform with a VU1_SRC copy whose dc_vu1.h only adds declarations)
GENHDR ?= $(VU1_SRC)
REPS  ?= 5
GEN   := $(foreach i,00 01 02 03 04 05 06 07,vu1_gen_$(i)) vu1_gen_tab
SCFL  = $(KOS_CFLAGS) -g0 -DDC_VU1_NO_TRACE -I$(VU1_SRC) -Isrc/platform -Itests/vu1

VARS := O2 Os fm f xe x hd
all: $(foreach v,O2 Os fm f xe x,$(S)/vu1bench_$(v).elf)

$(B)/bench.bin: $(B)/vu1diff $(B)/units.txt
	$(B)/vu1diff $(B)/units.txt -m R -s 1 -r 1 -v 0 -L 40000000 -D $@ > $(B)/bench_dump.txt

# translations: gen_<t> from vu1c.py flags
VF_f  := --ftrv
VF_xe := --ftrv --acc-cfg --ftrv-ext
VF_x  := --ftrv --acc-cfg --ftrv-ext --ftrv-cache
define GENV
$(B)/gen_$(1)/stamp: $(B)/chunks.json tools/vu1c.py tools/vu1dec.py tools/vu1flow.py
	@mkdir -p $$(dir $$@)
	python3 tools/vu1c.py --chunks $(B)/chunks.json --out $(B)/gen_$(1) --files 8 $(VF_$(1)) > $(B)/gen_$(1)/log.txt
	touch $$@
$(B)/gen_$(1)/%.c: $(B)/gen_$(1)/stamp ;
endef
$(foreach t,f xe x,$(eval $(call GENV,$(t))))
# object variants: G_<v> translation dir, C_<v> compile flags
G_O2 := gen
G_Os := gen
G_fm := gen
G_f  := gen_f
G_xe := gen_xe
G_x  := gen_x
G_hd := head/gen
C_O2 := -O2 -ffp-contract=off
C_Os := -Os -ffp-contract=off
C_fm := -O2
C_f  := -O2
C_xe := -O2
C_x  := -O2
C_hd := -O2
define OBJV
$(S)/$(1)/%.o: $(B)/$(G_$(1))/%.c $(GENHDR)/dc_vu1_rt.h $(GENHDR)/dc_vu1.h
	@mkdir -p $$(dir $$@)
	kos-cc $$(SCFL) $(C_$(1)) -c $$< -o $$@
endef
$(foreach v,$(VARS),$(eval $(call OBJV,$(v))))
$(S)/dc_vu1.o: $(VU1_SRC)/dc_vu1.c $(VU1_SRC)/dc_vu1.h $(VU1_SRC)/dc_vumem.h
	@mkdir -p $(S)
	kos-cc $(SCFL) -O2 -c $< -o $@
$(S)/vu1bench.o: tests/vu1/vu1bench.c tests/vu1/vu1bench.h $(VU1_SRC)/dc_vu1.h
	@mkdir -p $(S)
	kos-cc $(SCFL) -O2 -DREPS=$(REPS) -c $< -o $@
$(S)/blob.o: $(B)/bench.bin
	@mkdir -p $(S)
	printf '\t.section .rodata\n\t.balign 32\n\t.global _vub_blob, _vub_blob_end\n_vub_blob:\n\t.incbin "%s"\n_vub_blob_end:\n' $< > $(S)/blob.S
	kos-cc -c $(S)/blob.S -o $@

$(S)/vu1bench_%.elf: $(S)/vu1bench.o $(S)/dc_vu1.o $(S)/blob.o $(foreach g,$(GEN),$(S)/%/$(g).o)
	kos-cc -o $@ $(filter %.o,$^) -lm

# ---- real-mesh viewer (docs/VU1.md "Mesh corpus", "Native kernels"): corpus -> VIF1 -> VU1 (native kernels
# $(VU1_SRC)/dc_vu1_native.c, else the O2 translation) -> src/pvr
#   . ./env.sh && tools/memguard.sh 3000 make -f tests/vu1/sh4.mk -j2 meshview
#   OUT=$(B)/run_mesh0 WALL=170 TMO=200 tools/run_flycast.sh $(B)/sh4/meshview_0.elf 1500 'MESHVIEW: ready'
#   python3 tests/vu1/meshcheck.py $(B)/meshes/gif.bin $(B)/run_mesh0/serial.txt    (SH-4 GIF hashes == host translation)
# meshview_<n><v>.elf renders corpus model n; v = "" native kernels (exact scalar), f = native kernels with FTRV,
# With a VU1_SRC that has the direct TA path (dc_vu1_ta.h) and GSPVR=build-vu1/wip/pvr/gs_pvr.c: d = TA pool compare
# direct vs GS parser per mesh (MV_TACMP), x = textured render (checker), u = render through the GS parser (combine: xu).
# t = exact kernels measured, translated programs rendered (pixel baseline), p = stage profile (dc_vu1.c -DDC_VU1_PROF:
# "MESHVIEW: prof" lines, and the in-game "VU1PROF:" report at render frames 2 / 60; timer reads inflate the totals), g = src/pvr built with -DGS_PVR_PROFILE (GS-PVR fast-path us), c = close-camera corpus (corpus_close.vmc: guard band
# crossings, clipper fallback; meshcheck.py against gif_close.bin).  Every variant measures each mesh
# translated and native from the same VU1 state and compares the two GIF streams (tests/vu1/gifcmp.h).
# dc_vu1.c is built with its trace lines (VU1MPG/VU1USE/VU1CTX for vu1_hot.py).
MV      ?= $(S)/mv
# ELF directory; MV / MVOUT elsewhere for a VU1_SRC work copy
MVOUT   ?= $(S)
# MVXF: extra flags for the meshview objects: -DMV_ALLMESH renders every mesh of the corpus (pixel compares on the
# close corpus), -DGS_PVR_PRIMSW=1 for gs_pvr.c.  `d` variants print "MESHVIEW: tacanon" per mesh: the direct pool
# with duplicate headers dropped (encoding A/B compares: equal canon hashes = only duplicate headers differ)
MVXF    ?=
MVCFL    = $(KOS_CFLAGS) -g0 -O2 -Isrc -Isrc/pvr -I$(VU1_SRC) -Isrc/platform -Itests/vu1 $(MVXF)
MV_MODELS ?= 0 5
MV_VARS  ?= _ f t
# MVSRC: the meshview source (a work copy elsewhere)
MVSRC    ?= tests/vu1/meshview.c
meshview: $(foreach n,$(MV_MODELS),$(foreach x,$(MV_VARS),$(MVOUT)/meshview_$(n)$(subst _,,$(x)).elf))
$(MV)/pvr_%.o: src/pvr/%.c
	@mkdir -p $(MV)
	kos-cc $(MVCFL) -c $< -o $@
$(MV)/pvrprof_%.o: src/pvr/%.c
	@mkdir -p $(MV)
	kos-cc $(MVCFL) -DGS_PVR_PROFILE -c $< -o $@
# GSPVR=<file>: a gs_pvr.c work copy (direct TA hook prototype, build-vu1/wip/pvr)
GSPVR   ?= src/pvr/gs_pvr.c
$(MV)/pvr_gs_pvr.o: $(GSPVR)
	@mkdir -p $(MV)
	kos-cc $(MVCFL) -c $< -o $@
$(MV)/pvrprof_gs_pvr.o: $(GSPVR)
	@mkdir -p $(MV)
	kos-cc $(MVCFL) -DGS_PVR_PROFILE -c $< -o $@
$(MV)/dma.o: src/dma/dc_dma.c
	@mkdir -p $(MV)
	kos-cc $(MVCFL) -c $< -o $@
$(MV)/dc_vu1_trace.o: $(VU1_SRC)/dc_vu1.c $(VU1_SRC)/dc_vu1.h $(VU1_SRC)/dc_vumem.h
	@mkdir -p $(MV)
	kos-cc $(MVCFL) -c $< -o $@
$(MV)/dc_vu1_prof.o: $(VU1_SRC)/dc_vu1.c $(VU1_SRC)/dc_vu1.h $(VU1_SRC)/dc_vumem.h
	@mkdir -p $(MV)
	kos-cc $(MVCFL) -DDC_VU1_NO_TRACE -DDC_VU1_PROF -c $< -o $@
$(MV)/native.o: $(VU1_SRC)/dc_vu1_native.c $(VU1_SRC)/dc_vu1.h $(VU1_SRC)/dc_vu1_rt.h
	@mkdir -p $(MV)
	kos-cc $(MVCFL) -ffp-contract=off -DDC_VU1N_IV_TEST -c $< -o $@
$(MV)/native_prof.o: $(VU1_SRC)/dc_vu1_native.c $(VU1_SRC)/dc_vu1.h $(VU1_SRC)/dc_vu1_rt.h
	@mkdir -p $(MV)
	kos-cc $(MVCFL) -ffp-contract=off -DDC_VU1N_IV_TEST -DDC_VU1_PROF -c $< -o $@
$(MV)/native_sh4.o: $(VU1_SRC)/dc_vu1_native_sh4.c
	@mkdir -p $(MV)
	kos-cc $(MVCFL) -c $< -o $@
$(MV)/native_f.o: $(VU1_SRC)/dc_vu1_native.c $(VU1_SRC)/dc_vu1.h $(VU1_SRC)/dc_vu1_rt.h
	@mkdir -p $(MV)
	kos-cc $(MVCFL) -ffp-contract=off -DDC_VU1N_IV_TEST -DDC_VU1N_FTRV=1 -c $< -o $@
$(MV)/vmc.o: $(dir $(MVSRC))vmc.c $(dir $(MVSRC))vmc.h $(VU1_SRC)/dc_vu1.h
	@mkdir -p $(MV)
	kos-cc $(MVCFL) -c $< -o $@
# corpus.o / corpus_close.o (a pattern stem cannot be empty: one static pattern rule for both)
$(MV)/corpus.o $(MV)/corpus_close.o $(MV)/corpus_nc.o $(MV)/dr.o: $(MV)/%.o: $(B)/meshes/%.vmc
	@mkdir -p $(MV)
	printf '\t.section .data\n\t.balign 32\n\t.global _mv_corpus, _mv_corpus_end\n_mv_corpus:\n\t.incbin "%s"\n_mv_corpus_end:\n' $< > $(MV)/$*.S
	kos-cc -c $(MV)/$*.S -o $@
MVGEN = $(foreach g,$(GEN),$(S)/O2/$(g).o)
MVCOM = $(MV)/native_sh4.o $(MV)/pvr_pvr_ta.o $(MV)/dma.o $(MVGEN)
# s: the game's stream-direct path on the real gs_pvr.c (dc_sd.c, dc_vu1_native2.c and the VIF1 run loop linked: the
# fused no-clip kernel dc_vu1n_sd_ncf with dc_vu1n_fuse_begin / finish); MV_CORPUS: the corpus of an s variant
# (corpus_nc, dr: the no-clip programs), e.g. make -f tests/vu1/sh4.mk MV_VARS=ds MV_MODELS=0 MV_CORPUS=corpus_nc meshview
MV_CORPUS ?= corpus_nc
$(MV)/vmc_vif1.o: $(dir $(MVSRC))vmc.c $(dir $(MVSRC))vmc.h $(VU1_SRC)/dc_vu1.h
	@mkdir -p $(MV)
	kos-cc $(MVCFL) -DVMC_VIF1RUN -c $< -o $@
# native2 with sd.o's DC_SD_TEST: the fused no-clip batch calls the tests' dc_sd_iv_hook (meshview's iv_left)
$(MV)/native2.o: $(VU1_SRC)/dc_vu1_native2.c $(VU1_SRC)/dc_vu1.h $(VU1_SRC)/dc_vu1_rt.h $(VU1_SRC)/dc_sd.h
	@mkdir -p $(MV)
	kos-cc $(MVCFL) -ffp-contract=off -DDC_SD_TEST -c $< -o $@
$(MV)/sd.o: $(VU1_SRC)/dc_sd.c $(VU1_SRC)/dc_vu1.h $(VU1_SRC)/dc_sd.h
	@mkdir -p $(MV)
	kos-cc $(MVCFL) -DDC_SD_TEST -c $< -o $@
$(MV)/sd_sh4.o: $(VU1_SRC)/dc_sd_sh4.c
	@mkdir -p $(MV)
	kos-cc $(MVCFL) -c $< -o $@
define MVELF
$(MV)/meshview_$(1)$(2).o: $(MVSRC) tests/vu1/vmc.h tests/vu1/gifcmp.h $(VU1_SRC)/dc_vu1.h
	@mkdir -p $(MV)
	kos-cc $(MVCFL) -DMV_MODEL=$(1) $(if $(filter t,$(2)),-DMV_RENDER_NATIVE=0) $(if $(filter p,$(2)),-DMV_PROF) \
	  $(if $(findstring d,$(2)),-DMV_TACMP) $(if $(findstring x,$(2)),-DMV_TEX) $(if $(findstring u,$(2)),-DMV_TA_RENDER=0) -c $$< -o $$@
$(MVOUT)/meshview_$(1)$(2).elf: $(MV)/meshview_$(1)$(2).o $(if $(filter f,$(2)),$(MV)/native_f.o,$(if $(filter p,$(2)),$(MV)/native_prof.o,$(MV)/native.o)) \
  $(if $(filter p,$(2)),$(MV)/dc_vu1_prof.o,$(MV)/dc_vu1_trace.o) $(if $(findstring s,$(2)),$(MV)/$(MV_CORPUS).o $(MV)/vmc_vif1.o $(MV)/native2.o $(MV)/sd.o $(MV)/sd_sh4.o,$(if $(findstring c,$(2)),$(MV)/corpus_close.o,$(MV)/corpus.o) $(MV)/vmc.o) $(MVCOM) \
  $(if $(filter g,$(2)),$(MV)/pvrprof_gs_pvr.o,$(MV)/pvr_gs_pvr.o)
	kos-cc -o $$@ $$^ -lm
endef
$(foreach n,$(MV_MODELS),$(foreach x,$(MV_VARS),$(eval $(call MVELF,$(n),$(subst _,,$(x))))))

# flycast cost calibration (tests/vu1/calib.c): OUT=$(B)/run_calib tools/run_flycast.sh $(B)/sh4/calib.elf 600 'CALIB: done'
calib: $(S)/calib.elf
$(S)/calib.elf: tests/vu1/calib.c
	@mkdir -p $(S)
	kos-cc $(KOS_CFLAGS) -O2 -o $@ $< -lm

.PHONY: all meshview calib
.SECONDARY:
