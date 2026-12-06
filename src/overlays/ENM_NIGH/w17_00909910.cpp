/* w17: ENM_NIGH 0x00909910, 188 bytes. Count a timer at +0xD68 down by arg / 60; on expiry test a vector copy of a member against a helper and optionally call a state helper, then reload the timer with 2.0; roles TENTATIVE. */
#include "common.h"
extern "C" void func_001F9760(void* v, void* src);
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    CVector_ENM_NIGH(void* src) { func_001F9760(this, src); }
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" f32 D_00870468;
extern "C" s32 func_00405E90(const CVector_ENM_NIGH& v, f32 f);
extern "C" s32 func_00278A50(u8* self);
extern "C" void func_00909EB0(u8* self, s32 a, s32 b, s32 c, f32 f);
extern "C" void func_00909910(u8* self, f32 dt) {
    f32 t = *(f32*)(self + 0xD68) - dt / 60.0f;
    *(f32*)(self + 0xD68) = t;
    if (t <= 0.0f) {
        if (func_00405E90(CVector_ENM_NIGH(self + 0x520), -10.0f)) {
            if (*(s32*)(self + 0xD90) == 0) {
                if (func_00278A50(self) != 0) {
                    func_00909EB0(self, 0xD, 1, 0, D_00870468);
                }
            }
        }
        *(f32*)(self + 0xD68) = 2.0f;
    }
}
