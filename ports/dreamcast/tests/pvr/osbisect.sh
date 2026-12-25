#!/bin/bash
# osbisect.sh NAME FROM TO : which part of gs_pvr.c gives other list entries at -Os?  Lines FROM..TO at -O2, the rest at -Os (the pragmas in the file are left out);
# the hashes of pvrtest_adc's lists against o2.txt, those of a run of the plain -O2 build (OUT=... tools/run_flycast.sh build-pvr/pvrtest_adc.elf 200 'PVRADC: done', its PVRADC lines).
# Before: make -C tests/pvr $PWD/build-pvr/pvrtest_adc.elf.  T: directory for the output, with o2.txt in it.
cd "$(dirname "$0")/../.."; . ./env.sh; B=build-pvr; T=${T:?}; k=$1
python3 - "$@" <<'P'
import sys
L=[l if not l.startswith('#pragma GCC p') and not l.startswith('#pragma GCC opt') else '' for l in open('src/pvr/gs_pvr.c').read().split('\n')]
a,b=int(sys.argv[2])-1,int(sys.argv[3])-1
L[b]+='\n#pragma GCC pop_options'; L[a]='#pragma GCC push_options\n#pragma GCC optimize("O2")\n'+L[a]
open('src/pvr/bis_%s.c'%sys.argv[1],'w').write('\n'.join(L))
P
kos-cc $KOS_CFLAGS -DDC_NOSTATS -Isrc -Isrc/pvr -Isrc/platform -I$B -g0 -w -Os -c src/pvr/bis_$k.c -o $T/$k.o; rm src/pvr/bis_$k.c
kos-cc -o $T/$k.elf $B/obj/adc_t_adc.o $T/$k.o $B/obj/rel/pvr_ta.o $B/obj/dma.o $B/obj/adc_pack.o -lm
FLYCAST_PRIO=0 OUT=$T/run_$k WALL=150 TMO=200 timeout 300 tools/run_flycast.sh $T/$k.elf 200 'PVRADC: done' > $T/rf_$k.txt 2>&1
grep -a '^PVRADC' $T/run_$k/serial.txt > $T/$k.txt; echo "$k lines $(wc -l < $T/$k.txt) differ from O2: $(diff $T/$k.txt $T/o2.txt | grep -c '^<')"
