/* harness of test_hkagents.sh: random calls of the contact dispatch functions to the translated originals and to the natives. Every callee is
 * a stand-in that logs what it is given (numbers and heap addresses as they are, what a stack address points to) and changes what the real
 * one may change; log, result and memory are compared. Both sides run on a stack below 4 GB. */
#include <fenv.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <ucontext.h>
#include <unistd.h>
#include <xmmintrin.h>
typedef uint32_t u32; typedef uint64_t u64; typedef float f32; typedef u32 A;
#define PT(a) ((void *)(uintptr_t)(a))
#define M32(a) (*(u32 *)(uintptr_t)(a))
#define M16(a) (*(uint16_t *)(uintptr_t)(a))
#define M8(a) (*(uint8_t *)(uintptr_t)(a))
#define MF(a) (*(f32 *)(uintptr_t)(a))
#define FF f32, f32, f32, f32, f32, f32, f32, f32
enum { H = 0x30000000, LEN = 0x20000, ENV = H + 0x100, INP = H + 0x200, BA = H + 0x300, BB = H + 0x320, SHA = H + 0x340, SHB = H + 0x380, MA = H + 0x400, MB = H + 0x500, DISP = H + 0x1000,
       RES = H + 0x5000, KEYS = H + 0x9000, LIST = H + 0x9800, ARR = H + 0x9900, MEM = H + 0xA000, KID = H + 0xA200, FIL = H + 0xA300, TOI = H + 0xA400, OLD = H + 0xA500, XF = H + 0xA600, ENT = H + 0xA700,
       BLK = H + 0xB000, FRAMES = H + 0x80000, STACK = H + 0x100000, GP = 0x872F58 };
