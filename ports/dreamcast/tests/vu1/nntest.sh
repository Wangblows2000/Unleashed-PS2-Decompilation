#!/bin/sh
# Host gate of the native mesh packets (assets/tools/sno/afs_plugin.py, dc_nnmesh.h, dc_vu1.c dc_nnmesh_run;
# docs/VU1.md "Native mesh packets").   sh tests/vu1/nntest.sh
# Needs build-vu1/obj/vu1_gen_*.o and build-vu1/meshes/*.vmc (make -f tests/vu1/sd.mk sdtest).
# Per corpus, the exporter's VIF1 packets against the converter's native packets through the same code:
#  - one strip per batch (NM1_GROUP=0), the no-clip handlers' sphere drops off (only native packets have spheres):
#    records equal (GIF, VU1 registers, memory outside the input, counters, TA pool + call sequence; the input
#    poisoned; small window, off-target, refusals);
#  - stitched batches: the TA pool's triangles, every vertex word, in order: equal with no window and no sphere
#    drops; with both, the two differ only in triangles that are outside the window or tiny (a stitched
#    batch drops as a whole; a sphere outside the window drops before the transform).
# Every model of the disc (the packets themselves): tests/vu1/nm1_check.py.
set -e
cd "$(dirname "$0")/../.."
B=build-vu1; D=$B/nn; mkdir -p $D
ls $B/obj/vu1_gen_*.o >/dev/null 2>&1 && ls $B/meshes/*.vmc >/dev/null 2>&1 || { echo "nntest: SKIP (no $B/obj/vu1_gen_*.o or $B/meshes/*.vmc: make -f tests/vu1/sd.mk sdtest first)"; exit 0; }
C="-O1 -g0 -ffp-contract=off -frounding-math -fno-strict-aliasing -w -DDC_VU1_NO_TRACE -Isrc/platform -Itests/vu1 -DVMC_VIF1RUN -DDC_SD_TEST"
for f in dc_vu1 dc_vu1_native dc_sd; do gcc $C -c src/platform/$f.c -o $D/$f.o; done
gcc $C -c src/platform/dc_vu1_native2.c -o $D/n2.o; gcc $C -DSD_SMALL_PX=0.0f -c src/platform/dc_vu1_native2.c -o $D/n2s.o
O="$(ls $B/obj/vu1_gen_*.o) $D/dc_vu1.o $D/dc_vu1_native.o $D/dc_sd.o"
gcc $C tests/vu1/sdcmp.c tests/vu1/vmc.c $O $D/n2s.o -lm -o $D/cmp
gcc $C -DSD_TA tests/vu1/sdcmp.c tests/vu1/vmc.c tests/vu1/ta_stub.c $O $D/n2s.o -lm -o $D/cmp_ta
gcc $C -DSD_TA tests/vu1/sdcmp.c tests/vu1/vmc.c tests/vu1/ta_stub.c $O $D/n2.o -lm -o $D/cmp_tas
rc=0
ck() { if out=$("$@" 2>&1); then echo "nntest $c $w: ok, $(echo "$out" | tail -1 | cut -c1-200)"; else echo "nntest $c $w: DIFF"; echo "$out" | tail -6; rc=1; fi; }
for f in ${NNC:-$B/meshes/*.vmc}; do c=$(basename $f .vmc)
  python3 tests/vu1/vmc_nm1.py $f $D/ref.vmc --capped >/dev/null; r=$D/ref.vmc
  NM1_GROUP=0 python3 tests/vu1/vmc_nm1.py $f $D/one.vmc --rigid >/dev/null; python3 tests/vu1/vmc_nm1.py $f $D/st.vmc --rigid
  for v in "" -P; do $D/cmp $r $D/a $v >/dev/null 2>&1; $D/cmp $D/one.vmc $D/b $v >/dev/null 2>&1; w="single, GIF $v"; ck $D/cmp -c $D/a $D/b; done
  for v in "" -w -o -r; do $D/cmp_ta $r $D/a $v >/dev/null 2>&1; $D/cmp_ta $D/one.vmc $D/b $v >/dev/null 2>&1; w="single, TA $v"; ck $D/cmp_ta -c $D/a $D/b; done
  $D/cmp_ta $r $D/a -W -T $D/ta >/dev/null 2>&1; $D/cmp_ta $D/st.vmc $D/b -W -T $D/tb > $D/st.txt 2>&1; w="stitched"; ck $D/cmp_ta -t $D/ta $D/tb
  grep "^nnmesh: native" $D/st.txt
  for v in "" -w; do $D/cmp_tas $r $D/a $v -T $D/ta >/dev/null 2>&1; $D/cmp_tas $D/st.vmc $D/b $v -T $D/tb >$D/st.txt 2>&1
    w="stitched, culls on $v"; ck $D/cmp_ta -t $D/ta $D/tb -x${v#-}; grep -o "small (.*" $D/st.txt; done
done
rm -f $D/ref.vmc $D/a $D/b $D/ta $D/tb $D/tc $D/one.vmc $D/st.vmc
[ $rc = 0 ] && echo "nntest: native mesh packets == VIF1 packets on $(ls ${NNC:-$B/meshes/*.vmc} | wc -l) corpora"
exit $rc
