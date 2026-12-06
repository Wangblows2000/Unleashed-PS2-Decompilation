/* w17: ENM_NIGH 0x00963030, 224 bytes. Zero a field, copy a threshold value or a random-scaled float from one of two tables selected by a flag, then call an owner helper; roles TENTATIVE. */
#include "common.h"
extern "C" u8* func_00164070();
extern "C" u8* func_002EE3E0();
extern "C" u8* func_002EE590();
extern "C" s32 func_00680488();
extern "C" void func_0023B0D0(u8* p, s32 a);
extern "C" void EnmReckLess_CStateSleep_vfunc04_ENM_NIGH(u8* self) {
    u8* o = func_00164070();
    *(f32*)(self + 0x60) = 0.0f;
    f32 v = *(f32*)(o + 0xA08);
    if (v < 0.0f) {
        if (*(s32*)(o + 0x9EC) == 0) {
            u8* r = func_002EE3E0();
            f32 k = 4.656613e-10f * (f32)func_00680488();
            *(f32*)(self + 0x64) = *(f32*)(r + 0x3C) * k;
        } else {
            u8* r = func_002EE590();
            f32 k = 4.656613e-10f * (f32)func_00680488();
            *(f32*)(self + 0x64) = *(f32*)(r + 0x3C) * k;
        }
    } else {
        *(f32*)(self + 0x64) = v;
    }
    func_0023B0D0(o, 0);
}
