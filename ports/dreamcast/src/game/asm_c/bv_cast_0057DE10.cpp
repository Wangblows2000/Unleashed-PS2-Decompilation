/* func_0057DE10 (agent, a, b, input, collector, start collector or 0): linear cast against a body with a bounding shape, bodies in the other
 * order, in one function with 0x57C9A0: the way is turned round, both collectors get one in front that turns the answers back; first the bounding
 * shape is cast, and only when it is hit the real one, whose agent is made at the first hit. Agent: { .., + 8 owner, bounding agent + 0xC, inner
 * agent + 0x10 }. The three debug timer entries (0x872F68, never with room) are left out. Test: tests/asm_c/test_bvcast.sh. */
#include "ic.h"
typedef uint32_t u32; typedef float f32;
#define W(a) (*(volatile u32 *)(uintptr_t)(a))
#define P(a) ((u32)(uintptr_t)(a))
#define FAR 0x7F7FFFEEu
struct alignas(16) turned { u32 vt, dist, pad[2], way[4], to, pad2[3]; };   /* a collector (0x85EE00) that turns the answers back */
struct alignas(16) one { u32 vt, dist; uint8_t hit; u32 pad[8], best; };    /* the collector of one contact (0x85F0F0): best at + 0x2C */
struct body { u32 shape, key, place, up; };
typedef u32 (*cast_t)(u32, u32, u32, u32, u32, u32);
extern "C" u32 func_0057DE10(u32 ag, u32 a, u32 b, u32 in, u32 col, u32 start) {   /* argmask: 6 0 0 - */
    static dc_ic_t ic[3];
    struct { alignas(16) u32 i[28]; turned c, s; one hit; body q; } w;
    const u32 *const n = (const u32 *)(uintptr_t)in;
    for (int k = 0; k < 5; k++) w.i[k] = n[k];
    for (int k = 8; k < 20; k++) w.i[k] = n[k];
    for (int k = 20; k < 24; k++) { const u32 v = n[k]; w.i[k] = v ^ 0x80000000u; w.c.way[k - 20] = v; }
    for (int k = 24; k < 27; k++) w.i[k] = n[k];
    w.c.vt = 0x0085EE00u; w.c.dist = FAR; w.c.to = col;
    if (start) { w.s.vt = 0x0085EE00u; w.s.dist = FAR; w.s.to = start; for (int k = 0; k < 4; k++) w.s.way[k] = w.c.way[k]; }
    w.hit.vt = 0x0085F0F0u; w.hit.dist = FAR; w.hit.hit = 0; w.hit.best = FAR;
    const u32 sh = W(b);
    w.q.shape = W(sh + 0x10); w.q.key = 0xFFFFFFFFu; w.q.place = W(b + 8); w.q.up = b;
    const u32 bv = W(ag + 0xC);
    ((cast_t)mips_ic(&ic[0], W(W(bv) + 0x1C)))(bv, P(&w.q), a, P(w.i), P(&w.hit), P(&w.hit));
    if (!*(volatile uint8_t *)&w.hit.hit) return 0;
    w.q.shape = W(sh + 0x18); w.q.key = 0;
    u32 g = W(ag + 0x10);
    if (!g) {
        const u32 d = w.i[0], row = *(const uint8_t *)(uintptr_t)(d + (w.i[4] ? 0x5A0 : 0x1A0) + 32 * W(w.q.shape + 0xC) + W(W(a) + 0xC));
        g = ((u32 (*)(u32, u32, u32, u32))mips_ic(&ic[1], W(d + 20 * row + 0x9A0)))(P(&w.q), a, P(w.i), W(ag + 8));
        W(ag + 0x10) = g;
    }
    ((cast_t)mips_ic(&ic[2], W(W(g) + 0x1C)))(g, P(&w.q), a, P(w.i), P(&w.c), start ? P(&w.s) : 0);
    return 0;
}
