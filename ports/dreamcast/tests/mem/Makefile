# Memory-fit workstream tests. Run from ports/dreamcast:  . ./env.sh && tools/memguard.sh 1200 make -C tests/mem -j2
# Output: build-mem/. Run: OUT=build-mem/run_x tools/run_flycast.sh build-mem/<test>.elf 600 "UNLEASHED-DC: exit"
# vmtest and coldtest need real TLB misses: FLYCAST_FULLMMU=1. coldtest boots from build-mem/coldtest_gdi/disc.gdi.
PORT  := $(abspath ../..)
B     := $(PORT)/build-mem
CFLAGS_T := $(KOS_CFLAGS) -O2 -Wall -I$(PORT)/src -I$(PORT)/src/platform

all: $(B)/covtest_p.elf $(B)/vmtest.elf $(B)/coldtest_gdi/disc.gdi $(B)/coldtest_z_gdi/disc.gdi $(B)/coldtest_zc1_gdi/disc.gdi $(B)/coldtest_fatal_gdi/disc.gdi $(B)/htoptest.elf $(B)/htoptest_old.elf $(B)/eitest.elf $(B)/eitest_old.elf $(B)/deltatest.elf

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
# file-backed ANON pages: drops, delta drops, FCOLD (deltatest.c includes src/mem/dc_vmem.c)
$(B)/obj/deltatest.o: deltatest.c $(PORT)/src/mem/dc_vmem.c $(PORT)/src/mem/dc_vmem.h $(PORT)/src/mem/dc_zram.h
	@mkdir -p $(B)/obj
	kos-cc $(CFLAGS_T) -I$(PORT)/src/mem -c $< -o $@
$(B)/obj/dc_zram.o: $(PORT)/src/mem/dc_zram.c $(PORT)/src/mem/dc_zram.h
	@mkdir -p $(B)/obj
	kos-cc $(CFLAGS_T) -I$(PORT)/src/mem -c $< -o $@
$(B)/deltatest.elf: $(B)/obj/deltatest.o $(B)/obj/dc_zram.o
	kos-cc -o $@ $^

# disc-backed cold code: coldfuncs.o (function sections) split by coldsplit.py; cf_hot stays resident
$(B)/coldblob.inc: cold/gen_blob.py
	python3 cold/gen_blob.py > $@
$(B)/coldobj/coldfuncs.o: cold/coldfuncs.c $(B)/coldblob.inc
	@mkdir -p $(B)/coldobj
	kos-cc $(CFLAGS_T) -I$(B) -c $< -o $@
# COLD_SRC: the pager under test (default the tree's; the DCC1 reader until src/mem/cold_deflate.patch lands:
# COLD_SRC=$(B)/wip/dc_cold.c, needed by coldtest_z)
COLD_SRC ?= $(PORT)/src/mem/dc_cold.c
$(B)/obj/dc_cold.o: $(COLD_SRC) $(PORT)/src/mem/dc_cold.h $(PORT)/src/mem/dc_vmem.h $(PORT)/src/platform/dc_inflate.h
	@mkdir -p $(B)/obj
	kos-cc $(CFLAGS_T) -I$(PORT)/src/mem -c $< -o $@
$(B)/obj/dc_disc.o: $(PORT)/src/platform/dc_disc.c
	@mkdir -p $(B)/obj
	kos-cc $(CFLAGS_T) -c $< -o $@
$(B)/obj/dc_inflate.o: $(PORT)/src/platform/dc_inflate.c $(PORT)/src/platform/dc_inflate.h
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

# same test, COLD.BIN as DCC1 deflate pages (src/mem/tools/coldpack.py; docs/MEMORY_FIT.md section 12)
$(B)/coldtest_z_gdi/disc.gdi: $(B)/coldtest.elf $(PORT)/src/mem/tools/coldpack.py
	@mkdir -p $(B)/coldtest_z_disc
	python3 $(PORT)/src/mem/tools/coldpack.py $< $(B)/coldtest_z_disc/COLD.BIN
	sh-elf-objcopy -R .cold $< $(B)/coldtest_z_nc.elf
	python3 $(PORT)/tools/make_gdi.py $(B)/coldtest_z_nc.elf $(B)/coldtest_z_disc $(B)/coldtest_z_gdi --layout compact
