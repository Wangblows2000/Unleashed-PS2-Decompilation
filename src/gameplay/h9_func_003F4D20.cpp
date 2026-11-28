#include "common.h"
extern "C" s32 func_003F4D20(u8* a0) {
    s32 v = *(s32*)(a0 + 0x94);
    if (v == 0) return 0;
    return (v ^ 6) != 0;
}
