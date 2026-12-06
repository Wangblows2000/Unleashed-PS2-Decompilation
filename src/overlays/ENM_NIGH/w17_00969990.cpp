/* w17: ENM_NIGH 0x00969990, 256 bytes. Turn the heading at +0xA48 toward the direction given by a vector, limited to a step per call (16-bit wrapped difference clamped to the step), then build a vector from a global and the new heading, apply it, and run a vector helper chain over the member at +0x530 into the member at +0xA50; roles TENTATIVE. */
#include "common.h"
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    virtual ~CVector_ENM_NIGH() {}
};
struct W17Q { f32 a, b, c, d; };
struct W17M { f32 m[16]; };
extern "C" f32 D_0087068C;
extern "C" u8 D_00880F90[];
extern "C" u8 D_00880F30[];
extern "C" f32 func_0067B4B8(f32 a, f32 b);
extern "C" W17Q func_001F8AC0(void* g, s32 i);
extern "C" void func_00278BB0(u8* o, const W17Q& q);
extern "C" W17M func_001F8A30(void* a);
extern "C" CVector_ENM_NIGH func_008D0240(const W17M& a, void* g);
extern "C" CVector_ENM_NIGH func_008D0250(void* a, const CVector_ENM_NIGH& b);
extern "C" void func_00969990(u8* self, f32* v, s32 step) {
    f32 r = func_0067B4B8(-v[2], v[0]);
    s32 diff = (s32)(D_0087068C * r) + 0x4000 - *(s32*)(self + 0xA48);
    s32 d = (u16)diff;
    if (d & 0x8000) {
        d -= 0x8000;
        d -= 0x8000;
        if (d < -step) d = -step;
    } else {
        if (d > step) d = step;
    }
    *(s32*)(self + 0xA48) = *(s32*)(self + 0xA48) + d;
    const W17Q& q = func_001F8AC0(D_00880F90, *(s32*)(self + 0xA48));
    func_00278BB0(self, q);
    const W17M& m = func_001F8A30(self + 0x530);
    func_008D0250(self + 0xA50, func_008D0240(m, D_00880F30));
}
