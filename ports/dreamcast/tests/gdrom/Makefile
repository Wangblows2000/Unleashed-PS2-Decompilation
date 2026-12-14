# GD-ROM workstream tests. Run from ports/dreamcast:  . ./env.sh && make -f tests/gdrom/Makefile <target>
#  host     host tests: inflate vs zlib (all DCZ1 entries), ADXF over the DC AFS (CRC reference list)
#  bench    KOS test ELF build-gdrom/gdbench.elf + GDI (build-snap disc data, this ELF as 1ST_READ.BIN)
#  runbench boot it in flycast (stock 16 MiB), serial -> build-gdrom/run/serial.txt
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
lzafs: $(B)/host_lzafs
	python3 assets/tools/dczcodec.py
	python3 tests/gdrom/mk_lz_afs.py $(B)/lzafs
	$(B)/host_lzafs $(B)/lzafs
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
.PHONY: host lzafs bench runbench
