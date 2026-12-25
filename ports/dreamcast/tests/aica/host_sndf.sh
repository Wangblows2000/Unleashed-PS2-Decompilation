#!/bin/bash
# The translated SNDFI driver of two trees on the host (host_sndf.c): tests/aica/host_sndf.sh OLD_DIR NEW_DIR [SEEDS]
# The outputs (libsd calls, EE mirror after every status copy) must be identical per seed; the new tree also runs its
# --check build (no IRX2C-GMISS / IRX2C-DMISS line), and mutants of its store log must differ.
# IRX, BANKS: the disc's SNDFI.IRX and two original SE banks (se_obj_cmn.dat, se_obj_cmn_sonic.dat).
set -e
T=$(cd "$(dirname "$0")" && pwd); A=$(realpath "$1"); B=$(realpath "$2"); SEEDS=${3:-"1 2 3 4"}
IRX=${IRX:-$HOME/Desktop/game/PS2ROOT/MODULES/SNDFI.IRX}
U=${UNPACKED:-$B/assets/extracted/oneps2/unpacked}
BANKS=${BANKS:-"$U/2901_space.bin/sound_stage001.one.d/se_obj_cmn.dat $U/2901_space.bin/sound_stage001.one.d/se_obj_cmn_sonic.dat"}
O=$(mktemp -d); trap 'rm -rf $O' EXIT
bld() {   # TREE OUT [irx2c option] [sed on the generated C]
  local d=; grep -q iop_dm $1/src/aica/iop_rt.h && d=-DNEW_LOG; [ "$3" = --check ] && d="$d -DIOP_DM_CHECK"
  python3 $1/src/aica/tools/irx2c.py $IRX $2.c sndfi $3 2> /dev/null
  sed -i 's/^\(u8 sndfi_img\[[^]]*\]\) __attribute__((aligned(64)))/\1 __attribute__((aligned(64), section(".iopimg,\\"aw\\"#")))/' $2.c
  # null and stale voice pointers read IOP memory that is not mapped here: a zeroed page of their own
  sed -i 's/^#include "iop_rt.h"$/&\nextern u8 iop_low[];\n#undef MW\n#undef MH\n#undef MB\n#define LO_(a) ((a) - 0x20000000u >= 0x11000000u ? (void *)(iop_low + ((a) \& 0xFFFu)) : (void *)(uintptr_t)(a))\n#define MW(a) (*(u32 *)LO_((u32)(a)))\n#define MH(a) (*(u16 *)LO_((u32)(a)))\n#define MB(a) (*(u8 *)LO_((u32)(a)))/' $2.c
  if [ -n "$4" ]; then cp $2.c $2.0; sed -i "$4" $2.c; cmp -s $2.c $2.0 && { echo "mutant anchor not found: $4"; exit 1; }; fi
  awk '/^#define SH_MIN/{p=1} /^IMP\(sifman_7\)/{p=0} p' $1/src/aica/iop_env.c > $2.sif.c
  cc -O1 -w -fno-strict-aliasing -no-pie -fno-pie $d -I$1/src/aica -DSIFCOPY_SRC="\"$2.sif.c\"" $T/host_sndf.c $2.c -Wl,--section-start=.iopimg=0x20000000 -o $2
}
bld $A $O/a; bld $B $O/b; bld $B $O/chk --check
M=('s/{ MB(a) = (u8)v; DLOG(a); }/{ MB(a) = (u8)v; }/' 's/if (o < 12364u /if (o < 12316u /'
   's/\(s\[1\] = (u8)b;\) iop_dm\[[^;]*;/\1/' 's/k <= (u32)e \/ 28u/k < (u32)e \/ 28u/'
   's/if (i < 48u \&\& MB(NOTE(i))) n_note\[i\] = 1;//' 's/|| MB(VOICE(i) + 40)) n_voice\[i\] = 1;/) ;/' 's/^    n_used();$/    ;/'
   's/ | iop_dm\[(8972u + 44u \* (i)) >> 5\])/)/'
   's/if (!(\*(u32a \*)(n_flag + g) | \*(u32a \*)(iop_dm + FLAG_G + g))) continue;/if (!*(u32a *)(n_flag + g)) continue;/'
   's/\*(u32a \*)(n_flag + g) |= \*(u32a \*)(iop_dm + FLAG_G + g);/;/' 's/if (c) iop_dm\[FLAG_G + j\] = 1;//' 's/g <= (8972u + 47u \* 44u) >> 5; g += 4) o |=/g < 0; g += 4) o |=/')
for m in ${!M[@]}; do bld $B $O/m$m "" "${M[$m]}"; done
bld $B $O/chkm --check "${M[0]}"; $O/chkm 1000 1 $BANKS 2> /dev/null | grep -q IRX2C-DMISS && echo "check build reports a missing mark" || { echo "check build is blind"; exit 1; }
r=0
for s in $SEEDS; do
  $O/a ${FRAMES:-4000} $s $BANKS > $O/oa 2> $O/e; $O/b ${FRAMES:-4000} $s $BANKS > $O/ob 2> /dev/null; $O/chk ${FRAMES:-4000} $s $BANKS > $O/oc 2> /dev/null
  if cmp $O/oa $O/ob; then echo "sndf seed $s: identical ($(cat $O/e | sed 's/^host_sndf: //'), $(sort -u $O/ob | grep -c ^copy) different blocks)"; else echo "sndf seed $s: DIFFER"; diff $O/oa $O/ob | head -5; r=1; fi
  if grep -m3 IRX2C- $O/oc; then r=1; elif ! cmp $O/oa $O/oc; then echo "check build differs"; r=1; fi
done
for m in ${!M[@]}; do $O/a 4000 1 $BANKS > $O/oa 2> /dev/null; $O/m$m 4000 1 $BANKS > $O/om 2> /dev/null || true
  if cmp -s $O/oa $O/om; then echo "mutant $m IDENTICAL: test too weak: ${M[$m]}"; r=1; else echo "mutant $m differs as required"; fi; done
[ $r = 0 ] && echo "host_sndf: PASS" || echo "host_sndf: FAIL"; exit $r
