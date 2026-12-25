/* func_00582040 (agent, body a, body b, input, collector, start collector) -- (bin2asm, no decomp source): Havok, slot +0x20 of the convex
 * agents: the linear cast by steps over the closest points (the agent's slot +0x18). Body a moves by the input's way (+0x50) until the
 * distance is within the accuracy (info[0]) or info[1] steps are done. The step count is the only loop condition and every comparison
 * that does not hold returns, a NaN too, as in the original.
 * Verification: tests/asm_c/test_convexcast.sh (translation of the original against this, host). */
#include "ic.h"
#include "vec3.h"
#define P(a) ((u32)(uintptr_t)(a))
#define W(a) (*(volatile u32 *)(uintptr_t)(a))
#define F(a) (*(volatile f32 *)(uintptr_t)(a))
#define B(a) (*(volatile int8_t *)(uintptr_t)(a))
#define BIG 0x7F7FFFEEu
#define ONE_CONTACT 0x0085F0F0u   /* the vtable of the collector of one contact: {vt, limit, hit byte, -, contact +0x10} */
typedef u32 (*closest_t)(u32, u32, u32, u32, u32);
typedef u32 (*add_t)(u32, u32);
static inline __attribute__((always_inline)) void words(u32 d, u32 s, int n) {
    u32 *a = (u32 *)(uintptr_t)d; const u32 *b = (const u32 *)(uintptr_t)s;
    for (int i = 0; i < n; i++) a[i] = b[i];
}
/* what callees get, sizes as the original's frame: input 0x50, contact collectors 0x30, result 0x28 {contact, body a, body b}, body copy
 * {shape, -1, motion, the body} 0x10 and its motion 0xB0; all on 16 bytes, which the SH-4 stack is not */
enum { IN = 0, C1 = 0x50, RES = 0x80, C2 = 0xB0, BODY = 0xE0, MOT = 0xF0, ALL = 0x1A0 };
extern "C" u32 func_00582040(u32 ag, u32 a, u32 b, u32 in, u32 col, u32 start) {   /* argmask: 6 0 0 - */
    static dc_ic_t ic[4];
    u32 raw[(ALL + 12) / 4];
    const u32 m = (P(raw) + 15) & ~15u, c1 = m + C1, res = m + RES, c2 = m + C2, mot = m + MOT;
    W(c1) = ONE_CONTACT; W(c1 + 4) = BIG; W(c1 + 8) = 0; W(c1 + 0x2C) = BIG;
    words(m, in, 5); words(m + 0x20, in + 0x20, 12);
    F(m + 4) = F(in + 0x64) + F(m + 4);
    ((closest_t)mips_ic(&ic[0], W(W(ag) + 0x18)))(ag, a, b, m, c1);
    if (!B(c1 + 8)) return 0;
    words(res, c1 + 0x10, 8); W(res + 0x20) = a; W(res + 0x24) = b;
    if (F(c1 + 0x2C) < F(in + 4) && start) ((add_t)mips_ic(&ic[1], W(W(start) + 0xC)))(start, res);
    f32 d = F(c1 + 0x2C);
    const f32 way = (F(c1 + 0x20) * F(in + 0x50) + F(c1 + 0x24) * F(in + 0x54)) + F(c1 + 0x28) * F(in + 0x58), e = d + way;   /* along the normal; < 0: closing */
    if (!(e <= 0.0f)) return 0;                      /* does not get there */
    if (!(way + F(in + 0x60) < 0.0f)) return 0;      /* less than the allowed penetration */
    f32 t = 0.0f;
    if (d <= F(W(in + 0x68))) {                      /* near enough at the start */
        if (!(d <= 0.0f)) { t = ee_div(d, d - e); if (!(t <= F(col + 4))) return 0; }
        F(res + 0x1C) = t;
    } else {
        t = ee_div(d, d - e);
        F(res + 0x1C) = t;
        W(c2) = ONE_CONTACT;
        for (u32 i = 0x20; i < 0x2C; i += 4) W(c2 + i) = 0;   /* no contact at all: a zero normal, not the stack's, ends the cast */
        words(mot, W(a + 8), 0xAC / 4); W(mot + 0xAC) = W(W(a + 8) + 0xAC);
        W(m + BODY) = W(a); W(m + BODY + 4) = ~0u; W(m + BODY + 8) = mot; W(m + BODY + 0xC) = a;
        for (int n = (int)W(W(in + 0x68) + 4) - 1; n >= 0; n--) {
            W(c2 + 4) = BIG; W(c2 + 8) = 0; W(c2 + 0x2C) = BIG;
            const u32 am = W(a + 8);
            for (u32 i = 0; i < 16; i += 4) F(mot + 0x30 + i) = F(am + 0x30 + i) + t * F(in + 0x50 + i);
            ((closest_t)mips_ic(&ic[2], W(W(ag) + 0x18)))(ag, m + BODY, b, m, c2);
            f32 v = (F(c2 + 0x20) * F(in + 0x50) + F(c2 + 0x24) * F(in + 0x54)) + F(c2 + 0x28) * F(in + 0x58);
            if (!(v < 0.0f)) return 0;
            v = -v; d = F(c2 + 0x2C);
            if (!(d + v * t <= v)) return 0;
            t = ee_div(d, v) + t;
            if (!(t <= F(col + 4))) return 0;
            words(res, c2 + 0x10, 7); F(res + 0x1C) = t;
            if (d <= F(W(in + 0x68))) break;
        }
    }
    ((add_t)mips_ic(&ic[3], W(W(col) + 0xC)))(col, res);
    return 0;
}
