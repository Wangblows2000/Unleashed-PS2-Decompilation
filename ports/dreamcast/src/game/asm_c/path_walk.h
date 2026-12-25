/* Paths of the stages (rails, forward paths, camera paths) and the cursors that run on them, in the original's order of operations.
 *   path p (its only class: table 0x850560): nodes + 4 (44 bytes: distance, point + 8, tangent + 0x14, normal + 0x20), count + 0xC,
 *     mode + 8 (0 closed, 1 open), length + 0x10
 *   cursor c: holder of the path + 4 (path + 0x10, use count + 0x14), distance + 0x14, point + 0x20, tangent + 0x30, normal + 0x40
 *   walker w: cursor + 8, its model matrix + 0x10, in use when the byte + 0x50 is set
 * The original copies the shared pointer for every call; the count is back where it was when the call returns, so it is left alone here. */
#pragma once
#include "ic.h"
#include "vec3.h"
typedef int32_t s32;
#define W(a) (*(u32 *)(uintptr_t)(a))
#define F(a) (*(f32 *)(uintptr_t)(a))
#define PATH_TABLE 0x00850560u
extern "C" f32 func_0067B4D0(f32 a, f32 b);   /* fmodf */
static inline f32 path_fold(u32 p, f32 t) {   /* 0x2276F0: the distance brought into the path */
    const u32 mode = W(p + 8); const f32 len = F(p + 0x10);
    if (mode == 0) { const f32 r = func_0067B4D0(t, len); return t <= 0.0f ? len + r : r; }
    if (mode != 1) return 0.0f;
    return !(t <= len) ? len : t < 0.0f ? 0.0f : t;
}
struct path_at { u32 a, b; f32 u; };
V_INL path_at path_find(u32 p, f32 t) {   /* the last pair of nodes whose second one is not beyond, the last pair at the end */
    const u32 last = W(p + 0xC) - 2, n = W(p + 4); u32 i = 0;
    while (!(last < i) && !(t < F(n + 44 * i + 0x2C))) i++;
    if (last < i) i = last;
    const u32 a = n + 44 * i, b = a + 44; const f32 d0 = F(a), span = F(b) - d0;
    return { a, b, __builtin_fabsf(span) <= F(0x00870450u) ? 0.0f : ee_div(t - d0, span) };   /* 0.001 */
}
V_INL V3 path_point(const path_at &q) { const f32 v = 1.0f - q.u; const V3 l = v_mul(v_get(q.a + 8), v), r = v_mul(v_get(q.b + 8), q.u); return v_add(l, r); }
V_INL void v_put(u32 d, const V3 &v) { f32 *p = (f32 *)(uintptr_t)d; p[0] = v.x; p[1] = v.y; p[2] = v.z; }   /* the table word is there already */
static __attribute__((noinline, unused)) void path_spot(u32 p, f32 t, V3 *d) { *d = path_point(path_find(p, t)); }
static inline u32 path_sample(u32 p, f32 t, u32 point, u32 tangent, u32 normal) {   /* 0x2277B0 */
    if (!W(p + 0xC)) return 0;
    const path_at q = path_find(p, t);
    v_put(point, path_point(q)); v_put(tangent, v_get(q.a + 0x14)); v_put(normal, v_get(q.a + 0x20));
    return 1;
}
#define CUR_PATH(c) W(W((c) + 4) + 0x10)
V_INL V3 walker_out(u32 w, const V3 &a) {   /* 0x238F60: a path point through the walker's model matrix */
    if (!*(const uint8_t *)(uintptr_t)(w + 0x50)) return a;
    const f32 *m = (const f32 *)(uintptr_t)(w + 0x10);
    return { m[12] + (m[4] * a.y + m[0] * a.x + m[8] * a.z), m[13] + (m[5] * a.y + m[1] * a.x + m[9] * a.z), m[14] + (m[6] * a.y + m[2] * a.x + m[10] * a.z) };
}
V_INL V3 walker_dir(u32 w, const V3 &a) {   /* 0x238F00: a direction, unit length after it (0x1F9440: 0 for a tiny one) */
    if (!*(const uint8_t *)(uintptr_t)(w + 0x50)) return a;
    const f32 *m = (const f32 *)(uintptr_t)(w + 0x10);
    const V3 r = { m[4] * a.y + m[0] * a.x + m[8] * a.z, m[5] * a.y + m[1] * a.x + m[9] * a.z, m[6] * a.y + m[2] * a.x + m[10] * a.z };
    const f32 l = v_len(r);
    if (l < 1e-6f) return v_get(0x007C2DD0u);
    return { ee_div(r.x, l), ee_div(r.y, l), ee_div(r.z, l) };
}
static inline f32 path_foot(const V3 &a, const V3 &b, const V3 &p) {   /* 0x238770: where p lies between a and b, 0..1 */
    const V3 d = v_sub(b, a);
    if (v_len(d) < 0x1.4f8b5ap-17f) return 0.0f;                     /* the original compares with 1e-5 as a double: the float above it */
    const V3 e = v_sub(p, a);
    f32 u = ee_div(v_dot(d, e), v_dot(d, d));
    u = 1.0f < u ? 1.0f : u;
    return 0.0f <= u ? u : 0.0f;
}
/* A path of another class, should there be one, is asked through its table, as the original does for all of them. */
static __attribute__((noinline, unused)) f32 path_fold_any(u32 p, f32 t) { static dc_ic_t ic; return ((f32 (*)(u32, f32))mips_ic(&ic, W(W(p) + 0x18)))(p, t); }
static __attribute__((noinline, unused)) u32 path_sample_any(u32 p, f32 t, u32 a, u32 b, u32 c) { static dc_ic_t ic; return ((u32 (*)(u32, u32, u32, u32, f32))mips_ic(&ic, W(W(p) + 0x10)))(p, a, b, c, t); }
#define PATH_KNOWN(p) (__builtin_expect(W(p) == PATH_TABLE, 1))
static __attribute__((noinline, unused)) u32 cursor_move(u32 c, f32 t, bool stale) {   /* 0x229A20; stale: the point was moved without tangent and normal */
    if (!W(c + 4)) return 0;
    const u32 p = CUR_PATH(c); const bool known = PATH_KNOWN(p);
    t = known ? path_fold(p, t) : path_fold_any(p, t);
    if (F(c + 0x14) != t || stale) {
        F(c + 0x14) = t;
        if (known) path_sample(p, t, c + 0x20, c + 0x30, c + 0x40); else path_sample_any(p, t, c + 0x20, c + 0x30, c + 0x40);
    }
    return 1;
}
V_INL V3 cursor_look(u32 c, f32 t) {   /* 0x229CA0: the point at a distance, the cursor stays; 0 on a path without nodes */
    const u32 p = CUR_PATH(c);
    V3 v = { 0.0f, 0.0f, 0.0f };
    if (PATH_KNOWN(p)) { if (W(p + 0xC)) path_spot(p, t, &v); return v; }
    struct { V3 v; u32 table; } o[3] __attribute__((aligned(16)));
    for (auto &x : o) x = { { 0.0f, 0.0f, 0.0f }, 0x0084A2C0u };
    path_sample_any(p, t, (u32)(uintptr_t)&o[0], (u32)(uintptr_t)&o[1], (u32)(uintptr_t)&o[2]);
    return v_get((u32)(uintptr_t)&o[0]);
}
