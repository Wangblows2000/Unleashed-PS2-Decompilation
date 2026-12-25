/* test_gskfeat.sh: func_0061EFE0 translated (+ its callees) against __wrap_func_0061EFE0 on the same state. Three kinds of
 * states: warm (points of two real point sets under a rigid transform, 1-4 each, sizes as the game's), degenerate (equal,
 * collinear, coplanar points, zeros), raw (any finite floats, zeros and denormals among them; with a NaN the original's search need not end). Compared: the state, the plane, v0, every call with the
 * contents its pointers show. NaN: any NaN equals any other (the SH-4 has one, the x86 passes operands' bits on). */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <sys/mman.h>
typedef uint32_t u32; typedef float f32; typedef uint8_t u8;
#define M32(a) (*(volatile u32 *)(uintptr_t)(a))
#define MF(a) (*(volatile f32 *)(uintptr_t)(a))
static u8 h_stack[1 << 20] __attribute__((aligned(16))); static u32 h_sp;
extern "C" {
u8 *h_frame(unsigned n) { h_sp = (h_sp + n + 15) & ~15u; if (h_sp > sizeof h_stack) abort(); return h_stack + sizeof h_stack - h_sp; }
volatile u32 dc_mips_argsp, dc_trace[32], dc_trace_i; u32 dc_ee_sa; f32 dc_vu0_vf[32][4], dc_vu0_acc[4], dc_vu0_q, dc_vu0_i, dc_vu0_sink[4]; u32 dc_vu0_vi[32];
void mips_bad_jump(const char *f, u32) { printf("bad jump %s\n", f); exit(1); }
void mips_trap_insn(const char *, const char *f) { printf("trap %s\n", f); exit(1); }
u32 func_0061EFE0(u32, u32, u32, u32, volatile u32, f32, f32, f32, f32, f32, f32, f32, f32);
u32 __wrap_func_0061EFE0(u32, u32, u32, u32, u32);
u32 func_0059E4D0(u32, u32, u32); u32 __wrap_func_0059E4D0(u32, u32, u32);
}
#define LO 0x00ED0000u
#define S_ LO
#define OUT (LO + 0x200)
#define XF (LO + 0x240)
#define OA (LO + 0x300)
#define OB (LO + 0x340)
#define VTA (LO + 0x380)
#define VTB (LO + 0x400)
#define SZ 0x480u
static u32 seedv; static u32 rnd(void) { seedv ^= seedv << 13; seedv ^= seedv >> 17; seedv ^= seedv << 5; return seedv; }
static f32 u1(void) { return (f32)(int32_t)rnd() / 2147483648.0f; }
static u32 tr[4096], trA[4096]; static int ntr, calls, stop;
static void T(u32 v) { if (ntr < 4096) tr[ntr++] = v; }
static void Tf(f32 f) { u32 u; memcpy(&u, &f, 4); T(f != f ? 0x7FC00000u : u); }
static f32 pts[2][16][3]; static int np[2]; static long nsup, nclip, nfull, cases[64];
static u32 support(int w, u32 o, u32 q, u32 out) {
    T(0x500 + w); T(o); T(out); for (int k = 0; k < 4; k++) Tf(MF(q + 4 * k));
    if (++calls > 200) { stop = 1; }
    int b = 0; f32 best = -INFINITY;
    for (int i = 0; i < np[w]; i++) { f32 d = pts[w][i][0] * MF(q) + pts[w][i][1] * MF(q + 4) + pts[w][i][2] * MF(q + 8); if (d > best) best = d, b = i; }
    for (int k = 0; k < 3; k++) MF(out + 4 * k) = stop ? 0.0f : pts[w][b][k];
    M32(out + 12) = stop ? 0 : (u32)b; nsup++; return 0x77;
}
extern "C" u32 supA(u32 o, u32 q, u32 out) { return support(0, o, q, out); }
extern "C" u32 supB(u32 o, u32 q, u32 out) { return support(1, o, q, out); }
extern "C" void *mips_resolve(u32 a) { if (a == 0x111111u) return (void *)supA; if (a == 0x222222u) return (void *)supB; printf("resolve %#x\n", a); exit(1); }
extern "C" u32 func_00620D10(u32 s, u32 a, u32 b, u32 t) {
    T(0x620D10); T(s); T(a); T(b); T(t); for (u32 k = 0; k < 0x180; k += 4) Tf(MF(s + k)); nclip++;
    for (int k = 0; k < 3; k++) MF(s + 0x120 + 4 * k) = MF(s + 0x120 + 4 * k) * 0.5f + 0.25f;   /* the caller re-reads it */
    return 5;
}
static int same(u32 a, u32 b) { return a == b || ((a & 0x7FFFFFFF) > 0x7F800000 && (b & 0x7FFFFFFF) > 0x7F800000); }
int main(int ac, char **av) {
    if (mmap((void *)0x00760000, 0xD0000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED
        || mmap((void *)(uintptr_t)LO, 0x1000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED) { perror("mmap"); return 1; }
    FILE *f = fopen(av[1], "rb"); if (!f || fread((void *)0x00760000, 1, 0xD0000, f) != 0xD0000) return 1;
    long bad = 0, v4 = 0, hung = 0, nkind[3] = {}; const long N = ac > 2 ? atol(av[2]) : 1500000;
    for (long it = 1; it <= N; it++) {
        seedv = (u32)it * 2654435761u | 1; for (int k = 0; k < 6; k++) rnd();
        const int kind = it % 8 < 5 ? 0 : it % 8 < 7 ? 1 : 2; nkind[kind]++;
        for (u32 a = LO; a < LO + SZ; a += 4) MF(a) = u1();
        /* rigid transform */
        f32 q[4], l = 0; for (int k = 0; k < 4; k++) q[k] = u1(), l += q[k] * q[k];
        l = 1 / sqrtf(l + 1e-9f); for (int k = 0; k < 4; k++) q[k] *= l;
        if (rnd() % 4 == 0) q[0] = q[1] = q[2] = 0, q[3] = 1;
        const f32 x = q[0], y = q[1], z = q[2], w = q[3];
        const f32 m[9] = {1-2*(y*y+z*z), 2*(x*y+z*w), 2*(x*z-y*w), 2*(x*y-z*w), 1-2*(x*x+z*z), 2*(y*z+x*w), 2*(x*z+y*w), 2*(y*z-x*w), 1-2*(x*x+y*y)};
        for (int c = 0; c < 3; c++) for (int k = 0; k < 4; k++) MF(XF + 16 * c + 4 * k) = k < 3 ? m[3 * c + k] : 0;
        const f32 far_ = (rnd() % 3) * 1.2f;
        for (int k = 0; k < 4; k++) MF(XF + 48 + 4 * k) = k < 3 ? u1() * (0.1f + far_) : 1;
        const int box = rnd() & 1;
        const f32 sc = rnd() % 6 ? 1.0f : 1.0f / (f32)(16 << rnd() % 6);   /* small shapes: normals below the tolerance */
        for (int k = 0; k < 3; k++) MF(XF + 48 + 4 * k) = MF(XF + 48 + 4 * k) * sc;
        for (int b = 0; b < 2; b++) {
            np[b] = box ? 8 : 1 + rnd() % 16;
            for (int i = 0; i < np[b]; i++) for (int k = 0; k < 3; k++)
                pts[b][i][k] = box ? ((i >> k & 1) ? 0.5f : -0.5f) * (k + 1) * (b ? 0.4f : 0.7f)
                             : kind == 1 ? (f32)((int)(rnd() % 3) - 1) * 0.5f : u1(), pts[b][i][k] *= sc;
        }
        const u32 mx[2] = {np[0] < 4 ? (u32)np[0] : 4, np[1] < 4 ? (u32)np[1] : 4};
        u32 n[2]; for (int b = 0; b < 2; b++) n[b] = 1 + rnd() % 4;
        if (kind != 2) while (n[0] + n[1] > 5) n[rnd() & 1] = 1;
        M32(S_) = n[0]; M32(S_ + 4) = n[1]; M32(S_ + 8) = rnd() % 4 ? 4 : mx[0]; M32(S_ + 0xC) = rnd() % 4 ? 4 : mx[1];
        M32(S_ + 0x10) = rnd() % 3 == 0; M32(S_ + 0x14) = rnd() % 5 == 0; M32(S_ + 0x170) = rnd() % 5; M32(S_ + 0x174) = rnd();
        for (int i = 0; i < 4; i++) {
            const int a = kind == 1 ? rnd() % np[0] : (i * 3 + rnd() % 3) % np[0], b = kind == 1 ? rnd() % np[1] : (i * 3 + rnd() % 3) % np[1];
            for (int k = 0; k < 3; k++) if (kind != 2) MF(S_ + 0x20 + 16 * i + 4 * k) = pts[0][a][k], MF(S_ + 0xE0 + 16 * i + 4 * k) = pts[1][b][k];
        }
        if (kind == 2) for (u32 a = S_ + 0x20; a < S_ + 0x174; a += 4) {
            static const u32 sp[] = {0x00000001, 0x80000000, 0, 0x1F000000, 0x9F000000, 0x00800000, 0x807FFFFF, 0x3F800000};
            if (rnd() % 24 == 0) M32(a) = sp[rnd() % 8];
        }
        cases[(n[0] << 3 | n[1]) & 63]++;
        M32(OA) = VTA; M32(OB) = VTB; M32(VTA + 0x38) = 0x111111; M32(VTB + 0x38) = 0x222222;
        static u8 in[SZ], o1[SZ]; memcpy(in, (void *)(uintptr_t)LO, SZ); u32 r[2]; int nA = 0, hA = 0;
        for (int v = 0; v < 2; v++) {
            memcpy((void *)(uintptr_t)LO, in, SZ); ntr = calls = stop = 0; h_sp = 0;
            r[v] = v ? __wrap_func_0061EFE0(S_, OA, OB, XF, OUT) : func_0061EFE0(S_, OA, OB, XF, OUT, 0, 0, 0, 0, 0, 0, 0, 0);
            if (!v) memcpy(o1, (void *)(uintptr_t)LO, SZ), memcpy(trA, tr, sizeof tr), nA = ntr, hA = stop;
        }
        hung += hA; v4 += r[0] == 4;
        int d = r[0] != r[1] || nA != ntr || memcmp(tr, trA, 4 * nA);
        u32 at = 0; for (u32 a = 0; a < SZ && !d; a += 4) if (!same(*(u32 *)(o1 + a), M32(LO + a))) d = 1, at = a;
        if (d && bad++ < 8) printf("MISMATCH seed %ld kind %d n %u/%u: v0 %u/%u calls %d/%d word +%#x\n", it, kind, n[0], n[1], r[0], r[1], nA, ntr, at);
        {   /* a triangle's support point, on the same numbers: shape = the state, direction = the normal */
            u32 a[4], b[4]; const u32 q = S_ + (rnd() % 2 ? 0x120 : 0x20 + 16 * (rnd() % 4));
            h_sp = 0; func_0059E4D0(S_, q, OUT); for (int k = 0; k < 4; k++) a[k] = M32(OUT + 4 * k), M32(OUT + 4 * k) = 0;
            __wrap_func_0059E4D0(S_, q, OUT); for (int k = 0; k < 4; k++) b[k] = M32(OUT + 4 * k);
            for (int k = 0; k < 4; k++) if (!same(a[k], b[k])) { if (bad++ < 8) printf("MISMATCH seed %ld support word %d: %08x %08x\n", it, k, a[k], b[k]); break; }
        }
        if (bad > 200) break;
    }
    printf("func_0061EFE0: %ld states (%ld warm, %ld degenerate, %ld raw), %ld support calls, %ld to 0x620D10, %ld return 4, %ld stopped at 200 points; %ld mismatches\n", N, nkind[0], nkind[1], nkind[2], nsup / 2, nclip / 2, v4, hung, bad);
    for (int a = 1; a < 5; a++) { for (int b = 1; b < 5; b++) printf(" %d/%d:%ld", a, b, cases[a << 3 | b]); } printf("\n");
    return bad != 0;
}
