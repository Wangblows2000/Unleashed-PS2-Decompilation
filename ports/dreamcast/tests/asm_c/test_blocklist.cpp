/* harness of test_blocklist.sh: random zones around random points; the list, the section object and the zones have to be equal afterwards */
#include <fenv.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
typedef uint32_t u32; typedef uint64_t u64; typedef float f32;
#define PT(a) ((void *)(uintptr_t)(a))
#define M(a) (*(u32 *)PT(a))
#define FA(a) (*(f32 *)PT(a))
#define M16(a) (*(int16_t *)PT(a))
#define H 0x30000000u
enum { L = H, Q = H + 0x100, PTS = H + 0x140, Z = H + 0x200, SIZE = 0xC00, SEC = 0x87F7B0 };
extern "C" { u32 dc_mips_argsp; float dc_vu0_vf[32][4], dc_vu0_acc[4], dc_vu0_q, dc_vu0_i, dc_vu0_sink[4]; u32 dc_vu0_vi[32];
void mips_trap_insn(const char *, const char *) { puts("trap"); } void mips_bad_jump(const char *, u32) { puts("jump"); }
void *mips_resolve(u32) { puts("resolve"); return 0; } void *mips_resolve_w(u32, u32, u32, u32) { return 0; }
u32 func_0067ECC8(u32 d, u32 v, u32 n) { memset(PT(d), v, n); return d; } u32 orig_001159E0(u32, u32), func_001159E0(u32, u32); }
static u64 rs = 0x9E3779B97F4A7C15ull;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static f32 rf(f32 lo, f32 hi) { return lo + (hi - lo) * (rnd() & 0xFFFFF) / 1048576.0f; }
static uint8_t q[3][SIZE + 0x40];
static void get(int k) { memcpy(q[k], PT(H), SIZE); memcpy(q[k] + SIZE, PT(SEC), 0x40); }
static void put(void) { memcpy(PT(H), q[0], SIZE); memcpy(PT(SEC), q[0] + SIZE, 0x40); }
static void *run(void *) {
    long bad = 0, some = 0, sect = 0; const int N = 200000; fesetround(FE_TOWARDZERO);
    for (int i = 0; i < N; i++) {
        for (u32 k = 0; k < SIZE; k += 4) M(H + k) = rnd(); for (u32 k = 0; k < 0x40; k += 4) M(SEC + k) = rnd() % 4;
        const u32 r = rnd() % 9; M(SEC) = r < 2 ? 0x57 : r < 4 ? 0x2E : r; M(SEC + 0x14) = rnd() & 1; M(SEC + 0xC) = rnd() % 3; M(SEC + 0x1C) = rnd() % 5; M(SEC + 0x28) = rnd() & 1;
        for (int k = 0; k < 3; k++) FA(PTS + 4 * k) = rf(-10, 10);
        const int n = rnd() % 14; M(L) = rnd() % 20 != 0; M(L + 4) = Q; M(Q + 8) = n; M(L + 8) = Z; M(L + 0xC) = rnd() % 3 ? Z : 0; M(L + 0x10) = rnd() % 3 ? rnd() % 32 : 32; M(L + 0x18) = rnd() % 6; M(L + 0x1C) = rnd() % 6;
        const int many = rnd() % 4;
        for (int z = 0; z < n; z++) {
            const u32 e = Z + 0xA0 * z; M16(e) = rnd() % 6; M16(e + 2) = rnd() % 3 * many; for (int k = 0; k < 8; k++) M16(e + 4 + 2 * k) = rnd() % (many == 3 ? 32 : 9); M16(e + 0x5C) = rnd() % 6;
            for (int k = 0; k < 3; k++) { FA(e + 0x40 + 4 * k) = rf(-10, 10); FA(e + 0x50 + 4 * k) = rf(2, 12); } FA(e + 0x4C) = rf(0, 600);
            for (int k = 0; k < 16; k++) FA(e + 0x60 + 4 * k) = k > 11 ? rf(-5, 5) : k % 4 == 3 ? 0 : k % 5 ? rf(-0.4f, 0.4f) : rf(0.6f, 1);
        }
        get(0); for (int s = 0; s < 2; s++) { put(); (s ? func_001159E0 : orig_001159E0)(L, PTS); get(1 + s); }
        some += memcmp(q[0] + 0x20, q[1] + 0x20, 128) != 0; sect += memcmp(q[0] + SIZE, q[1] + SIZE, 64) != 0;
        if (memcmp(q[1], q[2], sizeof q[1])) if (bad++ < 4) { u32 k = 0; while (q[1][k] == q[2][k]) k++; printf("case %d: differs at +%x (%x / %x), %d zones\n", i, k, *(u32 *)(q[1] + (k & ~3)), *(u32 *)(q[2] + (k & ~3)), n); }
    }
    printf("block list 1159E0: %ld mismatches of %d (list changed %ld, section changed %ld)\n", bad, N, some, sect);
    return (void *)bad;
}
int main(void) {
    if (mmap(PT(H), 0x4000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED || mmap(PT(0x87F000), 0x1000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED) return 3;
    void *st = mmap(PT(0x20000000), 0x400000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0), *r = 0;
    pthread_attr_t a; pthread_attr_init(&a); pthread_attr_setstack(&a, st, 0x400000); pthread_t t;
    if (pthread_create(&t, &a, run, 0)) return 2;
    pthread_join(t, &r); return r != 0;
}
