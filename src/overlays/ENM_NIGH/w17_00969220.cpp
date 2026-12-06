/* w17: ENM_NIGH 0x00969220, 180 bytes. Count a timer at +0xAC0 down by arg / 60; on expiry evaluate a discarded vector helper pair and reload the timer with 0.5 + sdata * (rand * 2^-31); roles TENTATIVE. */
#include "common.h"
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" f32 D_008705D0;
extern "C" CVector_ENM_NIGH func_009691D0(u8* self, s32 a);
extern "C" CVector_ENM_NIGH func_008D0250(void* a, const CVector_ENM_NIGH& b);
extern "C" s32 func_00680488();
extern "C" void func_00969220(u8* self, f32 dt) {
    f32 t = *(f32*)(self + 0xAC0) - dt / 60.0f;
    *(f32*)(self + 0xAC0) = t;
    if (t <= 0.0f) {
        func_008D0250(self + 0xA60, func_009691D0(self, 0));
        f32 k = 4.656613e-10f * (f32)func_00680488();
        *(f32*)(self + 0xAC0) = 0.5f + D_008705D0 * k;
    }
}
