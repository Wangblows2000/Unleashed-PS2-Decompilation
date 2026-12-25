/* harness of test_cast.sh: each original and its native on the same random state; what they pass to the stand-ins (contents,
 * not stack addresses) and what they leave in memory must be equal */
#include <fenv.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
typedef uint32_t u32; typedef float f32; typedef uint8_t u8;
#define PT(a) ((void *)(uintptr_t)(a))
#define M32(a) (*(volatile u32 *)(uintptr_t)(a))
#define MF(a) (*(volatile f32 *)(uintptr_t)(a))
#define LO 0x30000000u
#define FF f32, f32, f32, f32, f32, f32, f32, f32
static u32 seed; static u32 rnd() { seed ^= seed << 13; seed ^= seed >> 17; seed ^= seed << 5; return seed; }
static f32 u1() { return (f32)(int)rnd() / 2147483648.0f; }
static u32 lg[2][8192]; static int nl, cur; static long nhit, nstep, ntri[3];
static void L(u32 v) { if (nl < 8192) lg[cur][nl++] = v; }
static void Lm(u32 a, int n) { for (int i = 0; i < n; i++) L(M32(a + 4 * i)); }
static u8 stk[1 << 16] __attribute__((aligned(16))); static u32 sp_;
static int steps;
extern "C" {
u8 *h_frame(unsigned n) { sp_ = (sp_ + n + 15) & ~15u; if (sp_ > sizeof stk) abort(); return stk + sizeof stk - sp_; }
volatile u32 dc_mips_argsp, dc_trace[32], dc_trace_i; u32 dc_ee_sa; f32 dc_vu0_vf[32][4], dc_vu0_acc[4], dc_vu0_q, dc_vu0_i, dc_vu0_sink[4]; u32 dc_vu0_vi[32];
void mips_bad_jump(const char *f, u32) { printf("bad jump %s\n", f); exit(1); }
void mips_trap_insn(const char *, const char *f) { printf("trap %s\n", f); exit(1); }
u32 func_005826C0(u32, u32, u32, u32, u32, u32, u32, u32, FF), func_00568BE0(u32, u32, u32, u32, u32, u32, u32, u32, FF), func_0058E520(u32, u32, u32, u32, u32, u32, u32, u32, FF), func_0055C830(u32, u32, u32, u32, u32, u32, u32, u32, FF);
u32 func_0054A410(u32, u32, u32, u32, u32, u32, u32, u32, FF), func_0054A4D0(u32), func_0059AF10(u32, u32, u32, u32), func_00595A50(u32, u32, u32, f32);
u32 func_00594AF0(u32, u32, u32, f32), __wrap_func_00594AF0(u32, u32, u32, f32), __wrap_func_00631CE0(u32, u32, u32, u32), __wrap_func_00592350(u32, u32, u32), __wrap_func_005924C0(u32, u32, u32, u32);
u32 func_005D9080(u32, u32, u32, u32, u32, u32, u32, u32, FF), func_005D97D0(u32, u32, u32, u32, u32, u32, u32, u32, FF), func_005DAAB0(u32, u32, u32, u32, u32, u32, u32, u32, FF);
u32 __wrap_func_005D9080(u32, u32, u32, u32, u32), __wrap_func_005D97D0(u32, u32), __wrap_func_005DAAB0(u32, u32);
u32 func_00631CE0(u32, u32, u32, u32, u32, u32, u32, u32, FF), func_00592350(u32, u32, u32, u32, u32, u32, u32, u32, FF), func_005924C0(u32, u32, u32, u32, u32, u32, u32, u32, FF);
u32 __wrap_func_0054A410(u32), __wrap_func_0054A4D0(u32), __wrap_func_0059AF10(u32, u32, u32, u32), __wrap_func_00595A50(u32, u32, u32, f32);
u32 __wrap_func_005826C0(u32, u32, u32, u32, u32), __wrap_func_00568BE0(u32, u32, u32, u32), __wrap_func_0058E520(u32, u32, u32), __wrap_func_0055C830(u32, u32, u32, u32, u32);
/* stand-ins */
u32 s_near(u32 a, u32 b, u32 in, u32 c) {   /* closest points of two bodies */
    L(1); L(M32(a)); Lm(M32(a + 8), 43); L(M32(M32(a + 8) + 172) & 0xFFFFFF); L(b); Lm(in, 5); Lm(in + 0x20, 12);
    if (steps++) { L(M32(a + 4)); L(M32(a + 12)); nstep++; }
    L(M32(c)); L(M32(c + 4)); L(M32(c + 8) & 255); L(M32(c + 0x2C));
    if (rnd() % 12 == 0) return 0;
    for (int k = 0; k < 7; k++) MF(c + 0x10 + 4 * k) = u1();
    MF(c + 0x2C) = rnd() % 8 ? u1() * u1() * 0.6f + (rnd() % 2 ? 0.1f : 0) : 0.0f; *(u8 *)PT(c + 8) = 1; M32(c + 4) = M32(c + 0x2C);
    return 7;
}
u32 s_add(u32 o, u32 e) { L(2); L(o); Lm(e, 10); nhit++; if (rnd() % 2) MF(o + 4) = u1() + 0.5f; return 8; }
u32 s_verts(u32 o, u32 ix, u32 n, u32 d) {
    L(3); L(o); L(n); for (u32 k = 0; k < n; k++) L(*(uint16_t *)PT(ix + 2 * k)), L(0);
    for (u32 k = 0; k < 4 * n; k++) MF(d + 4 * k) = u1();
    return 9;
}
u32 s_box(u32 o, u32 m, u32 b, u32, u32, u32, u32, u32, f32 g) { L(7); L(o); Lm(m, 16); L(*(u32 *)&g); for (int k = 0; k < 8; k++) MF(b + 4 * k) = u1(); return 1; }
u32 s_keys(u32 o, u32 b, u32 arr) {   /* the keys in a box; many: an array of its own */
    L(8); L(o); Lm(b, 8); L(M32(arr + 4)); L(M32(arr + 8)); const u32 n = rnd() % 6;
    if (rnd() % 4 == 0) M32(arr) = LO + 0x1F00, M32(arr + 8) = 200;
    for (u32 k = 0; k < n; k++) M32(M32(arr) + 4 * k) = rnd(); M32(arr + 4) = n; return 1;
}
u32 s_cont(u32 o, u32 key, u32 buf) {   /* container of b's shape / child of the container */
    if (o != LO + 0x7A0) { L(9); L(o); return LO + 0x7A0; }
    L(10); L(key); M32(buf + 0xC) = rnd() % 32; M32(buf + 0x1FC) = rnd(); return buf;
}
u32 s_flt(u32 r, u32 o, u32 in, u32 a, u32 b, u32 c, u32 key) { L(11); L(o); L(in); L(a); L(b); L(c); L(key); *(u8 *)PT(r) = rnd() % 3 ? 1 + rnd() % 255 : 0; return 1; }
u32 s_pair(u32 a, u32 b, u32 in, u32 c, u32 st) { L(12); L(a); L(M32(M32(b) + 0xC)); L(M32(b + 4)); L(M32(b + 8)); L(M32(b + 12)); L(in); L(c); L(st); nhit++; return 1; }
u32 func_005DA130(u32 p, u32 b) { L(15); L(p); Lm(b, 8); if (rnd() % 4 == 0) M32(p + 0x154) = rnd() % 4; return 1; }
u32 s_ag(u32 o, u32 a, u32 b, u32 in, u32 c, u32 st) { L(16); L(o); L(a); L(b); Lm(in, 5); Lm(in + 0x20, 19); L(c); L(st); return 1; }
u32 s_lis(u32 o, u32 e) { L(17); L(o); L(M32(e)); L(M32(e + 4)); L(*(u8 *)PT(e + 8)); return 1; }
u32 s_gone(u32 o, u32 e) { L(18); L(o); L(M32(e)); L(*(uint16_t *)PT(e + 6)); return 1; }
u32 s_tell(u32 o, u32 b) { L(19); L(o); L(b); return 1; }
u32 func_00630FE0(u32 vm, u32 q, u32 pc, u32 z) {   /* the walk: hits go to the array, which may grow */
    const u32 c = M32(vm + 0x30), a = M32(vm); L(14); L(pc); L(z); Lm(vm + 0x10, 3); Lm(vm + 0x20, 3); L(M32(vm + 0x34)); Lm(q, 3); Lm(q + 0x10, 3); Lm(q + 0x20, 6); Lm(c + 0x10, 5);
    L(M32(a + 4)); L(M32(a + 8)); M32(a + 4) = rnd() % 9; if (rnd() % 4 == 0) M32(a) = LO + 0x1F00, M32(a + 8) = 200; return rnd();
}
u32 func_00552AF0(u32 a, u32 p, u32 n, u32 t) { L(13); L(a); L(p); L(n); L(t); return 1; }
static u32 tri(int w, u32 c, u32 a, u32 b, u32 m) {
    L(4 + w); L(a); L(b); Lm(m, 16);
    const int na = 1 + rnd() % 3, nb = 1 + rnd() % 3; ntri[na == 1 ? 0 : nb == 1 ? 1 : 2]++;
    for (int k = 0; k < 4; k++) *(uint16_t *)PT(c + 2 * k) = rnd();
    *(u8 *)PT(c + 8) = na; *(u8 *)PT(c + 9) = nb; *(u8 *)PT(c + 10) = rnd(); *(u8 *)PT(c + 11) = 0;
    return 1;
}
u32 func_006220A0(u32 c, u32 a, u32 b, u32 m) { return tri(0, c, a, b, m); }
u32 func_00622470(u32 c, u32 a, u32 b, u32 m) { return tri(1, c, a, b, m); }
u32 func_0061EFE0(u32 s, u32 a, u32 b, u32 m, u32 o) {
    L(6); L(a); L(b); Lm(s, 6); Lm(s + 0x20, 4 * M32(s)); Lm(s + 0xE0, 4 * M32(s + 4)); Lm(m, 16);
    for (int k = 0; k < 4; k++) MF(o + 4 * k) = u1(), MF(s + 0xA0 + 4 * k) = u1(), MF(s + 0x130 + 4 * k) = u1();
    if (rnd() % 4 == 0) M32(s) = M32(s + 4) = 1 + rnd() % 2;
    return rnd() % 8 ? 0 : 4;
}
void *mips_resolve(u32 a) { switch (a) { case 0x1001: return (void *)s_near; case 0x1002: return (void *)s_add; case 0x1003: return (void *)s_verts; case 0x1004: return (void *)s_box; case 0x1005: return (void *)s_keys; case 0x1006: return (void *)s_cont; case 0x1007: return (void *)s_flt; case 0x1008: return (void *)s_pair; case 0x1009: return (void *)s_ag; case 0x100A: return (void *)s_lis; case 0x100B: return (void *)s_gone; case 0x100C: return (void *)s_tell; } printf("resolve %#x\n", a); exit(1); }
void *mips_resolve_w(u32 a, u32, u32, u32) { return mips_resolve(a); }
}
int main() {
    if (mmap(PT(LO), 0x4000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED
        || mmap(PT(0x872000), 0x1000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED
        || mmap(PT(0x8A4000), 0x1000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED
        || mmap(PT(0x772000), 0x1000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED) return 2;
    M32(0x772350) = 0x3EBE8495u;
    fesetround(FE_TOWARDZERO);
    const u32 A = LO + 0x100, B = LO + 0x140, IN = LO + 0x200, CO = LO + 0x300, ST = LO + 0x340, CFG = LO + 0x380, SA = LO + 0x400, SB = LO + 0x480,
              MA = LO + 0x500, MB = LO + 0x600, VT = LO + 0x700, MON = LO + 0x7C0, DI = LO + 0x800, OUT = LO + 0x2000, ME = LO + 0x2100, VX = LO + 0x2200, TR = LO + 0x3000;
    static u8 in0[0x4000], o[2][0x4000]; long bad[7] = {}; const int N = 210000;
    for (int it = 0; it < N; it++) {
        seed = (u32)it * 2654435761u | 1; for (int k = 0; k < 6; k++) rnd();
        const int k = it % 7;
        for (u32 a = LO; a < LO + (k == 2 || k == 4 || k == 6 ? 0x4000 : 0x800); a += 4) MF(a) = u1();
        M32(0x872F68) = MON; M32(MON + 4) = M32(MON + 0xC) = 0x1234;
        M32(A) = SA; M32(A + 8) = MA; M32(B) = SB; M32(B + 8) = MB; M32(SA) = M32(SB) = M32(CO) = M32(ST) = VT;
        M32(VT + 0xC) = 0x1002; M32(VT + 0x3C) = 0x1003;
        M32(SA + 0xC) = rnd() % 32; M32(SB + 0xC) = rnd() % 2 ? 5 : rnd() % 32; MF(SA + 0x10) = u1() * 0.1f; MF(SB + 0x10) = u1() * 0.1f;
        M32(IN) = DI; M32(IN + 0x68) = CFG; MF(CFG) = rnd() % 4 ? 0.02f : u1(); M32(CFG + 4) = rnd() % 12; MF(CO + 4) = rnd() % 4 ? 1.0f : u1();
        if (rnd() % 4) MF(IN + 0x60) = -0.01f;
        if (k == 0) {
            for (u32 a = DI; a < DI + 0x1200; a += 4) M32(a) = 0xDEAD;
            const u32 r = rnd() % 60; *(u8 *)PT(DI + 416 + 32 * M32(SA + 0xC) + M32(SB + 0xC)) = r; M32(DI + 2472 + 20 * r) = 0x1001;
        }
        if (k == 3) {
            M32(VT + 8) = 0x1007; M32(VT + 0x1C) = 0x1006; M32(VT + 0x24) = 0x1004; M32(VT + 0x30) = 0x1005; M32(LO + 0x7A0) = VT; M32(0x872F58) = 0x5678;
            M32(IN + 8) = LO + 0x7A4; M32(LO + 0x7A4) = VT; if (rnd() % 4 == 0) M32(IN + 0x50 + 4 * (rnd() % 3)) = 0;
            for (int j = 0; j < 32; j++) *(u8 *)PT(DI + 416 + 32 * M32(SA + 0xC) + j) = j; for (int j = 0; j < 32; j++) M32(DI + 2476 + 20 * j) = 0x1008;
        }
        const u32 st = rnd() % 3 ? ST : 0, ix = rnd() % 64;
        if (k == 2) { M32(ME + 0x18) = VX; M32(ME + 0x24) = TR; for (int j = 0; j < 3; j++) M32(TR + 16 * ix + 4 * j) = rnd() % 200; }
        const f32 tol = u1(); const u32 np = rnd() % 5;
        if (k == 4) { M32(LO + 0x20) = rnd() % 3 ? -15 : rnd() % 2 ? -47 : 1; *(uint16_t *)PT(LO + 0x24) = rnd() % 3; if (rnd() % 8 == 0) MF(SA + 0x30) = MF(SA + 0x20); }
        if (k == 5) {   /* trees with their bytes, boxes in and around them */
            M32(0x872F58) = 0x5678; M32(SB + 0x10) = SA; M32(SA + 0x20) = LO + 0x7F0; M32(SB + 0x14) = LO + 0x7F0; *(u8 *)PT(LO + 0x7F0) = rnd() % 2 ? 13 : rnd();
            MF(SA + 0x1C) = 16777216.0f / (1 + rnd() % 3000); MF(SB + 0x2C) = rnd() % 16 ? MF(SA + 0x1C) : 0.0f;
            for (int j = 0; j < 3; j++) { const f32 o = u1() * 900; MF(SA + 0x10 + 4 * j) = o; MF(SB + 0x20 + 4 * j) = o; const f32 l = o + u1() * 500 + 300; MF(MA + 4 * j) = l; MF(MA + 0x10 + 4 * j) = l + (rnd() % 100) * 0.3f; }
            M32(LO + 0x20) = OUT + 0x100; M32(LO + 0x24) = 0; M32(LO + 0x28) = 0x80000010u;
        }
        if (k == 6) {   /* a phantom at OUT with 0-4 bodies and 0-3 listeners, a pair of bodies */
            M32(OUT + 8) = ME; M32(ME + 0x6C) = VX; M32(OUT + 0x10) = SA; M32(OUT + 0x80) = VX + 0x100; M32(OUT + 0x84) = rnd() % 4; M32(OUT + 0x150) = VX + 0x200; M32(OUT + 0x154) = rnd() % 5;
            M32(VT + 0x24) = 0x1004; M32(VT + 0x80 + 0x1C) = 0x1009; M32(VT + 0x80 + 0x24) = 0x100B; M32(VT + 0x20 + 0xC) = 0x100A; M32(VT + 0x20 + 0x2C) = 0x100C;
            for (int j = 0; j < 4; j++) { M32(VX + 0x100 + 4 * j) = rnd() % 4 ? VX + 0x300 : 0; M32(VX + 0x200 + 8 * j) = VX + 0x310 + 16 * j; M32(VX + 0x204 + 8 * j) = LO + 0x20 + 8 * j; M32(VX + 0x310 + 16 * j) = VT + 0x80; }
            M32(VX + 0x300) = VT + 0x20; if (rnd() % 4 == 0) M32(LO + 0x20 + 8 * np) = 0; if (rnd() % 3 == 0) MF(MB + 4 * (rnd() % 3)) = MF(MA + 4 * (rnd() % 3));
            for (int j = 0; j < 2; j++) { const u32 p = VX + 0x400 + 0x80 * j; M32(LO + 0xF0 + 4 * j) = p; *(u8 *)PT(p + 4) = 1 + rnd() % 2; *(u8 *)PT(p + 5) = -16; *(u8 *)PT(p) = 32; M32(p + 16) = VT + 0x20; }
        }
        memcpy(in0, PT(LO), sizeof in0); u32 r[2] = {}; const u32 s2 = seed; int n[2];
        for (cur = 0; cur < 2; cur++) {
            memcpy(PT(LO), in0, sizeof in0); seed = s2; nl = 0; sp_ = 0; steps = 0;
            if (k == 0) cur ? __wrap_func_005826C0(A, B, IN, CO, st) : func_005826C0(A, B, IN, CO, st, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            else if (k == 1) cur ? __wrap_func_00568BE0(A, B, IN, CO) : func_00568BE0(A, B, IN, CO, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            else if (k == 6) {
                cur ? __wrap_func_005D9080(OUT, MA, MB, CO, st) : func_005D9080(OUT, MA, MB, CO, st, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                cur ? __wrap_func_005D97D0(OUT, LO + 0x20 + 8 * np) : func_005D97D0(OUT, LO + 0x20 + 8 * np, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                cur ? __wrap_func_005DAAB0(0, LO + 0xF0) : func_005DAAB0(0, LO + 0xF0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            }
            else if (k == 5) {
                L(cur ? __wrap_func_00631CE0(OUT, SA, MA, LO + 0x20) : func_00631CE0(OUT, SA, MA, LO + 0x20, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0));
                L(cur ? __wrap_func_00592350(SB, MA, LO + 0x20) : func_00592350(SB, MA, LO + 0x20, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0));
                L(cur ? __wrap_func_005924C0(SB, MA, OUT + 0x80, np * 7) : func_005924C0(SB, MA, OUT + 0x80, np * 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0));
                cur ? __wrap_func_00594AF0(SA, MB, OUT + 0x40, tol) : func_00594AF0(SA, MB, OUT + 0x40, tol);
            }
            else if (k == 4) {
                if (it % 2) cur ? __wrap_func_0054A410(LO + 0x20) : func_0054A410(LO + 0x20, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0); else cur ? __wrap_func_0054A4D0(LO + 0x20) : func_0054A4D0(LO + 0x20);
                cur ? __wrap_func_0059AF10(SA, TR, np, OUT) : func_0059AF10(SA, TR, np, OUT); cur ? __wrap_func_00595A50(SA, MA, ME, tol) : func_00595A50(SA, MA, ME, tol);
            }
            else if (k == 3) cur ? __wrap_func_0055C830(A, B, IN, CO, st) : func_0055C830(A, B, IN, CO, st, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            else r[cur] = cur ? __wrap_func_0058E520(ME, ix, OUT) : func_0058E520(ME, ix, OUT, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            memcpy(o[cur], PT(LO), sizeof in0); n[cur] = nl;
        }
        if (r[0] != r[1] || n[0] != n[1] || memcmp(lg[0], lg[1], 4 * n[0]) || memcmp(o[0], o[1], sizeof in0)) if (bad[k]++ < 3) {
            int j = 0; while (j < n[0] && lg[0][j] == lg[1][j]) j++;
            printf("MISMATCH %d case %d: log %d / %d words, first at %d: %08x %08x\n", it, k, n[0], n[1], j, lg[0][j], lg[1][j]);
        }
    }
    printf("test_cast: %d checks each (%ld later steps, %ld contacts, points %ld / %ld / %ld), mismatches: cast %ld, triangle %ld, mesh %ld, children %ld, small ones %ld, tree %ld, phantom %ld\n", N / 7, nstep, nhit, ntri[0], ntri[1], ntri[2], bad[0], bad[1], bad[2], bad[3], bad[4], bad[5], bad[6]);
    return bad[0] || bad[1] || bad[2] || bad[3] || bad[4] || bad[5] || bad[6];
}
