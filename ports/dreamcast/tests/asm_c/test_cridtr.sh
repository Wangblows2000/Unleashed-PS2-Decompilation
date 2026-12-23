#!/bin/sh
# Host check of the CRI DTR / SJ / server native exact replacements (src/platform/dc_cridtr.c) against the original
# binary: each original and its call closure = tools/bin2asm.py + tools/mips2c.py of SLUS_218.46 (needs ../../orig and
# the rabbitizer venv, as gamelink; game argmask rows and hot-indirect list), run side by side with the native code
# (tests/asm_c/test_cridtr.cpp); the out-of-line callees and computed targets are recording stubs.
# Negative controls must FAIL.  usage (from ports/dreamcast): sh tests/asm_c/test_cridtr.sh   (KEEP=1 keeps the dir)
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_cridtr: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d build/test_cridtr.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT   # on disk (/tmp is RAM)
$PY - $T <<'EOF'
import re, subprocess, sys
T = sys.argv[1]; seen = set()
todo = ['006BF8B8', '006C4380', '006C3450', '006C5078', '006B8F98']
stub = {'006C48F8', '006C4910', '006C2DC8', '006C3BA8',
        '00658620', '00658630', '00658C98', '00658B58', '006624A0', '006624F0', '0067EB10'}   # recording stubs in the harness
dsrc = {}
while todo:
    a = todo.pop()
    if a in seen or a in stub: continue
    seen.add(a)
    src = subprocess.run([sys.executable, 'tools/bin2asm.py', a], capture_output=True, text=True, check=True).stdout
    open(f'{T}/a_{a}.cpp', 'w').write(src)
    todo += re.findall(r'\b(?:jal|j)\s+func_([0-9A-F]{8})\b', src)
