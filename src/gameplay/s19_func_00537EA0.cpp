#include "common.h"
extern "C" void func_00537B60(char*, s32*);
extern "C" void func_00537EA0(char* p) {
    char* q = p + (*(u16*)(p + 4) << 6);
    s32 v = *(s32*)(q + 0x2C);
    *(s32*)(q + 0x30) = v;
    *(s32*)(p + 0x10) = 9;
    *(s32*)(q + 0x44) = 1;
    s32* w = (s32*)(((u32)v & 0x0FFFFFFF) | 0x30000000);
    w[0] = 0x03000000;
    w[1] = 0x02000200;
    w[2] = 0x14000000;
    w[3] = 0;
    func_00537B60(p, w + 4);
}
