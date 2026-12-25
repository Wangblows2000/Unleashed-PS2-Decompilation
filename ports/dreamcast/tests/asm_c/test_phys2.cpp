/* harness of test_phys2.sh */
#include <fenv.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
typedef uint32_t u32; typedef uint64_t u64; typedef float f32;
#define HEAP 0x30000000u
#define PT(a) ((void *)(uintptr_t)(a))
#define M32(a) (*(u32 *)(uintptr_t)(a))
#define FF f32, f32, f32, f32, f32, f32, f32, f32
static u32 lg[4096], nl; static u64 cs;   /* the log, and the answers' stream: the same for both */
static u32 cr(void) { cs = cs * 6364136223846793005ull + 1442695040888963407ull; return (u32)(cs >> 33); }
static u32 fw(f32 f) { u32 u; memcpy(&u, &f, 4); return u; }
static void L(u32 x) { if (nl < 4096) lg[nl++] = x; }
static void LM(u32 a, int n) { for (int i = 0; i < n; i++) L(M32(a + 4 * i)); }
static u32 A, B, C, D;   /* where the case's data is */
extern "C" {
u32 dc_mips_argsp;
unsigned char *h_frame(unsigned n) { static unsigned at; at = (at + n + 31) & ~15u; if (at + n > 0x10000) at = 0; unsigned char *p = (unsigned char *)PT(HEAP + 0x80000 + at); at += n; return p; }
void orig_0059F660(u32, u32, u32, u32), func_0059F660(u32, u32, u32, u32);
u32 orig_0058E520(u32, u32, u32), func_0058E520(u32, u32, u32);
u32 orig_00592BF0(u32, u32, u32, u32, FF); void func_00592BF0(u32, u32, u32, u32);
u32 orig_0055C830(u32, u32, u32, u32, u32, u32, u32, u32, FF); void func_0055C830(u32, u32, u32, u32, u32);
u32 func_00630DD0(u32 q, u32 a, u32 t, u32 r, u32 c, u32 o) { L(a); L(t); L(r); L(o); LM(q + 0x40, 2); LM(c, 4); M32(q + 0x40) = M32(q + 0x44) = ~0u; return cr(); }
void func_0054D210(u32 d, u32 a, u32 b) { L(a); L(b); for (int i = 0; i < 16; i++) M32(d + 4 * i) = cr(); }
u32 func_00552AF0(u32 p, u32 a, u32 n, u32 k, u32, u32, u32, u32, FF) { L(p); L(a); L(n); L(k); return cr(); }
/* the computed calls, recorded */
static u32 aabb(u32 o, u32 m, u32 b, u32, u32, u32, u32, u32, f32 g) { L(o); LM(m, 16); L(fw(g)); for (int i = 0; i < 8; i++) M32(b + 4 * i) = fw((int)(cr() % 20001 - 10000) * 1e-2f); return cr(); }
static u32 query(u32 o, u32 b, u32 k) {   /* the child keys: few, none, or own memory */
    L(o); LM(b, 3); LM(b + 0x10, 3); L(M32(k + 4)); L(M32(k + 8));
    const u32 n = cr() % 5; if (cr() % 3 == 0) { M32(k) = HEAP + 0x5000; M32(k + 8) = 300; }
    for (u32 i = 0; i < n; i++) M32(M32(k) + 4 * i) = cr(); M32(k + 4) = n; return cr();
}
static u32 cont(u32 o) { L(o); return D + 0x20; }
static u32 child(u32 o, u32 key, u32 buf) { L(o); L(key); M32(buf) = cr(); M32(buf + 0x1FC) = cr(); return D + 0x40 + 0x10 * (cr() % 4); }
static u32 filt(u32 r, u32 f, u32 in, u32 a, u32 b, u32 c, u32 k) { L(f); L(in); L(a); L(b); L(c); L(k); *(unsigned char *)PT(r) = cr() % 3 ? 1 + cr() % 255 : 0; return cr(); }
static u32 disp(u32 a, u32 b, u32 in, u32 col, u32 last) { L(a); LM(b, 4); L(in); L(col); L(last); return cr(); }
void *mips_resolve(u32 a) { L(a); switch (a >> 8) { case 1: return (void *)aabb; case 2: return (void *)query; case 3: return (void *)cont; case 4: return (void *)child; case 5: return (void *)filt; default: return (void *)disp; } }
void *mips_resolve_w(u32 a, u32, u32, u32) { return mips_resolve(a); }
void *dc_ic_miss(void *, u32 a) { return mips_resolve(a); }
void *dc_ic_miss_w(void *, u32 a, u32, u32, u32) { return mips_resolve(a); }
void mips_trap_insn(const char *, const char *) { puts("trap"); }
void mips_bad_jump(const char *, u32) { puts("jump"); }
}
static u64 rs = 0x9E3779B97F4A7C15ull;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static f32 rf(f32 s) { return ((int)(rnd() % 2000001) - 1000000) * 1e-6f * s; }
#define FA(a) (*(f32 *)(uintptr_t)(a))
int main() {
    if (mmap(PT(HEAP), 0x100000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED) return 2;
    if (mmap(PT(0x872000), 0x1000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED) return 2;
    M32(0x872F68) = HEAP + 0x4000; M32(HEAP + 0x4004) = M32(HEAP + 0x400C) = 1; M32(0x872F58) = 0x1234;   /* no room for timer entries */
    fesetround(FE_TOWARDZERO);
    A = HEAP + 0x1000; B = A + 0x400; C = A + 0x800; D = A + 0xC00;
    long bad[4] = {0, 0, 0, 0}, hit = 0, miss = 0, calls = 0; static u32 q[3][0x400], l[2][4096]; u32 n[2];
    for (int i = 0; i < 800000; i++) {
        const int k = i % 4; u32 r[2] = {0, 0}, ia = 0, last = rnd();
        for (int j = 0; j < 0x1000; j += 4) M32(A + j) = rnd() % 32 ? fw(rf(100)) : (rnd() & 1) << 31;
        if (k == 0) {   /* triangle A, ray B, result C, hit D: the ray goes through a point in the triangle's plane, in it or beside it */
            const f32 u = rnd() % 8 ? (rnd() % 1200 - 100) * 1e-3f : 0.0f, v = rnd() % 8 ? (rnd() % 1000) * 1e-3f * (1 - u) : 0.0f; const int fl = rnd() % 8;
            if (fl == 0) for (int c = 0; c < 3; c++) M32(A + 0x28 + 16 * c) = 0;   /* flat: exact zeros */
            for (int c = 0; c < 3; c++) {
                const f32 p = FA(A + 0x20 + 4 * c), h = p + u * (FA(A + 0x30 + 4 * c) - p) + v * (FA(A + 0x40 + 4 * c) - p), d = rf(40);
                FA(B + 4 * c) = h - d; FA(B + 0x10 + 4 * c) = h + d * (rnd() % 8 ? 1.0f : -0.5f);
            }
            if (fl == 0) { if (rnd() % 2) M32(B + 8) = 0; if (rnd() % 2) M32(B + 0x18) = (rnd() & 1) << 31; }
            if (rnd() % 64 == 0) memcpy(PT(A + 0x40), PT(A + 0x30), 16);
            FA(C + 0x10) = rnd() % 4 ? 1.0f : (rnd() % 1000) * 1e-3f; M32(C + 0x40) = rnd() % 7;
        } else if (k == 1) {   /* mesh A, rows B, corners C, buffer D */
            ia = rnd() % 8; M32(A + 0x24) = B; M32(A + 0x18) = C; for (int j = 0; j < 32; j++) M32(B + 4 * j) = j % 4 == 3 ? rnd() : rnd() % 32;
        } else if (k == 2) M32(A + 0x34) = rnd() % 8 ? rnd() : 0;
        else {   /* bodies A, A + 0x20; input B; shapes D; vtables C; the dispatcher's tables at HEAP + 0x6000 */
            const u32 T = HEAP + 0x6000; M32(A) = D; M32(A + 8) = A + 0x100; M32(A + 0x20) = D + 0x10; M32(A + 0x28) = A + 0x180; M32(B) = T; M32(B + 8) = D + 0x80;
            M32(D) = C; M32(D + 0x10) = C; M32(D + 0x20) = C + 0x40; M32(D + 0x80) = C + 0x80; M32(D + 0xC) = rnd() % 32;
            for (int j = 0; j < 4; j++) M32(D + 0x4C + 0x10 * j) = rnd() % 32;
            M32(C + 0x24) = 0x100; M32(C + 0x30) = 0x200; M32(C + 0x1C) = 0x300; M32(C + 0x5C) = 0x400; M32(C + 0x88) = 0x500;
            if (rnd() % 8 == 0) M32(B + 0x50 + 4 * (rnd() % 3)) = (rnd() & 1) << 31;
            if (i < 4) { for (int j = 0; j < 0x400; j++) ((unsigned char *)PT(T + 0x1A0))[j] = rnd() % 40; for (int j = 0; j < 40; j++) M32(T + 0x9AC + 20 * j) = 0x1000 + j; }
        }
        memcpy(q[0], PT(A), 0x1000); const u64 seed = ((u64)rnd() << 32) | rnd();
        for (int s = 0; s < 2; s++) {
            memcpy(PT(A), q[0], 0x1000); nl = 0; cs = seed;
            if (k == 0) (s ? func_0059F660 : orig_0059F660)(D, A, B, C);
            else if (k == 1) r[s] = (s ? func_0058E520 : orig_0058E520)(A, ia, D);
            else if (k == 2) { if (s) func_00592BF0(A, B, C, D); else orig_00592BF0(A, B, C, D, 0, 0, 0, 0, 0, 0, 0, 0); }
            else if (s) func_0055C830(A, A + 0x20, B, 0x77, last); else orig_0055C830(A, A + 0x20, B, 0x77, last, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            memcpy(q[1 + s], PT(A), 0x1000); memcpy(l[s], lg, 4 * nl); n[s] = nl;
        }
        if (k == 0) { if (((unsigned char *)q[1])[0xC00]) hit++; else miss++; }
        if (k == 3) calls += n[0];
        if (r[0] != r[1] || n[0] != n[1] || memcmp(l[0], l[1], 4 * n[0]) || memcmp(q[1], q[2], 0x1000)) {
            if (!bad[k]++) { printf("case %d run %d: ret %x %x log %u %u\n", k, i, r[0], r[1], n[0], n[1]);
                for (u32 j = 0; j < n[0] && j < n[1]; j++) if (l[0][j] != l[1][j]) { printf("  log %u: %08x %08x\n", j, l[0][j], l[1][j]); break; }
                for (int j = 0, c = 0; j < 0x400 && c < 6; j++) if (q[1][j] != q[2][j]) { printf("  +%x: %08x %08x\n", 4 * j, q[1][j], q[2][j]); c++; } }
        }
    }
    printf("test_phys2: 200000 each; mismatches 59F660 %ld (hit %ld, miss %ld), 58E520 %ld, 592BF0 %ld, 55C830 %ld (%ld log words)\n", bad[0], hit, miss, bad[1], bad[2], bad[3], calls);
    return bad[0] || bad[1] || bad[2] || bad[3];
}
