# GD-ROM workstream tests. Run from ports/dreamcast:  . ./env.sh && make -f tests/gdrom/Makefile <target>
#  host     host tests: inflate vs zlib (all DCZ1 entries), ADXF over the DC AFS (CRC reference list)
#  bench    KOS test ELF build-gdrom/gdbench.elf + GDI (build-snap disc data, this ELF as 1ST_READ.BIN)
#  runbench boot it in flycast (stock 16 MiB), serial -> build-gdrom/run/serial.txt
#  hostab   reader A/B over a real AFS pair: REF=deflate AFS NEW=its LZ copy (whole/head/partial reads + page re-reads);
#           host_loadcount: drive commands, sectors and reader copies of the game's whole-entry reads of NEW
#  lzenc    the AFS LZ encoder (assets/tools/dclz.c) vs the coldlz.c parsers it must equal, on NEW's streams
#           (LZENC_STRIDE=k: every k-th stream; 1 = all, ~25 min on the laptop)
#  lzbench  KOS ELF build-gdrom/lzbench.elf: SH-4 decode cost DEFLATE vs LZ on a real-stream sample (REF AFS);
#           runlzbench boots it in flycast (EMULATOR timings)
#  P0 + read-ahead test: GDBFLAGS='-DGDB_P0 -DGDB_IDS=3,4198,1,4199,1842,4723,4217,4229,12,4218' (rebuild obj/gdbench.o)
B      = build-gdrom
PLATN  = dc_disc cri_adxf_dc dc_inflate dc_lzs
MEMN   = dc_vmem dc_zram   # dc_vm_* calls of dc_disc / cri_adxf_dc (no dc_vm_init here: no region, plain KOS heap buffers)
SNAP   ?= build-snap/gdi     # disc data source: a gates.sh snapshot, e.g. SNAP=build-snap/b49_gdi
SIM    ?= -DGDB_SIM_KBPS=1200 -DGDB_SIM_SEEK_US=100000
CFL    = -Isrc -Isrc/platform -Wall -O2 $(SIM) $(GDBFLAGS)

host: $(B)/host_inflate $(B)/host_adxf lzafs
	$(B)/host_inflate assets/converted/disc/ONEPS2.AFS
	$(B)/host_adxf assets/converted/disc $(B)/afs_crc_host.txt
$(B)/host_inflate: tests/gdrom/host_inflate.c src/platform/dc_inflate.c src/platform/dc_inflate.h
	@mkdir -p $(B)
	cc -O2 -Wall -Isrc/platform $< src/platform/dc_inflate.c -lz -o $@
# LZ codec ('DCZ3' / 'DCZ4', src/platform/dc_lzs.c): codec self-test, then the ADXF reader over a synthetic AFS (no game data)
lzafs: $(B)/host_lzafs adxfasync
	python3 assets/tools/dczcodec.py
	python3 tests/gdrom/mk_lz_afs.py $(B)/lzafs
	$(B)/host_lzafs $(B)/lzafs
# opens and reads with the header still on its way (the Dreamcast half of the reader, on threads), with controls; ~5 min
adxfasync:
	sh tests/gdrom/adxf_async_host.sh
.PHONY: adxfasync
$(B)/host_lzafs: tests/gdrom/host_lzafs.c src/platform/cri_adxf_dc.c src/platform/dc_inflate.c src/platform/dc_lzs.c src/platform/cri_adxf_dc.h
	@mkdir -p $(B)
	cc -O2 -Wall -Isrc/platform $< src/platform/cri_adxf_dc.c src/platform/dc_inflate.c src/platform/dc_lzs.c -o $@
$(B)/host_adxf: tests/gdrom/host_adxf.c src/platform/cri_adxf_dc.c src/platform/dc_inflate.c src/platform/dc_lzs.c src/platform/cri_adxf_dc.h
	@mkdir -p $(B)
	cc -O2 -Wall -Isrc/platform $< src/platform/cri_adxf_dc.c src/platform/dc_inflate.c src/platform/dc_lzs.c -lz -o $@

$(B)/obj/%.o: src/platform/%.c src/platform/dc_disc.h src/platform/cri_adxf_dc.h src/platform/dc_inflate.h
	@mkdir -p $(B)/obj
	kos-cc $(CFL) -c $< -o $@
$(B)/obj/%.o: src/mem/%.c src/mem/dc_vmem.h src/mem/dc_zram.h
	@mkdir -p $(B)/obj
	kos-cc $(CFL) -Isrc/mem -c $< -o $@
$(B)/obj/gdbench.o: tests/gdrom/gdbench.c src/platform/dc_disc.h src/platform/cri_adxf_dc.h
	@mkdir -p $(B)/obj
	kos-cc $(CFL) -c $< -o $@
$(B)/obj/dc_dma.o: src/dma/dc_dma.c src/dma/dc_dma.h
	@mkdir -p $(B)/obj
	kos-cc $(CFL) -Isrc/dma -c $< -o $@
$(B)/gdbench.elf: $(B)/obj/gdbench.o $(patsubst %,$(B)/obj/%.o,$(PLATN) $(MEMN)) $(B)/obj/dc_dma.o
	kos-cc -o $@ $^
# GDI copy for the bench (first use copies SNAP; SNAP=build-gdrom/lead GDI=build-gdrom/gdi_lead for the lead's disc)
GDI    ?= $(B)/gdi
bench: $(B)/gdbench.elf
	python3 tests/gdrom/patch_gdi.py $< $(SNAP) $(GDI)
