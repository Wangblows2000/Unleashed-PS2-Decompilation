#!/bin/sh
# Host check of the native text lines (src/platform/dc_csddraw.c, func_0034CDA0 / func_0034DA10) against bin2asm + mips2c of the
# originals and all they call (tests/asm_c/test_textline.cpp).  Negative controls must FAIL.
# usage (from ports/dreamcast): sh tests/asm_c/test_textline.sh   (KEEP=1 keeps the build dir)
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_textline: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d build/test_textline.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT
$PY - $T <<'EOF'
import re, subprocess, sys
T = sys.argv[1]; seen = set(); todo = ['0034CDA0']
stub = {'00509500', '005096A0', '00539F80', '00537AE0', '0067AFC8', '0067B2A0', '00517E30', '000ED2F0', '001F97A0'}
while todo:
    a = todo.pop()
    if a in seen or a in stub: continue
    seen.add(a)
    src = subprocess.run([sys.executable, 'tools/bin2asm.py', a], capture_output=True, text=True, check=True).stdout
    open(f'{T}/a_{a}.cpp', 'w').write(src)
    todo += re.findall(r'\b(?:jal|j)\s+func_([0-9A-F]{8})\b', src)
print('test_textline: closure', ' '.join(sorted(seen)))
EOF
printf 'func_00538270 4 0 0 a2,a3 k\n' > $T/masks.txt
CXX="g++ -O1 -w -fno-pie -no-pie -fno-strict-aliasing -ffp-contract=off"
for f in $T/a_*.cpp; do
  o=$T/m_${f##*/a_}
  MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $f $o
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' -e '1i extern "C" unsigned char *h_frame(unsigned);' $o
  $CXX -c -o ${o%.cpp}.o $o
done
$CXX -c -o $T/h.o tests/asm_c/test_textline.cpp
# as ld --wrap in the game; the original glyph under the native line draws through the native 0034DA10
W="0028C0A0 0028C2D0 0028C400 0028CA20 00525760 00525A30 0028C810 0028C620 005371A0 005371B0 00537B60 00537960 00538210 0034CDA0 0034DA10"
D="--redefine-sym func_0034D150=glyph_n"; for w in $W; do D="$D --redefine-sym func_$w=__wrap_func_$w --redefine-sym __real_func_$w=func_$w"; done
objcopy --redefine-sym func_0034D150=glyph_n --redefine-sym func_0034DA10=__wrap_func_0034DA10 $T/m_0034D150.o $T/n_glyph.o
nat() { $CXX -DGP_NO_REC -x c -ffunction-sections -c -o $2 $1; objcopy $D $2; }
nat src/platform/dc_gamefast.c $T/n_gf.o; nat src/platform/dc_gspacket.c $T/n_gp.o; nat src/platform/dc_csdfast.c $T/n_cf.o
build() { nat $1 $T/n_cd.o; $CXX -Wl,-Ttext-segment=0x58000000 -Wl,--gc-sections -o $2 $T/h.o $T/m_*.o $T/n_*.o; }
S=src/platform/dc_csddraw.c
build $S $T/t; $T/t
neg() {   # neg NAME SED-EXPR
  sed "$2" $S > $T/mut.c
  if cmp -s $S $T/mut.c; then echo "test_textline: negative control ($1) did not apply"; exit 1; fi
  build $T/mut.c $T/m
  if ! timeout 300 $T/m > $T/mut.out 2>&1; then echo "test_textline: negative control ($1) FAILs as required"
  else echo "test_textline: negative control passed: the test cannot see a wrong $1"; exit 1; fi
}
neg "texture kept" 's/ || W(0x00873D88u) != tex//'
neg "texture entry kept" 's/ || W(0x00873D8Cu) != i)/)/'
neg "swap under an open packet" 's/if (swaps \&\& tl_open) tl_end();//'
neg "swap left out" 's/W(s + 0x10) != i));/0));/'
neg "swap of another font" 's/(W(s + 0xC) != key || /(/'
neg "end of the last quad" 's/^    if (tg) W(tg) = W(tg) | 0x8000u;$//'
neg "packet left open" 's/^    if (tl_open) tl_end();\n    tl_line = 0/tl_line = 0/;s/^    tl_line = 0;/    tl_open = 0;/;s/^    if (tl_open) tl_end();$//'
neg "glyph turn" 's/ || WF(g + 4) != 0.0f//'
neg "style turn" 's/ || WF(s + 0x28) != 0.0f//'
neg "alpha limit" 's/a > 255 ? 255 : a;/a;/'
neg "alpha below 0" 's/a = a < 0 ? 0 : /a = /'
neg "font alpha" 's/ \* WF(font + 0x98)//'
neg "vertical place" 's/(W(s + 4) == 2)/(0)/'
neg "ruby gap" 's/ px = px + WF(g + 0x1C);//'
neg "texel offset kept" 's/if (\*k != n || !n)/if (!*k)/'
neg "depth" 's/tl_quad(q, tex, page, W(s + 0x3C))/tl_quad(q, tex, page, 0)/'
neg "advance" 's/return WF(g + 0x14) + WF(g + 0x1C);/return WF(g + 0x14);/'
neg "last gap" 's/i == n - 1 ? WF(g + 0x14)/0 ? 0/'
neg "centred line" 's/al == 1 ? w \* 0.5f : w/w/'
neg "ruby place" 's/at == 1 ? -d - h \* 0.5f/at == 1 ? -d - h/'
neg "origin" 's/(x - ox))/(x))/'
