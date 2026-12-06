/* w17: ENM_NIGH 0x0090D2D0, 204 bytes. Zero two fields, set a random-valued field 1 + 5 * (rand * 2^-31), pick a mode 1 or 2 from a helper test, then a discarded vector helper and a state call; roles TENTATIVE. */
#include "common.h"
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" f32 D_00870468;
extern "C" u8 D_007C2DD0[];
extern "C" u8* func_00164070();
extern "C" s32 func_00680488();
extern "C" s32 func_00909E90(u8* o);
extern "C" CVector_ENM_NIGH func_008D0250(void* a, void* b);
extern "C" void func_00909EB0(u8* o, s32 a, s32 b, s32 c, f32 f);
extern "C" void EnmBigMother_CStateIdle_vfunc04_ENM_NIGH(u8* self) {
    u8* o = func_00164070();
    *(f32*)(self + 0x64) = 0.0f;
    *(f32*)(self + 0x5C) = 0.0f;
    f32 k = 4.656613e-10f * (f32)func_00680488();
    *(f32*)(self + 0x60) = 1.0f + 5.0f * k;
    if (func_00909E90(o) != 0) {
        *(s32*)(self + 0x64) = 1;
    } else {
        *(s32*)(self + 0x64) = 2;
    }
    func_008D0250(o + 0xD00, D_007C2DD0);
    func_00909EB0(o, 0xB, 1, 0, D_00870468);
}
