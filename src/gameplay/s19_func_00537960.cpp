#include "common.h"
struct Bf { unsigned x:28; unsigned y:4; };
extern "C" u32 func_00537960(char* p, s32 a) {
    char* q = p + (*(u16*)(p + 4) << 6);
    s32 v = *(s32*)(q + 0x2C);
    *(s32*)(q + 0x30) = v;
    *(s32*)(p + 0x10) = a;
    *(s32*)(q + 0x44) = 1;
    return ((u32)v & 0x0FFFFFFF) | 0x30000000;
}
