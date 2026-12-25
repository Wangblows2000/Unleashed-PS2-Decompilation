/* harness of test_csdlists.sh */
#include <fenv.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
typedef uint32_t u32; typedef uint64_t u64; typedef float f32;
#define HEAP 0x30000000u
#define PT(a) ((void *)(uintptr_t)(a))
#define M32(a) (*(volatile u32 *)(uintptr_t)(a))
#define FF f32, f32, f32, f32, f32, f32, f32, f32
#define U7 u32, u32, u32, u32, u32, u32, u32
static u32 lg[1024], nl; static u64 cs;   /* cs: what the callees answer and change, the same for both */
static void lo(u32 v) { if (nl < 1024) lg[nl++] = v; }
static u32 cr(void) { cs ^= cs << 13; cs ^= cs >> 7; cs ^= cs << 17; return (u32)(cs >> 16); }
static u64 rs = 0x9E3779B97F4A7C15ull;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static u32 fw(f32 f) { u32 u; memcpy(&u, &f, 4); return u; }
static f32 val(u32 r) { static const f32 v[6] = {-2.0f, 0.0f, 0.5f, 1.25f, 60.0f, -0.0f}; return r % 8 < 6 ? v[r % 8] : ((int)(r >> 3) % 20001 - 10000) * 1e-2f; }
static const u32 S = HEAP + 0x1000;
static void touch(void) { static const u32 at[4] = {0x90, 0x94, 0x98, 0xB0}; const u32 a = at[cr() % 4], r = cr(); if (cr() % 4 == 0) M32(S + a) = a == 0xB0 ? r % 2 : fw(val(r)); }
extern "C" {
u32 dc_mips_argsp;
unsigned char *h_frame(unsigned n) { static unsigned at; at = (at + n + 31) & ~15u; if (at + n > 0x10000) at = 0; unsigned char *p = (unsigned char *)PT(HEAP + 0x80000 + at); at += n; return p; }
u32 orig_00287070(u32, U7, FF), orig_002875F0(u32, u32, u32, u32, u32, u32, u32, u32, FF), func_00287070(u32, f32), func_002875F0(u32, u32);
static u32 slot; static u32 virt(u32 self, u32 s) { lo(1); lo(slot); lo(self); lo(s); touch(); return cr() % 2; }
void *mips_resolve(u32 a) { slot = a; return (void *)virt; }
void *mips_resolve_w(u32 a, u32, u32, u32) { return mips_resolve(a); }
void *dc_ic_miss(void *, u32 a) { return mips_resolve(a); }
u32 dc_ptmf_scall(u32 p, u32 a, u32 b, u32, u32, u32, u32, u32, u32, FF) { a += M32(p); slot = (int)M32(p + 4) < 0 ? M32(p + 8) : M32(M32(a + M32(p + 8)) + M32(p + 4)); return virt(a, b); }
u32 func_000FEA60(u32 it) { lo(2); lo(M32(it)); M32(it) = M32(M32(it)); return 0; }
u32 func_002884B0(u32 l, u32 e) { lo(3); lo(l); lo(M32(e)); return 0; }
u32 func_00282810(u32 a) { lo(4); lo(a); return 0; }
u32 func_00282BD0(u32 a) { lo(5); lo(a); touch(); return 0; }
u32 func_00280F70(u32 a) { lo(6); lo(a); touch(); return 0; }
u32 func_0027F570(void) { lo(7); return 0x1234; }
u32 func_0027F580(u32 a) { lo(8); lo(a); return 0; }
u32 func_0027F5D0(u32 a) { lo(9); lo(a); return 0; }
u32 func_002896A0(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, f32 t) { lo(10); lo(a); lo(b); lo(c); lo(d); lo(e); lo(f); lo(fw(t)); touch(); return 0; }
u32 func_0028C0A0(u32 a, u32 b, u32 c, u32 d) { lo(11); lo(a); lo(b); lo(c); lo(d); return 0; }
}
int main() {
    if (mmap(PT(HEAP), 0x100000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED) return 2;
    if (mmap(PT(0x75E000), 0x1000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED) return 2;
    static const u32 pm[6] = {20, 12, 16, 24, 28, 32}; for (int i = 0; i < 6; i++) M32(0x75E2D4 + 16 * i) = pm[i];   /* the binary's six pointers to member */
    fesetround(FE_TOWARDZERO);
    const u32 O = S + 0x200, N = S + 0x2000; long bad[2] = {0, 0}, len[2] = {0, 0}, big = 0;
    for (int i = 0; i < 400000; i++) {
        const int k = i % 4 == 3; u32 nn = N; static u32 q[3][0x1000]; static u32 l[2][1024]; u32 n[2];
        /* 24 objects of 0x40 bytes with links to each other and tables of their own; an empty list is as likely as in the game */
        for (u32 a = 0; a < 0x600; a += 4) M32(O + a) = O + 0x40 * (rnd() % 23);
        for (u32 a = 0; a < 0x100; a += 4) M32(S + a) = rnd() % 4 ? O + 0x40 * (rnd() % 23) : 0;
        for (int j = 0; j < 24; j++) if (rnd() % 3 == 0) M32(O + 0x40 * j + (rnd() % 2 ? 0x14 : 4)) = 0;
        static const u32 fl[4] = {0x90, 0x94, 0x9C, 0xA0}; for (u32 a : fl) M32(S + a) = fw(val(rnd())); M32(S + 0x98) = fw(val(rnd())); M32(S + 0xB0) = rnd() % 2;
        if (!M32(S + 0x8C)) M32(S + 0x8C) = O; if (rnd() % 16) M32(S + 0xC) = O + 0x40 * 23; else M32(S + 0xC) = 0;
        M32(O + 0x40 * 23) = rnd() % 6 - 1; M32(O + 0x40 * 23 + 8) = fw(val(rnd()));
        M32(S + 0xB4) = O;
        const int full = rnd() % 4 != 0;
        /* observers: node {-, next, object}; callback lists and elements: node {next, .., +0x14 / +0x18 -> holder -> object} */
        u32 e = S + 0x18; for (int j = full ? rnd() % 4 : 0; j > 0; j--, nn += 0x20) { M32(nn + 4) = e; M32(nn + 8) = O + 0x40 * (rnd() % 23); e = nn; } M32(S + 0x1C) = e;
        for (u32 L = 0x20; L <= 0x70; L += 0x10) { e = S + L + 4; for (int j = full ? rnd() % 4 : 0; j > 0; j--, nn += 0x20) { M32(nn) = e; M32(nn + 0x14) = O + 0x40 * (rnd() % 23); e = nn; } M32(S + L + 0xC) = e; }
        e = S + 0xD8; for (int j = rnd() % 5; j > 0; j--, nn += 0x20) { M32(nn) = e; M32(nn + 0x18) = O + 0x40 * (rnd() % 23); e = nn; } M32(S + 0xE0) = e;
        const f32 st = val(rnd()); const u32 a1 = rnd(); const u64 c0 = (u64)rnd() << 32 | rnd() | 1;
        memcpy(q[0], PT(S), 0x3000);
        for (int p = 0; p < 2; p++) {
            memcpy(PT(S), q[0], 0x3000); nl = 0; cs = c0; memset(lg, 0, sizeof lg);
            if (k) p ? func_002875F0(S, a1) : orig_002875F0(S, a1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            else p ? func_00287070(S, st) : orig_00287070(S, 0, 0, 0, 0, 0, 0, 0, st, 0, 0, 0, 0, 0, 0, 0);
            memcpy(q[1 + p], PT(S), 0x3000); memcpy(l[p], lg, sizeof lg); n[p] = nl;
        }
        len[k] += n[0]; big += n[0] >= 1024;
        bad[k] += n[0] != n[1] || memcmp(l[0], l[1], sizeof lg) || memcmp(q[1], q[2], 0x3000);
    }
    printf("test_csdlists: scene step 300000 checks (%.1f words of calls each), %ld mismatches; scene draw 100000 checks (%.1f words), %ld mismatches\n", len[0] / 3e5, bad[0], len[1] / 1e5, bad[1]);
    return bad[0] || bad[1] || big;
}
