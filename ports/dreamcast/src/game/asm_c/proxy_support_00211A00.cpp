/* func_00211A00 (proxy, result, down, keep contacts, dt): what the proxy stands on: the solver pushed down once; result + 0 supported, + 0x10 mean normal,
 * + 0x20 mean velocity of the ground, + 0x30 state (0 none, 1 stands, 2 slides). Test: tests/asm_c/test_charproxy.sh. */
#include "proxy.h"
extern "C" u32 func_00212420(u32 self, u32 col);
V_INL f32 unit_of(const f32 *a) { const f32 l = dot3(a, a); return l == 0.0f ? 0.0f : 1.0f / ee_root(l); }
extern "C" u32 func_00211A00(u32 self, u32 out, u32 down_, u32 keep, f32 dt) {   /* argmask: 4 1 0 - */
    Collector col __attribute__((aligned(16)));
    Solver s __attribute__((aligned(16)));
    Solved o __attribute__((aligned(16)));
    Arr planes, touched, speeds;
    collector_make(col, self);
    f32 down[3];
    for (int i = 0; i < 3; i++) down[i] = F(down_ + 4 * i);
    if (!keep) { func_00212420(self, P(&col)); collector_tell(col); }

    arr_get(planes, W(self + 0x40) + W(self + 0xD4) + 10, 64);
    const u32 n = W(self + 0xD4);
    planes.n = n;
    planes_make(self, planes, n, nullptr, 0.0f);
    touched.n = speeds.n = 0;
    arr_get(touched, W(self + 0x40) + planes.n, 16);
    arr_get(speeds, W(self + 0x40) + planes.n, 16);
    for (int i = 0; i < 3; i++) s.vel.v[i] = down[i];
    s.vel.v[3] = 0.0f;
    s.dt = dt; s.dt_min = F(0x0087006Cu);
    s.planes = planes.p; s.n = planes.n;
    solver_surface(s, self);
    o.touched = touched.p;
    func_00213050(self, self + 0xD0, P(&s));
    arr_need(speeds, s.n, 16); speeds.n = s.n;
    arr_need(touched, s.n, 16); touched.n = s.n;
    arr_need(planes, s.n, 64); planes.n = s.n;
    for (u32 i = 0; (s32)i < (s32)s.n; i++) {   /* the planes stand still for the solver */
        u32 *v = (u32 *)(uintptr_t)(planes.p + i * 64 + 0x10), *k = (u32 *)(uintptr_t)(speeds.p + i * 16);
        for (int j = 0; j < 4; j++) { k[j] = v[j]; v[j] = 0; }
    }
    func_005B1620(P(&s), P(&o));

    f32 *v = o.pos.v;
    U8(out) = 0;
    if (near3(v, down)) {
        W(out + 0x30) = 0;
        W(out + 0x28) = W(out + 0x24) = W(out + 0x20) = 0;
    } else {
        u32 state = 1;
        if (!(dot3(v, v) < F(0x00870124u))) {
            const f32 k = unit_of(v), x = v[0] * k, y = v[1] * k, z = v[2] * k;
            const f32 c = y * down[1] + x * down[0] + z * down[2], lim = F(self + 0x60);
            if (1.0f - c * c < lim * lim) state = 2;
        }
        W(out + 0x30) = state;
        U8(out) = 1;
        f32 nrm[3] = { 0.0f, 0.0f, 0.0f }, vel[3] = { 0.0f, 0.0f, 0.0f };
        s32 count = 0;
        for (u32 i = 0; (s32)i < (s32)s.n; i++) {
            if (!U8(touched.p + i * 16)) continue;
            const f32 *p = (const f32 *)(uintptr_t)(planes.p + i * 64), *k = (const f32 *)(uintptr_t)(speeds.p + i * 16);
            if (!(dot3(p, down) < F(0x00870200u))) continue;
            count++;
            for (int j = 0; j < 3; j++) { nrm[j] = nrm[j] + p[j]; vel[j] = vel[j] + k[j]; }
        }
        if (count <= 0) U8(out) = 0;
        else {
            const f32 k = unit_of(nrm), inv = 1.0f / (f32)count;
            for (int j = 0; j < 3; j++) { F(out + 0x10 + 4 * j) = nrm[j] * k; F(out + 0x20 + 4 * j) = vel[j] * inv; }
        }
    }
    arr_drop(speeds, 16);
    arr_drop(touched, 16);
    arr_drop(planes, 64);
    collector_drop(col);
    return 0;
}
