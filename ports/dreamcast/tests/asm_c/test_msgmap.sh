#!/bin/sh
# Message dispatch natives (src/platform/dc_msgmap.c: 0x10C1A0 with 0x10C6C0, 0x1BC3A0, 0x178AA0, 0x169BE0) == the translated originals:
# calls with their arguments, results and memory, over random maps that are cleared and built again at the same addresses; mutants.
# usage (from ports/dreamcast): sh tests/asm_c/test_msgmap.sh
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_msgmap: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TEST_TMP:-build}/test_msgmap.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT
for a in 0010C1A0 0010C6C0 001BC3A0 00178AA0 00169BE0; do echo "func_$a 3 0 0 -"; done > $T/masks.txt
for r in 00681890 00539B80 001BC4E0 00178BE0 00169D10; do echo "func_$r 2 0 0 -"; done >> $T/masks.txt; echo "func_000FAF80 1 0 0 -" >> $T/masks.txt
for a in 0010C1A0 0010C6C0 001BC3A0 00178AA0 00169BE0; do
  $PY tools/bin2asm.py $a > $T/a_$a.cpp
  MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $T/a_$a.cpp $T/m_$a.cpp
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' -e '1i extern "C" unsigned char *h_frame(unsigned);' $T/m_$a.cpp
done
echo 'typedef unsigned u32; typedef int s32; typedef unsigned long long u64; typedef float f32;' > $T/common.h
C="-I$T -ffp-contract=off -O1 -w -fno-pie -fno-strict-aliasing"; L="-no-pie -Wl,-Ttext-segment=0x58000000"
for f in $T/m_*.cpp; do g++ $C -c -o ${f%.cpp}.o $f; done
gcc $C -c -o $T/t.o tests/asm_c/test_msgmap.c
one() { gcc $C -include tests/asm_c/msgmap_lock.h -c -o $T/n.o $1 && g++ $L -o $T/x $T/t.o $T/n.o $T/m_*.o; }
S=src/platform/dc_msgmap.c
one $S; timeout 100 $T/x ${RUNS:-4000}
bad=0; n=0
mut() { n=$((n+1)); sed "$2" $S > $T/mut.c; if cmp -s $S $T/mut.c; then echo "mutant did not apply: $1"; bad=1; return; fi
  one $T/mut.c; if timeout 100 $T/x ${RUNS:-4000} > $T/mut.log 2>&1; then echo "NOT CAUGHT: $1"; bad=1; fi; }
mut "clear does not drop"        's/if ((e->map & ~15u) == map) e->map = 0;/;/'
mut "clear drops way 0 only"     's/e < mm + 2 \* SETS; e++/e < mm + 2 * SETS; e += 2/'
mut "interrupted walk kept"      's/if (gen == mm_gen)/if (1)/'
mut "overlay type kept"          's/ && type < OVL_LO//'
mut "overlay map kept"           's/if (map < OVL_LO && /if (/'
mut "overlay handler kept"       's/if (vt - OVL_LO.*goto out;.*/;/'
mut "type not compared"          's/ || e->type != type) continue/) continue/'
mut "map not compared"           's/(m & ~15u) != map || e->type/e->type/'
mut "equal name goes right"      's/name(type)) < 0) n/name(type)) <= 0) n/'
mut "above taken as found"       's/ && strcmp(name(type), name(W(at + 0xC))) >= 0//'
mut "older entry loses handler"  's/e\[1\].h = e\[0\].h; //'
mut "no default type"            's/if (!type) type = 0x0076C580u;//'
mut "disabled object"            's/B(self) || !map/!map/'
mut "count"                      's/WV((guard) + 4) + 1/WV((guard) + 4)/'
mut "base class map"             's/0x0087FDB0u/0x0087FD50u/'
mut "state machine object"       's|((self) + 0x178, msg))|((self), msg))|'
echo "$n mutants"; [ $bad = 0 ] && echo "test_msgmap: PASS" || { echo "test_msgmap: FAIL"; exit 1; }
