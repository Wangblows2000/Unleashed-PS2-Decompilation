/* harness of test_cast.sh: each original and its native on the same random state; what they pass to the stand-ins (contents,
 * not stack addresses) and what they leave in memory must be equal */
#include <fenv.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <initializer_list>
typedef uint32_t u32; typedef float f32; typedef uint8_t u8;
#define PT(a) ((void *)(uintptr_t)(a))
#define M32(a) (*(volatile u32 *)(uintptr_t)(a))
#define MF(a) (*(volatile f32 *)(uintptr_t)(a))
#define LO 0x30000000u
#define FF f32, f32, f32, f32, f32, f32, f32, f32
static u32 seed; static u32 rnd() { seed ^= seed << 13; seed ^= seed >> 17; seed ^= seed << 5; return seed; }
static f32 u1() { return (f32)(int)rnd() / 2147483648.0f; }
static u32 lg[2][8192]; static int nl, cur; static int nbig; static f32 mg_; static long nhit, nstep;
static void L(u32 v) { if (nl < 8192) lg[cur][nl++] = v; }
static void Lm(u32 a, int n) { for (int i = 0; i < n; i++) L(M32(a + 4 * i)); }
static u8 stk[1 << 20] __attribute__((aligned(16))); static u32 sp_;
static int steps;
extern "C" {
u8 *h_frame(unsigned n) { sp_ = (sp_ + n + 15) & ~15u; if (sp_ > sizeof stk) abort(); return stk + sizeof stk - sp_; }
volatile u32 dc_mips_argsp, dc_trace[32], dc_trace_i; u32 dc_ee_sa; f32 dc_vu0_vf[32][4], dc_vu0_acc[4], dc_vu0_q, dc_vu0_i, dc_vu0_sink[4]; u32 dc_vu0_vi[32];
void mips_bad_jump(const char *f, u32) { printf("bad jump %s\n", f); exit(1); }
void mips_trap_insn(const char *, const char *f) { printf("trap %s\n", f); exit(1); }
u32 func_005826C0(u32, u32, u32, u32, u32, u32, u32, u32, FF);
u32 func_0054A410(u32, u32, u32, u32, u32, u32, u32, u32, FF), func_0054A4D0(u32), func_0059AF10(u32, u32, u32, u32), func_00595A50(u32, u32, u32, f32);
#define G16 u32, u32, u32, u32, u32, u32, u32, u32, FF
u32 func_0054F760(u32, u32, u32), func_0054F7E0(u32, u32, u32), func_001F9C50(u32, u32, u32), func_0054EDA0(u32, u32), func_0059E640(u32, u32, u32, u32), func_001EFF10(u32, u32);
u32 __wrap_func_0054F760(u32, u32, u32), __wrap_func_0054F7E0(u32, u32, u32), __wrap_func_001F9C50(u32, u32, u32), __wrap_func_0054EDA0(u32, u32), __wrap_func_0059E640(u32, u32, u32, u32), __wrap_func_001EFF10(u32, u32);
u32 func_005DE980(G16), func_005DDC30(G16), __wrap_func_005DE980(u32, u32), __wrap_func_005DDC30(u32, u32, u32);
/* the step's callees: the motions write a log of their own (their order against the rest is free inside a run) */
u32 __real_func_005D1490(u32) { abort(); } u32 func_005DF450(u32, u32, u32, u32, u32, u32) { abort(); } u32 func_00637C50(u32, u32) { abort(); } u32 func_005CF460(u32) { abort(); } u32 func_005E3A30(u32, u32) { abort(); }   /* 0x5D1490: test_setpose.sh */
u32 dc_sap_w, dc_px_on; void dc_px_moved(u32, u32, u32) {} void dc_px_tie(u32, const u32 *) {} int hk_motion_rest(u32, u32, int) { abort(); } u32 __real_func_005DF450(u32, u32, u32, u32, u32, u32) { abort(); } u32 __real_func_00549030(u32) { abort(); } u32 __real_func_005489D0(u32, u32) { abort(); }   /* bodies that stand still: test_still.sh */
static u32 mg[2][512]; static int mn_; static u32 hash_(u32 a) { a *= 2654435761u; return a ^ a >> 13; }
u32 func_005D46C0(u32 a, u32 b, u32 c, u32 d, u32 n, u32 o) { u32 v[] = {a, b, c, d, n, o, M32(a + 293) & 0xFFFFFF, M32(a + 16), M32(c)}; for (u32 x : v) if (mn_ < 512) mg[cur][mn_++] = x; return hash_(d) % 12; }
u32 func_005CABB0(u32 a, u32 l, u32 n) { L(20); L(a); L(M32(l)); L(n); return 0; }
u32 func_005C8470(u32 a, u32 b, u32 in, u32 is, u32 e, u32 n) { L(21); L(a); L(b); Lm(in, 10); Lm(in + 64, 2); L(is); L(e); L(n); L(mn_); return rnd() % 12; }
u32 func_00551A40(u32, u32) { return 0; }
u32 func_005B6DC0(u32) { L(22); return 0; }
u32 func_005EA590(u32 a) { L(23); L(a); return 0; }
u32 func_005DF060(u32 a) { L(24); L(a); L(M32(M32(a + 8) + 132)); L(M32(M32(a + 8) + 136)); return 0; }
u32 func_005F3800(u32 a) { L(25); L(a); return 0; }
u32 func_005EABE0(u32 w, u32 is) {   /* the island leaves the list: the last one takes its place */
    L(26); L(w); L(is); const u32 l = M32(LO + 0x100 + 0x28), n = M32(LO + 0x100 + 0x2C) - 1; if (rnd() % 2) return 0;
    for (u32 i = 0; i <= n; i++) if (M32(l + 4 * i) == is) { M32(l + 4 * i) = M32(l + 4 * n); M32(LO + 0x100 + 0x2C) = n; break; } return 0;
}
u32 func_005E34F0(u32 w, u32 is, u32 st) { L(27); L(w); L(is); L(st); L(mn_); return 0; }
u32 func_005E3170(u32 w, u32 st) { L(28); L(w); L(st); return 0; }
u32 func_005838C0(G16), __wrap_func_005838C0(u32, u32), func_00636540(G16), __wrap_func_00636540(u32, u32), func_00592E30(G16), __wrap_func_00592E30(u32, u32, u32, u32);
u32 func_00592A40(G16), func_005999E0(G16); void __wrap_func_00592A40(u32, u32, u32, f32), __wrap_func_005999E0(u32, u32, u32, f32);
u32 s_box(u32 o, u32 a, u32 b, f32 m) { L(44); L(o); L(a); L(b); u32 w; memcpy(&w, &m, 4); L(w); return 0; }
u32 func_00583840(G16), __wrap_func_00583840(u32, u32, u32);
u32 func_00583770(G16), __wrap_func_00583770(u32, u32, u32, u32);
u32 func_00549170(G16) { abort(); } u32 func_00549080(G16) { abort(); } u32 func_005495C0(G16) { abort(); } u32 func_005496A0(G16) { abort(); } u32 func_00549380(G16) { abort(); } u32 func_005497C0(G16) { abort(); }
u32 func_005483E0(u32 a, u32 n, u32 z) { L(29); L(a < 0x40000000 ? a : 0); L(M32(a)); L(n); L(z); return 0; }
u32 func_00636AB0(u32 a, u32 b, u32 c, u32 d, u32 e) { L(36); L(e); L(a); L(b); L(c); L(d); if (rnd() % 60 == 0) M32(M32(0x872F64) + 4) = 1; return 0; }
u32 func_006372C0(u32 a, u32 b, u32 c) { L(37); L(a); L(b); L(c); if (rnd() % 60 == 0) M32(M32(0x872F64) + 4) = 1; return 0; }
u32 func_005E36B0(u32 a, u32 b, u32 c) { L(38); L(a); L(b); L(c); return 0; }
u32 s_pair(u32 o, u32 p) { L(39); L(o); L(p); L(M32(p)); return 0; }
u32 s_lost(u32 o, u32 p) { L(40); L(o); L(p); L(M32(p)); return 0; }
u32 s_filt(u32 r, u32 f, u32 a, u32 b) { L(41); L(f); L(a); L(b); *(u8 *)PT(r) = rnd() % 3; return 0; }
u32 s_five(u32 o, u32 a, u32 b, u32 c, u32 d) { L(42); L(o); L(a); L(b); L(c); L(d); return 0; }
u32 s_four(u32 o, u32 a, u32 b, u32 c) { L(43); L(o); L(a); L(b); L(c); return 77; }
u32 s_bp(u32 o, u32 ids, u32 box, u32 n, u32 a, u32 b) { L(32); L(o); L(n); Lm(ids, n); Lm(box, 8 * n); Lm(a, 4); Lm(b, 4); M32(a + 4) = rnd() % 3; M32(b + 4) = rnd() % 3; if (rnd() % 4 == 0) M32(a) = LO + 0x3A00, M32(a + 8) = 99; if (rnd() % 4 == 0) M32(b) = LO + 0x3B00, M32(b + 8) = 77; for (u32 i = 0; i < 4; i++) M32(M32(a) + 4 * i) = LO + 0x2A00 + 0x60 * (rnd() % 8), M32(M32(b) + 4 * i) = LO + 0x2A00 + 0x60 * (rnd() % 8); return 0; }
u32 s_big(u32 o, u32 n) { L(33); L(o); L(n); const u32 p = LO + 0x3C00 + 0x100 * nbig++; return p; }
u32 s_free(u32 o, u32 p) { L(34); L(o); L(p); return 0; }
u32 s_mem(u32 r, u32 o, u32 n) { L(35); L(o); L(n); *(u8 *)PT(r) = rnd() % 3 ? 1 : 0; return 0; }
u32 __wrap_func_00631CE0(u32, u32, u32, u32), __wrap_func_00592350(u32, u32, u32);
u32 func_005D97D0(u32, u32, u32, u32, u32, u32, u32, u32, FF), func_005DAAB0(u32, u32, u32, u32, u32, u32, u32, u32, FF);
u32 __wrap_func_005D97D0(u32, u32), __wrap_func_005DAAB0(u32, u32);
u32 func_00631CE0(u32, u32, u32, u32, u32, u32, u32, u32, FF), func_00592350(u32, u32, u32, u32, u32, u32, u32, u32, FF);
u32 __wrap_func_0054A410(u32), __wrap_func_0054A4D0(u32), __wrap_func_0059AF10(u32, u32, u32, u32), __wrap_func_00595A50(u32, u32, u32, f32);
u32 __wrap_func_005826C0(u32, u32, u32, u32, u32);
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
u32 s_lis(u32 o, u32 e) { L(17); L(o); L(M32(e)); L(M32(e + 4)); L(*(u8 *)PT(e + 8)); return 1; }
u32 s_gone(u32 o, u32 e) { L(18); L(o); L(M32(e)); L(*(uint16_t *)PT(e + 6)); return 1; }
u32 s_tell(u32 o, u32 b) { L(19); L(o); L(b); return 1; }
u32 func_00630FE0(u32 vm, u32 q, u32 pc, u32 z) {   /* the walk: hits go to the array, which may grow */
    const u32 c = M32(vm + 0x30), a = M32(vm); L(14); L(pc); L(z); Lm(vm + 0x10, 3); Lm(vm + 0x20, 3); L(M32(vm + 0x34)); Lm(q, 3); Lm(q + 0x10, 3); Lm(q + 0x20, 6); Lm(c + 0x10, 5);
    L(M32(a + 4)); L(M32(a + 8)); M32(a + 4) = rnd() % 9; if (rnd() % 4 == 0) M32(a) = LO + 0x1F00, M32(a + 8) = 200; return rnd();
}
u32 func_00552AF0(u32 a, u32 p, u32 n, u32 t) { L(13); L(a); L(p); L(n); L(t); return 1; }
void *mips_resolve(u32 a) { switch (a) { case 0x1001: return (void *)s_near; case 0x1002: return (void *)s_add; case 0x100A: return (void *)s_lis; case 0x100B: return (void *)s_gone; case 0x1016: return (void *)s_box; case 0x1011: return (void *)s_pair; case 0x1012: return (void *)s_lost; case 0x1013: return (void *)s_filt; case 0x1014: return (void *)s_five; case 0x1015: return (void *)s_four; case 0x100D: return (void *)s_bp; case 0x100E: return (void *)s_big; case 0x100F: return (void *)s_free; case 0x1010: return (void *)s_mem; case 0x100C: return (void *)s_tell; } printf("resolve %#x\n", a); exit(1); }
void *mips_resolve_w(u32 a, u32, u32, u32) { return mips_resolve(a); }
}
static int load(const char *name) {   /* the binary's constants 0x760000-0x79FFFF */
    FILE *f = fopen(name, "rb"); static u8 e[0x40000]; if (!f || fread(e, 1, 0x1000, f) != 0x1000) return 1;
    const u32 ph = *(u32 *)(e + 28); const int n = *(uint16_t *)(e + 44); int got = 0;
    for (int i = 0; i < n; i++) {
        const u32 *p = (const u32 *)(e + ph + 32 * i); if (p[0] != 1 || p[2] > 0x760000 || p[2] + p[4] < 0x7A0000) continue;
        static u8 d[0x40000]; fseek(f, p[1] + (0x760000 - p[2]), SEEK_SET); if (fread(d, 1, sizeof d, f) == sizeof d) memcpy(PT(0x760000), d, sizeof d), got = 1;
        break;
    }
    fclose(f); return !got;
}
int main(int ac, char **av) {
    if (mmap(PT(LO), 0x4000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED
        || mmap(PT(0x870000), 0x3000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED
        || mmap(PT(0x8A4000), 0x1000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED
        || mmap(PT(0x760000), 0x40000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED) return 2;
    { static const u32 id[6] = {0, 1, 2, 0, 1, 2}; for (int j = 0; j < 6; j++) M32(0x8A47E0 + 4 * j) = id[j]; }
    if (ac < 2 || load(av[1])) { printf("test_cast: no binary\n"); return 2; }
    fesetround(FE_TOWARDZERO);
    const u32 A = LO + 0x100, B = LO + 0x140, IN = LO + 0x200, CO = LO + 0x300, ST = LO + 0x340, CFG = LO + 0x380, SA = LO + 0x400, SB = LO + 0x480,
              MA = LO + 0x500, MB = LO + 0x600, VT = LO + 0x700, MON = LO + 0x7C0, DI = LO + 0x800, OUT = LO + 0x2000, ME = LO + 0x2100, VX = LO + 0x2200, TR = LO + 0x3000;
    static u8 in0[0x4000], o[2][0x4000]; long bad[9] = {}; const int N = 180000;
    for (int it = 0; it < N; it++) {
        seed = (u32)it * 2654435761u | 1; for (int k = 0; k < 6; k++) rnd();
        const int k = (it % 6) ? 3 + it % 6 : 0;
        for (u32 a = LO; a < LO + (k == 4 || k == 6 || k >= 7 ? 0x4000 : 0x800); a += 4) MF(a) = u1();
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
        const u32 st = rnd() % 3 ? ST : 0, ix = rnd() % 64;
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
        if (k == 7) {   /* codes, a list */
            for (int j = 0; j < 4; j++) *(uint16_t *)PT(TR + 2 * j) = rnd() % 6;
            M32(LO + 0x40) = LO + 0x50; M32(LO + 0x50 + 0x74) = VX; M32(LO + 0x50 + 0x78) = rnd() % 8; for (int j = 0; j < 8; j++) M32(VX + 16 * j) = 100 + rnd() % 8;
        }
        if (k == 8) {   /* a world with 0-40 islands (some with constraints), an allocator, 0-4 bodies */
            const u32 wd = LO + 0x100, AL = LO + 0x60; M32(LO + 0x28) = wd; M32(wd + 0x28) = LO + 0x1100; const u32 n = rnd() % 41, con = rnd() % 3; M32(wd + 0x2C) = n;
            for (u32 i = 0; i < n; i++) { const u32 is = LO + 0x1200 + 0x60 * i; M32(LO + 0x1100 + 4 * i) = is; M32(is + 12) = con && rnd() % (con * 5) == 0; M32(is + 0x18) = wd; M32(is + 0x4C) = LO + 0x1000 + 4 * (rnd() % 8); M32(is + 0x50) = rnd() % 5; }
            M32(wd + 0x15C) = rnd() % 4 == 0; M32(wd + 0x144) = rnd() % 2; M32(wd + 0x84) = rnd() % 4 == 0; M32(wd + 0x88) = 1; M32(wd + 0x80) = rnd() % 2; *(u8 *)PT(wd + 0x8C) = rnd() % 2; M32(wd + 0x2B4) = rnd() % 9; *(u8 *)PT(wd + 0x2C7) = rnd(); *(u8 *)PT(wd + 0xC5) = rnd() % 4;
            M32(0x872F58) = AL; M32(AL) = VT; M32(AL + 12) = LO + 0x2400; M32(AL + 0x14) = LO + 0x2400 + (rnd() % 2 ? 0 : 0x40); M32(AL + 0x18) = LO + 0x2400 + 0x80 * (rnd() % 12); M32(wd + 0x2FC) = rnd() % 16;
            M32(wd + 0x54) = LO + 0x90; M32(LO + 0x90) = VT; M32(0x872F64) = LO + 0x98; M32(LO + 0x98) = VT; if (rnd() % 2) M32(wd + 0x70) = 0;
            M32(VT + 0x34) = 0x100D; M32(VT + 0x1C) = 0x100E; M32(VT + 0x20) = 0x100F; M32(VT + 0x68) = 0x1010;
            for (int j = 0; j < 8; j++) { const u32 e = LO + 0x2A00 + 0x60 * j; M32(LO + 0x1000 + 4 * j) = e; *(u8 *)PT(e + 4) = rnd() % 8; *(u8 *)PT(e + 5) = rnd(); *(u8 *)PT(e + 0xD8) = rnd() % 2 ? 7 : 3; }
            M32(LO + 0x9C) = 0; M32(wd + 0x6C) = LO + 0x2B00; M32(wd + 0x168) = rnd() % 2; M32(VT + 40) = 0x1014; M32(LO + 0x2C00 + 52) = LO + 0x90;
            *(u8 *)PT(LO + 0x20 + 36) = rnd() % 2; M32(LO + 0x20 + 48) = LO + 0x3100; M32(LO + 0x20 + 52) = rnd() % 4;
            for (int j = 0; j < 4; j++) { const u32 e = LO + 0x3100 + 112 * j; M32(e + 4) = LO + 0x2A00 + 0x60 * (rnd() % 4); M32(e + 8) = LO + 0x2A00 + 0x60 * (rnd() % 4); M32(e + 16) = LO + 0x90; }
            for (int j = 0; j < 64; j++) M32(LO + 0x3400 + 4 * j) = LO + 0x90;
            for (int j = 0; j < 4; j++) { M32(LO + 0x2F00 + 8 * j) = LO + 0x2A00 + 0x60 * (rnd() % 8); M32(LO + 0x2F04 + 8 * j) = LO + 0x2A00 + 0x60 * (rnd() % 8); }
            M32(wd + 0x58) = LO + 0x3400; if (it / 6 % 6 == 1) M32(wd + 0x70) = LO + 0x88;
            if (it / 6 % 6 == 4 || it / 6 % 6 == 1) { M32(VT + 12) = 0x1013; M32(VT + 16) = 0x1012; for (int j = 0; j < 64; j++) M32(LO + 0x3400 + 4 * j) = LO + 0x94; M32(LO + 0x94) = VT + 0x100; M32(VT + 0x10C) = 0x1011; M32(VT + 0x110) = 0x1012; }
            if (it / 6 % 6 == 5) { M32(VT + 28) = 0x1015; M32(VT + 36) = 0x1016; mg_ = (rnd() % 1000) * 0.0013f; for (int j = 0; j < 16; j++) { const f32 g = (f32)((int)(rnd() % 20001) - 10000) * 0.00071f; memcpy(PT(LO + 0x2C80 + 4 * j), &g, 4); } }
            for (int l = 0; l < 2; l++) { const u32 h = LO + 0x2D00 + 0x100 * l, pp = LO + 0x3600 + 0x100 * l, m = rnd() % 32; M32(h) = pp; M32(h + 4) = m; M32(h + 8) = (rnd() % 40) | 0x80000000u; const u32 md = 2 + rnd() % 9; for (u32 i = 0; i < 2 * m; i++) M32(pp + 4 * i) = rnd() % md; }
        }
        memcpy(in0, PT(LO), sizeof in0); u32 r[2] = {}; const u32 s2 = seed; int n[2];
        for (cur = 0; cur < 2; cur++) {
            memcpy(PT(LO), in0, sizeof in0); seed = s2; nl = 0; sp_ = 0; steps = 0; mn_ = nbig = 0;
            if (k == 0) cur ? __wrap_func_005826C0(A, B, IN, CO, st) : func_005826C0(A, B, IN, CO, st, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            else if (k == 6) {
                cur ? __wrap_func_005D97D0(OUT, LO + 0x20 + 8 * np) : func_005D97D0(OUT, LO + 0x20 + 8 * np, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                cur ? __wrap_func_005DAAB0(0, LO + 0xF0) : func_005DAAB0(0, LO + 0xF0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            }
            else if (k == 8) {
#define DO(a, x, ...) cur ? __wrap_func_##a x : func_##a(__VA_ARGS__)
#define Z8 0, 0, 0, 0, 0, 0, 0, 0
                const u32 S = LO + 0x20, ST = LO + 0x40, WD = LO + 0x100, P = LO + 0x2D00, Q = LO + 0x2E00;
                switch (it / 6 % 6) {
                case 0: DO(005DE980, (S, ST), S, ST, 0, 0, 0, 0, 0, 0, Z8); L(mn_); break;
                case 1: DO(005DDC30, (LO + 0x1000, np, WD), LO + 0x1000, np, WD, 0, 0, 0, 0, 0, Z8); break;
                case 2: DO(00636540, (S, ST), S, ST, 0, 0, 0, 0, 0, 0, Z8); break;
                case 3: DO(005838C0, (P, Q), P, Q, 0, 0, 0, 0, 0, 0, Z8);
                        for (u32 v : { P, Q }) for (u32 a = M32(v) + 8 * M32(v + 4); a < (M32(v) & ~0xFFu) + 0x100; a += 4) M32(a) = 0; break;   /* behind the ends: anything */
                case 4: DO(00583840, (LO + 0x3400, LO + 0x2F00, np), LO + 0x3400, LO + 0x2F00, np, 0, 0, 0, 0, 0, Z8);
                        DO(00583770, (LO + 0x3400, LO + 0x2F00, np, LO + 0x90), LO + 0x3400, LO + 0x2F00, np, LO + 0x90, 0, 0, 0, 0, Z8); break;
                case 5: L(DO(00592E30, (LO + 0x2C00, 5, 6, 7), LO + 0x2C00, 5, 6, 7, 0, 0, 0, 0, Z8));
                        if (cur) __wrap_func_00592A40(LO + 0x2C00, 5, 6, mg_), __wrap_func_005999E0(LO + 0x2C80, MA, OUT, mg_);
                        else {
                            /* the stand-in takes its margin as the port passes it: first float */
                            func_00592A40(LO + 0x2C00, 5, 6, 0, 0, 0, 0, 0, mg_, 0, 0, 0, 0, 0, 0, 0); func_005999E0(LO + 0x2C80, MA, OUT, 0, 0, 0, 0, 0, mg_, 0, 0, 0, 0, 0, 0, 0);
                        } break;
                }
            }
            else if (k == 7) {
#define BOTH(f, ...) (cur ? __wrap_func_##f(__VA_ARGS__) : func_##f(__VA_ARGS__))
                BOTH(0054F760, OUT, MA, MB); BOTH(0054F7E0, OUT + 0x10, MA, MB); BOTH(001F9C50, OUT + 0x60, MA, np);
                BOTH(0054EDA0, MA, OUT + 0x80); BOTH(0059E640, SA, TR, np, OUT + 0x140); L(BOTH(001EFF10, LO + 0x20, 100 + ix % 8) & 255);
            }
            else if (k == 5) {
                L(cur ? __wrap_func_00631CE0(OUT, SA, MA, LO + 0x20) : func_00631CE0(OUT, SA, MA, LO + 0x20, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0));
                L(cur ? __wrap_func_00592350(SB, MA, LO + 0x20) : func_00592350(SB, MA, LO + 0x20, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0));
            }
            else if (k == 4) {
                if (it % 2) cur ? __wrap_func_0054A410(LO + 0x20) : func_0054A410(LO + 0x20, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0); else cur ? __wrap_func_0054A4D0(LO + 0x20) : func_0054A4D0(LO + 0x20);
                cur ? __wrap_func_0059AF10(SA, TR, np, OUT) : func_0059AF10(SA, TR, np, OUT); cur ? __wrap_func_00595A50(SA, MA, ME, tol) : func_00595A50(SA, MA, ME, tol);
            }
            memcpy(o[cur], PT(LO), sizeof in0); n[cur] = nl;
        }
        if (k == 8) bad[8] += mn_ && memcmp(mg[0], mg[1], 4 * mn_);
        if (r[0] != r[1] || n[0] != n[1] || memcmp(lg[0], lg[1], 4 * n[0]) || memcmp(o[0], o[1], sizeof in0)) if (bad[k]++ < 3) {
            int j = 0; while (j < n[0] && lg[0][j] == lg[1][j]) j++;
            printf("MISMATCH %d case %d: log %d / %d words, first at %d: %08x %08x\n", it, k, n[0], n[1], j, lg[0][j], lg[1][j]);
        }
    }
    printf("test_cast: %d checks each (%ld later steps, %ld calls of the collectors), mismatches: cast %ld, small ones %ld, tree %ld, phantom %ld, transforms %ld, step %ld\n", N / 6, nstep, nhit, bad[0], bad[4], bad[5], bad[6], bad[7], bad[8]);
    return bad[0] || bad[4] || bad[5] || bad[6] || bad[7] || bad[8];
}
