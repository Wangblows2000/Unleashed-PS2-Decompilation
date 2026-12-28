# Memory-fit workstream tests. Run from ports/dreamcast:  . ./env.sh && tools/memguard.sh 1200 make -C tests/mem -j2
# Output: build-mem/. Run: OUT=build-mem/run_x tools/run_flycast.sh build-mem/<test>.elf 600 "UNLEASHED-DC: exit"
# vmtest and coldtest need real TLB misses: FLYCAST_FULLMMU=1. coldtest boots from build-mem/coldtest_gdi/disc.gdi.
PORT  := $(abspath ../..)
B     := $(PORT)/build-mem
CFLAGS_T := $(KOS_CFLAGS) -O2 -Wall -I$(PORT)/src -I$(PORT)/src/platform

# Host tests (no emulator; part of `make test-host`): make -C tests/mem heaprel_host csdmemo_host kosspill_host csdarena_host zram_rt zvram_rt
all: $(B)/covtest_p.elf $(B)/vmtest.elf $(B)/hwtraptest.elf $(B)/coldtest_gdi/disc.gdi $(B)/coldtest_fatal_gdi/disc.gdi $(B)/htoptest.elf $(B)/eitest_old.elf $(B)/deltatest.elf $(B)/vramtest.elf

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

$(B)/obj/dc_vmem.o: $(PORT)/src/mem/dc_vmem.c $(PORT)/src/mem/dc_vmem.h $(PORT)/src/mem/dc_vmpeek.h
	@mkdir -p $(B)/obj
	kos-cc $(CFLAGS_T) -c $< -o $@
# dc_vmem.c stores evicted ANON pages compressed (dc_zram.c): every dc_vmem link needs dc_zram.o
$(B)/obj/dc_zram.o: $(PORT)/src/mem/dc_zram.c $(PORT)/src/mem/dc_zram.h
	@mkdir -p $(B)/obj
	kos-cc $(CFLAGS_T) -I$(PORT)/src/mem -c $< -o $@
$(B)/vmtest.elf: $(B)/obj/vmtest.o $(B)/obj/dc_vmem.o $(B)/obj/dc_zram.o
	kos-cc -o $@ $^
# PS2 hardware register accesses from paged code (dc_mips_rt.c's hook) with the code's UTLB entry gone. RT_SRC: the hook under test
RT_SRC ?= $(PORT)/src/platform/dc_mips_rt.c
$(B)/obj/dc_mips_rt.o: $(RT_SRC) $(PORT)/src/mem/dc_vmem.h
	@mkdir -p $(B)/obj
	kos-cc $(CFLAGS_T) -DDC_RELEASE -ffunction-sections -fdata-sections -c $< -o $@
$(B)/hwtraptest.elf: $(B)/obj/hwtraptest.o $(B)/obj/dc_mips_rt.o $(B)/obj/dc_vmem.o $(B)/obj/dc_zram.o
	kos-cc -o $@ $^ -Wl,--gc-sections
# file-backed ANON pages: drops, delta drops, FCOLD (deltatest.c includes src/mem/dc_vmem.c)
$(B)/obj/deltatest.o: deltatest.c $(PORT)/src/mem/dc_vmem.c $(PORT)/src/mem/dc_vmem.h $(PORT)/src/mem/dc_vmpeek.h $(PORT)/src/mem/dc_zram.h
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
# COLD_SRC: the pager under test (default the tree's; a work-in-progress copy: COLD_SRC=$(B)/wip/dc_cold.c)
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
$(B)/obj/dc_lzp.o: $(PORT)/src/mem/dc_lzp.c $(PORT)/src/mem/dc_lzp.h
	@mkdir -p $(B)/obj
	kos-cc $(CFLAGS_T) -c $< -o $@
$(B)/cold.ld: $(B)/coldobj/coldfuncs.o coldsplit.py
	echo cf_hot > $(B)/cold_hot.txt
	: > $(B)/cold_objs.list
	python3 coldsplit.py $(B)/cold_objs.list $(B)/cold_hot.txt $@ --objdir $(B)/coldobj --no-pinned