EOF
# build/game/argmask_eff.txt rows of the closure (the 'k' column: callee keeps v0, as in the game build)
printf 'func_006BF8B8 6 0 0 -\nfunc_006C1518 8 8 1 -\nfunc_006C1530 8 8 1 -\nfunc_006C2DC8 8 8 0 -\nfunc_006C3450 8 8 1 -\nfunc_006C34B0 8 8 0 -\nfunc_006C3BA8 4 0 0 -\nfunc_006C4380 8 8 0 -\nfunc_006C5078 8 8 0 -\nfunc_006B8F98 8 8 0 -\nfunc_0065B188 5 0 0 -\nfunc_0065B0C0 5 0 0 -\nfunc_00658620 5 0 0 -\nfunc_00658630 5 0 0 -\nfunc_00658C98 2 0 0 -\nfunc_00658B58 2 0 0 -\nfunc_006624A0 1 0 0 -\nfunc_006624F0 0 0 0 -\nfunc_0067EB10 3 0 0 -\n' > $T/masks.txt
for f in $T/a_*.cpp; do
  o=$T/m_${f##*/a_}
  MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt MIPS2C_HOTIND=src/game/hot_indirect.txt python3 tools/mips2c.py $f $o
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' \
         -e '1i extern "C" unsigned char *h_frame(unsigned);' $o
done
CXX="g++ -O1 -w -fno-pie -no-pie -fno-strict-aliasing -Wl,-Ttext-segment=0x58000000"
H="tests/asm_c/test_cridtr.cpp $T/m_*.cpp -x c"
$CXX -o $T/t $H src/platform/dc_cridtr.c
$T/t
neg() {   # neg NAME SED-EXPR: the mutant must fail
  sed "$2" src/platform/dc_cridtr.c > $T/mut.c
  if cmp -s src/platform/dc_cridtr.c $T/mut.c; then echo "test_cridtr: negative control ($1) did not apply"; exit 1; fi
  if $CXX -o $T/m $H $T/mut.c && ! $T/m > $T/mut.out; then echo "test_cridtr: negative control ($1) FAILs as required"
  else echo "test_cridtr: negative control passed: the test cannot see a wrong $1"; exit 1; fi
}
neg "6BF8B8 0x7F stop" 's/if (ne == 0x7F) goto out;/;/'
neg "6BF8B8 0x80 stop" 's/#define BF_CHECK if (ne == 0x80) goto out/#define BF_CHECK if (ne == 0x81) goto out/'
neg "6BF8B8 channel count re-read" 's/CD_W(pb) = CD_W(pa); nb = CD_U8(h + 0x52);/CD_W(pb) = CD_W(pa);/'
neg "6BF8B8 lookup index" 's/p = 0x00797940u - v0/p = 0x00797940u + v0/'
neg "6BF8B8 type 5 value word" 's/CD_W(e + 8) = 0; CD_W(e + 0xC) = q;/CD_W(e + 8) = 0;/'
neg "6BF8B8 v0" 's/        v0 = t8 < 16;/        v0 = t8 < 16; v0 = !v0 ? 7 : v0;/'
neg "6C4380 0x80 entries" 's/if (s2 == 0x80) { ra2/if (s2 == 0x7F) { ra2/'
neg "6C4380 count store" 's/    CD_W(s6) = s2;/    ;/'
neg "6C4380 GetChunk nbyte" 's/ra2 = 0x7FFFFFFFu; ra3/ra2 = 0x7FFFFFFEu; ra3/'
neg "6C34B0 unsigned id test" 's/if (id >= 4) {/if ((int32_t)id >= 4) {/'
neg "6C34B0 split needs byte 5 == 1" 's/if (CD_S8(sj + 5) != 1)/if (CD_S8(sj + 5) == 2)/'
neg "6C34B0 free list" 's/CD_W(node) = CD_W(sj + 0x14);/CD_W(node) = 0;/'
neg "6C34B0 callback upper half" 's/mips_resolve_w(fn, 0xFFFFFFFFu, CD_HI(nbyte), 0)/mips_resolve_w(fn, 0, CD_HI(nbyte), 0)/'
neg "6C34B0 signed size compare" 's/if ((int32_t)nbyte < (int32_t)fr\[1\])/if (nbyte < fr[1])/'
neg "6C5078 busy flag" 's/            CD_W(s1) = 1;/            CD_W(s1) = 2;/'
neg "6C5078 upper halves" 's/h1 = CD_HI(a1)/h1 = 0/'
neg "6C5078 counter" 's/CD_W(c) = CD_W(c) + 1;/CD_W(c) = CD_W(c) + 2;/'
neg "6C5078 next entry" 's/        v0 = CD_W(s0);/        v0 = CD_W(s0 - 12);/'
neg "6C4380 inline GetChunk: native unlock test" 's/ && CD_W(0x008BC8C8u) == CD_A(&dc_cri_adxps2_unlock)$//'
neg "6C4380 inline GetChunk: SJ nest test" 's/(int32_t)CD_W(0x007A2320u) > 0/1/'
neg "6C4380 inline GetChunk: ADX nest test" 's/(int32_t)CD_W(0x00784D20u) > 0/1/'
neg "6C4380 inline GetChunk: closed SJ" 's/ && ra0 && CD_S8(ra0 + 4)) {/ \&\& ra0) {/'
neg "6C4380 inline GetChunk: free list" 's/CD_W(node) = CD_W(ra0 + 0x14);/;/'
neg "6C4380 inline GetChunk: empty chunk unlinked" 's/if (!len) break;/if (!len) { CD_W(head) = node; break; }/'
neg "6B8F98 signed sequence test" 's/if ((int32_t)CD_W(h + 8) >= (int32_t)CD_W(CD_W/if (CD_W(h + 8) >= CD_W(CD_W/'
neg "6B8F98 trailer re-read after the callback" 's/CD_W(h + 8) = seq;$/CD_W(h + 8) = CD_W(h + 8) + 1;/'
neg "6B8F98 library descriptor" 's/fr\[7\] = 0x44; n = 2;/fr[7] = 0x44;/'
neg "6B8F98 retry until an id" 's/} while (!id);/} while (0);/'
neg "6B8F98 enable byte" 's/& 0x00FFFF00u) != 0x00010000u/\& 0x0000FF00u) != 0/'
neg "6B8F98 address mask" 's/CD_W(h + 0xC) & 0x0FFFFFFFu/CD_W(h + 0xC)/'
