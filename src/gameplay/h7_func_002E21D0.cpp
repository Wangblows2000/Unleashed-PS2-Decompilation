#include "common.h"
extern "C" s32 func_002E2AA0(u32* a0);
extern "C" s32 func_000FE040(u32 a0, u32 a1);
extern "C" s32 func_002E21D0(u32* a0, u8* a1) {
    u32 s = (*(u32*)a1 & 1) ? *(u32*)(a1 + 8) : (u32)(a1 + 1);
    s32 v = func_002E2AA0(a0);
    return func_000FE040((u32)v, s) > 0;
}
