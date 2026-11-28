#include "common.h"
extern "C" void func_005484A0(void* a, s32 b);
extern "C" u8* func_00213880(u8* a) {
    u32 n = (u32)*(s32*)(a + 8) & 0x3FFFFFFF;
    if ((u32)*(s32*)(a + 4) == n) {
        func_005484A0(a, 0x30);
    }
    s32 i = *(s32*)(a + 4);
    *(s32*)(a + 4) = i + 1;
    return *(u8**)a + i * 48;
}
