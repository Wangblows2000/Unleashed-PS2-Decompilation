/* harness of test_handle.sh: handles on few nodes, all kinds of value; the calls out are logged, the node allocator is a list here */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
typedef uint32_t u32; typedef uint64_t u64;
#define M32(a) (*(u32 *)(uintptr_t)(a))
#define PT(a) ((void *)(uintptr_t)(a))
enum { H = 0x30000000, LEN = 0x1000, VT = H, HND = H + 0x100, NODE = H + 0x200, OBJ = H + 0x800, HEAP = H + 0x80, FR = H + 0x10000 };
static u64 rs = 0x9E3779B97F4A7C15ull; static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static u32 lg[256], nl, at_, next_; static u32 put(u32 a, u32 b, u32 c, u32 d) { const u32 v[8] = {a, b, c, d, M32(HND + 4), M32(HND + 12), M32(HND + 20), M32(HND + 28)};   /* a callee sees the handles as they are at the call */
    for (u32 x : v) lg[nl++ & 255] = x; return 0; }
extern "C" {
u32 dc_mips_argsp; void mips_trap_insn(void) { puts("trap"); exit(4); }
unsigned char *h_frame(unsigned n) { at_ = (at_ + n + 31) & ~15u; if (at_ + n > 0x8000) at_ = 0; unsigned char *p = (unsigned char *)PT(FR + at_); at_ += n; return p; }
u32 func_0028DEE0(void) { return HEAP; } u32 func_0028DF20(u32 v) { return put(1, v, 0, 0); } u32 func_0027F690(u32 a, u32, u32) { return put(2, a, 0, 0); }
#define D(f) u32 orig_##f(u32, u32); u32 func_##f(u32, u32);
D(002862A0) D(00286430) D(002865A0) D(00286560)
}
static u32 own(u32 n, u32 v, u32 k) { return put(3, n, v, k); } static u32 fun3(u32 v, u32 a, u32 k) { return put(4, v, a, k); } static u32 del4(u32 d, u32 v, u32 k) { return put(5, d, v, k); }
static u32 end4(u32 d, u32 f, u32) { return put(6, d, f, 0); } static u32 endn(u32 n, u32 f, u32) { put(7, n, f, M32(n)); M32(n + 8) = 0xDEAD; return 0; } static u32 give(u32 o, u32 h, u32) { return put(8, o, h, 0); }
static u32 make(u32 h, u32, u32) { const u32 n = NODE + 0x20 * (next_ & 31); put(9, h, n, 0); M32(n) = 0x55; M32(n + 4) = VT; M32(n + 8) = 0; M32(n + 12) = 0; M32(n + 16) = 0; return n; }
static void *const fn[8] = {(void *)own, (void *)fun3, (void *)del4, (void *)end4, (void *)endn, (void *)give, (void *)make};
struct memo { u32 k; void *f; };
extern "C" { memo dc_rmemo[1024]; void *mips_resolve(u32 a) { if (a >= 0x1000 && a < 0x1070 && !(a & 15)) return fn[(a - 0x1000) >> 4]; printf("jump to %x\n", a); exit(3); } void *mips_resolve_w(u32 a, u32, u32, u32) { return mips_resolve(a); } }
int main(int, char **v) {
    mmap(PT(H), 0x20000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0); mmap(PT(0x850000), 0x2000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0); M32(0x851FA0 + 12) = 0x1060;
    static unsigned char m0[LEN], m1[LEN]; static u32 l1[256]; long bad = 0, freed[6] = {}, calls[4] = {}; const long n = atol(v[1]);
    for (long it = 0; it < n; it++) {
        for (u32 a = H; a < H + LEN; a += 4) M32(a) = rnd();
        M32(VT + 8) = 0x1040; M32(VT + 12) = rnd() % 2 ? 0x1000 : 0x1060; const bool set = M32(VT + 12) == 0x1060; M32(HEAP) = VT + 0x20; M32(VT + 0x20 + 24) = 0x1050; next_ = 24 + rnd() % 8;
        for (u32 i = 0; i < 24; i++) {
            const u32 q = NODE + 0x20 * i, k = rnd() % 7; M32(q) = rnd() % 6 ? OBJ + 16 * (rnd() % 4) : 0; M32(q + 4) = VT; M32(q + 8) = 1 + (rnd() % 3 ? rnd() % 3 : 0); M32(q + 16) = set && k == 1 ? 2 : k;
            M32(q + 12) = k == 3 ? 0x1010 : k == 4 && rnd() % 4 ? OBJ + 0x100 : 0;
        }
        M32(OBJ + 0x100) = VT + 0x40; M32(VT + 0x48) = 0x1020; M32(VT + 0x4C) = 0x1030;
        const u32 h = HND + 8 * (rnd() % 4), w = rnd() % (set ? 4 : 2), f = w > 1 ? (rnd() % 4 ? OBJ + 16 * (rnd() % 4) : 0) : rnd() % 3 ? 0 : rnd() % 2 ? 1 : 0xFFFF; M32(h) = VT; M32(h + 4) = rnd() % 5 ? NODE + 0x20 * (rnd() % 24) : 0;
        const u32 a = w == 0 ? (rnd() % 9 ? h : 0) : w == 1 ? NODE + 0x20 * (rnd() % 24) : h, q = w == 1 ? a : M32(h + 4); if (q && M32(q + 8) == 1 && M32(q)) freed[M32(q + 16) < 5 ? M32(q + 16) : 5]++; calls[w]++;
        memcpy(m0, PT(H), LEN); nl = 0; u32 r0 = 0, r1 = 0;
        if (w == 0) r0 = orig_00286430(a, f); else if (w == 1) orig_002862A0(a, 0); else if (w == 2) orig_002865A0(a, f); else orig_00286560(a, f);
        const u32 n1 = nl; memcpy(l1, lg, sizeof lg); memcpy(m1, PT(H), LEN); memcpy(PT(H), m0, LEN); nl = 0;
        if (w == 0) r1 = func_00286430(a, f); else if (w == 1) func_002862A0(a, 0); else if (w == 2) func_002865A0(a, f); else func_00286560(a, f);
        if (r0 != r1 || n1 != nl || memcmp(l1, lg, 4 * nl) || memcmp(m1, PT(H), LEN)) { u32 k = 0; while (k < LEN && m1[k] == ((unsigned char *)PT(H))[k]) k++; if (bad++ < 5) printf("case %ld function %u: log %u / %u, value %x / %x, first other byte +%x\n", it, w, nl, n1, r1, r0, k); }
    }
    printf("test_handle: %ld calls (%ld end, %ld free, %ld set, %ld own), %ld differ; values let go by kind 0-4, other: %ld %ld %ld %ld %ld %ld\n", n, calls[0], calls[1], calls[2], calls[3], bad, freed[0], freed[1], freed[2], freed[3], freed[4], freed[5]); return bad != 0;
}
