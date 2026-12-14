#!/bin/sh
# Host test of the mips_resolve memo (tests/asm_c/test_resolve_memo.c) over the real linked game.
# usage (ports/dreamcast): sh tests/asm_c/test_resolve_memo.sh [HEADER] [FNPTR_C] [ELF]
#   HEADER   default src/platform/dc_resolve_memo.h (build-sh4/perf/rmemo/b/... before the patch lands)
#   FNPTR_C  default build/game/fnptr.c (game_funcs = PS2 -> SH-4 function, game_fnptr = code pointers in data)
#   ELF      default build/unleashed.elf (SH-4 addresses of the game functions; must be the link of FNPTR_C)
# Runs the real header (PASS expected) and mutants (FAIL expected): the lookup ignores the key; for the 2-way header also
# a way-1 hit returning way 0's function and a move to way 1 that stores the new function under the moved key.
cd "$(dirname "$0")/../.."
export LC_ALL=C   # sort order = join order
H=${1:-src/platform/dc_resolve_memo.h}; FC=${2:-build/game/fnptr.c}; E=${3:-build/unleashed.elf}
O=${TMPDIR:-/tmp}/rmemo_test.$$; mkdir -p $O
/opt/toolchains/sh-elf/bin/sh-elf-nm --defined-only $E | awk '{print $3, $1}' | sed 's/^_//' | sort > $O/syms.txt
sed -n '/game_funcs\[\] = {/,/^};/p' $FC | sed -n 's/^ *{0x\([0-9A-Fa-f]*\)u, \([A-Za-z_0-9]*\)},.*/\2 \1/p' | sort > $O/funcs.txt
sed -n '/game_fnptr\[\] = {/,/^};/p' $FC | sed -n 's/^ *{0x[0-9A-Fa-f]*u, \([A-Za-z_0-9]*\)},.*/\1/p' | sort > $O/fnptr.txt
join $O/funcs.txt $O/syms.txt | awk '{print "G", $2, $3}' > $O/data.txt
join $O/fnptr.txt $O/funcs.txt | awk '{print "P", $2, 0}' >> $O/data.txt
echo "test_resolve_memo: $(grep -c '^G' $O/data.txt) game functions with SH-4 addresses ($(wc -l < $O/funcs.txt) in game_funcs), $(grep -c '^P' $O/data.txt) fnptr words ($(wc -l < $O/fnptr.txt) entries)"
rc=0
cc -O2 -Wall -DRMEMO_HDR="\"$(cd "$(dirname $H)" && pwd)/$(basename $H)\"" tests/asm_c/test_resolve_memo.c -o $O/t && $O/t $O/data.txt || rc=1
MUTS="1"; grep -q RMEMO_SETS $H && MUTS="1 2 3"   # 2 and 3 need the 2-way header
for m in $MUTS; do
  case $m in 1) what="key ignored";; 2) what="way-1 hit returns way 0's function";; 3) what="move stores the new function under the moved key";; esac
  cc -O2 -Wall -DMUTANT=$m -DRMEMO_HDR="\"$(cd "$(dirname $H)" && pwd)/$(basename $H)\"" tests/asm_c/test_resolve_memo.c -o $O/m && \
    { if $O/m $O/data.txt | tail -n 1 | grep -q FAIL; then echo "test_resolve_memo: mutant $m ($what) FAILs as required"; else echo "test_resolve_memo: mutant $m ($what) passed: the test cannot see wrong hits"; rc=1; fi; }
done
rm -rf $O
exit $rc
