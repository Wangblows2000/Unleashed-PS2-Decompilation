#include "common.h"
extern "C" s32 func_001099E0(void* a, s32 b);
extern "C" s32 func_004D19C0(void* a, u8* b) {
    if (func_001099E0(a, 1) != 0) {
        *(s32*)(*(u8**)(b + 0x10)) = 0;
    } else {
        *(s32*)(*(u8**)(b + 0x10)) = 1;
    }
    return 1;
}
