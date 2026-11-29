#include "common.h"
extern "C" f32 D_00816C10[];
extern "C" f32 D_00768BB0[];
extern "C" f32 func_00518920(s32 a) {
    s32 frac = a & 0xF;
    s32 i = (a >> 4) & 0x3FF;
    u32 q = (u32)(a & 0xC000) >> 14;
    f32* p;
    f32 v0, v1;
    if (!(q & 1)) {
        p = &D_00816C10[i];
        v0 = *p++;
    } else {
        p = &D_00816C10[0x400 - i];
        v0 = *p--;
    }
    v1 = *p;
    if (frac) v0 = v0 + D_00768BB0[frac] * (v1 - v0);
    if (q & 2) v0 = -v0;
    return v0;
}
