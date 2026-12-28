/* func_00530E80 (set of materials m, their rest values r, animation a, skip or 0; f12 t): sets what the animation's tracks give at time t; with
 * the texture places' keys 0x530AB0, the way of the time 0x518EE0 and the two straight key tables 0x51A7E0 / 0x51CC00 in place. The rare kinds
 * (colours, light, pictures) stay calls. Set: { .., number + 0x10, items + 0x14 }, item { kind, data }; animation { flags, .., number of tracks + 0xC,
 * tracks + 0x10 }, track of 0x28 bytes: { kind, flags, item (, texture), from, to, low, high, keys' number + 0x1C, .., keys + 0x24 }, sorted by item.
 * Test: tests/asm_c/test_matanim.sh. */
#include "shared.h"
typedef int16_t s16;
#define H(a) (*(s16 *)(uintptr_t)(a))
extern "C" u32 func_005300E0(u32, u32, f32), func_00530400(u32, u32, f32), func_00530520(u32, u32, f32), func_00530600(u32, u32, f32),
    func_005308A0(u32, u32, f32), func_00530960(u32, u32, f32), func_00530030(u32, u32, u32), func_0051CAF0(u32, u32, u32, f32),
    func_0051CB80(u32, u32, u32, f32), func_0051A4F0(u32, u32, u32, f32), func_0051B010(u32, u32, u32, f32), func_0051C500(u32, u32, u32, f32);