static u64 rs = 0x9E3779B97F4A7C15ull; static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static f32 rf(f32 m) { const u32 r = rnd() % 64; return r == 0 ? 0.0f : r == 1 ? -0.0f : r == 2 ? m : ((int)(rnd() % 2000001) - 1000000) * 1e-6f * m; }
static u32 lg[1 << 16], nl, nblk; static u64 as; static u32 ans(void) { as = as * 6364136223846793005ull + 1442695040888963407ull; return (u32)(as >> 33); }
static void put(u32 v) { if (nl < (1 << 16)) lg[nl++] = v; }
static bool local(u32 a) { return a >= FRAMES && a < H + 0x200000; }
static void body(u32 b) { put(0xB0D1); if (!local(b)) { put(b); return; } put(M32(b)); put(M32(b + 4)); const u32 m = M32(b + 8); if (!local(m)) put(m); else for (int i = 0; i < 16; i++) put(M32(m + 4 * i)); if (local(m)) put(local(M32(b + 12)) ? 1 : M32(b + 12)); }
static void input(u32 i, bool sep, bool mv) { body(M32(i)); body(M32(i + 4)); put(M32(i + 8)); put(M32(i + 12)); for (int k = 4; k < 20; k++) put(M32(i + 4 * k)); if (sep) put(M32(i + 0x50)); if (mv) for (int k = 0; k < 4; k++) put(M32(i + 0x60 + 4 * k)); }
static void ent(u32 e) { put(e); for (u32 i = 0; i < 16; i++) put(M32(e + 4 * i)); }
static bool orig_side;
extern "C" {
u32 dc_mips_argsp; u64 dc_mips_qarg[2]; f32 dc_vu0_vf[32][4], dc_vu0_acc[4], dc_vu0_q, dc_vu0_i, dc_vu0_sink[4]; u32 dc_vu0_vi[32];
unsigned char *h_frame(unsigned n) { static unsigned at; at = (at + n + 31) & ~15u; if (at + n > 0x40000) at = 0; unsigned char *p = (unsigned char *)PT(FRAMES + at); at += n; memset(p, 0x77, n); return p; }
#define ORIG(n) u32 orig_##n(u32, u32, u32, u32, u32, u32, u32, u32, FF)
ORIG(005F4ED0); ORIG(005924C0); ORIG(005FFB40); ORIG(005FC650); ORIG(00620D10);
u32 func_005F4ED0(u32, u32, u32, u32, u32, u32, u32, u32), func_005924C0(u32, u32, u32, u32); void func_00620D10(u32, u32, u32, u32), func_005FFB40(u32, u32, u32), func_005FC650(u32, u32, u32, u32, u32, u32);
u32 func_0055D760(A k, A n) { put(1); put(k); put(n); return 0; }
u32 func_00631CE0(A q, A c, A b, A o) { put(2); for (int i = 4; i < 11; i++) put(M32(c + 4 * i)); for (int i = 0; i < 8; i++) put(M32(b + 4 * i)); for (int i = 0; i < 3; i++) put(M32(o + 4 * i)); M32(q) = o; M32(o + 4) = ans() % 50; if (ans() % 4 == 0) { M32(o) = H + 0x77; M32(o + 8) = 0x40000000 | 200; } return 0; }
u32 func_00552AF0(A m, A p, A n, A k) { put(3); put(m); put(p); put(n); put(k); return 0; }
u32 func_00552420(A m, A k) { put(4); put(m); put(k); return BLK + 0x1200 + 0x200 * nblk++; }
u32 func_00552630(A m, A k, A b) { put(5); put(m); put(k); put(b); return 0; }
u32 func_005483E0(A l, A n, A k) { put(6); put(l); put(n); put(k); M32(l + 8) = (M32(l + 8) & 0xC0000000u) | n; return 0; }
u32 func_005FB340(A i, A k, A r) { put(7); input(i, false, true); put(k); put(r); return 0; }
u32 func_0054D000(A o, A i) { for (int k = 0; k < 16; k++) MF(o + 4 * k) = MF(i + 4 * k) * 0.5f + 1; return 0; }
u32 func_0054D210(A o, A a, A b) { for (int k = 0; k < 16; k++) MF(o + 4 * k) = MF(a + 4 * k) - 2 * MF(b + 4 * k); return 0; }
u32 func_0054DD50(A i, A o, f32 t) { for (int k = 0; k < 16; k++) MF(o + 4 * k) = MF(i + 4 * k) * t; return 0; }
u32 func_0061C050(A a, A b, A m, A pa, A pb, A d, A n, A pl, f32 e) {
    u32 u; memcpy(&u, &e, 4); put(8); put(a); put(b); put(m); put(pa); put(pb); put(n); put(u); for (u32 i = 0; i < 4 * n; i++) put(M32(d + 4 * i));
    for (int i = 0; i < 4; i++) { MF(pl + 4 * i) = (int)(ans() % 200) * 0.01f; M32(pa + 16 * i + 12) = ans() % 3; M32(pb + 16 * i + 12) = ans() % 3; }
    for (int i = 4; i < 9; i++) MF(pl + 4 * i) = 7.5f;   /* the result record has nine floats */
    for (u32 i = 0; i < 4 * n; i++) put(M32(d + 4 * i));
    return ans() % 4 == 0;
}
u32 func_00621450(A s) { put(9); put(s); M32(s) = 1 + ans() % 3; M32(s + 4) = 1 + ans() % 3; return 0; }
u32 func_00634760(A a, A da, A b, A db, A o) { put(10); put(a); put(b); put(o); for (int i = 0; i < 4; i++) { put(M32(da + 4 * i)); put(M32(db + 4 * i)); } return 0; }
void func_005FC5D0(u32 i, u32 o) { M32(o) = M32(i + 4); M32(o + 4) = M32(i); M32(o + 8) = M32(i + 8); M32(o + 0x54) = M32(i + 0x54); M32(o + 12) = M32(i + 12); for (int k = 0; k < 3; k++) MF(o + 0x60 + 4 * k) = -MF(i + 0x60 + 4 * k); MF(o + 0x6C) = MF(i + 0x6C); func_0054D000(o + 0x10, i + 0x10); }
void func_005FC4E0(u32 i, u32 s, u32 o) {
    const u32 a = M32(i), b = M32(i + 4); const f32 t = MF(M32(i + 8) + 0x50); func_0054DD50(M32(a + 8) + 0x40, s + 0x20, t); func_0054DD50(M32(b + 8) + 0x40, s + 0x60, t); M32(o) = s; M32(o + 4) = s + 0x10; M32(o + 12) = M32(i + 12); M32(o + 8) = M32(i + 8);
    M32(s) = M32(a); M32(s + 4) = M32(a + 4); M32(s + 12) = a; M32(s + 8) = s + 0x20; M32(s + 0x10) = M32(b); M32(s + 0x14) = M32(b + 4); M32(s + 0x1C) = b; M32(s + 0x18) = s + 0x60; func_0054D210(o + 0x10, s + 0x20, s + 0x60);
}
}
/* computed targets by address */
static u32 v_box(A s, A x, A o, f32 t) { u32 u; memcpy(&u, &t, 4); put(20); put(s); put(x); put(u); for (int i = 0; i < 4; i++) { MF(o + 4 * i) = (int)(ans() % 200 - 150) * 0.02f; MF(o + 16 + 4 * i) = (int)(ans() % 200 - 50) * 0.02f; } return 0; }
static u32 v_keys(A s, A b, A k, A n) { put(21); put(s); for (int i = 0; i < 8; i++) put(M32(b + 4 * i)); put(k); put(n); return ans() % (n + 3); }
static u32 v_more(A h, A e, A a, A b, A s, A x, A k, A n) { put(22); put(h); put(e); put(a); put(b); put(s); for (int i = 0; i < 8; i++) put(M32(x + 4 * i)); put(k); put(n); return ans() % (n + 3); }
static u32 v_old(A o, A a, A b, A e, A r) { put(23); put(o); body(a); body(b); put(e); put(r); return 0; }
static u32 v_child(A k, A key, A buf) { put(24); put(k); put(key); M32(buf) = key; return SHB + 0x20 * (key % 3); }
static u32 v_pend(A k) { put(25); put(k); return ans() & 1; }
static u32 v_filter(A o, A f, A e, A a, A b, A k, A key) { put(26); put(f); put(e); put(a); put(b); put(k); put(key); M8(o) = ans() % 4 != 0; return o; }
static u32 size_at(u32 b) { return b + 16 * (ans() % 4); }
static void contacts(u32 r) {
    u32 n = ans() % 3, c = M32(r); for (; n--; c += 0x30) for (int i = 0; i < 12; i++) MF(c + 4 * i) = (int)(ans() % 2001 - 1000) * 1e-3f;
    if (c < r + 0x2F00) M32(r) = c;
    if (ans() % 3 == 0) { MF(r + 0x3030) = (int)(ans() % 100) * 0.01f; for (int i = 0; i < 4; i++) MF(r + 0x3020 + 4 * i) = ans() % 7; for (int i = 0; i < 4; i++) M16(r + 0x3038 + 2 * i) = ans(); M8(r + 0x3040) = 1 + ans() % 2; M8(r + 0x3041) = 1 + ans() % 2; M8(r + 0x3042) = ans(); }
    const u32 p = M32(r + 0x3080); if (p && ans() % 3 == 0) M32(p) += 16;
}
static u32 a_create(A i, A e, A b) { put(30); input(i, false, true); ent(e); put(b); for (u32 k = 0; k < 16; k++) M32(b + 4 * k) = ans(); return size_at(b); }
static u32 a_remove(A e, A b, A m, A x, A d) { put(31); ent(e); put(b); put(m); put(x); put(d); return 0; }
static int which_;
/* 0x5FC650 leaves an old register in this one's fifth argument, 0x5FFB40 gives the dispatcher; the native always the dispatcher */
static u32 a_keep(A e, A b, A m, A x, A d) { put(32); ent(e); put(b); put(m); put(x); if (which_ != 3) put(d); return size_at(b); }
static u32 a_normal(A i, A e, A b, A n) { put(33); input(i, false, false); ent(e); put(b); put(n); for (int k = 0; k < 4; k++) MF(n + 4 * k) = (int)(ans() % 200 - 60) * 0.01f; return 0; }
static u32 a_collide(A i, A e, A b, A n, A r) { put(34); input(i, n != 0, true); ent(e); put(b); put(n); put(r); contacts(r); if (n) MF(n + 12) = (int)(ans() % 200) * 0.01f; return size_at(b); }
struct memo { u32 k; void *f; };
extern "C" {
memo dc_rmemo[1024];
void *mips_resolve(u32 a) {
    static void *const F[] = {0, (void *)v_box, (void *)v_keys, (void *)v_more, (void *)v_old, (void *)v_child, (void *)v_pend, (void *)v_filter, (void *)a_create, (void *)a_remove, (void *)a_keep, (void *)a_normal, (void *)a_collide};
    if (a < 0x1010 || a > 0x10C0 || a & 15) { printf("test_hkagents: jump to %x (%s)\n", a, orig_side ? "original" : "native"); fflush(stdout); _exit(3); }
    return F[(a - 0x1000) >> 4];
}
void *mips_resolve_w(u32 a, u32, u32, u32) { return mips_resolve(a); }
}
#define VF(n) (0x1000 + 16 * (n))
static void fill(u32 a, int n, f32 m) { for (int i = 0; i < n; i++) MF(a + 4 * i) = rf(m); }
static void entry(u32 &at, u32 key) {   /* a list entry as the game keeps them */
    const u32 k = rnd() % 7, n = k < 2 ? 1 : k < 4 ? 1 + rnd() % 4 : k < 6 ? 2 + rnd() % 4 : 2, e = at, r = rnd() % 4; at += 16 * n;
    for (u32 i = 0; i < 4 * n; i++) M32(e + 4 * i) = rnd() % 5 ? 0x3E000000 + rnd() % 0x1000000 : 0;
    if (k > 3 && k < 6) { fill(e + 16, 3, 0.4f); MF(e + 0x1C) = rf(0.6f); }
    M8(e) = k; M8(e + 1) = rnd() % 4; M8(e + 2) = rnd() % 2; M8(e + 3) = 16 * n; M32(e + 4) = -1; M32(e + 8) = key; if (k == 6) M32(e + 16) = OLD;
    MF(e + 12) = r == 0 ? -1.0f : r == 1 ? MF(ENV + 0x50) : r == 2 ? MF(ENV + 0x54) : rf(1);
}
static void setup(int which) {
    memset(PT(H), 0, LEN); fill(ENV, 32, 1); M32(ENV) = DISP; MF(ENV + 4) = rnd() % 3 ? 0.1f : rf(0.3f); M32(ENV + 8) = FIL; M32(ENV + 0x10) = rnd() % 2; MF(ENV + 0x50) = rf(1); MF(ENV + 0x54) = rnd() % 4 ? MF(ENV + 0x50) + 0.02f : rf(1);
    M32(ENV + 0x60) = TOI; M32(TOI + 0x10) = rnd() % 3 ? 1 : 0; MF(TOI + 0x14) = rf(1);
    fill(MA, 64, 1); fill(MB, 64, 1); M32(BA) = SHA; M32(BA + 4) = 0x111; M32(BA + 8) = MA; M32(BB) = SHB; M32(BB + 4) = 0x222; M32(BB + 8) = MB;
    M32(SHA) = H + 0x600; M32(SHA + 12) = rnd() % 4; for (int i = 0; i < 3; i++) { M32(SHB + 32 * i) = H + 0x600; M32(SHB + 32 * i + 12) = rnd() % 4; }
    M32(H + 0x600 + 0x24) = VF(1); M32(H + 0x600 + 0x34) = VF(2); M32(FIL) = H + 0x680; M32(H + 0x680 + 0x10) = VF(3); M32(H + 0x680 + 8) = VF(7);
    M32(OLD) = H + 0x6C0; M32(H + 0x6C0 + 0x20) = VF(4); M32(KID) = H + 0x700; M32(H + 0x700 + 0x1C) = VF(5); M32(H + 0x700 + 0x24) = VF(6);
    for (int i = 0; i < 0x800; i++) M8(DISP + 0xEB0 + i) = rnd() % 4;
    for (int t = 0; t < 4; t++) { const u32 d = DISP + 56 * t; M32(d + 0x16B0) = VF(8); M32(d + 0x16B4) = VF(9); M32(d + 0x16B8) = VF(10); M32(d + 0x16D8) = VF(11); M32(d + 0x16DC) = VF(12); M32(d + 0x16E4) = t & 2; }
    M32(INP) = BA; M32(INP + 4) = BB; M32(INP + 8) = ENV; M32(INP + 12) = 0x333; fill(INP + 16, 20, 1); fill(INP + 0x60, 4, 0.5f); fill(XF, 16, 1);
    M32(RES) = RES + 16; M32(RES + 4) = 0x444; MF(RES + 0x3030) = 0.5f; for (int i = 0; i < 4; i++) { MF(RES + 0x3020 + 4 * i) = i; M16(RES + 0x3038 + 2 * i) = rnd(); }
    M8(RES + 0x3040) = 1; M8(RES + 0x3041) = 2; M8(RES + 0x3042) = rnd(); M32(RES + 0x3080) = rnd() % 4 ? 0 : H + 0x9A00; M32(H + 0x9A00) = H + 0x9A00;
    M32(GP) = MEM; M32(MEM + 0x20) = rnd() % 6; const int spare = rnd() % 5; M32(MEM + 0x88) = spare; for (int i = 0; i < spare; i++) { const u32 b = BLK + 0x200 * i; M32(b) = M32(MEM + 0x84); M32(MEM + 0x84) = b; }
    if (which == 3) {
        u32 key = 0, keys[160]; int nk = 0; const int blocks = 1 + rnd() % 4; M32(LIST) = ARR; M32(LIST + 4) = blocks; M32(LIST + 8) = 0x80000000u | (blocks + rnd() % 2);
        for (int b = 0; b < blocks; b++) {
            const u32 at0 = BLK + 0xA00 + 0x200 * b; u32 at = at0 + 16; M32(ARR + 4 * b) = at0; int n = rnd() % 7; if (b + 1 < blocks && !n) n = 1;
            for (int i = 0; i < n; i++) { key += 1 + rnd() % 3; entry(at, key); if (rnd() % 5) keys[nk++] = key; if (rnd() % 4 == 0) keys[nk++] = ++key; }
            if (b + 1 == blocks) { M8(at) = 0; M8(at + 3) = 16; M32(at + 4) = -1; M32(at + 8) = -1; at += 16; }
            M32(at0) = at - at0 - 16;
        }
        for (int i = rnd() % 12; i--;) keys[nk++] = key += 1 + rnd() % 2;
        for (int i = 0; i < nk; i++) M32(KEYS + 4 * i) = keys[i];
        for (int i = nk; i < nk + 4; i++) M32(KEYS + 4 * i) = -1;
    }
    if (which == 2) { u32 at = ENT; entry(at, 5); M32(ENT + 0x10) = BA; M32(ENT + 0x14) = BB; M32(ENT + 8) = 0x555; if (M8(ENT) == 6) M32(ENT + 0x20) = OLD; else fill(ENT + 0x20, 4, 0.5f); M32(ENT + 0x18) = rnd() % 2 ? M32(ENV + 0x50) : rnd() % 2 ? M32(ENV + 0x54) : 0x3F000000; }
    if (which == 1) { fill(SHA + 0x20, 4, 100); MF(SHA + 0x2C) = 1 + rnd() % 1000; M32(SHA + 0x14) = rnd(); M32(SHA + 0x18) = rnd(); fill(XF, 8, 200); }
    if (which == 4) { fill(BLK, 80, 1); const u32 k = rnd() % 4, na = 1 + rnd() % 4; M32(BLK) = na; M32(BLK + 4) = na == 4 ? 1 : 1 + rnd() % (4 - na + (na == 2)); M32(BLK + 20) = k; }
    if (which == 0) for (int i = 0; i < 4; i++) { MF(H + 0x800 + 4 * i) = -fabsf(rf(3)); MF(H + 0x810 + 4 * i) = fabsf(rf(4)); }
}
static u32 keep_, most_, keys_, result;
#define Z 0, 0, 0, 0, 0, 0, 0, 0
static void call(void) {
    fesetround(FE_TOWARDZERO); result = 0;
    if (orig_side) switch (which_) {
    case 0: result = orig_005F4ED0(BA, BB, XF, INP + 0x60, ENV, keep_, KEYS, most_, Z); break;
    case 1: result = orig_005924C0(SHA, XF, KEYS, most_, 0, 0, 0, 0, Z); break;
    case 2: orig_005FFB40(ENT, ENV, RES, 0, 0, 0, 0, 0, Z); break;
    case 4: orig_00620D10(BLK, SHA, SHB, XF, 0, 0, 0, 0, Z); break;
    default: orig_005FC650(LIST, 0, INP, KID, keys_, RES, 0, 0, Z);
    } else switch (which_) {
    case 0: result = func_005F4ED0(BA, BB, XF, INP + 0x60, ENV, keep_, KEYS, most_); break;
    case 1: result = func_005924C0(SHA, XF, KEYS, most_); break;
    case 2: func_005FFB40(ENT, ENV, RES); break;
    case 4: func_00620D10(BLK, SHA, SHB, XF); break;
    default: func_005FC650(LIST, 0, INP, KID, keys_, RES);
    }
    fesetround(FE_TONEAREST);
}
static void run(void) { static ucontext_t c, m; getcontext(&c); c.uc_stack.ss_sp = PT(STACK); c.uc_stack.ss_size = 0x80000; c.uc_link = &m; makecontext(&c, call, 0); swapcontext(&m, &c); }
int main(int, char **v) {
    mmap(PT(H), 0x200000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0); mmap(PT(0xd0000), 0x7a3000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0);
    { FILE *f = fopen(v[1], "rb"); static unsigned char b[52]; fread(b, 1, 52, f); u32 p[8]; fseek(f, *(u32 *)(b + 28), 0); fread(p, 4, 8, f); fseek(f, p[1], 0); if (fread(PT(p[2]), 1, p[4], f) != p[4]) return 2; fclose(f); }
    M32(0x872F68) = H + 0xA680;   /* the profiling stream: full */
    static unsigned char m0[LEN], m1[LEN]; static u32 l1[1 << 16]; long bad = 0, n = atol(v[2]), did[5] = {0}, kinds[64] = {0}; const char *nm[] = {"5F4ED0", "5924C0", "5FFB40", "5FC650", "620D10"};
    for (long it = 0; it < n; it++) {
        which_ = it % 6 < 5 ? it % 6 : 3; setup(which_); keep_ = rnd() % 2 ? H + 0x800 : 0; most_ = 1 + rnd() % 40; keys_ = rnd() % 8 ? KEYS : 0; const u64 a0 = rnd() | 1; _mm_setcsr((_mm_getcsr() & ~0x8040u) | (it & 8 ? 0x8040 : 0));
        memcpy(m0, PT(H), LEN); orig_side = true; nl = 0; as = a0; nblk = 0; run(); const u32 n1 = nl, r1 = result; memcpy(l1, lg, 4 * (size_t)nl); memcpy(m1, PT(H), LEN);
        memcpy(PT(H), m0, LEN); orig_side = false; nl = 0; as = a0; nblk = 0; run(); did[which_]++;
        for (u32 i = 0; i < n1; i++) if (l1[i] < 64) kinds[l1[i]]++;
        if (r1 != result || n1 != nl || memcmp(l1, lg, 4 * (size_t)nl) || memcmp(m1, PT(H), LEN)) {
            u32 i = 0, k = 0; while (i < nl && i < n1 && l1[i] == lg[i]) i++;
            while (k < LEN && m1[k] == M8(H + k)) k++;
            if (bad++ < 6) printf("test_hkagents: %s call %ld: result %x / original %x, log %u / %u words, first other word %u (%x / %x), memory +%x\n", nm[which_], it, result, r1, nl, n1, i, lg[i], l1[i], k);
        }
    }
    printf("test_hkagents: %ld calls (%ld %ld %ld %ld %ld), %ld differ; small words logged (1-10, 20-26, 30-34: callees)", n, did[0], did[1], did[2], did[3], did[4], bad); for (int i = 1; i < 40; i++) if (kinds[i]) printf(" %d:%ld", i, kinds[i]);
    puts(""); fflush(stdout); return bad ? 1 : 0;
}
