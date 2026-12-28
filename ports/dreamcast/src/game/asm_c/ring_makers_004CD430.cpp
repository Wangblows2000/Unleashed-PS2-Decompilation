/* func_004CD430 (maker of rings on a boss's track, GimRingGenerator4, up to 80 in a stage): once per update.  A ring that is gone leaves its slot (0x4CD5A0); a
 * player that is nearer than +0x1A4 changes nothing; while the player runs by itself, the rings of the player's direction are shown (0x4CD950), the others hidden
 * (0x4CD910).  A stage that starts again (0x4CD4F0) and a ring to be made (0x4CD600) go the game's way.  Maker: { place + 0xC0, slots + 0x19C, distance + 0x1A4,
 * direction + 0x1A8, rings + 0x1AC, slot empty + 0x3AC }; ring: flags + 4: 1 gone, 8 hidden.  Test: tests/asm_c/test_ringmakers.sh. */
#include "shared.h"
extern "C" u32 func_004CD4F0(u32), func_004CD600(u32), func_0016C5C0(u32, u32), func_001CA000(u32, u32);
SH_INL bool is(u32 t, u32 a, u32 (*f)(u32, u32)) { return t == a || t == (u32)(uintptr_t)f; }
extern "C" u32 func_004CD430(u32 s) {   /* argmask: 1 0 0 - */
    if (W(0x008733FC)) return func_004CD4F0(s);
    static dc_ic_t ic[2];
    const u32 n = W(s + 0x19C); u32 any = 0, all = 8;
    for (u32 i = 0; i < n; i++) {
        const u32 p = W(s + 0x1AC + 4 * i); if (!p) continue;
        const u32 f = *(uint16_t *)(uintptr_t)(p + 4);
        if (f & 1) { W(s + 0x1AC + 4 * i) = 0; W(s + 0x3AC) = 1; } else any |= f, all &= f;
    }
    const u32 mgr = W(0x00872F48), pl = W(mgr + 0x94 + 12 * W(mgr + 0xC0)), vt = W(pl + 0x1C), at = W(vt + 0x104), run = W(vt + 0x210);
    u32 msg[6]; f32 pos[4]; const f32 *v = pos;
    if (is(at, 0x0016C5C0, func_0016C5C0)) v = &F(W(W(pl + 0x170) + 0xD0) + 0x50);
    else {
        pos[0] = pos[1] = pos[2] = 0; ((u32 *)pos)[3] = 0x0084A2C0; msg[0] = 0; msg[3] = 0x0084EF38; msg[4] = (u32)(uintptr_t)pos;
        ((u32 (*)(u32, u32))mips_ic(&ic[0], at))(pl, (u32)(uintptr_t)msg); asm volatile("" ::: "memory");
    }
    const f32 x = v[0] - F(s + 0xF0), y = v[1] - F(s + 0xF4), z = v[2] - F(s + 0xF8);
    if (__builtin_sqrtf(y * y + x * x + z * z) < F(s + 0x1A4)) return 0;
    u32 way;
    if (is(run, 0x001CA000, func_001CA000)) {
        const u32 o = W(pl + 0x170);
        if (!(W(W(W(o + 0x37C) + 8) + 4) >> 16 & 1)) return 0;
        way = W(o + 0x1130);
    } else {
        msg[0] = 0; msg[3] = 0x0085C548; msg[4] = 0; msg[5] = 4;
        ((u32 (*)(u32, u32))mips_ic(&ic[1], run))(pl, (u32)(uintptr_t)msg); asm volatile("" ::: "memory");
        if (!B((uintptr_t)&msg[4])) return 0;
        way = msg[5];
    }
    const bool show = (way == 1) == W(s + 0x1A8);
    if (show ? any & 8 : !(all & 8)) for (u32 i = 0; i < n; i++) if (const u32 p = W(s + 0x1AC + 4 * i)) {
        uint16_t &f = *(uint16_t *)(uintptr_t)(p + 4); f = show ? f & ~8 : f | 8;
    }
    return show && W(s + 0x3AC) ? func_004CD600(s) : 0;
}
