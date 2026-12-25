#!/bin/sh
# Host check of the CSD scene step 0x00287070 and draw 0x002875F0 (src/game/asm_c/csd_scene_*.cpp, csd_lists.h) against the original binary, as
# test_hot.sh; callees recorded, and they change the scene's clock between the reads. Negative controls must FAIL.
# usage (from ports/dreamcast): sh tests/asm_c/test_csdlists.sh
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_csdlists: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TEST_TMP:-build}/test_csdlists.XXXXXX); trap 'rm -rf $T' EXIT
printf '%s\n' 'func_00287070 8 8 0 -' 'func_002875F0 8 8 0 -' 'func_000FEA60 1 0 0 -' 'func_0027F570 0 0 0 -' 'func_0027F580 1 0 0 -' 'func_0027F5D0 1 0 0 -' 'func_00280F70 1 0 0 -' 'func_00282810 1 0 0 -' \
  'func_00282BD0 1 0 0 -' 'func_002884B0 2 0 0 -' 'func_002896A0 6 1 0 -' 'func_0028C0A0 4 0 0 -' 'func_002864C0 1 0 0 -' 'func_00286520 1 0 0 -' > $T/masks.txt
CXX="g++ -I$T -Isrc/game/asm_c -ffp-contract=off -O1 -w -fno-pie -no-pie -fno-strict-aliasing -frounding-math"
echo 'typedef unsigned u32; typedef int s32; typedef unsigned long long u64; typedef float f32;' > $T/common.h
for a in 00287070 002875F0 002864C0 00286520; do
  $PY tools/bin2asm.py $a > $T/a.cpp; MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $T/a.cpp $T/m_$a.cpp
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' -e 's/func_00287070/orig_00287070/g' -e 's/func_002875F0/orig_002875F0/g' -e '1i extern "C" unsigned char *h_frame(unsigned);' $T/m_$a.cpp
  $CXX -c -o $T/m_$a.o $T/m_$a.cpp
done
$CXX -c -o $T/h.o tests/asm_c/test_csdlists.cpp
D=src/game/asm_c
cat $D/csd_lists.h $D/csd_scene_step_00287070.cpp $D/csd_scene_draw_002875F0.cpp | grep -v '^#include "csd\|^#pragma' > $T/n.cpp
run() { sed 's/volatile u32 \(it\|e\) = /static volatile u32 \1; \1 = /' $1 > $T/r.cpp; $CXX -o $T/x $T/*.o $T/r.cpp && $T/x; }   # static: their addresses go out in 32 bits
run $T/n.cpp
neg() {   # neg NAME SED-EXPR
  sed "$2" $T/n.cpp > $T/mut.cpp; if cmp -s $T/n.cpp $T/mut.cpp; then echo "test_csdlists: negative control ($1) did not apply"; exit 1; fi
  rm -f $T/mut.out; if run $T/mut.cpp > $T/mut.out; then echo "test_csdlists: negative control passed: the test cannot see a wrong $1"; exit 1; fi
  [ -s $T/mut.out ] || { echo "test_csdlists: negative control ($1) did not run"; exit 1; }
  echo "test_csdlists: negative control ($1) FAILs as required"
}
neg "observer slot" 's/around(s, 0x14, s + 0x40)/around(s, 0x18, s + 0x40)/'
neg "removal of a callback" 's/if (!keep)/if (keep)/'
neg "removed node" 's/e = at;/e = it;/'
neg "end of forward play" 's/!(F(s + 0x90) < F(s + 0xA0))/F(s + 0x90) > F(s + 0xA0)/'
neg "end of backward play" 's/F(s + 0x90) <= F(s + 0x9C)/F(s + 0x90) < F(s + 0x9C)/'
neg "track version" 's/>= 3/>= 2/'
neg "track tables" 's/tb = W(t + 0x10)/tb = W(t + 0xC)/'
neg "parent" 's/if (p) par/if (0) par/'
neg "clock's sign of zero" 's/0.0f + at + step/at + step/'
neg "clock's bounds" 's/!(to <= hi) ? hi : to < lo ? lo : to/to < lo ? lo : !(to <= hi) ? hi : to/'
neg "stopped clock" 's/if (!W(s + 0xB0))/if (1)/'
neg "element without a part" 's/if (W(held(it + 0x14) + 0x14)) func/func/'
neg "draw's list" 's/around(s, 0x20, s + 0x70)/around(s, 0x20, s + 0x60)/'
neg "draw without an id" 's/v ? W(v + 0xC) : 0/v ? W(v + 0xC) : 1/'
neg "scene without data" 's/if (!W(s + 0xC)) return 0;/if (!W(s + 0xC)) { observers(s, 0x14); return 0; }/'
