/* Native, exact replacements of the NN library's node-matrix walk and its VU0 macro helpers (draw submission; ld --wrap,
 * Makefile GAME_WRAPS; same contract as src/platform/dc_gamefast.c: each returns what the translated original returns,
 * writes the same memory and leaves the same VU0 register file in dc_vu0_vf / dc_vu0_acc, with every float operation
 * of the translation in the same order, separately rounded (fp-contract off)). Host test tests/asm_c/test_drawsub.sh
 * against bin2asm + mips2c of the originals.
 *
 * VU0 helpers (src/gameplay/s171_*.cpp, t65_func_00518590.cpp; lqc2 / sqc2 ignore address bits 0-3):
 *   func_005182E0 (d, s): 64-byte copy, all four lq before the four sq (GPRs only).
 *   func_005188A0 (d, s, x, y, z): d = s with row 3 = (s0 x + s1 y + s2 z + s3 w).xyz, w = vf0 terms (translate).
 *   func_00518850 (d, s, x, y, z): rows 0-2 .xyz scaled by x / y / z, row 3 copied (scale).
 *   func_00518590 (d, m, q): d = R(q) * m, R the rotation matrix of the quaternion at q (unaligned ldl / ldr load).
 *   vf5-vf7 in 005188A0 / 00518850 are qmtc2 of the mfc1 GPRs: {float bits, sign extension, 0, 0}.
 * Matrix stack (decomp s53_func_0051CD20 / s15_func_0051CD90, 0051CD00 = lw v0, 0xC(a0)): {cap, count, -, top}.
 * func_0051D6D0 (node): one object's node tree (asm m07 fallback): per sibling, push; flags 0x4000 / 0x8000 delegate
 *   the node to func_0051DE70 / func_0051E0E0 and end the walk; else translate (TRS +0), the 0x1000 billboard copy
 *   (func_00518AB0) or the 0x40000 / 0x80000 / 0x100000 row normalisations (func_0051A470), rotate (+0x10), scale
 *   (+0x20), the palette slot (node +4, s16; -1 none) = top (flag 8) or top * node matrix (+0x30), the optional
 *   per-node callback func_005165D0 (and func_00516C70's scale for node 0), the child (+8), pop, next sibling (+0xA).
 *   Its v0 is the last callee's (no caller reads it): 0 here.
 * b105 DR PROF (windows 10-12): 0051D6D0 0.14 ms/frame self, 00518590 0.08, 0051CD20 0.07, 005182E0 0.03. */
#include <stdint.h>
#include <string.h>

#define DS_W32(a) (*(volatile uint32_t *)(uintptr_t)(a))
#define DS_S16(a) (*(volatile int16_t *)(uintptr_t)(a))
#define DS_F32(a) (*(volatile float *)(uintptr_t)(a))
extern float dc_vu0_vf[32][4], dc_vu0_acc[4];

#define NN_NODES  0x00873C7Cu   /* gp - 0x42F4: node table, 0x90 B per node {flags, s16 palette, s16 child +8, s16 next +0xA, matrix +0x30} */
#define NN_TRS    0x00873C80u   /* gp - 0x42F0: 0x30 B per node {translate, quaternion +0x10, scale +0x20} */
#define NN_STACK  0x00873C84u   /* gp - 0x42EC: matrix stack */
#define NN_BBOARD 0x00873C60u   /* gp - 0x4310: billboard rotation for func_00518AB0 */
#define NN_PAL    0x00873C70u   /* gp - 0x4300: palette, 64 B per slot */
#define NN_CBOBJ  0x00873C74u   /* gp - 0x42FC: per-node callback object (0: none) */
#define NN_CBARG  0x00873C78u   /* gp - 0x42F8 */
#define NN_SCALE  0x00872880u   /* gp - 0x56F0: float */

uint32_t func_0051DE70(uint32_t);
uint32_t func_0051E0E0(uint32_t);
uint32_t func_00518AB0(uint32_t, uint32_t);
uint32_t func_0051A470(uint32_t, uint32_t);
float func_00516C70(uint32_t);
uint32_t func_005165D0(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, float);
uint32_t Matrix4_Multiply(uint32_t, uint32_t, uint32_t);

