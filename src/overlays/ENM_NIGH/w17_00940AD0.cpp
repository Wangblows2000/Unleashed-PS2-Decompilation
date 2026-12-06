/* w17: ENM_NIGH 0x00940AD0, 224 bytes. When the flag at +0xB40 is set: run two owner helpers, copy the matrix at +0x4D0, scale it with a helper, pass it to a placement helper, call a callback on +0xC8C, and finally query the member at +0xC74 with a vector built from owner members, a helper float and a member float; roles TENTATIVE. */
#include "common.h"
extern "C" void func_001FA490(void* d, const void* s);
struct W17M {
    f32 m[16];
    W17M() {}
    W17M(const W17M& o) { func_001FA490(this, &o); }
    W17M& operator=(const W17M& o) { func_001FA490(this, &o); return *this; }
};
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    CVector_ENM_NIGH(f32 a, f32 b, f32 c) { x = a; y = b; z = c; }
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" f32 D_00870738;
extern "C" void func_00388EE0(void* p);
extern "C" void func_000D9530(void* p);
extern "C" void func_001FA0D0(W17M* m, f32 a, f32 b, f32 c);
extern "C" void func_000D98A0(W17M* m, void* a, void* b, u32 c, s32 d, s32 e);
extern "C" void func_002F39F0(void* p);
extern "C" CVector_ENM_NIGH func_008D1D10(void* a, const CVector_ENM_NIGH& b);
extern "C" f32 func_00278A40(u8* o);
extern "C" void func_0041BD50(void* a, const CVector_ENM_NIGH& v, f32 f, f32 g);
extern "C" void func_00940AD0(u8* self) {
    if (*(s32*)(self + 0xB40) != 0) {
        func_00388EE0(self + 0xAE4);
        func_000D9530(self + 0x4B0);
        W17M m = *(W17M*)(self + 0x4D0);
        func_001FA0D0(&m, 0.0f, D_00870738, 0.0f);
        func_000D98A0(&m, *(void**)(self + 0x598), *(void**)(self + 0x594), 0x80000000u, 0, 1);
        func_002F39F0(*(void**)(self + 0xC8C));
        func_0041BD50(self + 0xC74,
                      func_008D1D10(self + 0x520, CVector_ENM_NIGH(0.0f, 2.0f * *(f32*)(self + 0x9F8), 0.0f)),
                      func_00278A40(self), *(f32*)(self + 0x9C4));
    }
}
