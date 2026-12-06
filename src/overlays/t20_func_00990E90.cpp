#include "common.h"
struct CVector_GAIA_2ND {
    f32 x, y, z;
    CVector_GAIA_2ND(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_GAIA_2ND() {}
};
struct M { char b[0x40]; };
extern "C" char D_007C2DE0[];
extern "C" void func_00990CB0(void*, M*, CVector_GAIA_2ND*);
extern "C" CVector_GAIA_2ND func_001F9D00(const M&);
extern "C" void func_0099BFC0(const CVector_GAIA_2ND&);
extern "C" s32 func_00680488();
extern "C" void func_001FA490(M*, const void*);
extern "C" void func_001F9FE0(M*, s32);
extern "C" void func_001F94E0(CVector_GAIA_2ND*, const M&);
extern "C" void func_0099BD40(s32, CVector_GAIA_2ND*);
extern "C" void func_00990E90(void* t) {
    M m;
    func_00990CB0(t, &m, 0);
    CVector_GAIA_2ND p = func_001F9D00(m);
    func_0099BFC0(p);
    CVector_GAIA_2ND d(0.0f, 20.0f + 50.0f * (4.656613e-10f * func_00680488()), 20.0f + 50.0f * (4.656613e-10f * func_00680488()));
    M r;
    func_001FA490(&r, D_007C2DE0);
    func_001F9FE0(&r, (s32)(182.04443359375f * (360.0f * (4.656613e-10f * func_00680488()))));
    func_001F94E0(&d, m);
    func_001F94E0(&d, r);
    func_0099BD40(1, &d);
}