static inline void ds_lq(float *v, uint32_t a) {
    const volatile float *s = (const volatile float *)(uintptr_t)(a & ~15u);
    const float x = s[0], y = s[1], z = s[2], w = s[3];
    v[0] = x; v[1] = y; v[2] = z; v[3] = w;
}
static inline void ds_sq(uint32_t a, const float *v) {
    volatile float *d = (volatile float *)(uintptr_t)(a & ~15u);
    const float x = v[0], y = v[1], z = v[2], w = v[3];
    d[0] = x; d[1] = y; d[2] = z; d[3] = w;
}
static inline void ds_gpr(float *v, float f) {   /* qmtc2 of mfc1 f: {bits, sign extension, 0, 0} */
    uint32_t u[4];
    memcpy(&u[0], &f, 4);
    u[1] = (uint32_t)((int32_t)u[0] >> 31); u[2] = 0; u[3] = 0;
    memcpy(v, u, 16);
}

/* func_005182E0. The four lq read all 64 source bytes before the first sq; when the 64-byte ranges are disjoint the
 * stores cannot change what is read, so the copy goes row by row through four registers, unrolled (b196p Dragon Road:
 * 0.73 ms/frame in the out-of-line copy as two 16-word loops through a stack buffer); overlapping ranges (d == s
 * included) keep the buffered order. */
#define DS_ROW(D, S, r) do { const uint32_t a_ = (S)[4 * (r)], b_ = (S)[4 * (r) + 1], c_ = (S)[4 * (r) + 2], \
    e_ = (S)[4 * (r) + 3]; (D)[4 * (r)] = a_; (D)[4 * (r) + 1] = b_; (D)[4 * (r) + 2] = c_; (D)[4 * (r) + 3] = e_; } while (0)
__attribute__((optimize("fp-contract=off")))
static inline void ds_copy(uint32_t d, uint32_t s) {   /* func_005182E0 */
    const volatile uint32_t *S = (const volatile uint32_t *)(uintptr_t)(s & ~15u);
    volatile uint32_t *D = (volatile uint32_t *)(uintptr_t)(d & ~15u);
    if ((d & ~15u) - (s & ~15u) + 63u > 126u) {   /* |D - S| >= 64: disjoint */
        DS_ROW(D, S, 0); DS_ROW(D, S, 1); DS_ROW(D, S, 2); DS_ROW(D, S, 3);
        return;
    }
    uint32_t w[16];
    for (int k = 0; k < 16; k++) w[k] = S[k];
    for (int k = 0; k < 16; k++) D[k] = w[k];
}

__attribute__((optimize("fp-contract=off")))
static inline void ds_trans(uint32_t d, uint32_t s, float x, float y, float z) {   /* func_005188A0 */
    float (*V)[4] = dc_vu0_vf, *A = dc_vu0_acc;
    ds_gpr(V[5], x); ds_gpr(V[6], y); ds_gpr(V[7], z);
    { const float z0 = V[0][0], t0 = z0 + z0, t1 = V[0][1] + z0, t2 = V[0][2] + z0, t3 = V[0][3] + z0;
      V[8][0] = t0; V[8][1] = t1; V[8][2] = t2; V[8][3] = t3; }
    ds_lq(V[1], s); ds_lq(V[2], s + 16); ds_lq(V[3], s + 32); ds_lq(V[4], s + 48);
    for (int l = 0; l < 3; l++) A[l] = V[1][l] * V[5][0];
    for (int l = 0; l < 3; l++) A[l] = A[l] + V[2][l] * V[6][0];
    for (int l = 0; l < 3; l++) A[l] = A[l] + V[3][l] * V[7][0];
    for (int l = 0; l < 3; l++) V[8][l] = A[l] + V[4][l] * V[0][3];
    ds_sq(d, V[1]); ds_sq(d + 16, V[2]); ds_sq(d + 32, V[3]); ds_sq(d + 48, V[8]);
}

