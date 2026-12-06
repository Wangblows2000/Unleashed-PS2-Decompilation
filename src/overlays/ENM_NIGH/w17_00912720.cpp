/* w17: ENM_NIGH 0x00912720, 136 bytes. Build a vector from a global and the member at +0x1138, apply it through a call, copy the member to +0x548, then chain two vector helpers into a discarded result at +0x1070; roles TENTATIVE. */
#include "common.h"
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    virtual ~CVector_ENM_NIGH() {}
};
struct W17Q { f32 a, b, c, d; };
struct W17M { f32 m[16]; };
extern "C" u8 D_00880F90[];
extern "C" u8 D_00880F30[];
extern "C" W17Q func_001F8AC0(void* g, s32 i);
extern "C" void func_00278BB0(u8* o, const W17Q& q);
extern "C" W17M func_001F8A30(void* a);
extern "C" CVector_ENM_NIGH func_008D0240(const W17M& a, void* g);
extern "C" CVector_ENM_NIGH func_008D0250(void* a, const CVector_ENM_NIGH& b);
extern "C" void func_00912720(u8* self) {
    const W17Q& q = func_001F8AC0(D_00880F90, *(s32*)(self + 0x1138));
    func_00278BB0(self, q);
    *(s32*)(self + 0x548) = *(s32*)(self + 0x1138);
    const W17M& r = func_001F8A30(self + 0x530);
    func_008D0250(self + 0x1070, func_008D0240(r, D_00880F30));
}
