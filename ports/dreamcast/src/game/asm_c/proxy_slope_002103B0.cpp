/* func_002103B0 (proxy, planes, i, up, cosine): a plane steeper than the slope limit gets a second, upright plane at the list's end.
 * Test: tests/asm_c/test_charproxy.sh. */
#include "proxy.h"
extern "C" u32 func_002103B0(u32, u32 list, u32 i, u32 up_, f32 slope) {   /* argmask: 4 1 0 - */
    const f32 *up = (const f32 *)(uintptr_t)up_, *s = (const f32 *)(uintptr_t)(W(list) + i * 64);
    const f32 up0[4] = { up[0], up[1], up[2], up[3] }, c = dot3(s, up0);
    if (c <= F(0x0087008Cu) || !(c < slope)) return 0;
    if (W(list + 4) == (W(list + 8) & 0x3FFFFFFFu)) func_005484A0(list, 0x40);
    const u32 n = W(list + 4);
    W(list + 4) = n + 1;
    const u32 *q = (const u32 *)(uintptr_t)(W(list) + i * 64);
    u32 *t = (u32 *)(uintptr_t)(W(list) + n * 64);
    for (int k = 4; k < 13; k++) t[k] = q[k];
    f32 *d = (f32 *)t; s = (const f32 *)q;
    const f32 x = (0.0f + s[0]) + -c * up0[0], y = (0.0f + s[1]) + -c * up0[1], z = (0.0f + s[2]) + -c * up0[2], w = (0.0f + s[3]) + -c * up0[3];
    const f32 l = y * y + x * x + z * z, k = l == 0.0f ? 0.0f : 1.0f / ee_root(l);
    d[0] = x * k; d[1] = y * k; d[2] = z * k; d[3] = w * k;
    return 1;
}