__attribute__((optimize("fp-contract=off")))
static inline void ds_scale(uint32_t d, uint32_t s, float x, float y, float z) {   /* func_00518850 */
    float (*V)[4] = dc_vu0_vf;
    ds_gpr(V[5], x); ds_gpr(V[6], y); ds_gpr(V[7], z);
    ds_lq(V[1], s); ds_lq(V[2], s + 16);
    for (int l = 0; l < 3; l++) V[1][l] = V[1][l] * V[5][0];
    for (int l = 0; l < 3; l++) V[2][l] = V[2][l] * V[6][0];
    ds_lq(V[3], s + 32); ds_lq(V[4], s + 48);
    for (int l = 0; l < 3; l++) V[3][l] = V[3][l] * V[7][0];
    ds_sq(d, V[1]); ds_sq(d + 16, V[2]); ds_sq(d + 32, V[3]); ds_sq(d + 48, V[4]);
}

__attribute__((optimize("fp-contract=off")))
static inline void ds_quat(uint32_t d, uint32_t m, uint32_t q) {   /* func_00518590 */
    float (*V)[4] = dc_vu0_vf, *A = dc_vu0_acc;
    uint32_t qw[4];
    if (!(q & 3)) for (int k = 0; k < 4; k++) qw[k] = DS_W32(q + 4 * k);
    else for (int k = 0; k < 16; k++) ((uint8_t *)qw)[k] = *(volatile uint8_t *)(uintptr_t)(q + k);
    memcpy(V[8], qw, 16);
    const float qx = V[8][0], qy = V[8][1], qz = V[8][2], qw_ = V[8][3];
    { const float a = V[0][0] + V[0][0], b = V[0][1] + V[0][1], c = V[0][2] + V[0][2], e = V[0][3] + V[0][3];
      V[4][0] = a; V[4][1] = b; V[4][2] = c; V[4][3] = e; }
    V[5][0] = V[0][0] + qw_;
    V[6][1] = V[0][1] + qw_;
    V[7][2] = V[0][2] + qw_;
    V[5][1] = V[0][1] + qz;
    V[6][0] = V[0][0] - qz;
    V[7][0] = V[0][0] + qy;
    V[5][2] = V[0][2] - qy;
    V[6][2] = V[0][2] + qx;
    V[7][1] = V[0][1] - qx;
    for (int l = 0; l < 4; l++) A[l] = V[5][l] * qy;
    for (int l = 0; l < 4; l++) V[3][l] = A[l] - V[6][l] * qx;
    for (int l = 0; l < 4; l++) A[l] = V[7][l] * qx;
    for (int l = 0; l < 4; l++) V[2][l] = A[l] - V[5][l] * qz;
    for (int l = 0; l < 4; l++) A[l] = V[6][l] * qz;
    for (int l = 0; l < 4; l++) V[1][l] = A[l] - V[7][l] * qy;
    { const float two = V[4][3];
      for (int l = 0; l < 4; l++) V[3][l] = V[3][l] * two;
      for (int l = 0; l < 4; l++) V[2][l] = V[2][l] * two;
      for (int l = 0; l < 4; l++) V[1][l] = V[1][l] * two; }
    V[3][2] = V[3][2] + V[0][3];
    V[2][1] = V[2][1] + V[0][3];
    V[1][0] = V[1][0] + V[0][3];
    ds_lq(V[5], m); ds_lq(V[6], m + 16); ds_lq(V[7], m + 32); ds_lq(V[8], m + 48);
    for (int r = 0; r < 3; r++) {
        const float x = V[1 + r][0], y = V[1 + r][1], z = V[1 + r][2];
        for (int l = 0; l < 4; l++) A[l] = V[5][l] * x;
        for (int l = 0; l < 4; l++) A[l] = A[l] + V[6][l] * y;
        for (int l = 0; l < 4; l++) V[10 + r][l] = A[l] + V[7][l] * z;
    }
    for (int l = 0; l < 4; l++) V[13][l] = V[8][l] * V[0][3];
    ds_sq(d, V[10]); ds_sq(d + 16, V[11]); ds_sq(d + 32, V[12]); ds_sq(d + 48, V[13]);
}