COLD_OBJS := $(B)/obj/coldtest.o $(B)/coldobj/coldfuncs.o $(B)/obj/dc_cold.o $(B)/obj/dc_vmem.o $(B)/obj/dc_zram.o $(B)/obj/dc_disc.o $(B)/obj/dc_inflate.o $(B)/obj/dc_lzp.o
$(B)/coldtest.elf: $(COLD_OBJS) $(B)/cold.ld
	KOS_LDFLAGS="$(subst $(KOS_BASE)/utils/ldscripts/shlelf.xc,$(B)/cold.ld,$(KOS_LDFLAGS))" kos-cc -o $@ $(COLD_OBJS)
$(B)/coldlz: $(PORT)/src/mem/tools/coldlz.c $(PORT)/src/mem/dc_lzp.c $(PORT)/src/mem/dc_lzp.h
	cc -O2 -Wall -o $@ $<
# coldtest pages from CLZ1 (the game's COLD.BIN format) with COLDSUM.BIN (page-ins by 4 KiB parts); coldtest_fatal keeps the plain image (the plain reader path)
$(B)/coldtest_gdi/disc.gdi: $(B)/coldtest.elf $(B)/coldlz
	@mkdir -p $(B)/coldtest_disc
	sh-elf-objcopy -O binary -j .cold $< $(B)/coldtest_disc/COLD.BIN
	python3 $(PORT)/tools/coldsum.py $(B)/coldtest_disc/COLD.BIN $(B)/coldtest_disc/COLDSUM.BIN
	$(B)/coldlz $(B)/coldtest_disc/COLD.BIN $(B)/coldtest_disc/COLD.BIN
	sh-elf-objcopy -R .cold $< $(B)/coldtest_nc.elf
	python3 $(PORT)/tools/make_gdi.py $(B)/coldtest_nc.elf $(B)/coldtest_disc $(B)/coldtest_gdi --layout compact

# host test of the COLD.BIN writer helpers (temperature, .cold extraction): python3 tests/mem/test_coldpack.py [GAME_COLD.ELF]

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

# htop guard of the tree's src/platform/dc_stackguard.c (the htop_guard patch is integrated; stock 16 MiB, no FULLMMU)
$(B)/obj/htoptest.o: htoptest.c $(PORT)/src/platform/dc_stackguard.c
	@mkdir -p $(B)/obj
	kos-cc $(CFLAGS_T) -DSG_SRC='"$(PORT)/src/platform/dc_stackguard.c"' -c $< -o $@
$(B)/htoptest.elf: $(B)/obj/htoptest.o
	kos-cc -o $@ $^

.PHONY: all

# DI/EI per-thread EIE of the tree's dc_ps2kernel.c (ps2_eie_per_thread.patch is integrated; no FULLMMU). Does not
# link until eitest.c stubs dc_ee_run_k, dc_ee_run_di, dc_ps2k_pending, dc_ps2k_thread_poll.
$(B)/obj/eitest_old.o: eitest.c $(PORT)/src/platform/dc_ps2kernel.c
	@mkdir -p $(B)/obj
	kos-cc $(CFLAGS_T) -DEI_SRC='"$(PORT)/src/platform/dc_ps2kernel.c"' -c $< -o $@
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
$(B)/anontest.elf: $(B)/obj/anontest.o $(B)/obj/dc_vmem_anon.o $(B)/obj/dc_zram.o
	kos-cc -o $@ $^
$(B)/anontest_1m.elf: $(B)/obj/anontest_1m.o $(B)/obj/dc_vmem_anon.o $(B)/obj/dc_zram.o
	kos-cc -o $@ $^
anon: $(B)/anontest.elf $(B)/anontest_1m.elf
.PHONY: anon
# host test of src/mem/dc_heaprel.c (game heap -> ANON frame release; docs/MEMORY_FIT.md section 16.5)
$(B)/heaprel_host: heaprel_host.c $(PORT)/src/mem/dc_heaprel.c $(PORT)/src/mem/dc_vmem.h
	@mkdir -p $(dir $@)
	gcc -O1 -Wall -Wno-deprecated-declarations -o $@ $<
