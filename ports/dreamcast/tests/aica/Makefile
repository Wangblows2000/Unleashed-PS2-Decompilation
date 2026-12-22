# AICA audio workstream tests. Run from ports/dreamcast:  . ./env.sh && make -C tests/aica -j2
# Output only in build-aica/. Game data (SE banks, SNDFI.IRX) is read from the local extraction / disc copy.
P := ../..
B := $(P)/build-aica
GAME ?= $(HOME)/Desktop/game
X := $(P)/assets/extracted/oneps2/unpacked
IRX := $(GAME)/PS2ROOT/MODULES/SNDFI.IRX
CF := $(KOS_CFLAGS) -I$(P)/src -Wall -O2 -fno-strict-aliasing
AICA_SRC := iop_env iop_libsd vag_adpcm aica_sd sndf sebank
AICA_OBJ := $(addprefix $(B)/obj/,$(addsuffix .o,$(AICA_SRC))) $(B)/obj/sndfi_gen.o $(B)/obj/anon_none.o

all: $(B)/test_sndf.elf $(B)/test_sndf_conv.elf $(B)/test_sndf_chk.elf $(B)/test_ast.elf $(B)/test_ast_odd.elf $(B)/test_adxt.elf $(B)/test_movie.elf

$(B)/obj/%.o: $(P)/src/aica/%.c $(wildcard $(P)/src/aica/*.h)
	@mkdir -p $(B)/obj
	kos-cc $(CF) -c $< -o $@
$(B)/sndfi_gen.c: $(IRX) $(P)/src/aica/tools/irx2c.py
	python3 $(P)/src/aica/tools/irx2c.py $(IRX) $@ sndfi
$(B)/obj/sndfi_gen.o: $(B)/sndfi_gen.c $(P)/src/aica/iop_rt.h
	@mkdir -p $(B)/obj
	kos-cc $(CF) -I$(P)/src/aica -w -c $< -o $@
BANKS := bank_obj_cmn=se_obj_cmn.dat bank_obj_cmn_sonic=se_obj_cmn_sonic.dat bank_system_menu=se_system_menu.dat
$(B)/banks.S: Makefile mkbanks.py
	@mkdir -p $(B)
	python3 mkbanks.py $@ $(X) $(BANKS)
$(B)/obj/banks.o: $(B)/banks.S
	kos-cc -c $< -o $@
# the same banks after build-time conversion (src/aica/tools/vag2aica.c, beam K=16)
$(B)/host/vag2aica: $(P)/src/aica/tools/vag2aica.c $(P)/src/aica/vag_adpcm.c $(P)/src/aica/vag_adpcm.h
	@mkdir -p $(B)/host
	gcc -O2 -Wall -DAADPCM_BEAM -I$(P)/src/aica $(P)/src/aica/tools/vag2aica.c $(P)/src/aica/vag_adpcm.c -lm -o $@
$(B)/conv/stamp: $(B)/banks.S $(B)/host/vag2aica
	@mkdir -p $(B)/conv
	for f in $$(sed -n 's/.incbin "\(.*\)"/\1/p' $(B)/banks.S); do $(B)/host/vag2aica -k 16 $$f $(B)/conv/$$(basename $$f) || exit 1; done
	touch $@
$(B)/banks_conv.S: $(B)/conv/stamp mkbanks.py
	python3 mkbanks.py $@ $(B)/conv $(BANKS)
$(B)/obj/banks_conv.o: $(B)/banks_conv.S
	kos-cc -c $< -o $@
$(B)/test_sndf_conv.elf: $(B)/obj/test_sndf.o $(B)/obj/banks_conv.o $(B)/obj/dc_dma.o $(AICA_OBJ)
	kos-cc -o $@ $^ -lm
# irx2c --check: the same driver with every load of an image global kept in a C variable (irx2c gcache) compared
# with the image word; an IRX2C-GMISS serial line means the variable diverged from the original memory (expected: none)
$(B)/sndfi_gen_chk.c: $(IRX) $(P)/src/aica/tools/irx2c.py
	python3 $(P)/src/aica/tools/irx2c.py $(IRX) $@ sndfi --check
$(B)/obj/sndfi_gen_chk.o: $(B)/sndfi_gen_chk.c $(P)/src/aica/iop_rt.h
	@mkdir -p $(B)/obj
	kos-cc $(CF) -I$(P)/src/aica -w -c $< -o $@
# and iop_env.c compares the whole status block with its shadow after every copy (IRX2C-DMISS: a store without a mark)
$(B)/obj/iop_env_chk.o: $(P)/src/aica/iop_env.c $(P)/src/aica/iop_rt.h
	@mkdir -p $(B)/obj
	kos-cc $(CF) -DIOP_DM_CHECK -I$(P)/src/aica -c $< -o $@
$(B)/test_sndf_chk.elf: $(B)/obj/test_sndf.o $(B)/obj/banks_conv.o $(B)/obj/dc_dma.o $(filter-out %/sndfi_gen.o %/iop_env.o,$(AICA_OBJ)) $(B)/obj/iop_env_chk.o $(B)/obj/sndfi_gen_chk.o
	kos-cc -o $@ $^ -lm
$(B)/obj/test_sndf.o: test_sndf.c
	kos-cc $(CF) -c $< -o $@
$(B)/obj/anon_none.o: anon_none.c
	@mkdir -p $(B)/obj
	kos-cc $(CF) -c $< -o $@
$(B)/test_sndf.elf: $(B)/obj/test_sndf.o $(B)/obj/banks.o $(AICA_OBJ)
	kos-cc -o $@ $^ -lm
.PHONY: all
# AST stream test: MENU.ADX -> vgmstream WAV -> adx2aica (test loop 96000..288000) -> embedded AST1
VGM ?= $(HOME)/src/vgmstream/build/cli/vgmstream-cli
$(B)/host/adx2aica: $(P)/src/aica/tools/adx2aica.c $(P)/src/aica/vag_adpcm.c $(P)/src/aica/aica_ast.h
	@mkdir -p $(B)/host
	gcc -O2 -Wall -I$(P)/src/aica $(P)/src/aica/tools/adx2aica.c $(P)/src/aica/vag_adpcm.c -lm -o $@
$(B)/adx/menu.wav: $(GAME)/PS2ROOT/ADX/SYS/MENU.ADX
	@mkdir -p $(B)/adx
	$(VGM) -i -o $@ $<
$(B)/adx/menu_t.ast: $(B)/adx/menu.wav $(B)/host/adx2aica
	$(B)/host/adx2aica $< $@ 96000 288000
$(B)/adx/menu_head.adx: $(GAME)/PS2ROOT/ADX/SYS/MENU.ADX
	@mkdir -p $(B)/adx
	head -c 262144 $< > $@
$(B)/ast.S: $(B)/adx/menu_t.ast $(B)/adx/menu_head.adx
	printf '.section .rodata\n.balign 32\n.global _ast_menu\n_ast_menu:\n.incbin "%s"\n.global _ast_menu_end\n_ast_menu_end:\n.balign 32\n.global _adx_head\n_adx_head:\n.incbin "%s"\n.global _adx_head_end\n_adx_head_end:\n' $(abspath $<) $(abspath $(B)/adx/menu_head.adx) > $@
# runtime ADX decode (the replaced path), decoder only: measured by test_ast as the "before" SH-4 cost
$(B)/obj/dc_adx_dec.o: $(P)/src/platform/dc_adx.c $(P)/src/platform/dc_adx.h
	kos-cc $(CF) -U_arch_dreamcast -I$(P)/src/platform -c $< -o $@
$(B)/obj/ast.o: $(B)/ast.S
	kos-cc -c $< -o $@
$(B)/obj/dc_dma.o: $(P)/src/dma/dc_dma.c $(P)/src/dma/dc_dma.h
	@mkdir -p $(B)/obj
	kos-cc $(CF) -I$(P)/src/dma -c $< -o $@
$(B)/obj/test_ast.o: test_ast.c $(P)/src/aica/aica_ast.h
	kos-cc $(CF) -c $< -o $@
$(B)/test_ast.elf: $(B)/obj/test_ast.o $(B)/obj/ast.o $(B)/obj/aica_ast.o $(B)/obj/dc_dma.o $(B)/obj/dc_adx_dec.o $(AICA_OBJ)
	kos-cc -o $@ $^ -lm
# odd loop length (191999 samples): exercises the nibble-shifted continuation after each loop
$(B)/adx/menu_o.ast: $(B)/adx/menu.wav $(B)/host/adx2aica
	$(B)/host/adx2aica $< $@ 96001 288000
$(B)/ast_odd.S: $(B)/adx/menu_o.ast $(B)/adx/menu_head.adx
	printf '.section .rodata\n.balign 32\n.global _ast_menu\n_ast_menu:\n.incbin "%s"\n.global _ast_menu_end\n_ast_menu_end:\n.balign 32\n.global _adx_head\n_adx_head:\n.incbin "%s"\n.global _adx_head_end\n_adx_head_end:\n' $(abspath $<) $(abspath $(B)/adx/menu_head.adx) > $@
$(B)/obj/ast_odd.o: $(B)/ast_odd.S
	kos-cc -c $< -o $@
$(B)/test_ast_odd.elf: $(B)/obj/test_ast.o $(B)/obj/ast_odd.o $(B)/obj/aica_ast.o $(B)/obj/dc_dma.o $(B)/obj/dc_adx_dec.o $(AICA_OBJ)
	kos-cc -o $@ $^ -lm
# ADXT/AIXP shim test (src/aica/cri_adxt_dc.c): looping ADX (menu_t.ast), non-looping ADX (first 2.5 s of MENU),
# 3-channel AIX (first 8 s of STG_S/PTR.AIX, layers 2+1, test loop 2 s..6 s), original ADX bytes (fallback path)
WAVCUT = python3 -c "import wave,sys; r=wave.open(sys.argv[1]); w=wave.open(sys.argv[2],'wb'); w.setparams(r.getparams()); w.writeframes(r.readframes(int(sys.argv[3])))"
$(B)/adx/menu_n.ast: $(B)/adx/menu.wav $(B)/host/adx2aica
	$(WAVCUT) $< $(B)/adx/menu_n.wav 120000
	$(B)/host/adx2aica $(B)/adx/menu_n.wav $@
.INTERMEDIATE: $(B)/adx/ptr_full.wav   # 37 MB full decode: deleted by make after use
$(B)/adx/ptr_full.wav: $(GAME)/PS2ROOT/ADX/STG_S/PTR.AIX
	@mkdir -p $(B)/adx
	$(VGM) -i -o $@ $<
$(B)/adx/aix_t.ast: $(B)/adx/ptr_full.wav $(B)/host/adx2aica
	$(WAVCUT) $< $(B)/adx/ptr8.wav 384000
	$(B)/host/adx2aica -l 2,1 $(B)/adx/ptr8.wav $@ 96000 288000
$(B)/adxt.S: $(B)/adx/menu_t.ast $(B)/adx/menu_n.ast $(B)/adx/aix_t.ast $(B)/adx/menu_head.adx
	printf '.section .rodata\n' > $@
	for x in ast_menu:menu_t.ast ast_voice:menu_n.ast ast_aix:aix_t.ast adx_raw:menu_head.adx; do n=$${x%%:*}; f=$${x#*:}; \
	  printf '.balign 32\n.global _%s\n_%s:\n.incbin "%s"\n.global _%s_end\n_%s_end:\n' $$n $$n $(abspath $(B)/adx)/$$f $$n $$n >> $@; done
$(B)/obj/adxt.o: $(B)/adxt.S
	kos-cc -c $< -o $@
$(B)/obj/test_adxt.o: test_adxt.c $(P)/src/aica/aica_ast.h
	kos-cc $(CF) -c $< -o $@
$(B)/test_adxt.elf: $(B)/obj/test_adxt.o $(B)/obj/adxt.o $(B)/obj/cri_adxt_dc.o $(B)/obj/aica_ast.o $(B)/obj/dc_dma.o $(AICA_OBJ)
	kos-cc -o $@ $^ -lm
# Movie audio (src/aica/aica_movie.c): every SFD's audio track converted like the shipped build does it
# (aica_convert.py --only mov, 22,050 Hz one-shot AST1) into $(B)/disc/PS2_MOV; MOVIE selects the track embedded in
# test_movie.elf. Run: OUT=build-aica/run_movie WALL=600 TMO=700 tools/run_flycast.sh build-aica/test_movie.elf 12000
#   then python3 tests/aica/analyze_movie.py build-aica/run_movie build-aica/disc/PS2_MOV/$(MOVIE).AST
MOVIE ?= MOVIE1/M1_01
$(B)/mconv/aica_movies.csv: $(P)/src/aica/tools/aica_convert.py $(B)/host/adx2aica
	python3 $(P)/src/aica/tools/aica_convert.py $(GAME) $(P)/assets $(B)/mconv --only mov --jobs 2 --tools $(B)/host --disc $(B)/disc
$(B)/disc/PS2_MOV/$(MOVIE).AST: $(B)/mconv/aica_movies.csv
$(B)/movie.S: $(B)/disc/PS2_MOV/$(MOVIE).AST
	printf '.section .rodata\n.balign 32\n.global _mv_ast\n_mv_ast:\n.incbin "%s"\n.global _mv_ast_end\n_mv_ast_end:\n' $(abspath $<) > $@
$(B)/obj/movie.o: $(B)/movie.S
	kos-cc -c $< -o $@
$(B)/obj/test_movie.o: test_movie.c $(P)/src/aica/aica_movie.h $(P)/src/aica/aica_ast.h
	kos-cc $(CF) -c $< -o $@
$(B)/test_movie.elf: $(B)/obj/test_movie.o $(B)/obj/movie.o $(B)/obj/aica_movie.o $(B)/obj/aica_ast.o $(B)/obj/dc_dma.o $(AICA_OBJ)
	kos-cc -o $@ $^ -lm

# host: ENVX (src/aica/aica_sd.c envx_of) against a model channel monitor: values, MSLC read order, ended-voice latch
host_envx:
	@mkdir -p $(B)/host
	cc -O1 -w -Ihoststub -I$(P)/src/aica -DAICA_SD_SRC='"$(abspath $(P))/src/aica/aica_sd.c"' host_envx.c -lm -o $(B)/host/host_envx
	$(B)/host/host_envx
.PHONY: host_envx
