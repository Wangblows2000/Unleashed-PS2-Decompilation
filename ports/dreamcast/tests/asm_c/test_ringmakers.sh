#!/bin/sh
# Host equality run of the ring makers' update 0x004CD430 (src/game/asm_c/ring_makers_004CD430.cpp) against the translated originals, with the game's own answers
# of the player (0x16C5C0, 0x1CA000) and with other ones.  usage (from ports/dreamcast): sh tests/asm_c/test_ringmakers.sh [cases]
set -e
cd "$(dirname "$0")/../.."
PY=${GAMELINK_PY:-$HOME/src/venv/bin/python} N=${1:-200000}
if [ ! -e ../../orig/SLUS_218.46 ] || [ ! -x $PY ]; then echo "test_ringmakers: SKIP (no ../../orig/SLUS_218.46 or $PY)"; exit 0; fi
mkdir -p build; T=$(mktemp -d ${TEST_TMP:-build}/test_ringmakers.XXXXXX); [ -n "$KEEP" ] || trap 'rm -rf $T' EXIT
CXX="g++ -include stdint.h -Isrc/game/asm_c -ffp-contract=off -O1 -w -fno-pie -no-pie -fno-strict-aliasing -frounding-math -Wl,-Ttext-segment=0x58000000"
for a in 004CD430 004CD4F0 004CD5A0 004CD600 004CD910 004CD950 0038A810 001ED790 0016C5C0 0016DE60 001EF220 001CA000 001E6A40 001E6A50 001856C0 001788D0 001789B0 001789E0 00178A10 00178A50 001F9D00 001F9C50 001F9760 001F94C0 000ED2F0 001F9600 00518000 000DB420; do
  $PY tools/bin2asm.py $a > $T/a.cpp; MIPS2C_TRACE=0 python3 tools/mips2c.py $T/a.cpp $T/m_$a.cpp
  sed -i -e "s/func_\(004CD430\|004CD4F0\|004CD600\)/orig_\1/g" -e 's/dummy; u8 frame/dummy; static u8 frame/' $T/m_$a.cpp
  $CXX -c -o $T/m_$a.o $T/m_$a.cpp
