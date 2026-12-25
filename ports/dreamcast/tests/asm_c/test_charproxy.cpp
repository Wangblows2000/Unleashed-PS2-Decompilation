/* harness of test_charproxy.sh */
#include <fenv.h>
#include <initializer_list>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
typedef uint32_t u32; typedef uint64_t u64; typedef float f32;
#define HEAP 0x30000000u
#define PT(a) ((void *)(uintptr_t)(a))
#define M32(a) (*(u32 *)PT(a))
#define M8(a) (*(uint8_t *)PT(a))
#define FA(a) (*(f32 *)PT(a))
/* A: proxy 0, pos 0x200, vel 0x210, time 0x220, up / down 0x230, result 0x240, plane 0x280; contacts 0x400 (16), collectors' hits 0x800 / 0xC00, planes 0x1000 (12);
 * bodies 0x2000 (8 of 0x200); memory object 0x3000, phantom 0x3080, world 0x3060; stack memory 0x4000; heap 0x8000 */
#define A HEAP
#define SIZE 0x10000u
static u32 lg[16384], nl; static u64 cs;
static u32 cr(void) { cs = cs * 6364136223846793005ull + 1442695040888963407ull; return (u32)(cs >> 33); }
static f32 cf(f32 s) { return ((int)(cr() % 2001) - 1000) * 1e-3f * s; }
static void L(u32 x) { if (nl < 16384) lg[nl++] = x; }
static void LN(u32 p, int words) { for (int i = 0; i < words; i++) L(M32(p + 4 * i)); }
static u32 top;   /* heap */
static u32 body(void) { return A + 0x2000 + 0x200 * (cr() % 8) + 0x20; }
static void contact(u32 c) {   /* often one of the proxy's */
    if (M32(A + 0x400 + 48 * 5 + 0x28) && cr() % 3 == 0) { memcpy(PT(c), PT(A + 0x400 + 48 * (cr() % 6)), 48); if (cr() & 1) FA(c + 0x1C) += cf(0.05f); return; }
    for (int i = 0; i < 4; i++) FA(c + 4 * i) = cf(4);
    const int ax = cr() % 3; for (int i = 0; i < 3; i++) FA(c + 0x10 + 4 * i) = cr() % 3 ? (i == ax ? (cr() & 1 ? 1.0f : -1.0f) : 0) : cf(1);
    FA(c + 0x1C) = cr() % 4 ? cf(0.5f) : cf(0.02f); M32(c + 0x20) = cr(); M32(c + 0x24) = cr(); M32(c + 0x28) = body(); M32(c + 0x2C) = cr();
}
static void fill(u32 col, u32 where, int most) { const int n = cr() % (most + 1); M32(col + 0x10) = where; M32(col + 0x14) = n; for (int i = 0; i < n; i++) contact(where + 48 * i); }
extern "C" {
u32 dc_mips_argsp; float dc_vu0_vf[32][4], dc_vu0_acc[4], dc_vu0_q, dc_vu0_i, dc_vu0_sink[4]; u32 dc_vu0_vi[32];
static unsigned char fr[0x40000] __attribute__((aligned(16))); static unsigned at;
unsigned char *h_frame(unsigned n) { at = (at + n + 31) & ~15u; if (at + n > sizeof fr) at = 0; unsigned char *p = fr + at; at += n; return p; }
u32 func_002130D0(u32 s, u32 c) { L(1); L(s); LN(c, 12); return cr(); }
u32 func_00213140(u32 s, u32 c) { L(2); L(s); LN(c, 12); return cr(); }
u32 func_002131D0(u32 s, u32 b) { L(3); L(s); L(b); return cr(); }
u32 func_00213050(u32 s, u32 c, u32 in) { L(4); L(s); L(c); LN(in, 18); L(M32(in + 0x4C)); for (u32 i = 0; i < M32(in + 0x4C); i++) LN(M32(in + 0x48) + 64 * i, 13); if (cr() % 3 == 0 && M32(in + 0x4C)) M32(in + 0x4C)--; return cr(); }
static u32 grow(u32 a, u32 n, u32 size) { const u32 p = top; top = (top + n * size + 15) & ~15u; memcpy(PT(p), PT(M32(a)), M32(a + 4) * size); M32(a) = p; M32(a + 8) = n; return cr(); }
u32 func_005483E0(u32 a, u32 n, u32 size) { L(5); L(n); L(size); L(M32(a + 4)); return grow(a, n, size); }
u32 func_005484A0(u32 a, u32 size) { L(6); L(size); L(M32(a + 4)); return grow(a, M32(a + 4) ? M32(a + 4) * 2 : 1, size); }
u32 func_00552AF0(u32 m, u32 p, u32 n, u32 k) { L(7); L(m); L(p); L(n); L(k); return cr(); }
u32 func_00552630(u32, u32, u32) { puts("552630"); return 0; }
u32 func_00587870(u32 c) { L(8); LN(M32(c + 0x10), 12 * M32(c + 0x14)); L(M32(c + 0x14)); return cr(); }
u32 func_005B1620(u32 in, u32 o) {
    L(9); LN(in, 18); L(M32(in + 0x4C)); const u32 t = M32(o + 0x24);
    for (u32 i = 0; i < M32(in + 0x4C); i++) { LN(M32(in + 0x48) + 64 * i, 13); M32(t + 16 * i) = cr() % 3 ? 1 : 0; }
    const int same = cr() % 3; for (int i = 0; i < 8; i++) FA(o + 4 * i) = same == 0 ? cf(3) : FA(in + 0x10 + 4 * (i & 3)) + (same == 1 ? cf(0.0012f) : 0);
    if (cr() % 16 == 0) for (int i = 4; i < 7; i++) FA(o + 4 * i) = cf(0.02f);
    FA(o + 0x20) = (cr() % 100) * 3e-4f; return cr();
}
u32 func_002125B0(u32 s, u32 a, f32 t) { L(10); L(s); L(a); u32 u; memcpy(&u, &t, 4); L(u); return cr(); }
u32 func_001FDD40(u32 a, u32 f) { L(11); LN(a + 4, 2); L(f); return cr(); }
u32 func_00212420(u32 s, u32 c) { L(12); L(s); L(M32(c + 0x1A0)); L(M32(c + 0x1B4)); L(M32(c + 0x1B8)); L(M32(c + 0x340)); L(M32(c + 0x1B0) - c); fill(c, A + 0x800, 6); const u32 i = cr() % 4; for (u32 k = 0; k < i; k++) contact(M32(c + 0x1B0) + 48 * k); M32(c + 0x1B4) = i; return cr(); }
u32 func_00539590(u32 al, u32 ah, u32 bl, u32 bh) { const u64 a = (u64)ah << 32 | al, b = (u64)bh << 32 | bl; double x, y; memcpy(&x, &a, 8); memcpy(&y, &b, 8); return x < y; }
u32 func_005F38B0(void) { L(13); return cr(); }
u32 func_005F38C0(void) { L(14); return cr(); }
u32 func_0054A410(u32 a) { L(15); L(a); return cr(); }
u32 func_0054A4D0(u32 a) { L(16); L(a); return cr(); }
u32 hkpAllCdPointCollector_Construct2(u32 c) { M32(c) = 0x850000; FA(c + 4) = 3e38f; M32(c + 0x10) = c + 0x20; M32(c + 0x14) = 0; return c; }
u32 hkpCdPointCollector_Construct3(u32 c, u32 f) { L(17); L(M32(c)); L(M32(c + 0x14)); L(f); return c; }
u32 func_00211550(u32 c) { return hkpAllCdPointCollector_Construct2(c); }   /* the names in the translation */
u32 func_001FDBB0(u32 c, u32 f) { return hkpCdPointCollector_Construct3(c, f); }
static u32 v_cast(u32 ph, u32 pos, u32 in, u32 col, u32 col2) {
    L(18); L(ph); LN(pos, 4); LN(in, 6); L(M32(col)); L(M32(col + 4)); L(M32(col + 0x14)); L(col2 != 0); fill(col, A + 0x800, 6);
    for (u32 c : {col, col2}) if (c) { L(M32(c + 0x1A0)); L(M32(c + 0x1B4)); L(M32(c + 0x1B8)); L(M32(c + 0x340)); L(M32(c + 0x1B0) - c); }
    if (col2) { fill(col2, A + 0xC00, 6); for (u32 c : {col, col2}) { const u32 i = cr() % 3; for (u32 k = 0; k < i; k++) contact(M32(c + 0x1B0) + 48 * k); M32(c + 0x1B4) = i; } }
    return cr();
}
static u32 v_more(u32 m, u32 n) { L(19); L(m); L(n); const u32 p = top; top += n; return p; }
static u32 v_less(u32 m, u32 p) { L(20); L(m); L(p); return cr(); }
static void *vf(u32 a) { if (a != 0x111100 && a != 0x222200 && a != 0x333300) { printf("target %x\n", a); fflush(stdout); } return a == 0x111100 ? (void *)v_cast : a == 0x222200 ? (void *)v_more : (void *)v_less; }
void *mips_resolve(u32 a) { return vf(a); }
void *mips_resolve_w(u32 a, u32, u32, u32) { return vf(a); }
void *dc_ic_miss(void *, u32 a) { return vf(a); }
void *dc_ic_miss_w(void *, u32 a, u32, u32, u32) { return vf(a); }
void mips_trap_insn(const char *, const char *) { puts("trap"); }
void mips_bad_jump(const char *, u32) { puts("jump"); }
f32 orig_0020FDF0(u32, u32, u32), func_0020FDF0(u32, u32, u32);
u32 func_00210010(u32 s, u32 c) { u32 r = 0xFFFFFFFFu; f32 d = FA(0x870078); for (u32 i = 0; i < M32(s + 0xD4); i++) { const f32 e = func_0020FDF0(s, c, M32(s + 0xD0) + 48 * i); if (e < d) { d = e; r = i; } } return r; }
u32 orig_002100B0(u32, u32, u32, f32), func_002100B0(u32, u32, u32, f32), orig_002103B0(u32, u32, u32, u32, f32), func_002103B0(u32, u32, u32, u32, f32);
u32 orig_0020F630(u32, u32, u32), func_0020F630(u32, u32, u32), orig_002106B0(u32, u32, u32, u32, f32), func_002106B0(u32, u32, u32, u32, f32), orig_00211A00(u32, u32, u32, u32, f32), func_00211A00(u32, u32, u32, u32, f32);
}
static u64 rs = 0x9E3779B97F4A7C15ull;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static f32 rf(f32 s) { return ((int)(rnd() % 2001) - 1000) * 1e-3f * s; }
static uint8_t q[3][SIZE]; static u32 l[2][16384], n[2];
int main() {
    if (mmap(PT(HEAP), SIZE, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED) return 2;
    for (u32 p : {0x86F000u, 0x870000u, 0x872000u}) if (mmap(PT(p), 0x1000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED) return 2;
    fesetround(FE_TOWARDZERO);
    const double d5 = 1e-05; memcpy(PT(0x86FF98), &d5, 8);
    M32(0x87008C) = 0x3C23D70A; M32(0x870124) = 0x3A83126F; M32(0x8700E0) = 0x7F7FFFEE; M32(0x87011C) = 0x3F8CCCCD; M32(0x870078) = 0x3DCCCCCD; M32(0x87006C) = 0x3C888889; M32(0x870200) = 0xBDA3D70A;
    M32(0x872F58) = A + 0x3000;
    static const char *nm[6] = {"plane 2100B0", "slope 2103B0", "distance 20FDF0", "merge 20F630", "step 2106B0", "support 211A00"}; long bad[6] = {}, tag[6][3] = {};
    const int N = 120000;
    for (int i = 0; i < N; i++) {
        const int k = i % 6;
        memset(PT(HEAP), 0, 0x4000); cs = rnd();
        for (u32 a = 0; a < 0x120; a += 4) FA(A + a) = rf(2);
        FA(A + 0x3C) = 0.5f; FA(A + 0x44) = 0.05f; FA(A + 0x48) = rnd() % 2 ? 0.1f : 0; M32(A + 0x40) = rnd() % 14; FA(A + 0x60) = rnd() % 4 ? 0.7f : 0.3f; M32(A + 0x24) = A + 0x3080; M32(A + 0xBC) = rnd();
        if (rnd() & 1) { FA(A + 0x70) = 0; FA(A + 0x74) = 1; FA(A + 0x78) = 0; }
        for (u32 b = 0; b < 8; b++) { const u32 B = A + 0x2000 + 0x200 * b; for (u32 j = 0; j < 0x200; j += 4) FA(B + j) = rf(1); M8(B + 0x30) = 0xE0; M8(B + 0x38) = rnd() % 4 ? 1 : 2; M8(B + 0xF8 - 0x20) = 4 + rnd() % 5; M32(B + 0xC) = rnd(); if (rnd() & 1) memcpy(PT(B + 0x120), PT(B + 0x130), 16); }
        for (int c = 0; c < 16; c++) contact(A + 0x400 + 48 * c);
        M32(A + 0xD0) = A + 0x400; M32(A + 0xD4) = rnd() % 7; M32(A + 0xD8) = (rnd() & 1 ? 0x80000000u : 0) | (M32(A + 0xD4) + rnd() % 2);
        if (rnd() % 3 == 0) memcpy(PT(A + 0x210), PT(A + 0xC0), 12);
        for (u32 a = 0x200; a < 0x220; a += 4) if (a < 0x210 || a == 0x21C || rnd() % 3) FA(A + a) = rf(3);
        if (rnd() % 8 == 0) M32(A + 0x210) = M32(A + 0x214) = M32(A + 0x218) = 0;
        FA(A + 0x220) = 0.0333f; for (int j = 0; j < 4; j++) FA(A + 0x230 + 4 * j) = rf(1);
        if (rnd() % 3 == 0) { FA(A + 0x230) = 0; FA(A + 0x234) = -1; FA(A + 0x238) = 0; }
        for (u32 a = 0x240; a < 0x400; a += 4) M32(A + a) = rnd();
        for (int p = 0; p < 12; p++) for (int j = 0; j < 13; j++) FA(A + 0x1000 + 64 * p + 4 * j) = rf(1);
        M32(A + 0x3000) = A + 0x3020; M32(A + 0x300C) = A + 0x4000; M32(A + 0x3014) = rnd() % 3 ? A + 0x4000 : A; M32(A + 0x3018) = rnd() % 4 ? A + 0x7000 : A + 0x4400; M32(A + 0x3020 + 0x1C) = 0x222200; M32(A + 0x3020 + 0x20) = 0x333300;
        M32(A + 0x3080) = A + 0x3100; M32(A + 0x3100 + 0x3C) = 0x111100; M32(A + 0x3088) = rnd() & 1 ? A + 0x3200 : 0; M32(A + 0x3200 + 0x54) = A + 0x3400;
        const u32 np = rnd() % 11, list = A + 0x3F0, C1 = A + 0x3500, C2 = A + 0x3900, pick = rnd() % (np + 1), keep = rnd() & 1;
        M32(list) = A + 0x1000; M32(list + 4) = np + 1; M32(list + 8) = np + 1 + rnd() % 2;
        fill(C1, A + 0x800, 6); fill(C2, A + 0xC00, 6);
        const f32 t = (rnd() % 100) * 1e-3f, sl = rnd() % 4 ? 0.7f : 0.2f;
        memcpy(q[0], PT(HEAP), SIZE); const u64 seed = ((u64)rnd() << 32) | rnd(); u32 r[2];
        for (int s = 0; s < 2; s++) {
            memcpy(PT(HEAP), q[0], SIZE); nl = 0; cs = seed; top = A + 0x8000; f32 f; r[s] = 0;
            switch (k) {
            case 0: (s ? func_002100B0 : orig_002100B0)(A, A + 0x280, A + 0x400, t); break;
            case 1: r[s] = (s ? func_002103B0 : orig_002103B0)(A, list, pick, A + 0x70, sl); tag[1][r[s] & 1]++; break;
            case 2: f = (s ? func_0020FDF0 : orig_0020FDF0)(A, A + 0x400, A + 0x430); memcpy(&r[s], &f, 4); break;
            case 3: (s ? func_0020F630 : orig_0020F630)(A, C1, C2); break;
            case 4: (s ? func_002106B0 : orig_002106B0)(A, A + 0x200, A + 0x210, A + 0x220, t); break;
            default: (s ? func_00211A00 : orig_00211A00)(A, A + 0x240, A + 0x230, keep, t); tag[5][M32(A + 0x270) % 3]++;
            }
            memset(PT(A + 0x4000), 0, 0x4000);   /* released stack memory */
            memcpy(q[1 + s], PT(HEAP), SIZE); memcpy(l[s], lg, 4 * nl); n[s] = nl;
        }
        if (nl >= 16384) puts("log full");
        if (n[0] != n[1] || r[0] != r[1] || memcmp(l[0], l[1], 4 * n[0]) || memcmp(q[1], q[2], SIZE)) if (!bad[k]++) {
            printf("%s run %d: log %u %u result %x %x\n", nm[k], i, n[0], n[1], r[0], r[1]);
            for (u32 j = 0, c = 0; j < n[0] && j < n[1] && c < 8; j++) if (l[0][j] != l[1][j]) { printf("  log %u: %08x %08x\n", j, l[0][j], l[1][j]); c++; }
            for (u32 j = 0, c = 0; j < SIZE && c < 10; j += 4) if (memcmp(q[1] + j, q[2] + j, 4)) { printf("  %x (before %08x): %08x %08x\n", j, *(u32 *)(q[0] + j), *(u32 *)(q[1] + j), *(u32 *)(q[2] + j)); c++; }
        }
    }
    long b = 0; for (int k = 0; k < 6; k++) { printf("%-18s mismatches %ld of %d (%ld %ld %ld)\n", nm[k], bad[k], N / 6, tag[k][0], tag[k][1], tag[k][2]); b += bad[k]; }
    return b != 0;
}
