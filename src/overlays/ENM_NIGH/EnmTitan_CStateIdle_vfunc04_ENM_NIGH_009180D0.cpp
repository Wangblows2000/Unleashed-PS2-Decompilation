/* w17: ENM_NIGH 0x009180D0, 224 bytes. Zero fields, a random-valued field 1 + 5 * (rand * 2^-31), a helper-computed float, then choose between two state calls and a delay word 1 or 200, clearing two owner fields; roles TENTATIVE. */
#include "common.h"
extern "C" f32 D_00870468;
extern "C" u8* func_00164070();
extern "C" s32 func_00680488();
extern "C" f32 func_00913460(u8* o, f32 a, f32 b);
extern "C" s32 func_009130F0(u8* o);
extern "C" void func_00913110(u8* o, s32 a, s32 b, s32 c, f32 f);
extern "C" void EnmTitan_CStateIdle_vfunc04_ENM_NIGH(u8* self) {
    u8* o = func_00164070();
    *(u32*)(self + 0x6C) = 0;
    f32 k = 4.656613e-10f * (f32)func_00680488();
    *(f32*)(self + 0x64) = 1.0f + 5.0f * k;
    *(f32*)(self + 0x60) = func_00913460(o, *(f32*)(o + 0x9F0), *(f32*)(o + 0x9F4));
    *(u32*)(self + 0x5C) = 0;
    if (func_009130F0(o) != 0) {
        func_00913110(o, 8, 1, 0, D_00870468);
        *(s32*)(self + 0x6C) = 1;
    } else {
        func_00913110(o, 0xB, 0, 0, D_00870468);
        *(s32*)(self + 0x6C) = 200;
    }
    *(u32*)(o + 0x1090) = 0;
    *(u32*)(o + 0x1098) = 0;
}
