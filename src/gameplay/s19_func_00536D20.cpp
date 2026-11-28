#include "common.h"
extern "C" void func_00536D20(u64* p, f32 f) {
    p[0] = ((u64)0x1000C000 << 32) | 0x8001;
    p[1] = 4;
    ((f32*)p)[4] = f; ((f32*)p)[5] = f; ((f32*)p)[6] = f;
    ((s32*)p)[7] = 0;
}
