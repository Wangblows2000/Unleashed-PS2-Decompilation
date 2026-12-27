#!/bin/sh
# Host check of the CSD channel evaluation 0x0028B220 (src/game/asm_c/csd_track_0028B220.cpp) against the original binary, as test_hot.sh:
# 0x28B220 with 0x28B590, 0x28B610, 0x28B620, 0x28B710, 0x28B850, 0x28BCA0, 0x28BF40 translated; 0x28B990 and fmod are recorded stand-ins.
# And of the draw of a priority range 0x002841E0 (csd_range_002841E0.cpp) with 0x285A10, 0x286540, 0x2864C0, 0xFEA60, 0x28CC20, 0x28CC60.
# And of the step of a project's scenes 0x00284150 (csd_step_00284150.cpp) with 0x2864C0, 0xFEA60.
# Negative controls must FAIL.  usage (from ports/dreamcast): sh tests/asm_c/test_csdtrack.sh
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_csdtrack: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TMPDIR:-build}/test_csdtrack.XXXXXX); trap 'rm -rf $T' EXIT
CXX="g++ -include stdint.h -ffp-contract=off -O1 -w -fno-pie -no-pie -fno-strict-aliasing -frounding-math -Isrc/game/asm_c -Wl,-Ttext-segment=0x58000000"
for a in 0028B220 0028B590 0028B610 0028B620 0028B710 0028B850 0028BCA0 0028BF40 002841E0 00285A10 00286540 002864C0 000FEA60 0028CC20 0028CC60 00284150; do
  z=; [ $a = 0028BCA0 ] && z=0x30   # its end is a jump: the flow search would run on
  $PY tools/bin2asm.py $a $z > $T/a.cpp; MIPS2C_TRACE=0 MIPS2C_MASKS=/dev/null python3 tools/mips2c.py $T/a.cpp $T/m_$a.cpp
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' -e 's/func_0028B220/orig_0028B220/g' -e 's/func_002841E0/orig_002841E0/g' -e 's/func_00284150/orig_00284150/g' -e '1i extern "C" unsigned char *h_frame(unsigned);' $T/m_$a.cpp
  $CXX -c -o $T/m_$a.o $T/m_$a.cpp
done
$PY -c "import sys; d = open('../../orig/SLUS_218.46', 'rb').read(); open(sys.argv[1], 'wb').write(d[0x200 + 0x7CB810 - 0xD0000:][:60])" $T/jump.bin   # the channel switch
$CXX -c -o $T/h.o tests/asm_c/test_csdtrack.cpp
export JUMP=$T/jump.bin
N=src/game/asm_c/csd_track_0028B220.cpp; R="src/game/asm_c/csd_range_002841E0.cpp src/game/asm_c/csd_step_00284150.cpp"
$CXX -o $T/x $T/*.o $N $R; $T/x
neg() {   # neg NAME SED-EXPR
  sed "$2" $N > $T/mut.cpp; if cmp -s $N $T/mut.cpp; then echo "test_csdtrack: negative control ($1) did not apply"; exit 1; fi
  $CXX -o $T/y $T/*.o $T/mut.cpp $R || exit 1
  rm -f $T/mut.out; c=0; CASES=400000 timeout 30 $T/y > $T/mut.out || c=$?   # a mutant may also crash or walk in a circle
  if [ $c = 0 ]; then echo "test_csdtrack: negative control passed: the test cannot see a wrong $1"; exit 1; fi
  echo "test_csdtrack: negative control ($1) FAILs as required"
}
neg "end of a track" 's/if ((f32)end <= t)/if ((f32)end < t)/'
neg "loop" 's/W(tr) == 2/W(tr) == 1/'
neg "running flag at the end" 's/if (!(dt <= 0.0f)) W(flag) = 0;$/;/'
neg "running flag before the start" 's/if (dt < 0.0f) W(flag) = 0;/;/'
neg "key search" 's/if (!(at(hi) <= t)) break;/if (!(at(hi) < t)) break;/'
neg "last two keys" 's/if (i == n) i--;/if (i == n) { i--; hi -= 24; }/'
neg "reference of the last key" 's/refs + 4 \* n - 4/refs + 4 * n - 8/'
neg "reference of the lower key" 's/4 \* i - (i ? 4 : 0)/4 * i/'
neg "reference of the second channel" 's/ch - 1 < 2 \&\&/ch == 1 \&\&/'
neg "scene version" 's/>= 2) return value_ref/>= 3) return value_ref/'
neg "key kinds" 's/if (kind - 1 >= 2) return va;/if (kind - 1 >= 3) return va;/'
neg "keys at one time" 's/return d > 0 ?/return d >= -5 ?/'
neg "linear rounding" 's/b \* r + a \* (1.0f - r)/a + (b - a) * r/'
neg "tangents" 's/3.0f \* e - n \* (0.0f + q + 2.0f \* p)/3.0f * e - n * (0.0f + p + 2.0f * q)/'
neg "curve rounding" 's/r2 \* r) + n \* p \* r/r2 * r) + n * (p * r)/'
neg "colour channels" 's/if (ch - 7 < 5)/if (ch - 7 < 4)/'
neg "colour's order" 's/(b >> s/(a >> s/'
neg "picture number" 's/if (ch == 6) {/if (0) {/'
neg "picture number's fraction" 's/b == a ? 0.0f : (flt(v) - a)/b == a ? 0.0f : (flt(v))/'
S=src/game/asm_c/csd_step_00284150.cpp; R="$N $S"; N=src/game/asm_c/csd_range_002841E0.cpp
neg "low end" 's/if (F(n + 0xC) < k)/if (F(n + 0xC) <= k)/'
neg "high end" 's/first_from(s + 0x20, hi)/s + 0x24/'
neg "project without scenes" 's/!W(s + 0xC) || //'
neg "project without a handle" 's/ || !held(s + 0x30)//'
neg "outermost begin" 's/if (!W(o)) func/if (1) func/'
neg "outermost end" 's/if (!--W(o)) func_0028CCD0(o);/--W(o); func_0028CCD0(o);/'
neg "order of the scenes" 's/tree_step(n, 4)/tree_step(n, 0)/'
R="src/game/asm_c/csd_track_0028B220.cpp $N"; N=$S
neg "project without scenes (step)" 's/^    if (!W(s + 0xC)) return;//'
neg "time step" 's/)(c, dt)/)(c, dt + 1.0f)/'
neg "order of the scenes (step)" 's/tree_step(n, 4)/tree_step(n, 0)/'
neg "first scene" 's/W(s + 0x2C)/W(s + 0x24)/'
neg "calls before the scenes" 's/^    func_00284CF0(s);//'