# DCC1 with 1-sector chained reads (every compressed page = a chain of requests; stresses the overlap path)
$(B)/coldtest_zc1_gdi/disc.gdi: $(B)/coldtest.elf $(PORT)/src/mem/tools/coldpack.py
	@mkdir -p $(B)/coldtest_zc1_disc
	python3 $(PORT)/src/mem/tools/coldpack.py $< $(B)/coldtest_zc1_disc/COLD.BIN --chunk 1
	sh-elf-objcopy -R .cold $< $(B)/coldtest_zc1_nc.elf
	python3 $(PORT)/tools/make_gdi.py $(B)/coldtest_zc1_nc.elf $(B)/coldtest_zc1_disc $(B)/coldtest_zc1_gdi --layout compact
# host round trip of the packer through the port's decoder: python3 tests/mem/test_coldpack.py [GAME_COLD.ELF]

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

# htop guard (src/mem/htop_guard.patch): patched stackguard vs the tree's copy (stock 16 MiB, no FULLMMU needed)
$(B)/sg/src/platform/dc_stackguard.c: $(PORT)/src/platform/dc_stackguard.c $(PORT)/src/mem/htop_guard.patch
	rm -rf $(B)/sg; mkdir -p $(B)/sg/src/platform; cp $< $(B)/sg/src/platform/
	cd $(B)/sg && patch -p1 -s < $(PORT)/src/mem/htop_guard.patch
$(B)/obj/htoptest.o: htoptest.c $(B)/sg/src/platform/dc_stackguard.c
	@mkdir -p $(B)/obj
	kos-cc $(CFLAGS_T) -DSG_SRC='"$(B)/sg/src/platform/dc_stackguard.c"' -c $< -o $@
$(B)/obj/htoptest_old.o: htoptest.c $(PORT)/src/platform/dc_stackguard.c
	@mkdir -p $(B)/obj
	kos-cc $(CFLAGS_T) -DSG_SRC='"$(PORT)/src/platform/dc_stackguard.c"' -c $< -o $@
$(B)/htoptest.elf: $(B)/obj/htoptest.o
	kos-cc -o $@ $^
$(B)/htoptest_old.elf: $(B)/obj/htoptest_old.o
	kos-cc -o $@ $^

.PHONY: all

# DI/EI per-thread EIE (src/mem/ps2_eie_per_thread.patch): patched dc_ps2kernel.c vs the tree's copy (no FULLMMU)
$(B)/ek/src/platform/dc_ps2kernel.c: $(PORT)/src/platform/dc_ps2kernel.c $(PORT)/src/mem/ps2_eie_per_thread.patch
	rm -rf $(B)/ek; mkdir -p $(B)/ek/src/platform; cp $< $(B)/ek/src/platform/
	cd $(B)/ek && patch -p1 -s < $(PORT)/src/mem/ps2_eie_per_thread.patch
$(B)/obj/eitest.o: eitest.c $(B)/ek/src/platform/dc_ps2kernel.c
	@mkdir -p $(B)/obj
	kos-cc $(CFLAGS_T) -DEI_SRC='"$(B)/ek/src/platform/dc_ps2kernel.c"' -c $< -o $@
$(B)/obj/eitest_old.o: eitest.c $(PORT)/src/platform/dc_ps2kernel.c
	@mkdir -p $(B)/obj
	kos-cc $(CFLAGS_T) -DEI_SRC='"$(PORT)/src/platform/dc_ps2kernel.c"' -c $< -o $@
$(B)/eitest.elf: $(B)/obj/eitest.o
	kos-cc -o $@ $^
$(B)/eitest_old.elf: $(B)/obj/eitest_old.o
	kos-cc -o $@ $^

