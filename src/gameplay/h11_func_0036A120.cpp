#include "common.h"
extern "C" u32 D_007EB900[8];
extern "C" u16 func_0036A120(void) {
    u16 sum = 0;
    for (s32 i = 0; i < 8; i++) {
        sum += (u16)D_007EB900[i];
    }
    return sum;
}
