/* w17: ENM_NIGH 0x0096D450, 220 bytes. Zero a field, copy a threshold value or a random-scaled float from one of two tables selected by a flag, then call an owner helper; roles TENTATIVE. */
#include "common.h"
extern "C" u8* func_00164070();
extern "C" u8* func_002EE740();
extern "C" u8* func_002EE8F0();
extern "C" s32 func_00680488();
extern "C" void func_00279180(u8* p);
extern "C" void EnmSpooky_CStateSleep_vfunc04_ENM_NIGH(u8* self) {
    u8* o = func_00164070();
    *(f32*)(self + 0x60) = 0.0f;
    f32 v = *(f32*)(o + 0x9F8);
    if (v < 0.0f) {
        if (*(s32*)(o + 0x9E8) == 0) {
            u8* r = func_002EE740();
            f32 k = 4.656613e-10f * (f32)func_00680488();
            *(f32*)(self + 0x64) = *(f32*)(r + 0x40) * k;
        } else {
            u8* r = func_002EE8F0();
            f32 k = 4.656613e-10f * (f32)func_00680488();
            *(f32*)(self + 0x64) = *(f32*)(r + 0x40) * k;
        }
    } else {
        *(f32*)(self + 0x64) = v;
    }
    func_00279180(o);
}
