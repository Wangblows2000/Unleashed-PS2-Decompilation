#!/bin/sh
# Host equality run of the state machine's message and update functions and the task holder (src/game/asm_c/state_msg_00163B90.cpp,
# state_update_00161D50.cpp, task_update_001688A0.cpp) against the translations of the originals.
# usage (from ports/dreamcast): sh tests/asm_c/test_state.sh
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_state: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TEST_TMP:-build}/test_state.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT
FNS="00163B90 00161D50 001688A0 001660D0 001660F0 00165FA0 000F9970 000FEA60 00163F00 00164730 00168D30"
for f in $FNS; do case $f in 001688A0) echo "func_$f 2 0 0 a1";; 00165FA0|000F9970) echo "func_$f 4 0 0 -";; 001660?0|000FEA60|00163F00|00164730|00168D30) echo "func_$f 1 0 0 -";; *) echo "func_$f 2 0 0 -";; esac; done > $T/masks.txt
printf '%s\n' 'func_00164CD0 2 1 0 -' 'func_00164F90 2 0 0 -' 'func_001661C0 2 0 0 -' 'func_001690E0 3 0 0 -' 'func_00169360 2 0 0 -' \
  'func_0067D008 2 0 0 -' 'func_0067B560 0 0 0 -' 'func_000D6BD0 1 0 0 -' 'func_000D6BF0 1 0 0 -' >> $T/masks.txt
SRC=
for f in $FNS; do
  $PY tools/bin2asm.py $f > $T/a.cpp
  MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $T/a.cpp $T/m$f.cpp
  sed -i -E 's/func_(00163B90|00161D50|001688A0)/orig_\1/g' $T/m$f.cpp; SRC="$SRC $T/m$f.cpp"
done
echo 'typedef unsigned u32; typedef int s32; typedef unsigned long long u64; typedef float f32;' > $T/common.h
# stacks below 4 GiB: the originals pass addresses of locals in 32 bits
CXX="g++ -I$T -Isrc/game/asm_c -ffp-contract=off -O1 -w -fno-pie -no-pie -fno-strict-aliasing -frounding-math -pthread -Wl,-Ttext-segment=0x58000000"
$CXX -o $T/x tests/asm_c/test_state.cpp $SRC src/game/asm_c/state_msg_00163B90.cpp src/game/asm_c/state_update_00161D50.cpp src/game/asm_c/task_update_001688A0.cpp
timeout 60 $T/x
