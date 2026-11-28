#include "common.h"
extern void* D_008730C4;
extern "C" s32 func_003EC6A0() {
    if (D_008730C4 == 0) return 0;
    s32 v = *(s8*)((u8*)D_008730C4 + 0x39A);
    return v > 0;
}
