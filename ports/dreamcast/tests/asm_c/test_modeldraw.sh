#!/bin/sh
# Host equality run of the drawing of a model 0x000D9CF0 / 0x000D9DD0 and of the shine's matrix 0x0051E560 (src/game/asm_c/model_*.cpp,
# light_dirs_0051E560.cpp) against the translated originals. usage (from ports/dreamcast): sh tests/asm_c/test_modeldraw.sh [cases]
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python} N=${1:-20000}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_modeldraw: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TEST_TMP:-build}/test_modeldraw.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT
L="000D9CF0 000D9DD0 0051E560 0051E430 003D7D90 005182E0 00536480 005362C0"
CXX="g++ -include stdint.h -Isrc/game/asm_c -ffp-contract=off -O1 -w -fno-pie -no-pie -fno-strict-aliasing -frounding-math -Wl,-Ttext-segment=0x58000000"
while read f n; do echo "func_$f $n 0 0 -"; done > $T/masks.txt <<'M'
000D9CF0 4
000D9DD0 4
0051E560 2
0051E430 3
003D7D90 1
005182E0 2
00536480 2
005362C0 2
005184C0 3
005169E0 2
005325B0 4
00532F30 5
00532A40 5
0051D960 7
00518E40 6
005316A0 5
0052CA90 5
005239A0 5
00536A60 2
M
for a in $L; do
  $PY tools/bin2asm.py $a > $T/a.cpp; MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $T/a.cpp $T/m_$a.cpp
  sed -i -e "s/func_\($(echo $L | sed 's/ /\\|/g')\)/orig_\1/g" -e 's/dummy; u8 frame/dummy; static u8 frame/' $T/m_$a.cpp
  $CXX -c -o $T/m_$a.o $T/m_$a.cpp
