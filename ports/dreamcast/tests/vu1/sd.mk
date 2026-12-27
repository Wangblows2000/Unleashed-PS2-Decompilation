# Stream-direct (SD) host tests (src/platform/dc_sd.h, docs/VU1.md "Stream-direct batches").  From the port root:
#   tools/memguard.sh 3000 make -f tests/vu1/sd.mk -j2 sdtest
# Per corpus: the game's VIF1 path without dc_sd.o (today's per-code path + native kernels) and with it; GIF stream,
# VU1 registers, counters and VU1 memory outside the SD batches' input must be identical, also with that input
# poisoned after every taken batch (-P: nothing reads it).  Corpora: tests/vu1/Makefile (corpus, corpus_close) and
# SD_CORPORA built by mesh_corpus.py (build-vu1/meshes/dr*.vmc: Dragon Road stg041 chips, see docs/VU1.md).
include tests/vu1/Makefile
.DEFAULT_GOAL := sdtest
SD_CORPORA ?= $(wildcard $(B)/meshes/corpus.vmc $(B)/meshes/corpus_close.vmc $(B)/meshes/dr.vmc $(B)/meshes/dr_close.vmc \
  $(B)/meshes/corpus_nc.vmc $(B)/meshes/corpus_em.vmc $(B)/meshes/corpus_turn.vmc \
  $(B)/meshes/dr_bf.vmc $(B)/meshes/corpus_bf.vmc $(B)/meshes/dr_close_bf.vmc $(B)/meshes/corpus_close_bf.vmc)
SDDEP := $(VU1_SRC)/dc_vu1.h $(VU1_SRC)/dc_vu1_rt.h $(VU1_SRC)/dc_sd.h $(VU1_SRC)/dc_vu1_ta.h
# the corpus models in render state 0x2000 (no-clip programs 6acba9e3 / db955cfa / fa46111f, dc_vu1_native2.c) and
# 0x10 (environment-mapped 61ab6261): make -f tests/vu1/sd.mk build-vu1/meshes/corpus_nc.vmc build-vu1/meshes/corpus_em.vmc
# build-vu1/meshes/corpus_turn.vmc
$(B)/meshes/corpus_nc.vmc: tests/vu1/mesh_corpus.py $(addprefix $(U)/,$(MESH_MODELS))
	@mkdir -p $(B)/meshes
	$(PY) tests/vu1/mesh_corpus.py $@ --state 0x2000 $(MESH_MODELS)
$(B)/meshes/corpus_em.vmc: tests/vu1/mesh_corpus.py $(addprefix $(U)/,$(MESH_MODELS))
	@mkdir -p $(B)/meshes
	$(PY) tests/vu1/mesh_corpus.py $@ --state 0x10 $(MESH_MODELS)
# the programs' backface test on (ADC triangles: strip runs in the TA paths; tests/vu1/vmc_cull.py):
#   make -f tests/vu1/sd.mk build-vu1/meshes/dr_bf.vmc build-vu1/meshes/corpus_bf.vmc build-vu1/meshes/dr_close_bf.vmc build-vu1/meshes/corpus_close_bf.vmc
$(B)/meshes/%_bf.vmc: tests/vu1/vmc_cull.py $(B)/meshes/%.vmc
	$(PY) tests/vu1/vmc_cull.py $(B)/meshes/$*.vmc $@
# the camera turned from the models: most batches behind it (the library's all-behind exit, sd_behind), the rest
# crossing the near plane
$(B)/meshes/corpus_turn.vmc: tests/vu1/mesh_corpus.py $(addprefix $(U)/,$(MESH_MODELS))
	@mkdir -p $(B)/meshes
	$(PY) tests/vu1/mesh_corpus.py $@ --dist 1.2 --turn 2.0 $(MESH_MODELS)
$(B)/obj/dc_vu1_native2.o: $(VU1_SRC)/dc_vu1_native2.c $(VU1_SRC)/dc_vu1.h $(VU1_SRC)/dc_vu1_rt.h
	@mkdir -p $(B)/obj
	$(CC) $(CFL) -Wall -c $< -o $@
$(B)/obj/dc_vu1.o: $(VU1_SRC)/dc_sd.h
$(B)/obj/dc_sd_t.o: $(VU1_SRC)/dc_sd.c $(SDDEP)
	@mkdir -p $(B)/obj
	$(CC) $(CFL) -DDC_SD_TEST -Wall -c $< -o $@
