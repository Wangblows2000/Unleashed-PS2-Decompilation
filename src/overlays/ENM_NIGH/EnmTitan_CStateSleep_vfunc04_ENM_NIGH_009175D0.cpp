/* w17: ENM_NIGH 0x009175D0, 140 bytes. Zero a field, clamp-or-random scale of a second field; roles TENTATIVE. */
#include "common.h"
extern "C" u8* func_00164070();
extern "C" void func_0023B0D0(u8* p, s32 a);
extern "C" u8* func_002EEFB0();
extern "C" s32 func_00680488();
extern "C" void EnmTitan_CStateSleep_vfunc04_ENM_NIGH(u8* self) {
    u8* o = func_00164070();
    *(f32*)(self + 0x60) = 0.0f;
    func_0023B0D0(o, 0);
    f32 v = *(f32*)(o + 0xA00);
    if (v < 0.0f) {
        u8* r = func_002EEFB0();
        f32 k = 4.656613e-10f * (f32)func_00680488();
        *(f32*)(self + 0x64) = *(f32*)(r + 0x40) * k;
    } else {
        *(f32*)(self + 0x64) = v;
    }
}
