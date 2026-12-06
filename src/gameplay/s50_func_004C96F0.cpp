#include "common.h"
extern "C" void func_001F92F0(void* o, void* t);
extern "C" void Vec3_Normalize(void* o);
extern "C" void func_001F94D0(void* o, f32 f);
extern "C" void func_001F92E0(void* o, void* t);
extern "C" u8 D_00898630[];
extern "C" f32 D_0087391C;
extern "C" void func_004C96F0(void* unused, u8* o) {
    func_001F92F0(o, D_00898630);
    f32 sv = *(f32*)(o + 4);
    *(s32*)(o + 4) = 0;
    Vec3_Normalize(o);
    func_001F94D0(o, D_0087391C);
    *(f32*)(o + 4) = sv;
    func_001F92E0(o, D_00898630);
}
