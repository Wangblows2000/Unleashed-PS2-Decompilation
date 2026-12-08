# VU1 host differential test (reference interpreter vs vu1c.py translation + dc_vu1.c runtime).
# Run from the port root through memguard:  tools/memguard.sh 3000 make -f tests/vu1/Makefile -j2 test
# Outputs only under $(B) (default build-vu1/); never touches build/.
B      ?= build-vu1
PY     ?= python3
CC     ?= gcc
GENN   ?= 8
ENTRIES ?= $(wildcard $(B)/entries.txt)
VU1C_FLAGS ?=
CFL    := -O1 -g0 -ffp-contract=off -frounding-math -fno-strict-aliasing -w -DDC_VU1_NO_TRACE -Isrc/platform -Itests/vu1
GENC   := $(foreach i,00 01 02 03 04 05 06 07,$(B)/gen/vu1_gen_$(i).c) $(B)/gen/vu1_gen_tab.c
GENO   := $(patsubst $(B)/gen/%.c,$(B)/obj/%.o,$(GENC))
ARGS   ?= -s 8 -r 3 -v 20

all: $(B)/vu1diff $(B)/units.txt

$(B)/chunks.json: tools/vu1_extract.py tools/vu1dec.py ../../orig/SLUS_218.46
	@mkdir -p $(B)
	$(PY) tools/vu1_extract.py $(B)

$(B)/gen/stamp: $(B)/chunks.json tools/vu1c.py tools/vu1dec.py tools/vu1flow.py $(ENTRIES)
	@mkdir -p $(B)/gen
	$(PY) tools/vu1c.py --chunks $(B)/chunks.json --out $(B)/gen --files $(GENN) $(if $(ENTRIES),--entries $(ENTRIES)) $(VU1C_FLAGS)
	touch $@
$(GENC): $(B)/gen/stamp

$(B)/units.txt: $(B)/chunks.json tests/vu1/gen_units.py
	$(PY) tests/vu1/gen_units.py $< $@

$(B)/obj/%.o: $(B)/gen/%.c src/platform/dc_vu1_rt.h src/platform/dc_vu1.h
	@mkdir -p $(B)/obj
	$(CC) $(CFL) -c $< -o $@
$(B)/obj/dc_vu1.o: src/platform/dc_vu1.c src/platform/dc_vu1.h src/platform/dc_vumem.h
	@mkdir -p $(B)/obj
	$(CC) $(CFL) -c $< -o $@
$(B)/obj/vu1ref.o: tests/vu1/vu1ref.c tests/vu1/vu1ref.h
	@mkdir -p $(B)/obj
	$(CC) $(CFL) -Wall -c $< -o $@
$(B)/obj/vu1diff.o: tests/vu1/vu1diff.c tests/vu1/vu1ref.h tests/vu1/vu1bench.h src/platform/dc_vu1.h src/platform/dc_vumem.h
	@mkdir -p $(B)/obj
	$(CC) $(CFL) -Wall -c $< -o $@

$(B)/vu1diff: $(GENO) $(B)/obj/dc_vu1.o $(B)/obj/vu1ref.o $(B)/obj/vu1diff.o
	$(CC) -o $@ $^ -lm

$(B)/vu1_rt: tests/vu1/vu1_rt_test.c src/platform/dc_vu1.c src/platform/dc_vu1.h src/platform/dc_vumem.h
	$(CC) -O1 -w -Isrc/platform tests/vu1/vu1_rt_test.c src/platform/dc_vu1.c -lm -o $@

# Real-mesh corpus (docs/VU1.md "Mesh corpus"; needs assets/extracted): make -f tests/vu1/Makefile mesh
# reference vs translation on every run of the corpus, the prefetch-poison GIF identity, host PNGs ($(B)/meshes/png)
U := assets/extracted/oneps2/unpacked
MESH_MODELS ?= 0735_sonic_always.one/sonic_always.one.d/sonic_model.one.d/sonic_model_default.one.d/sonic.sno \
  3156_stage_model.one/enemy_stage061.one.d/archive.one.d/model.one.d/chse_m.sno \
  3156_stage_model.one/gimmick_stage061.one.d/archive.one.d/model.one.d/goalring.sno \
  3307_stage_model_02.one/stage_model_02.one.d/stg121_o_A09.sno 3026_stage_model.one/stage_model.one.d/stg033_b_S01.sno \
  3657_stage_model.one/stage_model.one.d/stg174_o_S01.sno
