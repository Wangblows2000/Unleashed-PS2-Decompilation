#!/bin/sh
# Host check of src/platform/dc_ps2mem.c (dc_ps2_memcpy, the src/game/sdk_map.txt alias of the PS2 libc memcpy
# 0x0067EB10) against the original: tools/bin2asm.py + tools/mips2c.py of SLUS_218.46 (needs ../../orig and the
# rabbitizer venv, as gamelink), tests/asm_c/test_ps2mem.c. Negative controls must FAIL.
# usage (from ports/dreamcast): sh tests/asm_c/test_ps2mem.sh   (KEEP=1 keeps the build dir)
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_ps2mem: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d build/test_ps2mem.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT   # on disk (/tmp is RAM)
$PY tools/bin2asm.py 0067EB10 > $T/a.cpp
MIPS2C_TRACE=0 python3 tools/mips2c.py $T/a.cpp $T/m.cpp
sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 frame[\1];/' $T/m.cpp
CC="g++ -O1 -w -fno-pie -no-pie -fno-strict-aliasing -Wl,-Ttext-segment=0x58000000"
$CC -o $T/t -x c tests/asm_c/test_ps2mem.c -x c++ $T/m.cpp -x c src/platform/dc_ps2mem.c
$T/t
neg() {   # neg NAME SED-EXPR: the mutant must fail
  sed "$2" src/platform/dc_ps2mem.c > $T/mut.c
  if cmp -s src/platform/dc_ps2mem.c $T/mut.c; then echo "test_ps2mem: negative control ($1) did not apply"; exit 1; fi
  if $CC -o $T/m -x c tests/asm_c/test_ps2mem.c -x c++ $T/m.cpp -x c $T/mut.c && ! $T/m > $T/mut.out; then echo "test_ps2mem: negative control ($1) FAILs as required"
  else echo "test_ps2mem: negative control passed: the test cannot see a wrong $1"; exit 1; fi
}
neg "forward overlap as memmove" 's/    if (d > s \&\& d < s + n) {/    if (0) {/'
neg "backward overlap as forward smear" 's/if (d < s \&\& d + n > s) return memmove(dst, src, n);/if (d < s \&\& d + n > s) { for (size_t k = n; k--;) d[k] = s[k]; return dst; }/'
neg "return value" 's/    return memcpy(dst, src, n);/    memcpy(dst, src, n); return (void *)src;/'
neg "last byte" 's/for (size_t k = 0; k < n; k++) d\[k\] = s\[k\];/for (size_t k = 0; k + 1 < n; k++) d[k] = s[k];/'