done
cat > $T/h.cpp <<'C'
#include <fenv.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
typedef uint32_t u32; typedef uint64_t u64; typedef float f32;
#define PT(a) ((void *)(uintptr_t)(a))
#define W(a) (*(volatile u32 *)(uintptr_t)(a))
#define HW(a) (*(volatile uint16_t *)(uintptr_t)(a))
#define F(a) (*(volatile f32 *)(uintptr_t)(a))
#define H 0x30000000u
#define SZ 0x4000u
enum { S = H + 0x100, MGR = H + 0x600, PL = H + 0x800, VT = H + 0xA00, O = H + 0x1000, BODY = H + 0x2800, SM = H + 0x2A00, FL = H + 0x2A40, SVT = H + 0x2B00, R = H + 0x3000 };
static u32 made, late;
extern "C" { u32 dc_mips_argsp; float dc_vu0_vf[32][4] = {{0, 0, 0, 1}}, dc_vu0_acc[4], dc_vu0_q, dc_vu0_i, dc_vu0_sink[4]; u32 dc_vu0_vi[32];
void mips_bad_jump(const char *, u32) { abort(); } void mips_trap_insn(const char *, const char *) { abort(); } void *mips_resolve(u32 a) { return PT(a); } void *mips_resolve_w(u32 a, u32, u32, u32) { return PT(a); }
void *dc_ic_miss(void *, u32 a) { return PT(a); } f32 func_001F7DF0(u32) { return 1; }
f32 func_001F93A0(u32 v) { return sqrtf(F(v + 4) * F(v + 4) + F(v) * F(v) + F(v + 8) * F(v + 8)); }   /* 0x517E70 */
/* the place of a new ring is not looked at, only that and when one is made */
u32 func_001F9C80(u32 d, u32) { return d; } u32 func_001F93C0(u32, u32) { return 0; } u32 func_0016F6D0(u32 d, u32) { return d; } u32 func_000ED300(u32 d, u32, u32) { return d; }
u32 func_000D6BD0(u32) { return R + 0x7C0; } u32 func_0041D5C0(u32 m, u32, u32) { made++; HW(m + 4) = 0x10; return m; }
static u32 at2(u32 o, u32 m) { if (W(m) || W(m + 12) != 0x84EF38) abort(); const u32 p = W(m + 16); if (W(o + 0x20) & 1) return 0; for (int i = 0; i < 3; i++) F(p + 4 * i) = F(o + 0x24 + 4 * i); return 1; }
static u32 run2(u32 o, u32 m) { if (W(m) || W(m + 12) != 0x85C548 || (W(m + 16) & 255) || W(m + 20) != 4) abort(); if (W(o + 0x30) & 1) return 0; *(volatile uint8_t *)PT(m + 16) = W(o + 0x30) >> 1 & 1; W(m + 20) = W(o + 0x34); return 1; }
static u32 again(u32 o, u32 m) { late++; *(volatile uint8_t *)PT(m + 16) = W(o + 0x38); return 1; }
u32 orig_004CD430(u32), func_004CD430(u32), orig_004CD4F0(u32), orig_004CD600(u32), func_0016C5C0(u32, u32), func_001CA000(u32, u32); u32 func_004CD4F0(u32 s) { return orig_004CD4F0(s); } u32 func_004CD600(u32 s) { return orig_004CD600(s); } }
static u64 rs = 0x9E3779B97F4A7C15ull; static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static f32 rf(void) { return ((int)(rnd() % 20001) - 10000) * 1e-2f; }
int main(int, char **v) {
    if (mmap(PT(H), SZ, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED || mmap(PT(0x872000), 0x2000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED) return 2;
    fesetround(FE_TOWARDZERO); static uint8_t m0[SZ], m1[SZ]; u32 count[2] = {0}, md = 0;
    for (long i = 0; i < atol(v[1]); i++) {
        for (u32 a = H; a < H + SZ; a += 4) W(a) = rnd() % 5;
        const u32 n = rnd() % 9, k = rnd() % 3; W(0x8733FC) = rnd() % 12 == 0; W(0x872F48) = MGR; W(MGR + 0xC0) = k; for (u32 j = 0; j < 3; j++) W(MGR + 0x94 + 12 * j) = 0; W(MGR + 0x94 + 12 * k) = PL;
        W(PL + 0x1C) = VT; W(VT + 0x104) = (u32)(uintptr_t)(rnd() % 4 ? func_0016C5C0 : at2); W(VT + 0x210) = (u32)(uintptr_t)(rnd() % 4 ? func_001CA000 : run2); W(VT + 4 * 77) = (u32)(uintptr_t)again;
        W(PL + 0x170) = O; W(O + 0xD0) = BODY; W(O + 0x37C) = SM; W(SM + 8) = FL; W(FL) = rnd(); W(FL + 4) = rnd() << 8 | rnd() % 256; for (int j = 0; j < 3; j++) F(BODY + 0x50 + 4 * j) = rf(), F(PL + 0x24 + 4 * j) = rf(), F(S + 0xF0 + 4 * j) = rf();
        W(O + 0x1130) = rnd() % 5; W(PL + 0x20) = rnd() % 9 == 0; W(PL + 0x30) = rnd() % 8; W(S + 0x1C) = SVT; for (int j = 0; j < 8; j++) W(SVT + 4 * j) = (u32)(uintptr_t)func_001F7DF0;
        W(S + 0x19C) = n; F(S + 0x1A4) = rnd() % 200; W(S + 0x1A8) = rnd() % 2; W(S + 0x3AC) = rnd() % 4 == 0; F(S + 0x1A0) = 1;
        const u32 same = rnd() % 3, fl = rnd() % 16 & ~1u; for (u32 j = 0; j < n; j++) { W(S + 0x1AC + 4 * j) = rnd() % 6 ? R + 0x80 * j : 0; HW(R + 0x80 * j + 4) = same ? fl : rnd() % 16; }
        memcpy(m0, PT(H), SZ); u32 c[2];
        for (int s = 0; s < 2; s++) { memcpy(PT(H), m0, SZ); const u32 b = made; (s ? func_004CD430 : orig_004CD430)(S); c[s] = made - b; if (!s) memcpy(m1, PT(H), SZ); }
        if (c[0] != c[1] || memcmp(m1, PT(H), SZ)) { printf("test_ringmakers: FAIL case %ld (rings made %u, %u)\n", i, c[0], c[1]); return 1; }
        count[memcmp(m0, m1, SZ) != 0]++; md += c[0];
    }
    if (!md || !late || !count[0] || !count[1]) { printf("test_ringmakers: FAIL not everything tried\n"); return 1; }
    printf("test_ringmakers: %u cases with changes, %u without, %u rings made, %u starts again, 0 wrong\n", count[1], count[0], md, late / 2); return 0;
}
C
$CXX -c -o $T/h.o $T/h.cpp
sed -e 's/^    u32 msg\[6\]; f32 pos\[4\];/    static u32 msg[6]; static f32 pos[4];/' src/game/asm_c/ring_makers_004CD430.cpp > $T/n.cpp   # addresses of 32 bits
run() { $CXX -o $T/x $T/h.o $T/m_*.o $T/n.cpp -lm && timeout 100 $T/x $N; }
run
neg() { cp $T/n.cpp $T/keep; sed -i "$2" $T/n.cpp; cmp -s $T/keep $T/n.cpp && { echo "test_ringmakers: negative control ($1) did not apply"; exit 1; }
  if run > $T/out 2>&1; then echo "test_ringmakers: negative control ($1) passed"; exit 1; fi; grep -q "FAIL case" $T/out || { cat $T/out; exit 1; }; cp $T/keep $T/n.cpp; echo "test_ringmakers: negative control ($1) FAILs as required"; }
neg "hidden rings stay hidden" 's/show ? any & 8 : /show ? 0 : /'
neg "direction" 's/way == 1/way == 2/'
neg "near player" 's/F(s + 0x1A4)) return 0/F(s + 0x1A4) * .9f) return 0/'
neg "empty slot" 's/ W(s + 0x3AC) = 1;//'
echo "test_ringmakers: PASS"
