# Kernel differential test (flycast): the work tree's assembly kernels against KDIFF_REF's, linked in one ELF, on random
# batches (|w| < FMIN, guard-band exits, fog beyond both clamps, odd stream alignment), and ns per vertex / call of
# both.  tests/vu1/kdiff_<k>.c: nc (dc_sd_nc_*), p2s (vu1n_p2_S2 / S1), sp2 (dc_sd_p2_PIv / Pv / PI / P), ncf (dc_sd_ncf_PI),
# p3s (vu1n_p3kv_S); pf (dc_sd_pf_PIv / Pv against dc_sd_p2_PIv / Pv then vu1n_ta_ivf_s); em (dc_em_k3_I / F against the C loop of dc_vu1_native2.c em_batch, copied in the test); sw (the w test
# inside dc_sd_p2_PIv / Pv against sd_prelit's C w pass, the packet against KDIFF_REF's when every w is inside).  Needs env.sh.
#   make -f tests/vu1/kdiff.mk kdiff [KDIFF_REF=<commit>] [KDIFF=nc\ p2s\ sp2]   -> "KDIFF: ... 0 mismatching"
# Cycle model of a path through a kernel (flycast sh4_cycles.cpp: dual issue, 5 cycles for a block's first 3 memory
# operations): python3 tests/vu1/fcost.py <elf|o> <function> <start offset> [-t taken branch offsets] [-v] [-l]
KDIFF_REF ?= HEAD~1
KDIFF     ?= nc p2s sp2 sw ncf p3s em pf
KD        := build-vu1/kdiff
KDASM     := dc_sd_sh4 dc_vu1_native_sh4
$(KD)/old_%.o: FORCE
	@mkdir -p $(KD)
	git show $(KDIFF_REF):ports/dreamcast/src/platform/$*.c > $(KD)/old_$*.c
	kos-cc -c $(KD)/old_$*.c -o $@ && sh-elf-objcopy --prefix-symbols=_old $@
$(KD)/new_%.o: src/platform/%.c
	@mkdir -p $(KD)
	kos-cc -c $< -o $@
$(KD)/kdiff_%.elf: tests/vu1/kdiff_%.c $(foreach a,$(KDASM),$(KD)/old_$(a).o $(KD)/new_$(a).o)
	kos-cc $(KOS_CFLAGS) -O2 -ffp-contract=off -c $< -o $(KD)/kdiff_$*.o
	kos-cc -o $@ $(KD)/kdiff_$*.o $(foreach a,$(KDASM),$(KD)/old_$(a).o $(KD)/new_$(a).o) -lm
kdiff: $(foreach k,$(KDIFF),$(KD)/kdiff_$(k).elf)
	@for k in $(KDIFF); do OUT=$(KD)/run_$$k WALL=300 TMO=320 tools/run_flycast.sh $(KD)/kdiff_$$k.elf 3000 'KDIFF: done' >/dev/null 2>&1; \
	  grep -a KDIFF $(KD)/run_$$k/serial.txt; done
FORCE:
.PHONY: kdiff FORCE
.SECONDARY:
