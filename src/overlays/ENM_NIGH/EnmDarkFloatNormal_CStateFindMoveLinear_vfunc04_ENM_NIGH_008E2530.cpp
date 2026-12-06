/* w17: ENM_NIGH 0x008E2530, 168 bytes. Fill the vector member at +0x60 from the owner (a discarded vector helper, a float from the owner, a copy of the owner vector at +0x520), run another discarded helper into the owner at +0xB70, copy one float, then call two owner state helpers; roles TENTATIVE. */
#include "common.h"
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" u8* func_00164070();
extern "C" CVector_ENM_NIGH func_008D0250(void* a, void* b);
extern "C" void func_001F94D0(void* v, f32 f);
extern "C" void func_001F92E0(void* v, void* src);
extern "C" void func_00905D20(u8* o, s32 a, s32 b, s32 c);
extern "C" void func_0023B0D0(u8* o, s32 a);
extern "C" void EnmDarkFloatNormal_CStateFindMoveLinear_vfunc04_ENM_NIGH(u8* self) {
    u8* o = func_00164070();
    func_008D0250(self + 0x60, o + 0xAF0);
    func_001F94D0(self + 0x60, *(f32*)(o + 0x9F4));
    func_001F92E0(self + 0x60, o + 0x520);
    func_008D0250(o + 0xB70, self + 0x60);
    *(f32*)(o + 0xB74) = *(f32*)(o + 0x524);
    func_00905D20(o, 6, 1, 0);
    func_0023B0D0(o, 0);
}
