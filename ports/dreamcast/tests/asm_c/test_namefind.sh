#!/bin/sh
# Host check of src/platform/dc_namefind.c (0xFE040: an animation by its name) against the original binary with its strings and regular expressions
# (tools/bin2asm.py + tools/mips2c.py).  Negative controls must FAIL.  usage (from ports/dreamcast): sh tests/asm_c/test_namefind.sh   (TD: where, KEEP=1 keeps the dir)
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}; ELF=../../orig/SLUS_218.46
if [ ! -e $ELF ] || [ ! -x $PY ]; then echo "test_namefind: SKIP (no $ELF or $PY)"; exit 0; fi
TD=${TD:-build}; mkdir -p $TD; T=$(mktemp -d $TD/test_namefind.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT
CXX="g++ -O1 -w -fno-pie -no-pie -fno-strict-aliasing"
for a in 000FE040 000FDC40 000FDDD0 000FE5C0 0015BE80 0015C020 0015C0A0 0015B810 0015B400 0015B5A0 0015ACF0 0015A2F0 0015A940 0015A1E0 000DCC90 000D2760 000D6BD0 000D6BF0 000DCE20 000DD1C0 000DD4A0 \
         0011C850 0011C860 0011C870 0067B560 0067D008 0067DA40 0067DA60 0067DA80 0067DA98 0067DAB0 0067DAE8 0067DB00 0067DB18 0067DB30 0067DB50 00681AF0 00683658; do
  $PY tools/bin2asm.py $a > $T/a_$a.cpp
  MIPS2C_TRACE=0 MIPS2C_MASKS=tests/asm_c/wide_rows.txt python3 tools/mips2c.py $T/a_$a.cpp $T/m_$a.cpp
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' -e '1i extern "C" unsigned char *h_frame(unsigned);' $T/m_$a.cpp
  $CXX -c -o $T/m_$a.o $T/m_$a.cpp
done
$CXX -c -o $T/h.o tests/asm_c/test_namefind.cpp
link() { $CXX -Wl,-Ttext-segment=0x58000000 -o $1 $T/h.o $T/m_*.o -x c $2; }
link $T/t src/platform/dc_namefind.c
$T/t $ELF
[ "$NEG" = 0 ] && exit 0
neg() {   # neg NAME SED-EXPR: the mutant must fail
  sed "$2" src/platform/dc_namefind.c > $T/mut.c
  if cmp -s src/platform/dc_namefind.c $T/mut.c; then echo "test_namefind: negative control ($1) did not apply"; exit 1; fi
  if link $T/m $T/mut.c && ! $T/m $ELF > $T/mut.out; then echo "test_namefind: negative control ($1) FAILs as required"
  else echo "test_namefind: negative control passed: the test cannot see a wrong $1"; exit 1; fi
}
neg "case of the entries" "s/^                if (c - 'A' < 26u) c |= 0x20;//"
neg "case of the name" "s/^        if (c - 'A' < 26u) c |= 0x20;/        if (c - 'A' < 26u) c = c;/"
neg "a beginning is enough" 's/if (!c) return (uint32_t)i;/if (!p[1]) return (uint32_t)i;/'
neg "a wildcard taken as a letter" "s/(c == '-')/(c == '-') | (c == '*') | (c == '?')/"
neg "entry size" 's/e += 0x2C/e += 0x28/'
echo "test_namefind PASS"