SH_INL s32 below(f32 q) { const s32 n = (s32)q; return q < 0.0f ? n - 1 : n; }
/* 0x518EE0: the time within [lo, hi) after the way's rule; false: nothing to show. Rule 0x40 leaves o alone. */
static __attribute__((noinline)) bool way(f32 *o, u32 fl, f32 lo, f32 hi, f32 t) {
    if (fl & 0x40) return lo <= t && t < hi + F(0x00877F70 - 0x5698);
    switch (fl & 0x1F0000) {
    case 0x20000: *o = lo <= t ? hi <= t ? hi : t : lo; return true;       /* stays at the end */
    case 0x40000:                                                          /* again and again */
        if (lo <= t && t < hi) { *o = t; return true; }
        { const f32 d = hi - lo; *o = t - d * (f32)below((t - lo) / d); }
        return true;
    case 0x80000: {                                                        /* there and back */
        const f32 d = hi - lo, p = t - lo; const s32 n = below(p / d);
        *o = n & 1 ? (lo - p) + d * (1.0f + (f32)n) : t - d * (f32)n;
        return true; }
    case 0x10000: *o = t; return lo <= t && t < hi;
    default: *o = t; return false;
    }
}
/* the last key not after t, n values of 4 bytes behind each time: 0x51A7E0 (n 1), 0x51CC00 (n 2) */
template <int N> static __attribute__((noinline)) void straight(u32 k, u32 count, u32 out, f32 t) {
    u32 lo = 0, hi = count;
    const u32 sz = 4 + 4 * N;
    while (hi - lo >= 2) { const u32 m = (lo + hi) >> 1; if (t < F(k + sz * m)) hi = m; else lo = m; }
    k += sz * lo;
    if ((s32)lo >= (s32)(count - 1)) { for (int i = 1; i <= N; i++) W(out - 4 + 4 * i) = W(k + 4 * i); return; }
    const f32 t1 = F(k + sz), p = (t - t1) / (F(k) - t1), q = 1.0f - p;
    for (int i = 1; i <= N; i++) F(out - 4 + 4 * i) = F(k + sz + 4 * i) * q + F(k + 4 * i) * p;
}
/* 0x530AB0: place of a texture: both numbers in one table or one of them */
static __attribute__((noinline)) void place(u32 it, u32 tr, f32 u) {
    const u32 kind = W(it), both = W(tr) & 0x1800000, rule = W(tr + 4) & 0xE77, n = W(tr + 0x1C), k = W(tr + 0x24);
    const s32 st = H(tr + 0xA);
    u32 d = W(it + 4);
    if (kind == 0x800) { if (st >= 2) return; d += st * 112; } else if (kind != 0x400 || st > 0) return;
    W(d + 0x50) &= 0xDFFFFFFFu;
    d += both == 0x1000000 ? 0x5C : 0x58;
    if (both == 0x1800000) {
        if (rule == 2) straight<2>(k, n, d, u); else if (rule == 4) func_0051CB80(k, n, d, u);
        return;
    }
    switch (rule) {
    case 2: straight<1>(k, n, d, u); break;
    case 4: func_0051A4F0(k, n, d, u); break;
    case 0x10: func_0051B010(k, n, d, u); break;
    case 0x20: func_0051C500(k, n, d, u); break;
    }
}
SH_INL void copy3(u32 d, u32 s) { const u32 a = W(s), b = W(s + 4), c = W(s + 8); W(d) = a; W(d + 4) = b; W(d + 8) = c; }
#define OWN 0x40000000u   /* + 0x40: changed */
static __attribute__((noinline)) void rest(u32 it, u32 from, u32 tr) {   /* a track that is over: the rest value again */
    const u32 v = W(tr), kind = W(it), m = W(it + 4), r = W(from + 4);
    const s32 st = H(tr + 0xA);
    if (v & 0x100) W(m + 0x40) = W(r + 0x40) & 0x10 ? W(m + 0x40) | 0x10 : W(m + 0x40) & ~0x10u;
    else if (v & 0xE00) {
        const u32 o = (W(m + 0x40) |= OWN) & 8 ? 0x10 : 0;
        copy3(m + o, r + o);
        if (kind == 0x800) { const u32 q = W(m + 0xB0) & 8 ? 0x80 : 0x70; copy3(m + q, r + q); }
    } else if (v & 0x1000) {
        W(m + 0x40) |= OWN;
        const f32 a = F(r + 0x1C);
        F(m + 0x1C) = a;
        if (a == 128.0f) W(m + 0x44) &= ~0x40u; else W(m + 0x44) |= 0x40;
    } else if (v & 0xE000) {
    } else if (v & 0x10000) { W(m + 0x40) |= OWN; W(m + 0xC) = W(r + 0xC); }
    else if (v & 0x20000) {
    } else if (v & 0x1C0000) {
        if (W(m + 0x40) & 8) return;
        W(m + 0x40) |= OWN;
        copy3(m + 0x10, r + 0x10);
        if (kind == 0x800) copy3(m + 0xF0, r + 0xF0);
    } else if (v & 0x200000) {
        if (kind == 0x800) { if (st < 2) H(m + st * 112 + 0x56) = H(r + st * 112 + 0x56); }
        else if (kind == 0x400 && st <= 0) H(m + 0x56) = H(r + 0x56);
    } else if (v & 0x400000) {
        if (kind == 0x400) return;
        if (kind == 0x800) { if (st != 1) return; W(m + 112 + 0x1C) = W(r + 112 + 0x1C); }
        W(m + 0x40) |= OWN;
    } else if (v & 0x1800000) func_00530030(it, from, tr);
}
SH_INL void show(u32 it, u32 tr, f32 u) {
    const u32 v = W(tr);
    if (v & 0x100) {
        const u32 d = W(it + 4);
        if ((W(tr + 4) & 0xE77) != 4) return;
        u32 on = 0;
        func_0051CAF0(W(tr + 0x24), W(tr + 0x1C), (u32)(uintptr_t)&on, u);
        W(d + 0x40) = on ? W(d + 0x40) | 0x10 : W(d + 0x40) & ~0x10u;
    } else if (v & 0xE00) func_005300E0(it, tr, u);
    else if (v & 0x1000) func_00530400(it, tr, u);
    else if (v & 0xE000) return;
    else if (v & 0x10000) func_00530520(it, tr, u);
    else if (v & 0x20000) return;
    else if (v & 0x1C0000) { if (!(W(W(it + 4) + 0x40) & 8)) func_00530600(it, tr, u); }
    else if (v & 0x200000) func_005308A0(it, tr, u);
    else if (v & 0x400000) func_00530960(it, tr, u);
    else if (v & 0x1800000) place(it, tr, u);
}
extern "C" u32 func_00530E80(u32 m, u32 r, u32 a, u32 skip, f32 t) {   /* argmask: 4 1 0 - */
    const s32 n = (s32)W(m + 0x10), all = (s32)W(a + 0xC);
    const u32 hold = W(a) & 0x20000;
    u32 it = W(m + 0x14), from = W(r + 0x14), tr = W(a + 0x10);
    const u32 end = tr + 0x28 * (all > 0 ? all : 0);
    f32 u = 0.0f;
    for (s32 i = 0; i < n; i++, it += 8, from += 8) {
        if (tr == end) break;
        if (skip && W(skip + 4 * i) == 1) continue;
        for (u32 q = tr;; q += 0x28) {
            if (q == end) break;
            const s32 of = W(q) & 0x1E00000 ? H(q + 8) : (s32)W(q + 8);
            if (i < of) { tr = q; break; }
            if (i != of || !(F(q + 0xC) <= t)) continue;
            const f32 to = F(q + 0x10);
            const u32 fl = hold && t == to ? 0x20000 : W(q + 4);
            if (t <= to) { if (way(&u, fl, F(q + 0x14), F(q + 0x18), t)) show(it, q, u); }
            else if (fl & 0x10000) rest(it, from, q);
        }
    }
    return 0;
}
