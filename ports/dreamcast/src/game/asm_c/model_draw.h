/* The model object's draw (0x113570 colour, 0x113790 shadow pass) and what both run through. Object: +0x24 bits 0..1 kind, bytes +0x28 on,
 * +0x2A, +0x2B, +0x2E, +0x2F switches, +0x40 texture override (>= 0), +0xF8 texture swap, +0x110, +0x120 matrix, +0x194 loaded. */
#pragma once
#include <stdint.h>
typedef uint32_t u32; typedef int32_t s32; typedef float f32;
#define W(a) (*(volatile u32 *)(uintptr_t)(a))
#define B(a) (*(volatile uint8_t *)(uintptr_t)(a))
#define F(a) (*(volatile f32 *)(uintptr_t)(a))
#define M_INL static inline __attribute__((always_inline))
#define ST 0x00872DB8u        /* gp - 0x51B8: the pass's state, bytes 0..3 */
#define SWAP_NOW 0x00872CB4u  /* gp - 0x52BC: the texture swap in force */
#define SWAPS 0x00873C08u     /* gp - 0x4368: the swap table */
extern "C" {
u32 func_000F6260(u32); u32 func_000F6280(u32); u32 func_00527C90(u32);
u32 func_000DAB50(u32); u32 func_00509500(u32, u32, u32); u32 func_00113A20(u32, u32, u32);
}
/* 0x1142C0 (state cleared, byte 3 = the world's light has its block), then the light object: **(gp - 0x5208) */
M_INL u32 md_begin(void) {
    const u32 h = W(0x00872D68u), p = h ? W(h) : 0, l = p ? W(p) : 0;
    B(ST) = 0; B(ST + 1) = 0; B(ST + 2) = 0;
    B(ST + 3) = l ? W(l + 0x120) != 0 : 1;
    return l;
}
/* the light's switch before the draw; returns state byte 3 as it was */
M_INL u32 md_light_on(u32 s, u32 l) {
    const u32 on = B(ST + 3);
    if (B(s + 0x2B) == 1) { if (l) { func_000F6280(l); func_00527C90(0); B(ST + 3) = 0; } }
    else if (on == 1 && l) func_000F6260(l);
    return on;
}
M_INL void md_light_off(u32 s, u32 l, u32 on) {
    if (B(s + 0x2B) != 1 || !l) return;
    B(ST + 3) = (uint8_t)on;
    if (on) { func_000F6260(l); func_00527C90(1); } else { func_000F6280(l); func_00527C90(0); }
}
M_INL void md_state(u32 s) {
    if (B(s + 0x2F) == 1) B(ST + 2) = 1;
    if ((s32)W(s + 0x40) >= 0) { B(ST + 2) = 0; B(ST + 1) = 1; }
}
/* 0xD9530 -> 0xDAB50 -> 0x51EDE0: the object's texture swap */
M_INL void md_swap(u32 t) {
    if (W(t + 4)) {
        if (W(t + 0x10) == W(0x00815CA0u)) {
            const u32 x = W(t + 0xC);
            W(0x0089C964u) = 0xFFFFFFFFu; W(0x00873CC8u) = x; W(0x0089C968u) = 0xFFFFFFFFu; W(0x00873D90u) = 1;
        } else if (W(SWAPS)) func_00509500(W(SWAPS), t + 0x10, 0);
        else func_000DAB50(t);   /* first use: makes the table */
    }
    W(SWAP_NOW) = t;
}
