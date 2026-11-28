#include "common.h"
extern "C" s32 func_002C0660(u8* a0, s32 a1) {
    if (a1 < 0) {
        return -1;
    }
    if (a1 < 0x1A) {
        return (s32)*(s8*)(a0 + a1);
    }
    if (a1 < 0x21) {
        return *(s32*)((u8*)(a1 << 2) + (s32)a0 - 0x50);
    }
    return -1;
}
