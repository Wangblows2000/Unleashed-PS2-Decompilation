#!/bin/sh
# Weak references of the VU1 / SD kernel files as the game compiles them (game flags: no DC_SD_TEST, no test hooks):
# every weak-undefined symbol of these objects must be defined by one of them or by gs_pvr.c / pvr_ta.c, or be in the
# allowlist below (references only taken behind an address test).  A weak object that is not linked reads as address 0,
# a TLB miss in the game (MMU on); the test builds (sdview / meshview / kdiff) run with the MMU off and cannot see it.
#   . ./env.sh && sh tests/vu1/weakchk.sh            -> "weakchk: OK (N weak references, all defined)" or the offenders
set -e
D=${WEAKCHK_DIR:-build-vu1/weakchk}
mkdir -p $D
F="$KOS_CFLAGS -Isrc -Isrc/platform -Isrc/pvr -DDC_RELEASE -g0"
SRC="src/platform/dc_sd.c src/platform/dc_sd_sh4.c src/platform/dc_vu1.c src/platform/dc_vu1_native.c src/platform/dc_vu1_native2.c
     src/platform/dc_vu1_native_sh4.c src/platform/dc_nnmesh.c"
DEF="src/pvr/gs_pvr.c src/pvr/pvr_ta.c"
# guarded references: name and where the address test is
ALLOW="__real_func_00523060 __real_func_0052CF60"   # dc_nnmesh.c: --wrap targets (the game's link defines them)
for f in $SRC $DEF; do kos-cc $F -c $f -o $D/$(basename $f .c).o; done
W=$(for f in $SRC; do sh-elf-nm $D/$(basename $f .c).o | awk '$1=="w"||$1=="v"{print $2}'; done | sort -u)
T=$(for f in $SRC $DEF; do sh-elf-nm $D/$(basename $f .c).o | awk 'NF==3 && $2 ~ /^[TDBRCGSVW]$/{print $3}'; done | sort -u)
bad=""; n=0
for s in $W; do
  n=$((n+1))
  echo "$T" | grep -qx "$s" && continue
  for a in $ALLOW; do [ "_$a" = "$s" ] && continue 2; done
  bad="$bad $s"
done
if [ -n "$bad" ]; then echo "weakchk: FAIL, weak-undefined in the game's link:$bad"; exit 1; fi
echo "weakchk: OK ($n weak references, all defined)"
