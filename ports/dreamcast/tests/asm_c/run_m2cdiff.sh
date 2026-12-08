#!/bin/sh
# Byte-exact differential test of a mips2c patch over random register / memory states (tests/asm_c/m2cdiff.cpp):
# the code-size sample (build-sh4/csz/list.txt, 308 units) translated by the reference and the patched translator,
# both rewritten identically for the host (m2cdiff_gen.py), compiled with g++ -O1, linked into one binary and run
# side by side from identical states; any difference in outcome, return value, call trace, memory, MIPS frame or
# dc_* globals fails.
# usage (from ports/dreamcast): nice -n 10 tools/memguard.sh 2000 sh tests/asm_c/run_m2cdiff.sh A_DIR B_DIR [SEEDS] [FILTER]
#   A_DIR / B_DIR: tools/prof/csz_m2c.py outputs (same masks and MIPS2C_* env), e.g. build-sh4/csz4/base build-sh4/csz4/p1
#   M2CDIFF_OUT (default build-sh4/m2cdiff/<basename A>-<basename B>), M2CDIFF_PSDATA (default build/psdata.bin)
#   Only units the two translators emit differently are compared (M2CDIFF_ALL=1: all). Host objects are cached by
#   content (build-sh4/m2cdiff/cache-O1), shared between comparisons.
#   negative control: B_DIR = a non-equivalent variant (e.g. tools/prof/csz_attr.sh zext) must FAIL
#   M2CDIFF_SELF=1: run A against itself (determinism control of the harness)
#   M2CDIFF_VIEW=<file of `callee ni nf [argsp]`>: callee view for patches that narrow call sites (argument masks):
#     such a callee's stubs record only the arguments it reads and dc_mips_argsp only when argsp = 1 (mask column 4);
#     the final dc_mips_argsp is then not compared (selective publication). Definitions may differ by a class-wise
#     parameter prefix (both variants get the same argument vectors).
#   M2CDIFF_S1=1: both variants poison the caller-saved argument registers after every call (MIPS convention:
#     undefined after a call; src/prof/patches/argmask_clobber.patch) -- proves a narrowing exact under it
#   M2CDIFF_DUMP=1: print the call-trace words around the first difference
set -e
cd "$(dirname "$0")/../.."
A=$1; B=$2; N=${3:-200}; FILT=${4:-}
O=${M2CDIFF_OUT:-build-sh4/m2cdiff/$(basename $A)-$(basename $B)}; C=build-sh4/m2cdiff/cache-O1; mkdir -p $O/oA $O/oB $C
python3 tests/asm_c/m2cdiff_gen.py $A $B $O
CXX="g++ -O1 -w -fno-pie -fno-strict-aliasing -fno-exceptions -fno-rtti -Itests/asm_c"
awk '{print $3}' $O/build.txt | sort -u | xargs -P ${M2CDIFF_JOBS:-2} -I{} sh -c "[ -s $C/{}.o ] || { $CXX -c $O/src/{}.cpp -o $C/{}.tmp.o && mv $C/{}.tmp.o $C/{}.o || echo 'm2cdiff: compile failed: {}'; }"
rm -f $O/oA/*.o $O/oB/*.o
while read v u h names; do
  r=""; for n in $(echo $names | tr , ' '); do r="$r --redefine-sym $n=${v}_$n"; done
  objcopy $r $C/$h.o $O/o$v/$u.o
done < $O/build.txt
$CXX -c $O/stubs.cpp -o $O/stubs.o
$CXX -c $O/tab.cpp -o $O/tab.o
$CXX -c tests/asm_c/m2cdiff.cpp -o $O/m2cdiff.o
g++ -no-pie -Wl,-Ttext-segment=0x58000000 $O/m2cdiff.o $O/tab.o $O/stubs.o $O/oA/*.o $O/oB/*.o -o $O/m2cdiff
M2CDIFF_PSDATA=${M2CDIFF_PSDATA:-build/psdata.bin} $O/m2cdiff $N $FILT
