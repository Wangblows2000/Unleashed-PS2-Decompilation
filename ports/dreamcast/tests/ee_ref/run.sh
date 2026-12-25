#!/bin/bash
# run.sh TEST [RUNS]   host only; needs a tree whose build/game and build/vu0 exist (EE_TREE) and the ELF (EE_ELF)
# natives    src/game/asm_c natives against the original words, random calls (pointers typed when first used)
# funcs      translated functions with COP2 code (cop2_funcs.txt and what they call) against the words, VU0 micro programs included
# calls      FUNC... [-- CALLEE...]: any translated function, its calls and their arguments compared (RUNS=300; see calls.py; NOSALT=1: stubs return pointers only; KIM=6: small integers below 6, not 4; BIGF=1: a quarter of the floats up to 3e7)
# vflive     the same run with other initial VF / ACC: does a function depend on registers it did not write
# micro      VU0 micro programs: generated C against the interpreter of the pairs (stalls, flags, Q latency)
# cop2 / fpu every distinct COP2 / FPU word: mips2c's C against the reference; fpu also prints static facts
set -e; PY=${EE_PY:-$HOME/src/venv/bin/python}   # with rabbitizer (tools/bin2asm.py)
H=$(cd "$(dirname "$0")" && pwd); export EE_TREE=${EE_TREE:-$(cd $H/../.. && pwd)}; export EE_ELF=${EE_ELF:-$(cd $EE_TREE/../.. && pwd)/orig/SLUS_218.46}
O=${EE_OUT:-$(mktemp -d /dev/shm/eeref.XXXX)}; mkdir -p $O; cd $O
C="-O1 -w -frounding-math -ffp-contract=off -fno-strict-aliasing -fno-pie -I$H -I$O"; L="-no-pie -Wl,-Ttext-segment=0x58000000"; V=$EE_TREE/build/vu0/gen; P=$EE_TREE/src/platform
vu0() { for f in 00 tab; do gcc -O1 -w -frounding-math -ffp-contract=off -fno-pie -I$P -c -o vu0_$f.o $V/vu0_gen_$f.c; done; }
case $1 in
natives) $PY $H/natives.py; gcc -DFP $C -c -o emu.o $H/emu.c; gcc -w -fno-pie -c -o st.o $H/stubs_natives.c; mkdir -p nat
  for n in $(grep -o 'func_[0-9A-F]*' tabf.h | sort -u); do s=$(ls $EE_TREE/src/game/asm_c/*_${n#func_}.cpp)   # locals whose address is handed on must lie below 4 GB
    sed -E 's/^( +)struct \{(.*)\} w __attr/\1static struct {\2} w __attr/' $s > nat/$n.cpp; g++ $C -I$EE_TREE/src/game/asm_c -c -o nat/$n.o nat/$n.cpp; done
  g++ $L -o t emu.o st.o nat/*.o -lm; ./t ${2:-30000}; ALIAS=1 ./t ${2:-30000};;
funcs) $PY $H/cop2_funcs.py; vu0; gcc -DMICRO $C -I$P -c -o emu.o $H/emu.c; gcc -w -fno-pie -c -o st.o m/stubs.c; g++ $L -o t emu.o st.o vu0_*.o m/0*.o -lm; ./t ${2:-1500} $3;;   # a third argument: one function
calls) shift; $PY $H/calls.py "$@"; for f in "$@"; do [ $f = -- ] && break; ./t ${RUNS:-300} $f; done;;
vflive) $PY $H/vflive.py; vu0; gcc -DFP -DVFLIVE -DMICRO $C -I$P -c -o emu.o $H/emu.c; g++ $L -o t emu.o vu0_*.o -lm; ./t ${2:-1500};;
micro) vu0; gcc $C -I$P -o t $H/micro_t.c vu0_*.o -no-pie -lm; ./t ${2:-100000};;
cop2) $PY $H/insn.py > w.c; gcc $C -no-pie -o t w.c -lm; ./t ${2:-1000};;
fpu) $PY $H/fpscan.py; $PY $H/fpins.py > w.c; gcc $C -no-pie -o t w.c -lm; ./t ${2:-1000};;
*) sed -n 2,10p $0; exit 1;;
esac
[ -n "$EE_OUT" ] || rm -rf $O
