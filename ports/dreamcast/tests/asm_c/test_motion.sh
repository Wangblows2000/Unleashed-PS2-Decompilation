#!/bin/sh
# Host check of the native motion sampling (src/platform/dc_motion.c) against the original binary: 0x51D590, 0x51D470 with all they call, 0x518EE0
# and the three quaternions = tools/bin2asm.py + tools/mips2c.py of SLUS_218.46 (needs ../../orig and the rabbitizer venv, as gamelink).
# Negative controls must FAIL.  usage (from ports/dreamcast): sh tests/asm_c/test_motion.sh   (KEEP=1 keeps the dir, NEG=0: no controls, CASES=n)
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_motion: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
TD=${TD:-build}; mkdir -p $TD; T=$(mktemp -d $TD/test_motion.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT   # on disk (/tmp is RAM)
$PY - $T <<'EOF'
import re, subprocess, sys
T = sys.argv[1]; seen = set()
todo = ['0051D590', '0051D470', '00518EE0', '00517A20', '00517B50', '00517C80']
stub = set()
while todo:
    a = todo.pop()
    if a in seen or a in stub: continue
    seen.add(a)
    src = subprocess.run([sys.executable, 'tools/bin2asm.py', a], capture_output=True, text=True, check=True).stdout
    open(f'{T}/a_{a}.cpp', 'w').write(src)
    todo += re.findall(r'\b(?:jal|j)\s+func_([0-9A-F]{8})\b', src)
# the sine tables of the original: 0x768BB0 (16 floats), 0x816C10 (1025)
d = open('../../orig/SLUS_218.46', 'rb').read()
open(f'{T}/sine.bin', 'wb').write(d[0x200 + 0x768BB0 - 0xD0000:][:64] + d[0x200 + 0x816C10 - 0xD0000:][:4100])
EOF
# wide_rows.txt: the rows of argmask_eff.txt with 64-bit arguments / results (their upper halves would be lost without)
for f in $T/a_*.cpp; do
  o=$T/m_${f##*/a_}
  MIPS2C_TRACE=0 MIPS2C_MASKS=tests/asm_c/wide_rows.txt python3 tools/mips2c.py $f $o
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' \
         -e '1i extern "C" unsigned char *h_frame(unsigned);' $o
done
CXX="g++ -O1 -w -fno-pie -no-pie -fno-strict-aliasing -Isrc/platform -Wl,-Ttext-segment=0x58000000"
H=""; for f in tests/asm_c/test_motion.cpp $T/m_*.cpp; do o=$T/${f##*/}.o; $CXX -c -o $o $f; H="$H $o"; done   # once; a mutant compiles only the native and links
H="$H -x c"
$CXX -o $T/t $H src/platform/dc_motion.c
export SINE=$T/sine.bin
$T/t
[ "$NEG" = 0 ] && exit 0
neg() {   # neg NAME SED-EXPR: the mutant must fail
  sed "$2" src/platform/dc_motion.c > $T/mut.c
  if cmp -s src/platform/dc_motion.c $T/mut.c; then echo "test_motion: negative control ($1) did not apply"; exit 1; fi
  if $CXX -o $T/m $H $T/mut.c && ! $T/m > $T/mut.out; then echo "test_motion: negative control ($1) FAILs as required"
  else echo "test_motion: negative control passed: the test cannot see a wrong $1"; exit 1; fi
}
neg "order of the angles" 's/if (order == 0x400) {/if (order == 0x500) {/'
neg "half angle" 's/ds_sincos(y >> 1)/ds_sincos(y)/'
neg "range: there and back" 's/if (mode == 0x80000u \&\& (n \& 1))/if (0)/'
neg "last key" 's/(int32_t)i >= (int32_t)(nk - 1)) { for (uint32_t c = 4;/(int32_t)i >= (int32_t)nk) { for (uint32_t c = 4;/'
neg "weight of the first of two keys" 's/a = mo_div(f - t1, MO_F(k) - t1), b = 1.0f - a;$/a = mo_div(f - t1, MO_F(k) - t1), b = 1.0f;/'
neg "16 bit angles" 's/dv = (int16_t)(MO_H/dv = (MO_H/'
neg "first track of the next node" 's/{ ret = k; break; }/{ ret = k + 1; break; }/'
neg "quaternion after the tracks" 's/if (rot == 1 || !made)/if (rot == 1)/'
neg "hook record" 's/e\[4\] = k;/e[4] = n;/'
