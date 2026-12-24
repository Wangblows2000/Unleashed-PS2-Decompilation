#!/bin/bash
# tests/vu1/stripbench.sh CORPUS.vmc [TAG] : builds stripbench with the work tree's src/platform and runs it in the cache simulator
# SBCMP=OTHER.vmc: the entries against those of the same meshes drawn by the kernels first.
# SBSTEP=1: every mesh also behind eight depth steps, against itself without, and with the scene cut between its slices (two "STRIPSTEP: ... PASS", else exit 1).
#   A corpus with the camera inside (mesh_corpus.py --dist 0.6): with SBFLAGS=-DSB_NEAR (limits for 1 / w of small w; stripbench.c).
# SBSRC=DIR: another src/platform (tests/vu1/stripbreak.sh: broken copies, which SBCMP must show).
# SBWALL=N: seconds before the run is given up (380).
# Exit 1: with SBCMP no "STRIPCMP: PASS" (stripbench.c compare: pixels, attributes, layers over its limits), without it no figures.
# A batch of a two-layer program that no strip took is a failure too (each program's count is printed); SBFLAGS=-DSB_REFUSED: only counted (stripbreak.sh part, q).
# (FLYCAST_SIM: directory with the hw-model core; tools/input/run_script.py: it waits for an emulator slot).  Needs build-vu1/sh4/O2 (tests/vu1/sh4.mk), env.sh.
# Prints cycles per corpus vertex by function; the vertices transformed: the "STRIPBENCH" / "VU1SD" lines in serial.txt.
set -e
cd "$(dirname "$0")/../.."
C=$1; T=${2:-$(basename $C .vmc)}; O=build-vu1/sb/$T; rm -rf $O; mkdir -p $O/system/dc build-vu1/sb/obj
S=${SBSRC:-src/platform}
F="$KOS_CFLAGS -g0 -O2 -DDC_VU1_NO_TRACE -DDC_NOSTATS -I$S -Isrc -Isrc/pvr -Itests/vu1 -isystem third_party/sh4zam/include -DNDEBUG $SBFLAGS"
for f in dc_vu1 dc_vu1_native dc_vu1_native2 dc_vu1_native_sh4 dc_sd dc_sd_sh4 $(ls $S/dc_strip*.c $S/dc_skin*.c 2>/dev/null | xargs -rn1 basename -s .c); do
  kos-cc $F -ffp-contract=off -c $S/$f.c -o $O/$f.o; done
kos-cc $F -DVMC_VIF1RUN -c tests/vu1/vmc.c -o $O/vmc.o; kos-cc $F ${SBCMP:+-DSB_CMP} ${SBSTEP:+-DSB_STEP} -c tests/vu1/stripbench.c -o $O/sb.o
kos-cc $F -DTA_STUB_POOL=32768 -DTA_STUB_CH=128 ${SBCMP:+-DTA_STUB_ORTH} -c tests/vu1/ta_stub.c -o $O/stub.o
printf '\t.section .data\n\t.balign 32\n\t.global _sd_corpus, _sd_corpus_end\n_sd_corpus:\n\t.incbin "%s"\n_sd_corpus_end:\n' $C > $O/c.S
[ -z "$SBCMP" ] || printf '\t.balign 32\n\t.global _sd_corpus2, _sd_corpus2_end\n_sd_corpus2:\n\t.incbin "%s"\n_sd_corpus2_end:\n' $SBCMP >> $O/c.S
 kos-cc -c $O/c.S -o $O/c.o
kos-cc -o $O/t.elf ${SBCMP:+-Wl,--wrap=dc_strip_run,--wrap=dc_skin_run} $O/*.o build-vu1/sh4/O2/vu1_gen_*.o -lm
A=$(sh-elf-nm $O/t.elf | awk '$3=="_sb_upd"{print $1}')
printf 'mark go\nwait %s\nend\n' ${SBFIELDS:-900} > $O/sb.pad
FLYCAST_DIR=${FLYCAST_SIM:-$HOME/src/flycast-cachesim/build-lr} FLYCAST_CACHESIM="mark=go@${SBWAIT:-200};updates=${SBN:-3};updaddr=$A" \
  ${SBRUN:-ionice -c3 nice -n 10 python3 tools/input/run_script.py} $O/sb.pad $O/t.elf --out $O/run --wall ${SBWALL:-380} > $O/run.txt 2>&1 || true
mv $O/run/serial.txt $O/run/stdout.txt $O/run/cachesim_0.txt $O/ 2>/dev/null || true
grep -ah "STRIPCMP\|STRIPSTEP\|strips:\|skinned:" $O/serial.txt $O/stdout.txt || true
grep -h "STRIPBENCH\|VU1" $O/serial.txt $O/stdout.txt | sort -u | head; head -1 $O/cachesim_0.txt
python3 tests/vu1/stripbench.py $O
[ -z "$SBCMP" ] || cat $O/serial.txt $O/stdout.txt 2>/dev/null | grep -qa "STRIPCMP: PASS" || { echo "stripbench: FAIL"; exit 1; }
R=$(cat $O/serial.txt $O/stdout.txt 2>/dev/null | grep -a STRIPSTEP || true)
[ -z "$SBSTEP" ] || { echo "$R" | grep -q "entries.*PASS" && echo "$R" | grep -q "cuts.*PASS"; } || { echo "stripbench: FAIL"; exit 1; }
