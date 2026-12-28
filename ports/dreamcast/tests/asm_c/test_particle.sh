#!/bin/sh
# Host check of the native particle draw preparation (src/platform/dc_particle.c) against bin2asm + mips2c of the originals
# 00101890 / 00101120 and all they call (tests/asm_c/test_particle.cpp).  Negative controls must FAIL.
# SH4=1 (after . ./env.sh): the same on the SH-4 in Flycast, with the real matrix assembly and every stack alignment.
# usage (from ports/dreamcast): sh tests/asm_c/test_particle.sh [CAPTURE.cap]   (KEEP=1 keeps the build dir)
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_particle: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TEST_TMP:-build}/test_particle.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT
$PY - $T <<'EOF'
import re, subprocess, sys
T = sys.argv[1]; seen = set(); todo = ['00101890', '00101610', '00101AB0', '00101120', '000FFD20', '000FF6E0']
stub = {'0051E4E0', '00536840', '00526050', '005265A0', '005267A0', '00527EB0', '00527F50', '00528130', '00525660', '00525EF0', '00537AE0'}   # not reached
dsrc = {'005188A0': 's171_func_005188A0', '00518850': 's171_func_00518850', '005182E0': 's171_func_005182E0',
        '005184C0': 'Matrix4_Multiply_005184C0', '00518750': 't60_func_00518750'}   # VU0 macro code: bin2asm prints it without masks
while todo:
    a = todo.pop()
    if a in seen or a in stub: continue
    seen.add(a)
    if a in dsrc: src = open(f'../../src/gameplay/{dsrc[a]}.cpp').read()
    else: src = subprocess.run([sys.executable, 'tools/bin2asm.py', a], capture_output=True, text=True, check=True).stdout
    open(f'{T}/a_{a}.cpp', 'w').write(src)
    todo += re.findall(r'\b(?:jal|j)\s+func_([0-9A-F]{8})\b', src)
