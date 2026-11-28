#include "common.h"
extern "C" s32 func_003D9AC0(u8* a0, s32 a1) {
    if (*(u8*)(a0 + 0x10) == a1) return 1;
    if (a1 != 0) {
        *(s32*)(a0 + 0x14) = 0;
        *(u8*)(a0 + 0x12) = 1;
    }
    *(u8*)(a0 + 0x10) = (u8)a1;
    return 1;
}
