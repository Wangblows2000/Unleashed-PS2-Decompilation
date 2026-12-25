/* func_002100B0 (proxy, plane out, contact, remaining time): a contact as a plane of the solver: normal, distance less the kept one, friction, the
 * body's velocity at the point, priority. See proxy.h. Test: tests/asm_c/test_charproxy.sh. */
#include "proxy.h"
extern "C" u32 func_002100B0(u32 self, u32 d_, u32 c_, f32 dt) {   /* argmask: 3 1 0 - */
    f32 *d = (f32 *)(uintptr_t)d_;
    const f32 *c = (const f32 *)(uintptr_t)c_, *n = c + 4;
    d[0] = n[0]; d[1] = n[1]; d[2] = n[2];
    f32 dist = n[3] - F(self + 0x44);
    if (__builtin_fabsf(dist) <= 0x1.4f8b58p-17f) dist = 0.0f;   /* < 1e-5 as a double */
    d[8] = F(self + 0x4C); d[11] = F(self + 0x50); d[9] = F(self + 0x54); d[10] = F(self + 0x58);
    f32 *v = d + 4;
    v[0] = v[1] = v[2] = v[3] = 0.0f;
    W(d_ + 0x30) = 0;
    if (const u32 b = body_of(c_)) {
        const u32 kind = U8(b + 0xD8);
        if (kind == 6 || kind == 7) point_velocity(b, c, v);
        else {   /* a moved body: from its last two positions */
            const f32 *a = (const f32 *)(uintptr_t)(b + 0x120), *e = a + 4, *w = (const f32 *)(uintptr_t)(b + 0x170);
            const f32 k = e[3], wx = k * w[0], wy = k * w[1], wz = k * w[2], x = c[0] - e[0], y = c[1] - e[1], z = c[2] - e[2];
            v[0] = (wy * z - wz * y) + (e[0] - a[0]) * k;
            v[1] = (wz * x - wx * z) + (e[1] - a[1]) * k;
            v[2] = (wx * y - wy * x) + (e[2] - a[2]) * k;
            v[3] = 0.0f + (e[3] - a[3]) * k;
        }
        dist = (0.0f + dist) - dt * dot3(v, d);
        if (kind == 7) W(d_ + 0x30) = 2;
        else if (kind == 6) W(d_ + 0x30) = 1;
    }
    if (dist < -EPS2) {   /* inside: out with a limited speed */
        const f32 s = F(self + 0x5C) * -dist;
        for (int i = 0; i < 4; i++) v[i] = (0.0f + v[i]) + s * n[i];
        dist = 0.0f;
    }
    d[3] = dist;
    return 0;
}