# ANON regions (demand-backed, zero-fill on first touch; src/mem/psmem_anon.patch, docs/MEMORY_FIT.md section 14),
# grain 64 KiB and 1 MiB. VMEM_SRC: the dc_vmem under test (default: the tree's; a private copy: make -C tests/mem
# anon VMEM_SRC=$(B)/wip3/dc_vmem.c). FLYCAST_FULLMMU=1.
VMEM_SRC ?= $(PORT)/src/mem/dc_vmem.c
$(B)/obj/dc_vmem_anon.o: $(VMEM_SRC) $(dir $(VMEM_SRC))dc_vmem.h
	@mkdir -p $(B)/obj
	kos-cc $(CFLAGS_T) -I$(dir $(VMEM_SRC)) -c $< -o $@
$(B)/obj/anontest.o: anontest.c $(dir $(VMEM_SRC))dc_vmem.h
	@mkdir -p $(B)/obj
	kos-cc $(CFLAGS_T) -I$(dir $(VMEM_SRC)) -c $< -o $@
$(B)/obj/anontest_1m.o: anontest.c $(dir $(VMEM_SRC))dc_vmem.h
	@mkdir -p $(B)/obj
	kos-cc $(CFLAGS_T) -I$(dir $(VMEM_SRC)) -DGRAIN_1M -c $< -o $@
$(B)/anontest.elf: $(B)/obj/anontest.o $(B)/obj/dc_vmem_anon.o
	kos-cc -o $@ $^
$(B)/anontest_1m.elf: $(B)/obj/anontest_1m.o $(B)/obj/dc_vmem_anon.o
	kos-cc -o $@ $^
anon: $(B)/anontest.elf $(B)/anontest_1m.elf
.PHONY: anon
# host test of src/mem/dc_heaprel.c (game heap -> ANON frame release; docs/MEMORY_FIT.md section 16.5)
$(B)/heaprel_host: heaprel_host.c $(PORT)/src/mem/dc_heaprel.c $(PORT)/src/mem/dc_vmem.h
	@mkdir -p $(dir $@)
	gcc -O1 -Wall -Wno-deprecated-declarations -o $@ $<
heaprel_host: $(B)/heaprel_host
	$(B)/heaprel_host
.PHONY: heaprel_host
# SH4ZAM memcpy/memset dispatch (src/platform/dc_memfast.c, docs/SH4ZAM_ADOPTION.md P2) against newlib: memfast_eq on
# the SH-4 (Flycast: OUT=build-mem/run_memfast tools/run_flycast.sh build-mem/memfast_eq.elf 30000 "MEMFAST_EQ DONE"),
# memfast_pred on the host. Linked with the game's --wrap pair; libsh4zam.a from the port Makefile.
SHZ_LIB := $(PORT)/build/obj/third_party/libsh4zam.a
$(SHZ_LIB):
	$(MAKE) -C $(PORT) build/obj/third_party/libsh4zam.a
$(B)/obj/dc_memfast.o: $(PORT)/src/platform/dc_memfast.c $(PORT)/src/platform/dc_memfast.h
	@mkdir -p $(B)/obj
	kos-cc $(CFLAGS_T) -isystem $(PORT)/third_party/sh4zam/include -DNDEBUG -fno-builtin -fno-tree-loop-distribute-patterns -c $< -o $@
$(B)/obj/memfast_probe.o: memfast_probe.s
	@mkdir -p $(B)/obj
	kos-cc -c $< -o $@
$(B)/obj/memfast_eq.o: memfast_eq.c $(PORT)/src/platform/dc_memfast.h
	@mkdir -p $(B)/obj
	kos-cc $(CFLAGS_T) -c $< -o $@
$(B)/memfast_eq.elf: $(B)/obj/memfast_eq.o $(B)/obj/memfast_probe.o $(B)/obj/dc_memfast.o $(SHZ_LIB)
	kos-cc -o $@ $^ -Wl,--wrap=memcpy -Wl,--wrap=memset
$(B)/memfast_pred: memfast_pred.c $(PORT)/src/platform/dc_memfast.h
	@mkdir -p $(dir $@)
	cc -O2 -Wall -I$(PORT)/src -o $@ $<
memfast: $(B)/memfast_eq.elf $(B)/memfast_pred
	$(B)/memfast_pred
.PHONY: memfast
