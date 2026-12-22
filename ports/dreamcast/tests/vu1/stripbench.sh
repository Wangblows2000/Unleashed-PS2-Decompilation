#!/bin/bash
# tests/vu1/stripbench.sh CORPUS.vmc [TAG] : builds stripbench with the work tree's src/platform and runs it in the cache simulator
# SBCMP=OTHER.vmc: the entries against those of the same meshes drawn by the kernels first.
# (FLYCAST_SIM: directory with the hw-model core and flycast-headless).  Needs build-vu1/sh4/O2 (tests/vu1/sh4.mk), env.sh.
# Prints cycles per corpus vertex by function; the vertices transformed: the "STRIPBENCH" / "VU1SD" lines in serial.txt.
set -e
cd "$(dirname "$0")/../.."
C=$1; T=${2:-$(basename $C .vmc)}; O=build-vu1/sb/$T; rm -rf $O; mkdir -p $O/system/dc build-vu1/sb/obj
F="$KOS_CFLAGS -g0 -O2 -DDC_VU1_NO_TRACE -DDC_NOSTATS -Isrc -Isrc/platform -Isrc/pvr -Itests/vu1 $SBFLAGS"
for f in dc_vu1 dc_vu1_native dc_vu1_native2 dc_vu1_native_sh4 dc_sd dc_sd_sh4 $(ls src/platform/dc_strip*.c src/platform/dc_skin*.c 2>/dev/null | xargs -rn1 basename -s .c); do
  kos-cc $F -ffp-contract=off -c src/platform/$f.c -o $O/$f.o; done
kos-cc $F -DVMC_VIF1RUN -c tests/vu1/vmc.c -o $O/vmc.o; kos-cc $F ${SBCMP:+-DSB_CMP} -c tests/vu1/stripbench.c -o $O/sb.o
kos-cc $F -DTA_STUB_POOL=16384 -DTA_STUB_CH=128 -c tests/vu1/ta_stub.c -o $O/stub.o
printf '\t.section .data\n\t.balign 32\n\t.global _sd_corpus, _sd_corpus_end\n_sd_corpus:\n\t.incbin "%s"\n_sd_corpus_end:\n' $C > $O/c.S
[ -z "$SBCMP" ] || printf '\t.balign 32\n\t.global _sd_corpus2, _sd_corpus2_end\n_sd_corpus2:\n\t.incbin "%s"\n_sd_corpus2_end:\n' $SBCMP >> $O/c.S
 kos-cc -c $O/c.S -o $O/c.o
kos-cc -o $O/t.elf $O/*.o build-vu1/sh4/O2/vu1_gen_*.o -lm
A=$(sh-elf-nm $O/t.elf | awk '$3=="_sb_upd"{print $1}')
D=${FLYCAST_SIM:-$HOME/src/flycast-cachesim/build-lr}; H=${FLYCAST_HEADLESS:-$HOME/src/flycast-wg/flycast-headless}
echo "field 0 mark go" > $O/input.log
(cd $O && FLYCAST_FULLMMU=1 FLYCAST_SERIAL_CONSOLE=1 FLYCAST_CACHESIM="mark=go@${SBWAIT:-200};updates=${SBN:-3};updaddr=$A" ionice -c3 nice -n 10 timeout 400 $H --core $D/flycast_libretro.so \
  --content $PWD/t.elf --out $PWD --system $PWD/system --fields ${SBFIELDS:-900} --wall-limit 380 --png-every 100000 --opt reicast_hle_bios=enabled \
  --opt reicast_threaded_rendering=disabled > stdout.txt 2> stderr.txt) || true
grep -h "STRIPCMP\|strips:" $O/serial.txt $O/stdout.txt || true
grep -h "STRIPBENCH\|VU1" $O/serial.txt $O/stdout.txt | sort -u | head; head -1 $O/cachesim_0.txt
python3 tests/vu1/stripbench.py $O
