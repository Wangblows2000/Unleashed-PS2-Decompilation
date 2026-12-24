#!/bin/sh
# Host check of the GS / VIF packet builder native exact replacements (src/platform/dc_gspacket.c) against the original binary:
# 0x537960, 0x5371A0/B0, 0x538210, 0x537D40, 0x536B00, 0x5380D0, 0x536110, 0x537210/20, 0x536980 and callees = tools/bin2asm.py + tools/mips2c.py of SLUS_218.46
# (needs ../../orig and the rabbitizer venv, as gamelink), run side by side with the native code (test_gspacket.cpp).
# Negative controls must FAIL.  usage (from ports/dreamcast): sh tests/asm_c/test_gspacket.sh   (KEEP=1 keeps the dir)
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_gspacket: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d build/test_gspacket.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT   # on disk (/tmp is RAM)
$PY - $T <<'EOF'
import re, subprocess, sys
T = sys.argv[1]
todo = '00537960 005371A0 005371B0 00538210 00537D40 00536B00 005380D0 00536110 00537210 00537220 00536980'.split(); seen = {'00537AE0'}
while todo:
    a = todo.pop()
    if a in seen: continue
    seen.add(a)
    src = subprocess.run([sys.executable, 'tools/bin2asm.py', a], capture_output=True, text=True, check=True).stdout
    open(f'{T}/a_{a}.cpp', 'w').write(src)
    todo += re.findall(r'\b(?:jal|j)\s+func_([0-9A-F]{8})\b', src)
EOF
for f in $T/a_*.cpp; do
  o=$T/m_${f##*/a_}
  MIPS2C_TRACE=0 python3 tools/mips2c.py $f $o
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' \
         -e '1i extern "C" unsigned char *h_frame(unsigned);' $o
done
CXX="g++ -O1 -w -fno-pie -no-pie -fno-strict-aliasing -Wl,-Ttext-segment=0x58000000"
H="tests/asm_c/test_gspacket.cpp $T/m_*.cpp -x c"
# the native packet close, alone out of dc_gamefast.c
{ sed -n '/^#include/p;/^#define S32/p;/^#define S16/p;/^typedef.*gf_u\(16\|32\)a;/p' src/platform/dc_gamefast.c; echo 'uint32_t func_00537AE0(uint32_t, uint32_t, uint32_t);'
  sed -n '/^uint32_t __wrap_func_00537B60/,/^}/p' src/platform/dc_gamefast.c; } > $T/gf.c
gcc -O1 -w -fno-pie -fno-strict-aliasing -c -o $T/gf.o $T/gf.c
$CXX -o $T/t $H src/platform/dc_gspacket.c -x none $T/gf.o
$T/t
neg() {   # neg NAME SED-EXPR: the mutant must fail
  sed "$2" src/platform/dc_gspacket.c > $T/mut.c
  if cmp -s src/platform/dc_gspacket.c $T/mut.c; then echo "test_gspacket: negative control ($1) did not apply"; exit 1; fi
  if $CXX -o $T/m $H $T/mut.c -x none $T/gf.o && ! CASES=110000 $T/m > $T/mut.out; then echo "test_gspacket: negative control ($1) FAILs as required"
  else echo "test_gspacket: negative control passed: the test cannot see a wrong $1"; exit 1; fi
}
neg "packet start" 's/GP_W(c + 0x30) = v;/GP_W(c + 0x30) = v + 16;/'
neg "uncached accelerated alias" 's/| 0x30000000u;/;/'
neg "copy count" 's/\& 0x7FFF) + 1/\& 0x7FFF)/'
neg "unaligned source" 's/(uintptr_t)(s \& ~15u)/(uintptr_t)s/'
neg "unpack count" 's/(n << 16) | 0x6C000000u;/((n + 1) << 16) | 0x6C000000u;/'
neg "matrix VU address" 's/0x1FC, m, 4/0x1FD, m, 4/'
neg "register mark 64 bits" 's/if (r0 | r1)/if (r0)/'
neg "mark cleared" 's/GP_W(s + 8) = 0; GP_W(s + 12) = 0;//'
neg "empty register packet" 's/else o = d;//'
neg "program table" 's/hi ? 0x0076C340u : 0x0076BE80u/0x0076BE80u/'
neg "ref tag flush flag" 's/fl \& 1 ? 0/fl \& 1 ? 1/'
neg "pending VIFcode of a ref tag" 's/GP_W(c + 0x48) = 0x11000000u;/;/'
neg "pending VIFcode cleared" 's/GP_W(c + 0x48) = 0;//'
neg "unpack tag length" 's/adr | (qwc << 16)/adr | qwc/'
neg "line taken without a fill, half written" 's/ \&\& n > 1) gp_line/) gp_line/'
