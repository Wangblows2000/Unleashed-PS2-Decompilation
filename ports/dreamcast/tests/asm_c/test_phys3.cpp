/* harness of test_phys3.sh */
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
u32 orig_00568BE0(u32, u32, u32, u32, u32, u32, u32, u32, FF); void func_00568BE0(u32, u32, u32, u32);
u32 orig_005D9080(u32, u32, u32, u32, u32, u32, u32, u32, FF); void func_005D9080(u32, u32, u32, u32, u32);
static void R(u32 a, int n) { for (int i = 0; i < n; i++) M32(a + 4 * i) = fw((int)(cr() % 20001 - 10000) * 1e-3f); }
void func_0054D210(u32 d, u32 a, u32 b) { L(a); L(b); R(d, 16); }
static void feat(u32 d) { for (int i = 0; i < 4; i++) M32(d + 4 * i) = cr(); *(unsigned char *)PT(d + 8) = 1 + cr() % 3; }
u32 func_006220A0(u32 d, u32 a, u32 b, u32 r, u32, u32, u32, u32, FF) { L(1); L(a); L(b); LM(r, 16); feat(d); return cr(); }
u32 func_00622470(u32 d, u32 a, u32 b, u32 r) { L(2); L(a); L(b); LM(r, 16); feat(d); return cr(); }
u32 func_0061EFE0(u32 s, u32 a, u32 b, u32 r, u32 o, u32, u32, u32, FF) { LM(s, 6); LM(s + 0x20, 12); LM(s + 0xE0, 12); L(a); L(b); LM(r, 16); R(o, 4); return cr() % 4 == 0 ? cr() | 1 : 0; }
u32 func_00620900(u32 s, u32 o, u32 d) { LM(s, 6); LM(o, 4); R(d, 8); M32(d + 0x20) = fw((int)(cr() % 20001 - 8000) * 1e-4f); return cr(); }
u32 func_005DA130(u32 p, u32 b, u32, u32, u32, u32, u32, u32, FF) { L(p); LM(b, 8); return cr(); }
static u32 verts(u32 o, u32 i, u32 n, u32 d) { L(o); LM(i, 1); L(n); R(d, 12); return cr(); }
static u32 add(u32 o, u32 c) { L(o); LM(c, 10); return cr(); }
static u32 aabb(u32 o, u32 m, u32 b, u32, u32, u32, u32, u32, f32 g) { L(o); L(m); L(fw(g)); R(b, 8); return cr(); }
static u32 cast(u32 a, u32 b, u32 o, u32 in, u32 c, u32 s) { L(a); L(b); L(o); LM(in, 5); LM(in + 0x20, 19); L(c); L(s); return cr(); }
void *mips_resolve(u32 a) { switch (a >> 8) { case 1: return (void *)verts; case 2: return (void *)add; case 3: return (void *)aabb; default: return (void *)cast; } }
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
/* the answers that 0x568BE0 keeps (capsule, triangle): asked again it does not search; with any one word changed that they depend on it does */
static int kept_keys(void) {
    if (mmap(PT(0x85F000), 0x1000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED) return 1;
    const u32 sa = C, sb = C + 0x80, ma = A + 0x100, mb = A + 0x180; int wrong = 0, n = 0;
    M32(0x85F94C) = 0x100; memset(PT(A), 0, 0x1000);
    M32(A) = sa; M32(A + 8) = ma; M32(A + 0x20) = sb; M32(A + 0x28) = mb; M32(sa) = 0x85F910; M32(sb) = D; M32(D + 0x3C) = 0x100; M32(sb + 0xC) = 5; M32(C + 0x100) = D + 0x100; M32(D + 0x10C) = 0x200;
    for (int j = 0; j < 64; j += 4) M32(ma + j) = fw(rf(1)), M32(mb + j) = fw(rf(1)), M32(sa + 0x20 + j) = fw(rf(1)), M32(sb + 0x20 + j) = fw(rf(1));
    FA(sa + 0x10) = FA(sa + 0x14) = FA(sb + 0x10) = 0.1f; FA(B + 4) = 1000.0f;
    u32 at[64], k = 0;
    for (int j = 0; j < 16; j++) if (j % 4 != 3) at[k++] = ma + 4 * j, at[k++] = mb + 4 * j, at[k++] = sa + 0x20 + 4 * j;
    for (int j = 0; j < 12; j++) if (j % 4 != 3) at[k++] = sb + 0x20 + 4 * j;
    at[k++] = sa + 0x10; at[k++] = sa + 0x14; at[k++] = sb + 0x10;
    auto search = [&] { nl = 0; func_00568BE0(A, A + 0x20, B, C + 0x100); return nl > 0 && lg[0] == ma; };   /* 0x54D210 logs the matrix first */
    for (u32 j = 0; j < k; j++, n++) {
        cs = 1; search(); wrong += search();
        M32(at[j]) ^= 1; if (!search()) { wrong++; printf("  kept in spite of a change at %x\n", at[j] - A); } M32(at[j]) ^= 1;
    }
    printf("test_phys3: %d words of the kept answers' keys, %d wrong\n", n, wrong);
    return wrong;
}
int main() {
    if (mmap(PT(HEAP), 0x100000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED) return 2;
    if (mmap(PT(0x872000), 0x1000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED) return 2;
    M32(0x872F68) = HEAP + 0x4000; M32(HEAP + 0x4004) = M32(HEAP + 0x400C) = 1; M32(0x872F58) = 0x1234;   /* no room for timer entries */
    fesetround(FE_TOWARDZERO);
    A = HEAP + 0x1000; B = A + 0x400; C = A + 0x800; D = A + 0xC00;
    long bad[2] = {0, 0}, words = 0, contacts = 0; static u32 q[3][0x400], l[2][4096]; u32 n[2];
    for (int i = 0; i < 300000; i++) {
        const int k = i % 2; const u32 col = rnd(), st = rnd();
        for (int j = 0; j < 0x1000; j += 4) M32(A + j) = rnd() % 32 ? fw(rf(10)) : (rnd() & 1) << 31;
        if (k == 0) {   /* bodies A, A + 0x20, shapes C, input B, collector C + 0x80 */
            M32(A) = C; M32(A + 8) = A + 0x100; M32(A + 0x20) = C + 0x40; M32(A + 0x28) = A + 0x180; M32(C) = D; M32(C + 0x40) = D; M32(D + 0x3C) = 0x100;
            M32(C + 0x4C) = 3 + rnd() % 4; FA(C + 0x10) = (rnd() % 100) * 1e-3f; FA(C + 0x50) = (rnd() % 100) * 1e-3f; FA(B + 4) = rf(1); M32(C + 0x80) = D + 0x100; M32(D + 0x10C) = 0x200;
        } else {   /* phantom A, from B, input B + 0x100, world C, its input C + 0x100, shape D, pairs D + 0x100 */
            M32(A + 8) = C; M32(C + 0x6C) = C + 0x100; M32(A + 0x10) = D; M32(D) = D + 0x40; M32(D + 0x64) = 0x300; M32(A + 0x154) = rnd() % 5; M32(A + 0x150) = D + 0x100;
            for (int j = 0; j < 5; j++) { M32(D + 0x100 + 8 * j) = D + 0x200 + 16 * j; M32(D + 0x200 + 16 * j) = D + 0x300; } M32(D + 0x31C) = 0x400;
            if (rnd() % 4 == 0) M32(B + 0x100 + 4 * (rnd() % 4)) = M32(B + 4 * (rnd() % 4));
            if (rnd() % 8 == 0) for (int j = 0; j < 4; j++) M32(B + 0x100 + 4 * j) = M32(B + 4 * j);
        }
        memcpy(q[0], PT(A), 0x1000); const u64 seed = ((u64)rnd() << 32) | rnd();
        for (int s = 0; s < 2; s++) {
            memcpy(PT(A), q[0], 0x1000); nl = 0; cs = seed;
            if (k == 0) { if (s) func_00568BE0(A, A + 0x20, B, C + 0x80); else orig_00568BE0(A, A + 0x20, B, C + 0x80, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0); }
            else if (s) func_005D9080(A, B, B + 0x100, col, st); else orig_005D9080(A, B, B + 0x100, col, st, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            memcpy(q[1 + s], PT(A), 0x1000); memcpy(l[s], lg, 4 * nl); n[s] = nl;
        }
        words += n[0]; if (k == 0 && nl > 2 && l[0][n[0] - 11] == C + 0x80) contacts++;
        if (n[0] != n[1] || memcmp(l[0], l[1], 4 * n[0]) || memcmp(q[1], q[2], 0x1000)) {
            if (!bad[k]++) { printf("case %d run %d: log %u %u\n", k, i, n[0], n[1]);
                for (u32 j = 0, c = 0; j < n[0] && j < n[1] && c < 5; j++) if (l[0][j] != l[1][j]) { printf("  log %u: %08x %08x\n", j, l[0][j], l[1][j]); c++; } }
        }
    }
    printf("test_phys3: 150000 each; mismatches 568BE0 %ld (%ld contacts), 5D9080 %ld (%ld log words)\n", bad[0], contacts, bad[1], words);
    return bad[0] || bad[1] || kept_keys();
}