$(B)/sdcmp_off: tests/vu1/sdcmp.c tests/vu1/vmc.c tests/vu1/vmc.h $(SDDEP) $(GENO) $(B)/obj/dc_vu1.o $(B)/obj/dc_vu1_native.o $(B)/obj/dc_vu1_native2.o
	$(CC) $(CFL) -DVMC_VIF1RUN -o $@ tests/vu1/sdcmp.c tests/vu1/vmc.c $(GENO) $(B)/obj/dc_vu1.o $(B)/obj/dc_vu1_native.o $(B)/obj/dc_vu1_native2.o -lm
$(B)/sdcmp_on: tests/vu1/sdcmp.c tests/vu1/vmc.c tests/vu1/vmc.h $(SDDEP) $(GENO) $(B)/obj/dc_vu1.o $(B)/obj/dc_vu1_native.o $(B)/obj/dc_vu1_native2.o $(B)/obj/dc_sd_t.o
	$(CC) $(CFL) -DVMC_VIF1RUN -DDC_SD_TEST -o $@ tests/vu1/sdcmp.c tests/vu1/vmc.c $(GENO) $(B)/obj/dc_vu1.o $(B)/obj/dc_vu1_native.o $(B)/obj/dc_vu1_native2.o $(B)/obj/dc_sd_t.o -lm
