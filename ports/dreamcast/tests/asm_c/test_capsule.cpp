/* harness of test_capsule.sh: the originals and the natives on the same shapes: bodies near each other (as in play), points on a coarse grid
 * (ties, parallel and meeting axes), tiny and flat shapes. */
#include <fenv.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
typedef uint32_t u32; typedef uint64_t u64; typedef float f32;
#define H 0x30000000u
#define PT(a) ((void *)(uintptr_t)(a))
#define M32(a) (*(u32 *)(uintptr_t)(a))
#define FA(a) (*(f32 *)(uintptr_t)(a))
#define ARGS u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32
static u32 lg[64], nl, ne[2]; static int who;
extern "C" {
u32 dc_mips_argsp;
unsigned char *h_frame(unsigned n) { static unsigned at; at = (at + n + 31) & ~15u; if (at + n > 0x10000) at = 0; unsigned char *p = (unsigned char *)PT(H + 0x80000 + at); at += n; return p; }
u32 orig_006331D0(ARGS), orig_00566950(ARGS), orig_00632E60(ARGS), orig_00564CC0(ARGS), orig_00632370(ARGS), orig_00634760(ARGS), orig_0056FDA0(ARGS);
void func_006331D0(u32, u32, u32, u32, u32, f32, f32, f32), func_00566950(u32, u32, u32, u32), func_0056FDA0(u32, u32, u32, u32), func_00564CC0(u32, u32, u32, u32, u32);
u32 func_00632E60(u32, u32, u32, f32, f32, f32);
u32 func_00634760(u32 a, u32 b, u32 c, u32 d, u32 e) { ne[1]++; return orig_00634760(a, b, c, d, e, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0); }
void func_00632370(u32 a, u32 b, u32 c, f32 x, f32 y) { orig_00632370(a, b, c, 0, 0, 0, 0, 0, x, y, 0, 0, 0, 0, 0, 0); }
static u32 add(u32 o, u32 c) { lg[nl++] = o; for (int i = 0; i < 10; i++) lg[nl++] = M32(c + 4 * i); return 0; }
void *mips_resolve(u32 a) { if (a != 0x200) { printf("resolve %#x\n", a); exit(1); } return (void *)add; }
void *mips_resolve_w(u32 a, u32, u32, u32) { return mips_resolve(a); }
void *dc_ic_miss(void *, u32 a) { return mips_resolve(a); }
void *dc_ic_miss_w(void *, u32 a, u32, u32, u32) { return mips_resolve(a); }
void mips_trap_insn(const char *, const char *) { puts("trap"); exit(1); }
void mips_bad_jump(const char *, u32) { puts("jump"); exit(1); }
}
static u64 rs = 0x9E3779B97F4A7C15ull;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static f32 rf(f32 s) { return ((int)(rnd() % 2000001) - 1000000) * 1e-6f * s; }
static f32 grid, size; static f32 co(f32 s) { return grid ? (f32)((int)(rnd() % 5) - 2) * grid : rf(s * size); }
static void rot(u32 m) {
    f32 q[4], l = 0; for (int k = 0; k < 4; k++) q[k] = rf(1), l += q[k] * q[k];
    l = 1 / sqrtf(l + 1e-9f); for (int k = 0; k < 4; k++) q[k] *= l;
    if (grid) q[0] = q[1] = q[2] = 0, q[3] = 1;
    const f32 x = q[0], y = q[1], z = q[2], w = q[3];
    const f32 r[12] = {1-2*(y*y+z*z), 2*(x*y+z*w), 2*(x*z-y*w), 0, 2*(x*y-z*w), 1-2*(x*x+z*z), 2*(y*z+x*w), 0, 2*(x*z+y*w), 2*(y*z-x*w), 1-2*(x*x+y*y), 0};
    memcpy(PT(m), r, 48); for (int k = 0; k < 3; k++) FA(m + 48 + 4 * k) = grid ? 0 : rf(0.7f) * size; FA(m + 60) = 1;
}
static void preps(u32 t, u32 k) {
    f32 *v = (f32 *)PT(t), a[3], b[3], c[3], *o = (f32 *)PT(k);
    for (int i = 0; i < 3; i++) a[i] = v[8 + i] - v[4 + i], b[i] = v[i] - v[8 + i], c[i] = v[4 + i] - v[i];
    f32 n[3] = {a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]};
    f32 l[4] = {a[0]*a[0]+a[1]*a[1]+a[2]*a[2], b[0]*b[0]+b[1]*b[1]+b[2]*b[2], c[0]*c[0]+c[1]*c[1]+c[2]*c[2], n[0]*n[0]+n[1]*n[1]+n[2]*n[2]};
    for (int i = 0; i < 4; i++) o[i] = l[i] ? 1 / sqrtf(l[i]) : 3e38f; o[4] = o[3] * l[3];
}
int main(int ac, char **av) {
    if (mmap(PT(H), 0x100000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED
        || mmap(PT(0x819000) /* Havok's zero vector */, 0x1000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED
        || mmap(PT(0x827000), 0x1000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED
        || mmap(PT(0x872000), 0x1000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED) { perror("mmap"); return 2; }
    M32(0x872F68) = H + 0x4000; M32(H + 0x4004) = M32(H + 0x400C) = 1;
    memcpy(PT(0x827950), "\2\0\1\2\0", 5); memcpy(PT(0x827940), "\377\377\2\377\1\377\370\377\0\377\371\377\372\377\377\377", 16);   /* the edges' corners */
    fesetround(FE_TOWARDZERO);
    const u32 A = H + 0x1000, B = A + 0x20, SA = A + 0x40, SB = A + 0x100, MA = A + 0x200, MB = A + 0x240, IN = A + 0x280, C = A + 0x2C0, V = A + 0x300, O = A + 0x400, K = A + 0x500;
    const long N = ac > 1 ? atol(av[1]) : 400000; long bad = 0, hit[5] = {}, got[3] = {}, again = 0;
    static u32 q[0x200], r[2][0x200]; static u32 l0[64]; u32 n0 = 0;
    for (long i = 0; i < N; i++) {
        const int f = i % 5; memset(PT(A), 0, 0x600);
        grid = rnd() % 3 == 0 ? (rnd() & 1 ? 0.25f : 1.0f) : 0; size = rnd() % 16 ? 1.0f : 1e-4f;
        rot(MA); rot(MB); M32(A) = SA; M32(A + 8) = MA; M32(B) = SB; M32(B + 8) = MB;
        for (int p = 0; p < 3; p++) for (int k = 0; k < 3; k++) { if (p < 2) FA(SA + 0x20 + 16 * p + 4 * k) = co(0.6f); FA(SB + 0x20 + 16 * p + 4 * k) = co(1); }
        if (rnd() % 16 == 0) memcpy(PT(SA + 0x30), PT(SA + 0x20), 12);
        FA(SA + 0x10) = rnd() % 4 ? (rnd() % 100) * 4e-3f * size : 0; FA(SB + 0x10) = rnd() % 2 ? 0.02f * size : 0; FA(IN + 4) = (rnd() % 4) * 0.05f * size;
        M32(C) = V; M32(V + 0xC) = 0x200;
        const u32 two = rnd() & 1; const f32 ra = FA(SA + 0x10), rb = FA(SB + 0x10), tol = FA(IN + 4);
        if (f == 4) { FA(MA + 60) = rnd() % 4 ? (f32)(rnd() & 1) : rf(2); if (rnd() % 8) FA(IN + 4) = (rnd() % 1000) * 1e-3f; if (rnd() % 64 == 0) memcpy(PT(SB + 0x30), PT(SB + 0x20), 12); }
        if (f == 1) preps(SB + 0x20, K);
        for (int k = 0; k < 24; k++) M32(O + 4 * k) = 0x7FFF0000 + k;
        if (f == 0) {   /* the same pair again, as it was or with one thing changed: 0x566950 keeps its answers */
            static u32 q0[0x200];
            if (i && rnd() % 4) {
                memcpy(PT(A), q0, 0x600); again++;
                const u32 w = rnd() % 8, j = rnd() % 3, k = rnd() % 3;
                if (w < 4) FA(IN + 4) = rnd() % 2 ? (rnd() % 200) * 1e-3f : FA(IN + 4) + rf(1e-3f);
                else if (w == 4) M32((rnd() & 1 ? SA + 0x20 + 16 * (j & 1) : SB + 0x20 + 16 * j) + 4 * k) ^= 1u << rnd() % 24;
                else if (w == 5) M32((rnd() & 1 ? MA : MB) + 16 * (rnd() % 4) + 4 * k) ^= 1u << rnd() % 22;
                else if (w == 6) M32((rnd() & 1 ? SA : SB) + 0x10) ^= 1u << rnd() % 22;
            }
            memcpy(q0, PT(A), 0x600);
        }
        memcpy(q, PT(A), 0x600); u32 v[2] = {0, 0};
        for (int s = 0; s < 2; s++) {
            who = s; memcpy(PT(A), q, 0x600); nl = 0;
            switch (f) {
            case 0: if (s) func_00566950(A, B, IN, C); else orig_00566950(A, B, IN, C, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0); break;
            case 1: if (s) func_006331D0(SA + 0x20, SB + 0x20, K, two, O, ra, rb, tol); else orig_006331D0(SA + 0x20, SB + 0x20, K, two, O, 0, 0, 0, ra, rb, tol, 0, 0, 0, 0, 0); break;
            case 2: v[s] = s ? func_00632E60(SA + 0x20, SB + 0x20, O, ra, rb, tol) : orig_00632E60(SA + 0x20, SB + 0x20, O, 0, 0, 0, 0, 0, ra, rb, tol, 0, 0, 0, 0, 0); break;
            case 4: if (s) func_0056FDA0(A, B, IN, C); else orig_0056FDA0(A, B, IN, C, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0); break;
            default: if (s) func_00564CC0(7, A, B, IN, C); else orig_00564CC0(7, A, B, IN, C, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0); break;
            }
            memcpy(r[s], PT(A), 0x600); if (!s) memcpy(l0, lg, sizeof lg), n0 = nl;
        }
        hit[f] += f == 0 || f >= 3 ? nl != 0 : f == 2 ? !v[0] : M32(O + 28) != 0x7F7FFFEE || M32(O + 60) != 0x7F7FFFEE;
        if (f == 1) { got[0] += M32(O + 60) != 0x7F7FFFEE; got[1] += M32(O + 28) != 0x7F7FFFEE && M32(O + 60) != 0x7F7FFFEE; got[2] += M32(O + 60) >> 31; }
        int at = -1; if (v[0] != v[1] || n0 != nl || memcmp(l0, lg, 4 * nl)) at = 0x1000;
        for (int k = 0; k < 0x180 && at < 0; k++) if (r[0][k] != r[1][k]) at = k;
        if (at >= 0 && bad++ < 8) printf("DIFFERS case %ld function %d two %u grid %g at %#x: %08x %08x, calls %u %u\n", i, f, two, grid, 4 * at, at < 0x180 ? r[0][at] : l0[1], at < 0x180 ? r[1][at] : lg[1], n0, nl);
    }
    printf("test_capsule: %ld cases, contacts %ld / %ld / %ld / %ld / sphere %ld (triangle: second %ld, both %ld, inside %ld), %ld differ\n", N, hit[0], hit[1], hit[2], hit[3], hit[4], got[0], got[1], got[2], bad);
    printf("test_capsule: %ld pairs again\n", again);
    return bad != 0;
}
