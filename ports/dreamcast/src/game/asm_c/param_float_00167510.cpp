/* func_00167510 (set, any **val, f32 *scale, key) -- decomp src/gameplay/func_00167510.cpp: finds a parameter in the set or its parents
 * (*val) and the factor another parameter gives it (1 without one); 0 = not there. The walks of 0x167170 inlined; what no set has goes
 * through 0x167170 for the original's message. Test: tests/asm_c/test_param.sh. */
#include "param.h"
P_INL u32 up_find(u32 set, u32 key, u32 *at) {
    for (; set; set = W(set + 0x20)) if (const u32 n = set_find(set + 4, key)) { *at = set; return n; }
    return 0;
}
extern "C" u32 func_00167510(u32 set, u32 val, u32 scale, u32 key) {   /* argmask: 4 0 0 - */
    u32 at, any = 0;
    f32 f = 1.0f;
    const u32 n = up_find(set, key, &at);
    if (!n) return func_00167170(set, val, 0, key);
    const u32 i = set_find(at + 0x14, key), by = i ? W(i + 0x10) : ~0u;
    if (val) W(val) = n + 0x10;
    if (by != ~0u) {
        if (const u32 m = up_find(set, by, &at)) any = m + 0x10; else func_00167170(set, 0, 0, by);
        if (any && !any_float(any, &f)) f = func_00167660(any);
    }
    *(f32 *)(uintptr_t)scale = f;
    return 1;
}
