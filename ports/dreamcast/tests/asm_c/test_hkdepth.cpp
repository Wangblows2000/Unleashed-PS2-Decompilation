/* harness of test_hkdepth.sh: random pairs of convex shapes (boxes, segments, point clouds, triangles; their support functions here) and first
 * tetrahedra to the translated 0x61BD00 with all its callees and to the native; query, output and result compared. func_0061B160 (the search
 * before it) is a stand-in; func_006344D0 and func_0061DB60 are the translated originals on both sides. */
#include <fenv.h>
#include <math.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <ucontext.h>
#include <unistd.h>
#include <xmmintrin.h>
typedef uint32_t u32; typedef uint64_t u64; typedef float f32;
#define PT(a) ((void *)(uintptr_t)(a))
#define M32(a) (*(u32 *)(uintptr_t)(a))
#define MF(a) (*(f32 *)(uintptr_t)(a))
#define FF f32, f32, f32, f32, f32, f32, f32, f32
enum { H = 0x30000000, LEN = 0x1000, CTX = H, OUT = H + 0x100, SA = H + 0x200, SB = H + 0x400, PA = H + 0x600, PB = H + 0x640, PD = H + 0x680, STACK = H + 0x100000 };
static u64 rs = 0x9E3779B97F4A7C15ull; static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static bool grid;   /* whole eighths: corners, edges and faces of the two shapes meet exactly, support points tie */
static f32 rf(f32 m) { if (grid) { const int k = (int)(m * 8 + 0.999f); return ((int)(rnd() % (2 * k + 1)) - k) * 0.125f; } return ((int)(rnd() % 2000001) - 1000000) * 1e-6f * m; }
static u32 calls, first, sup;
extern "C" {
u32 dc_mips_argsp; u64 dc_mips_qarg[2]; f32 dc_vu0_vf[32][4], dc_vu0_acc[4], dc_vu0_q, dc_vu0_i, dc_vu0_sink[4]; u32 dc_vu0_vi[32];
u32 orig_0061BD00(u32, u32, u32, u32, u32, u32, u32, u32, FF), func_0061BD00(u32, u32);
u32 func_0061B160(u32 c, u32 o, u32 s) { calls++; if (first == 1) { M32(s) = 0; return 1; } if (first == 2 && calls < 4) { M32(s) = 3; return 1; } return 0; }
}
static u32 support(u32 s, u32 n, u32 o) {   /* a shape: +4 number of points, +0x10 the points */
    sup++; f32 best = -3e38f; u32 b = 0; for (u32 i = 0; i < M32(s + 4); i++) { const u32 p = s + 16 + 16 * i; const f32 d = (MF(p) * MF(n) + MF(p + 4) * MF(n + 4)) + MF(p + 8) * MF(n + 8); if (d > best) { best = d; b = p; } }
    memcpy(PT(o), PT(b), 16); return 0;
}
struct memo { u32 k; void *f; };
extern "C" {
memo dc_rmemo[1024];
void *mips_resolve(u32 a) { if (a != 0x1010) { printf("test_hkdepth: jump to %x\n", a); fflush(stdout); _exit(3); } return (void *)support; }
void *mips_resolve_w(u32 a, u32, u32, u32) { return mips_resolve(a); }
}
static void shape(u32 s) {
    const u32 k = rnd() % (grid ? 6 : 5), v = H + 0x700; f32 r = grid ? 0.5f : 0.2f + (rnd() % 100) * 0.01f; M32(s) = v; M32(v + 0x38) = 0x1010; f32 c[3] = {rf(0.3f), rf(0.3f), rf(0.3f)}; u32 n;
    if (k == 0) { n = 8; const f32 e[3] = {r, grid ? 0.125f * (1 + rnd() % 8) : 0.1f + (rnd() % 100) * 0.01f, 0.5f}; for (u32 i = 0; i < 8; i++) for (int j = 0; j < 3; j++) MF(s + 16 + 16 * i + 4 * j) = c[j] + (i >> j & 1 ? e[j] : -e[j]); }
    else { n = k == 5 ? 1 : k == 1 ? 2 : k == 2 ? 3 : 5 + rnd() % 20; for (u32 i = 0; i < n; i++) for (int j = 0; j < 3; j++) MF(s + 16 + 16 * i + 4 * j) = c[j] + (rnd() % 30 == 0 && i ? 0.0f : rf(r)); }
    M32(s + 4) = n; for (u32 i = 0; i < n; i++) M32(s + 28 + 16 * i) = rnd() % 40;
}
static bool orig_side; static u32 result; static long at_;
static void crash(int) { printf("test_hkdepth: call %ld: the %s crashes (first %u, searches %u, support points %u)\n", at_, orig_side ? "original" : "native", first, calls, sup); fflush(stdout); _exit(4); }
static void call(void) { fesetround(FE_TOWARDZERO); result = orig_side ? orig_0061BD00(CTX, OUT, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0) : func_0061BD00(CTX, OUT); fesetround(FE_TONEAREST); }
static void run(void) { static ucontext_t c, m; calls = 0; sup = 0; getcontext(&c); c.uc_stack.ss_sp = PT(STACK); c.uc_stack.ss_size = 0x80000; c.uc_link = &m; makecontext(&c, call, 0); swapcontext(&m, &c); }
int main(int, char **v) {
    mmap(PT(H), 0x200000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0); mmap(PT(0xd0000), 0x7a3000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0);
    { FILE *f = fopen(v[1], "rb"); static unsigned char b[52]; fread(b, 1, 52, f); u32 p[8]; fseek(f, *(u32 *)(b + 28), 0); fread(p, 4, 8, f); fseek(f, p[1], 0); if (fread(PT(p[2]), 1, p[4], f) != p[4]) return 2; fclose(f); }
    { static char alt[65536]; stack_t a = {alt, 0, sizeof alt}; sigaltstack(&a, 0); struct sigaction x = {}; x.sa_handler = crash; x.sa_flags = SA_ONSTACK; sigaction(SIGSEGV, &x, 0); }
    static unsigned char m0[LEN], m1[LEN]; long bad = 0, n = atol(v[2]), res[4] = {0}, again = 0, more = 0, sups = 0; u32 most = 0;
    for (long it = 0; it < n; it++) {
        at_ = it; memset(PT(H), 0, LEN); grid = it % 3 == 0; shape(SA); shape(SB); f32 q[4], l = 0; for (int i = 0; i < 4; i++) { q[i] = rf(1); l += q[i] * q[i]; } l = 1 / sqrtf(l); for (int i = 0; i < 4; i++) q[i] *= l;
        if (rnd() % 4 == 0 || (grid && !(l < 10))) { q[0] = q[1] = q[2] = 0; q[3] = 1; } else if (grid && rnd() % 2) { const int j = rnd() % 3; q[0] = q[1] = q[2] = 0; q[j] = q[3] = 0.70710678f; }
        const f32 x = q[0], y = q[1], z = q[2], w = q[3], R[12] = {1 - 2 * (y * y + z * z), 2 * (x * y + w * z), 2 * (x * z - w * y), 0, 2 * (x * y - w * z), 1 - 2 * (x * x + z * z), 2 * (y * z + w * x), 0, 2 * (x * z + w * y), 2 * (y * z - w * x), 1 - 2 * (x * x + y * y), 0};
        memcpy(PT(CTX), R, 48); for (int i = 0; i < 3; i++) MF(CTX + 0x30 + 4 * i) = rf(0.4f); const f32 tol = rnd() % 4 ? 0.001f : rnd() % 2 ? 1e-6f : 0.0f; for (int i = 0; i < 4; i++) MF(CTX + 0x40 + 4 * i) = tol;
        M32(CTX + 0x54) = SA; M32(CTX + 0x58) = SB; M32(CTX + 0x5C) = 0; M32(CTX + 0x60) = PA; M32(CTX + 0x64) = PB; M32(CTX + 0x68) = PD;
        for (int i = 0; i < 4; i++) {   /* four support points: along the corners of a tetrahedron, or random */
            const u32 d = H + 0x800, e = H + 0x810; static const f32 T[4][3] = {{1, 1, 1}, {-1, -1, 1}, {-1, 1, -1}, {1, -1, -1}}; const bool r = rnd() % 3 == 0; for (int j = 0; j < 3; j++) MF(d + 4 * j) = r ? rf(1) : T[i][j];
            for (int j = 0; j < 3; j++) MF(e + 4 * j) = -(R[4 * j] * MF(d) + R[4 * j + 1] * MF(d + 4) + R[4 * j + 2] * MF(d + 8)); support(SA, d, PA + 16 * i); support(SB, e, PB + 16 * i);
            for (int j = 0; j < 3; j++) MF(PD + 16 * i + 4 * j) = MF(PA + 16 * i + 4 * j) - (R[j] * MF(PB + 16 * i) + R[4 + j] * MF(PB + 16 * i + 4) + R[8 + j] * MF(PB + 16 * i + 8) + MF(CTX + 0x30 + 4 * j));
        }
        first = rnd() % 40; _mm_setcsr((_mm_getcsr() & ~0x8040u) | (it & 1 ? 0x8040 : 0)); memcpy(m0, PT(H), LEN);
        orig_side = true; run(); memcpy(m1, PT(H), LEN); const u32 r1 = result, c1 = calls, s1 = sup; memcpy(PT(H), m0, LEN); orig_side = false; run();
        res[r1 & 3]++; again += c1 > 1; more += s1 > 4; sups += s1; if (s1 > most) most = s1; M32(CTX + 0x3C) = *(u32 *)(m1 + 0x3C);   /* see the native's head */
        if (r1 != result || c1 != calls || s1 != sup || memcmp(m1, PT(H), LEN)) { u32 k = 0; while (k < LEN && *(u32 *)(m1 + k) == M32(H + k)) k += 4; if (bad++ < 6) printf("test_hkdepth: call %ld: result %x / original %x, searches %u / %u, support points %u / %u, memory +%x\n", it, result, r1, calls, c1, sup, s1, k); }
    }
    printf("test_hkdepth: %ld calls, %ld differ; result 0 / 1 / 2 / 3: %ld %ld %ld %ld; searched again %ld, more than 4 support points %ld, on average %.1f, most %u\n", n, bad, res[0], res[1], res[2], res[3], again, more, (double)sups / n, most); fflush(stdout); return bad ? 1 : 0;
}
