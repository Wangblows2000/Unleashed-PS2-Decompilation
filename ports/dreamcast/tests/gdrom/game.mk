# In-game load measurement: links the lead's game objects in build/ (read only) with every platform source
# compiled here (src/*.c, src/platform/*.c), then patches the ELF into a copy of the build-snap GDI.
#   VARIANT=new  current files + -DDC_ADXF_TRACE (per-call ADXF timeline on serial)
#   VARIANT=pio  same, PIO transfers (-DDC_DISC_DMA_DEFAULT=0): isolates async/inflate from transfer mode
#   VARIANT=bounce current files + trace, TLB-mapped destinations through the 32 KiB bounce (no direct P0 DMA)
#   VARIANT=nora  current files + trace, boot read-ahead off (-DADXF_DC_RA_DEFAULT=0)
#   VARIANT=psz   = new + DCZ1 PSDATA.BIN loaded by dc_disc_read_file_z (patched dc_psmem.c from build-gdrom/integ,
#                 its gdi target writes PSDATA.BIN = build-gdrom/chk/psdata_dcz1.bin into its own GDI copy)
#   VARIANT=plain current files, no trace (what the lead's build runs)
#   VARIANT=old  pre-workstream dc_disc/cri_adxf_dc/dc_inflate/dc_rpc_* (build-gdrom/old*, git HEAD) + same prints
# Run from ports/dreamcast:  . ./env.sh && make -f tests/gdrom/game.mk VARIANT=new run
B       = build-gdrom
comma   = ,
VARIANT ?= new
O       = $(B)/g$(VARIANT)
MINE    = dc_disc cri_adxf_dc dc_inflate dc_rpc_cdvd dc_rpc_iop
SRCS    = $(filter-out src/platform/dc_diag_cd.c $(patsubst %,src/platform/%.c,$(MINE)) $(if $(filter psz,$(VARIANT)),src/platform/dc_psmem.c),$(wildcard src/*.c src/platform/*.c))
OBJS    = $(patsubst src/%.c,$(O)/%.o,$(SRCS)) $(patsubst %,$(O)/mine/%.o,$(MINE)) $(if $(filter old,$(VARIANT)),,$(O)/dma/dc_dma.o) $(if $(filter psz,$(VARIANT)),$(O)/integ/dc_psmem.o)
CFL     = $(KOS_CFLAGS) -Isrc -Isrc/platform -Wall $(GAMEFLAGS)
ifeq ($(VARIANT),old)
MYSRC   = $(B)/old
MYSRC_A = $(B)/old_trace
CFL    += -DADXF_DC_ASYNC_API   # src/*.c see the current header: keep their ReadNw calls on the old synchronous one
else
MYSRC   = src/platform
MYSRC_A = src/platform
CFL    += $(if $(filter plain,$(VARIANT)),,-DDC_ADXF_TRACE) $(if $(filter pio,$(VARIANT)),-DDC_DISC_DMA_DEFAULT=0) $(if $(filter bounce,$(VARIANT)),-DDC_DISC_P0_DEFAULT=0) $(if $(filter nora,$(VARIANT)),-DADXF_DC_RA_DEFAULT=0)
endif

$(O)/mine/cri_adxf_dc.o: $(MYSRC_A)/cri_adxf_dc.c
	@mkdir -p $(dir $@)
	kos-cc $(CFL) -c $< -o $@
$(O)/mine/%.o: $(MYSRC)/%.c
	@mkdir -p $(dir $@)
	kos-cc $(CFL) -c $< -o $@
$(O)/integ/%.o: $(B)/integ/src/platform/%.c
	@mkdir -p $(dir $@)
	kos-cc $(CFL) -c $< -o $@
$(O)/dma/%.o: src/dma/%.c
	@mkdir -p $(dir $@)
	kos-cc $(CFL) -Isrc/dma -c $< -o $@
$(O)/%.o: src/%.c
	@mkdir -p $(dir $@)
	kos-cc $(CFL) -c $< -o $@
# One snapshot of the lead's game objects (partial link, wraps applied as in the real link): every variant links
# the same game code, and each variant link reads one file instead of ~25k.  make -f tests/gdrom/game.mk snapshot
WRAPS   = --wrap=func_000D61D0 --wrap=Heap_Alloc --wrap=sqrtf   # = lead Makefile GAME_WRAPS (non-DIAG)
# disc data: copy of the lead's build/gdi matching the snapshot (cp --sparse=always build/gdi/* build-gdrom/lead/)
BASE   ?= $(B)/lead
GGDI    = $(B)/ggdi_$(notdir $(BASE))$(if $(filter psz,$(VARIANT)),_psz)
PSZFILE = $(if $(filter psz,$(VARIANT)),PSDATA.BIN=$(B)/chk/psdata_dcz1.bin)
snapshot:
	cp build/game/syms.ld $(B)/game_syms.ld
	sh-elf-ld -EL -m shlelf -r $(WRAPS) -o $(B)/game_r.o build/obj/vu1/*.o build/obj/vu0/*.o @build/game/objs.list build/game/stubs.o build/game/fnptr.o
# wide indirect-call shims (lead Makefile: build/game/wide_ind.o), generated here from the current table
$(B)/wide_ind.o: src/game/wide_indirect.txt tools/audit/gen_wide_ind.py
	python3 tools/audit/gen_wide_ind.py $< $(B)/wide_ind.c
	kos-cc -c -Os $(B)/wide_ind.c -o $@
$(O)/unleashed.elf: $(OBJS) $(B)/game_r.o $(B)/wide_ind.o
	kos-c++ -o $@ $(OBJS) $(B)/game_r.o $(B)/wide_ind.o $(B)/game_syms.ld $(addprefix -Wl$(comma),$(WRAPS))
gdi: $(O)/unleashed.elf
	python3 tests/gdrom/patch_gdi.py $< $(BASE) $(GGDI) $(PSZFILE)
run: gdi
	RAM32=1 OUT=$(O)/run WALL=$${WALL:-200} TMO=$${TMO:-230} tools/run_flycast.sh $(GGDI)/disc.gdi $${FIELDS:-7200}
objs: $(OBJS)
.PHONY: gdi run snapshot objs
