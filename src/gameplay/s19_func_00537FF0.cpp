#include "common.h"
extern "C" void func_00537B60(char*, s32*);
extern "C" void func_00537FF0(char* p, u32 a, u32 b) {
    char* q = p + (*(u16*)(p + 4) << 6);
    s32 v = *(s32*)(q + 0x2C);
    *(s32*)(q + 0x30) = v;
    *(s32*)(p + 0x10) = 1;
    *(s32*)(q + 0x44) = 1;
    s32* w = (s32*)(((u32)v & 0x0FFFFFFF) | 0x30000000);
    w[0] = (a & 0xFFFF) | 0x07000000;
    w[1] = (b << 31) | 0x10000000;
    w[2] = 0;
    w[3] = 0;
    func_00537B60(p, w + 4);
}
