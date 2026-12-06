/* w17: ENM_NIGH 0x008D4AA0, 216 bytes. Unless the mode at +0x9E8 is 1, build two vector results from owner members with constant offsets and pass them with a global and the float argument to a query helper on the member at +0xCE0; returns 1 when the query succeeds, else 0 (1 immediately in mode 1); roles TENTATIVE. */
#include "common.h"
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    CVector_ENM_NIGH(f32 a, f32 b, f32 c) { x = a; y = b; z = c; }
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" f32 D_00870530;
extern "C" f32 D_008702E8;
extern "C" s32 D_00872FB0;
extern "C" CVector_ENM_NIGH func_008D1D10(void* a, const CVector_ENM_NIGH& b);
extern "C" s32 func_00361100(u8* m, const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b, s32 g, f32 f);
extern "C" s32 func_008D4AA0(u8* self, f32 dt) {
    if (*(s32*)(self + 0x9E8) == 1) return 1;
    if (func_00361100(self + 0xCE0,
                      func_008D1D10(self + 0x520, CVector_ENM_NIGH(0.0f, D_00870530, 0.0f)),
                      func_008D1D10(self + 0xD00, CVector_ENM_NIGH(0.0f, D_008702E8, 0.0f)),
                      D_00872FB0, dt)) return 1;
    return 0;
}
