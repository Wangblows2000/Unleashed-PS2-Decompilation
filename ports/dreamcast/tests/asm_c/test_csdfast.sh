#!/bin/sh
# Host check of the CSD native exact replacements (src/platform/dc_csdfast.c) against the original binary: each original
# and its call closure = tools/bin2asm.py + tools/mips2c.py of SLUS_218.46 (needs ../../orig and the rabbitizer venv, as
# gamelink), run side by side with the native code (tests/asm_c/test_csdfast.cpp); the out-of-line callees are
# recording stubs.
# Negative controls must FAIL.  usage (from ports/dreamcast): sh tests/asm_c/test_csdfast.sh   (KEEP=1 keeps the dir)
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_csdfast: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d build/test_csdfast.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT   # on disk (/tmp is RAM)
$PY - $T <<'EOF'
import re, subprocess, sys
T = sys.argv[1]; seen = set()
todo = ['0028A0A0', '0028C620', '002896A0']
stub = {'0028B220', '00288DA0', '00288E60', '0028B990', '0028C810', '00289B00', '0028D560', '0028D5D0'}   # recording stubs in the harness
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
printf 'func_00288DA0 0 0 0 -\nfunc_00288E60 4 0 0 -\nfunc_002896A0 8 8 0 -\nfunc_00289B00 8 8 0 -\nfunc_0028A0A0 8 8 0 -\nfunc_0028B220 8 8 0 -\nfunc_0028B990 8 2 0 -\nfunc_0028C620 8 8 0 -\nfunc_0028C810 8 8 0 -\nfunc_0028C950 3 0 0 - k\nfunc_0028C990 2 0 0 - k\nfunc_0028C9C0 2 0 0 - k\nfunc_0028C9F0 2 0 0 - k\nfunc_0028CBF0 1 0 0 - k\nfunc_0028CD70 2 0 0 -\nfunc_0028D560 1 0 0 -\nfunc_0028D5D0 0 0 0 - k\nfunc_0028F1A0 1 0 0 -\nfunc_0028F1B0 1 0 0 -\nfunc_0028F1C0 1 0 0 -\nfunc_0028F1F0 1 0 0 -\nfunc_0028F200 1 0 0 -\nfunc_0028F690 2 0 0 - k\nfunc_0028F6B0 2 0 0 - k\nfunc_0028F6D0 2 0 0 - k\nfunc_0028F710 2 0 0 - k\nfunc_0028F730 2 0 0 - k\nfunc_0028F7D0 0 0 0 - k\nfunc_0028F7E0 0 0 0 - k\n' > $T/masks.txt
for f in $T/a_*.cpp; do
  o=$T/m_${f##*/a_}
  MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $f $o
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' \
         -e '1i extern "C" unsigned char *h_frame(unsigned);' $o
done
# --gc-sections: the cast draw 0028A380 in the same file has its own test (test_csdplace.sh)
CXX="g++ -O1 -w -ffunction-sections -Wl,--gc-sections -fno-pie -no-pie -fno-strict-aliasing -Wl,-Ttext-segment=0x58000000"
H="tests/asm_c/test_csdfast.cpp $T/m_*.cpp -x c"
# the parent-link redraw rule of 002896A0 (whole scenes: tests/asm_c/test_csdscene.sh) taken out: the rest is exact
sed 's/^    const uint32_t all = .*/    const uint32_t all = 0;/' src/platform/dc_csdfast.c > $T/exact.c
if cmp -s $T/exact.c src/platform/dc_csdfast.c; then echo "test_csdfast: the parent-link rule is no longer where it is taken out"; exit 1; fi
$CXX -o $T/t $H $T/exact.c
$T/t
neg() {   # neg NAME SED-EXPR: the mutant must fail
  sed "$2" $T/exact.c > $T/mut.c
  if cmp -s $T/exact.c $T/mut.c; then echo "test_csdfast: negative control ($1) did not apply"; exit 1; fi
  if $CXX -o $T/m $H $T/mut.c && ! $T/m > $T/mut.out; then echo "test_csdfast: negative control ($1) FAILs as required"
  else echo "test_csdfast: negative control passed: the test cannot see a wrong $1"; exit 1; fi
}
neg "0028A0A0 value handed through too often" 's/(int32_t)CS_R32(an) >= 2) {   /(int32_t)CS_R32(an) >= 3) {   /'
neg "0028A0A0 early exit" 's/        if (!left) break;/        if (k == 14) break;/'
neg "0028A0A0 flag 0 keeps the channel open" 's/if (!F\[F_DC\]) done/if (F[F_DC]) done/'
neg "0028A0A0 frame {t0, anim}" 's/F\[F_C4\] = an;/F[F_C4] = 0;/'
neg "0028A0A0 track stride" 's/trk += 12;/trk += 16;/'
neg "0028A0A0 channel 1 scale word" 's/an + 0x64 + (k << 2)/an + 0x6C - (k << 2)/'
neg "0028A0A0 override index" 's/if (mask \& b) { ti++;/if (mask \& b \& ~ov) { ti++;/'
neg "0028A0A0 all-done bit" 's/done |= 0x80000/done |= 0x40000/'
neg "0028A0A0 v0" 's/    return v0;/    return 0;/'
neg "0028C620 byte 0 == 1" 's/if (m == 1) cs_set(func_0028C810(), 0x24, 0);/if (m == 1) cs_set(func_0028C810(), 0x24, 1);/'
neg "0028C620 pair setter dirty word" 's/CS_R32(o + 0x1C) = y; CS_R32(o + 8) = 1;/CS_R32(o + 0x1C) = y;/'
neg "0028C620 bits 8-9" 's/b == 3 || b == 1 ? 0 : 1/b == 3 || b == 2 ? 0 : 1/'
neg "0028C620 texlist fetched once" 's/^        o = func_0028C810();$//'
neg "0028C620 v0" 's/    return o;/    return 0;/'
neg "002896A0 t clamp" 's/if (f21 < 0.0f) f21 = 0.0f;/if (f21 < -1.0f) f21 = 0.0f;/'
neg "002896A0 pair stores both words" 's/CS_R32(s5 + (off)) = (xb); CS_R32(s5 + (off) + 4) = (yb);/CS_R32(s5 + (off)) = (xb);/'
neg "002896A0 pair clears bit 1" 's/s1 = ((s1 | 8) \& ~1u) | 2;/s1 = (s1 | 8) | 2;/'
neg "002896A0 scaled pair globals" 's/CS_F32(0x008813D4u) \* CS_F32(0x008813C4u)/CS_F32(0x008813D4u) * CS_F32(0x008813C0u)/'
neg "002896A0 parent 0x8000" 's/(CS_R32(s2 + 0x7C) \& 0x8000)/(CS_R32(s2 + 0x7C) \& 0x4000)/'
neg "002896A0 +0x8 early return" 's/if (!(s1 \& 2) \&\& CS_R32(s5 + 8)) return v0;/if (!(s1 \& 2)) return v0;/'
neg "002896A0 parent +0x7C restore" 's/if (s2) { CS_R32(s2 + 0x7C) = saved; func_0028D5D0(); v0 = saved; }/if (s2) { func_0028D5D0(); v0 = saved; }/'
neg "002896A0 table stride" 's/((uint32_t)s0 << 3)/((uint32_t)s0 << 4)/'
neg "002896A0 dt store only when nonzero" 's/if (!(f20 == 0.0f)) { memcpy/if (1) { memcpy/'
neg "002896A0 +0x38 cleared" 's/    CS_R32(s5 + 0x38) = 0;/    ;/'
neg "002896A0 v0" 's/v0 = saved; }/}/'
# the short way when nothing changed: every input it compares, left out one by one (a stale HUD)
stale() { neg "002896A0 unchanged without $1" "s/$2/1/"; }
stale time 'f21 - CS_F32(s5 + 0xC) == 0.0f'
stale "track set" 'CS_R32(s5 + 0x3C) == s3'
stale "id" 'CS_R32(s5 + 0x40) == s6'
stale "+0x38" '!CS_R32(s5 + 0x38)'
stale parent 'CS_R32(s5 + 0x14) == s2'
stale "parent's redraw bit" '!(CS_R32(s2 + 0x7C) \& 0x8000)'
stale "pair 0 x" 'x == CS_F32(s5 + 0x18)'
stale "pair 0 y" 'y == CS_F32(s5 + 0x1C)'
stale "pair 1 x" 'CS_F32(0x008813E0u) == CS_F32(s5 + 0x20)'
stale "pair 1 y" 'CS_F32(0x008813E4u) == CS_F32(s5 + 0x24)'
stale "pair 2 x" 'CS_F32(0x00871410u) == CS_F32(s5 + 0x30)'
stale "pair 2 y" 'CS_F32(0x00871414u) == CS_F32(s5 + 0x34)'
stale "pair 3 x" 'CS_F32(0x008813D0u) \* x == CS_F32(s5 + 0x28)'
stale "pair 3 y" 'CS_F32(0x008813D4u) \* y == CS_F32(s5 + 0x2C)'
