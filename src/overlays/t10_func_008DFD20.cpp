/* t10: ENM_NIGH 0x008DFD20, 208 bytes. Count a timer at +0xBA4 down by dt/60; when it expires, run a vector helper on a target position and rearm the timer with a random 0.3..0.6 value, halved when +0x514 exceeds 1.2; roles TENTATIVE. */
#include "common.h"
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" CVector_ENM_NIGH func_008DFEF0(u8* o);
extern "C" CVector_ENM_NIGH func_008D0250(void* a, void* b);
extern "C" s32 func_00680488();
extern "C" void func_008DFD20(u8* o, f32 dt) {
    *(f32*)(o + 0xBA4) = *(f32*)(o + 0xBA4) - dt / 60.0f;
    if (*(f32*)(o + 0xBA4) <= 0.0f) {
        {
            CVector_ENM_NIGH t = func_008DFEF0(o);
            func_008D0250(o + 0xB00, &t);
        }
        *(f32*)(o + 0xBA4) = 0.3f + 0.3f * ((1.0f / 2147483648.0f) * (f32)func_00680488());
        if (!(*(f32*)(o + 0x514) <= 1.2f)) {
            *(f32*)(o + 0xBA4) *= 0.5f;
        }
    }
}
