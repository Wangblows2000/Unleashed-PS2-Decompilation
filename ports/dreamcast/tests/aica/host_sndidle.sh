#!/bin/bash
# Ticks of the sound thread left out while idle (iop_env.c settle / idle_look / iop_event, irx2c.py sndfi_idle): the translated driver with
# all its ticks against the driver with them left out. Same: every libsd call with its time, the status block at each look of the EE,
# the RPC replies.   usage: tests/aica/host_sndidle.sh [SEEDS]    IRX, BANKS as in host_sndf.sh
set -e
cd "$(dirname "$0")/../.."; IRX=${IRX:-$HOME/Desktop/game/PS2ROOT/MODULES/SNDFI.IRX}; U=${UNPACKED:-assets/extracted/oneps2/unpacked}/2901_space.bin/sound_stage001.one.d
BANKS=${BANKS:-"$U/se_obj_cmn.dat $U/se_obj_cmn_sonic.dat"}; O=$(mktemp -d); trap 'rm -rf $O' EXIT
python3 src/aica/tools/irx2c.py $IRX $O/g.c sndfi 2> /dev/null; python3 tests/aica/host_sndidle.py $O
sed -i 's/^\(u8 sndfi_img\[[^]]*\]\) __attribute__((aligned(64)))/\1 __attribute__((aligned(64), section(".iopimg,\\"aw\\"#")))/' $O/g.c
sed -i 's/^#include "iop_rt.h"$/&\nextern u8 iop_low[];\n#undef MW\n#undef MH\n#undef MB\n#define LO_(a) ((a) - 0x20000000u >= 0x11000000u ? (void *)(iop_low + ((a) \& 0xFFFu)) : (void *)(uintptr_t)(a))\n#define MW(a) (*(u32 *)LO_((u32)(a)))\n#define MH(a) (*(u16 *)LO_((u32)(a)))\n#define MB(a) (*(u8 *)LO_((u32)(a)))/' $O/g.c
C="cc -O1 -w -fno-strict-aliasing -no-pie -fno-pie -DNEW_LOG -Isrc/aica"; $C -c $O/g.c -o $O/g.o
for k in 0 1; do $C -DSKIP=$k -DSIFCOPY_SRC="\"$O/sif.inc\"" -DSKIPSRC="\"$O/skip.inc\"" $O/t.c $O/g.o -Wl,--section-start=.iopimg=0x20000000 -o $O/t$k; done
for s in ${1:-1 2 3 4}; do
  for k in 0 1; do $O/t$k 3000 $s $BANKS > $O/o$k; done
  cmp $O/o0 $O/o1 || { echo "host_sndidle: seed $s DIFFERS"; exit 1; }
done
echo "host_sndidle: PASS"
