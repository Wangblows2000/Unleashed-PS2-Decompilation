#!/bin/sh
# Host test of the skipped silhouette packets (src/platform/dc_vu1.c nm_sil; tests/vu1/sil_eq.c).  sh tests/vu1/sil_eq.sh
# Corpora: mesh_corpus.py --state 0x10000 (8a6fabee, ea11290f, 755c86fc, 4b85353b), as native packets, random bones, three camera distances; cut: batches of several strips.
# Broken copies of the skip must be seen.  Needs build-vu1/obj/vu1_gen_*.o (make -f tests/vu1/sd.mk sdtest), assets/extracted.
set -e
cd "$(dirname "$0")/../.."
B=build-vu1; D=$B/sil; mkdir -p $D
ls $B/obj/vu1_gen_*.o >/dev/null 2>&1 || { echo "sil_eq: SKIP (no $B/obj/vu1_gen_*.o)"; exit 0; }
C="-O1 -g0 -ffp-contract=off -frounding-math -fno-strict-aliasing -w -DDC_VU1_NO_TRACE -Itests/vu1 -DVMC_VIF1RUN -DDC_SD_TEST -DSD_TA -DTA_STUB_POOL=4194304"
P=src/platform
M="0735_sonic_always.one/sonic_always.one.d/sonic_model.one.d/sonic_model_default.one.d/sonic.sno 3156_stage_model.one/enemy_stage061.one.d/archive.one.d/model.one.d/chse_m.sno
  3156_stage_model.one/gimmick_stage061.one.d/archive.one.d/model.one.d/goalring.sno 3026_stage_model.one/stage_model.one.d/stg033_b_S01.sno"
bld() {   # NAME SED-EXPR FILE [SED-EXPR for dc_vu1_native.c]: the harness with that file changed
  mkdir -p $D/$1; for f in dc_vu1 dc_vu1_native; do cp $P/$f.c $D/$1/$f.c; done
  [ -z "$2" ] || { sed -i "$2" $D/$1/$3.c; ! cmp -s $P/$3.c $D/$1/$3.c || { echo "sil_eq: $1 did not apply"; exit 1; }; }
  [ -z "$4" ] || { sed -i "$4" $D/$1/dc_vu1_native.c; ! cmp -s $P/dc_vu1_native.c $D/$1/dc_vu1_native.c || { echo "sil_eq: $1 did not apply"; exit 1; }; }
  for f in dc_vu1 dc_vu1_native; do gcc $C -I$P -c $D/$1/$f.c -o $D/$1/$f.o; done
  for f in dc_vu1_native2 dc_sd; do [ -e $D/$f.o -a $D/$f.o -nt $P/$f.c ] || gcc $C -I$P -c $P/$f.c -o $D/$f.o; done
  gcc $C -I$P tests/vu1/sil_eq.c tests/vu1/vmc.c tests/vu1/ta_stub.c $B/obj/vu1_gen_*.o $D/$1/*.o $D/dc_vu1_native2.o $D/dc_sd.o -lm -o $D/$1/t
}
[ -e $D/far.vmc ] || for v in "near --dist 0.8 --yaw 0.6 --bones-seed 2" "mid --dist 1.25 --yaw 0.3 --bones-seed 3" "far --bones-seed 1"; do set -- $v; n=$1; shift
  python3 tests/vu1/mesh_corpus.py $D/x.vmc --state 0x10000 "$@" $M; python3 tests/vu1/vmc_nm1.py $D/x.vmc $D/$n.vmc; rm $D/x.vmc; done
python3 - $D/mid.vmc $D/cut.vmc <<'EOF'      # skinned batches of several strips: every other one cut in two or three
import struct, sys
b = bytearray(open(sys.argv[1], 'rb').read()); nm, ns, om, os_ = struct.unpack_from('<4I', b, 8); c = 0
for i in range(nm):
    o, = struct.unpack_from('<I', b, os_ + 16 * struct.unpack_from('<I', b, om + 64 * i + 20)[0]); nb, fmt = struct.unpack_from('<2H', b, o + 8)
    for j in range(nb if fmt & 0x40 else 0):
        w, = struct.unpack_from('<I', b, o + 32 + 4 * j); n = w >> 26
        if (nb - 1 - j) % 2 == 0 and n >= 9 and not w & 0x3FFFFFF: struct.pack_into('<I', b, o + 32 + 4 * j, w | 1 << 3 | (1 << 6 + (j & 1) if i & 1 else 0)); c += 1
open(sys.argv[2], 'wb').write(b); assert c
EOF
bld ref 's/^    if (!dc_vu1_native_on || vif.mode || vif.mask || nv < 3/    if (1 || nv < 3/' dc_vu1 's/if (off_guess\[32 + two\] \&\& /if (/'
bld new
for c in near mid far cut; do $D/ref/t $D/$c.vmc $D/$c.ref >/dev/null; $D/new/t $D/$c.vmc $D/$c.new | grep -o "off-target silh.*;"; echo "$c:"; $D/new/t -c $D/$c.ref $D/$c.new; done
neg() { bld neg "$2" "$3"; for c in near mid far cut; do $D/neg/t $D/$c.vmc $D/neg.out >/dev/null; $D/new/t -c $D/$c.ref $D/neg.out >/dev/null || { echo "sil_eq: broken copy ($1) seen"; return; }; done; echo "sil_eq: broken copy ($1) NOT seen"; exit 1; }
neg "double buffer" 's/vif.dbf ^= ns \& 1; vif.tops_cur/vif.tops_cur/' dc_vu1
neg "last bone" 's/(two ? r\[nv - 1\].a : r\[nv - 1\].b)/(two ? r[nv - 1].b : r[nv - 1].b)/' dc_vu1
neg "vertices of the last strip" 's/(st ? 31u - (uint32_t)__builtin_clz(st) : 0u)/0u/' dc_vu1
neg "VF16 sign" 's/(n \& 1) ? -f16\[2\] : f16\[2\], f16\[3\] };/f16[2], f16[3] };/' dc_vu1_native
neg "TPC" 's/v->vi\[6\] = 506; v->tpc = cont;$/v->vi[6] = 506;/' dc_vu1_native
neg "drawn packets skipped too" 's/    return dc_vu1n_sd_off(tag);/    dc_vu1n_sd_off(tag); return 1;/' dc_vu1_native
rm -f $D/*.ref $D/*.new $D/neg.out
echo "sil_eq: PASS"
