/* Matrix4_Multiply (func_005184C0) in C: the same float operations in the same order as the translated original and the
 * VU0 register file it leaves. th-gamefast (m4) compares it with the original on the host; tests/mem/mat4_eq.c compares
 * the game's SH-4 version (src/platform/dc_mat4.c) with it on the SH-4. */
#include <stdint.h>
extern float dc_vu0_vf[32][4], dc_vu0_acc[4];
__attribute__((optimize("fp-contract=off"))) uint32_t mat4_ref(uint32_t a0, uint32_t a1, uint32_t a2) {
    /* vf1-vf8 = the a / b rows first (every input read before dst is written: dst may be a or b), then each row from
     * those copies straight into vf10-vf13 and dst (b105 DR PROF: 2.28 ms/frame for the loop version) */
    typedef uint32_t gf_m4w __attribute__((may_alias));
    const gf_m4w *A = (const gf_m4w *)(uintptr_t)(a1 & ~15u), *B = (const gf_m4w *)(uintptr_t)(a2 & ~15u);
    gf_m4w *VA = (gf_m4w *)&dc_vu0_vf[1][0], *VB = (gf_m4w *)&dc_vu0_vf[5][0];
    float *D = (float *)(uintptr_t)(a0 & ~15u);
#define GF_M4_CP(k) VA[k] = A[k], VB[k] = B[k]
    GF_M4_CP(0); GF_M4_CP(1); GF_M4_CP(2); GF_M4_CP(3); GF_M4_CP(4); GF_M4_CP(5); GF_M4_CP(6); GF_M4_CP(7);
    GF_M4_CP(8); GF_M4_CP(9); GF_M4_CP(10); GF_M4_CP(11); GF_M4_CP(12); GF_M4_CP(13); GF_M4_CP(14); GF_M4_CP(15);
#undef GF_M4_CP
    {   /* restrict in this block only: nothing here writes the copies; dst never points into the VU0 file */
    const float *__restrict V = &dc_vu0_vf[0][0];
    float *__restrict R = &dc_vu0_vf[10][0];
    /* two output columns at a time: their 8 a-elements stay in registers while the 4 b rows stream past */
#define GF_M4_EL(j, l) { float a = m0##l * b0; a = a + m1##l * b1; a = a + m2##l * b2; \
                         if ((j) == 3) dc_vu0_acc[l] = a; \
                         const float r = a + m3##l * b3; R[4 * (j) + (l)] = r; D[4 * (j) + (l)] = r; }
#define GF_M4_ROW(j, l, k) { const float b0 = V[20 + 4 * (j)], b1 = V[21 + 4 * (j)], b2 = V[22 + 4 * (j)], b3 = V[23 + 4 * (j)]; \
                             GF_M4_EL(j, l) GF_M4_EL(j, k) }
#define GF_M4_COLS(l, k) { const float m0##l = V[4 + (l)], m1##l = V[8 + (l)], m2##l = V[12 + (l)], m3##l = V[16 + (l)], \
                                       m0##k = V[4 + (k)], m1##k = V[8 + (k)], m2##k = V[12 + (k)], m3##k = V[16 + (k)]; \
                           GF_M4_ROW(0, l, k) GF_M4_ROW(1, l, k) GF_M4_ROW(2, l, k) GF_M4_ROW(3, l, k) }
    GF_M4_COLS(0, 1) GF_M4_COLS(2, 3)
    }
#undef GF_M4_COLS
#undef GF_M4_ROW
#undef GF_M4_EL
    return 0;
}
