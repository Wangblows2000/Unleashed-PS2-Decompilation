# VMU / mcserv workstream tests. Run from ports/dreamcast:  . ./env.sh && make -f tests/vmu/Makefile -j2 <target>
#  host    host tests (ASan/UBSan): LZ/CRC, fs, card semantics, power-loss injection at every block write
#  elfs    KOS test ELFs: vmutest.elf (deferred completion), vmutest_sync.elf (blocking fallback), vmutest_novmu.elf,
#          vmutest_hotplug.elf (VMU pulled / re-inserted by the runner, also mid-write)
#  run     tests/vmu/run_dc.sh: all phases in flycast with a persistent VMU, kill mid-write, no-VMU run
#  icon    host test of the build-time VMS icon / LCD emblem (assets/tools/vmuicon, tests/vmu/check_icon.py)
B   ?= build-vmu
GAME ?= $(HOME)/Desktop/game
ICO  = $(GAME)/PS2ROOT/ICONS/ICON.ICO
VMUICON = assets/tools/vmuicon/vmuicon.py
CFL = -Isrc -Isrc/platform -Wall -Wextra -O2
DEP = src/platform/dc_rpc_mc.c src/vmu/vmu_util.c src/vmu/vmu_util.h src/vmu/vmu_fs.c src/vmu/vmu_fs.h \
      src/vmu/vmu_card.c src/vmu/vmu_card.h src/platform/dc_sifrpc.h

host:
	sh tests/vmu/run_host.sh
icon:
	tools/memguard.sh 1000 python3 tests/vmu/check_icon.py $(ICO) $(B)/icon_check
# the game's build-time icon arrays (main Makefile: build/vmu/vmuicon_gen.c, same script and input)
$(B)/vmuicon_gen.c: $(ICO) $(VMUICON)
	tools/memguard.sh 1000 python3 -I $(VMUICON) $(ICO) $@
$(B)/obj/vmuicon_gen.o: $(B)/vmuicon_gen.c
	@mkdir -p $(B)/obj
	kos-cc $(CFL) -c $< -o $@
$(B)/obj/dc_rpc_mc.o: $(DEP)
	@mkdir -p $(B)/obj
	kos-cc $(CFL) -c $< -o $@
$(B)/obj/dc_test.o: tests/vmu/dc_test.c src/platform/dc_sifrpc.h src/vmu/vmu_card.h
	@mkdir -p $(B)/obj
	kos-cc $(CFL) -c $< -o $@
$(B)/obj/dc_test_sync.o: tests/vmu/dc_test.c src/platform/dc_sifrpc.h src/vmu/vmu_card.h
	@mkdir -p $(B)/obj
	kos-cc $(CFL) -DNO_DEFER -c $< -o $@
$(B)/obj/dc_test_novmu.o: tests/vmu/dc_test.c src/platform/dc_sifrpc.h src/vmu/vmu_card.h
	@mkdir -p $(B)/obj
	kos-cc $(CFL) -DNOVMU -c $< -o $@
$(B)/obj/dc_test_hotplug.o: tests/vmu/dc_test.c src/platform/dc_sifrpc.h src/vmu/vmu_card.h
	@mkdir -p $(B)/obj
	kos-cc $(CFL) -DHOTPLUG -c $< -o $@
$(B)/vmutest_hotplug.elf: $(B)/obj/dc_test_hotplug.o $(B)/obj/dc_rpc_mc.o $(B)/obj/vmuicon_gen.o
	kos-cc -o $@ $^
$(B)/obj/dc_rpc_pad.o: src/platform/dc_rpc_pad.c src/platform/dc_sifrpc.h
	@mkdir -p $(B)/obj
	kos-cc $(CFL) -c $< -o $@
$(B)/obj/dc_pad.o: src/platform/dc_pad.c
	@mkdir -p $(B)/obj
	kos-cc $(CFL) -c $< -o $@
$(B)/vmutest.elf: $(B)/obj/dc_test.o $(B)/obj/dc_rpc_mc.o $(B)/obj/vmuicon_gen.o
	kos-cc -o $@ $^
$(B)/vmutest_sync.elf: $(B)/obj/dc_test_sync.o $(B)/obj/dc_rpc_mc.o $(B)/obj/vmuicon_gen.o
	kos-cc -o $@ $^
$(B)/vmutest_novmu.elf: $(B)/obj/dc_test_novmu.o $(B)/obj/dc_rpc_mc.o $(B)/obj/vmuicon_gen.o
	kos-cc -o $@ $^
# dc_rpc_pad.o / dc_pad.o: compile check of the other owned platform files (they are linked into every game build)
elfs: $(B)/vmutest.elf $(B)/vmutest_sync.elf $(B)/vmutest_novmu.elf $(B)/vmutest_hotplug.elf $(B)/obj/dc_rpc_pad.o $(B)/obj/dc_pad.o
run: elfs
	sh tests/vmu/run_dc.sh
.PHONY: host icon elfs run
