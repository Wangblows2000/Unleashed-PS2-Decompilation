#!/bin/sh
# Host check of 0x000E1400 and 0x000E1340 (src/game/asm_c/pad_*.cpp) against the translated originals. usage (from ports/dreamcast): sh tests/asm_c/test_padclear.sh
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_padclear: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TEST_TMP:-build}/test_padclear.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT
CXX="g++ -include stdint.h -O1 -w -fno-pie -no-pie -fno-strict-aliasing -Wl,-Ttext-segment=0x58000000"; L="000E1340 000E1400 000E1480 000E14B0 000E14D0"
printf '%s\n' 'func_000E1400 1 0 0 -' 'func_000E1480 1 0 0 -' 'func_000E14B0 1 0 0 -' 'func_000E14D0 1 0 0 -' 'func_0067ECC8 3 0 0 -' 'func_0067EB10 3 0 0 -' 'func_000E1340 2 0 0 -' > $T/masks.txt
for a in $L; do
  $PY tools/bin2asm.py $a > $T/a.cpp; MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $T/a.cpp $T/m_$a.cpp
  sed -i -e "s/func_\($(echo $L | sed 's/ /\\|/g')\)/orig_\1/g" -e 's/dummy; u8 frame/dummy; static u8 frame/' $T/m_$a.cpp; $CXX -c -o $T/m_$a.o $T/m_$a.cpp
done
cat > $T/h.cpp <<'C'
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern "C" { uint32_t dc_mips_argsp; void mips_bad_jump(const char *, uint32_t) { abort(); } void mips_trap_insn(const char *, const char *) { abort(); }
uint32_t func_0067ECC8(uint32_t d, uint32_t v, uint32_t n) { memset((void *)(uintptr_t)d, v, n); return d; } uint32_t func_0067EB10(uint32_t d, uint32_t s, uint32_t n) { memcpy((void *)(uintptr_t)d, (void *)(uintptr_t)s, n); return d; } uint32_t orig_000E1340(uint32_t, uint32_t), func_000E1340(uint32_t, uint32_t), orig_000E1400(uint32_t), func_000E1400(uint32_t); }
static uint8_t a[0x140], b[0x140], c[0x140];
int main() {
    for (int i = 0; i < 2000; i++) {
        for (int k = 0; k < 0x140; k++) a[k] = b[k] = rand() >> 8, c[k] = rand() >> 8;
        const uint32_t x = (uint32_t)(uintptr_t)a + 0x20, y = (uint32_t)(uintptr_t)b + 0x20, z = (uint32_t)(uintptr_t)c + 0x20;
        if (i & 1) orig_000E1340(x, z), func_000E1340(y, z); else orig_000E1400(x), func_000E1400(y);
        for (int k = 0; k < 0x140; k++) if (a[k] != b[k]) { printf("test_padclear: FAIL at %x: %x %x\n", k - 0x20, a[k], b[k]); return 1; }
    }
    puts("test_padclear: PASS"); return 0;
}
C
$CXX -o $T/x $T/h.cpp $T/m_*.o src/game/asm_c/pad_clear_000E1400.cpp src/game/asm_c/pad_copy_000E1340.cpp && $T/x
sed 's/i = 0xF4/i = 0xF0/' src/game/asm_c/pad_clear_000E1400.cpp > $T/n.cpp; $CXX -o $T/x $T/h.cpp $T/m_*.o $T/n.cpp src/game/asm_c/pad_copy_000E1340.cpp; if $T/x > /dev/null; then echo "test_padclear: negative control passed"; exit 1; fi
sed 's/< 0xE8/< 0xE4/' src/game/asm_c/pad_copy_000E1340.cpp > $T/n.cpp; $CXX -o $T/x $T/h.cpp $T/m_*.o $T/n.cpp src/game/asm_c/pad_clear_000E1400.cpp; if $T/x > /dev/null; then echo "test_padclear: negative control 2 passed"; exit 1; fi
