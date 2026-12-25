/* May two filter keys collide (0x1EF830; key 1 never does): the "with" set of one meets the "is" set of the other. Inline form of
 * dc_gamefast.c's, for the filter's virtual functions 0x1F3100 / 0x1F3200 and their this-adjusting entries 0x1F3320 / 0x1F3350.
 * Each asks the shape container (table slot + 0x18) for the key of the sub-shape k. Test: tests/asm_c/test_filterkey.sh. */
#pragma once
#include "ic.h"
typedef uint32_t u32;
#define W(a) (*(u32 *)(uintptr_t)(a))
#define KEY_VEC W(0x00872F90u)   /* bits_key.h */
extern "C" u32 func_001EF830(u32 self, u32 a, u32 b);
typedef u32 (*sub_key_t)(u32 o, u32 k);
static inline __attribute__((always_inline)) u32 filter_pair(u32 self, u32 a, u32 b) {
    if (a == 1 || b == 1) return 0;
    const u32 v = KEY_VEC, n = W(v + 4), d = W(v + 8);
    if (a >= n || b >= n) return func_001EF830(self, a, b);
    const u32 *p = (const u32 *)(uintptr_t)(d + 32 * a), *q = (const u32 *)(uintptr_t)(d + 32 * b);
    return ((p[4] & q[0]) | (p[5] & q[1]) | (p[6] & q[2]) | (p[7] & q[3]) | (q[4] & p[0]) | (q[5] & p[1]) | (q[6] & p[2]) | (q[7] & p[3])) != 0;
}
static inline __attribute__((always_inline)) u32 filter_nested(dc_ic_t *ic, u32 out, u32 self, u32 body, u32 o, u32 k) {   /* body: the outermost one counts */
    for (u32 up; (up = W(body + 0xC)); ) body = up;
    const u32 a = W(body + 0x1C), v = filter_pair(self, a, ((sub_key_t)mips_ic(ic, W(W(o) + 0x18)))(o, k));
    *(volatile uint8_t *)(uintptr_t)out = (uint8_t)v;
    return v;
}
static inline __attribute__((always_inline)) u32 filter_input(dc_ic_t *ic, u32 out, u32 self, u32 in, u32 o, u32 k) {
    const u32 b = ((sub_key_t)mips_ic(ic, W(W(o) + 0x18)))(o, k), v = filter_pair(self, W(in + 0x20), b);
    *(volatile uint8_t *)(uintptr_t)out = (uint8_t)v;
    return v;
}
