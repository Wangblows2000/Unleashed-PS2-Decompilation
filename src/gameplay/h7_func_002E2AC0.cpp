#include "common.h"
extern "C" s32 func_000FE040(u32 a0, u32 a1);
extern "C" s32 func_002E2AC0(u32* a0, u8* a1) {
    u32 x = (*(u32*)a1 & 1) ? *(u32*)(a1 + 8) : (u32)(a1 + 1);
    u32* v = (u32*)*a0;
    u32 b = *(u32*)((u8*)v + 0x14);
    b = (b != 0) ? b : v[1];
    return func_000FE040(b, x);
}
