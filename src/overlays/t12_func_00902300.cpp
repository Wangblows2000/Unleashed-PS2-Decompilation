/* t12: ENM_NIGH 0x00902300, 160 bytes. State enter: reset owner flags, pick a random wait of 10..13 at +0x64, clear counters and request mode 2; roles TENTATIVE. */
#include "common.h"

extern "C" u8* func_00164070(void* s);
extern "C" s32 func_00680488();
extern "C" void func_008FBF00(u8* o, s32 mode, s32 b, s32 c, f32 f);
extern "C" void EnmThunderFloat_CStateChase_vfunc04_ENM_NIGH(u8* self) {
    u8* o = func_00164070(self);
    *(s32*)(o + 0xBF4) = 0;
    *(s32*)(o + 0xC8C) = 1;
    *(s32*)(self + 0x5C) = 0;
    f32 k = 4.656613e-10f * (f32)func_00680488();
    *(f32*)(self + 0x64) = 10.0f + 3.0f * k;
    *(f32*)(self + 0x60) = 0.0f;
    *(f32*)(self + 0x6C) = 0.0f;
    func_008FBF00(o, 2, 1, 0, 0.2f);
}
