#include "common.h"
extern "C" void func_006584E0(int a);
extern "C" void sceGsSyncPath(int a, int b);
extern "C" s32 func_00538E40(u32 v) {
    if (v == 0) return -1;
    if (*(volatile u32*)0x1000A000 & 0x100) return -2;
    func_006584E0(0);
    *(volatile u32*)0x1000A020 = 0;
    *(volatile u32*)0x1000A030 = v;
    asm("sync");
    *(volatile u32*)0x1000A000 = 0x105;
    sceGsSyncPath(0, 0);
    return 0;
}
