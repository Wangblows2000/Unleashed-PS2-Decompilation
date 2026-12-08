# Memory-fit workstream tests. Run from ports/dreamcast:  . ./env.sh && tools/memguard.sh 1200 make -C tests/mem -j2
# Output: build-mem/. Run: OUT=build-mem/run_x tools/run_flycast.sh build-mem/<test>.elf 600 "UNLEASHED-DC: exit"
# vmtest and coldtest need real TLB misses: FLYCAST_FULLMMU=1. coldtest boots from build-mem/coldtest_gdi/disc.gdi.
PORT  := $(abspath ../..)
B     := $(PORT)/build-mem
CFLAGS_T := $(KOS_CFLAGS) -O2 -Wall -I$(PORT)/src -I$(PORT)/src/platform

all: $(B)/covtest_p.elf $(B)/vmtest.elf $(B)/coldtest_gdi/disc.gdi $(B)/coldtest_fatal_gdi/disc.gdi

$(B)/obj/%.o: %.c
	@mkdir -p $(B)/obj
	kos-cc $(CFLAGS_T) -c $< -o $@
$(B)/obj/cov_noheap.o: cov.c
	@mkdir -p $(B)/obj
	kos-cc $(CFLAGS_T) -DCOV_NO_HEAP -c $< -o $@
$(B)/covtest.elf: $(B)/obj/covtest.o $(B)/obj/cov_noheap.o
	kos-cc -o $@ $^ -Wl,--wrap=main
# coverage-patched copy: covf_* functions only
$(B)/covtest_p.elf: $(B)/covtest.elf covpatch.py
	sh-elf-nm -S --defined-only $< | python3 -c "import sys; [print('%s\t%d\tgame:test\t%s' % (p[0], int(p[1], 16), p[3])) for p in (l.split() for l in sys.stdin) if len(p) == 4 and p[2] in 'Tt' and 'covf_' in p[3]]" > $(B)/covtest.funcs.tsv
	python3 covpatch.py $< $(B)/covtest.funcs.tsv $@

$(B)/obj/dc_vmem.o: $(PORT)/src/mem/dc_vmem.c $(PORT)/src/mem/dc_vmem.h
	@mkdir -p $(B)/obj
	kos-cc $(CFLAGS_T) -c $< -o $@
$(B)/vmtest.elf: $(B)/obj/vmtest.o $(B)/obj/dc_vmem.o
	kos-cc -o $@ $^

# disc-backed cold code: coldfuncs.o (function sections) split by coldsplit.py; cf_hot stays resident
$(B)/coldobj/coldfuncs.o: cold/coldfuncs.c
	@mkdir -p $(B)/coldobj
	kos-cc $(CFLAGS_T) -c $< -o $@
$(B)/obj/dc_cold.o: $(PORT)/src/mem/dc_cold.c $(PORT)/src/mem/dc_cold.h $(PORT)/src/mem/dc_vmem.h
	@mkdir -p $(B)/obj
	kos-cc $(CFLAGS_T) -c $< -o $@
$(B)/obj/dc_disc.o: $(PORT)/src/platform/dc_disc.c
	@mkdir -p $(B)/obj
	kos-cc $(CFLAGS_T) -c $< -o $@
$(B)/obj/dc_inflate.o: $(PORT)/src/platform/dc_inflate.c
	@mkdir -p $(B)/obj
	kos-cc $(CFLAGS_T) -c $< -o $@
$(B)/cold.ld: $(B)/coldobj/coldfuncs.o coldsplit.py
	echo cf_hot > $(B)/cold_hot.txt
	: > $(B)/cold_objs.list
	python3 coldsplit.py $(B)/cold_objs.list $(B)/cold_hot.txt $@ --objdir $(B)/coldobj --no-pinned
COLD_OBJS := $(B)/obj/coldtest.o $(B)/coldobj/coldfuncs.o $(B)/obj/dc_cold.o $(B)/obj/dc_vmem.o $(B)/obj/dc_disc.o $(B)/obj/dc_inflate.o
$(B)/coldtest.elf: $(COLD_OBJS) $(B)/cold.ld
	KOS_LDFLAGS="$(subst $(KOS_BASE)/utils/ldscripts/shlelf.xc,$(B)/cold.ld,$(KOS_LDFLAGS))" kos-cc -o $@ $(COLD_OBJS)
$(B)/coldtest_gdi/disc.gdi: $(B)/coldtest.elf
	@mkdir -p $(B)/coldtest_disc
	sh-elf-objcopy -O binary -j .cold $< $(B)/coldtest_disc/COLD.BIN
	sh-elf-objcopy -R .cold $< $(B)/coldtest_nc.elf
	python3 $(PORT)/tools/make_gdi.py $(B)/coldtest_nc.elf $(B)/coldtest_disc $(B)/coldtest_gdi --layout compact

# production fatal path (no hook): must print 'dc_vmem: FATAL' and stop
$(B)/obj/coldtest_fatal.o: coldtest.c
	@mkdir -p $(B)/obj
	kos-cc $(CFLAGS_T) -DCOLDTEST_FATAL -c $< -o $@
COLDF_OBJS := $(B)/obj/coldtest_fatal.o $(filter-out $(B)/obj/coldtest.o,$(COLD_OBJS))
$(B)/coldtest_fatal.elf: $(COLDF_OBJS) $(B)/cold.ld
	KOS_LDFLAGS="$(subst $(KOS_BASE)/utils/ldscripts/shlelf.xc,$(B)/cold.ld,$(KOS_LDFLAGS))" kos-cc -o $@ $(COLDF_OBJS)
$(B)/coldtest_fatal_gdi/disc.gdi: $(B)/coldtest_fatal.elf
	@mkdir -p $(B)/coldtest_fatal_disc
	sh-elf-objcopy -O binary -j .cold $< $(B)/coldtest_fatal_disc/COLD.BIN
	sh-elf-objcopy -R .cold $< $(B)/coldtest_fatal_nc.elf
	python3 $(PORT)/tools/make_gdi.py $(B)/coldtest_fatal_nc.elf $(B)/coldtest_fatal_disc $(B)/coldtest_fatal_gdi --layout compact

.PHONY: all
