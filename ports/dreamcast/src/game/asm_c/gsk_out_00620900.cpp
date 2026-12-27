/* func_00620900 (gsk, plane, out): Havok, nearest points: the result: normal, a point on it, distance. The point: the only corner of a
 * (+ 0x20), else from the only corner of b (+ 0xA0) along the normal, else the one at + 0x130.   Test: tests/asm_c/test_gsktri.sh. */
#include "hk_vu.h"
extern "C" void func_00620900(u32 g, u32 pl, u32 o) {   /* argmask: 3 0 0 - */
    const f32 *n = FP(pl); f32 *d = FP(o); const f32 w = n[3];
    { const f32 x = n[0], y = n[1], z = n[2]; d[8] = w; d[0] = x; d[1] = y; d[2] = z; d[3] = w; }
    if (U32(g) != 1 && U32(g + 4) == 1) { const f32 *s = FP(g + 0xA0); for (int k = 0; k < 4; k++) d[4 + k] = s[k] + w * d[k]; return; }
    const u32 *s = (const u32 *)FP(g + (U32(g) == 1 ? 0x20 : 0x130)); u32 *t = (u32 *)(d + 4); for (int k = 4; k; k--) *t++ = *s++;
}
