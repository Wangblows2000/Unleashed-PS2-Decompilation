#!/bin/sh
# Host check of the native CSD cast draw (src/platform/dc_csddraw.c under the walk 0028C0A0 of dc_gamefast.c, with the packet
# leaves of dc_gspacket.c) against bin2asm + mips2c of the original walk and all it calls (tests/asm_c/test_csddraw.cpp).
# Negative controls must FAIL.  usage (from ports/dreamcast): sh tests/asm_c/test_csddraw.sh   (KEEP=1 keeps the build dir)
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_csddraw: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d build/test_csddraw.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT   # on disk (/tmp is RAM)
$PY - $T <<'EOF'
import re, subprocess, sys
T = sys.argv[1]; seen = set()
todo = ['0028C0A0', '0027FF00', '0027FEE0', '004F6E30', '004F6F00', '002802C0', '000D1C90', '0027FF20', '0027FF30', '0027FF40']   # the rest: through vtables
stub = {'000D2130', '00286620', '0028CC20', '0028CC60', '00537AE0', '00539F80', '0028C770', '005380D0'}
while todo:
    a = todo.pop()
    if a in seen or a in stub: continue
    seen.add(a)
    src = subprocess.run([sys.executable, 'tools/bin2asm.py', a], capture_output=True, text=True, check=True).stdout
    open(f'{T}/a_{a}.cpp', 'w').write(src)
    todo += re.findall(r'\b(?:jal|j)\s+func_([0-9A-F]{8})\b', src)
print('test_csddraw: closure', ' '.join(sorted(seen)))
EOF
printf 'func_00538270 4 0 0 a2,a3 k\n' > $T/masks.txt   # build/game/argmask_eff.txt: 64-bit register value and number
CXX="g++ -O1 -w -fno-pie -no-pie -fno-strict-aliasing -ffp-contract=off"
for f in $T/a_*.cpp; do
  o=$T/m_${f##*/a_}
  MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $f $o
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' -e '1i extern "C" unsigned char *h_frame(unsigned);' $o
  $CXX -c -o ${o%.cpp}.o $o
done
$CXX -c -o $T/h.o tests/asm_c/test_csddraw.cpp
# as ld --wrap in the game: calls go to the native ones, __real_ to the originals
W="0028C0A0 0028C2D0 0028C400 0028CA20 00525760 00525A30 0028C810 0028C620 005371A0 005371B0 00537B60 00537960 00538210"
D=; for w in $W; do D="$D --redefine-sym func_$w=__wrap_func_$w --redefine-sym __real_func_$w=func_$w"; done
nat() { $CXX -DGP_NO_REC -x c -ffunction-sections -c -o $2 $1; objcopy $D $2; }
nat src/platform/dc_gamefast.c $T/n_gf.o; objcopy --globalize-symbol=gf_csd_open $T/n_gf.o; nat src/platform/dc_gspacket.c $T/n_gp.o; nat src/platform/dc_csdfast.c $T/n_cf.o
build() { nat $1 $T/n_cd.o; $CXX -Wl,-Ttext-segment=0x58000000 -Wl,--gc-sections -o $2 $T/h.o $T/m_*.o $T/n_*.o; }
S=src/platform/dc_csddraw.c
build $S $T/t; $T/t
neg() {   # neg NAME SED-EXPR
  sed "$2" $S > $T/mut.c
  if cmp -s $S $T/mut.c; then echo "test_csddraw: negative control ($1) did not apply"; exit 1; fi
  build $T/mut.c $T/m
  if ! timeout 300 $T/m > $T/mut.out 2>&1; then echo "test_csddraw: negative control ($1) FAILs as required"
  else echo "test_csddraw: negative control passed: the test cannot see a wrong $1"; exit 1; fi
}
neg "kept depth: scene depth" 's/if (on \&\& !((bz ^ kz) | /if (on \&\& !(/'
neg "kept depth: camera" 's/ | (b6 ^ k6)//'
neg "kept depth: division flag" 's/ | (bd ^ kd)))/))/'
neg "strip bit" 's/(W(0x00873DB8u) | 4) << 15/(W(0x00873DB8u) | 3) << 15/'
neg "alpha rounding" 's/c3 = ((c \& 0xFF) + 1) >> 1;/c3 = (c \& 0xFF) >> 1;/'
neg "point stride" 's/p += 20, t += 48/p += 12, t += 48/'
neg "option word 3" 's/ cd_set(o, 0x3C, W(node + 0x60));//'
neg "blend choice" 's/if (m <= 1) cd_set/if (m <= 2) cd_set/'
neg "clamp change" 's/W(o + 0x1C) = y; W(o + 8) = 1;/W(o + 0x1C) = y;/'
neg "page bits" 's/!(b \& 1)/!(b \& 2)/'
neg "texture change" 's/if (W(o + 0x14) != i || /if (/'
neg "texture list change" 's/ || !(a \&\& b ? W(a) == W(b) : a == b)//'
neg "texture none in a set" 's/neg |= (int32_t)W(p + 4 \* i);/;/'
neg "end of the open batch" 's/W(tg) = W(tg) | 0x8000u;//'
neg "TEX1 of a small texture" 's/t1 \&= ~0xFFFu;/t1 \&= ~0x7FFu;/'
neg "point sampling" 's/(W(0x00873D94u) ? 8 : 0)/0/'
neg "blend register" 's/blend = a1 == 1/blend = 0/'
neg "kept options" 's/W(o + 0x44) = W(o + 0x38);//'
neg "option bit 0" 's/((W(o + 0x34) | W(o + 0x40)) \& 1)/0/'
neg "texture callback" 's/a0 == 2 \&\& W(0x00873D48u)/0 \&\& W(0x00873D48u)/'