sdtest: $(B)/sdcmp_off $(B)/sdcmp_on
	@mkdir -p $(B)/sd
	@set -e; for c in $(SD_CORPORA); do n=$$(basename $$c .vmc); \
	  $(B)/sdcmp_off $$c $(B)/sd/$$n.off -g $(B)/sd/$$n.off.gif; \
	  $(B)/sdcmp_on $$c $(B)/sd/$$n.on -g $(B)/sd/$$n.on.gif; \
	  $(B)/sdcmp_on -c $(B)/sd/$$n.off $(B)/sd/$$n.on; \
	  cmp $(B)/sd/$$n.off.gif $(B)/sd/$$n.on.gif; \
	  $(B)/sdcmp_on $$c $(B)/sd/$$n.onP -P 2>/dev/null; \
	  $(B)/sdcmp_on -c $(B)/sd/$$n.off $(B)/sd/$$n.onP; \
	  echo "sdtest $$n: SD == per-code path (GIF, registers, counters, memory outside the SD input; also poisoned)"; \
	done; rm -f $(B)/sd/*.off $(B)/sd/*.on $(B)/sd/*.onP
# the same with the direct TA path on (tests/vu1/ta_stub.c: gs_pvr_vu_* over a RAM pool): TA entries + call sequence,
# GIF (init packets, library XGKICKs), registers, counters per mesh
$(B)/sdcmp_off_ta: tests/vu1/sdcmp.c tests/vu1/ta_stub.c tests/vu1/vmc.c tests/vu1/vmc.h $(SDDEP) $(GENO) $(B)/obj/dc_vu1.o $(B)/obj/dc_vu1_native.o $(B)/obj/dc_vu1_native2.o
	$(CC) $(CFL) -DVMC_VIF1RUN -DSD_TA -o $@ tests/vu1/sdcmp.c tests/vu1/ta_stub.c tests/vu1/vmc.c $(GENO) $(B)/obj/dc_vu1.o $(B)/obj/dc_vu1_native.o $(B)/obj/dc_vu1_native2.o -lm
$(B)/sdcmp_on_ta: tests/vu1/sdcmp.c tests/vu1/ta_stub.c tests/vu1/vmc.c tests/vu1/vmc.h $(SDDEP) $(GENO) $(B)/obj/dc_vu1.o $(B)/obj/dc_vu1_native.o $(B)/obj/dc_vu1_native2.o $(B)/obj/dc_sd_t.o
	$(CC) $(CFL) -DVMC_VIF1RUN -DSD_TA -DDC_SD_TEST -o $@ tests/vu1/sdcmp.c tests/vu1/ta_stub.c tests/vu1/vmc.c $(GENO) $(B)/obj/dc_vu1.o $(B)/obj/dc_vu1_native.o $(B)/obj/dc_vu1_native2.o $(B)/obj/dc_sd_t.o -lm
sdtest_ta: $(B)/sdcmp_off_ta $(B)/sdcmp_on_ta
	@mkdir -p $(B)/sd
	@set -e; for c in $(SD_CORPORA); do n=$$(basename $$c .vmc); \
	  $(B)/sdcmp_off_ta $$c $(B)/sd/$$n.toff; \
	  $(B)/sdcmp_on_ta $$c $(B)/sd/$$n.ton; \
	  $(B)/sdcmp_on_ta -c $(B)/sd/$$n.toff $(B)/sd/$$n.ton; \
	  $(B)/sdcmp_off_ta $$c $(B)/sd/$$n.toff -w; \
	  $(B)/sdcmp_on_ta $$c $(B)/sd/$$n.ton -w; \
	  $(B)/sdcmp_on_ta -c $(B)/sd/$$n.toff $(B)/sd/$$n.ton; \
	  $(B)/sdcmp_off_ta $$c $(B)/sd/$$n.toff -o; \
	  $(B)/sdcmp_on_ta $$c $(B)/sd/$$n.ton -o; \
	  $(B)/sdcmp_on_ta -c $(B)/sd/$$n.toff $(B)/sd/$$n.ton; \
	  case $$n in *close*|*turn*) r="";; *) r=", refusals"; \
	    $(B)/sdcmp_off_ta $$c $(B)/sd/$$n.toff -r; \
	    $(B)/sdcmp_on_ta $$c $(B)/sd/$$n.ton -r; \
	    $(B)/sdcmp_on_ta -c $(B)/sd/$$n.toff $(B)/sd/$$n.ton;; esac; \
	  echo "sdtest_ta $$n: SD == per-code path with the direct TA path (full and small drawn area, off-target meshes$$r)"; \
	done; rm -f $(B)/sd/*.toff $(B)/sd/*.ton
.PHONY: sdtest sdtest_ta
# native mesh packets (assets/tools/sno/afs_plugin.py, dc_vu1.c dc_nnmesh_run, docs/VU1.md) == the VIF1 packets
nntest: sdtest
	sh tests/vu1/nntest.sh
.PHONY: nntest

# SH-4 (flycast) check: SD asm vs SD C vs per-code path per mesh, kick ns/v (tests/vu1/sdview.c).  Needs env.sh.
#   tools/memguard.sh 3000 make -f tests/vu1/sd.mk -j2 sdview
#   OUT=build-vu1/run_sdv WALL=900 TMO=950 tools/run_flycast.sh build-vu1/sh4/sdview_dr.elf 6000 'SDVIEW: done'
SV  := $(B)/sh4/sdv
SDCHK ?= -DDC_VU1_SDCHK                     # the P / L matcher: asm vs C per batch (SDCHK= for kick times)
SVCFL = $(KOS_CFLAGS) -g0 -O2 -DDC_VU1_NO_TRACE -I$(VU1_SRC) -Isrc/platform -Itests/vu1
SVGEN := $(foreach g,00 01 02 03 04 05 06 07 tab,$(B)/sh4/O2/vu1_gen_$(g).o)
$(B)/sh4/O2/%.o: $(B)/gen/%.c $(VU1_SRC)/dc_vu1_rt.h $(VU1_SRC)/dc_vu1.h
	@mkdir -p $(dir $@)
	kos-cc $(KOS_CFLAGS) -g0 -DDC_VU1_NO_TRACE -I$(VU1_SRC) -Isrc/platform -Itests/vu1 -O2 -ffp-contract=off -c $< -o $@
$(SV)/dc_vu1.o: $(VU1_SRC)/dc_vu1.c $(SDDEP) $(VU1_SRC)/dc_vumem.h
	@mkdir -p $(SV)
	kos-cc $(SVCFL) $(SDCHK) -c $< -o $@
$(SV)/native.o: $(VU1_SRC)/dc_vu1_native.c $(SDDEP)
	@mkdir -p $(SV)
	kos-cc $(SVCFL) -ffp-contract=off -DDC_VU1N_TA_CAP -c $< -o $@
$(SV)/native2.o: $(VU1_SRC)/dc_vu1_native2.c $(SDDEP)
	@mkdir -p $(SV)
	kos-cc $(SVCFL) -ffp-contract=off -c $< -o $@
# the screen-size cull's skip state against the kernels' (dc_vu1_native2.c DC_NC_SKIPCHK: no cull; "SDVIEW: skip
# check"): make -f tests/vu1/sd.mk build-vu1/sh4/sdviewchk_corpus_nc.elf
$(SV)/native2_chk.o: $(VU1_SRC)/dc_vu1_native2.c $(SDDEP)
	@mkdir -p $(SV)
	kos-cc $(SVCFL) -ffp-contract=off -DDC_NC_SKIPCHK -c $< -o $@
$(B)/sh4/sdviewchk_%.elf: $(SV)/sdview_ta.o $(SV)/ta_stub.o $(SV)/vmc.o $(SV)/dc_vu1.o $(SV)/native.o $(SV)/native2_chk.o $(SV)/native_sh4.o $(SV)/sd.o $(SV)/sd_sh4.o $(SV)/c_%.o $(SVGEN)
	kos-cc -o $@ $^ -lm
$(SV)/native_sh4.o: $(VU1_SRC)/dc_vu1_native_sh4.c
	@mkdir -p $(SV)
	kos-cc $(SVCFL) -c $< -o $@
$(SV)/sd.o: $(VU1_SRC)/dc_sd.c $(SDDEP)
	@mkdir -p $(SV)
	kos-cc $(SVCFL) -DDC_SD_TEST -c $< -o $@
$(SV)/sd_sh4.o: $(VU1_SRC)/dc_sd_sh4.c
	@mkdir -p $(SV)
	kos-cc $(SVCFL) -c $< -o $@
$(SV)/vmc.o: tests/vu1/vmc.c tests/vu1/vmc.h
	@mkdir -p $(SV)
	kos-cc $(SVCFL) -DVMC_VIF1RUN -c $< -o $@
$(SV)/sdview.o: tests/vu1/sdview.c $(SDDEP) tests/vu1/vmc.h
	@mkdir -p $(SV)
	kos-cc $(SVCFL) -c $< -o $@
$(SV)/c_%.o: $(B)/meshes/%.vmc
	@mkdir -p $(SV)
	printf '\t.section .data\n\t.balign 32\n\t.global _sd_corpus, _sd_corpus_end\n_sd_corpus:\n\t.incbin "%s"\n_sd_corpus_end:\n' $< > $(SV)/c_$*.S
	kos-cc -c $(SV)/c_$*.S -o $@
$(B)/sh4/sdview_%.elf: $(SV)/sdview.o $(SV)/vmc.o $(SV)/dc_vu1.o $(SV)/native.o $(SV)/native2.o $(SV)/native_sh4.o $(SV)/sd.o $(SV)/sd_sh4.o $(SV)/c_%.o $(SVGEN)
	kos-cc -o $@ $^ -lm
# the direct TA path on (tests/vu1/ta_stub.c, 16384-entry pool): SD's compact packets on SH-4
$(SV)/sdview_ta.o: tests/vu1/sdview.c $(SDDEP) tests/vu1/vmc.h
	@mkdir -p $(SV)
	kos-cc $(SVCFL) -DSD_TA -c $< -o $@
$(SV)/ta_stub.o: tests/vu1/ta_stub.c $(VU1_SRC)/dc_vu1_ta.h
	@mkdir -p $(SV)
	kos-cc $(SVCFL) -DTA_STUB_POOL=16384 -DTA_STUB_CH=128 -c $< -o $@
$(B)/sh4/sdviewta_%.elf: $(SV)/sdview_ta.o $(SV)/ta_stub.o $(SV)/vmc.o $(SV)/dc_vu1.o $(SV)/native.o $(SV)/native2.o $(SV)/native_sh4.o $(SV)/sd.o $(SV)/sd_sh4.o $(SV)/c_%.o $(SVGEN)
	kos-cc -o $@ $^ -lm
# the sphere test against the drawn area (dc_vu1n_sph_out): batches it rejects against the same ones transformed; a corpus
# of native packets (tests/vu1/vmc_nm1.py): make -f tests/vu1/sd.mk build-vu1/sh4/sdviewsph_dr_n1.elf
$(SV)/sdview_sph.o: tests/vu1/sdview.c $(SDDEP) tests/vu1/vmc.h
	@mkdir -p $(SV)
	kos-cc $(SVCFL) -DSD_TA -DSD_SPH -c $< -o $@
$(B)/sh4/sdviewsph_%.elf: $(SV)/sdview_sph.o $(SV)/ta_stub.o $(SV)/vmc.o $(SV)/dc_vu1.o $(SV)/native.o $(SV)/native2.o $(SV)/native_sh4.o $(SV)/sd.o $(SV)/sd_sh4.o $(SV)/c_%.o $(SVGEN)
	kos-cc -o $@ $^ -lm
sdview: $(B)/sh4/sdview_dr.elf $(B)/sh4/sdview_corpus.elf $(B)/sh4/sdview_corpus_nc.elf $(B)/sh4/sdview_corpus_turn.elf \
        $(B)/sh4/sdviewta_dr.elf $(B)/sh4/sdviewta_corpus_nc.elf
.PHONY: sdview
.SECONDARY:
# the direct TA strip convert from compact records vs the GIF-word convert it replaced (tests/vu1/ta_iv_eq.c; host C paths)
$(B)/ta_iv_eq: tests/vu1/ta_iv_eq.c $(VU1_SRC)/dc_vu1_native.c $(SDDEP) $(GENO) $(B)/obj/dc_vu1.o $(B)/obj/dc_vu1_native2.o
	$(CC) $(CFL) -o $@ tests/vu1/ta_iv_eq.c $(GENO) $(B)/obj/dc_vu1.o $(B)/obj/dc_vu1_native2.o -lm
ta_iv_eq: $(B)/ta_iv_eq
	$(B)/ta_iv_eq

# VIF1 DMA chain walker equivalence, host (tests/dma/walk_eq.c): the work tree's dc_ps2hw.c + VU1 path against WALK_REF's
# (git archive into $(B)/walk_ref), the corpora as random-form source chains + a synthetic chain; outputs must be identical.
#   tools/memguard.sh 3000 make -f tests/vu1/sd.mk -j2 walkeq [WALK_REF=<commit>]
WALK_REF ?= HEAD
WALK_SRC := dc_ps2hw.c dc_vu1.c dc_vu1_native.c dc_vu1_native2.c dc_sd.c
WALK_CFL = $(CFL) -DDC_SD_TEST -Itests/dma/host
$(B)/walk_ref/stamp: FORCE
	@mkdir -p $(B)/walk_ref
	@r=$$(git rev-parse $(WALK_REF)); if [ "$$(cat $@ 2>/dev/null)" != "$$r" ]; then rm -rf $(B)/walk_ref/src; \
	  git archive $(WALK_REF) src/platform src/pvr/dc_stats.h | tar -x -C $(B)/walk_ref; echo $$r > $@; fi
$(B)/walk_eq_ref: $(B)/walk_ref/stamp tests/dma/walk_eq.c tests/vu1/vmc.c $(GENO)
	$(CC) $(subst -I$(VU1_SRC),-I$(B)/walk_ref/src/platform,$(subst -Isrc/platform,-I$(B)/walk_ref/src/platform,$(WALK_CFL))) -o $@ \
	  tests/dma/walk_eq.c tests/vu1/vmc.c $(addprefix $(B)/walk_ref/src/platform/,$(WALK_SRC)) $(GENO) -lm
$(B)/walk_eq_new: tests/dma/walk_eq.c tests/vu1/vmc.c $(addprefix $(VU1_SRC)/,$(WALK_SRC)) $(SDDEP) $(GENO)
	$(CC) $(WALK_CFL) -o $@ tests/dma/walk_eq.c tests/vu1/vmc.c $(addprefix $(VU1_SRC)/,$(WALK_SRC)) $(GENO) -lm
walkeq: $(B)/walk_eq_ref $(B)/walk_eq_new
	@mkdir -p $(B)/sd
	$(B)/walk_eq_ref $(SD_CORPORA) > $(B)/sd/walk_ref.txt
	$(B)/walk_eq_new $(SD_CORPORA) > $(B)/sd/walk_new.txt
	@for f in ref new; do sed -i 's/ | split vif0 .*staged)//; /^VU1SD memo/d; s/; sd_try calls.*//' $(B)/sd/walk_$$f.txt; done   # how, not what
	@cmp $(B)/sd/walk_ref.txt $(B)/sd/walk_new.txt && grep -c . $(B)/sd/walk_new.txt | sed 's/$$/ lines identical: walker == $(WALK_REF)/' && grep '^WALKEQ\|^HW: kicks\|^VU1SD: matched' $(B)/sd/walk_new.txt
