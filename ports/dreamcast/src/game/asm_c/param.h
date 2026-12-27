/* Parameter sets of the player states. A set: map<u32, any> (root + 4), map<u32, s32> (root + 0x14: the parameter that scales this one),
 * parent set + 0x20. A map's node: left, right, parent, key + 0xC, value + 0x10. An any: pointer to a holder { table, value }. */
#pragma once
#include <stdint.h>
typedef uint32_t u32; typedef float f32;
#define W(a) (*(u32 *)(uintptr_t)(a))
#define P_INL static inline __attribute__((always_inline))
extern "C" { u32 func_00167170(u32 set, u32 val, u32 index, u32 key), func_00167E80(u32 any); f32 func_00167660(u32 any); }
P_INL u32 set_find(u32 head, u32 key) {   /* 0x167780, 0x1677E0: node or 0 */
    u32 n = W(head), r = 0;
    while (n) if (W(n + 0xC) < key) n = W(n + 4); else { r = n; n = W(n); }
    return r && W(r + 0xC) == key ? r : 0;
}
/* The only holder of a float in the program has the table 0x84C4A0 (its type function 0x192690 gives the type at 0x7AD688). */
P_INL bool any_float(u32 any, f32 *v) {
    const u32 h = W(any);
    if (__builtin_expect(!h || W(h) != 0x0084C4A0u, 0)) return false;
    *v = *(f32 *)(uintptr_t)(h + 4);
    return true;
}
