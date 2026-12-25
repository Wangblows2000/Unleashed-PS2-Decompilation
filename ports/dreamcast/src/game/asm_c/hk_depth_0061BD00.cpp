/* func_0061BD00 (query, plane) -- Havok: how deep two convex shapes are in each other: from the search's first tetrahedron a hull of their
 * difference grows, always at its face nearest the origin, until the support point adds less than the tolerance. One function for the
 * original's 0061D8C0, 0061DA40 (start), 0061A8C0 (support point), 0061AB00, 0061D200, 0061D400 (growing), 0061AE40 (result).
 * The hull keeps the original's layout: func_0061DB60 walks it. The jitter after a failed hull leaves query +0x3C alone (the original adds
 * whatever its caller had in f20: that lane is not used).
 * Verification: tests/asm_c/test_hkdepth.sh (translated original tree against this, host). */
#pragma GCC optimize("O2")
#include "hk_call.h"
extern "C" { u32 func_0061B160(u32, u32, u32); u32 func_006344D0(u32, u32, u32, u32, u32); u32 func_0061DB60(u32, u32); }
struct vert; struct face; struct edge;
/* pointers are kept as 32-bit addresses: the same layout on the console and in the host test */
#define PTR(T) u32
struct vert { f32 d[4], a[4], b[4]; PTR(edge) out; u32 pad[3]; };                    /* 0x40 bytes: difference, point of a, point of b (in b) */
struct edge { PTR(vert) v; PTR(edge) next; PTR(edge) twin; PTR(face) f; };
struct face { f32 n[4]; edge e[3]; f32 dist; u32 state; u32 pad[2]; };               /* 0x50 bytes */
struct hull { f32 low, high; s32 nv, nfree; s32 nf; u32 pad[3]; vert v[55]; PTR(face) free[100]; face f[101]; } __attribute__((aligned(16)));
static_assert(sizeof(vert) == 0x40 && sizeof(edge) == 0x10 && sizeof(face) == 0x50, "layout");
#define VP(a) ((vert *)(uintptr_t)(a))
#define EP(a) ((edge *)(uintptr_t)(a))
#define FC(a) ((face *)(uintptr_t)(a))
enum { SEEN = 1, BEHIND = 2, BAD = 4 };

/* normal and distance of a new face; true: it has no area */
static __attribute__((noinline)) bool plane(face *f) {
    const f32 *p = VP(f->e[0].v)->d, *q = VP(f->e[1].v)->d, *r = VP(f->e[2].v)->d; f32 *n = f->n;
    const f32 px = ld(p), py = ld(p), pz = ld(p), qx = ld(q), qy = ld(q), qz = ld(q), rx = ld(r), ry = ld(r), rz = ld(r);
    const f32 ax = px - qx, ay = py - qy, az = pz - qz, bx = qx - rx, by = qy - ry, bz = qz - rz;
    f32 x = ay * bz - az * by, y = az * bx - ax * bz, z = ax * by - ay * bx;
    const f32 l = (x * x + y * y) + z * z, k = l == 0.0f ? 0.0f : rsqrt1(l);
    x = x * k; y = y * k; z = z * k; st(n, x); st(n, y); st(n, z); st(n, 0.0f);
    f->dist = (x * px + y * py) + z * pz;
    return l == 0.0f;
}
/* does the new point see the face? The bounds between "just seen" and "just not" tell when they no longer part */
static __attribute__((noinline)) u32 side(hull *h, const f32 *v, face *f) {
    const f32 *p = VP(f->e[0].v)->d, *n = f->n; const f32 dx = ld(v) - ld(p), dy = ld(v) - ld(p), dz = ld(v) - ld(p);
    const f32 nx = ld(n), ny = ld(n), d = (nx * dx + ny * dy) + *n * dz; u32 r;
    if (d <= h->low) { const f32 e = 1.0000000116860974e-7f + d; if (!(e <= h->low)) h->low = e; r = BEHIND; }
    else { if (d < h->high) h->high = d; r = SEEN; }
    if (!(h->low < h->high)) r = BAD;
    f->state = r; return r;
}
struct rim { s32 n; u32 last; };
/* faces the point sees, from f on, are given back; their outline is chained through its corners; true: bounds crossed */
static bool cut(hull *h, face *f, const f32 *v, rim *o) {
    bool bad = false;
    for (int i = 0; i < 3; i++) {
        const u32 t = f->e[i].twin; face *g = FC(EP(t)->f); u32 s = g->state;
        if (!s) { s = side(h, v, g); if (s == SEEN) { if (cut(h, g, v, o)) { bad = true; break; } } else if (s == BAD) { bad = true; break; } }
        if (s == BEHIND) { VP(EP(t)->v)->out = t; o->n++; o->last = t; }
    }
    f->dist = fl(0x7F7FFFEEu); h->free[h->nfree++] = P(f);
    return bad;
}
/* a fan of new faces from the outline to the point; true: outline broken or a face without area */
static __attribute__((noinline)) bool fan(hull *h, s32 n, const u32 first, vert *v) {
    u32 got[100]; s32 i = 0;
    while (i < n && h->nfree > 0) got[i++] = h->free[--h->nfree];
    while (i < n) got[i++] = P(&h->f[h->nf++]);
    u32 e = first;
    for (i = 0; i < n; i++) {
        if (!e) return true;
        face *f = FC(got[i]), *g = FC(got[i + 1 < n ? i + 1 : 0]); const u32 pf = P(f), next = EP(e)->next;
        f->e[0].v = EP(next)->v; f->e[0].next = pf + 0x20; f->e[0].twin = e; f->e[0].f = pf;
        f->e[1].v = EP(e)->v; f->e[1].next = pf + 0x30; f->e[1].f = pf;
        f->e[2].v = P(v); f->e[2].next = pf + 0x10; f->e[2].twin = P(g) + 0x20; f->e[2].f = pf;
        EP(e)->twin = pf + 0x10; g->e[1].twin = pf + 0x30;
        if (plane(f)) return true;
        vert *c = VP(EP(next)->v); e = c->out; c->out = 0;
    }
    for (i = 0; i < h->nf; i++) h->f[i].state = 0;
    for (i = 0; i < h->nv; i++) h->v[i].out = 0;
    return e != first;
}
IN void start(hull *h, u32 ctx) {
    static const uint8_t T[4][3][3] = {   /* the table at 0x827070: corner, twin (face, edge), in 16 bytes */
        {{0, 10, 2}, {8, 15, 0}, {4, 5, 0}}, {{0, 0, 2}, {4, 15, 2}, {12, 10, 0}}, {{0, 5, 2}, {12, 15, 1}, {8, 0, 0}}, {{4, 0, 1}, {8, 10, 1}, {12, 5, 1}}};
    const f32 *a = FP(U32(ctx + 0x60)), *b = FP(U32(ctx + 0x64)), *d = FP(U32(ctx + 0x68));
    for (int i = 0; i < 4; i++) { cp4(h->v[i].d, d + 4 * i); cp4(h->v[i].a, a + 4 * i); cp4(h->v[i].b, b + 4 * i); h->v[i].out = 0; }
    h->nv = 4; h->nf = 4; h->nfree = 0;
    for (int i = 0; i < 4; i++) {
        face *f = &h->f[i]; f->state = 0;
        for (int k = 0; k < 3; k++) { edge *e = &f->e[k]; e->v = P(h->v) + 16 * T[i][k][0]; e->next = P(&f->e[k == 2 ? 0 : k + 1]); e->twin = P(&h->f[0].e[0]) + 16 * (T[i][k][1] + T[i][k][2]); e->f = P(f); }
    }
    plane(&h->f[3]);
    const f32 *p = h->v[0].d, *q = h->v[1].d, *n = h->f[3].n;
    if (!(((p[0] - q[0]) * n[0] + (p[1] - q[1]) * n[1]) + (p[2] - q[2]) * n[2] <= 0.0f)) {   /* inside out */
        const u32 v0 = P(&h->v[0]), v1 = P(&h->v[1]);
        h->f[2].e[0].v = v1; h->f[1].e[0].v = v1; h->f[0].e[0].v = v1; h->f[3].e[0].v = v0; h->f[1].e[1].v = v0; h->f[0].e[2].v = v0;
    }
    for (int i = 0; i < 4; i++) plane(&h->f[i]);
}
IN void support(u32 ctx, const face *f, vert *v) {
    const u32 a = U32(ctx + 0x54), b = U32(ctx + 0x58); f32 w[4] __attribute__((aligned(16)));
    ((fn3)VSLOT(a, 0x38))(a, P(f->n), P(v->a));
    const f32 *m = FP(ctx); const f32 n[3] = { -f->n[0], -f->n[1], -f->n[2] };
    w[0] = dot3(n, m); w[1] = dot3(n, m + 4); w[2] = dot3(n, m + 8); w[3] = 0.0f;
    ((fn3)VSLOT(b, 0x38))(b, P(w), P(v->b));
    const f32 *p = v->b, *q = FP(ctx + 0x30), *r = v->a; const f32 x = ld(p), y = ld(p), z = ld(p); f32 *o = v->d; m = FP(ctx);
    for (int i = 0; i < 3; i++) { const f32 t = (x * m[0] + y * m[4]) + z * m[8]; m++; st(o, ld(r) - (ld(q) + t)); }
    st(o, *r - 0.0f);
}
IN void result(u32 ctx, hull *h, const face *f, f32 *out) {
    f32 s[4] __attribute__((aligned(16)));
    for (int t = 0; t < 10; t++) {
        f32 *d = FP(U32(ctx + 0x68)); for (int k = 0; k < 3; k++) cp4(d + 4 * k, VP(f->e[k].v)->d);
        func_006344D0(0x8198A0, P(d), P(d) + 0x10, P(d) + 0x20, P(s));
        if (!(s[0] < 0.0f || s[1] < 0.0f || s[2] < 0.0f)) break;
        f = FC(func_0061DB60(P(h), P(f)));
    }
    f32 *a = FP(U32(ctx + 0x60)), *b = FP(U32(ctx + 0x64));
    for (int k = 0; k < 3; k++) { const vert *v = VP(f->e[k].v); cp4(a + 4 * k, v->a); cp4(b + 4 * k, v->b); }
    U32(ctx + 0x6C) = 3;
    for (int k = 0; k < 4; k++) { out[4 + k] = (s[0] * a[k] + s[1] * a[4 + k]) + s[2] * a[8 + k]; out[k] = -f->n[k]; }
    out[8] = -f->dist;
}
/* the point's gain over a corner of the face, along its normal, is below the tolerance */
IN bool enough(const f32 *tol, const face *f, const vert *v) {
    const f32 *t = at(tol, 0);
    for (int k = 0; k < 3; k++) {
        const f32 *p = v->d, *c = VP(f->e[k].v)->d, *n = f->n; const f32 x = ld(p) - ld(c), y = ld(p) - ld(c), z = *p - *c, nx = ld(n), ny = ld(n);
        if ((nx * x + ny * y) + *n * z < ld(t)) return true;
    }
    return false;
}
extern "C" u32 func_0061BD00(u32 ctx, u32 out) {   /* argmask: 2 0 0 - */
    hull h; u32 status;
    for (;;) {
        status = 0;
        if (func_0061B160(ctx, out, P(&status)) != 1) {
            start(&h, ctx); face *f;
            do {
                f = h.f; const f32 *p = &f->dist; f32 best = *p;
                for (s32 i = h.nf - 1; i > 0; i--) { p = at(p, 20); const f32 d = *p; if (d < best) { best = d; f = FC(P(p) - 0x40); } }
                vert *v = &h.v[h.nv++]; v->out = 0; support(ctx, f, v);
                if (enough(FP(ctx + 0x40), f, v)) { status = 0; break; }
                h.low = 1.0000000116860974e-7f; h.high = fl(0x7F7FFFEEu); rim o = { 0, 0 };
                if (side(&h, v->d, f) != SEEN || cut(&h, f, v->d, &o)) { status = 3; break; }
                if (100 - h.nf + h.nfree < o.n) { status = 2; break; }
                if (fan(&h, o.n, o.last, v)) { status = 3; break; }
                if (h.nv >= 55) status = 2;
            } while (h.nv < 55);
            if (status != 3) { result(ctx, &h, f, FP(out)); return status; }
        }
        if (status != 3) return status;
        const s32 n = (s32)U32(ctx + 0x5C) + 1; U32(ctx + 0x5C) = (u32)n;
        if (n == 1) { U32(ctx + 0x6C) = 1; continue; }
        U32(ctx + 0x6C) = 0; if (n >= 20) return status;
        const f32 r = (f32)(s32)(((u32)n * 0x41C64E6Du + 0x3039u) & 0x7FFFFFFFu) / 2147483648.0f, j = fl(0x3951B717u) * (fl(0xB8D1B717u) + r);
        f32 *q = FP(ctx + 0x30); q[0] = j + q[0]; q[1] = j + q[1]; q[2] = j + q[2];
    }
}
