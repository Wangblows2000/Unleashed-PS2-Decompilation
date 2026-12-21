#!/bin/sh
# Host gate of the NN mesh packet path (src/platform/dc_nnmesh.c + hooks A-D, docs/VU1.md "NN mesh registry").
#   sh tests/vu1/nntest.sh            registry unit test + signature proof (nnsig) + sdcmp: the registered-packet
#                                     path == the VIF1 loop
#   NEG=1 sh tests/vu1/nntest.sh      + negative controls (each mutant must be seen; ~18 min)
# Needs the sdtest prerequisites (make -f tests/vu1/sd.mk sdtest: build-vu1/obj/vu1_gen_*.o, build-vu1/meshes/*.vmc).
# While the hooks are not in src/ (dc_sd_batch missing from dc_vu1.c) the sources are a copy with
# tests/vu1/nnmesh_hooks.patch applied (build-vu1/nn/src); afterwards src/ itself.
# Per corpus, sdcmp with SD (dc_vu1_vif1_run for every packet) against sdcmp with every mesh packet registered and run
# through dc_nnmesh_run: record files byte-equal (GIF hash, VU1 registers, memory, counters; TA pool + call sequence
# with the direct TA path: default, -w small window, -r refusals; -o off-target by the record comparator, its call
# hash holds addresses), GIF streams byte-equal, also with the SD input poisoned (-P), and the VIF counters equal.
# Twice: a registry that holds the whole corpus (every batch from the table) and the game's sizes (LRU, refusals).
set -e
cd "$(dirname "$0")/../.."
B=build-vu1; D=$B/nn
ls $B/obj/vu1_gen_*.o >/dev/null 2>&1 && ls $B/meshes/*.vmc >/dev/null 2>&1 || { echo "nntest: SKIP (no $B/obj/vu1_gen_*.o or $B/meshes/*.vmc: make -f tests/vu1/sd.mk sdtest first)"; exit 0; }
mkdir -p $D/out
if grep -q 'dc_sd_table(' src/platform/dc_vu1.c; then S=src
else
  rm -rf $D/src; mkdir -p $D/src; cp -r src/platform src/mem src/pvr $D/src/
  (cd $D && patch -p3 -s < ../../tests/vu1/nnmesh_hooks.patch)
  S=$D/src
fi
N=$S/platform
CFL0="-O1 -g0 -ffp-contract=off -frounding-math -fno-strict-aliasing -w -DDC_VU1_NO_TRACE -I$N -Itests/vu1"
GENO=$(ls $B/obj/vu1_gen_*.o | tr '\n' ' ')
gcc -O1 -Wall -Werror -ffp-contract=off -fno-strict-aliasing -I$N -Itests/vu1 tests/vu1/nnmesh_reg.c src/platform/dc_nnmesh.c -lm -o $D/nnmesh_reg
$D/nnmesh_reg | tail -2
gcc -O2 -Wall -Werror -fno-strict-aliasing -I$N -Itests/vu1 tests/vu1/nnsig.c src/platform/dc_nnmesh.c -lm -o $D/nnsig
$D/nnsig $B/meshes/*.vmc
base() {   # the common objects and the two reference binaries
  gcc $CFL0 -c $N/dc_vu1.c -o $D/vu1.o; gcc $CFL0 -c $N/dc_vu1_native.c -o $D/nat.o; gcc $CFL0 -c $N/dc_vu1_native2.c -o $D/nat2.o
  gcc $CFL0 -DDC_SD_TEST -c $N/dc_sd.c -o $D/sd.o; gcc $CFL0 -c tests/vu1/ta_stub.c -o $D/ta.o
  gcc $CFL0 -DDC_SD_TEST -DVMC_VIF1RUN -c tests/vu1/vmc.c -o $D/vmc_on.o
  gcc $CFL0 -DDC_SD_TEST -DVMC_VIF1RUN -DVMC_NNMESH -c tests/vu1/vmc.c -o $D/vmc_nn.o
  O="$GENO $D/vu1.o $D/nat.o $D/nat2.o $D/sd.o -lm"
  gcc $CFL0 -DVMC_VIF1RUN -DDC_SD_TEST tests/vu1/sdcmp.c $D/vmc_on.o $O -o $D/sdcmp_on
  gcc $CFL0 -DVMC_VIF1RUN -DDC_SD_TEST -DSD_TA tests/vu1/sdcmp.c $D/vmc_on.o $D/ta.o $O -o $D/sdcmp_on_ta
  for c in $B/meshes/*.vmc; do n=$(basename $c .vmc)
    for v in "" -P; do $D/sdcmp_on $c $D/out/$n.on$v -g $D/out/$n.on$v.gif $v > $D/out/$n.on$v.txt 2>&1; done
    for v in "" -w -o -r; do $D/sdcmp_on_ta $c $D/out/$n.ton$v $v > $D/out/$n.ton$v.txt 2>&1; done
  done
}
run() {    # run NNSRC "extra cflags" label -> 0 equal, 1 a difference (lines "nntest ...: DIFF")
  O="$GENO $D/vu1.o $D/nat.o $D/nat2.o $D/sd.o -lm"; rc=0
  gcc $CFL0 $2 -DVMC_VIF1RUN -DDC_SD_TEST -DVMC_NNMESH tests/vu1/sdcmp.c $D/vmc_nn.o $1 $O -o $D/sdcmp_nn
  gcc $CFL0 $2 -DVMC_VIF1RUN -DDC_SD_TEST -DSD_TA -DVMC_NNMESH tests/vu1/sdcmp.c $D/vmc_nn.o $D/ta.o $1 $O -o $D/sdcmp_nn_ta
  for c in $B/meshes/*.vmc; do n=$(basename $c .vmc)
    for v in "" -P; do
      $D/sdcmp_nn $c $D/out/$n.nn -g $D/out/$n.nn.gif $v > $D/out/$n.nn.txt 2>&1 || true
      cmp -s $D/out/$n.on$v $D/out/$n.nn && cmp -s $D/out/$n.on$v.gif $D/out/$n.nn.gif || { echo "nntest $n $v: DIFF"; rc=1; }
      [ "$(grep ^VIFCNT $D/out/$n.on$v.txt)" = "$(grep ^VIFCNT $D/out/$n.nn.txt)" ] && grep -q ^VIFCNT $D/out/$n.nn.txt || { echo "nntest $n $v: VIF counters DIFF"; rc=1; }
    done
    for v in "" -w -o -r; do
      $D/sdcmp_nn_ta $c $D/out/$n.tnn $v > $D/out/$n.tnn.txt 2>&1 || true
      if [ "$v" = "-o" ]; then $D/sdcmp_on_ta -c $D/out/$n.ton$v $D/out/$n.tnn >/dev/null 2>&1 || { echo "nntest $n ta $v: DIFF"; rc=1; }
      else cmp -s $D/out/$n.ton$v $D/out/$n.tnn || { echo "nntest $n ta $v: DIFF"; rc=1; }; fi
      [ "$(grep ^VIFCNT $D/out/$n.ton$v.txt)" = "$(grep ^VIFCNT $D/out/$n.tnn.txt)" ] || { echo "nntest $n ta $v: VIF counters DIFF"; rc=1; }
      [ -n "$v" ] || echo "nntest $n ($3): $(grep '^nnmesh: reg' $D/out/$n.tnn.txt | sed 's/.*packets hit/packets hit/' | cut -c1-110) | $(grep '^VU1SD: matched' $D/out/$n.tnn.txt | cut -c8-40) | $(grep 'all-behind' $D/out/$n.tnn.txt | cut -c9-)"
    done
  done
  return $rc
}
base
run src/platform/dc_nnmesh.c "-DNM_SETS=256u -DNM_POOL=16384u" "whole corpus"
run src/platform/dc_nnmesh.c "" "game sizes"
echo "nntest: registered-packet path == VIF1 loop on $(ls $B/meshes/*.vmc | wc -l) corpora (records, GIF, VIF counters; direct TA path)"
[ -n "$NEG" ] || exit 0
# ---- negative controls: the mutant must be seen (whole-corpus registry)
fail=0
neg() {   # name nn|vu1|sd sed-expr
  case $2 in
    nn) sed "$3" src/platform/dc_nnmesh.c > $D/mut_nn.c; cmp -s src/platform/dc_nnmesh.c $D/mut_nn.c && { echo "neg ($1) did not apply"; fail=1; return; }
        out=$(run $D/mut_nn.c "-I$N -DNM_SETS=256u -DNM_POOL=16384u" mut 2>&1) || true;;
    vu1) sed "$3" $N/dc_vu1.c > $D/mut_vu1.c; cmp -s $N/dc_vu1.c $D/mut_vu1.c && { echo "neg ($1) did not apply"; fail=1; return; }
        gcc $CFL0 -I$N -c $D/mut_vu1.c -o $D/vu1.o; out=$(run src/platform/dc_nnmesh.c "-DNM_SETS=256u -DNM_POOL=16384u" mut 2>&1) || true; gcc $CFL0 -c $N/dc_vu1.c -o $D/vu1.o;;
    sd) sed "$3" $N/dc_sd.c > $D/mut_sd.c; cmp -s $N/dc_sd.c $D/mut_sd.c && { echo "neg ($1) did not apply"; fail=1; return; }
        gcc $CFL0 -I$N -DDC_SD_TEST -c $D/mut_sd.c -o $D/sd.o; out=$(run src/platform/dc_nnmesh.c "-DNM_SETS=256u -DNM_POOL=16384u" mut 2>&1) || true; gcc $CFL0 -DDC_SD_TEST -c $N/dc_sd.c -o $D/sd.o;;
  esac
  if echo "$out" | grep -q DIFF; then echo "nntest: negative control ($1) seen ($(echo "$out" | grep -c DIFF) differences)"
  else echo "nntest: negative control NOT seen: $1"; fail=1; fi
}
neg "sphere radius halved" nn 's|const float rad = __builtin_sqrtf(d2) \* 1.0001f + mag \* 0x1p-18f;|const float rad = __builtin_sqrtf(d2) * 0.5f;|'
neg "batch offset" nn 's|B\[i\].off = (uint16_t)(q - w); B\[i\].lead = (uint8_t)(q - p);|B[i].off = (uint16_t)(q - w + 1); B[i].lead = (uint8_t)(q - p);|'
neg "leading NOP count" nn 's|B\[i\].off = (uint16_t)(q - w); B\[i\].lead = (uint8_t)(q - p);|B[i].off = (uint16_t)(q - w); B[i].lead = (uint8_t)(q - p + 1);|'
neg "hook B: colour stream offset" vu1 's|const uint32_t col = 13 + 3 \* n, uv|const uint32_t col = 14 + 3 * n, uv|'
neg "hook B: payload bytes" vu1 's|nn += t->nz + t->lead; ub += 4 \* (qe - 6); p = q + k;|nn += t->nz + t->lead; ub += 4 * (qe - 5); p = q + k;|'
neg "hook B: counters" vu1 's|vifcnt\[0x01\] += 2 \* nt; vifcnt\[0x60\] += 4 \* nt;|vifcnt[0x01] += 2 * nt; vifcnt[0x60] += 3 * nt;|'
neg "hook B: declined STCYCL" vu1 's|        \*cl = 4; \*wl = 4; vifcnt\[0x01\]++; nn += t->lead;|        *cl = 4; *wl = 4; nn += t->lead;|'
neg "hook B: declined batch resumes after the STCYCL" vu1 's|^        p = q + 1;|        p = q;|'
neg "hook C: sphere radius decode" sd 's|dc_nnmesh_sphere(S, dc_sd_bound.t, dc_sd_bound.grid);|dc_nnmesh_sphere(S, dc_sd_bound.t, dc_sd_bound.grid); S[3] *= 0.25f;|'
neg "hook B: program dispatch counts at the end" vu1 's|^    SD_TCOUNT();$|    nc = nt;|'
neg "hook B: VU1 counters per packet" vu1 's|dc_vu1_stats.unpack += 4 \* nt|dc_vu1_stats.unpack += 3 * nt|'
neg "hook C: margin sign" sd 's/const float ub = (((k0 \* S\[0\] + k1 \* S\[1\]) + k2 \* S\[2\]) + k3) \* s26w + ext \* as + mag \* 0x1p-18f;/const float ub = (((k0 * S[0] + k1 * S[1]) + k2 * S[2]) + k3) * s26w - ext * as;/'
exit $fail
