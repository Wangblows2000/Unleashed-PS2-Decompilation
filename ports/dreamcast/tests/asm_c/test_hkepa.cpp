/* harness of test_hkepa.sh: hull step 0x61AB00 on growing hulls, support vertex 0x61A8C0, box and ray into a MOPP tree 0x631CE0 / 0x592BF0,
 * translated originals against src/game/asm_c; what the last three call is recorded */
#include <fenv.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
typedef uint32_t u32; typedef uint64_t u64; typedef float f32;
#define PT(a) ((void *)(uintptr_t)(a))
#define M32(a) (*(u32 *)(uintptr_t)(a))
#define MF(a) (*(f32 *)(uintptr_t)(a))
#define M8(a) (*(uint8_t *)(uintptr_t)(a))
#define FF f32, f32, f32, f32, f32, f32, f32, f32
#define O8 u32, u32, u32, u32, u32, u32, u32, u32, FF
#define Z8 0, 0, 0, 0, 0, 0, 0, 0
enum { H = 0x30000000, LEN = 0x4000, HULL = H + 0x1000, CTX = H, OUT = H + 0x100, DIR = H + 0x200, OBJ = H + 0x300, VT = H + 0x400, CODE = H + 0x500, Q = H + 0x600, BOX = H + 0x700 };
static u32 lg[64], nl;
static u64 rs = 0x9E3779B97F4A7C15ull;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static f32 rf(f32 m) { return ((f32)rnd() / 2147483648.0f - 1.0f) * m; }
static void L(u32 v) { if (nl >= 64) exit(3); lg[nl++] = v; }
extern "C" {
u32 dc_mips_argsp; u64 dc_rmemo[2048]; void mips_trap_insn(const char *, u32) { printf("the profiling stream\n"); exit(3); }
static unsigned char fr[0x40000] __attribute__((aligned(16))); static unsigned fp_;
unsigned char *h_frame(unsigned n) { n = (n + 15) & ~15u; if (fp_ + n > sizeof fr) exit(3); fp_ += n; return fr + fp_ - n; }
u32 orig_0061AB00(O8), func_0061AB00(u32, u32, u32, u32, u32), orig_0061A8C0(O8); void func_0061A8C0(u32, u32, u32);
u32 orig_00631CE0(O8), func_00631CE0(u32, u32, u32, u32), orig_00592BF0(O8), func_00592BF0(u32, u32, u32, u32);
u32 func_00630FE0(u32 q, u32 b, u32 c, u32 k) { L(1); L(q); L(c); L(k); for (u32 i = 0; i < 0x38; i += 4) if (i != 12 && i != 28) L(M32(b + i)); return 77; }
u32 func_00630DD0(u32 q, u32 a, u32 t, u32 r, u32 in, u32 res) { L(2); L(a); L(t); L(r); L(res); L(M32(q + 0x40)); L(M32(q + 0x44)); for (u32 i = 0; i < 16; i += 4) L(M32(in + i)); return 78; }
}
static u32 support(u32 o, u32 d, u32 out) { L(3); L(o); for (u32 i = 0; i < 16; i += 4) { L(M32(d + i)); MF(out + i) = i < 12 ? MF(d + i) * 1.7f + (f32)o * 1e-9f : 0.0f; } return 0; }
extern "C" void *mips_resolve(u32 a) { if (a == 0x38) return (void *)support; printf("call of %x\n", a); exit(3); }
extern "C" void *mips_resolve_w(u32 a, u32, u32, u32) { return mips_resolve(a); }
#define VERT(i) (HULL + 0x20 + 0x40 * (i))
#define TRI(i) (HULL + 0xF70 + 0x50 * (i))
static void edge(u32 t, int i, u32 v) { const u32 e = t + 0x10 + 16 * i; M32(e) = v; M32(e + 4) = t + 0x10 + 16 * ((i + 1) % 3); M32(e + 12) = t; }
static void start(void) {   /* a tetrahedron around the origin, normals outwards */
    static const f32 c[4][3] = { { 1, 1, 1 }, { 1, -1, -1 }, { -1, 1, -1 }, { -1, -1, 1 } }; static const int f[4][3] = { { 0, 1, 2 }, { 0, 3, 1 }, { 0, 2, 3 }, { 1, 3, 2 } };
    memset(PT(HULL), 0, 0x3000); M32(HULL + 8) = 4; M32(HULL + 0x10) = 4;
    for (int i = 0; i < 4; i++) { const f32 z = 0.5f + 0.1f * (f32)(rnd() % 8); for (int k = 0; k < 3; k++) MF(VERT(i) + 4 * k) = c[i][k] * z; }
    for (int i = 0; i < 4; i++) {
        const u32 t = TRI(i); f32 *a = &MF(VERT(f[i][0])), *b = &MF(VERT(f[i][1])), *d = &MF(VERT(f[i][2])), u[3], v[3], n[3]; int fl = 0;
        for (int p = 0; p < 2; p++) {
            for (int k = 0; k < 3; k++) { u[k] = b[k] - a[k]; v[k] = d[k] - a[k]; }
            for (int k = 0; k < 3; k++) n[k] = u[(k + 1) % 3] * v[(k + 2) % 3] - u[(k + 2) % 3] * v[(k + 1) % 3];
            if (n[0] * a[0] + n[1] * a[1] + n[2] * a[2] >= 0) break;
            f32 *x = b; b = d; d = x; fl = 1;
        }
        const f32 l = sqrtf(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]); for (int k = 0; k < 3; k++) MF(t + 4 * k) = n[k] / l;
        MF(t + 0x40) = (n[0] * a[0] + n[1] * a[1] + n[2] * a[2]) / l;
        edge(t, 0, VERT(f[i][0])); edge(t, 1, VERT(f[i][fl ? 2 : 1])); edge(t, 2, VERT(f[i][fl ? 1 : 2]));
    }
    for (int i = 0; i < 12; i++) for (int j = 0; j < 12; j++) { const u32 a = TRI(i / 3) + 0x10 + 16 * (i % 3), b = TRI(j / 3) + 0x10 + 16 * (j % 3); if (M32(a) == M32(M32(b + 4)) && M32(b) == M32(M32(a + 4))) M32(a + 8) = b; }
}
int main(int, char **argv) {
    const long N = atol(argv[1]); long bad = 0, end[5] = {}, big = 0; int live = 0;
    if (mmap(PT(H), 0x5000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED || mmap(PT(0x870000), 0x10000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED) return 2;
    fesetround(FE_TOWARDZERO); static unsigned char before[LEN], after[2][LEN]; static u32 l0[64];
    for (long it = 0; it < N && bad < 4; it++) {
        const int which = it % 8 < 5 ? 0 : it % 8 - 4; u32 t = 0, vn = 0; int full = 0;
        for (u32 k = 0; k < 0x1000; k += 4) MF(H + k) = rf(2);
        M32(0x872F68) = H + 0xF00; M32(H + 0xF04) = M32(H + 0xF0C) = 0;
        if (which == 0) {
            if (!live) start(); live = 1;
            for (int k = 0; k < 4; k++) MF(CTX + 0x40 + 4 * k) = 1e-3f;
            const u32 nt = M32(HULL + 0x10), nv = M32(HULL + 8); do t = TRI(rnd() % nt); while (MF(t + 0x40) > 1e30f);
            vn = VERT(nv); const int odd = rnd() % 60; const f32 far_ = 0.02f + 0.1f * (f32)(rnd() % 12);
            for (int k = 0; k < 3; k++) { f32 m = 0; for (int e = 0; e < 3; e++) m += MF(M32(t + 0x10 + 16 * e) + 4 * k) * 0.333f; MF(vn + 4 * k) = m + MF(t + 4 * k) * (odd == 1 ? -0.1f : far_) + rf(odd == 2 ? 2.0f : 0.02f); }
            MF(vn + 12) = 0; M32(vn + 0x30) = 0; M32(HULL + 8) = nv + 1;
            if (odd == 3) { M32(HULL + 0x10) = 100 - rnd() % 4; full = 1; }
        } else if (which == 1) { M32(CTX + 0x54) = OBJ; M32(CTX + 0x58) = OBJ + 16; M32(OBJ) = M32(OBJ + 16) = VT; M32(VT + 0x38) = 0x38; }
        else if (which == 2) { MF(CODE + 0x1C) = 16777216.0f / (f32)(5 + rnd() % 4000); for (int k = 0; k < 8; k++) MF(BOX + 4 * k) = rf(it & 16 ? 5 : 2000); M32(CODE + 0x20) = CODE + 0x40; M8(CODE + 0x40) = rnd() % 3 ? 13 : 12; }
        else M32(OBJ + 0x34) = rnd() % 4 ? H + 0x800 : 0;
        memcpy(before, PT(H), LEN); u32 r[2] = {0, 0}, n0 = 0;
        for (int p = 0; p < 2; p++) {
            memcpy(PT(H), before, LEN); nl = 0; fp_ = 0;
            if (which == 0) r[p] = p ? func_0061AB00(CTX, HULL, t, vn, OUT) : orig_0061AB00(CTX, HULL, t, vn, OUT, 0, 0, 0, Z8);
            else if (which == 1) { if (p) func_0061A8C0(CTX, DIR, OUT); else orig_0061A8C0(CTX, DIR, OUT, 0, 0, 0, 0, 0, Z8); }
            else if (which == 2) r[p] = p ? func_00631CE0(Q, CODE, BOX, 5) : orig_00631CE0(Q, CODE, BOX, 5, 0, 0, 0, 0, Z8);
            else r[p] = p ? func_00592BF0(OBJ, DIR, CTX, 6) : orig_00592BF0(OBJ, DIR, CTX, 6, 0, 0, 0, 0, Z8);
            memcpy(after[p], PT(H), LEN); if (!p) { memcpy(l0, lg, 4 * nl); n0 = nl; }
        }
        if (r[0] != r[1] || n0 != nl || memcmp(l0, lg, 4 * nl) || memcmp(after[0], after[1], LEN)) {
            bad++; u32 k = 0, j = 0; while (k < nl && k < n0 && l0[k] == lg[k]) k++; while (j < LEN && after[0][j] == after[1][j]) j++;
            printf("function %d: result %x %x, log %u %u, first at %u: %x %x, memory at +%x (status %x)\n", which, r[0], r[1], n0, nl, k, l0[k], lg[k], j, M32(OUT)); live = 0;
        }
        if (which == 0) { if (r[0]) end[M32(OUT) & 3]++; else end[4]++; if (M32(HULL + 0x10) > 40) big++; if (r[0] || full || M32(HULL + 8) > 50) live = 0; }
    }
    printf("test_hkepa: %ld calls: %ld differ; hull steps: %ld larger, %ld near enough, %ld without room, %ld degenerate; %ld with more than 40 triangles\n", N, bad, end[4], end[0], end[2], end[3], big); return bad != 0;
}
