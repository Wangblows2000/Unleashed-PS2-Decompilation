#!/bin/sh
# Host check of the CSD redraw rules (src/platform/dc_gamefast.c cast walk, dc_csdfast.c scene update and pattern-node
# setters): whole scenes over many updates, native against bin2asm + mips2c of the originals; the drawn data must be equal
# (tests/asm_c/test_csdscene.cpp). Negative controls must FAIL.
# usage (from ports/dreamcast): sh tests/asm_c/test_csdscene.sh   (KEEP=1 keeps the build dir)
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_csdscene: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d build/test_csdscene.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT
$PY - $T <<'EOF'
import re, subprocess, sys
T = sys.argv[1]; seen = set()
todo = '00280F70 002896A0 00287DA0 00287E30 00287EE0 00287F60 00288FD0 0028E290 0028ED40 00281740 00281850 00281E00 00281BC0 00281C80 00281D40 00281290 002819A0 00281660'.split()
stub = set('0028B220 00288DA0 00288EF0 0028B990 0028BCD0 0028DF20 0028DEF0 0067AFC8 0067B2A0 0067B178 000D71D0 00287BE0 002865A0 002863D0 002864C0 0028E420'.split())
while todo:
    a = todo.pop()
    if a in seen or a in stub: continue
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
CXX="g++ -O1 -w -frounding-math -fno-pie -no-pie -fno-strict-aliasing -ffp-contract=off"
W=""; for f in 0028A0A0 002896A0 00280F70 00289BA0 00289F10 0028D560 0028D5D0 0028A8B0 0028A380 00287DA0 00287E30 00287EE0 00287F60; do W="$W -Wl,--wrap=func_$f"; done
mkdir -p $T/o; for f in $T/m_*.cpp; do b=${f##*/}; $CXX -c -o $T/o/${b%.cpp}.o $f; done
# the natives under nat_*, section by section; symbols of dc_gamefast.c's other natives that this program lacks become traps
nat() { for f in dc_gamefast dc_csdfast; do $CXX -x c -c -ffunction-sections -fdata-sections -o $T/n_$f.o ${1:-src/platform}/$f.c; objcopy $(for s in $(nm $T/n_$f.o | sed -n 's/.* T __wrap_//p'); do echo "--redefine-sym __wrap_$s=nat_$s"; done) $T/n_$f.o; done; }
link() { $CXX -Wl,-Ttext-segment=0x58000000 $W -Wl,--gc-sections -Wl,--unresolved-symbols=ignore-all -o $1 $T/h.o $T/o/*.o $T/n_dc_gamefast.o $T/n_dc_csdfast.o; }
$CXX -I$T -c -o $T/h.o tests/asm_c/test_csdscene.cpp
nat; link $T/t; $T/t; for s in 0 1 2 3; do $T/t 1500 tz $s; done
neg() {   # neg NAME FILE SED-EXPR [ARGS of the test]
  mkdir -p $T/mut; cp src/platform/dc_gamefast.c src/platform/dc_csdfast.c $T/mut/; sed "$3" src/platform/$2 > $T/mut/$2
  if cmp -s src/platform/$2 $T/mut/$2; then echo "test_csdscene: negative control ($1) did not apply"; exit 1; fi
  nat $T/mut; link $T/m
  if ! timeout 300 $T/m $4 > $T/mut.out; then echo "test_csdscene: negative control ($1) FAILs as required"
  else echo "test_csdscene: negative control passed: the test cannot see a wrong $1"; exit 1; fi
}
neg "transform change" dc_gamefast.c 's/(p2 ^ S32(a0 + 0x34))/0/'
neg "not placed yet" dc_gamefast.c 's/!(S32(a0 + 0x140) \& CSD_PLACED) ||/0 ||/'
neg "not tinted yet" dc_gamefast.c 's/ || !(S32(a0 + 0x140) \& CSD_TINTED)//'
neg "vertex colour change" dc_gamefast.c 's/    return d != 0;/    return 0;/'
neg "colour change" dc_gamefast.c 's/if (s0 != S32(a0 + 0x44)) /if (0) /'
neg "scene under a cast" dc_csdfast.c 's/ || CS_R32(s2 + 0x84)) ? 0x78000u : 0;/) ? 0x78000u : 0;/'
neg "new parent" dc_csdfast.c 's/(CS_R32(s5 + 0x14) != s2 || CS_R32(s2 + 0x84)) ? 0x78000u : 0;/CS_R32(s2 + 0x84) ? 0x78000u : 0;/'
neg "setter compare" dc_csdfast.c 's/if (CS_R32(n + off) == v \&\& /if (/'
neg "setter done bit" dc_csdfast.c 's/\& ~(bits | 0x80000u);/\& ~0x80000u;/'
neg "position units" dc_csdfast.c 's/x = x - CS_F32(0x008813D0u);//'
neg "transform change, round toward zero" dc_gamefast.c 's/(p2 ^ S32(a0 + 0x34))/0/' "1500 tz"
neg "position units, round toward zero" dc_csdfast.c 's/x = x - CS_F32(0x008813D0u);//' "1500 tz"
neg "unchanged scene under a cast" dc_csdfast.c 's/(!CS_R32(s2 + 0x84) \&\& !(/(!(/'
