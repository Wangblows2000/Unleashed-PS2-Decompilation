#include "common.h"
extern "C" u8 D_00871D98;
extern "C" s32 func_003CA840(char* p) {
    f32 d = *(f32*)(p + 0xD38) - *(f32*)(p + 0xD3C);
    if (D_00871D98) {
        if (d < 0.0f) return 0;
    } else if (!(d < 0.0f)) return 0;
    return 1;
}
