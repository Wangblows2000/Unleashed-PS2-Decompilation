/* harness of test_matanim.sh: random sets, tracks and times (also exactly on keys and ends); the calls that stay are recorded with what they get;
 * compared bit by bit: materials, record. */
#include <fenv.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
typedef uint32_t u32; typedef int32_t s32; typedef uint64_t u64; typedef float f32;
#define PT(a) ((void *)(uintptr_t)(a))
#define W(a) (*(volatile u32 *)(uintptr_t)(a))
#define F(a) (*(volatile f32 *)(uintptr_t)(a))
#define H 0x30000000u
static u32 rec[4096], nr, kinds[32];
static u32 put(u32 k, u32 a, u32 b, u32 c, f32 u) { u32 v[5] = {k, a, b, c}; memcpy(&v[4], &u, 4); u32 h = 0x811C9DC5u; for (u32 x : v) { rec[nr++ & 4095] = x; h = (h ^ x) * 0x01000193u; } return h; }
extern "C" {
u32 dc_mips_argsp; void mips_trap_insn(const char *, const char *) { abort(); } void mips_bad_jump(const char *, u32) { abort(); }
void *mips_resolve(u32) { abort(); } void *dc_ic_miss(void *, u32) { abort(); } void *dc_ic_miss_w(void *, u32, u32, u32, u32) { abort(); }
#define TR(a) u32 func_00##a(u32 i, u32 t, f32 u) { return put(0x##a, i, t, 0, u); }
TR(5300E0) TR(530400) TR(530520) TR(530600) TR(5308A0) TR(530960)
#define KEY(a) u32 func_00##a(u32 k, u32 n, u32 o, f32 u) { const u32 h = put(0x##a, k, n, o, u); W(o) = h; return h; }
KEY(51CB80) KEY(51A4F0) KEY(51B010) KEY(51C500)
u32 func_0051CAF0(u32 k, u32 n, u32 o, f32 u) { const u32 h = put(0x51CAF0, k, n, 0, u); W(o) = h & 0x100; return h; }
u32 func_00530030(u32 a, u32 b, u32 c) { return put(0x530030, a, b, c, 0); }
u32 orig_00530E80(u32, u32, u32, u32, f32), func_00530E80(u32, u32, u32, u32, f32);
}
static u64 rs = 0x9E3779B97F4A7C15ull;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static u32 of(const u32 *l, int n) { return l[rnd() % n]; }
#define ONE(...) ({ static const u32 l_[] = {__VA_ARGS__}; of(l_, sizeof(l_) / 4); })
int main(int c, char **v) {
    if (mmap(PT(H), 0x10000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED) return 2;
    if (mmap(PT(0x872000), 0x1000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED) return 2;
    F(0x8728D8) = 1e-3f;
    fesetround(FE_TOWARDZERO);
    const u32 SET = H, REST = H + 0x40, AN = H + 0x80, SK = H + 0xC0, IT = H + 0x100, IR = H + 0x140, TK = H + 0x200, KEYS = H + 0x800, MAT = H + 0x4000, MR = H + 0x8000;
    const long N = c > 1 ? atol(v[1]) : 20000; long bad = 0, calls = 0;
    static uint8_t m0[0x10000], m1[0x10000]; static u32 r1[4096];
    for (long i = 0; i < N && bad < 5; i++) {
        for (u32 a = H; a < H + 0xC000; a += 4) W(a) = rnd() & 0x3FFFFFFF;
        const u32 n = 1 + rnd() % 6, tn = 1 + rnd() % 14;
        W(SET + 0x10) = n; W(SET + 0x14) = IT; W(REST + 0x14) = IR; W(AN) = rnd() % 2 ? 0x20000 : 0; W(AN + 0xC) = tn; W(AN + 0x10) = TK;
        for (u32 k = 0; k < n; k++) {
            W(IT + 8 * k) = W(IR + 8 * k) = ONE(0x800, 0x800, 0x400, 0x200); W(IT + 8 * k + 4) = MAT + 0x200 * k; W(IR + 8 * k + 4) = MR + 0x200 * k; W(SK + 4 * k) = k && rnd() % 5 == 0;
            if (rnd() % 3 == 0) W(MR + 0x200 * k + 0x1C) = 0x43000000;
        }
        const f32 t = (rnd() % 640) * 0.0625f; u32 item = 0;
        for (u32 k = 0; k < tn; k++) {
            const u32 q = TK + 0x28 * k; const u32 kd = k ? ONE(0x100, 0x200, 0x400, 0x1000, 0x2000, 0x10000, 0x20000, 0x40000, 0x80000, 0x200000, 0x400000, 0x800000, 0x800000, 0x1000000, 0x1000000, 0x1800000, 0x1800000) : 0x1800000;
            if (k) item += rnd() % 2;
            if (kd & 0x1800000 && item < n && W(IT + 8 * item) == 0x200) W(IT + 8 * item) = W(IR + 8 * item) = 0x400;   /* the original has no place for others */
            W(q) = kd; W(q + 8) = kd & 0x1E00000 ? item | (rnd() % 3) << 16 : item;
            const f32 lo = rnd() % 160 * 0.0625f, hi = lo + (1 + rnd() % 320) * 0.0625f;
            W(q + 4) = (k ? ONE(0x10000, 0x20000, 0x40000, 0x80000, 0x100000, 0x40, 0x10000) : 0x10000) | ONE(1, 2, 2, 2, 4, 0x10, 0x20);
            F(q + 0xC) = k ? rnd() % 200 * 0.0625f : -1; F(q + 0x10) = k ? rnd() % 4 ? F(q + 0xC) + rnd() % 400 * 0.0625f : t : 1e6f; F(q + 0x14) = lo; F(q + 0x18) = hi;
            const u32 nk = 1 + rnd() % 9; W(q + 0x1C) = nk; W(q + 0x24) = KEYS + 0x80 * k;
            const u32 sz = (kd == 0x1800000 && 1) ? 12 : 8; f32 at = 0;
            for (u32 j = 0; j < nk; j++) { const u32 a = KEYS + 0x80 * k + sz * j; F(a) = at; at += (1 + rnd() % 64) * 0.0625f; F(a + 4) = (s32)(rnd() % 2001 - 1000) * 0.013f; if (sz == 12) F(a + 8) = (s32)(rnd() % 2001 - 1000) * 0.017f; }
        }
        const u32 sk = rnd() % 3 ? 0 : SK;
        memcpy(m0, PT(H), 0x10000); u32 n1 = 0;
        for (int s = 0; s < 2; s++) {
            memcpy(PT(H), m0, 0x10000); nr = 0;
            s ? func_00530E80(SET, REST, AN, sk, t) : orig_00530E80(SET, REST, AN, sk, t);
            if (!s) { memcpy(m1, PT(H), 0x10000); memcpy(r1, rec, sizeof r1); n1 = nr; }
        }
        calls += nr;
        if (n1 != nr || memcmp(r1, rec, 4 * nr) || memcmp(m1, PT(H), 0x10000)) {
            bad++; printf("FAIL %ld: record %u %u\n", i, n1, nr);
            for (u32 j = 0, m = 0; j < 0x10000 && m < 9; j += 4) if (*(u32 *)(m1 + j) != W(H + j)) { printf("  %x: %x %x (before %x)\n", j, *(u32 *)(m1 + j), W(H + j), *(u32 *)(m0 + j)); m++; }
            for (u32 j = 0, m = 0; j < nr && m < 9; j++) if (r1[j] != rec[j]) { printf("  record %u: %x %x\n", j, r1[j], rec[j]); m++; }
        }
    }
    printf("test_matanim: %ld cases, %ld calls, %ld wrong\n", N, calls / 5, bad);
    return bad != 0;
}