print('test_particle: originals', ' '.join(sorted(seen)))
EOF
printf 'func_00101890 4 0 0 -\nfunc_00101AB0 4 0 0 -\nfunc_00101610 4 0 0 -\nfunc_000FEDA0 1 0 0 -\nfunc_000FEE50 1 0 0 -\nfunc_000FEE90 1 0 0 -\nfunc_00101120 8 8 0 -\nfunc_000FFD20 8 8 0 -\nfunc_000FF6E0 4 0 0 -\nfunc_00101590 5 0 0 -\nfunc_00525F00 1 0 0 -\nfunc_00537F00 5 0 0 -\nfunc_00537B60 2 0 0 - k\nfunc_005189D0 3 0 0 - k\nfunc_000FEED0 0 3 0 -\nfunc_000FEC80 1 0 0 -\nfunc_00516E00 0 1 0 - k\n' > $T/masks.txt
if [ -n "$SH4" ]; then   # SH4=1 (after . ./env.sh): the same comparison on the SH-4 (Flycast) with the real product (dc_mat4.c)
  F="-O2 -w -fno-strict-aliasing -ffp-contract=off -mno-ieee"
  for f in $T/a_*.cpp; do
    o=$T/m_${f##*/a_}; MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $f $o; kos-c++ $F -Isrc -c -o ${o%.cpp}.o $o
  done
  kos-c++ $F -c -o $T/h.o tests/asm_c/test_particle.cpp; kos-cc $F -Isrc -Isrc/platform -c -o $T/d.o src/platform/dc_mat4.c
  sh4() {   # sh4 SOURCE NAME: 0 = PASS
    kos-cc $F -Isrc -Isrc/platform -fno-math-errno -c -o $T/n.o $1; kos-c++ -o $T/$2.elf $T/h.o $T/d.o $T/m_*.o $T/n.o -Wl,--wrap=Matrix4_Multiply
    OUT=$T/$2.run sh tools/run_flycast.sh $T/$2.elf 30000 "PARTICLE_SH4 DONE" > $T/$2.log 2>&1 || true
    grep -aE "test_particle|seed|^  c" $T/$2.run/serial.txt | tail -4; grep -aq "PARTICLE_SH4 DONE" $T/$2.run/serial.txt || { echo "test_particle: SH-4 run did not finish"; exit 1; }
    grep -aq "test_particle: OK" $T/$2.run/serial.txt
  }
  sh4 src/platform/dc_particle.c fix || exit 1
  sed 's/float room\[19\], \*const m = .*;   /float m[16];   /' src/platform/dc_particle.c > $T/mut.c
  cmp -s src/platform/dc_particle.c $T/mut.c && { echo "test_particle: SH-4 control did not apply"; exit 1; }
  if sh4 $T/mut.c mut > $T/mut.out; then echo "test_particle: SH-4 control passed: the test cannot see an unaligned matrix"; exit 1; fi
  grep "test_particle:" $T/mut.out; echo "test_particle: SH-4 control (matrix as a plain local) FAILs as required"; exit 0
fi
CXX="g++ -O1 -w -fno-pie -no-pie -fno-strict-aliasing -ffp-contract=off"
for f in $T/a_*.cpp; do
  o=$T/m_${f##*/a_}
  MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $f $o
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' -e '1i extern "C" unsigned char *h_frame(unsigned);' $o
  $CXX -c -o ${o%.cpp}.o $o
done
$CXX -c -o $T/h.o tests/asm_c/test_particle.cpp
build() {   # build SOURCE OUT
  $CXX -x c -O2 -Isrc -Isrc/platform -c -o $T/n.o $1
  $CXX -Wl,-Ttext-segment=0x58000000 -o $2 $T/h.o $T/m_*.o $T/n.o
}
S=src/platform/dc_particle.c
build $S $T/t; $T/t 60000 $1
neg() {   # neg NAME SED-EXPR
  sed "$2" $S > $T/mut.c
  if cmp -s $S $T/mut.c; then echo "test_particle: negative control ($1) did not apply"; exit 1; fi
  build $T/mut.c $T/m
  if ! $T/m 20000 > $T/mut.out; then echo "test_particle: negative control ($1) FAILs as required"
  else echo "test_particle: negative control passed: the test cannot see a wrong $1"; exit 1; fi
}
[ -z "$QUICK" ] || { echo "test_particle: QUICK: no controls"; exit 0; }
neg "part of a particle" 's/const uint32_t part = W(e + 0x64);/const uint32_t part = 0;/'
neg "move in front of the part" 's/N\[j\] = q\[j\] + P\[8\] \* w;/N[j] = q[j];/'
neg "product order" 's/((a \* E\[0\] + b \* E\[1\]) + c \* E\[2\]) + d \* E\[3\]/(a * E[0] + b * E[1]) + (c * E[2] + d * E[3])/'
neg "moved row" 's/((r0 \* tx + r1 \* ty) + r2 \* tz) + (/((r0 * tx + r1 * ty) + r2 * tz) + 0 * (/'
neg "w of row 3" 's/ + K\[12 + l\];/;/'
neg "w column" 's/w1 += k \* r1;/w1 += k * r0;/'
neg "zero sign" 's/m\[2\] = (zx \* co + zy \* si) \* s;/m[2] = 0.0f;/'
neg "turn" 's/m\[4\] = (zy \* co - sx \* si)/m[4] = (zy * co + sx * si)/'
neg "turn fraction" 's/if (frac)/if (0)/'
neg "turn quarter" 's/case 0x800: \*s = -sv;/case 0x800: *s = sv;/'
neg "no turn: size up" 's/m\[5\] = sy \* up; }/m[5] = sy * s; }/'
neg "no turn: which size" 's/if (!(same \& 1)) s/if (!(same \& 2)) s/'
neg "no turn: across" 's/m\[0\] = sx \* s; /m[0] = sx; /'
neg "colour spread" 's/if (fl >> k \& 1) c\[k\] = v;/(void)v;/'
neg "colour clamp" 's/v < 0.0f ? 0.0f : v; }/v; }/'
neg "clamped colour written back" 's/F(col + 4 \* i) = c\[i\];/;/'
neg "texture offset" 's/F(uv + 16 + 4 \* i) + dv/F(uv + 16 + 4 * i)/'
neg "vertex step" 's/type == 3 ? 0x20 : 0x18/type == 3 ? 0x20 : 0x20/'
neg "pending packet" 's/W(PENDING) = 0; }/}/'
neg "buffer side" 's/W(c + 0x44) = 0;//'
neg "size 0" 's|if (s == 0.0f && up == 0.0f) { if (!run.n) pt_begin(); continue; }||'
neg "end of an emitter" 's/ \&\& W(next + 0x130) == W(node + 0x130)//'
neg "packet left open at the end" 's/if (run_fx \&\& next \&\& /if (/'
neg "one packet an emitter" 's/if (run_fx \&\& next/if (0 \&\& next/'
neg "full stack" 's/W(stk + 4) >= W(stk) ||//'
neg "eye plane" 's/+ w\[3\] <= 0.0f)) return 0;/+ w[3] <= 100.0f)) return 0;/'
neg "corner count" 's/for (int i = 0; i < 4; i++, v += step) if/for (int i = 0; i < 3; i++, v += step) if/'
neg "node packet: corner" 's/W(d + 16 + 12 \* i + k) = W(s + 0x18 \* i + k)/W(d + 16 + 12 * i + k) = W(s + 0x14 * i + k)/'
neg "node packet: number" 's/W(q->head + 4) = q->n; q->n = 0;/W(q->head + 4) = 1; q->n = 0;/'
neg "node packet: v offset" 's/F(d + 0x48) = dv;/F(d + 0x48) = du;/'
neg "node packet: left open" 's/^    pt_to(node);//'
neg "matrix alignment (SH-4 stack)" 's/float room\[19\], \*const m = (float \*)(((uintptr_t)room + 15) \& ~(uintptr_t)15);/float room[24], *const m = (float *)((((uintptr_t)room + 15) \& ~(uintptr_t)15) + 4);/'
