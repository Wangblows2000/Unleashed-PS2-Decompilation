/* w17: ENM_NIGH 0x008F5790, 152 bytes. Zero a field, take a threshold value or a random-scaled one, then call; roles TENTATIVE. */
#include "common.h"
extern "C" u8* func_00164070();
extern "C" u8* func_002EE230();
extern "C" s32 func_00680488();
extern "C" void func_0023B0D0(u8* p, s32 a);
extern "C" void EnmKillerBee_CStateSleep_vfunc04_ENM_NIGH(u8* self) {
    u8* o = func_00164070();
    *(f32*)(self + 0x5C) = 0.0f;
    f32 v = *(f32*)(o + 0x9FC);
    if (v < 0.0f) {
        u8* r = func_002EE230();
        f32 k = 4.656613e-10f * (f32)func_00680488();
        *(f32*)(self + 0x60) = *(f32*)(r + 0x3C) * k;
    } else {
        *(f32*)(self + 0x60) = v;
    }
    func_0023B0D0(o, 0);
}
