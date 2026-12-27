/* harness of test_hkmanifold.sh: random calls of the contact manifold functions to the translated originals and to the natives. Callees outside
 * the group are stand-ins that log what they are given and change what the real ones may change; log, result and memory are compared. */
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
enum { H = 0x30000000, LEN = 0x2000, CTX = H + 0x100, BA = H + 0x200, BB = H + 0x300, SA = H + 0x400, SB = H + 0x440, MA = H + 0x500, MB = H + 0x580, ENV = H + 0x600, SET = H + 0x700, DISP = H + 0x780, VT = H + 0x800,
       CACHE = H + 0x900, HEAD = H + 0xA00, PLANE = H + 0xA40, RES0 = H + 0x4000, POT = H + 0xB00, AGENT = H + 0xC00, OUTP = H + 0xC40, QRY = H + 0xC80, MEM = H + 0xD00, PTS = H + 0x1000, FRAMES = H + 0x80000, STACK = H + 0x100000 };
static u64 rs = 0x9E3779B97F4A7C15ull; static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static f32 rf(f32 m) { const u32 r = rnd() % 64; return r == 0 ? 0.0f : r == 1 ? -0.0f : r == 2 ? m : ((int)(rnd() % 2000001) - 1000000) * 1e-6f * m; }
static u32 lg[4096], nl, kinds[32]; static u64 as; static u32 ans(void) { as = as * 6364136223846793005ull + 1442695040888963407ull; return (u32)(as >> 33); }
static f32 af(f32 m) { return ((int)(ans() % 2001) - 1000) * 1e-3f * m; }
static void put(u32 v) { if (nl < 4096) lg[nl++] = v; }
static void puts4(u32 a, int n) { while (n--) { put(M32(a)); a += 4; } }
static bool orig_side;
extern "C" {
u32 dc_mips_argsp; u64 dc_mips_qarg[2]; f32 dc_vu0_vf[32][4], dc_vu0_acc[4], dc_vu0_q, dc_vu0_i, dc_vu0_sink[4]; u32 dc_vu0_vi[32];
unsigned char *h_frame(unsigned n) { static unsigned at; at = (at + n + 31) & ~15u; if (at + n > 0x40000) at = 0; unsigned char *p = (unsigned char *)PT(FRAMES + at); at += n; memset(p, 0x77, n); return p; }
#define ORIG(n) u32 orig_##n(u32, u32, u32, u32, u32, u32, u32, u32, FF)
ORIG(0061C050); ORIG(006209F0); ORIG(00601490); ORIG(00615610);
u32 func_0061C050(u32, u32, u32, u32, u32, u32, u32, u32, f32), func_006209F0(u32, u32, u32, u32), func_00601490(u32, u32, u32, u32, u32); void func_00615610(u32, u32, u32, u32, u32, u32, u32);
u32 func_0061BD00(A q, A p) { kinds[1]++; put(1); puts4(q, 28); put(p); return ans() % 5; }
u32 func_0061CB70(A a, A b, A c, A d, A e, A f) { kinds[2]++; put(2); put(a); put(b); put(c); put(d); put(e); put(f); return 0x77; }
u32 func_0061EFE0(A l, A a, A b, A t, A o) {
    kinds[3]++; put(3); puts4(l, 6); puts4(l + 0x20, 4 * M32(l)); puts4(l + 0xE0, 4 * M32(l + 4)); put(a); put(b); put(t); put(o - l);
    if (ans() % 3 == 0) { M32(l + 20) = 1; M32(l) = 1 + ans() % 3; M32(l + 4) = 1 + ans() % (4 - M32(l)); for (int i = 0; i < 4; i++) { M32(l + 0x2C + 16 * i) = 0x3F000000 + ans() % 5; M32(l + 0xEC + 16 * i) = 0x3F000000 + ans() % 5; } }
    for (int i = 0; i < 16; i++) { MF(l + 0xA0 + 4 * i) = af(3); if (i % 4 < 3) { MF(l + 0x20 + 4 * i) = af(3); MF(l + 0xE0 + 4 * i) = af(3); } } for (int i = 0; i < 4; i++) { MF(l + 0x130 + 4 * i) = af(3); MF(o + 4 * i) = af(1); } return 0; }
u32 func_006169B0(A a, A b, A c, A d, f32 x, f32 y, f32 z) { kinds[4]++; put(4); put(a); put(b); put(c); put(d); u32 u; memcpy(&u, &x, 4); put(u); memcpy(&u, &y, 4); put(u); memcpy(&u, &z, 4); put(u); return 0; }
u32 func_0061A670(A m, A x, A d) { kinds[5]++; put(5); put(m); put(x); put(d); M8(m + 2) = 0; return 0; }
u32 func_00618610(A m, A g, A k, A r, A d) { kinds[6]++; put(6); put(m); put(k); put(r); put(d); puts4(g, 4 * (M8(m) + M8(m + 1))); puts4(g + 0x100, 8); M32(r) += 48 * (ans() % 3); if (ans() % 4 == 0 && M8(m + 2)) M8(m + 2)--; return 0; }
u32 func_00618550(A m, A i) { kinds[7]++; put(7); put(m); put(i); if (M8(m + 2)) M8(m + 2)--; return 0; }
u32 func_00619B60(A m, A a, A b, A e, A r, A c, A t, A f) { kinds[8]++; put(8); put(m); put(a); put(b); put(e); put(r); put(c); put(t); put(f); put(M32(dc_mips_argsp)); put(M32(dc_mips_argsp + 8)); puts4(t, 8); M32(t + 0x20) = ans() % 3 ? 0xFFFF : ans() % 100; return ans() % 2 ? 4 : ans() % 7; }
}
static u32 v_corners(A s, A c, A n, A o) { kinds[9]++; put(9); put(s); put(c); put(n); for (u32 i = 0; i < n; i++) { put(M16(c + 2 * i)); for (int k = 0; k < 3; k++) MF(o + 16 * i + 4 * k) = af(5); M32(o + 16 * i + 12) = 0x3F000000 + M16(c + 2 * i); } return 0; }
/* slot 0x40 (triangle: 0x59E800): the eighth argument is the plane, read and written (the normal is turned at an edge) */
static u32 v_turn(A s, A c, A n, A p, A mb, A sa, A ma, A pl) { kinds[10]++; put(10); put(s); put(c); put(n); puts4(p, 4); put(mb); put(sa); put(ma); puts4(pl, 4);
    MF(p + 4) = af(1); if (ans() % 2) for (int i = 0; i < 4; i++) MF(pl + 4 * i) = af(1); return ans() % 3; }
