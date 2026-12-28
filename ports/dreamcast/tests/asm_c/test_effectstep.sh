#!/bin/sh
# Host equality run of an effect's update 0x00242EC0 (src/game/asm_c/effect_step_00242EC0.cpp) against the translated original with its matrix and heap helpers.
# usage (from ports/dreamcast): sh tests/asm_c/test_effectstep.sh [cases]
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python} N=${1:-40000}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_effectstep: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TEST_TMP:-build}/test_effectstep.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT
CXX="g++ -include stdint.h -Isrc/game/asm_c -O1 -w -ffp-contract=off -frounding-math -fno-pie -no-pie -fno-strict-aliasing -Wl,-Ttext-segment=0x58000000"; S=src/game/asm_c/effect_step_00242EC0.cpp
printf '%s\n' 'func_00242EC0 1 1 0 -' 'func_00243870 1 0 0 -' 'func_00521130 1 3 0 -' 'func_0051CD20 2 0 0 -' 'func_0051CD90 1 0 0 -' 'func_000D6480 1 0 0 -' 'func_000D64A0 0 0 0 -' 'func_001054A0 4 0 0 -' 'func_002B0400 1 0 0 -' 'func_005182E0 2 0 0 -' > $T/masks.txt
for a in 00242EC0 00521130 0051CD20 0051CD90 000D6480 000D64A0 005182E0; do
  $PY tools/bin2asm.py $a > $T/a.cpp; MIPS2C_TRACE=0 MIPS2C_MASKS=$T/masks.txt python3 tools/mips2c.py $T/a.cpp $T/m_$a.cpp
  sed -i -e 's/func_00242EC0/orig_00242EC0/g' -e 's/dummy; u8 frame/dummy; static u8 frame/' $T/m_$a.cpp; $CXX -c -o $T/m_$a.o $T/m_$a.cpp
