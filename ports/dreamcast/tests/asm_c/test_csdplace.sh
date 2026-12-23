#!/bin/sh
# Host check of the native cast draw 0028A380 (src/platform/dc_csdfast.c) against bin2asm + mips2c of the original and all it
# calls (tests/asm_c/test_csdplace.cpp). Negative controls must FAIL.
# usage (from ports/dreamcast): sh tests/asm_c/test_csdplace.sh   (KEEP=1 keeps the build dir)
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_csdplace: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d build/test_csdplace.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT   # on disk (/tmp is RAM)
$PY - $T <<'EOF'
import re, subprocess, sys
T = sys.argv[1]; seen = set(); todo = ['0028A380']; stub = {'0067AFC8', '0067B2A0'}
while todo:
    a = todo.pop()
    if a in seen or a in stub: continue
    seen.add(a)
    src = subprocess.run([sys.executable, 'tools/bin2asm.py', a], capture_output=True, text=True, check=True).stdout
    open(f'{T}/a_{a}.cpp', 'w').write(src)
    todo += re.findall(r'\b(?:jal|j)\s+func_([0-9A-F]{8})\b', src)
EOF
# build/game/argmask_eff.txt rows of the closure (64-bit doubles between the soft-float leaves of 0028BCD0)
printf 'func_0028A380 8 0 0 -\nfunc_0028A8B0 1 0 0 -\nfunc_0028AA10 8 0 0 -\nfunc_0028BCD0 8 0 0 -\nfunc_0028C280 3 0 0 - k\nfunc_0028D670 0 0 0 - k\nfunc_0028D690 0 2 0 -\nfunc_0028D7C0 0 2 0 -\nfunc_0028D8F0 0 2 0 -\nfunc_0028DA40 0 2 0 -\nfunc_0028DB90 0 1 0 -\nfunc_0028DD60 0 2 0 -\nfunc_0028DEA0 0 0 0 -\nfunc_0028F6D0 2 0 0 - k\nfunc_0028F710 2 0 0 - k\nfunc_0028F730 2 0 0 - k\nfunc_0028F7B0 0 0 0 -\nfunc_0028F7D0 0 0 0 - k\nfunc_0028F7E0 0 0 0 - k\nfunc_0067A730 1 0 0 a0 w\nfunc_00688548 7 0 0 - k\nfunc_00688600 2 0 0 - k\nfunc_00688658 7 0 0 - k\nfunc_00688688 8 1 0 - w\nfunc_006886C8 8 0 0 - w\nfunc_006887A0 2 0 0 - k\nfunc_00688830 7 0 0 -\nfunc_00689158 8 0 0 a3 w\nfunc_00689188 7 0 0 a0 k\n' > $T/masks.txt
CXX="g++ -O1 -w -fno-pie -no-pie -fno-strict-aliasing -ffp-contract=off"
for f in $T/a_*.cpp; do
  o=$T/m_${f##*/a_}
  MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $f $o
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' -e 's/func_0067AFC8/t_cos/g; s/func_0067B2A0/t_sin/g' \
         -e '1i extern "C" unsigned char *h_frame(unsigned);' $o
  $CXX -c -o ${o%.cpp}.o $o
done
$CXX -c -o $T/h.o tests/asm_c/test_csdplace.cpp
build() {   # build SOURCE OUT
  sed -e 's/__wrap_func_0028A380/nat_func_0028A380/; s/__real_func_0028A380/back_0028A380/g; s/func_0067AFC8/n_cos/g; s/func_0067B2A0/n_sin/g' $1 > $T/n.c
  $CXX -x c -O2 -ffunction-sections -c -o $T/n.o $T/n.c
  $CXX -Wl,-Ttext-segment=0x58000000 -Wl,--gc-sections -o $2 $T/h.o $T/m_*.o $T/n.o
}
S=src/platform/dc_csdfast.c
build $S $T/t; $T/t
neg() {   # neg NAME SED-EXPR
  sed "$2" $S > $T/mut.c
  if cmp -s $S $T/mut.c; then echo "test_csdplace: negative control ($1) did not apply"; exit 1; fi
  build $T/mut.c $T/m
  if ! $T/m > $T/mut.out; then echo "test_csdplace: negative control ($1) FAILs as required"
  else echo "test_csdplace: negative control passed: the test cannot see a wrong $1"; exit 1; fi
}
neg "inherit both" 's/tx = sm->tx + (sm->b \* y + sm->a \* x)/tx = sm->tx + sm->b * y + sm->a * x/'
neg "chain positions" 's/ na->ty = sa->ty; break;/ break;/'
neg "inherit y" 's/case 0x200: ty = (0.0f + sm->ty) + sm->d \* y;/case 0x200: ty = sm->ty;/'
neg "rotation chain reset" 's/ba = bd = 1.0f; bb = bc = 0.0f; }/}/'
neg "scale only x" 's/ad = 1.0f; kx = aa; rescale = 1;/ad = 1.0f; rescale = 1;/'
neg "zero sum of the rotation chain" 's/bb = (0.0f + t \* co) + ba \* si;/bb = t * co - ba * -si * 1.0000001f;/'
neg "stack word" 's/^    CS_R32(CSD_S) = n; .*$//'
neg "aspect of the source y" 's/CS_F32(v + 4) = vy \* q;//'
neg "unit scale kind" 's/kind < 3 ? 0x5C : 0x70/kind < 4 ? 0x5C : 0x70/'
neg "unit scale mode 0" 's/w \* h))));/w * w))));/'
neg "vertex offset" 's/\* ux + tx) + ox;/* ux + tx);/'
neg "hide word" 's/h | CS_R32(par + 0x20) : h/h : h/'
neg "colour product" 's/\* 0x8081u) >> 23/* 0x8080u) >> 23/'
neg "tint" 's/^        func_0028A8B0(n);$//'
neg "hand back" 's/top != n || CS_R32(CSD_D) != n/top != n/'
