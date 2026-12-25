/* func_005D66B0 (info, step, accumulators, motions, n, off) -- Havok, step of n rigid motions after the solver: 0x80 bytes of accumulator
 * each, new velocity +0x10 and angular +0x20, the velocities of this step's movement +0x40 and +0x50. By type (+8) which of them the
 * motion keeps and whether the angular one is in its own axes; 1, 7 and above 9 do not move. The rest is hk_motion.h.
 * Verification: tests/asm_c/test_hkmotion.sh (translated original against this, host). */
#pragma GCC optimize("Os", "no-ivopts")
#include "hk_motion.h"
extern "C" u32 func_005D66B0(u32 info, u32 step, u32 acc, u32 list, u32 n, u32 off) {   /* argmask: 6 0 0 - */
    s32 best = 0x7FFFFFFF;
    for (s32 i = (s32)n; i > 0; i--, list += 4, acc += 0x80) {
        const u32 M = U32(list) + off, ty = U8(M + 8);
        f32 v[8], L[3]; f32 *V = FP(M + 0xD0), *W = FP(M + 0xE0);
        if (ty < 10 && ty != 7 && ty != 1) {
            const f32 *a = FP(acc + 0x10), *r = FP(acc + 0x50); const f32 rx = r[0], ry = r[1], rz = r[2];
            cp4(v, FP(acc + 0x40)); cp4(v + 4, r);
            switch (ty) {
            case 0: case 4: case 8: {
                const f32 *w = at(a, 4); const f32 x = ld(w), y = ld(w), z = ld(w);
                if (ty == 8) momentum(M, x, y, z, L);
                cp4(V, a); turned(M, x, y, z, W); U32(M + 0xEC) = 0; turned(M, rx, ry, rz, v + 4); v[7] = 0.0f; break;
            }
            case 5: cp4(V, v); cp4(W, v + 4); turned(M, rx, ry, rz, v + 4); v[7] = 0.0f; break;
            case 3: cp4(V, v); cp4(W, v + 4); break;
            case 6: cp4(v, V); cp4(v + 4, W); break;
            default: cp4(V, a); cp4(W, a + 4); break;   /* 2, 9 */
            }
            limited(v);
            hk_motion_move(step, M, v);
            if (ty == 8) hk_motion_spin(M, L);
        }
        hk_motion_clamp(M + 0xD0, VMAX(M, 0xBC)); hk_motion_clamp(M + 0xE0, VMAX(M, 0xBD));
        best = hk_motion_rest(info, M, best);
    }
    return (u32)best;
}