# register records in the chains (dc_gspacket.c gp_rec) against the packets they stand for, the same walker: what the GIF, VU1 and TADR see, in order
$(B)/walk_rec_%: tests/dma/walk_eq.c tests/vu1/vmc.c $(addprefix $(VU1_SRC)/,$(WALK_SRC)) $(SDDEP) $(GENO)
	$(CC) $(WALK_CFL) -DWALK_REC $(if $(filter pkt,$*),-DWALK_PKT) -o $@ tests/dma/walk_eq.c tests/vu1/vmc.c $(addprefix $(VU1_SRC)/,$(WALK_SRC)) $(GENO) -lm
recwalk: $(B)/walk_rec_pkt $(B)/walk_rec_rec
	@mkdir -p $(B)/sd
	@for f in pkt rec; do $(B)/walk_rec_$$f $(SD_CORPORA) | grep '^WALKEQ' > $(B)/sd/rec_$$f.txt; done
	@test -s $(B)/sd/rec_pkt.txt && cmp $(B)/sd/rec_pkt.txt $(B)/sd/rec_rec.txt && cat $(B)/sd/rec_rec.txt && echo 'records == packets'
FORCE:
.PHONY: walkeq recwalk FORCE

# every UNPACK path renews dc_vu1_kgen for the qwords the kernels and strips keep something of (host; tests/vu1/stripbreak.sh: a broken copy)
$(B)/kgen_watch: tests/vu1/kgen_watch.c $(addprefix $(VU1_SRC)/,dc_vu1.c dc_vu1_native.c dc_vu1_native2.c dc_sd.c) $(SDDEP) $(GENO) FORCE
	$(CC) $(CFL) -DDC_SD_TEST -o $@ tests/vu1/kgen_watch.c $(addprefix $(VU1_SRC)/,dc_vu1.c dc_vu1_native.c dc_vu1_native2.c dc_sd.c) $(GENO) -lm
