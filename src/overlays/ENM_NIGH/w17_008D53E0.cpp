/* w17: ENM_NIGH 0x008D53E0, 164 bytes. Lazily builds a static vector (0, 0.5, 0.5) registered for destruction, combines the argument vector with it into a discarded temporary and applies the result; roles TENTATIVE. */
#include "common.h"
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    virtual ~CVector_ENM_NIGH() {}
};
struct W17StaticVec { f32 x; f32 y; f32 z; void* vptr; };
extern "C" W17StaticVec D_009832C0;
extern "C" u8 D_009832A8[];
extern "C" u8 D_00866548[];
extern "C" s8 D_00874148;
extern "C" void func_00539F80(void* obj, void* dtor, void* chain);
extern "C" void CVector_vfunc00_ENM_NIGH(void* p, s32 f);
extern "C" CVector_ENM_NIGH func_008D0240(void* a, void* b);
extern "C" void func_001F9D70(void* a, const CVector_ENM_NIGH& b);
extern "C" void func_008D53E0(void* unused, u8* vec) {
    if (!D_00874148) {
        D_009832C0.vptr = D_00866548;
        D_009832C0.x = 0.0f;
        D_009832C0.y = 0.5f;
        D_009832C0.z = 0.5f;
        func_00539F80(&D_009832C0, (void*)CVector_vfunc00_ENM_NIGH, D_009832A8);
        D_00874148 = 1;
    }
    func_001F9D70(vec, func_008D0240(vec, &D_009832C0));
}
