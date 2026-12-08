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

.PHONY: all test trace
