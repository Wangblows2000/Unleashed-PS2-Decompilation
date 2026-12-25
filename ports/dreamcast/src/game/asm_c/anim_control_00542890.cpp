/* func_00542890 (control, dt) -- (bin2asm, no decomp source): one step of an animation control: local time +8 (speed +0x34, crop +0x7C / +0x80,
 * binding +0x1C), loop counts +0x38 / +0x3C with the limit +0x40, ease state +0x78 with its share +0x74 and curves +0x50 / +0x60, weight
 * +0xC, and the listeners (+0x84, +0x88) on a loop or an ended ease.
 * Verification: tests/asm_c/test_anim.sh (translation of the original against this, host). */
#include "ic.h"
typedef uint32_t u32; typedef int32_t s32; typedef float f32;
#define W(a) (*(volatile u32 *)(uintptr_t)(a))
typedef u32 (*fn)(u32, u32, u32, u32, u32, u32, u32, u32, f32);
static inline __attribute__((always_inline)) s32 whole(f32 q) {   /* FTRC saturates as the EE's cvt.w.s */
#ifndef __sh__
    if (q >= 2147483648.0f) return 0x7FFFFFFF;
    if (q < -2147483648.0f) return -0x7FFFFFFF - 1;
#endif
    return (s32)q;
}
static __attribute__((noinline)) void tell(u32 c_, u32 slot, u32 n, f32 dt) {   /* slot 0: the ease's end, by the state at each call */
    static dc_ic_t ic;
    for (s32 i = 0; i < (s32)W(c_ + 0x88); i++) {
        const u32 l = W(W(c_ + 0x84) + 4 * i), k = slot ? slot : W(c_ + 0x78) < 2 ? 0x10 : 0x14;
        ((fn)mips_ic(&ic, W(W(l) + k)))(l, c_, n, 0, 0, 0, 0, 0, dt);
    }
}
extern "C" void func_00542890(u32 c_, f32 dt) {   /* argmask: 1 1 0 - */
    struct ctl { u32 a0[2]; f32 time, weight; u32 a1[3], bind; u32 a2[4]; f32 full, speed; u32 up, down; s32 limit; u32 a3[3]; f32 curve[2][4]; f32 rate, share; u32 state; f32 head, tail; } *c = (struct ctl *)(uintptr_t)c_;
    f32 len = 0x1.FFFFDCp127f;
    const u32 b = c->bind ? W(c->bind) : 0;
    const f32 head = c->head;
    if (b) { len = *(const f32 *)(uintptr_t)(b + 0xC) - c->tail - head; if (!(0.0f <= len)) len = 0.0f; }
    f32 t = c->time - head;
    if (t < 0.0f) t = 0.0f;
    if (len != 0.0f) {
        s32 loops = 0; bool ended = false;
        t += dt * c->speed;
        if (len < t) {
            loops = whole(t / len); t = t - len * (f32)loops; if (t <= 0.0f) t = 0.0f;
            c->up += loops;
        } else if (t < 0.0f) {
            const s32 n = (s32)((u32)whole(-t / len) + 1); t = t + len * (f32)n; if (!(t < len)) t = len;
            c->down += n; loops = -n;
        }
        const s32 lim = c->limit;
        if (lim > 0) {
            if (c->up >= (u32)lim) { t = len; c->speed = 0.0f; }
            else if (c->down >= (u32)lim + 1) { t = 0.0f; c->speed = 0.0f; }
        }
        c->time = t;
        f32 u = c->share;
        if (u < 1.0f) {
            u = u + c->rate * __builtin_fabsf(dt);
            if (!(u < 1.0f)) { u = 1.0f; ended = true; c->state = c->state ? 3 : 1; }
            c->share = u;
        }
        const f32 *k = c->curve[c->state < 2 ? 0 : 1], k0 = k[0], a = 3.0f * k[1], d = 3.0f * k[2], uu = u * u;
        const f32 q2 = uu * (d + (3.0f * k0 - 6.0f * k[1])), q3 = u * uu * (k[3] + (a - k0 - d));
        c->weight = c->full * (k0 + (q3 + q2 + u * (-3.0f * k0 + a)));
        if (loops) tell(c_, loops > 0 ? 8 : 0xC, loops > 0 ? loops : -loops, dt);
        if (ended) tell(c_, 0, 0, dt);
        t = c->time;
        t += c->head;
    } else t += head;
    c->time = t;
}
