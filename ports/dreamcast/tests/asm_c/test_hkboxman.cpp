/* harness of test_hkboxman.sh: boxes that lie, tilt and slide on each other for some steps, manifold kept from step to step; the translated
 * original of 0x605750 against the native, both with the same translated helpers. Calls of the manager are logged. */
#include <fenv.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <xmmintrin.h>
typedef uint32_t u32; typedef uint64_t u64; typedef float f32;
#define PT(a) ((void *)(uintptr_t)(a))
#define M32(a) (*(u32 *)(uintptr_t)(a))
#define M16(a) (*(uint16_t *)(uintptr_t)(a))
#define M8(a) (*(uint8_t *)(uintptr_t)(a))
#define MF(a) (*(f32 *)(uintptr_t)(a))
enum { H = 0x30000000, LEN = 0x1000, S = H, D = H + 0x200, MA = H + 0x300, MB = H + 0x380, MGR = H + 0x400, VT = H + 0x440, RES = H + 0x500, FRAMES = H + 0x10000 };
static u64 rs = 0x9E3779B97F4A7C15ull, as; static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static u32 ans(void) { as = as * 6364136223846793005ull + 1442695040888963407ull; return (u32)(as >> 33); }
static f32 rf(f32 m) { return ((int)(rnd() % 2000001) - 1000000) * 1e-6f * m; }
static u32 lg[4096], nl, at_; static void put(u32 v) { if (nl < 4096) lg[nl++] = v; }
extern "C" {
u32 dc_mips_argsp; u64 dc_mips_qarg[2]; f32 dc_vu0_vf[32][4], dc_vu0_acc[4], dc_vu0_q, dc_vu0_i, dc_vu0_sink[4]; u32 dc_vu0_vi[32];
unsigned char *h_frame(unsigned n) { at_ = (at_ + n + 31) & ~15u; if (at_ + n > 0x40000) at_ = 0; unsigned char *p = (unsigned char *)PT(FRAMES + at_); at_ += n; memset(p, 0x77, n); return p; }
u32 orig_00605750(u32, u32); void func_00605750(u32, u32); void mips_trap_insn(void) { puts("trap"); exit(4); }
}
static long news, full, gone;
static u32 v_id(u32 m, u32 a, u32 b, u32 e, u32 r, u32 z, u32 c) { put(1); put(m); put(a); put(b); put(e); put(r); put(z); put(c); for (int i = 0; i < 9; i++) put(M32(c + 4 * i)); news++; if (ans() % 25 == 0) { full++; return 0xFFFF; } return 0x10000 * (ans() % 3) + ans() % 60000; }
static u32 v_gone(u32 m, u32 i, u32 k) { put(2); put(m); put(i); put(k); gone++; return 0; }
struct memo { u32 k; void *f; };
extern "C" { memo dc_rmemo[1024]; void *mips_resolve(u32 a) { if (a == 0x1000) return (void *)v_id; if (a == 0x1010) return (void *)v_gone; printf("jump to %x\n", a); exit(3); } void *mips_resolve_w(u32 a, u32, u32, u32) { return mips_resolve(a); } }
static void turn(f32 *R, const f32 *q0) { f32 n = sqrtf(q0[0] * q0[0] + q0[1] * q0[1] + q0[2] * q0[2] + q0[3] * q0[3]), x = q0[0] / n, y = q0[1] / n, z = q0[2] / n, w = q0[3] / n;
    const f32 r[9] = {1 - 2 * (y * y + z * z), 2 * (x * y + z * w), 2 * (x * z - y * w), 2 * (x * y - z * w), 1 - 2 * (x * x + z * z), 2 * (y * z + x * w), 2 * (x * z + y * w), 2 * (y * z - x * w), 1 - 2 * (x * x + y * y)}; memcpy(R, r, 36); }
