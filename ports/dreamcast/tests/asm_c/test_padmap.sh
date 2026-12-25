#!/bin/sh
# Host check of the pad's action map (src/game/asm_c/pad_map_000E2160.cpp, pad_on_000E29D0.cpp, pad_off_000E2B30.cpp, pad_reset_000E1400.cpp)
# against the original binary: tools/bin2asm.py + tools/mips2c.py of SLUS_218.46, over random pad histories (tests/asm_c/test_padmap.cpp).
# usage (from ports/dreamcast): sh tests/asm_c/test_padmap.sh [HISTORIES]
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}; E=../../orig/SLUS_218.46
if [ ! -e $E ] || [ ! -x $PY ]; then echo "test_padmap: SKIP (no $E or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TMPDIR:-build}/test_padmap.XXXXXX); trap 'rm -rf $T' EXIT
CXX="g++ -O1 -w -fno-pie -no-pie -ffp-contract=off -fno-strict-aliasing -frounding-math -Wl,-Ttext-segment=0x58000000"
NAT="000E2160 000E29D0 000E2B30 000E1400"; ALL="$NAT 000E1340 000E1480 000E14B0 000E14D0 000E15F0 000E1630 000E25C0 000E2820 000E2890 000E28F0 000E2960 000E29C0 000E2C90 000E2EA0 004E1A90"
for a in $ALL; do   # ref_X: the original; func_X: the same code for what the natives call and do not replace
  $PY tools/bin2asm.py $a > $T/a.cpp; MIPS2C_TRACE=0 python3 tools/mips2c.py $T/a.cpp $T/m.cpp
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' -e '1i extern "C" unsigned char *h_frame(unsigned);' $T/m.cpp
  case " $NAT " in *" $a "*) ;; *) $CXX -c -o $T/f_$a.o $T/m.cpp;; esac
  sed 's/func_000E/ref_000E/g; s/func_004E/ref_004E/g' $T/m.cpp > $T/r.cpp; $CXX -c -o $T/r_$a.o $T/r.cpp
done
for f in map_000E2160 on_000E29D0 off_000E2B30 reset_000E1400; do $CXX -c -o $T/n_$f.o src/game/asm_c/pad_$f.cpp; done
$CXX -o $T/t tests/asm_c/test_padmap.cpp $T/*.o; $T/t $E ${1:-3000}
