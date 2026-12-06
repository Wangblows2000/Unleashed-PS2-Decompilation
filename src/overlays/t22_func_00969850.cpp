#include "common.h"
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    virtual ~CVector_ENM_NIGH() {}
};
struct Q4 { f32 a, b, c, d; };
struct M16 { f32 m[16]; };
struct S {
    char pad0[0x520]; CVector_ENM_NIGH v520;
    char pad1[0xA48 - 0x530]; s32 fA48;
    char pad2[4]; f32 fA50; f32 fA54; f32 fA58;
    char pad3[0xA70 - 0xA5C]; f32 fA70; f32 fA74; f32 fA78;
};
extern "C" {
extern u8 D_00880F90[];
extern u8 D_00880F30[];
void func_00278BB0(S* s, const Q4& q);
f32 func_0067B4B8(f32 a, f32 b);
}
extern "C" Q4 func_001F8AC0(void* g, s32 i);
extern "C" M16 func_001F8A30(void* a);
extern "C" CVector_ENM_NIGH func_008D0240(const M16& a, void* g);
extern "C" CVector_ENM_NIGH func_008D0250(void* a, const CVector_ENM_NIGH& b);
extern "C" CVector_ENM_NIGH func_008D2A00(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
extern "C" void func_00969850(S* self, const CVector_ENM_NIGH* p, s32 lim, f32 k) {
    CVector_ENM_NIGH d = func_008D2A00(*p, self->v520);
    s32 x = ((s32)(10430.378f * func_0067B4B8(-d.z, d.x)) + 0x4000 - self->fA48) & 0xFFFF;
    if (x & 0x8000) {
        x -= 0x8000;
        x -= 0x8000;
        if (x < -lim) x = -lim;
    } else {
        if (lim < x) x = lim;
    }
    self->fA48 = self->fA48 + x;
    func_00278BB0(self, func_001F8AC0(D_00880F90, self->fA48));
    func_008D0250(&self->fA50, func_008D0240(func_001F8A30((char*)self + 0x530), D_00880F30));
    self->fA70 = self->fA50 * k;
    self->fA78 = self->fA58 * k;
}
