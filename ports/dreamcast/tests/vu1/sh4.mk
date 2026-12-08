# SH-4 (KOS) build of the VU1 chunks + on-target benchmark/check ELFs. Outputs only under $(B)/sh4.
#   . ./env.sh && tools/memguard.sh 3000 make -f tests/vu1/sh4.mk -j2          (needs $(B)/gen from tests/vu1/Makefile)
#   OUT=$(B)/run_O2 RAM32=1 WALL=300 TMO=330 tools/run_flycast.sh $(B)/sh4/vu1bench_O2.elf 100000
#   python3 tests/vu1/bench_report.py $(B)/run_O2/serial.txt [$(B)/run_Os/serial.txt]
# Variants (object dir = name; translation from $(B)/gen = vu1c defaults (tests/vu1/Makefile), $(B)/gen_<t> = vu1c flags):
#   O2  game default: scalar chains, -O2 -ffp-contract=off (Makefile patch)   Os  same, -Os
#   fm  scalar, -O2 (gcc contracts a*b+c into FMAC)                            f   --ftrv, -O2
#   xe  --ftrv --acc-cfg --ftrv-ext, -O2                                       x   xe + --ftrv-cache, -O2
#   hd  $(B)/head/gen: committed tools/vu1c.py (git HEAD, lead build b5 translation), -O2
# REPS = timed runs per case (minimum reported).
B     ?= build-vu1
S     := $(B)/sh4
REPS  ?= 5
GEN   := $(foreach i,00 01 02 03 04 05 06 07,vu1_gen_$(i)) vu1_gen_tab
SCFL  = $(KOS_CFLAGS) -g0 -DDC_VU1_NO_TRACE -Isrc/platform -Itests/vu1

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
$(S)/$(1)/%.o: $(B)/$(G_$(1))/%.c src/platform/dc_vu1_rt.h src/platform/dc_vu1.h
	@mkdir -p $$(dir $$@)
	kos-cc $$(SCFL) $(C_$(1)) -c $$< -o $$@
endef
$(foreach v,$(VARS),$(eval $(call OBJV,$(v))))
$(S)/dc_vu1.o: src/platform/dc_vu1.c src/platform/dc_vu1.h src/platform/dc_vumem.h
	@mkdir -p $(S)
	kos-cc $(SCFL) -O2 -c $< -o $@
$(S)/vu1bench.o: tests/vu1/vu1bench.c tests/vu1/vu1bench.h src/platform/dc_vu1.h
	@mkdir -p $(S)
	kos-cc $(SCFL) -O2 -DREPS=$(REPS) -c $< -o $@
$(S)/blob.o: $(B)/bench.bin
	@mkdir -p $(S)
	printf '\t.section .rodata\n\t.balign 32\n\t.global _vub_blob, _vub_blob_end\n_vub_blob:\n\t.incbin "%s"\n_vub_blob_end:\n' $< > $(S)/blob.S
	kos-cc -c $(S)/blob.S -o $@

$(S)/vu1bench_%.elf: $(S)/vu1bench.o $(S)/dc_vu1.o $(S)/blob.o $(foreach g,$(GEN),$(S)/%/$(g).o)
	kos-cc -o $@ $(filter %.o,$^) -lm

.PHONY: all
.SECONDARY:
