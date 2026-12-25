/* harness of test_hkmotion.sh: the step of rigid motions 0x5D46C0 and 0x5D66B0 (after the solver), translated originals with their leaves
 * against src/game/asm_c/hk_motion_*.cpp: batches of 0-6 motions (negative counts too, one twice now and then, member offsets, motions off
 * 16-byte alignment), every type byte, the game's limit / reset / largest velocity / packing tables or variants (tiny, huge, NaN),
 * velocities small / clamped / beyond the limits / NaN, damping to 0, zero and denormal inverse inertia, zero and underflowing rotations,
 * step counters around 4 / 16 / 256, rest records that go on or start again. Compared: memory, result */
#include <fenv.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
typedef uint8_t u8; typedef uint32_t u32; typedef uint64_t u64; typedef float f32;
#define M32(a) (*(volatile u32 *)(uintptr_t)(a))
#define FF f32, f32, f32, f32, f32, f32, f32, f32
static u32 hsh(u32 a, u32 b) { u64 x = ((u64)a << 32 | b) * 0x9FB21C651E98DF25ull + 0x9E3779B97F4A7C15ull; x ^= x >> 33; x *= 0xff51afd7ed558ccdull; x ^= x >> 33; x *= 0xc4ceb9fe1a85ec53ull; x ^= x >> 29; return (u32)x; }
static void rt_put(u32 a, f32 v) { memcpy((void *)(uintptr_t)a, &v, 4); }
extern "C" {
u32 dc_mips_argsp; void mips_trap_insn(const char *, u32) { exit(3); }
void *mips_resolve_w(u32 a, u32, u32, u32) { printf("jump to %x\n", a); exit(3); }
unsigned char *h_frame(unsigned n) { static unsigned char f[0x8000] __attribute__((aligned(16))); static unsigned at; n = (n + 15) & ~15u; if (at + n > sizeof f) at = 0; at += n; return f + at - n; }
u32 orig_005D46C0(u32, u32, u32, u32, u32, u32, u32, u32, FF), func_005D46C0(u32, u32, u32, u32, u32, u32);
u32 orig_005D66B0(u32, u32, u32, u32, u32, u32, u32, u32, FF), func_005D66B0(u32, u32, u32, u32, u32, u32);
}
#define RMI_LO 0x01040000u
#define RMI_SZ 0x00008000u
static u8 rmS[RMI_SZ], rmA[RMI_SZ];
static f32 rm_f(u32 h, f32 span) { return (f32)(int32_t)(h % 20001 - 10000) * span / 10000.0f; }
static f32 rm_get(u32 a) { return *(volatile f32 *)(uintptr_t)a; }
static u32 rm_pk(f32 q, f32 s, f32 b) { const f32 t = q * s + b; u32 u; memcpy(&u, &t, 4); return u >> 6 & 0xFF; }
int main(int, char **argv) {
    const u32 N = (u32)atoi(argv[1]);
    if (mmap((void *)RMI_LO, RMI_SZ, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED || mmap((void *)0x760000, 0x120000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED) return 2;
    fesetround(FE_TOWARDZERO); u32 types[10] = {};
    const u32 acc = RMI_LO + 0x2400;
    static const u32 jt[10] = { 0x5D6778, 0x5D72E8, 0x5D6A18, 0x5D6918, 0x5D67F8, 0x5D68B0, 0x5D6998, 0x5D72E8, 0x5D6778, 0x5D6A18 };   /* the switch of 0x5D66B0, at 0x825310 in the game */
    memcpy((void *)0x825310, jt, sizeof jt);
    long bad = 0, n_ = 0;
    const u32 info = RMI_LO, step = RMI_LO + 0x2000, grav = RMI_LO + 0x2010, arr = RMI_LO + 0x2100;
    for (u32 seed = 1; seed <= N; seed++) {
        const int after = seed & 1;   /* 0x5D66B0 */
        memset((void *)(uintptr_t)RMI_LO, 0, RMI_SZ);
        const u32 g = hsh(seed, 0);
        const f32 NaN = __builtin_nanf("");
        for (u32 k = 0; k < 4; k++) {   /* game constant tables (or variants) */
            rt_put(0x00776C60u + 4 * k, (g & 7) == 0 ? 30.0f : (g & 7) == 1 && k == 1 ? NaN : 1000000.0f);
            rt_put(0x0076D680u + 4 * k, (g >> 3 & 3) == 0 ? rm_f(hsh(seed, 1 + k), 5.0f) : k == 0 ? 1.0f : 0.0f);
            rt_put(0x00819880u + 4 * k, (g >> 5 & 7) == 0 ? rm_f(hsh(seed, 5 + k), 1e6f) : 196736.5f);
            rt_put(0x00819890u + 4 * k, (g >> 5 & 7) == 1 ? rm_f(hsh(seed, 9 + k), 300.0f) : 116.36363220214844f);
        }
        for (u32 i = 0; i < 256; i++) {
            const u32 h = hsh(seed ^ 0x5A5A, i);
            rt_put(0x0081B710u + 4 * i, (h & 63) == 0 ? NaN : (h & 63) == 1 ? 1e30f : (g >> 8 & 3) == 0 ? rm_f(h >> 6, 60.0f) + 60.0f
                   : (f32)(int32_t)i * 0.01f * (f32)(int32_t)(1 + (i >> 3) * (i >> 3)));
        }
        rt_put(step, (f32)(int32_t)(hsh(seed, 20) % 1000) * 0.25f);
        rt_put(step + 8, (g >> 10 & 7) == 0 ? rm_f(hsh(seed, 21), 2.0f) : (g >> 10 & 7) == 1 ? 0.5f : 1.0f / 60.0f);
        rt_put(step + 12, (f32)(int32_t)(hsh(seed, 22) % 100) * 0.125f);
        for (u32 k = 0; k < 4; k++) rt_put(grav + 4 * k, (g >> 13 & 3) ? (k == 1 ? -9.8f / 60.0f : 0.0f) : rm_f(hsh(seed, 23 + k), 3.0f));
        for (u32 r = 0; r < 10; r++) {   /* info rows: thresholds (+0x10 / +0x14), packed thresholds (s16 +0x18 / +0x1A) */
            const u32 P = info + 100 + 28 * (r == 9 ? 255 : r), h = hsh(seed, 30 + r);
            static const uint16_t th[8] = { 0x3C00, 0x3F80, 0x4180, 0x4200, 0x3A00, 0x4000, 0x0000, 0xBF80 };
            rt_put(P + 0x10, (h & 3) == 0 ? 0.001f : (f32)(int32_t)(h >> 2 & 63) * 0.5f);
            rt_put(P + 0x14, (h >> 8 & 3) == 0 ? 0.001f : (f32)(int32_t)(h >> 10 & 63) * 0.5f);
            *(volatile uint16_t *)(uintptr_t)(P + 0x18) = th[h >> 16 & 7];
            *(volatile uint16_t *)(uintptr_t)(P + 0x1A) = th[h >> 19 & 7];
        }
        *(volatile u8 *)(uintptr_t)(info + 293) = (u8)hsh(seed, 40); *(volatile u8 *)(uintptr_t)(info + 294) = (u8)hsh(seed, 41);
        const int32_t n = (g >> 15 & 15) == 0 ? -(int32_t)(g >> 19 & 1) : (int32_t)(g >> 19) % 7;
        static const u32 offs[4] = { 0, 0x10, 0x40, 4 };
        const u32 off = (g >> 22 & 7) == 0 ? offs[g >> 25 & 3] : 0;
        for (u32 m = 0; m < 6; m++) {
            const u32 h = hsh(seed, 100 + m);
            const u32 M = RMI_LO + 0x3000 + 0x200 * ((h & 15) == 0 && m ? m - 1 : m) + 0x40 + ((g >> 27 & 7) == 0 ? 4 : 0);   /* misaligned now and then (lq) */
            M32(arr + 4 * m) = M - off;
            if ((h & 15) == 0 && m) continue;
            static const u8 tys[8] = { 6, 7, 8, 9, 8, 9, 0, 3 };
            *(volatile u8 *)(uintptr_t)(M + 8) = (h >> 4 & 15) == 0 ? (u8)(h >> 8) : after ? (u8)((h >> 8) % 10) : tys[h >> 4 & 7];
            if (after && *(volatile u8 *)(uintptr_t)(M + 8) < 10) types[*(volatile u8 *)(uintptr_t)(M + 8)]++;
            for (u32 k = 0; k < 0x80; k += 4) { const u32 x = hsh(seed, 0x9000 + 0x100 * m + k); rt_put(acc + 0x80 * m + k, (x & 127) == 0 ? rm_f(x >> 7, 1e7f) : (x & 255) == 1 ? NaN : rm_f(x >> 7, (h >> 20 & 1) ? 50.0f : 2.0f)); }
            static const u8 cs[8] = { 3, 7, 11, 15, 255, 254, 0, 31 };
            *(volatile u8 *)(uintptr_t)(M + 9) = (h >> 12 & 3) == 0 ? (u8)(h >> 14) : cs[h >> 14 & 7];
            *(volatile uint16_t *)(uintptr_t)(M + 0xA) = (uint16_t)hsh(seed, 200 + m);
            *(volatile uint16_t *)(uintptr_t)(M + 0xC) = (uint16_t)(hsh(seed, 200 + m) >> 16);
            for (u32 k = 0x10; k < 0x120; k += 4) rt_put(M + k, rm_f(hsh(seed, 0x1000 * m + k), 1.0f));
            const u32 h2 = hsh(seed, 300 + m), h3 = hsh(seed, 400 + m);
            for (u32 k = 0; k < 3; k++) rt_put(M + 0x60 + 4 * k, rm_f(hsh(seed, 310 + 4 * m + k), 1000.0f));
            f32 q[4], qn = 0;
            for (u32 k = 0; k < 4; k++) { q[k] = (h2 & 31) == 0 ? 0.0f : rm_f(hsh(seed, 330 + 4 * m + k), 1.0f); qn += q[k] * q[k]; }
            if ((h2 & 31) == 1) for (u32 k = 0; k < 4; k++) q[k] *= 1e-24f;   /* squares underflow: zero norm */
            else if (qn > 0) for (u32 k = 0; k < 4; k++) q[k] /= sqrtf(qn);
            for (u32 k = 0; k < 4; k++) rt_put(M + 0x80 + 4 * k, q[k]);
            for (u32 k = 0; k < 3; k++) rt_put(M + 0x90 + 4 * k, rm_f(hsh(seed, 350 + 4 * m + k), 2.0f));
            rt_put(M + 0xB0, rm_f(h2 >> 5, 1.0f) + 1.0f);
            rt_put(M + 0xB4, (h2 >> 8 & 7) == 0 ? 100.0f : (h2 >> 8 & 31) == 1 ? NaN : rm_f(h2 >> 11, 0.5f) + 0.5f);
            rt_put(M + 0xB8, (h2 >> 16 & 7) == 0 ? 100.0f : (h2 >> 16 & 31) == 1 ? NaN : rm_f(h2 >> 19, 0.5f) + 0.5f);
            *(volatile u8 *)(uintptr_t)(M + 0xBC) = (u8)(h3);
            *(volatile u8 *)(uintptr_t)(M + 0xBD) = (u8)(h3 >> 8);
            *(volatile u8 *)(uintptr_t)(M + 0xBE) = (h3 >> 16 & 15) == 0 ? 255 : (u8)(h3 >> 20) % 9;
            for (u32 k = 0; k < 4; k++) {
                const u32 hk = hsh(seed, 360 + 4 * m + k);
                rt_put(M + 0xC0 + 4 * k, (hk & 31) == 0 ? 0.0f : (hk & 31) == 1 ? 1e-39f : rm_f(hk >> 5, 5.0f) + 5.01f);
                const u32 w = hk >> 10 & 15;
                rt_put(M + 0xD0 + 4 * k, w == 0 ? rm_f(hk >> 14, 1e7f) : w == 1 && k == 2 ? NaN : rm_f(hk >> 14, (h3 >> 24 & 1) ? 50.0f : 2.0f));
                const u32 v = hk >> 20 & 15;
                rt_put(M + 0xE0 + 4 * k, v == 0 ? rm_f(hk >> 4, 1e7f) : v == 1 && k == 0 ? NaN : rm_f(hk >> 4, (h3 >> 25 & 1) ? 40.0f : 1.0f));
            }
            for (u32 s = 0; s < 2; s++) {   /* slots: a position near the current one, energy, packed rotation */
                const u32 hs = hsh(seed, 500 + 2 * m + s);
                for (u32 k = 0; k < 3; k++) rt_put(M + 0xF0 + 0x10 * s + 4 * k, rm_get(M + 0x60 + 4 * k) + ((hs & 3) ? rm_f(hsh(hs, k), 0.5f) : rm_f(hsh(hs, k), 50.0f)));
                rt_put(M + 0xFC + 0x10 * s, (hs >> 2 & 3) == 0 ? NaN : rm_f(hs >> 4, 100.0f) + 100.0f);
                const f32 S = rm_get(0x00819890u), B = rm_get(0x00819880u);
                M32(M + 0x110 + 4 * s) = (hs >> 8 & 3) == 0 ? hsh(hs, 9)
                    : rm_pk(q[0], S, B) | rm_pk(q[1], S, B) << 8 | rm_pk(q[2], S, B) << 16 | rm_pk(q[3], S, B) << 24;
            }
        }
        memcpy(rmS, (void *)(uintptr_t)RMI_LO, RMI_SZ);
        u32 rv[2];
        for (int v = 0; v < 2; v++) {
            memcpy((void *)(uintptr_t)RMI_LO, rmS, RMI_SZ);
            if (after) rv[v] = v ? func_005D66B0(info, step, acc, arr, (u32)n, off) : orig_005D66B0(info, step, acc, arr, (u32)n, off, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            else rv[v] = v ? func_005D46C0(info, step, grav, arr, (u32)n, off) : orig_005D46C0(info, step, grav, arr, (u32)n, off, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            if (!v) memcpy(rmA, (void *)(uintptr_t)RMI_LO, RMI_SZ);
        }
        n_++;
        if ((rv[0] != rv[1] || memcmp(rmA, (void *)(uintptr_t)RMI_LO, RMI_SZ)) && bad++ < 6) {
            u32 o = 0; while (o < RMI_SZ && rmA[o] == ((u8 *)(uintptr_t)RMI_LO)[o]) o++;
            printf("%s MISMATCH seed %u n %d off %x: v0 %08x/%08x, mem diff at %08x (%08x/%08x)\n", after ? "5D66B0" : "5D46C0", seed, n, off, rv[0], rv[1],
                   RMI_LO + o, o < RMI_SZ ? ((u32 *)(void *)rmA)[o / 4] : 0, o < RMI_SZ ? M32(RMI_LO + (o & ~3u)) : 0);
        }
    }
    printf("test_hkmotion: %ld batches, half of them 5D66B0: %ld differ; its types 0-9:", n_, bad); for (u32 k = 0; k < 10; k++) printf(" %u", types[k]); printf("\n");
    return bad != 0;
}