static u32 v_room(A d, A n) { kinds[11]++; put(11); put(d); put(n); return ans() % 2; }
static u32 v_id(A d, A a, A b, A e, A r, A c, A t) { kinds[12]++; put(12); put(d); put(a); put(b); put(e); put(r); put(c); put(t); return ans() % 4 ? 0xABC0000 + ans() % 1000 : 0xFFFF; }
struct memo { u32 k; void *f; };
extern "C" {
memo dc_rmemo[1024];
void *mips_resolve(u32 a) { static void *const F[] = {(void *)v_corners, (void *)v_turn, (void *)v_room, (void *)v_id}; if (a < 0x1000 || a > 0x1030 || a & 15) { printf("test_hkmanifold: jump to %x\n", a); fflush(stdout); _exit(3); } return F[(a - 0x1000) >> 4]; }
void *mips_resolve_w(u32 a, u32, u32, u32) { return mips_resolve(a); }
void mips_trap_insn(void) { puts("trap"); _exit(4); }
}
static u32 man_, head_, agent_; static int which_; static u32 result;
static void setup(void) {
    for (int i = 0; i < LEN / 4; i++) MF(H + 4 * i) = rf(2);
    M32(CTX) = BA; M32(CTX + 4) = BB; M32(CTX + 8) = ENV; M32(CTX + 12) = DISP; MF(CTX + 0x50) = fabsf(rf(1)); M32(BA) = SA; M32(BB) = SB; M32(BA + 8) = MA; M32(BB + 8) = MB;
    M32(BA + 12) = rnd() % 3 ? 0 : BA + 0x60; M32(BA + 0x6C) = rnd() % 2 ? 0 : BA + 0x90; M32(BA + 0x9C) = 0; M32(BB + 12) = rnd() % 3 ? 0 : BB + 0x60; M32(BB + 0x6C) = 0;
    M32(SA) = M32(SB) = M32(DISP) = VT; M32(VT + 0x3C) = 0x1000; M32(VT + 0x40) = 0x1010; M32(VT + 0x18) = 0x1020; M32(VT + 0x14) = 0x1030; M32(SB + 12) = rnd() % 2 ? 5 : 3; M32(SA + 12) = 3; MF(SA + 0x10) = fabsf(rf(0.2f)); MF(SB + 0x10) = fabsf(rf(0.2f));
    M32(ENV + 0x60) = SET; M8(ENV + 0x68) = rnd() % 2; M32(SET + 0x10) = rnd() % 3 == 0; if (rnd() % 2) MF(SET + 12) = -1; if (rnd() % 2) MF(SET + 4) = MF(SET + 8) = 3;
    const u32 res = RES0; M32(res) = H + 0x1800 + 48 * (rnd() % 3); M32(res + 4) = 0x444; M32(res + 0x3080) = rnd() % 3 ? POT : 0; M32(POT) = POT + 0x20; M32(POT + 4) = POT + 0x80; if (rnd() % 8 == 0) M32(POT) = POT + 0x20 + 12 * (rnd() % 8);
    man_ = which_ == 2 || rnd() % 2 ? CACHE + 12 : CACHE + 0x80; head_ = rnd() % 4 ? HEAD : 0; if (which_ == 3 && !head_) head_ = HEAD; agent_ = which_ == 3 && rnd() % 3 == 0 ? 0 : AGENT;
    const u32 m = man_, n = rnd() % 5, most = rnd() % 4 ? 5 : 8, na = 1 + rnd() % most, nb = 1 + rnd() % most; M8(m) = na; M8(m + 1) = nb; M8(m + 2) = n; M8(m + 3) = 0;
    for (u32 i = 0; i < na + nb; i++) M16(m + 4 + 8 * n + 2 * i) = rnd() % 5;
    for (u32 i = 0; i < n; i++) { const u32 e = m + 4 + 8 * i, x = 1 + rnd() % 3, y = 1 + rnd() % (4 - x); M8(e) = x; M8(e + 1) = y; M16(e + 2) = rnd(); for (u32 k = 0; k < 4; k++) M8(e + 4 + k) = 8 * 2 * (k < x ? rnd() % na : na + rnd() % nb) + rnd() % 8; }
    const u32 c = CACHE, x = 1 + rnd() % 3, y = 1 + rnd() % (4 - x); M8(c + 8) = x; M8(c + 9) = y; M8(c + 10) = rnd(); M8(c + 11) = rnd(); for (int i = 0; i < 4; i++) M16(c + 2 * i) = rnd() % 5;
    if (n && rnd() % 3) { const u32 e = m + 4 + 8 * (rnd() % n); M8(c + 8) = M8(e); M8(c + 9) = M8(e + 1); for (int i = 0; i < 4; i++) M16(c + 2 * i) = M16(m + 4 + 8 * n + (M8(e + 4 + i) >> 3)); }
    M32(QRY) = CTX + 0x10; M32(QRY + 4) = MA; M32(QRY + 8) = SA; M32(QRY + 12) = SB; M32(0x872F68) = MEM; M32(MEM + 4) = M32(MEM + 12) = 0;
}
#define Z 0, 0, 0, 0, 0, 0, 0, 0
static void call(void) {
    fesetround(FE_TOWARDZERO); result = 0; const u32 c = CACHE; const f32 e = MF(PTS);
    if (orig_side) switch (which_) {
    case 0: result = orig_0061C050(SA, SB, MA, PTS, PTS + 64, PTS + 128, 3, PLANE, e, 0, 0, 0, 0, 0, 0, 0); break;
    case 1: result = orig_006209F0(QRY, c, PLANE, OUTP, 0, 0, 0, 0, Z); break;
    case 2: result = orig_00601490(CTX, AGENT, c, PLANE, RES0, 0, 0, 0, Z); break;
    default: orig_00615610(CTX, agent_, head_, c, man_, PLANE, RES0, 0, Z);
    } else switch (which_) {
    case 0: result = func_0061C050(SA, SB, MA, PTS, PTS + 64, PTS + 128, 3, PLANE, e); break;
    case 1: result = func_006209F0(QRY, c, PLANE, OUTP); break;
    case 2: result = func_00601490(CTX, AGENT, c, PLANE, RES0); break;
    default: func_00615610(CTX, agent_, head_, c, man_, PLANE, RES0);
    }
    fesetround(FE_TONEAREST);
}
static void run(void) { static ucontext_t c, m; getcontext(&c); c.uc_stack.ss_sp = PT(STACK); c.uc_stack.ss_size = 0x80000; c.uc_link = &m; makecontext(&c, call, 0); swapcontext(&m, &c); }
int main(int, char **v) {
    mmap(PT(H), 0x200000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0); mmap(PT(0x870000), 0x10000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0);
    static unsigned char m0[LEN], m1[LEN]; static u32 l1[4096]; long bad = 0, n = atol(v[1]), did[4] = {0}, known = 0, moved = 0;
    for (long it = 0; it < n; it++) {
        which_ = it % 8 < 1 ? 0 : it % 8 < 3 ? 1 : it % 8 < 5 ? 2 : 3; setup(); const u64 a0 = rnd() | 1; u32 r0[3] = { M32(RES0), M32(RES0 + 4), M32(RES0 + 0x3080) }, r1[4]; _mm_setcsr((_mm_getcsr() & ~0x8040u) | 0x8040);
        memcpy(m0, PT(H), LEN); orig_side = true; nl = 0; as = a0; run(); const u32 n1 = nl; memcpy(l1, lg, 4 * (size_t)nl); memcpy(m1, PT(H), LEN); r1[0] = M32(RES0); r1[1] = M32(RES0 + 4); r1[2] = M32(RES0 + 0x3080); r1[3] = result;
        if (which_ == 3 && n1 > 1) for (u32 i = 0; i + 2 < n1; i++) if (l1[i] == 6 && l1[i + 1] == man_) known += l1[i + 2];
        memcpy(PT(H), m0, LEN); M32(RES0) = r0[0]; M32(RES0 + 4) = r0[1]; M32(RES0 + 0x3080) = r0[2]; orig_side = false; nl = 0; as = a0; run(); did[which_]++;
        if (which_ == 1) moved += M8(CACHE + 8) != m0[CACHE - H + 8] || M8(CACHE + 9) != m0[CACHE - H + 9];
        if (r1[3] != result || r1[0] != M32(RES0) || r1[1] != M32(RES0 + 4) || r1[2] != M32(RES0 + 0x3080) || n1 != nl || memcmp(l1, lg, 4 * (size_t)nl) || memcmp(m1, PT(H), LEN)) {
            u32 i = 0, k = 0; while (i < nl && i < n1 && l1[i] == lg[i]) i++;
            while (k < LEN && m1[k] == M8(H + k)) k++;
            if (bad++ < 6) printf("test_hkmanifold: function %d call %ld: result %x / original %x, log %u / %u words, first other word %u (%x / %x), memory +%x, next contact %x / %x\n", which_, it, result, r1[3], nl, n1, i, lg[i], l1[i], k, M32(RES0), r1[0]);
        }
    }
    printf("test_hkmanifold: %ld calls (0x61C050 %ld, 0x6209F0 %ld, 0x601490 %ld, 0x615610 %ld), %ld differ; point known %ld, corners changed %ld; callee calls of both sides", n, did[0], did[1], did[2], did[3], bad, known, moved);
    for (int i = 1; i < 13; i++) printf(" %d:%u", i, kinds[i]);
    puts(""); fflush(stdout); return bad ? 1 : 0;
}