static inline void ds_push(uint32_t s, uint32_t src) {   /* func_0051CD20 */
    if (DS_W32(s + 4) < DS_W32(s)) {
        const uint32_t top = DS_W32(s + 0xC);
        ds_copy(top + 0x40, src ? src : top);
        DS_W32(s + 0xC) = DS_W32(s + 0xC) + 0x40;
        DS_W32(s + 4) = DS_W32(s + 4) + 1;
    }
}
static inline void ds_pop(uint32_t s) {   /* func_0051CD90 */
    if (DS_W32(s + 4)) {
        DS_W32(s + 0xC) = DS_W32(s + 0xC) - 0x40;
        DS_W32(s + 4) = DS_W32(s + 4) - 1;
    }
}

uint32_t __wrap_func_005182E0(uint32_t a0, uint32_t a1) { ds_copy(a0, a1); return 0; }
uint32_t __wrap_func_005188A0(uint32_t a0, uint32_t a1, float f12, float f13, float f14) { ds_trans(a0, a1, f12, f13, f14); return 0; }
uint32_t __wrap_func_00518850(uint32_t a0, uint32_t a1, float f12, float f13, float f14) { ds_scale(a0, a1, f12, f13, f14); return 0; }
uint32_t __wrap_func_00518590(uint32_t a0, uint32_t a1, uint32_t a2) { ds_quat(a0, a1, a2); return 0; }
uint32_t __wrap_func_0051CD00(uint32_t a0) { return DS_W32(a0 + 0xC); }
uint32_t __wrap_func_0051CD20(uint32_t a0, uint32_t a1) { ds_push(a0, a1); return 0; }
uint32_t __wrap_func_0051CD90(uint32_t a0) { ds_pop(a0); return 0; }

/* ds_trans + ds_quat + ds_scale of one node in one pass (the same products and sums in the same order; vf0 = {0,0,0,1},
 * so the sums with its lanes are written out): d = the pushed matrix, s = the parent's (d == s allowed: a column is read
 * before it is written). The VU0 file is not touched: ds_tree says when that shows. */
