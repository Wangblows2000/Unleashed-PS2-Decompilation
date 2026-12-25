#!/bin/sh
# Host check of the contact row builder (src/game/asm_c/hk_contact_005AFA40.cpp) against the original 0x005AFA40 (bin2asm + mips2c) with its
# VU0 micro program: random manifolds, all memory compared.   usage (from ports/dreamcast): sh tests/asm_c/test_hkcontact.sh [CALLS]
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}; N=${1:-200000}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_hkcontact: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TMPDIR:-build}/test_hkcontact.XXXXXX); trap 'rm -rf $T' EXIT
echo 'func_005AFA40 4 0 0 -' > $T/masks.txt
CXX="g++ -I$T -Isrc/platform -Isrc/game/asm_c -ffp-contract=off -O1 -w -fno-pie -no-pie -fno-strict-aliasing -frounding-math -Wl,-Ttext-segment=0x58000000"
$PY tools/bin2asm.py 005AFA40 > $T/a.cpp; MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $T/a.cpp $T/m.cpp
sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' -e "s/func_005AFA40/orig_005AFA40/g" -e '1i extern "C" unsigned char *h_frame(unsigned);' $T/m.cpp
python3 tools/vu0_extract.py $T/vu0 > /dev/null 2>&1; python3 tools/vu1c.py --vu0 --files 1 --chunks $T/vu0/chunks.json --out $T/vu0/gen > /dev/null 2>&1
for f in 00 tab; do $CXX -x c -c -o $T/vu0_$f.o $T/vu0/gen/vu0_gen_$f.c; done
$CXX -o $T/x tests/asm_c/test_hkcontact.cpp $T/m.cpp src/game/asm_c/hk_contact_005AFA40.cpp $T/vu0_00.o $T/vu0_tab.o -lm
$T/x ../../orig/SLUS_218.46 $N
