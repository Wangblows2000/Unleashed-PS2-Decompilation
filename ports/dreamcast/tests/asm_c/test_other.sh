#!/bin/sh
# Host equality run of small game natives against the translation of the original binary: key quaternion 0x0039B6B0, vector objects 0x000DB420,
# 0x001F93C0, 0x001F1180, segment / triangle 0x003D4FD0, type test 0x00167E80, model draw 0x00113570, 0x00113790, 0x00113A20 (calls
# recorded), 2D fitting 0x0028BCD0, 0x0028B990, world ray 0x001F2890.
# usage (from ports/dreamcast): sh tests/asm_c/test_other.sh
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_other: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TEST_TMP:-build}/test_other.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT
$PY - $T <<'EOF'
import re, subprocess, sys
T = sys.argv[1]; N = '0039B6B0 000DB420 001F93C0 001F1180 003D4FD0 00167E80 00113570 00113790 00113A20 0028BCD0 0028B990 001F2890'.split()
stub = '000F6260 000F6280 00527C90 00509500 000D9B00 000D9720 000D9650 005169E0 005325B0 00532F30 00532A40 005160C0 00681890 00688688 00689188 005F37A0 0054A410 0054A4D0 005F38B0 005F38C0 005184C0'.split()
seen = set(); todo = list(N)
while todo:
    a = todo.pop()
    if a in seen or a in stub: continue
    seen.add(a)
    s = subprocess.run([sys.executable, 'tools/bin2asm.py', a], capture_output=True, text=True, check=True).stdout
    open(f'{T}/a_{a}.cpp', 'w').write(s); todo += re.findall(r'\b(?:jal|j)\s+func_([0-9A-F]{8})\b', s)
M = {a: f'func_{a} {n}' for a, n in [l.split(' ', 1) for l in '''001F2890 5 8 0 -
001F12D0 1 0 0 -
001F11E0 2 0 0 -
005F37A0 3 0 0 -
0054A410 1 0 0 -
0054A4D0 1 0 0 - k
005F38B0 0 0 0 -
005F38C0 0 0 0 -
005184C0 3 0 0 -
0028BCD0 8 0 0 -
0028B990 8 2 0 -
0028F7D0 0 0 0 - k
0028F7E0 0 0 0 - k
00688688 8 1 0 - w
0067A730 8 0 0 a0 w
00689188 7 0 0 a0 k
0039B6B0 2 0 0 -
00399DB0 1 0 0 -
00399D50 2 0 0 -
00399E70 3 0 0 -
000DB420 3 0 0 -
001F9760 2 0 0 - k
001F93C0 2 0 0 -
001F94C0 1 0 0 - k
00517F30 2 0 0 -
001F1180 2 0 0 -
0016F6D0 2 1 0 -
001F9670 2 1 0 -
00517FD0 2 1 0 - k
003D4FD0 6 0 0 -
000ED2F0 3 0 0 -
000ED300 3 0 0 -
001F9600 3 0 0 -
001F9590 3 0 0 -
00518000 3 0 0 - k
001DA7A0 3 0 0 -
001F96F0 3 0 0 -
00517DF0 3 0 0 - k
001F96E0 2 0 0 -
00517E40 2 0 0 - k
001F93A0 1 0 0 -
00517E70 1 0 0 -
00516E00 0 1 0 -
00516E20 0 1 0 -
00167E80 8 8 0 -
00681890 2 0 0 -
00113570 8 8 0 -
00113790 1 0 0 -
00113A20 3 0 0 -
001139B0 8 8 0 -
001142C0 1 0 0 -
00522DE0 0 0 0 -
00522DD0 1 0 0 - k
000D9530 1 0 0 -
000D9580 4 0 0 -
000DAB50 1 0 0 -
0051EDE0 1 0 0 -
0051E430 3 0 0 - k
000F6260 1 0 0 -
000F6280 1 0 0 -
00527C90 1 0 0 -
00509500 3 0 0 -
000D9B00 5 0 0 -
000D9720 5 0 0 -
000D9650 5 0 0 -
005169E0 2 0 0 -
005160C0 2 1 0 -
005325B0 4 0 0 -
00532F30 5 0 0 -
00532A40 5 0 0 -'''.split('\n')]}
print('functions:', len(seen), 'without a mask:', sorted(seen - set(M)))
open(f'{T}/masks.txt', 'w').write('\n'.join(M.values()) + '\n')
EOF
for f in $T/a_*.cpp; do
  o=$T/m_${f##*/a_}; MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $f $o
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' -e '1i extern "C" unsigned char *h_frame(unsigned);' $o
  for a in 0039B6B0 000DB420 001F93C0 001F1180 003D4FD0 00167E80 00113570 00113790 00113A20 0028BCD0 0028B990 001F2890; do sed -i "s/func_$a/orig_$a/g" $o; done
done
echo 'typedef unsigned u32; typedef int s32; typedef unsigned long long u64; typedef float f32;' > $T/common.h
sed 's/^    f32 mv\[16\]/    static f32 mv[16]/' src/game/asm_c/model_submit_00113A20.cpp > $T/submit.cpp   # its address goes out in 32 bits
sed 's/^    In in /    static In in /; s/ Hit h __attr/ static Hit h __attr/' src/game/asm_c/world_ray_001F2890.cpp > $T/ray.cpp
CXX="g++ -I$T -Isrc/game/asm_c -ffp-contract=off -O1 -w -fno-pie -no-pie -fno-strict-aliasing -frounding-math -Wl,-Ttext-segment=0x58000000"
$CXX -o $T/x tests/asm_c/test_other.cpp $T/m_*.cpp $T/submit.cpp $T/ray.cpp src/game/asm_c/half_quat_0039B6B0.cpp src/game/asm_c/vec3_set_000DB420.cpp src/game/asm_c/vec3_unit_001F93C0.cpp \
  src/game/asm_c/vec3_to4_001F1180.cpp src/game/asm_c/seg_tri_003D4FD0.cpp src/game/asm_c/same_type_00167E80.cpp src/game/asm_c/model_draw_00113570.cpp src/game/asm_c/model_draw_00113790.cpp src/game/asm_c/csd_scale_0028BCD0.cpp src/game/asm_c/csd_place_0028B990.cpp src/game/asm_c/softfp_extendsfdf2_00688688.cpp src/game/asm_c/softfp_truncdfsf2_00689188.cpp -lm
timeout 60 $T/x
