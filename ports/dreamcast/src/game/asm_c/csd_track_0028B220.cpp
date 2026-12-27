/* func_0028B220 (out, track, reference table, channel, still-running flag, scene; f12 time, f13 step) -- src/gameplay: the value of one animated
 * channel of a CSD cast: before the first / after the last key that key's value, else between two keys by the channel's kind. In place here:
 * a key's value 0x28BCA0 (0x28B990 for a position with a reference, only where it changes the value), hold 0x28B610, linear 0x28B620,
 * curve 0x28B710, their choice 0x28B590, colour 0x28B850, picture number 0x28BF40. Products and sums rounded apart, in the original's order.
 * track { mode (2 = loop), keys, key * }, key { time, value, kind, tangent, tangent, - }.
 * Verification: tests/asm_c/test_csdtrack.sh (translation of the originals against this, host). */
#include <stdint.h>
typedef uint32_t u32; typedef int32_t s32; typedef float f32;
#define W(a) (*(volatile u32 *)(uintptr_t)(a))
#define F(a) (*(volatile f32 *)(uintptr_t)(a))
extern "C" {
u32 func_0028B990(u32, u32, u32, u32, f32, f32);
f32 func_0067B4D0(f32, f32), func_0028BF40(s32, s32, f32);
}
static inline u32 bits(f32 f) { u32 u; __builtin_memcpy(&u, &f, 4); return u; }
static inline f32 flt(u32 u) { f32 f; __builtin_memcpy(&f, &u, 4); return f; }
static inline f32 at(u32 key) { return (f32)(s32)W(key); }

static __attribute__((noinline)) u32 value_ref(u32 key, u32 ref, u32 ch, u32 scene) {
    static u32 r;   /* its address goes to a translated function */
    func_0028B990((u32)(uintptr_t)&r, ch, scene, ref, F(key + 4), F(ref + 8));
    return *(volatile u32 *)&r;
}
static inline u32 value(u32 key, u32 ref, u32 ch, u32 scene) {
    if (ref && ch - 1 < 2 && (s32)W(W(scene + 4)) >= 2) return value_ref(key, ref, ch, scene);
    return W(key + 4);
}
static inline f32 part(u32 lo, u32 hi, f32 t, s32 *len) {   /* how far t is from lo to hi */
    const s32 a = (s32)W(lo), d = (s32)(W(hi) - (u32)a);
    *len = d;
    return d > 0 ? (t - (f32)a) / (f32)d : 0.0f;
}
static u32 between(u32 lo, u32 rl, u32 hi, u32 rh, u32 ch, u32 scene, f32 t) {
    const u32 kind = W(lo + 8);
    const u32 va = value(lo, rl, ch, scene);
    if (kind - 1 >= 2) return va;
    const f32 a = flt(va), b = flt(value(hi, rh, ch, scene));
    s32 d;
    const f32 r = part(lo, hi, t, &d);
    if (kind == 1) return bits(b * r + a * (1.0f - r));
    const f32 n = (f32)d, p = F(lo + 0xC), q = F(lo + 0x10), e = b - a, r2 = r * r;
    const f32 c3 = n * (p + q) + -2.0f * e, c2 = 3.0f * e - n * (0.0f + q + 2.0f * p);
    return bits(a + (c2 * r2 + c3 * (r2 * r) + n * p * r));
}
static u32 colour(u32 lo, u32 hi, f32 t) {
    const u32 a = W(lo + 4), b = W(hi + 4);
    s32 d;
    const f32 r = part(lo, hi, t, &d), i = 1.0f - r;
    u32 c = 0;
    for (u32 s = 0; s < 32; s += 8) c |= ((u32)(s32)((f32)(s32)(b >> s & 0xFF) * r + (f32)(s32)(a >> s & 0xFF) * i) & 0xFF) << s;
    return c;
}

extern "C" u32 func_0028B220(u32 out, u32 tr, u32 tbl, u32 ch, u32 flag, u32 scene, f32 t, f32 dt) {   /* argmask: 6 2 0 - */
    const u32 keys = W(tr + 8), n = W(tr + 4), last = keys + 24 * n - 24;
    const u32 refs = tbl ? W(tbl) : 0;
    const s32 end = (s32)W(last);
    if ((f32)end <= t) {
        if (W(tr) == 2) {
            if (end) t = func_0067B4D0(t, (f32)end);
            else { t = 0.0f; if (!(dt <= 0.0f)) W(flag) = 0; }
        } else {
            if (!(dt <= 0.0f)) W(flag) = 0;
            W(out) = value(last, refs ? W(refs + 4 * n - 4) : 0, ch, scene);
            return 0;
        }
    }
    if (!(at(keys) <= t)) {
        if (dt < 0.0f) W(flag) = 0;
        W(out) = value(keys, refs ? W(refs) : 0, ch, scene);
        return 0;
    }
    u32 hi = keys, i = 1;   /* the first key passed the test above */
    while (i < n) { hi += 24; if (!(at(hi) <= t)) break; i++; }
    if (i == n) i--;   /* past the last: the last two */
    const u32 lo = i ? hi - 24 : hi, rh = refs ? W(refs + 4 * i) : 0, rl = refs ? W(refs + 4 * i - (i ? 4 : 0)) : 0;
    if (ch - 7 < 5) W(out) = colour(lo, hi, t);
    else if (ch - 1 < 6) {
        u32 v = between(lo, rl, hi, rh, ch, scene, t);
        if (ch == 6) {
            const f32 a = F(lo + 4), b = F(hi + 4), r = b == a ? 0.0f : (flt(v) - a) / (b - a);
            const s32 x = (s32)a, y = (s32)b;
            v = bits(x > 10000 ? func_0028BF40(x, y, r) : r + (f32)(s32)((u32)x + (u32)y * 10000));   /* over 10000: the original's stop */
        }
        W(out) = v;
    } else W(out) = value(lo, rl, ch, scene);
    return 0;
}
