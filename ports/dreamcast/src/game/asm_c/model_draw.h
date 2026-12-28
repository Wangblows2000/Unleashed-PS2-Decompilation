/* What the two ways to draw a model (0xD9CF0 at rest, 0xD9DD0 in motion) share: place times camera, the test against the view, the bones' flags. Model:
 * { shape + 4, motion + 0x10, bones + 0x14, second motion + 0x18, parts + 0x1C }, shape: number of bones + 0x28. */
#pragma once
#include "shared.h"
extern "C" {
#include "../../platform/dc_mat4.h"
}
extern "C" u32 func_005169E0(u32, u32), func_005325B0(u32, u32, u32, u32), func_00532F30(u32, u32, u32, u32, u32),
    func_00532A40(u32, u32, u32, u32, u32), func_0051D960(u32, u32, u32, u32, u32, u32, u32), func_00518E40(u32, u32, u32, u32, u32, u32),
    func_005316A0(u32, u32, u32, u32, u32), func_0052CA90(u32, u32, u32, u32, u32), func_005239A0(u32, u32, u32, u32, u32);
struct alignas(32) mat { f32 m[16]; };
SH_INL bool out_of_view(u32 o, u32 at, mat &m) {   /* else the bones' flags (0x51E430) are cleared */
    const u32 a = (u32)(uintptr_t)&m;
    dc_mat4_x(a, 0x0087C1E0, at);
    if (func_005169E0(W(o + 4), a) == 1) return true;
    volatile u32 *f = (volatile u32 *)(uintptr_t)W(o + 0x14);   /* volatile: no call of memset */
    for (s32 n = (s32)W(W(o + 4) + 0x28); n > 0; n--) *f++ = 0;
    return false;
}
