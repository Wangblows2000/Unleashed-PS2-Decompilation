/* harness of test_chipupdate.sh: random chips and block lists; memory after and every outside call with its arguments have to be equal */
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
typedef uint32_t u32; typedef uint64_t u64; typedef float f32;
#define PT(a) ((void *)(uintptr_t)(a))
#define M(a) (*(u32 *)PT(a))
#define M8(a) (*(uint8_t *)PT(a))
#define M16(a) (*(uint16_t *)PT(a))
#define H 0x30000000u
enum { C = H, SG = H + 0x200, L = SG + 0x5B0, GD = H + 0xA00, OB = H + 0xC00, VT = H + 0xC40, OUT = H + 0xC80, SIZE = 0xD00 };
static u32 tr[2][256], nt, cur, seed, calls;
static void T(u32 w) { if (nt < 256) tr[cur][nt++] = w; }
static u32 fb(f32 f) { u32 u; memcpy(&u, &f, 4); return u; }
static u32 hs(void) { u64 x = ((u64)seed << 32 | ++calls) * 0x9E3779B97F4A7C15ull; x ^= x >> 29; x *= 0xBF58476D1CE4E5B9ull; return (u32)(x >> 24); }
static u32 rec(u32 id, u32 a, u32 b, u32 c, f32 f) {   /* what a call may change: a few words of the chip */
    T(id); T(a); T(b); T(c); T(fb(f)); T(M(C + 0x38)); T(M8(C + 0x28)); T(M8(C + 0x2E)); T(M(C + 0x20)); T(M(C + 0x190));
    const u32 h = hs(); if (h % 5 == 0) M(C + 0x24) ^= h >> 8 & 3; if (h % 7 == 0) M(C + 0x60) = h >> 9 & 1; if (h % 11 == 0) M(C + 0x38) += 5; return h >> 4 & 3;
}
extern "C" {
u32 dc_mips_argsp; float dc_vu0_vf[32][4], dc_vu0_acc[4], dc_vu0_q, dc_vu0_i, dc_vu0_sink[4]; u32 dc_vu0_vi[32];
void mips_trap_insn(const char *, const char *) { puts("trap"); } void mips_bad_jump(const char *, u32) { puts("jump"); }
u32 orig_00112BF0(u32, f32), func_00112BF0(u32, f32);
u32 func_000DAA30(u32 a) { return rec(1, a, 0, 0, 0); } f32 func_002F60D0(u32 a, u32 b) { return 0.25f * rec(2, a, b, 0, 0); }
u32 func_000DAB40(u32 a, f32 f) { return rec(3, a, 0, 0, f); } u32 func_00114ED0(u32 a, u32 b, u32 c, f32 f) { return rec(4, a, b, c, f); }
/* without nodes the walks do nothing: the original calls them, the native does not */
u32 func_001140B0(u32 a) { return (int)M(a + 0x58) > 0 ? rec(5, a, 0, 0, 0) : 0; } u32 func_00114120(u32 a) { return (int)M(a + 0x58) > 0 ? rec(6, a, 0, 0, 0) : 0; }
u32 func_0020EF40(u32 a, u32 b, f32 f) { return rec(7, a, b, 0, f); } u32 func_000EFED0(u32 a) { T(8); T(a); return GD; }
}
static u32 virt(u32 o, u32, u32, u32, u32, u32, u32, u32, f32 f) { return rec(9, o, 0, 0, f); }
static void *slot(u32 a) { if (a == 0x111034) return (void *)virt; printf("target %x\n", a); return 0; }
extern "C" { void *mips_resolve(u32 a) { return slot(a); } void *mips_resolve_w(u32 a, u32, u32, u32) { return slot(a); }
void *dc_ic_miss(void *, u32 a) { return slot(a); } void *dc_ic_miss_w(void *, u32 a, u32, u32, u32) { return slot(a); } }
static u64 rs = 0x9E3779B97F4A7C15ull;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
int main(void) {
    if (mmap(PT(H), 0x1000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED || mmap(PT(0x872000), 0x1000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED ||
        mmap(PT(0x87F000), 0x1000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED) return 3;
    static uint8_t s0[SIZE], s1[SIZE]; long bad = 0, on = 0, load = 0, blk = 0; const int N = 200000;
    for (int i = 0; i < N; i++) {
        seed = i; for (u32 k = 0; k < SIZE; k += 4) M(H + k) = rnd();
        M(0x872CE8) = SG; M(0x87F7D4) = rnd() % 8 == 0; M(SG + 0x18) = H + 0xCC0; M(GD + 0x1E4) = rnd() & 1;
        M(C + 0x190) = rnd() % 10 == 0; M8(C + 0x29) = rnd() % 5 != 0; const u32 area = rnd() % 3 ? rnd() % 20 : 8; M(C + 0x4C) = area; const u32 cell = rnd() % 60; M(C + 0x3C) = cell;
        M(C + 0x40) = rnd() % 3 ? 5 : ~0u; if (rnd() % 4 == 0) M16(C + 0x34) = 0; M(C + 0x44) = rnd() & 1 ? OUT : 0; M(C + 0x58) = rnd() % 4 - 1; M(C + 0x48) = rnd() & 1 ? OUT + 4 : 0; M(OUT + 4) = rnd() % 3;
        M(C + 0x60) = rnd() % 4 ? 0 : rnd() % 3 - 1; M(C + 0x70) = OB; M(OB) = VT; M(VT + 0x34) = 0x111034;
        for (u32 k = 0; k < 20; k++) M(L + 0xA0 + 4 * k) = rnd() % 9 == 0; const u32 n = M(L + 0x10) = rnd() % 33;
        for (u32 k = 0; k < 32; k++) M16(L + 0x20 + 4 * k) = rnd() % 60 + 100 * (rnd() % 20); if (n && rnd() % 5) M16(L + 0x20 + 4 * (rnd() % n)) = cell + 100 * (area == 8 && rnd() % 8 ? 18 : area);
        const f32 dt = 1.0f / (1 + rnd() % 60); memcpy(s0, PT(H), SIZE); u32 nn[2];
        for (cur = 0; cur < 2; cur++) { memcpy(PT(H), s0, SIZE); nt = calls = 0; (cur ? func_00112BF0 : orig_00112BF0)(C, dt); nn[cur] = nt; if (!cur) memcpy(s1, PT(H), SIZE); }
        load += s0[0x190]; on += !s0[0x190] && s1[0x28] == 1 && s0[0x29]; blk += memcmp(s0 + 0x7D0, s1 + 0x7D0, 128) != 0;
        if (nn[0] != nn[1] || memcmp(tr[0], tr[1], 4 * nn[0]) || memcmp(s1, PT(H), SIZE)) if (bad++ < 4) { u32 k = 0; while (k < SIZE && s1[k] == M8(H + k)) k++; printf("case %d: %u / %u trace words, memory differs from +%x\n", i, nn[0], nn[1], k); }
    }
    printf("chip update 112BF0: %ld mismatches of %d (shown by its block %ld, once-flags taken %ld, loading %ld)\n", bad, N, on, blk, load);
    return bad != 0;
}
