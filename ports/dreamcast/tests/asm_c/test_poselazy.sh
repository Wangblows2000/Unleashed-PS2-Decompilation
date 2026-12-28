#!/bin/sh
# usage (from ports/dreamcast): sh tests/asm_c/test_poselazy.sh    (test_poselazy.cpp; controls must fail)
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_poselazy: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d build/test_poselazy.XXXXXX); trap 'rm -rf $T' EXIT
CXX="g++ -O0 -w -fno-pie -no-pie -fno-strict-aliasing -ffp-contract=off -Wl,-Ttext-segment=0x58000000"
A="0039C150 0039AC60 0039B510 0039B6B0 0039B730 0039B850 0039B970 0039B9B0 0039B9F0 0039BA60 0051DA10 00517580 00399D50 00399DB0 00399E10 00399E70 00518EE0 0039BAD0 0039B210 0039B390 0039B450"
for a in $A; do
  $PY tools/bin2asm.py $a > $T/a_$a.cpp
  MIPS2C_TRACE=0 python3 tools/mips2c.py $T/a_$a.cpp $T/m_$a.cpp
  sed -i -e 's/u8 frame\[\([0-9]*\)\] __attribute__((aligned([0-9]*)));/u8 *frame = h_frame(\1);/' -e '1i extern "C" unsigned char *h_frame(unsigned);' $T/m_$a.cpp
done
# the original twice: as itself (world 0) and as what the wrap calls
sed 's/func_0039C150/o_func_0039C150/g' $T/m_0039C150.cpp > $T/o.cpp
sed -i -e 's/func_0039C150/__real_func_0039C150/g' -e 's/func_0039BAD0/__wrap_func_0039BAD0/g' $T/m_0039C150.cpp
for f in tests/asm_c/test_poselazy.cpp $T/o.cpp $T/m_*.cpp; do b=${f##*/}; $CXX -c -o $T/${b%.cpp}.o $f; done
{ sed -n '/^#include/p;/^#define GF_ARGS/,/[^\\]$/p;/^typedef .* gf_u32a;/p;/^typedef .* gf_u16a;/p;/^static inline .*gf_fbits(float/p;/^static inline float gf_ee_divf/,/^}/p;/^#define S32(/p;/^#define S16(/p;/^#define U8M(/p' src/platform/dc_gamefast.c
  sed -n '/^\/\* ---- 0x39BAD0 NNOptMotionObject/,/^#define GF_MQ_FIXED/p' src/platform/dc_gamefast.c
  echo 'uint32_t __real_func_0039C9E0(GF_ARGS) { return 0; } uint32_t __real_func_00529110(uint32_t a, uint32_t b, uint32_t c, uint32_t d) { return 0; } long gf_samples;'; } > $T/n.c
sed -i 's/^static uint32_t gf_pose_sample(GF_ARGS) {/extern long gf_samples; &gf_samples++;/' $T/n.c
one() { gcc -O1 -w -fno-pie -fno-strict-aliasing -ffp-contract=off -Isrc/platform -c -o $T/n.o $1; $CXX -o $T/t $T/test_poselazy.o $T/o.o $T/m_*.o $T/n.o; }
one $T/n.c; $T/t ${1:-4000}
neg() { sed "$2" $T/n.c > $T/x.c; ! cmp -s $T/x.c $T/n.c || { echo "control ($1): nothing changed"; exit 1; }
  one $T/x.c; if $T/t 1500 > $T/out; then echo "control passed: the test cannot see $1"; exit 1; else echo "control ($1) fails as required"; fi; }
neg "a reader that does not ask" 's/if (n < 2 || /if (1 || /'
neg "a late sample at the frame of now" 's/e->fr, 0, 0/NF(o + 0x110), 0, 0/'
neg "the root's node ignored" 's/ else if (!U8M(a0 + 0x20) || S32(a0 + 0x24) == 0xFFFFFFFFu) gf_ps_own/ else gf_ps_own/'
