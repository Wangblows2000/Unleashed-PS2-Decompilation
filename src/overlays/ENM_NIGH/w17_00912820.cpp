/* w17: ENM_NIGH 0x00912820, 296 bytes. Count a timer at +0x1124 down by arg / 60; on expiry test a vector copy of a member against a helper and optionally call a state helper, evaluate a discarded vector helper pair, call a helper and reload the timer with 0.5 + sdata * (rand * 2^-31); roles TENTATIVE. */
#include "common.h"
extern "C" void func_001F9760(void* v, void* src);
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    CVector_ENM_NIGH(void* src) { func_001F9760(this, src); }
    CVector_ENM_NIGH() {}
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" f32 D_00870468;
extern "C" f32 D_008705D8;
extern "C" s32 func_00405E90(const CVector_ENM_NIGH& v, f32 f);
extern "C" s32 func_00278A50(u8* self);
extern "C" void func_00913110(u8* self, s32 a, s32 b, s32 c, f32 f);
extern "C" CVector_ENM_NIGH func_00912800(u8* self);
extern "C" CVector_ENM_NIGH func_008D0250(void* a, const CVector_ENM_NIGH& b);
extern "C" void func_00912F10(u8* self);
extern "C" s32 func_00680488();
extern "C" void func_00912820(u8* self, f32 dt) {
    f32 t = *(f32*)(self + 0x1124) - dt / 60.0f;
    *(f32*)(self + 0x1124) = t;
    if (t <= 0.0f) {
        if (func_00405E90(CVector_ENM_NIGH(self + 0x520), -10.0f)) {
            if (*(s32*)(self + 0x1154) == 0) {
                if (func_00278A50(self) != 0) {
                    func_00913110(self, 0xE, 1, 0, D_00870468);
                }
            }
        }
        func_008D0250(self + 0x1080, func_00912800(self));
        func_00912F10(self);
        f32 k = 4.656613e-10f * (f32)func_00680488();
        *(f32*)(self + 0x1124) = 0.5f + D_008705D8 * k;
    }
}
