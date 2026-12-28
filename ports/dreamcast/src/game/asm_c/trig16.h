/* sine and cosine of an angle in 1/65536 turns from the game's table (0x00518920, 0x005189C0: quarter wave at 0x816C10, 16 steps between two entries) */
#pragma once
#include "ic.h"
#define TF(a) (*(const float *)(uintptr_t)(a))
static inline float sin16(uint32_t a) {
    const uint32_t i = a >> 2 & 0xFFC, frac = a & 15, at = a & 0x4000 ? 0x00817C10u - i : 0x00816C10u + i;
    float v = TF(at);
    if (frac) v = v + TF(0x00768BB0u + 4 * frac) * (TF(a & 0x4000 ? at - 4 : at + 4) - v);
    return a & 0x8000 ? -v : v;
}
static inline float cos16(uint32_t a) { return sin16(a + 0x4000); }
extern "C" float func_00518920(uint32_t), func_005189C0(uint32_t);
/* through the game's two function pointers (gp - 0x7554 cosine, gp - 0x7550 sine), which hold these two */
static __attribute__((noinline)) float trig_slot(uint32_t slot, uint32_t a) {
    const uint32_t f = *(const uint32_t *)(uintptr_t)slot;
    if (f == (uint32_t)(uintptr_t)func_005189C0) return cos16(a);
    if (f == (uint32_t)(uintptr_t)func_00518920) return sin16(a);
    static dc_ic_t ic[2];
    return ((float (*)(uint32_t))mips_ic(&ic[slot == 0x00870A20u], f))(a);
}
#define COS(a) trig_slot(0x00870A1Cu, a)
#define SIN(a) trig_slot(0x00870A20u, a)