done
cat > $T/h.cpp <<'C'
#include <initializer_list>
#include <fenv.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
typedef uint32_t u32; typedef uint64_t u64; typedef float f32;
#define PT(a) ((void *)(uintptr_t)(a))
#define W(a) (*(volatile u32 *)(uintptr_t)(a))
#define F(a) (*(volatile f32 *)(uintptr_t)(a))
#define H 0x30000000u
static u32 rec[256], nr, seen;
static u32 put(u32 k, u32 a = 0, u32 b = 0, u32 c = 0, u32 d = 0, u32 e = 0, u32 f = 0, u32 g = 0) { for (u32 x : {k, a, b, c, d, e, f, g}) rec[nr++] = x; return k; }
static u32 mt(u32 a) { for (int i = 0; i < 16; i++) rec[nr++] = W(a + 4 * i); return 0; }
extern "C" { u32 dc_mips_argsp; float dc_vu0_vf[32][4] = {{0, 0, 0, 1}}, dc_vu0_acc[4], dc_vu0_q, dc_vu0_i, dc_vu0_sink[4]; u32 dc_vu0_vi[32];
void mips_bad_jump(const char *, u32) { abort(); } void mips_trap_insn(const char *, const char *) { abort(); }
u32 func_005184C0(u32 d, u32 a, u32 b) { put(1, 0, a, b); for (int i = 0; i < 16; i++) W(d + 4 * i) = W(b + 4 * i) ^ i; return d; }
u32 func_005169E0(u32 o, u32 m) { put(2, o); mt(m); return seen; } u32 func_005325B0(u32 a, u32 b, u32 m, u32 d) { put(3, a, b, 0, d); return mt(m); }
u32 func_00532F30(u32 a, u32 m, u32 c, u32 d, u32 e) { put(4, a, 0, c, d, e); return mt(m); } u32 func_00532A40(u32 a, u32 m, u32 c, u32 d, u32 e) { put(5, a, 0, c, d, e); return mt(m); }
u32 func_0051D960(u32 a, u32 b, u32 c, u32 d, u32 m, u32 f, u32 g) { put(6, a, b, c, d, 0, f, g); return mt(m); } u32 func_00518E40(u32 a, u32 b, u32 c, u32 m, u32 f, u32 g) { put(7, a, b, c, 0, f, g); return mt(m); }
u32 func_005316A0(u32 a, u32 b, u32 c, u32 d, u32 e) { return put(8, a, b, c, d, e); } u32 func_0052CA90(u32 a, u32 b, u32 c, u32 d, u32 e) { return put(9, a, b, c, d, e); }
u32 func_005239A0(u32 a, u32 b, u32 c, u32 d, u32 e) { return put(10, a, b, c, d, e); } u32 func_00536A60(u32 k, u32 m) { put(11, k); return mt(m); }
u32 orig_000D9CF0(u32, u32, u32, u32), func_000D9CF0(u32, u32, u32, u32), orig_000D9DD0(u32, u32, u32, u32), func_000D9DD0(u32, u32, u32, u32), orig_0051E560(u32, u32), func_0051E560(u32, u32); }
static u64 rs = 0x9E3779B97F4A7C15ull; static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
int main(int, char **v) {
    if (mmap(PT(H), 0x1000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED || mmap(PT(0x873000), 0x1000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED) return 2;
    fesetround(FE_TOWARDZERO);
    const u32 M = H + 0x40, O = H + 0x100, S = H + 0x140, B = H + 0x200, K = H + 0x400; const long N = atol(v[1]); static uint8_t m0[0x1000], m1[0x1000]; static u32 r1[256];
    W(0x877F70 - 0x42E0) = K;
    for (long i = 0; i < N; i++) {
        for (u32 a = H; a < H + 0x1000; a += 4) F(a) = ((int)(rnd() % 20001) - 10000) * 1e-4f;
        if (rnd() % 9 == 0) for (int k = 0; k < 3; k++) F(M + 16 * k + 4 * (rnd() % 1)) = 0;
        W(O + 4) = S; W(O + 0x14) = B; W(S + 0x28) = rnd() % 40; W(O + 0x18) = rnd() % 2 * rnd(); W(O + 0x1C) = rnd() % 2 * rnd(); seen = rnd() % 3;
        const u32 w = rnd() % 3, x = rnd(), y = rnd() % 6; memcpy(m0, PT(H), 0x1000); u32 n1 = 0;
        for (int s = 0; s < 2; s++) {
            memcpy(PT(H), m0, 0x1000); nr = 0;
            if (w == 0) s ? func_000D9CF0(M, O, x, y) : orig_000D9CF0(M, O, x, y); else if (w == 1) s ? func_000D9DD0(M, O, x, y) : orig_000D9DD0(M, O, x, y); else s ? func_0051E560(M, x) : orig_0051E560(M, x);
            if (!s) { memcpy(m1, PT(H), 0x1000); memcpy(r1, rec, sizeof rec); n1 = nr; }
        }
        if (n1 != nr || memcmp(r1, rec, 4 * nr) || memcmp(m1, PT(H), 0x1000)) { printf("test_modeldraw: FAIL case %ld way %u\n", i, w); for (u32 j = 0; j < nr; j++) if (r1[j] != rec[j]) printf("  %u: %x %x\n", j, r1[j], rec[j]); return 1; }
    }
    printf("test_modeldraw: %ld cases, 0 wrong\n", N); return 0;
}
C
$CXX -c -o $T/h.o $T/h.cpp
for f in model_rest_000D9CF0 model_move_000D9DD0 light_dirs_0051E560; do sed -e 's/^    mat m;/    static mat m;/' -e 's/^    alignas(32) f32 m/    alignas(32) static f32 m/' src/game/asm_c/$f.cpp > $T/$f.cpp; done   # addresses of 32 bits
run() { $CXX -o $T/x $T/h.o $T/m_*.o $T/model_rest_000D9CF0.cpp $T/model_move_000D9DD0.cpp $T/light_dirs_0051E560.cpp -lm && timeout 100 $T/x $N; }
run
neg() { cp $T/$2.cpp $T/keep; sed -i "$3" $T/$2.cpp; cmp -s $T/keep $T/$2.cpp && { echo "test_modeldraw: negative control ($1) did not apply"; exit 1; }
  if run > $T/out 2>&1; then echo "test_modeldraw: negative control ($1) passed"; exit 1; fi; cp $T/keep $T/$2.cpp; echo "test_modeldraw: negative control ($1) FAILs as required"; }
neg "way to draw" model_rest_000D9CF0 's/~2u/~3u/'
neg "second motion" model_move_000D9DD0 's/if (two)/if (!two)/'
neg "direction" light_dirs_0051E560 's/s\[1\], s\[5\], s\[9\]/s[1], s[5], s[8]/'
echo "test_modeldraw: PASS"
