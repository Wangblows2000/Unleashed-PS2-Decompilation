#include "common.h"
extern "C" void func_005363E0(u64* p, s32 a, s32 b) {
    p[0] = ((u64)0x10000000 << 32) | 0x8001;
    p[1] = 0xE;
    ((s32*)p)[5] = b;
    ((s32*)p)[4] = a;
    p[3] = 0x1B;
}
