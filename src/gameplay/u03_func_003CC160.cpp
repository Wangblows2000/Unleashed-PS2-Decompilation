#include "common.h"
extern "C" u8 D_00871E14;
extern "C" s32 func_003CC160(char* p) {
    f32 d = *(f32*)(p + 0x12C4) - *(f32*)(p + 0x12C8);
    if (D_00871E14) {
        if (d < 0.0f) return 0;
    } else if (!(d < 0.0f)) return 0;
    return 1;
}
