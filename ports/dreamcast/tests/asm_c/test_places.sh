#!/bin/sh
# Host equality run of the sounds of places 0x00114ED0 (src/game/asm_c/places_heard_00114ED0.cpp) against the translated original.
# usage (from ports/dreamcast): sh tests/asm_c/test_places.sh [cases]
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python} N=${1:-20000}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_places: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TEST_TMP:-build}/test_places.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT
CXX="g++ -include stdint.h -O1 -w -ffp-contract=off -frounding-math -fno-pie -no-pie -fno-strict-aliasing -Wl,-Ttext-segment=0x58000000"; S=src/game/asm_c/places_heard_00114ED0.cpp
printf '%s\n' 'func_00114ED0 3 1 0 -' 'func_002C5D30 4 1 0 -' 'func_002C2510 1 0 0 -' 'func_00539F80 3 0 0 -' 'func_002C5000 4 0 0 -' 'func_001F9760 2 0 0 -' 'func_001F94C0 1 0 0 -' > $T/masks.txt
for a in 00114ED0 001F9760 001F94C0; do
  $PY tools/bin2asm.py $a > $T/a.cpp; MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $T/a.cpp $T/m_$a.cpp
  sed -i -e 's/func_00114ED0/orig_00114ED0/g' -e 's/dummy; u8 frame/dummy; static u8 frame/' $T/m_$a.cpp; $CXX -c -o $T/m_$a.o $T/m_$a.cpp
done
cat > $T/h.cpp <<'C'
#include <fenv.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
typedef uint32_t u32; typedef uint64_t u64; typedef float f32;
#define PT(a) ((void *)(uintptr_t)(a))
#define W(a) (*(volatile u32 *)(uintptr_t)(a))
#define F(a) (*(volatile f32 *)(uintptr_t)(a))
#define GP 0x00877F70u
#define H 0x30000000u
static u32 rec[2048], nr; static u32 put(u32 a, u32 b, u32 c, u32 d, u32 e) { u32 v[5] = {a, b, c, d, e}; for (u32 x : v) if (nr < 2048) rec[nr++] = x; return a * 77 + b; }
extern "C" { u32 dc_mips_argsp; void mips_trap_insn(const char *, const char *) { abort(); } void mips_bad_jump(const char *, u32) { abort(); }
u32 func_002C5D30(u32 a, u32 b, u32 c, u32 d, f32 f) { u32 u; memcpy(&u, &f, 4); put(1, a, b, c, d); return put(u, F(b) > 0, 0, 0, 0) % 3 ? a ^ b : ~0u; }
u32 func_002C2510(u32 a) { return put(2, a, 0, 0, 0); } u32 func_00539F80(u32 a, u32 b, u32 c) { return put(3, a, b, c, 0); } u32 func_002C5000(u32 a, u32 b, u32 c, u32 d) { return put(4, a, b, c, d); }
u32 orig_00114ED0(u32, u32, u32, f32), func_00114ED0(u32, u32, u32, f32); }
static u64 rs = 0x9E3779B97F4A7C15ull; static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); } static f32 rf(f32 k) { return ((int)(rnd() % 20001) - 10000) * 1e-4f * k; }
int main(int, char **v) {
    if (mmap(PT(H), 0x2000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED || mmap(PT(0x872000), 0x3000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED) return 2;
    fesetround(FE_TOWARDZERO); const long N = atol(v[1]); long calls = 0; static uint8_t m0[0x2000], m1[0x2000], g0[0x3000], g1[0x3000]; static u32 r1[2048]; const u32 L = H + 0x400;
    for (long i = 0; i < N; i++) {
        W(GP - 0x5028) = H; for (int k = 0; k < 3; k++) F(H + 0xF0 + 4 * k) = rf(40);
        W(GP - 0x4D0C) = rnd() % 3 ? 0x874A00 : 0; *(uint8_t *)PT(GP - 0x5344) = rnd() % 2; W(0x874A00) = rnd() % 4 ? 0x101 : 0x100; W(0x874A04) = rnd() % 5 ? 0xABC0 : 0; const u32 n = rnd() % 20;
        for (u32 k = 0; k < 20; k++) { const u32 l = L + 64 * k; for (int j = 0; j < 16; j++) W(l + 4 * j) = rnd(); if (rnd() % 6 == 0) W(l) |= 0xFFFF0000u; if (rnd() % 6 == 0) W(l + 4) = 0; if (rnd() % 2) W(l + 8) = ~0u;
            F(l + 0x10) = 200 + rf(200) * 9; F(l + 0x14) = rnd() % 3 ? 0 : rf(2); for (int j = 0; j < 3; j++) F(l + 0x20 + 4 * j) = F(H + 0xF0 + 4 * j) + rf(30); if (rnd() % 9 == 0) { F(l + 0x20) = F(H + 0xF0); F(l + 0x24) = F(H + 0xF4); F(l + 0x28) = F(H + 0xF8) + 4; F(l + 0x10) = 16; } }
        const f32 t = rnd() % 5 ? 1 / 30.f : 1; memcpy(m0, PT(H), 0x2000); memcpy(g0, PT(0x872000), 0x3000); u32 n1 = 0;
        for (int s = 0; s < 2; s++) {
            memcpy(PT(H), m0, 0x2000); memcpy(PT(0x872000), g0, 0x3000); nr = 0; s ? func_00114ED0(1, n, L, t) : orig_00114ED0(1, n, L, t);
            if (!s) { memcpy(m1, PT(H), 0x2000); memcpy(g1, PT(0x872000), 0x3000); memcpy(r1, rec, sizeof rec); n1 = nr; }
        }
        calls += nr / 5;
        if (n1 != nr || memcmp(r1, rec, 4 * nr) || memcmp(m1, PT(H), 0x2000) || memcmp(g1, PT(0x872000), 0x3000)) { printf("test_places: FAIL case %ld record %u %u\n", i, n1, nr); return 1; }
    }
    printf("test_places: %ld lists, %ld calls, 0 wrong\n", N, calls); return 0;
}
C
$CXX -c -o $T/h.o $T/h.cpp
run() { $CXX -o $T/x $T/h.o $T/m_*.o $1 && timeout 100 $T/x $N; }
run $S
neg() { sed "$2" $S > $T/n.cpp; cmp -s $T/n.cpp $S && { echo "test_places: negative control ($1) did not apply"; exit 1; }
  if run $T/n.cpp > $T/out 2>&1; then echo "test_places: negative control ($1) passed"; exit 1; fi; echo "test_places: negative control ($1) FAILs as required"; }
neg "edge of the radius" 's/dz \* dz < F/dz * dz <= F/'
neg "flags" 's/& 6) == 6/\& 6) != 0/'
neg "wait" 's/if (wait > 0.0f)/if (wait >= 0.0f)/'
neg "place once started" 's/|= 4;/|= 0;/'
echo "test_places: PASS"
