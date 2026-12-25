/* func_003D4FD0 (p, q, a, b, c, out) -> 1 / -1 / 0 -- (bin2asm, no decomp source): segment p q against the triangle a b c. Both ends on one
 * side, both on the plane, or p = q: 0. The point where it meets the plane has to lie on the inner side of every edge (cosine of the
 * normals not below the constant at gp - 0x7A90); it goes to out. 1: q lies on the normal's side, -1: p does, 0: an end on the plane.
 * The original keeps every step in a vector object on its stack (39 calls). The edges' tests end at the first that fails.
 * Verification: tests/asm_c/test_other.sh. */
#include "vec3.h"
static int outside(const V3 &e, const V3 &n, const V3 &d) {
    return v_dot(n, v_unit(v_cross(e, d))) < *(const f32 *)(uintptr_t)0x008704E0u;
}
extern "C" u32 func_003D4FD0(u32 p_, u32 q_, u32 a_, u32 b_, u32 c_, u32 o_) {   /* argmask: 6 0 0 - */
    const V3 p = v_get(p_), q = v_get(q_);
    if (p.x == q.x && p.y == q.y && p.z == q.z) return 0;
    const V3 a = v_get(a_), b = v_get(b_), c = v_get(c_);
    const V3 ab = v_sub(b, a), bc = v_sub(c, b), n = v_unit(v_cross(ab, bc));
    const f32 hp = v_dot(v_sub(p, a), n), hq = v_dot(v_sub(q, a), n);
    if (hp == 0.0f && hq == 0.0f) return 0;
    if (!(hp * hq <= 0.0f)) return 0;
    const f32 l = v_len(n), dp = ee_div(__builtin_fabsf(hp), l), dq = ee_div(__builtin_fabsf(hq), l), k = ee_div(dp, dp + dq);
    const V3 x = v_add(v_mul(p, 1.0f - k), v_mul(q, k));
    if (outside(ab, n, v_sub(x, b)) || outside(bc, n, v_sub(x, c)) || outside(v_sub(a, c), n, v_sub(x, a))) return 0;
    f32 *o = (f32 *)(uintptr_t)o_;
    o[0] = x.x; o[1] = x.y; o[2] = x.z;
    return hp < 0.0f && 0.0f <= hq ? 1u : hq <= 0.0f && 0.0f < hp ? 0xFFFFFFFFu : 0u;
}
