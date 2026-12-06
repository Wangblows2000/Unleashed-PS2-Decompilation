/* w17: ENM_NIGH 0x0094CD10, 128 bytes. Reset fields, copy a threshold value or scale a field by rand * 2^-31; roles TENTATIVE. */
#include "common.h"
extern "C" u8* func_00164070();
extern "C" u8* func_002EF640();
extern "C" s32 func_00680488();
extern "C" void EnmFireMaster_CStateSleep_vfunc04_ENM_NIGH(u8* self) {
    u8* o = func_00164070();
    *(f32*)(o + 0xDAC) = 0.0f;
    *(f32*)(self + 0x60) = 0.0f;
    *(f32*)(self + 0x5C) = 0.0f;
    f32 v = *(f32*)(o + 0x9F4);
    if (v < 0.0f) {
        u8* r = func_002EF640();
        f32 k = 4.656613e-10f * (f32)func_00680488();
        *(f32*)(self + 0x64) = *(f32*)(r + 0x28) * k;
    } else {
        *(f32*)(self + 0x64) = v;
    }
}
