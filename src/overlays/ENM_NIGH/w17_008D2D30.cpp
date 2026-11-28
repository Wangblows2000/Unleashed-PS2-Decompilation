/* w17: ENM_NIGH 0x008D2D30, 148 bytes. Double a step limit when a helper reports a positive value and the member at +0x9E8 is zero, then return the wrapped 16-bit difference of two values clamped to plus or minus that step; roles TENTATIVE. */
#include "common.h"
extern "C" s32 func_002F8AF0();
extern "C" s32 func_008D2D30(u8* o, s32 cur, s32 tgt, s32 step) {
    if (*(s32*)(o + 0x9E8) == 0) {
        if (func_002F8AF0() > 0) step += step;
    }
    s32 d = (u16)(tgt - cur);
    if (d & 0x8000) {
        d -= 0x8000;
        d -= 0x8000;
        if (d < -step) d = -step;
    } else {
        if (d > step) d = step;
    }
    return d;
}
