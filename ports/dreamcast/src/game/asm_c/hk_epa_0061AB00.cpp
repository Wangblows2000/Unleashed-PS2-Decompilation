/* func_0061AB00 (pair, hull, triangle, new vertex, status) -- Havok, penetration depth: one step of the expanding hull. Holds the two parts
 * only this function calls: the walk over the triangles the new vertex sees (0x61D200) and the new triangles along its edge (0x61D400).
 * Returns 0 when the hull was made larger, else 1 with the reason in status (0: near enough, 2: no room, 3: degenerate).
 * hull: +0 largest distance seen as "behind", +4 smallest "in front", +8 vertices, +0xC free triangles, +0x10 triangles used,
 *       vertices from +0x20 (0x40 bytes, +0x30: edge that starts here), free list +0xDE0, triangles +0xF70.
 * Verification: tests/asm_c/test_hkepa.sh (translated original against this, host). */
#pragma GCC optimize("Os", "no-ivopts")
#include "hk_vu.h"
struct tri;
struct edge { u32 vert, next, twin, of; };
struct tri { f32 n[4]; edge e[3]; f32 d; u32 state; u32 pad[2]; };   /* state 1: in front, 2: behind, 4: undecided */
static_assert(sizeof(tri) == 0x50, "layout");
struct horizon { s32 n; u32 last; };
#define TRI(a) ((tri *)(uintptr_t)(a))
#define EDGE(a) ((edge *)(uintptr_t)(a))
static const u32 EPS = 0x33D6BF95u;   /* 1e-7 */
IN u32 classify(f32 *lim, f32 d) {
    f32 a = lim[0], b = lim[1]; u32 r;
    if (d <= a) { const f32 e = fl(EPS) + d; if (!(e <= a)) lim[0] = a = e; r = 2; }
    else { if (d < b) lim[1] = b = d; r = 1; }
    return a < b ? r : 4;
}
static u32 seen(u32 s, tri *t, const f32 *v, horizon &h) {
    u32 r = 0;
    for (int i = 0; i < 3; i++) {
        const u32 ea = t->e[i].twin; edge *e = EDGE(ea); tri *o = TRI(e->of); u32 st_ = o->state;
        if (!st_) {
            const f32 *n = o->n, *p = FP(o->e[0].vert), *w = v;
            f32 d = ld(w) - ld(p); d = ld(n) * d; { const f32 y = ld(w) - ld(p); d = d + ld(n) * y; } { const f32 z = ld(w) - ld(p); d = d + ld(n) * z; }
            o->state = st_ = classify(FP(s), d);
            if (st_ == 1) { if ((r = seen(s, o, v, h))) break; }
            else if (st_ == 4) { r = 2; break; }
        }
        if (st_ == 2) { U32(e->vert + 0x30) = ea; h.n++; h.last = ea; }
    }
    t->d = fl(0x7F7FFFEEu);
    const u32 k = U32(s + 0xC); U32(s + 0xDE0 + 4 * k) = P(t); U32(s + 0xC) = k + 1;
    return r;
}
static u32 close_hull(u32 s, s32 n, const u32 first, u32 vert) {
    u32 list[100]; s32 k = 0;
    { s32 f = (s32)U32(s + 0xC); const s32 f0 = f; const u32 *q = (const u32 *)(uintptr_t)(s + 0xDE0 + 4 * f);
      while (k != n && f > 0) { list[k++] = *--q; f--; }
      if (f != f0) U32(s + 0xC) = f; }
    if (k < n) { u32 used = U32(s + 0x10); while (k < n) list[k++] = s + 0xF70 + 0x50 * used++; U32(s + 0x10) = used; }
    u32 ea = first;
    for (s32 i = 0; i < n; i++) {
        if (!ea) return 2;
        const u32 T = list[i], N = i + 1 < n ? list[i + 1] : list[0]; tri *t = TRI(T); edge *e = EDGE(ea);
        const u32 pv = EDGE(e->next)->vert, qv = e->vert;
        t->e[0].vert = pv;   t->e[0].next = T + 0x20; t->e[0].twin = ea; t->e[0].of = T;
        t->e[1].vert = qv;   t->e[1].next = T + 0x30; t->e[1].of = T;
        t->e[2].vert = vert; t->e[2].next = T + 0x10; t->e[2].of = T;
        e->twin = T + 0x10; TRI(N)->e[1].twin = T + 0x30; t->e[2].twin = N + 0x20;
        const f32 *p = FP(pv), *q = FP(qv), *r = FP(vert);
        const f32 px = ld(p), py = ld(p), pz = ld(p), qx = ld(q), qy = ld(q), qz = ld(q);
        const f32 cx = qx - ld(r), cy = qy - ld(r), cz = qz - ld(r), bx = px - qx, by = py - qy, bz = pz - qz;
        const f32 x = by * cz - bz * cy, y = bz * cx - bx * cz, z = bx * cy - by * cx, l = (x * x + y * y) + z * z;
        if (l == 0.0f) return 2;
        const f32 g = rsqrt1(l), nx = x * g, ny = y * g, nz = z * g; f32 *o = t->n;
        st(o, nx); st(o, ny); st(o, nz); st(o, 0.0f); t->d = (nx * px + ny * py) + nz * pz;
        const u32 nv = EDGE(e->next)->vert; ea = U32(nv + 0x30); U32(nv + 0x30) = 0;
    }
    { u32 a = s + 0xF70 + 0x44; for (s32 i = (s32)U32(s + 0x10); i > 0; i--, a += 0x50) U32(a) = 0; }
    { u32 a = s + 0x50; for (s32 i = (s32)U32(s + 8); i > 0; i--, a += 0x40) U32(a) = 0; }
    return ea == first ? 0 : 2;
}
extern "C" u32 func_0061AB00(u32 pair, u32 s, u32 t_, u32 vert, u32 status) {   /* argmask: 5 0 0 - */
    tri *t = TRI(t_); f32 d = 0;
    { const f32 *n = t->n, *v = FP(vert), *lim = FP(pair + 0x40); const f32 nx = ld(n), ny = ld(n), nz = ld(n), x = ld(v), y = ld(v), z = ld(v);
      for (int i = 0; i < 3; i++) {
          const f32 *p = FP(t->e[i].vert); f32 r = nx * (x - ld(p)); r = r + ny * (y - ld(p)); r = r + nz * (z - ld(p));
          if (r < ld(lim)) { U32(status) = 0; return 1; }
          if (!i) d = r;
      } }
    U32(s) = EPS; U32(s + 4) = 0x7F7FFFEEu;
    horizon h = { 0, 0 };
    const u32 c = classify(FP(s), d); t->state = c; u32 why = 3;
    if (c == 1 && !seen(s, t, FP(vert), h)) {
        if ((s32)(100 - U32(s + 0x10) + U32(s + 0xC)) < h.n) why = 2;
        else if (!close_hull(s, h.n, h.last, vert)) return 0;
    }
    U32(status) = why; return 1;
}
