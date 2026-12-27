/* func_00238880: the distance of the path point nearest to q, looked for from r before to r behind the cursor in steps; the
 * cursor is put back. The original samples tangent and normal at every step and sends them through the matrix for nothing: here they are
 * sampled once, at the end. Each point looked at goes to the debug list at 0x885630 (64 entries), as there. See path_walk.h. Test: tests/asm_c/test_pathwalk.sh.
 * On an open path, once the list is full (nobody empties it), a step is worked out only when it can hold the nearest point: the path is straight
 * between two nodes, so a step's distance to q is known from below; the step at the cursor, worked out first, is the one to beat. */
#include "path_walk.h"
namespace {
struct Pair { f32 perp2, foot, speed2; };   /* q against the line of two nodes: distance^2, where its foot lies (path distance), units per path distance, ^2 */
struct Seek {
    u32 w, p, n, last; V3 q; f32 len, step;
    inline f32 dist(u32 i) const { return F(n + 44 * i); }
    inline u32 at(u32 i, f32 t) const { while (i < last && !(t < dist(i + 1))) i++; return i; }   /* path_find's pair, looked for from i on */
    __attribute__((noinline)) V3 spot(u32 i, f32 t) const {
        const u32 a = n + 44 * at(i, t), b = a + 44; const f32 span = F(b) - F(a);
        const path_at s = { a, b, __builtin_fabsf(span) <= F(0x00870450u) ? 0.0f : ee_div(t - F(a), span) };
        return walker_out(w, path_point(s));
    }
    __attribute__((noinline)) Pair pair(u32 i) const {
        const u32 a = n + 44 * i; const V3 A = walker_out(w, v_get(a + 8)), e = v_sub(q, A); const f32 span = F(a + 44) - F(a);
        if (__builtin_fabsf(span) <= F(0x00870450u)) return { v_dot(e, e), 0.0f, 0.0f };   /* the first node for all of it */
        const V3 d = v_sub(walker_out(w, v_get(a + 52)), A); const f32 dd = v_dot(d, d);
        if (!(span > 0.0f) || dd < 1e-6f || dd > 1024.0f * (span * span)) return { 0.0f, 0.0f, 0.0f };   /* not to be judged by these sums: worked out */
        const f32 u = v_dot(d, e) / dd; const V3 r = v_sub(e, v_mul(d, u));
        return { v_dot(r, r), F(a) + u * span, dd / (span * span) };
    }
    static inline f32 below(const Pair &s, f32 a, f32 b) { const f32 t = s.foot < a ? a - s.foot : b < s.foot ? s.foot - b : 0.0f; return s.perp2 + s.speed2 * (t * t); }
    static inline f32 limit(f32 d) { d = d * 1.002f + 0.06f; return d * d; }   /* far above what the sums are rounded by */
    __attribute__((noinline)) f32 look(u32 i, f32 here, f32 next, const V3 &a, f32 *where) const {   /* one step of the loop below */
        const V3 b = spot(i, next); const f32 u = path_foot(a, b, q); V3 v = a; *where = here;
        if (0.0f < u && u < 1.0f) { *where = (0.0f + here) + step * u; v = spot(i, *where); }
        else if (!(u < 1.0f)) { *where = next; v = b; }
        return v_len(v_sub(v, q));
    }
    f32 run(f32 from, f32 home, f32 end, const V3 &first) const {
        f32 best = 0.0f, near_ = 0x1.fffffep+127f, t = from, x;
        while (t + step <= home && t + step < end) t = t + step;
        u32 i = at(0, from);
        f32 lim = limit(look(i, t, len < t + step ? len : t + step, t == from ? first : spot(i, t), &x));
        const f32 sure = dist(last + 1) < len ? dist(last + 1) : len;
        Pair s = pair(i);
        for (t = from; t < end;) {
            const f32 raw = t + step, next = len < raw ? len : raw;
            f32 low = below(s, t, next); u32 j = i; Pair z = s;
            while (j < last && !(next < dist(j + 1))) { z = pair(++j); const f32 l = below(z, t, next); if (l < low) low = l; }
            if (!(low > lim) || !(raw <= sure)) {
                const f32 d = look(i, t, next, t == from ? first : spot(i, t), &x);
                if (d < near_) { near_ = d; best = x; const f32 l = limit(d); if (l < lim) lim = l; }
            }
            i = j; s = z; t = next;
        }
        return best;
    }
};
}
extern "C" f32 func_00238880(u32 w, u32 q_, f32 r, f32 step) {
    const u32 c = W(w + 8); const f32 home = F(c + 0x14); const V3 q = v_get(q_);
    f32 at = home - r, end = home + r, best = 0.0f, near_ = 0x1.fffffep+127f, len = 0.0f;
    if (!(0.0f <= at)) at = 0.0f;
    const u32 on = W(c + 4), p = on ? CUR_PATH(c) : 0; const bool known = on && PATH_KNOWN(p);
    if (known) len = F(p + 0x10); else if (on) { static dc_ic_t ic; len = ((f32 (*)(u32))mips_ic(&ic, W(W(p) + 0x14)))(p); }
    if (len < end) end = len;
    cursor_move(c, at, false);
    if (known && at < end && W(p + 8) == 1 && (s32)W(p + 0xC) >= 2 && (s32)W(0x0087325Cu) >= 0x40 && step > 0.0f && F(W(p + 4)) <= at) {
        const Seek k = { w, p, W(p + 4), W(p + 0xC) - 2, q, len, step };
        best = k.run(at, home, end, walker_out(w, v_get(c + 0x20)));
        cursor_move(c, home, true);
        return best;
    }
    bool stale = false;
    while (at < end) {
        V3 a = walker_out(w, v_get(c + 0x20)), b = { 0.0f, 0.0f, 0.0f };
        const s32 k = (s32)W(0x0087325Cu);
        if (k < 0x40) { v_put(0x00885630u + 16 * k, a); W(0x0087325Cu) = k + 1; }
        f32 here = F(c + 0x14);
        if (known) {
            const f32 t = path_fold(p, here + step);
            if (here != t) { F(c + 0x14) = t; if (W(p + 0xC)) { V3 v; path_spot(p, t, &v); v_put(c + 0x20, v); stale = true; } }
        } else if (on) cursor_move(c, here + step, false);
        if (on) b = v_get(c + 0x20);
        b = walker_out(w, b);
        const f32 u = path_foot(a, b, q);
        if (0.0f < u && u < 1.0f) { here = (0.0f + at) + step * u; a = walker_out(w, cursor_look(c, here)); }
        else if (!(u < 1.0f)) { here = F(c + 0x14); a = b; }
        const f32 d = v_len(v_sub(a, q));
        if (d < near_) { near_ = d; best = here; }
        at = F(c + 0x14);
    }
    cursor_move(c, home, stale);
    return best;
}
