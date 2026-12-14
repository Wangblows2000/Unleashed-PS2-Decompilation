#!/bin/sh
# Host check of the Havok animation sample-and-combine native exact replacement (src/platform/dc_hkasample.c) against
# the original binary: 0x543FF0 = tools/bin2asm.py + tools/mips2c.py of SLUS_218.46 (needs ../../orig and the rabbitizer
# venv, as gamelink; game argmask rows), run side by side with the native code (tests/asm_c/test_hkasample.cpp); the
# callees (direct and virtual) are recording stubs.
# Negative controls must FAIL.  usage (from ports/dreamcast): sh tests/asm_c/test_hkasample.sh   (KEEP=1 keeps the dir)
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_hkasample: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d build/test_hkasample.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT   # on disk (/tmp is RAM)
$PY - $T <<'EOF'
import re, subprocess, sys
T = sys.argv[1]; seen = set()
todo = ['00543FF0']
stub = {'00543B80', '005432C0', '005436F0', '0054D3C0', '005483E0', '00552AF0'}   # recording stubs in the harness
dsrc = {}
while todo:
    a = todo.pop()
    if a in seen or a in stub: continue
    seen.add(a)
    src = subprocess.run([sys.executable, 'tools/bin2asm.py', a], capture_output=True, text=True, check=True).stdout
    open(f'{T}/a_{a}.cpp', 'w').write(src)
    todo += re.findall(r'\b(?:jal|j)\s+func_([0-9A-F]{8})\b', src)
EOF
# build/game/argmask_eff.txt rows of the closure ('k': callee keeps v0)
printf 'func_005432C0 6 0 0 - k\nfunc_005436F0 2 0 0 - k\nfunc_00543B80 4 0 0 -\nfunc_00543FF0 8 8 0 -\nfunc_005483E0 8 8 0 -\nfunc_0054D3C0 5 0 0 - k\nfunc_00552AF0 8 8 0 -\n' > $T/masks.txt
for f in $T/a_*.cpp; do
  o=$T/m_${f##*/a_}
  MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $f $o
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' \
         -e '1i extern "C" unsigned char *h_frame(unsigned);' $o
done
CXX="g++ -O1 -w -fno-pie -no-pie -fno-strict-aliasing -Wl,-Ttext-segment=0x58000000"
H="tests/asm_c/test_hkasample.cpp $T/m_*.cpp -x c"
$CXX -o $T/t $H src/platform/dc_hkasample.c
$T/t
neg() {   # neg NAME SED-EXPR: the mutant must fail
  sed "$2" src/platform/dc_hkasample.c > $T/mut.c
  if cmp -s src/platform/dc_hkasample.c $T/mut.c; then echo "test_hkasample: negative control ($1) did not apply"; exit 1; fi
  if $CXX -o $T/m $H $T/mut.c && ! $T/m > $T/mut.out; then echo "test_hkasample: negative control ($1) FAILs as required"
  else echo "test_hkasample: negative control passed: the test cannot see a wrong $1"; exit 1; fi
}
neg "control weight threshold" 's/< 0x1p-23f) continue;/<= 0x1p-23f) continue;/'
neg "flag-path sample count n + 1" 's/(s0, fr.blk\[1\] + 1, buf, fp,/(s0, fr.blk[1], buf, fp,/'
neg "slot 0x14 sample a3" 's/(s0, buf, fp, ra3, HS_T/(s0, buf, fp, fp, HS_T/'
neg "sample time f12" 's/rf12 = HS_F(s1 + 8);/rf12 = HS_F(s1 + 0xC);/'
neg "buffer size" 's/(ra3 \* 48 + 0x10) \& ~0xFu/(ra3 * 32 + 0x10) \& ~0xFu/'
neg "weights size alignment" 's/((s3 << 2) + 0x10) \& ~0xFu;/((s3 << 2) + 0x10);/'
neg "buffer release" 's/HS_W(al + 0xC) = buf;/HS_W(al + 0xC) = buf + 16;/'
neg "free upper half of a2" '/hs_ic_fr1/s/HS_HI(ra2)/0/'
neg "rotation sign" 's/dot < 0.0f ? -f1 : f1/dot < 0.0f ? f1 : f1/'
neg "dot product term" 's/acc2 = p6 + d1/acc2 = d1/'
neg "reference weight" 's/f1 = f1 - w;/f1 = f1 + w;/'
neg "weight accumulation" 's/HS_F(fr.arr\[0\] + (i << 2)) + f1;/HS_F(fr.arr[0] + (i << 2)) + 1.0f;/'
neg "weights zeroed" 's/        HS_W(fr.arr\[0\] + (i << 2)) = 0;/        ;/'
neg "0x54D3C0 a3" 's/func_0054D3C0(s4, fr.arr\[0\], s3, ra3, t0)/func_0054D3C0(s4, fr.arr[0], s3, fp, t0)/'
neg "v0 after pass 0" 's/^        v0 = 0;$/        ;/'
neg "final free condition" 's/if (base == HS_W(al + 0x14))/if (base != HS_W(al + 0x14))/'
neg "monitor timer name" 's/hs_mon(0x0076D2C0u, 0);/hs_mon(0x0076D2C4u, 0);/'
neg "monitor second name" 's/hs_mon(0x0076D298u, 0x0076D2A8u);/hs_mon(0x0076D298u, 0);/'
neg "flag byte" 's/const uint32_t flag = t0 \& 0xFF;/const uint32_t flag = t0 \& 0xFFFF;/'
neg "block weight" 's/fr.blk\[3\] = HS_W(s1 + 0xC);/fr.blk[3] = HS_W(s1 + 0x2C);/'
neg "0x5432C0 a3" 's/func_005432C0(HS_A(fr.blk), s4, ra2, ra3, t0, t1)/func_005432C0(HS_A(fr.blk), s4, ra2, fp, t0, t1)/'
neg "alloc f12 after a sample" '/hs_ic_al1/s/rf12/f12/'
neg "rotation uses the signed weight" 's/HS_ADD(0x10, sg)/HS_ADD(0x10, f1)/'
neg "weights allocation bump" 's/        } else HS_W(al + 0xC) = ra2;/        }/'