__attribute__((optimize("fp-contract=off")))
static void ds_node(uint32_t d, uint32_t s, uint32_t trs) {
    const float *T = (const float *)(uintptr_t)trs, *S = (const float *)(uintptr_t)(s & ~15u);
    float *D = (float *)(uintptr_t)(d & ~15u);
    float k[15];   /* the rotation's columns with the translation below, then the scale: the order the kernel reads */
    {   const float x = T[4], y = T[5], z = T[6], w = T[7], o = 0.0f, one = 1.0f;
        const float pw = o + w, pz = o + z, nz = o - z, py = o + y, ny = o - y, px = o + x, nx = o - x;
        float t;
        t = nz * z - py * y; k[0] = (t + t) + one;
        t = pw * z - nx * y; k[4] = t + t;
        t = px * z - pw * y; k[8] = t + t;
        t = py * x - pw * z; k[1] = t + t;
        t = nx * x - pz * z; k[5] = (t + t) + one;
        t = pw * x - ny * z; k[9] = t + t;
        t = pw * y - nz * x; k[2] = t + t;
        t = pz * y - pw * x; k[6] = t + t;
        t = ny * y - px * x; k[10] = (t + t) + one;
        k[3] = T[0]; k[7] = T[1]; k[11] = T[2]; k[12] = T[8]; k[13] = T[9]; k[14] = T[10];
    }
#ifdef __sh__
    {   const float *p = k; uint32_t n = 3;
        __asm__ __volatile__(   /* paired for the SH7750 (LS / EX with FE), loads two issues before their use; ~33 cycles a column */
        "1: fmov.s @%[s],fr8\n   add #16,%[s]\n"
        "   fmov.s @%[p]+,fr0\n"
        "   fmov.s @%[p]+,fr1\n  fmul fr8,fr0\n"
        "   fmov.s @%[p]+,fr2\n  fmul fr8,fr1\n"
        "   fmov.s @%[p]+,fr3\n  fmul fr8,fr2\n"
        "   fmov.s @%[s],fr9\n   fmul fr8,fr3\n"
        "   add #16,%[s]\n       fmov.s @%[p]+,fr4\n"
        "   fmov.s @%[p]+,fr5\n  fmul fr9,fr4\n"
        "   fmov.s @%[p]+,fr6\n  fmul fr9,fr5\n"
        "   fmov.s @%[p]+,fr7\n  fmul fr9,fr6\n"
        "   fmov.s @%[s],fr10\n  fmul fr9,fr7\n"
        "   add #16,%[s]\n       fadd fr4,fr0\n"
        "   fmov.s @%[p]+,fr4\n  fadd fr5,fr1\n"
        "   fmov.s @%[p]+,fr5\n  fadd fr6,fr2\n"
        "   fmov.s @%[p]+,fr6\n  fmul fr10,fr4\n"
        "   fmov.s @%[p]+,fr8\n  fmul fr10,fr5\n"
        "   fmov.s @%[s],fr11\n  fmul fr10,fr6\n"
        "   add #-44,%[s]\n      fadd fr7,fr3\n"
        "   dt %[n]\n            fmul fr10,fr8\n"
        "   fadd fr4,fr0\n       fmov.s @%[p]+,fr4\n"
        "   fadd fr5,fr1\n       fmov.s @%[p]+,fr5\n"
        "   fadd fr6,fr2\n       fmov.s @%[p]+,fr6\n"
        "   fadd fr8,fr3\n       add #-60,%[p]\n"
        "   fmul fr4,fr0\n"
        "   fmul fr5,fr1\n"
        "   fmul fr6,fr2\n"
        "   fadd fr11,fr3\n      fmov.s fr0,@%[d]\n"
        "   add #16,%[d]\n"
        "   fmov.s fr1,@%[d]\n   add #16,%[d]\n"
        "   fmov.s fr2,@%[d]\n   add #16,%[d]\n"
        "   fmov.s fr3,@%[d]\n"
        "   bf.s 1b\n             add #-44,%[d]\n"
        /* w: not scaled, 1 in the last row */
        "   fmov.s @%[s],fr8\n   add #16,%[s]\n"
        "   fmov.s @%[p]+,fr0\n"
        "   fmov.s @%[p]+,fr1\n  fmul fr8,fr0\n"
        "   fmov.s @%[p]+,fr2\n  fmul fr8,fr1\n"
        "   fmov.s @%[s],fr9\n   fmul fr8,fr2\n"
        "   add #4,%[p]\n        add #16,%[s]\n"
        "   fmov.s @%[p]+,fr4\n"
        "   fmov.s @%[p]+,fr5\n  fmul fr9,fr4\n"
        "   fmov.s @%[p]+,fr6\n  fmul fr9,fr5\n"
        "   fmov.s @%[s],fr10\n  fmul fr9,fr6\n"
        "   add #4,%[p]\n        fldi1 fr3\n"
        "   fadd fr4,fr0\n       fmov.s @%[p]+,fr4\n"
        "   fadd fr5,fr1\n       fmov.s @%[p]+,fr5\n"
        "   fadd fr6,fr2\n       fmov.s @%[p]+,fr6\n"
        "   fmul fr10,fr4\n"
        "   fmul fr10,fr5\n"
        "   fmul fr10,fr6\n"
        "   fadd fr4,fr0\n"
        "   fadd fr5,fr1\n"
        "   fadd fr6,fr2\n"
        "   fmov.s fr0,@%[d]\n   add #16,%[d]\n"
        "   fmov.s fr1,@%[d]\n   add #16,%[d]\n"
        "   fmov.s fr2,@%[d]\n   add #16,%[d]\n"
        "   fmov.s fr3,@%[d]\n"
        : [s] "+r"(S), [d] "+r"(D), [p] "+r"(p), [n] "+r"(n) : "m"(k)
        : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7", "fr8", "fr9", "fr10", "fr11", "t", "memory");
    }
#else   /* the same operations (host tests; tests/asm_c/drawsub_sh4.c compares the two on the SH-4) */
    for (int l = 0; l < 4; l++) {
        const float a = S[l], b = S[4 + l], c = S[8 + l], e = S[12 + l];
        float r0 = (a * k[0] + b * k[4]) + c * k[8], r1 = (a * k[1] + b * k[5]) + c * k[9], r2 = (a * k[2] + b * k[6]) + c * k[10], r3 = 1.0f;
        if (l < 3) { r0 *= k[12]; r1 *= k[13]; r2 *= k[14]; r3 = ((a * k[3] + b * k[7]) + c * k[11]) + e; }
        D[l] = r0; D[4 + l] = r1; D[8 + l] = r2; D[12 + l] = r3;
    }
#endif
}
/* Matrix4_Multiply (d, a, b) without the VU0 file; d apart from a and b. Two columns of a at a time. */
__attribute__((optimize("fp-contract=off")))
void dc_ds_mul(uint32_t d, uint32_t a, uint32_t b) {   /* also dc_particle.c */
    const float *A = (const float *)(uintptr_t)(a & ~15u), *B = (const float *)(uintptr_t)(b & ~15u);
    float *D = (float *)(uintptr_t)(d & ~15u);
#ifdef __sh__
    uint32_t n = 2, m;
    __asm__ __volatile__(
        "1: fmov.s @%[a]+,fr4\n  mov #4,%[m]\n"
        "   fmov.s @%[a],fr8\n   add #12,%[a]\n"
        "   fmov.s @%[a]+,fr5\n"
        "   fmov.s @%[a],fr9\n   add #12,%[a]\n"
        "   fmov.s @%[a]+,fr6\n"
        "   fmov.s @%[a],fr10\n  add #12,%[a]\n"
        "   fmov.s @%[a]+,fr7\n  dt %[n]\n"          /* T is set again by the row loop: kept in n */
        "   fmov.s @%[a],fr11\n  add #-44,%[a]\n"
        "2: fmov.s @%[b]+,fr0\n"
        "   fmov.s @%[b]+,fr2\n"
        "   fmov fr0,fr1\n       fmul fr4,fr0\n"
        "   fmov.s @%[b]+,fr12\n fmul fr8,fr1\n"
        "   fmov fr2,fr3\n       fmul fr5,fr2\n"
        "   fmov.s @%[b]+,fr14\n fmul fr9,fr3\n"
        "   fmov fr12,fr13\n     fmul fr6,fr12\n"
        "   fmov fr14,fr15\n     fadd fr2,fr0\n"
        "   dt %[m]\n            fadd fr3,fr1\n"
        "   fmul fr10,fr13\n"
        "   fadd fr12,fr0\n"
        "   fmul fr7,fr14\n"
        "   fadd fr13,fr1\n"
        "   fmul fr11,fr15\n"
        "   fadd fr14,fr0\n"
        "   fadd fr15,fr1\n"
        "   fmov.s fr0,@%[d]\n   add #4,%[d]\n"
        "   fmov.s fr1,@%[d]\n"
        "   bf.s 2b\n             add #12,%[d]\n"
        "   tst %[n],%[n]\n      add #-64,%[b]\n"
        "   bf.s 1b\n             add #-56,%[d]\n"
        : [a] "+r"(A), [b] "+r"(B), [d] "+r"(D), [n] "+r"(n), [m] "=&r"(m) :
        : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7", "fr8", "fr9", "fr10", "fr11", "fr12", "fr13", "fr14",
          "fr15", "t", "memory");
#else
    float t[16];
    for (int j = 0; j < 4; j++)
        for (int l = 0; l < 4; l++)
            t[4 * j + l] = ((A[l] * B[4 * j] + A[4 + l] * B[4 * j + 1]) + A[8 + l] * B[4 * j + 2]) + A[12 + l] * B[4 * j + 3];
    memcpy(D, t, 64);
#endif
}
static inline int ds_apart(uint32_t a, uint32_t b) { return (a & ~15u) - (b & ~15u) + 63u > 126u; }

/* follow: the node walked after n's subtree (-1: none). Each node step writes vf1-vf8, vf10-vf13 and ACC whole, so what
 * one leaves there only shows when no other plain node comes next: at the end of the walk, and at a node handed to
 * func_0051DE70 / func_0051E0E0 (translated code). `keep` = that case: Matrix4_Multiply (its wrap leaves the file as the
 * original) or, for a node without the product, the steps apart. The per-node callees 0x516C70 / 0x5165D0 have no VU0
 * code; 0x518AB0 / 0x51A470 read no register they have not written. */
static void ds_tree(uint32_t n, int32_t follow) {
    for (;;) {
        const uint32_t nd = DS_W32(NN_NODES) + n * 0x90u, trs = DS_W32(NN_TRS) + n * 0x30u;
        const uint32_t fl = DS_W32(nd);
        if (fl & 0x4000) { ds_push(DS_W32(NN_STACK), 0); func_0051DE70(n); ds_pop(DS_W32(NN_STACK)); return; }
        if (fl & 0x8000) { ds_push(DS_W32(NN_STACK), 0); func_0051E0E0(n); ds_pop(DS_W32(NN_STACK)); return; }
        const int32_t child = DS_S16(nd + 8), next = DS_S16(nd + 0xA), then = next != -1 ? next : follow;
        const int32_t up = child != -1 ? child : then;
        const int keep = up == -1 || (DS_W32(DS_W32(NN_NODES) + (uint32_t)up * 0x90u) & 0xC000u);
        const int32_t pal = DS_S16(nd + 4);
        uint32_t top;
        if ((fl & 0x1C1000u) || (keep && (pal == -1 || (fl & 8)))) {
            ds_push(DS_W32(NN_STACK), 0);
            top = DS_W32(DS_W32(NN_STACK) + 0xC);
            ds_trans(top, top, DS_F32(trs), DS_F32(trs + 4), DS_F32(trs + 8));
            const uint32_t f2 = DS_W32(nd);
            if (f2 & 0x1000) func_00518AB0(top, DS_W32(NN_BBOARD));
            else if (f2 & 0x1C0000u) {
                if (f2 & 0x40000u) func_0051A470(top, 0);
                if (DS_W32(nd) & 0x80000u) func_0051A470(top, 1);
                if (DS_W32(nd) & 0x100000u) func_0051A470(top, 2);
            }
            ds_quat(top, top, trs + 0x10);
            ds_scale(top, top, DS_F32(trs + 0x20), DS_F32(trs + 0x24), DS_F32(trs + 0x28));
        } else {   /* the push's copy goes straight into the product */
            const uint32_t s = DS_W32(NN_STACK), par = DS_W32(s + 0xC);
            top = par;
            if (DS_W32(s + 4) < DS_W32(s)) {
                DS_W32(s + 0xC) = top = par + 0x40;
                DS_W32(s + 4) = DS_W32(s + 4) + 1;
            }
            ds_node(top, par, trs);
        }
        if (pal != -1) {
            const uint32_t d = DS_W32(NN_PAL) + ((uint32_t)pal << 6), m = nd + 0x30;
            if (DS_W32(nd) & 8) ds_copy(d, top);
            else if (keep || !ds_apart(d, top) || !ds_apart(d, m)) Matrix4_Multiply(d, top, m);
            else dc_ds_mul(d, top, m);
        }
        if (DS_W32(NN_CBOBJ)) {
            if (!n && DS_W32(NN_CBARG)) DS_F32(NN_SCALE) = func_00516C70(top);
            func_005165D0(DS_W32(NN_CBOBJ), DS_W32(NN_NODES), n, top, DS_W32(NN_CBARG), DS_F32(NN_SCALE));
        }
        if (child != -1) ds_tree((uint32_t)child, then);
        ds_pop(DS_W32(NN_STACK));
        if (next == -1) return;
        n = (uint32_t)next;
    }
}
uint32_t __wrap_func_0051D6D0(uint32_t a0) { ds_tree(a0, -1); return 0; }
