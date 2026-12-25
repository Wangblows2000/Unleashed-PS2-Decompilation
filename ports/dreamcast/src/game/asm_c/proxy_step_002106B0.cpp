/* func_002106B0 (proxy, position, velocity, time left, dt): one step of the proxy: cast along the velocity, contact list, planes, solver;
 * if the solver turned the way, a second cast along the new one, up to its first new contact. Test: tests/asm_c/test_charproxy.sh. */
#include "proxy.h"
extern "C" u32 func_002125B0(u32 self, u32 a1, f32 dt);
struct CastIn { Vec to; f32 more, start; u32 pad[2]; };
extern "C" {
u32 func_005F38B0(void), func_005F38C0(void), func_0054A410(u32 lock), func_0054A4D0(u32 lock);
}
static NOI void cast(u32 self, u32 pos, CastIn *in, Collector *hits, Collector *start) {
    const u32 ph = W(self + 0x24), w = W(ph + 8);   /* the phantom, its world */
    if (w) { func_005F38B0(); func_0054A410(w + 0x98); func_0054A410(W(w + 0x54) + 8); }
    static dc_ic_t ic;
    ((u32 (*)(u32, u32, u32, u32, u32))mips_ic(&ic, W(W(ph) + 0x3C)))(ph, pos, P(in), P(hits), P(start));
    if (w) { func_0054A4D0(W(w + 0x54) + 8); func_0054A4D0(w + 0x98); func_005F38C0(); }
}
static NOI void sort_along(Collector *c, const f32 *v) {   /* distances along the way to distances along the normals; the former in the position's fourth word */
    func_00587870(P(c));
    f32 *h = (f32 *)(uintptr_t)c->hits;
    for (s32 i = (s32)c->n; i > 0; i--, h += 12) { h[3] = h[7]; h[7] = h[7] * -(v[1] * h[5] + v[0] * h[4] + v[2] * h[6]); }
}
static NOI f32 part_way(u32 self, f32 *pos, const Solved &s, const f32 *hit, const f32 *to) {   /* 0x2105C0 */
    const f32 *v = s.vel.v, *n = hit + 4;
    const f32 len = ee_root(v[1] * v[1] + v[0] * v[0] + v[2] * v[2]);
    const f32 along = -ee_div(v[1] * n[1] + v[0] * n[0] + v[2] * n[2], len);
    f32 t = hit[3] - ee_div(ee_div(F(self + 0x44), along), len);
    if (!(t < 1.0f)) t = 1.0f;
    if (!(0.0f <= t)) t = 0.0f;
    const f32 r = 1.0f - t;
    for (int i = 0; i < 4; i++) pos[i] = t * to[i] + r * pos[i];
    return s.dt * t;
}
extern "C" u32 func_002106B0(u32 self, u32 pos_, u32 vel_, u32 left_, f32 dt) {   /* argmask: 4 1 0 - */
    f32 *pos = (f32 *)(uintptr_t)pos_, *vel = (f32 *)(uintptr_t)vel_, *left = (f32 *)(uintptr_t)left_;
    const f32 *way = (const f32 *)(uintptr_t)(self + 0xC0);
    Collector hits __attribute__((aligned(16))), start __attribute__((aligned(16)));
    CastIn in __attribute__((aligned(16)));
    in.more = F(0x0087008Cu); in.start = F(self + 0x44) + F(self + 0x48);
    collector_make(hits, self);
    collector_make(start, self);
    for (int i = 0; i < 3; i++) in.to.v[i] = pos[i] + way[i];
    in.to.v[3] = pos[3] + 0.0f;
    cast(self, pos_, &in, &hits, &start);
    if ((s32)hits.n > 0) sort_along(&hits, way);
    collector_tell(hits);
    collector_tell(start);
    func_0020F630(self, P(&start), P(&hits));

    Arr planes, touched;
    u32 n = W(self + 0xD4);
    arr_get(planes, W(self + 0x40) + n + 10, 64);
    n = W(self + 0xD4);
    planes.n = n;
    planes_make(self, planes, n, left, dt);
    Solver s __attribute__((aligned(16)));
    Solved o __attribute__((aligned(16)));
    n = W(self + 0x40) + planes.n;
    touched.n = 0;
    arr_get(touched, n, 16);
    touched.n = W(self + 0x40) + planes.n;
    s.planes = planes.p; s.n = planes.n;
    for (int i = 0; i < 4; i++) s.vel.v[i] = vel[i];
    const f32 v2 = vel[1] * vel[1] + vel[0] * vel[0] + vel[2] * vel[2];
    s.dt = *left;
    s.dt_min = v2 == 0.0f ? 0.0f : 0.5f * ee_div(F(self + 0x44), v2);
    solver_surface(s, self);
    func_00213050(self, self + 0xD0, P(&s));
    o.touched = touched.p;
    func_005B1620(P(&s), P(&o));
    func_002125B0(self, self + 0xA0, dt);

    bool free_way = near3(way, o.vel.v);
    if (!free_way) {
        for (int i = 0; i < 4; i++) in.to.v[i] = pos[i] + o.vel.v[i];
        hits.n = 0; hits.early = F(0x008700E0u);
        cast(self, pos_, &in, &hits, nullptr);
        free_way = true;
        if ((s32)hits.n > 0) {
            sort_along(&hits, o.vel.v);
            free_way = false;
            /* contacts that the list has already do not stop it */
            while (func_00210010(self, hits.hits) != 0xFFFFFFFFu) {
                const s32 m = (s32)--hits.n;
                for (s32 i = 0; i < m; i++) copy_contact(hits.hits + (u32)i * 48, hits.hits + (u32)(i + 1) * 48);
                if (m <= 0) { free_way = true; break; }
            }
            if ((s32)hits.n > 0) contact_push(self, hits.hits);
        }
    }
    if (free_way) {
        for (int i = 0; i < 4; i++) pos[i] = pos[i] + o.vel.v[i];
        *left = *left - o.dt;
    } else *left = *left - part_way(self, pos, o, (const f32 *)(uintptr_t)hits.hits, in.to.v);
    u32 *w = (u32 *)(uintptr_t)way; const u32 *ov = (const u32 *)o.vel.v;
    w[0] = ov[0]; w[1] = ov[1]; w[2] = ov[2];
    for (int i = 0; i < 4; i++) vel[i] = o.pos.v[i];
    arr_drop(touched, 16);
    arr_drop(planes, 64);
    collector_drop(start);
    collector_drop(hits);
    return 0;
}
