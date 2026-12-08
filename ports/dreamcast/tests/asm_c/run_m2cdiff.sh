#!/bin/sh
# Byte-exact differential test of a mips2c patch over random register / memory states (tests/asm_c/m2cdiff.cpp):
# the code-size sample (build-sh4/csz/list.txt, 308 units) translated by the reference and the patched translator,
# both rewritten identically for the host (m2cdiff_gen.py), compiled with g++ -O2, linked into one binary and run
# side by side from identical states; any difference in outcome, return value, call trace, memory, MIPS frame or
# dc_* globals fails.
# usage (from ports/dreamcast): nice -n 10 tools/memguard.sh 2000 sh tests/asm_c/run_m2cdiff.sh A_DIR B_DIR [SEEDS] [FILTER]
#   A_DIR / B_DIR: tools/prof/csz_m2c.py outputs (same masks and MIPS2C_* env), e.g. build-sh4/csz4/base build-sh4/csz4/p1
#   M2CDIFF_OUT (default build-sh4/m2cdiff/<basename A>-<basename B>), M2CDIFF_PSDATA (default build/psdata.bin)
#   negative control: B_DIR = a non-equivalent variant (tools/prof/csz_attr.sh zext) must FAIL
set -e
cd "$(dirname "$0")/../.."
A=$1; B=$2; N=${3:-200}; FILT=${4:-}
O=${M2CDIFF_OUT:-build-sh4/m2cdiff/$(basename $A)-$(basename $B)}; mkdir -p $O/oA $O/oB
python3 tests/asm_c/m2cdiff_gen.py $A $B $O
CXX="g++ -O2 -w -fno-pie -fno-strict-aliasing -fno-exceptions -fno-rtti -Itests/asm_c"
for v in A B; do
  ls $O/$v | xargs -P 2 -I{} sh -c "[ $O/o$v/{}.o -nt $O/$v/{} ] || $CXX -c $O/$v/{} -o $O/o$v/{}.o || echo 'm2cdiff: compile failed: $v/{}'"
done
$CXX -c $O/stubs.cpp -o $O/stubs.o
$CXX -c $O/tab.cpp -o $O/tab.o
$CXX -c tests/asm_c/m2cdiff.cpp -o $O/m2cdiff.o
g++ -no-pie -Wl,-Ttext-segment=0x58000000 $O/m2cdiff.o $O/tab.o $O/stubs.o $O/oA/*.o $O/oB/*.o -o $O/m2cdiff
M2CDIFF_PSDATA=${M2CDIFF_PSDATA:-build/psdata.bin} $O/m2cdiff $N $FILT