heaprel_host: $(B)/heaprel_host
	$(B)/heaprel_host
# host proof of src/mem/dc_heapshadow.c: the free-list shadow allocator against the original decomp units, same op
# streams on the same addresses (returns, image at checkpoints, final image byte for byte). Freestanding i386 (the
# decomp structs need 32-bit pointers; no 32-bit libc needed). TRACE=<HEAPLOG=1 serial> adds that run's trace.
HS_DEC   := $(PORT)/../../src/gameplay
HS_UNITS := t116_func_000D5BE0 t116_func_000D59A0 s22_func_000D57A0 s22_func_000D56E0 s5_func_000D5860 s5_func_000D5900 \
            s58_func_000D5E20 s58_func_000D5F50 s5_func_000D55A0
HS_CF    := -m32 -ffreestanding -fno-pie -fno-stack-protector -fno-builtin -O1
$(B)/heapshadow_%: heapshadow/hs.c heapshadow/rt.c $(PORT)/src/mem/dc_heapshadow.c $(HS_UNITS:%=$(HS_DEC)/%.cpp)
	@mkdir -p $(B)/hs_$*
	for u in $(HS_UNITS); do g++ $(HS_CF) -fno-exceptions -fno-rtti -fno-strict-aliasing -w -I$(PORT)/../../include \
	    -c $(HS_DEC)/$$u.cpp -o $(B)/hs_$*/$$u.o || exit 1; done
	gcc $(HS_CF) -Wall -c heapshadow/hs.c -o $(B)/hs_$*/hs.o
	gcc $(HS_CF) -Wall -c heapshadow/rt.c -o $(B)/hs_$*/rt.o
	gcc $(HS_CF) -Wall -DHS_HOST -DHS_N=$*u -c $(PORT)/src/mem/dc_heapshadow.c -o $(B)/hs_$*/shadow.o
	gcc -m32 -nostdlib -static -no-pie $(B)/hs_$*/*.o -o $@
# host proof of src/mem/dc_csdarena.c: CSD blocks bound for TEMP in the never-paged arena (routing, headers, overlap,
# fallback when full, TEMP layouts reset it, everything back at the end) through the decomp heap units and
# dc_heapshadow.c's wraps, as in the game; plus the carve / mapping failure variants (all original)
$(B)/csdarena_host: csdarena/ca.c heapshadow/rt.c $(PORT)/src/mem/dc_csdarena.c $(PORT)/src/mem/dc_heapshadow.c $(HS_UNITS:%=$(HS_DEC)/%.cpp)
	@mkdir -p $(B)/ca
	for u in $(HS_UNITS); do g++ $(HS_CF) -fno-exceptions -fno-rtti -fno-strict-aliasing -w -I$(PORT)/../../include \
	    -c $(HS_DEC)/$$u.cpp -o $(B)/ca/$$u.o || exit 1; done
	gcc $(HS_CF) -Wall -c csdarena/ca.c -o $(B)/ca/ca.o
	gcc $(HS_CF) -Wall -c heapshadow/rt.c -o $(B)/ca/rt.o
	gcc $(HS_CF) -Wall -DHS_HOST -c $(PORT)/src/mem/dc_heapshadow.c -o $(B)/ca/shadow.o
	gcc $(HS_CF) -Wall -DCA_HOST -c $(PORT)/src/mem/dc_csdarena.c -o $(B)/ca/arena.o
	gcc -m32 -nostdlib -static -no-pie $(B)/ca/*.o -o $@
csdarena_host: $(B)/csdarena_host
	for s in 1 2 3; do $(B)/csdarena_host -$$s 400000 || exit 1; done
	$(B)/csdarena_host -4 100000 carvefail
	$(B)/csdarena_host -5 100000 mapfail
.PHONY: csdarena_host
heapshadow_host: $(B)/heapshadow_1024 $(B)/heapshadow_48
	for s in 1 2 3; do $(B)/heapshadow_1024 -$$s 2000000 || exit 1; done
	$(B)/heapshadow_48 -7 1000000
	$(if $(TRACE),python3 heapshadow/mktrace.py $(TRACE) $(B)/hs_trace.ops && $(B)/heapshadow_1024 $(B)/hs_trace.ops && $(B)/heapshadow_48 $(B)/hs_trace.ops)
.PHONY: heapshadow_host
# host test of src/mem/dc_csdmemo.c (CSD find-by-name memo == direct search over every lookup; frees, layouts)
$(B)/csdmemo_host: csdmemo_host.c $(PORT)/src/mem/dc_csdmemo.c $(PORT)/src/mem/dc_csdarena.h
	@mkdir -p $(dir $@)
	gcc -O1 -Wall -no-pie -o $@ $<
	gcc -O1 -Wall -no-pie -DDC_DIAG=1 -o $@_diag $<
csdmemo_host: $(B)/csdmemo_host
	$(B)/csdmemo_host
	$(B)/csdmemo_host_diag
	sh csdmemo_neg.sh $(B)
.PHONY: csdmemo_host
# host test of src/mem/dc_kosspill.c (KOS heap spill arenas carved from the ANON pool: contents, alignment, overlap,
# every arena back at the end)
$(B)/kosspill_host: kosspill_host.c $(PORT)/src/mem/dc_kosspill.c
	@mkdir -p $(dir $@)
	gcc -O1 -Wall -no-pie -o $@ $<
kosspill_host: $(B)/kosspill_host
	$(B)/kosspill_host
.PHONY: kosspill_host
# host round trip of the ANON compressed store codec (src/mem/dc_zram.c built for x86; synthetic pages)
$(B)/zram_rt: zram_rt.c $(PORT)/src/mem/dc_zram.c $(PORT)/src/mem/dc_zram.h
	@mkdir -p $(dir $@)
	cc -O2 -DDC_ZR_TEST -I$(PORT)/src zram_rt.c $(PORT)/src/mem/dc_zram.c -o $@
zram_rt: $(B)/zram_rt
	$(B)/zram_rt
# host: the store's VRAM zframes (src/mem/dc_zvram.c + the dc_zram.c block store; docs/MEMORY_FIT.md section 20)
$(B)/zvram_rt: zvram_rt.c $(PORT)/src/mem/dc_zram.c $(PORT)/src/mem/dc_zram.h $(PORT)/src/mem/dc_zvram.c $(PORT)/src/mem/dc_zvram.h
	@mkdir -p $(dir $@)
	cc -O2 -Wall -DDC_ZR_TEST -DDC_ZV_HOST -I$(PORT)/src zvram_rt.c $(PORT)/src/mem/dc_zram.c $(PORT)/src/mem/dc_zvram.c -o $@
zvram_rt: $(B)/zvram_rt
	$(B)/zvram_rt
.PHONY: heaprel_host zram_rt zvram_rt
# target: VRAM copies, their fault checks (faults put in) and the store-queue / DMA rules; run with vramtest.pad
VT_SRC := vramtest.c $(PORT)/src/mem/dc_zvram.c $(PORT)/src/mem/dc_zram.c $(PORT)/src/mem/dc_pvrmem.c $(PORT)/src/dma/dc_dma.c $(PORT)/src/platform/dc_sqmmu.c
$(B)/vramtest.elf: $(VT_SRC) $(wildcard $(PORT)/src/mem/*.h) $(PORT)/src/dma/dc_dma.h $(PORT)/src/platform/dc_hwwatch.h
	@mkdir -p $(B)
	kos-cc $(CFLAGS_T) -I$(PORT)/src/mem $(VT_SRC) -Wl,--wrap=mmu_set_sq_addr -o $@
# host: hit rate of the dc_vm_peek memo, old direct-mapped form against the 4-way sets (src/mem/dc_vmem.c xm)
$(B)/peekmemo_host: peekmemo_host.c
	@mkdir -p $(dir $@)
	cc -O2 -Wall -Werror peekmemo_host.c -o $@
peekmemo_host: $(B)/peekmemo_host
	$(B)/peekmemo_host
.PHONY: peekmemo_host
# host: want sets and line pool of the dc_vm_peek snapshots (src/mem/dc_vmpeek.h) against an exact model
$(B)/peekwant_host: peekwant_host.c $(PORT)/src/mem/dc_vmpeek.h
	@mkdir -p $(dir $@)
	cc -O2 -Wall -Werror -I$(PORT)/src/mem peekwant_host.c -o $@
peekwant_host: $(B)/peekwant_host
	$(B)/peekwant_host
.PHONY: peekwant_host
# host: dc_vmem.c now_ms without the 64-bit division (src/mem/dc_nowms.h) == the 64-bit form
$(B)/nowms_host: nowms_host.c $(PORT)/src/mem/dc_nowms.h
	@mkdir -p $(dir $@)
	cc -O2 -Wall -Werror -I$(PORT)/src nowms_host.c -o $@
nowms_host: $(B)/nowms_host
	$(B)/nowms_host
.PHONY: nowms_host
# host: dc_cold.c's page checksum (src/mem/dc_coldsum.h) against the COLDSUM.BIN writer tools/coldsum.py
$(B)/coldsum_host: coldsum_host.c $(PORT)/src/mem/dc_coldsum.h
	@mkdir -p $(dir $@)
	cc -O2 -Wall -Werror -I$(PORT)/src coldsum_host.c -o $@
coldsum_host: $(B)/coldsum_host
	$(B)/coldsum_host $(B)/coldsum.img $(B)/coldsum.c.bin
	python3 $(PORT)/tools/coldsum.py $(B)/coldsum.img $(B)/coldsum.py.bin
	cmp $(B)/coldsum.c.bin $(B)/coldsum.py.bin && echo "coldsum_host: sum_part == tools/coldsum.py on 96 pages: ok"
	@rm -f $(B)/coldsum.img
.PHONY: coldsum_host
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

# Matrix4_Multiply in SH-4 assembly (src/platform/dc_mat4.c) against its C form: mat4_eq on the SH-4 (Flycast:
# OUT=build-mem/run_mat4 tools/run_flycast.sh build-mem/mat4_eq.elf 3000 "MAT4_EQ DONE").
$(B)/mat4_eq.elf: mat4_eq.c ../asm_c/mat4_ref.c memfast_probe.s $(PORT)/src/platform/dc_mat4.c
	@mkdir -p $(B)
	kos-cc $(CFLAGS_T) -o $@ mat4_eq.c memfast_probe.s $(PORT)/src/platform/dc_mat4.c
mat4_eq: $(B)/mat4_eq.elf
.PHONY: mat4_eq

# strcmp (src/platform/dc_strfast.c, the link's only strcmp): strfast_eq on the SH-4 against a byte-loop reference
# (Flycast: OUT=build-mem/run_strfast tools/run_flycast.sh build-mem/strfast_eq.elf 3000 "STRFAST_EQ DONE"),
# strfast_host on the host (the algorithm in C, strings against PROT_NONE guard pages).
$(B)/obj/dc_strfast.o: $(PORT)/src/platform/dc_strfast.c
	@mkdir -p $(B)/obj
	kos-cc $(CFLAGS_T) -c $< -o $@
$(B)/obj/strfast_eq.o: strfast_eq.c
	@mkdir -p $(B)/obj
	kos-cc $(CFLAGS_T) -fno-builtin -c $< -o $@
$(B)/strfast_eq.elf: $(B)/obj/strfast_eq.o $(B)/obj/dc_strfast.o
	kos-cc -o $@ $^
$(B)/strfast_host: strfast_host.c
	@mkdir -p $(dir $@)
	cc -O2 -Wall -o $@ $<
strfast: $(B)/strfast_eq.elf $(B)/strfast_host
	$(B)/strfast_host
.PHONY: strfast