int main(int, char **v) {
    mmap(PT(H), 0x100000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0); mmap(PT(0xd0000), 0x7a3000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0);
    { FILE *f = fopen(v[1], "rb"); static unsigned char b[52]; if (!f || fread(b, 1, 52, f) != 52) return 2; u32 p[8]; fseek(f, *(u32 *)(b + 28), 0); if (fread(p, 4, 8, f) != 8) return 2; fseek(f, p[1], 0); if (fread(PT(p[2]), 1, p[4], f) != p[4]) return 2; fclose(f); }
    static unsigned char m0[LEN], m1[LEN]; static u32 l1[4096]; const long n = atol(v[2]); long bad = 0, pts[10] = {0}, kinds[3] = {0}, done = 0; f32 q[4], dq[4], t[3], dt[3], ha[3], hb[3], qa[4], tol = 0; int left = 0;
    for (long it = 0; it < n; it++) {
        if (!left--) {   /* a new pair: b on a face of a, or anywhere near */
            left = rnd() % 30; const int kind = rnd() % 4, ax = rnd() % 3; memset(PT(D), 0, 0x40); for (int k = 0; k < 4; k++) { q[k] = kind == 0 ? rf(1) : rf(kind == 1 ? 0.02f : 0.0005f) + (k == 3); dq[k] = rf(rnd() % 3 ? 0.002f : 0.03f); qa[k] = rf(1); }
            if (kind == 3) { q[ax] += rnd() % 2 ? 1.0f : 0.41f; }
            for (int k = 0; k < 3; k++) { ha[k] = 0.3f + fabsf(rf(2)); hb[k] = 0.3f + fabsf(rf(2)); t[k] = rf(ha[k]); dt[k] = rf(rnd() % 3 ? 0.005f : 0.1f); } tol = rnd() % 4 ? 0.05f : 0.2f;
            if (kind) { f32 R[9]; turn(R, q); const f32 e = fabsf(R[ax]) * hb[0] + fabsf(R[3 + ax]) * hb[1] + fabsf(R[6 + ax]) * hb[2]; t[ax] = (rnd() % 2 ? 1 : -1) * (ha[ax] + e + rf(0.03f)); dt[ax] = rf(0.004f); }
        } else for (int k = 0; k < 4; k++) { q[k] += dq[k]; if (k < 3) t[k] += dt[k]; }
        fesetround(FE_TONEAREST); f32 R[9], A[9]; turn(R, q); turn(A, qa); unsigned char keep[0x40]; memcpy(keep, PT(D), 0x40); memset(PT(H), 0, LEN); memcpy(PT(D), keep, 0x40);
        for (int i = 0; i < 3; i++) for (int k = 0; k < 3; k++) { MF(S + 0x20 + 16 * i + 4 * k) = R[3 * i + k]; MF(MA + 16 * i + 4 * k) = A[3 * i + k]; MF(MB + 16 * i + 4 * k) = R[3 * i] * A[k] + R[3 * i + 1] * A[3 + k] + R[3 * i + 2] * A[6 + k]; }
        for (int k = 0; k < 3; k++) { MF(MA + 0x30 + 4 * k) = qa[k] * 100; MF(MB + 0x30 + 4 * k) = qa[k] * 100 + t[0] * A[k] + t[1] * A[3 + k] + t[2] * A[6 + k]; MF(S + 0x50 + 4 * k) = t[k]; MF(S + 0x60 + 4 * k) = ha[k]; MF(S + 0x70 + 4 * k) = hb[k]; }
        for (int k = 0; k < 4; k++) { MF(S + 0x80 + 4 * k) = tol; MF(S + 0x90 + 4 * k) = tol + MF(S + 0x60 + 4 * k); MF(S + 0xA0 + 4 * k) = tol + MF(S + 0x70 + 4 * k); }
        MF(S + 0xB0) = tol; MF(S + 0xB4) = 0.01f; M32(S) = H + 0x700; M32(S + 4) = H + 0x710; M32(S + 8) = H + 0x720; M32(S + 12) = MGR; M32(S + 16) = RES; M32(S + 20) = MA; M32(S + 24) = MB; M32(MGR) = VT; M32(VT + 0x14) = 0x1000; M32(VT + 0x1C) = 0x1010;
        M32(RES) = RES + 16 + 48 * (rnd() % 3); M32(RES + 4) = 0x444; _mm_setcsr(_mm_getcsr() | 0x8040); fesetround(FE_TOWARDZERO);
        const u64 a0 = rnd() | 1; memcpy(m0, PT(H), LEN); nl = at_ = 0; as = a0; orig_00605750(S, D); const u32 n1 = nl; memcpy(l1, lg, 4 * (size_t)nl); memcpy(m1, PT(H), LEN);
        memcpy(PT(H), m0, LEN); nl = at_ = 0; as = a0; func_00605750(S, D);
        const u32 np = M8(D + 0x21); pts[np < 9 ? np : 9]++; done += M8(D + 0x22); for (u32 i = 0; i < np; i++) kinds[M8(D + 4 * i) < 3 ? 0 : M8(D + 4 * i) < 7 ? 1 : 2]++;
        if (n1 != nl || memcmp(l1, lg, 4 * (size_t)nl) || memcmp(m1, PT(H), LEN)) {
            u32 i = 0, k = 0; while (i < nl && i < n1 && l1[i] == lg[i]) i++; while (k < LEN && m1[k] == M8(H + k)) k++;
            if (bad++ < 6) printf("step %ld: log %u / %u words, first other word %u (%x / %x), memory +%x (%x / %x)\n", it, nl, n1, i, lg[i], l1[i], k, M32((H + k) & ~3u), *(u32 *)(m1 + (k & ~3u)));
            left = 0;
        }
    }
    printf("test_hkboxman: %ld steps, %ld differ; points a step 0-8:", n, bad); for (int i = 0; i < 9; i++) printf(" %ld", pts[i]);
    printf("; corners of b %ld, of a %ld, edges %ld; complete %ld; both sides: %ld new, %ld of them without an id, %ld gone\n", kinds[0], kinds[1], kinds[2], done, news, full, gone); return bad != 0;
}