kgenwatch: $(B)/kgen_watch
	$(B)/kgen_watch
# lights, colour matrices and environment matrices of each mesh's own, and changes without an init (tests/vu1/vmc_light.py)
$(B)/meshes/%_ml.vmc: tests/vu1/vmc_light.py $(B)/meshes/%.vmc
	$(PY) $^ $@
.PHONY: kgenwatch

# the same on SH-4 (flycast) with one embedded corpus as dense game-shaped chains: equal "WALKEQ" / counter lines between the
# two ELFs, and the time inside the kicks ("WALKEQ round"):  make -f tests/vu1/sd.mk walkbench [WALK_REF=<commit>]
#   OUT=build-vu1/run_wb WALL=900 TMO=950 tools/run_flycast.sh build-vu1/sh4/walkbench_new_dr.elf 6000 'WALKEQ done'
WBS := dc_ps2hw dc_vu1 dc_vu1_native dc_vu1_native2 dc_vu1_native_sh4 dc_sd dc_sd_sh4
WBCFL = $(KOS_CFLAGS) -g0 -O2 -DDC_VU1_NO_TRACE -DDC_SD_TEST -ffp-contract=off -Itests/vu1
$(B)/sh4/wb_new/%.o: $(VU1_SRC)/%.c $(SDDEP)
	@mkdir -p $(dir $@)
	kos-cc $(WBCFL) -Isrc -I$(VU1_SRC) -c $< -o $@