done
cat > $T/h.cpp <<'C'
#include <fenv.h>
#include <initializer_list>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
typedef uint32_t u32; typedef uint64_t u64; typedef float f32;
#define PT(a) ((void *)(uintptr_t)(a))
#define W(a) (*(volatile u32 *)(uintptr_t)(a))
#define F(a) (*(volatile f32 *)(uintptr_t)(a))
#define B(a) (*(volatile uint8_t *)(uintptr_t)(a))
#define H 0x30000000u
#define STK 0x881440u
#define BUF (H + 0x1000)
static u32 rec[4096], nr, seed; static void put(u32 v) { if (nr < 4096) rec[nr++] = v; }
extern "C" { u32 dc_mips_argsp; float dc_vu0_vf[32][4] = {{0, 0, 0, 1}}, dc_vu0_acc[4], dc_vu0_q, dc_vu0_i, dc_vu0_sink[4]; u32 dc_vu0_vi[32];
void mips_trap_insn(const char *, const char *) { abort(); } void mips_bad_jump(const char *, u32) { abort(); }
u32 func_00243870(u32 a) { put(1); put(a); return seed >> 3 & 1; } u32 func_002B0400(u32 a) { put(2); put(a); return 0; }
u32 func_001054A0(u32 a, u32 b, u32 c, u32 d) {   /* sees the stack and the heap's number; may end the effect */
    put(3); put(a); put(b); put(c); put(d); const u32 t = W(STK + 12); put(t); put(W(STK + 4)); for (int i = 0; i < 16; i++) put(W(t + 4 * i)); for (int i = 0; i < 10; i++) put(B(0x872C90 + i));
    if (seed & 0x40) B(H + 0x200 + 0x23) = seed >> 8 & 3;
    return seed >> 4 & 1;
}
u32 orig_00242EC0(u32, f32), func_00242EC0(u32, f32); }
static u64 rs = 0x9E3779B97F4A7C15ull; static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static uint8_t m0[0x2000], m1[0x2000]; static u32 r1[4096];
int main(int c, char **v) {
    if (mmap(PT(H), 0x2000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED) return 2;
    for (u32 a : {0x870000u, 0x872000u, 0x881000u}) if (mmap(PT(a), 0x1000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED) return 2;
    fesetround(FE_TOWARDZERO); F(0x8709A8) = 1 / 60.0f;
    const u32 O = H + 0x200; long bad = 0, steps = 0; const long N = atol(v[1]);
    for (long i = 0; i < N; i++) {
        for (u32 a = H; a < H + 0x2000; a += 4) W(a) = rnd();
        seed = rnd(); B(O + 0x20) = rnd() % 4 ? 0 : rnd() % 3; B(O + 0x21) = rnd() % 4 ? rnd() & 3 : rnd(); B(O + 0x22) = rnd(); B(O + 0x23) = rnd() % 3;
        F(O + 0x24) = (rnd() % 100) * 0.0004f; for (int k = 0; k < 3; k++) F(O + 0x5C + 4 * k) = ((int)(rnd() % 20001) - 10000) * 0.1f; if (rnd() & 1) W(O + 0x17C) = 0;
        const f32 dt = rnd() % 5 ? 1 / 30.0f : (rnd() % 50) * 0.0004f;
        W(STK) = 8; W(STK + 4) = rnd() % 9; W(STK + 12) = BUF + 0x40 * W(STK + 4); const u32 k0[3] = { W(STK), W(STK + 4), W(STK + 12) };
        for (int k = 0; k < 10; k++) B(0x872C90 + k) = 0; B(0x872C98) = rnd() % 6;
        const uint8_t h0 = B(0x872C98); memcpy(m0, PT(H), 0x2000); u32 st[2][8]; u32 n1 = 0;
        for (int s = 0; s < 2; s++) {
            memcpy(PT(H), m0, 0x2000); W(STK) = k0[0]; W(STK + 4) = k0[1]; W(STK + 12) = k0[2]; for (int k = 0; k < 10; k++) B(0x872C90 + k) = 0; B(0x872C98) = h0; nr = 0;
            if (s) func_00242EC0(O, dt); else orig_00242EC0(O, dt);
            st[s][0] = W(STK + 4); st[s][1] = W(STK + 12); st[s][2] = W(0x872C90); st[s][3] = W(0x872C94); st[s][4] = W(0x872C98);
            if (!s) { memcpy(m1, PT(H), 0x2000); memcpy(r1, rec, 4 * nr); n1 = nr; }
        }
        /* not compared: the stack above its top (a push that is taken back before anything reads it) */
        if (st[1][0] < 9) { memset(m1 + (st[1][1] - H) + 0x40, 0, 0x40); memset(PT(st[1][1] + 0x40), 0, 0x40); }
        steps += n1 > 4;
        if (n1 != nr || memcmp(r1, rec, 4 * nr) || memcmp(st[0], st[1], 20) || memcmp(m1, PT(H), 0x2000)) if (bad++ < 3) printf("case %ld: %u %u calls\n", i, n1, nr);
    }
    printf("test_effectstep: %ld cases (%ld steps of particles), %ld differ\n", N, steps, bad); return bad != 0;
}
C
run() { $CXX -o $T/x $T/h.cpp $T/m_*.o $1 && timeout 100 $T/x $N; }
run $S
neg() {   # neg NAME SED-EXPR
  sed "$2" $S > $T/n.cpp; if cmp -s $T/n.cpp $S; then echo "test_effectstep: negative control ($1) did not apply"; exit 1; fi
  if run $T/n.cpp > $T/out 2>&1; then echo "test_effectstep: negative control passed: the test cannot see a wrong $1"; exit 1; fi
  echo "test_effectstep: negative control ($1) FAILs as required"
}
neg "heap" 's/ = 5;/ = 4;/'
neg "end read after the step" 's/const uint8_t left = B(o + 0x23);/const uint8_t left = B(o + 0x22) \& 1;/'
neg "place" 's/F(m + 52) = y/F(m + 52) = z/'
neg "time" 's/^    F(o + 0x24) = 0.0f;//'
echo "test_effectstep: PASS"
