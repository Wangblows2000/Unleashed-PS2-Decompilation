#!/bin/sh
# Host check of the native particle update (src/platform/dc_particle.c, func_001054A0) against bin2asm + mips2c of the original
# (tests/asm_c/test_partupd.cpp).  Negative controls must FAIL.
# usage (from ports/dreamcast): sh tests/asm_c/test_partupd.sh   (KEEP=1 keeps the build dir)
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_partupd: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TEST_TMP:-build}/test_partupd.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT
$PY - $T <<'EOF'
import re, subprocess, sys
T = sys.argv[1]; seen = set(); todo = ['001054A0']
stub = {'000D6BD0', '000D6C10', '00104DB0', '00104E30', '00102DC0'}
dsrc = {'005188A0': 's171_func_005188A0', '00518850': 's171_func_00518850', '005182E0': 's171_func_005182E0',
        '005184C0': 'Matrix4_Multiply_005184C0', '00518750': 't60_func_00518750',
        '00518650': 't45_func_00518650', '005186D0': 't60_func_005186D0'}   # VU0 macro code: bin2asm prints it without masks
while todo:
    a = todo.pop()
    if a in seen or a in stub: continue
    seen.add(a)
    if a in dsrc: src = open(f'../../src/gameplay/{dsrc[a]}.cpp').read()
    else: src = subprocess.run([sys.executable, 'tools/bin2asm.py', a], capture_output=True, text=True, check=True).stdout
    open(f'{T}/a_{a}.cpp', 'w').write(src)
    todo += re.findall(r'\b(?:jal|j)\s+func_([0-9A-F]{8})\b', src)
print('test_partupd: originals', ' '.join(sorted(seen)))
EOF
printf 'func_00518850 2 3 0 - k\nfunc_00520C30 1 0 0 -\nfunc_0067B090 0 1 0 - k\nfunc_000D6BD0 1 0 0 -\nfunc_000D6C10 1 0 0 -\nfunc_00102DC0 8 8 0 -\nfunc_00104DB0 1 0 0 -\nfunc_00104E30 8 8 0 -\nfunc_001053F0 2 0 0 - k\nfunc_001054A0 8 8 0 -\nfunc_005187D0 5 0 0 - k\nfunc_005189D0 3 0 0 - k\n' > $T/masks.txt
CXX="g++ -O1 -w -fno-pie -no-pie -fno-strict-aliasing -ffp-contract=off"
for f in $T/a_*.cpp; do
  o=$T/m_${f##*/a_}
  MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $f $o
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' -e '1i extern "C" unsigned char *h_frame(unsigned);' $o
  $CXX -c -o ${o%.cpp}.o $o
done
$CXX -c -o $T/h.o tests/asm_c/test_partupd.cpp
build() {   # build SOURCE OUT
  $CXX -x c -O2 -Isrc/platform -c -o $T/n.o $1
  $CXX -Wl,-Ttext-segment=0x58000000 -o $2 $T/h.o $T/m_*.o $T/n.o
}
S=src/platform/dc_particle.c
build $S $T/t; $T/t "$@"
neg() {   # neg NAME SED-EXPR
  sed "$2" $S > $T/mut.c
  if cmp -s $S $T/mut.c; then echo "test_partupd: negative control ($1) did not apply"; exit 1; fi
  build $T/mut.c $T/m
  if ! $T/m 20000 > $T/mut.out; then echo "test_partupd: negative control ($1) FAILs as required"
  else echo "test_partupd: negative control passed: the test cannot see a wrong $1"; exit 1; fi
}
neg "z speed stop" 's/if (vz < 0.0f)/if (0)/'
neg "acceleration" 's/p\[12\] += p\[16\];//'
neg "size key" 's/if (age < \*(const int32_t \*)k) for (int c = 0; c < 4; c++) { size/if (age <= *(const int32_t *)k) for (int c = 0; c < 4; c++) { size/'
neg "turn track" 's/ri\[i\]++; k += 16;/ri[i]++;/'
neg "uniform scale flag" 's/fl \& 2 ? 0 : 2/fl \& 2 ? 2 : 2/'
neg "colour step" 's/p\[0x28 + c\] += k\[12 + c\];//'
neg "texture frame" 's/p\[0x40\] \* p\[0x38\]/p[0x40]/'
neg "emitter head" 's/W(prev + 0x144) == e ? prev : 0/W(prev + 0x144) == e ? 0 : 0/'
neg "removal" 's/if (age < life) continue;/if (age <= life) continue;/'
neg "emission rate" 's/+ 0.5f \* (F/+ 0.25f * (F/'
neg "single birth" 's/== 0) born = 1;/== 1) born = 1;/'
neg "limit" 's/int32_t left = SI(e + 0x274) - have;/int32_t left = SI(e + 0x274);/'
neg "end of the effect" 's/t >= last/t > last/'
neg "result" 's/return alive || active || count > 0;/return active || count > 0;/'