$(B)/sh4/wb_ref/%.o: $(B)/walk_ref/stamp
	@mkdir -p $(dir $@)
	kos-cc $(WBCFL) -I$(B)/walk_ref/src -I$(B)/walk_ref/src/platform -c $(B)/walk_ref/src/platform/$*.c -o $@
$(B)/sh4/wb_new/walk_eq.o $(B)/sh4/wb_ref/walk_eq.o: tests/dma/walk_eq.c tests/vu1/vmc.h
	@mkdir -p $(dir $@)
	kos-cc $(WBCFL) -I$(if $(findstring wb_ref,$@),$(B)/walk_ref/src/platform,$(VU1_SRC)) -c $< -o $@
$(B)/sh4/walkbench_new_%.elf: $(B)/sh4/wb_new/walk_eq.o $(addprefix $(B)/sh4/wb_new/,$(addsuffix .o,$(WBS))) $(SV)/vmc.o $(SV)/c_%.o $(SVGEN)
	kos-cc -o $@ $^ -lm
$(B)/sh4/walkbench_ref_%.elf: $(B)/sh4/wb_ref/walk_eq.o $(addprefix $(B)/sh4/wb_ref/,$(addsuffix .o,$(WBS))) $(SV)/vmc.o $(SV)/c_%.o $(SVGEN)
	kos-cc -o $@ $^ -lm
walkbench: $(B)/sh4/walkbench_new_dr.elf $(B)/sh4/walkbench_ref_dr.elf
.PHONY: walkbench