$(B)/meshes/corpus.vmc: tests/vu1/mesh_corpus.py $(addprefix $(U)/,$(MESH_MODELS))
	@mkdir -p $(B)/meshes
	$(PY) tests/vu1/mesh_corpus.py $@ --json $(B)/meshes/corpus.json $(MESH_MODELS)
$(B)/obj/dc_vu1_native.o: src/platform/dc_vu1_native.c src/platform/dc_vu1.h src/platform/dc_vu1_rt.h
	@mkdir -p $(B)/obj
	$(CC) $(CFL) -Wall -c $< -o $@
$(B)/meshrun: tests/vu1/meshrun.c tests/vu1/vmc.c tests/vu1/vmc.h tests/vu1/vu1ref.h $(GENO) $(B)/obj/dc_vu1.o $(B)/obj/dc_vu1_native.o $(B)/obj/vu1ref.o
	$(CC) $(CFL) -o $@ tests/vu1/meshrun.c tests/vu1/vmc.c $(GENO) $(B)/obj/dc_vu1.o $(B)/obj/dc_vu1_native.o $(B)/obj/vu1ref.o -lm
mesh: $(B)/meshrun $(B)/meshes/corpus.vmc
	$(B)/meshrun $(B)/meshes/corpus.vmc -g $(B)/meshes/gif.bin > $(B)/meshes/meshrun.txt || { grep -v ^MESH $(B)/meshes/meshrun.txt; exit 1; }
	grep -v ^MESH $(B)/meshes/meshrun.txt
	$(B)/meshrun $(B)/meshes/corpus.vmc -p -g $(B)/meshes/gif_poison.bin > $(B)/meshes/meshrun_poison.txt
	cmp $(B)/meshes/gif.bin $(B)/meshes/gif_poison.bin && echo "prefetch past the last vertex: discarded (GIF identical under poison)"
	$(B)/meshrun $(B)/meshes/corpus.vmc -N -g $(B)/meshes/gif_native.bin > $(B)/meshes/meshrun_native.txt || { grep -v ^MESH $(B)/meshes/meshrun_native.txt; exit 1; }
	grep -v ^MESH $(B)/meshes/meshrun_native.txt
	cmp $(B)/meshes/gif.bin $(B)/meshes/gif_native.bin && echo "native kernels: GIF output bit-identical to the translation"
	$(PY) tests/vu1/gif_raster.py $(B)/meshes/corpus.json $(B)/meshes/gif.bin $(B)/meshes/png

# runtime unit test (VIF/MSCAL/XGKICK/EE window), the full differential run, then a run whose input words are EE
# stores to 0x1100C000+ and whose result memory is read back through the EE window (-E)
test: $(B)/vu1diff $(B)/units.txt $(B)/vu1_rt
	$(B)/vu1_rt
	$(B)/vu1diff $(B)/units.txt $(ARGS) -c $(B)/coverage.txt
	$(B)/vu1diff $(B)/units.txt -E -m RZ -s 2 -r 3 -v 20

# Trace build for one unit: make -f tests/vu1/Makefile trace ONLY=<chunk id>[,<id>...]  -> $(B)/vu1diff_tr
# (translation prints "C <id> <pair> vi..." per pair, vu1diff -t prints "R <pc> vi..." from the reference)
$(B)/tr/stamp: $(B)/chunks.json tools/vu1c.py tools/vu1dec.py tools/vu1flow.py
	@mkdir -p $(B)/tr
	VU1C_TRACE=1 $(PY) tools/vu1c.py --chunks $(B)/chunks.json --out $(B)/tr --files 1 --only $(ONLY) $(if $(ENTRIES),--entries $(ENTRIES))
	touch $@
trace: $(B)/tr/stamp $(B)/obj/dc_vu1.o $(B)/obj/vu1ref.o tests/vu1/vu1diff.c tests/vu1/trace.h
	$(CC) $(CFL) -include tests/vu1/trace.h -o $(B)/vu1diff_tr $(B)/tr/vu1_gen_00.c $(B)/tr/vu1_gen_tab.c tests/vu1/vu1diff.c $(B)/obj/dc_vu1.o $(B)/obj/vu1ref.o -lm
	rm -f $(B)/tr/stamp

.PHONY: mesh all test trace