runbench: bench
	OUT=$(B)/run WALL=$${WALL:-400} TMO=$${TMO:-450} tools/run_flycast.sh $(GDI)/disc.gdi $${FIELDS:-60000} "GDB: done"
# Reader A/B on real data (REF / NEW: two builds of ONEPS2.AFS, any codecs)
REF ?= build-gdrom/ref/ONEPS2.AFS
NEW ?= build-gdrom/lz/ONEPS2.AFS
hostab: $(B)/host_afs_ab $(B)/host_rf $(B)/afs_equiv $(B)/host_lzs_spans $(B)/host_loadcount
	$(B)/afs_equiv $(NEW) $(REF)
	$(B)/host_lzs_spans $(NEW)
	$(B)/host_afs_ab $(REF) $(NEW) | grep -v '^ADXF:'
	$(B)/host_rf $(NEW) | grep -v '^ADXF:'
	$(B)/host_rf $(NEW) 3 0 | grep -v '^ADXF:'
	$(B)/host_loadcount $(NEW) | grep -v '^ADXF:'
$(B)/host_lzs_spans: tests/gdrom/host_lzs_spans.c src/platform/dc_lzs.c src/platform/dc_lzs.h
	@mkdir -p $(B)
	cc -O2 -Wall -Isrc/platform $< src/platform/dc_lzs.c -o $@
$(B)/afs_equiv: assets/tools/afs_equiv.c src/platform/dc_inflate.c src/platform/dc_lzs.c
	@mkdir -p $(B)
	cc -O2 -Isrc/platform $^ -o $@
$(B)/host_afs_ab: tests/gdrom/host_afs_ab.c src/platform/cri_adxf_dc.c src/platform/dc_inflate.c src/platform/dc_lzs.c src/platform/cri_adxf_dc.h
	@mkdir -p $(B)
	cc -O2 -Wall -Isrc/platform $< src/platform/cri_adxf_dc.c src/platform/dc_inflate.c src/platform/dc_lzs.c -o $@
$(B)/rf_extract.inc: tests/gdrom/rf_extract.py src/platform/cri_adxf_dc.c
	@mkdir -p $(B)
	python3 $^ $@
$(B)/host_rf: tests/gdrom/host_rf.c $(B)/rf_extract.inc src/platform/cri_adxf_dc.c src/platform/dc_inflate.c src/platform/dc_lzs.c
	cc -O2 -Wall -Isrc/platform -I$(B) $< src/platform/cri_adxf_dc.c src/platform/dc_inflate.c src/platform/dc_lzs.c -o $@
$(B)/host_loadcount: tests/gdrom/host_loadcount.c tests/gdrom/count_shim.h src/platform/cri_adxf_dc.c src/platform/dc_inflate.c src/platform/dc_lzs.c
	@mkdir -p $(B)
	cc -O2 -Wall -Isrc/platform -include tests/gdrom/count_shim.h -c src/platform/cri_adxf_dc.c -o $(B)/cri_count.o
	cc -O2 -Wall -Isrc/platform $< $(B)/cri_count.o src/platform/dc_inflate.c src/platform/dc_lzs.c -o $@
LZENC_STRIDE ?= 16
lzenc: $(B)/host_lzenc
	$(B)/host_lzenc $(NEW) $(LZENC_STRIDE)
$(B)/host_lzenc: tests/gdrom/host_lzenc.c assets/tools/dclz.c src/mem/tools/coldlz.c src/platform/dc_lzs.c
	@mkdir -p $(B)
	cc -O2 -Wall -Isrc/platform $< -o $@
# SH-4 decode cost, DEFLATE vs LZ (sample of REF's streams)
$(B)/lzbench.bin: tests/gdrom/mk_lzbench.py $(REF)
	python3 tests/gdrom/mk_lzbench.py $(REF) $@ $${LZB_N:-96}
# LZS_OLD=path/to/older/dc_lzs.c: also times that decoder (renamed dc_lzs_decode_old) in the same run
LZS_OLD ?=
$(B)/obj/lzbench.o: tests/gdrom/lzbench.c $(B)/lzbench.bin src/platform/dc_inflate.h src/platform/dc_lzs.h FORCE
	@mkdir -p $(B)/obj
	kos-cc $(CFL) -DLZB_BIN='"$(B)/lzbench.bin"' $(if $(LZS_OLD),-DLZB_OLD) -c $< -o $@
$(B)/obj/dc_lzs_old.o: $(LZS_OLD) FORCE
	kos-cc $(CFL) -Ddc_lzs_decode=dc_lzs_decode_old -c $(LZS_OLD) -o $@
$(B)/lzbench.elf: $(B)/obj/lzbench.o $(B)/obj/dc_inflate.o $(B)/obj/dc_lzs.o $(if $(LZS_OLD),$(B)/obj/dc_lzs_old.o)
	kos-cc -o $@ $^
FORCE:
lzbench: $(B)/lzbench.elf
runlzbench: lzbench
	OUT=$(B)/run_lzb WALL=$${WALL:-300} TMO=$${TMO:-330} tools/run_flycast.sh $(B)/lzbench.elf $${FIELDS:-36000} "LZB: done"
.PHONY: host lzafs bench runbench hostab lzenc lzbench runlzbench
