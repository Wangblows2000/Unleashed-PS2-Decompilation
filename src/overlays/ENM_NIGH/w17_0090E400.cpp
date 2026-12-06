/* w17: ENM_NIGH 0x0090E400, 260 bytes. Run a discarded vector helper, scale the vector at +0xD00, clamp its second component to -1..1, pick one of two states by the sign of a dot-like helper, clear a flag and call three more helpers; roles TENTATIVE. */
#include "common.h"
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" u8* func_00164070();
extern "C" CVector_ENM_NIGH func_008D0250(void* a, void* b);
extern "C" void func_001F94D0(void* v, f32 f);
extern "C" f32 func_001F96E0(void* a, void* b);
extern "C" void func_00909EB0(u8* o, s32 a, s32 b, s32 c, f32 f);
extern "C" void func_003BFAC0(void* p);
extern "C" void func_0090A1C0(u8* o, s32 a);
extern "C" void EnmBigMother_CStateDamage_vfunc04_ENM_NIGH() {
    u8* o = func_00164070();
    func_008D0250(o + 0xD00, o + 0xD30);
    func_001F94D0(o + 0xD00, 0.5f);
    f32 y = *(f32*)(o + 0xD04);
    if (y > 1.0f) {
        *(f32*)(o + 0xD04) = 1.0f;
    } else if (y < -1.0f) {
        *(f32*)(o + 0xD04) = -1.0f;
    }
    if (func_001F96E0(o + 0xD30, o + 0xCF0) > 0.0f) {
        func_00909EB0(o, 0x11, 0, 0, 1.0f);
    } else {
        func_00909EB0(o, 0x12, 0, 0, 1.0f);
    }
    *(s32*)(o + 0xD90) = 0;
    func_003BFAC0(*(void**)(o + 0xC60));
    func_0090A1C0(o, 0x33CAE);
}
