#!/bin/bash
# world.sh TREE NM RUNDIR DUMP STEPS [FUNC...]   host only; needs the ELF (EE_ELF).  Physics steps with real shapes instead of random calls.
# From RUNDIR/DUMP.ram on, STEPS world steps (0x5DDB70, 1/30 s) are run by the EE's own words.  At every call of FUNC (hex, 6 digits; natives of TREE's
# src/game/asm_c 0x55xxxx-0x63xxxx and dc_island.c) the native runs too, from the same registers and memory: all written words and v0 are compared, the
# EE's result goes on.  A FUNC inside another chosen FUNC is not looked at; calls out of a native go to the EE's words.
# NM: symbols of the build the dump is of (nm ELF; code addresses in the heap).  BODIES=1: free bodies after each step.  NEXT=DUMP2: after STEPS every word
# the EE wrote against that dump (0x874524 counts the updates): what the console build's own step left.
# Not seen: the SH-4 build itself (compiler, fmac, alignment, stack) but through NEXT; what the game does between two steps.
set -e; H=$(cd "$(dirname "$0")" && pwd); T=$(cd "$1" && pwd); export EE_ELF=${EE_ELF:-$(cd $T/../.. && pwd)/orig/SLUS_218.46}; NM=$(realpath "$2"); RUN=$(realpath "$3"); D=$4; N=$5; shift 5
O=${EE_OUT:-$(mktemp -d /dev/shm/eeworld.XXXX)}; mkdir -p $O/no; cd $O
F="-O1 -w -fno-pie -fno-strict-aliasing -frounding-math -ffp-contract=off -fno-delete-null-pointer-checks"
if [ ! -x world ]; then
  cp $H/emu.h $H/micro.h .; sed -nE 's/^([0-9a-f]{8}) [Tt] _*(wrap_)?func_00([0-9A-F]{6})$/\1 \3/p' $NM | sort > nat.txt
  for f in $(ls $T/src/game/asm_c/*.cpp | grep -E "_00(5[5-9A-F]|6[0-3])[0-9A-F]{4}\.cpp"); do g++ $F "-DRMEMO_LOCK()=" "-DRMEMO_UNLOCK()=" -c -o no/$(basename $f .cpp).o $f; done
  sed 's/__builtin_expect((int32_t)(a << 1 | a) < 0, 1)/0/' $T/src/platform/dc_island.c > no/dc_island.c; gcc $F -I$T/src/platform -c -o no/dc_island.o no/dc_island.c
  : > defs.txt; for o in no/*.o; do nm $o | awk '$2=="T"{print $3}' | grep -E "^(__wrap_)?func_00[0-9A-F]{6}$" | sed -E 's/^(.*func_00)(.*)$/\1\2 nat_\2/' > r.tmp || true; sed 's/.* nat_//' r.tmp >> defs.txt; objcopy --redefine-syms=r.tmp $o; done
  nm no/*.o | awk '$1=="U"{print $2}' | grep -E "^(__real_|__wrap_)?func_00[0-9A-F]{6}$" | sort -u | while read s; do printf '.globl %s\n%s: movl $0x%s,%%r11d\n jmp shim\n' $s $s ${s##*func_}; done > stubs.s
  { sed 's/.*/void nat_&();/' defs.txt; echo 'static const struct{unsigned a;void*f;} NAT[]={'; sed 's/.*/{0x&,(void*)nat_&},/' defs.txt; echo '};'; } > nattab.h
  python3 $H/world_gen.py; gcc $F -O2 -DMICRO -I. -I$T/src/platform -c -o world_emu.o world_emu.c; gcc -c -o stubs.o stubs.s
  g++ -no-pie -Wl,-Ttext-segment=0x58000000 -o world world_emu.o stubs.o no/*.o -lm -lpthread
fi
if [ -n "$NEXT" ]; then python3 $H/world_mem.py $RUN $NEXT; mv mem.bin next.bin; export NEXT=next.bin; fi
python3 $H/world_mem.py $RUN $D; ./world $N "$@"
[ -n "$EE_OUT" ] || rm -rf $O
