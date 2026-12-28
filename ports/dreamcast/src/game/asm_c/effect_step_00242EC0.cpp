/* func_00242EC0 (effect object, dt): one update of an effect in the world: when a step's time has come (+0x24), its particles are stepped (0x1054A0) with
 * the matrix of its place (+0x5C) on the matrix stack 0x881440; when they are all gone it ends (+4 bit 0) or waits (+0x20 = 1). Up to 27 effects an update.
 * Flags: +0x21 bit 2 and +0x22 bit 0 (outside the view: 0x243870): stands still unless +0x23 (ending) is 1. +0x17C: its sound.
 * The matrix is written where the stack wants it, the heap's number (0xD6480, 0xD64A0) in place. Test: tests/asm_c/test_effectstep.sh. */
#include "vec3.h"
#define W(a) (*(volatile u32 *)(uintptr_t)(a))
#define F(a) (*(volatile f32 *)(uintptr_t)(a))
#define B(a) (*(volatile uint8_t *)(uintptr_t)(a))
#define STK 0x00881440u        /* { room, number, -, top } */
#define HEAPS 0x00872C90u      /* numbers of the heaps in use, + 8: how many */
extern "C" {
u32 func_00243870(u32 o), func_002B0400(u32 s), func_001054A0(u32 parts, u32 a1, u32 a2, u32 n), func_0051CD90(u32 st);
static void end(u32 o) {
    const u32 s = W(o + 0x17C);
    if (s) { func_002B0400(s); W(o + 0x17C) = 0; }
    *(volatile uint16_t *)(uintptr_t)(o + 4) |= 1;
}
u32 func_00242EC0(u32 o, f32 dt) {
    const uint8_t how = B(o + 0x21);
    if ((how & 4) && B(o + 0x23) != 1) return 0;
    if ((B(o + 0x22) & 1) && B(o + 0x23) != 1 && func_00243870(o)) return 0;
    const uint8_t wait = B(o + 0x20);
    if (wait) { if (wait == 1 && B(o + 0x23) == 1) end(o); return 0; }
    const f32 at = F(o + 0x24) + dt, step = F(0x008709A8u);
    F(o + 0x24) = at;
    if (at < step) { if (W(STK + 4) >= W(STK)) func_0051CD90(STK); return 0; }   /* a full stack: the original takes one off that it did not put there */
    const f32 x = F(o + 0x5C), y = F(o + 0x60), z = F(o + 0x64);
    if (W(STK + 4) < W(STK)) {
        const u32 t = W(STK + 0xC) + 0x40, m = t & ~15u;
        W(m) = 0x3F800000; W(m + 4) = 0; W(m + 8) = 0; W(m + 12) = 0;
        W(m + 16) = 0; W(m + 20) = 0x3F800000; W(m + 24) = 0; W(m + 28) = 0;
        W(m + 32) = 0; W(m + 36) = 0; W(m + 40) = 0x3F800000; W(m + 44) = 0;
        F(m + 48) = x; F(m + 52) = y; F(m + 56) = z; W(m + 60) = 0x3F800000;
        W(STK + 0xC) = t; W(STK + 4) = W(STK + 4) + 1;
    }
    const uint8_t h = B(HEAPS + 8) + 1;
    B(HEAPS + 8) = h; B(HEAPS + h) = 5;
    F(o + 0x24) = 0.0f;
    const u32 live = func_001054A0(o + 0xD0, o + 0xB0, o + 0xC0, (u32)(int32_t)(30.0f * ee_div(2.0f, step)));
    const uint8_t g = B(HEAPS + 8);
    B(HEAPS + g) = 0; B(HEAPS + 8) = g - 1;
    func_0051CD90(STK);
    if (live) return 0;
    const uint8_t left = B(o + 0x23);
    if (left == 1) end(o); else if (!left) B(o + 0x20) = 1;
    return 0;
}
}
