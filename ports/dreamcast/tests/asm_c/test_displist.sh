#!/bin/sh
# Host check of the displayer list walk (src/pvr/dc_gfx_policy.c, func_000D2E10 with DisplayerBase_vfunc01 = 0x000D28B0 in place)
# against tools/bin2asm.py + tools/mips2c.py of SLUS_218.46 (needs ../../orig and the rabbitizer venv, as gamelink).
# Negative controls must FAIL.  usage (from ports/dreamcast): sh tests/asm_c/test_displist.sh   (KEEP=1 keeps the dir)
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_displist: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d build/test_displist.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT   # on disk (/tmp is RAM)
CXX="g++ -O1 -w -fno-pie -no-pie -fno-strict-aliasing -Wl,-Ttext-segment=0x58000000"
for a in 000D2E10 000D28B0; do
  $PY tools/bin2asm.py $a > $T/a_$a.cpp
  MIPS2C_TRACE=0 python3 tools/mips2c.py $T/a_$a.cpp $T/m_$a.cpp
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' \
         -e '1i extern "C" unsigned char *h_frame(unsigned);' $T/m_$a.cpp
  $CXX -c -o $T/m_$a.o $T/m_$a.cpp
done
$CXX -c -o $T/h.o tests/asm_c/test_displist.cpp
# host stand-ins for the console headers the file includes
mkdir -p $T/inc/arch $T/inc/kos
echo 'static inline unsigned long long timer_us_gettime64(void) { return 0; } static inline unsigned long long timer_ns_gettime64(void) { return 0; }' > $T/inc/arch/timer.h
echo '#include <stdio.h>
#define dbgio_printf printf' > $T/inc/kos/dbgio.h
echo 'typedef int irq_mask_t; static inline int irq_disable(void) { return 0; } static inline void irq_restore(int m) { (void)m; }' > $T/inc/kos/irq.h
CC="gcc -O1 -w -fno-pie -fno-strict-aliasing -DDC_NOSTATS -I $T/inc -I src/pvr -I src/platform"
$CC -c -o $T/ptmf.o src/platform/dc_ptmf.c
echo '#include "dc_gfx_policy.h"
dc_gfx_stats_t dc_gfx_stats;' > $T/st.c; $CC -c -o $T/st.o $T/st.c
build() {   # build SOURCE OUT
  $CC -ffunction-sections -c -o $T/pol.o $1 -I src/pvr -I src/platform
  $CXX -Wl,--gc-sections -Wl,--wrap=DisplayerBase_vfunc01 -o $2 $T/h.o $T/m_*.o $T/ptmf.o $T/st.o $T/pol.o
}
sed 's|"\.\./platform/|"|' src/pvr/dc_gfx_policy.c > $T/pol.c   # includes found by -I
build $T/pol.c $T/t
$T/t
neg() {   # neg NAME SED-EXPR: the mutant must fail
  sed "$2" $T/pol.c > $T/mut.c
  if cmp -s $T/pol.c $T/mut.c; then echo "test_displist: negative control ($1) did not apply"; exit 1; fi
  if build $T/mut.c $T/m && ! $T/m > $T/mut.out; then echo "test_displist: negative control ($1) FAILs as required"
  else echo "test_displist: negative control passed: the test cannot see a wrong $1"; exit 1; fi
}
# no control for the linked-address compare of 0x000D28B0: without it the call goes through disp_resolve to the same function, only slower
neg "list flag" 's/    if (rd32(a0 + 4) & 1) return 0;//'
neg "node flag" 's/        if (rd32(n + 4) & 1) continue;//'
neg "run counter of a new key" 's/k != last ? 0 : rd32(D_LIST_RUN) + 1/rd32(D_LIST_RUN) + 1/'
neg "run counter kept locally" 's/k != last ? 0 : rd32(D_LIST_RUN) + 1/k != last ? 0 : 1/'
neg "owner flags" 's/(own + 4) & 0x11)/(own + 4) \& 1)/'
neg "this delta" 's/own + rd32(d + 0x1C), vo/own, vo/'
neg "virtual member" 's/if ((int32_t)vo >= 0) f = /if (0) f = /'
neg "owner flags in the walk" 's/(own + 4) \& 0x11) continue;/(own + 4) \& 1) continue;/'
neg "near pass of a chip" 's/>= 0) != near;/>= 0) == near;/'
neg "chip that is hidden" 's/return !c\[0x28\] || /return /'
neg "chip of the draw distance" 's/dc_nncull_chip = chip ? own : 0;/dc_nncull_chip = 0;/'
neg "chip to come, node flag" 's/if (i == n || (rd32(d + 4) \& 1) || /if (i == n || /'
neg "chip to come, owner flags" 's/ != VT_CSTAGECHIP || (\*(volatile uint16_t \*)(uintptr_t)(o + 4) & 0x11)) continue;/ != VT_CSTAGECHIP) continue;/'
neg "chip to come, idle" 's/0x00113570u) || chip_idle(o, g)) continue;/0x00113570u)) continue;/'
neg "chip to come, pass" 's/if (!IS_FN(g, func_00113570, 0x00113570u) || chip_idle/if (chip_idle/'
neg "chip to come, class of the node" 's/        if ((f != (uint32_t)(uintptr_t)DisplayerBase_vfunc01 \&\& f != DISP_BASE_V1) || rd32(d + 0x1C)/        if (rd32(d + 0x1C)/'
