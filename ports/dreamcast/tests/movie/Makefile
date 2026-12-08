# Movie player tests (src/movie). Output only in build-movie/. Game-derived movie data is embedded from
# assets/converted/movie (M1V) and the AICA workstream's converted movie audio build-aica/disc/PS2_MOV (AST,
# src/aica/tools/aica_convert.py --only mov); both git-ignored, nothing from them is written outside build-movie/.
#   . ./env.sh && tools/memguard.sh 1200 make -C tests/movie [MOVIE=MOVIE1/M3_04]
#   host decoder check:  make -C tests/movie hostcheck            (PSNR vs FFmpeg, every frame)
#   emulator: OUT=build-movie/run WALL=200 TMO=260 tools/run_flycast.sh build-movie/movietest.elf 3000 'MOVIETEST: exit'
#             OUT=build-movie/run_shim WALL=200 TMO=260 tools/run_flycast.sh build-movie/shimtest.elf 2000 'SHIMTEST: exit'
#   snapshots: python3 tests/movie/check_png.py <host_m1v output .yuv> 320 176 build-movie/run/field_000*.png
ROOT  := $(abspath $(dir $(lastword $(MAKEFILE_LIST)))/../..)
B     := $(ROOT)/build-movie
MOVIE ?= MOVIE1/M3_04
MV    ?= $(ROOT)/assets/converted/movie/$(MOVIE)
AST   ?= $(ROOT)/build-aica/disc/PS2_MOV/$(MOVIE).AST
FF    ?= $(HOME)/src/ffmpeg/inst/bin/ffmpeg
CFLAGS := $(KOS_CFLAGS) -O2 -Wall -Wextra -Wno-unused-parameter -I$(ROOT)/src/movie -I$(ROOT)/src/platform -DM1V_BENCH
AICAOBJ := $(B)/obj/aica/aica_movie.o $(B)/obj/aica/aica_ast.o $(B)/obj/aica/aica_sd.o
LIBOBJ := $(B)/obj/m1v_dec.o $(B)/obj/dc_movie.o $(AICAOBJ) $(B)/obj/dc_dma.o

all: $(B)/movietest.elf $(B)/movietest_sq.elf $(B)/shimtest.elf $(B)/host/host_m1v

$(B)/obj/%.o: $(ROOT)/src/movie/%.c $(wildcard $(ROOT)/src/movie/*.h)
	@mkdir -p $(dir $@)
	kos-cc $(CFLAGS) -c $< -o $@
$(B)/obj/aica/%.o: $(ROOT)/src/aica/%.c $(wildcard $(ROOT)/src/aica/*.h)
	@mkdir -p $(dir $@)
	kos-cc $(KOS_CFLAGS) -I$(ROOT)/src -Wall -O2 -fno-strict-aliasing -c $< -o $@
$(B)/obj/dc_dma.o: $(ROOT)/src/dma/dc_dma.c $(ROOT)/src/dma/dc_dma.h
	@mkdir -p $(dir $@)
	kos-cc $(CFLAGS) -c $< -o $@
$(B)/obj/t_dma.o: $(ROOT)/tests/movie/movietest.c $(wildcard $(ROOT)/src/movie/*.h)
	@mkdir -p $(dir $@)
	kos-cc $(CFLAGS) -c $< -o $@
$(B)/obj/t_sq.o: $(ROOT)/tests/movie/movietest.c $(wildcard $(ROOT)/src/movie/*.h)
	@mkdir -p $(dir $@)
	kos-cc $(CFLAGS) -DMOVIETEST_SQ -c $< -o $@
$(B)/obj/t_shim.o: $(ROOT)/tests/movie/shimtest.c $(wildcard $(ROOT)/src/movie/*.h)
	@mkdir -p $(dir $@)
	kos-cc $(CFLAGS) -Wno-unused-function -c $< -o $@
$(B)/obj/dc_mwsfd.o: $(ROOT)/src/movie/dc_mwsfd.c $(wildcard $(ROOT)/src/movie/*.h)
	@mkdir -p $(dir $@)
	kos-cc $(CFLAGS) -Wno-unused-function -c $< -o $@
$(B)/shimtest.elf: $(B)/obj/t_shim.o $(B)/obj/dc_mwsfd.o $(LIBOBJ) $(B)/obj/movie_data.o
	kos-cc -o $@ $^ -lm
# the generated .S names the embedded files: rewritten only when MV changes (MV=... overrides rebuild correctly)
$(B)/obj/movie_data.S: FORCE
	@mkdir -p $(dir $@)
	@printf '\t.section .rodata\n\t.balign 32\n\t.global _mv_m1v, _mv_m1v_end, _mv_ast, _mv_ast_end\n_mv_m1v:\n\t.incbin "%s"\n_mv_m1v_end:\n\t.balign 32\n_mv_ast:\n\t.incbin "%s"\n_mv_ast_end:\n' $(MV).M1V $(AST) > $@.tmp
	@cmp -s $@.tmp $@ && rm -f $@.tmp || mv $@.tmp $@
$(B)/obj/movie_data.o: $(B)/obj/movie_data.S $(MV).M1V $(AST)
	kos-cc -c $< -o $@
$(B)/movietest.elf: $(B)/obj/t_dma.o $(LIBOBJ) $(B)/obj/movie_data.o
	kos-cc -o $@ $^ -lm
$(B)/movietest_sq.elf: $(B)/obj/t_sq.o $(LIBOBJ) $(B)/obj/movie_data.o
	kos-cc -o $@ $^ -lm

$(B)/host/host_m1v: $(ROOT)/tests/movie/host_m1v.c $(ROOT)/src/movie/m1v_dec.c $(ROOT)/src/movie/m1v_dec.h $(ROOT)/src/movie/m1v_tables.h
	@mkdir -p $(dir $@)
	gcc -O2 -Wall -I$(ROOT)/src/movie -o $@ $(ROOT)/tests/movie/host_m1v.c $(ROOT)/src/movie/m1v_dec.c
hostcheck: $(B)/host/host_m1v
	$(B)/host/host_m1v $(MV).M1V $(B)/host/dc.yuv
	$(FF) -loglevel error -y -f mpegvideo -i $(MV).M1V -f rawvideo -pix_fmt yuv420p $(B)/host/ff.yuv
	python3 $(ROOT)/tests/movie/cmp_yuv.py $(B)/host/dc.yuv $(B)/host/ff.yuv 320 176
	rm -f $(B)/host/dc.yuv $(B)/host/ff.yuv
.PHONY: all hostcheck FORCE
FORCE:
