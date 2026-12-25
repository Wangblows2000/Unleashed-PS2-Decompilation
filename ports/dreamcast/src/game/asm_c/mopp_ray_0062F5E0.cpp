/* func_0062F5E0 (query, scale, code, ray, chunk) -- Havok, hkpMoppLongRayVirtualMachine: walks the byte code of a bounding tree (MOPP) along
 * a ray, near side first, and casts the ray against the shapes in the cells it meets. Query: +0x10 code object (origin +0x10, chunks +0x20),
 * +0x14 one over its scale, +0x20 / +0x30 the ray, +0x44 filter, +0x50 hit, +0x54 nearest hit so far (fraction), +0x58 output or +0x5C / +0x60
 * collector, +0x64 shape container, +0x68 mask of the chunk in a key. Scale: +0 offset, +0x14 factor, +0x18 number of the first primitive.
 * The original calls itself with 16 arguments and copies 64 bytes; here a call takes 4 and the parts of ray and scale that are used: three
 * lanes, no shift, no properties. The shortened end of the ray is worked out once a hit, not at every cut after it. The caller's ray stays
 * as it was (the original clips it in place; its callers' are locals). Same calls to the shapes in the same order, same floats.
 * An unknown code ends the walk (the original reports it forever).
 * Verification: tests/asm_c/test_mopp.sh (translated original against this, host). */
#include "hk_call.h"
#include "mopp_ray.h"
#define ONCE (*(volatile signed char *)(uintptr_t)0x008A4D38u)
extern "C" u32 func_005B6E50(u32, u32);
typedef u32 (*fn6)(u32, u32, u32, u32, u32, u32);
extern "C" {   /* plain names: the code-order list (src/gametext/text_order.txt) */
typedef mopp_line ray; typedef mopp_scale scale;
struct query { u32 th, v0; f32 hit, end[3]; };   /* end: the ray's at the nearest hit, from the tree's origin */
struct frame { uint8_t shape[0x200]; u32 sh, key, up, col; uint8_t pad[8], pass[4], got[4]; } __attribute__((aligned(16)));
IN void copy(ray *d, const ray *s) { const u32 c = s->chunk, f = bits(s->b[2]); cp4(d->a, s->a); const u32 x = bits(s->b[1]); d->b[1] = fl(x); d->b[2] = fl(f); d->chunk = c; }
IN f32 num(u32 v) { return (f32)(s32)v; }
__attribute__((noinline)) u32 mopp_ray_leaf(u32 th, u32 id, u32 chunk) {
#ifdef __sh__
    frame t;
#else
    static frame pool[64]; static unsigned at_; frame &t = pool[at_++ & 63];   /* host tests: below 4 GB */
#endif
    const u32 box = U32(th + 0x64), key = id | ((chunk << 8) & U32(th + 0x68));
    const u32 sh = ((fn4)VSLOT(box, 0x1C))(box, key, P(t.shape), id), flt = U32(th + 0x44);
    if (flt) { const u32 v = ((fn6)VSLOT(flt, 8))(P(t.pass), flt, th + 0x20, sh, U32(th + 0x64), key); if (!t.pass[0]) return v; }
    u32 o = U32(th + 0x58);
    if (o) {
        U32(o + 0x40)++; const u32 v = ((fn4)VSLOT(sh, 0x28))(P(t.got), sh, th + 0x20, U32(th + 0x58));
        o = U32(th + 0x58); U32(o + 0x40)--;
        if (t.got[0]) { U8(th + 0x50) = t.got[0]; U32(th + 0x54) = U32(o + 0x10); U32(o + 4 * U32(o + 0x40) + 0x20) = key; }
        return v;
    }
    const u32 c = U32(th + 0x60); t.col = c; t.up = U32(c + 8); t.key = key; t.sh = sh;
    const u32 v = ((fn4)VSLOT(sh, 0x18))(sh, th + 0x20, P(&t.sh), U32(th + 0x5C));
    U32(th + 0x54) = U32(U32(th + 0x5C) + 4); return v;
}
/* where the line from height x to height y crosses 0 */
__attribute__((noinline)) static f32 cross0(f32 x, f32 y) { return divf(x, x - y); }
/* the point at t from a to b */
__attribute__((noinline)) static void between(f32 *d, const f32 *a, const f32 *b, f32 t) {
    const f32 u = 1.0f - t;
    for (int k = 3; k; k--) { const f32 x = u * ld(a), y = t * ld(b); st(d, x + y); }
}
/* the ray ends at the nearest hit */
__attribute__((noinline)) static void shorten(query *c, const scale *q, f32 *b, f32 hit) {
    if (hit != c->hit) {
        between(c->end, FP(c->th + 0x20), FP(c->th + 0x30), hit); c->hit = hit;
        const f32 *o = FP(U32(c->th + 0x10) + 0x10); for (int k = 0; k < 3; k++) c->end[k] = c->end[k] - o[k];
    }
    for (int k = 0; k < 3; k++) b[k] = c->end[k] * q->f - q->off[k];
}
void mopp_ray_walk(query *c, const scale *q, const uint8_t *p, ray *r) {
    scale own;
    c->v0 = 0;
    for (;;) {
        const u32 op = p[0]; u32 axis = 3, m, less, id; const uint8_t *l, *g; f32 a, b, lo, hi;   /* l, g: code for the sides below hi, above lo */
        switch (op) {
        case 0x00: return;
        case 0x01: case 0x02: case 0x03: case 0x04: {   /* finer scale */
            const f32 f = num(1u << op);
            for (int k = 0; k < 3; k++) { const f32 o = num(p[1 + k]); r->a[k] = (r->a[k] - o) * f; r->b[k] = (r->b[k] - o) * f; own.off[k] = (q->off[k] + o) * f; }
            own.f = q->f * f; own.prim = q->prim; q = &own; p += 4; continue;
        }
        case 0x05: p += 2 + p[1]; continue;
        case 0x06: p += 3 + (p[1] << 8 | p[2]); continue;
        case 0x07: p += 4 + (p[1] << 16 | p[2] << 8 | p[3]); continue;
        case 0x09: id = q->prim + p[1]; p += 2; goto prim;
        case 0x0A: id = q->prim + (p[1] << 8 | p[2]); p += 3; goto prim;
        case 0x0B: id = (u32)p[1] << 24 | p[2] << 16 | p[3] << 8 | p[4]; p += 5;
        prim: if (q != &own) { cp4(own.off, q->off); q = &own; } own.prim = id; continue;
        case 0x0C: r->chunk = p[1] << 8 | p[2]; p = &U8(U32(U32(c->th + 0x10) + 0x20) + (r->chunk << 9)); continue;
        case 0x0D: p += 5; continue;
        case 0x10: case 0x11: case 0x12: axis = op - 0x10; a = r->a[axis]; b = r->b[axis]; m = 1; less = 0; goto near4;
        case 0x13: a = r->a[1] + r->a[2]; b = r->b[1] + r->b[2]; m = 2; less = 0; goto near4;
        case 0x14: a = r->a[1] - r->a[2]; b = r->b[1] - r->b[2]; m = 2; less = 255; goto near4;
        case 0x15: a = r->a[0] + r->a[2]; b = r->b[0] + r->b[2]; m = 2; less = 0; goto near4;
        case 0x16: a = r->a[0] - r->a[2]; b = r->b[0] - r->b[2]; m = 2; less = 255; goto near4;
        case 0x17: a = r->a[0] + r->a[1]; b = r->b[0] + r->b[1]; m = 2; less = 0; goto near4;
        case 0x18: a = r->a[0] - r->a[1]; b = r->b[0] - r->b[1]; m = 2; less = 255; goto near4;
        case 0x19: a = (r->a[0] + r->a[1]) + r->a[2]; b = (r->b[0] + r->b[1]) + r->b[2]; m = 3; less = 0; goto near4;
        case 0x1A: a = (r->a[0] + r->a[1]) - r->a[2]; b = (r->b[0] + r->b[1]) - r->b[2]; m = 3; less = 255; goto near4;
        case 0x1B: a = (r->a[0] - r->a[1]) + r->a[2]; b = (r->b[0] - r->b[1]) + r->b[2]; m = 3; less = 255; goto near4;
        case 0x1C: a = (r->a[0] - r->a[1]) - r->a[2]; b = (r->b[0] - r->b[1]) - r->b[2]; m = 3; less = 510;
        near4: hi = num(p[1] * m - less); lo = num(p[2] * m - less); l = p + 4; g = l + p[3]; break;
        case 0x20: case 0x21: case 0x22: axis = op - 0x20; a = r->a[axis]; b = r->b[axis]; lo = num(p[1]); hi = 1.0f + lo; l = p + 3; g = l + p[2]; break;
        case 0x23: case 0x24: case 0x25: axis = op - 0x23; a = r->a[axis]; b = r->b[axis]; hi = num(p[1]); lo = num(p[2]);
            l = p + 7 + (p[3] << 8 | p[4]); g = p + 7 + (p[5] << 8 | p[6]); break;
        case 0x26: case 0x27: case 0x28: axis = op - 0x26; lo = num(p[1]); hi = num(p[2]); p += 3; goto cut;
        case 0x29: case 0x2A: case 0x2B: {   /* planes in tree units */
            axis = op - 0x29; const f32 s = *FP(c->th + 0x14), o = q->off[axis];
            lo = (s * num(p[1] << 16 | p[2] << 8 | p[3])) * q->f - o; hi = (s * num(p[4] << 16 | p[5] << 8 | p[6])) * q->f - o; p += 7;
        }
        cut: {   /* only the part between two planes */
            const f32 x = r->a[axis], y = r->b[axis]; const bool up = x < y;
            if ((up ? y : x) < lo || !((up ? x : y) <= hi)) return;
            const f32 x1 = x - hi, y1 = y - hi, x0 = x - lo, y0 = y - lo; const bool h = x1 * y1 < 0.0f, w = x0 * y0 < 0.0f;
            const f32 *oa = r->a, *ob = r->b; ray old;
            if (h && w) { copy(&old, r); oa = old.a; ob = old.b; }
            if (h) between(up ? r->b : r->a, oa, ob, cross0(x1, y1));
            if (w) between(up ? r->a : r->b, oa, ob, cross0(x0, y0));
            continue;
        }
        case 0x50: id = p[1]; goto cast;
        case 0x51: id = p[1] << 8 | p[2]; goto cast;
        case 0x52: id = p[1] << 16 | p[2] << 8 | p[3]; goto cast;
        case 0x53: id = (u32)p[1] << 24 | p[2] << 16 | p[3] << 8 | p[4]; goto cast;
        case 0x60: case 0x61: case 0x62: case 0x63: p += 2; continue;
        case 0x64: case 0x65: case 0x66: case 0x67: p += 3; continue;
        case 0x68: case 0x69: case 0x6A: case 0x6B: p += 5; continue;
        default: if (op < 0x30 || op > 0x4F) return;
            id = op - 0x30;
        cast: c->v0 = mopp_ray_leaf(c->th, id + q->prim, r->chunk); return;
        }
        if (b < lo && a < lo) { p = l; continue; }
        if (!(a <= hi) && !(b <= hi)) { p = g; continue; }
        /* both sides: the near one in a call with its part of the ray, then the far one here with the rest */
        const f32 a1 = a - hi, a0 = a - lo, b1 = b - hi, b0 = b - lo; const bool below = a1 < b1; ray n; copy(&n, r);
        const bool h = a1 * b1 < 0.0f, w = a0 * b0 < 0.0f; f32 th = 0, tw = 0;
        if (h) th = cross0(a1, b1);
        if (w) tw = cross0(a0, b0);
        if (below ? h : w) between(n.b, r->a, r->b, below ? th : tw);
        if (below ? w : h) between(r->a, r->a, r->b, below ? tw : th);
        mopp_ray_walk(c, q, below ? l : g, &n);
        const f32 hit = *FP(c->th + 0x54);
        if (hit < 1.0f) {
            shorten(c, q, r->b, hit);
            if (axis < 3 && (below ? r->b[axis] < lo : !(r->b[axis] <= hi))) return;   /* the far side lies behind the hit */
        }
        p = below ? g : l;
    }
}
}
extern "C" u32 mopp_ray(u32 th, const mopp_scale *s, u32 code, mopp_line *r) {
    if (__builtin_expect(!ONCE, 0)) { const u32 v = func_005B6E50(4, P(s)); ONCE = (signed char)v; if (!ONCE) return v; }
    query c; c.th = th; c.hit = 2.0f;   /* no hit so far: their fractions end at 1 */
    mopp_ray_walk(&c, s, &U8(code), r);
    return c.v0;
}
extern "C" u32 func_0062F5E0(u32 th, u32 s, u32 code, u32 from, u32 chunk) {   /* argmask: 5 0 0 - */
    ray r; scale q; const f32 *f = FP(from), *o = FP(s);
    for (int k = 0; k < 3; k++) { r.a[k] = f[k]; r.b[k] = f[4 + k]; q.off[k] = o[k]; }
    q.f = o[5]; q.prim = U32(s + 0x18); r.chunk = chunk;
    return mopp_ray(th, &q, code, &r);
}
