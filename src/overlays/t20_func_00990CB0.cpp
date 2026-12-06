#include "common.h"
struct CVector_GAIA_2ND {
    f32 x, y, z;
    CVector_GAIA_2ND(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_GAIA_2ND() {}
};
struct M { char b[0x40]; };
struct O { char p0[0x4D0]; char u4D0[0x594 - 0x4D0]; void* u594; };
struct T { char p0[0x5C]; O* o; };
extern "C" const char* D_0099D618[];
extern "C" char D_007C2DE0[];
extern "C" void func_0039CCF0(void*, const char*, M*, void*);
extern "C" void func_001FA490(M*, const void*);
extern "C" void func_001F9D70(M*, CVector_GAIA_2ND*);
extern "C" void func_001F92E0(CVector_GAIA_2ND*, const CVector_GAIA_2ND&);
extern "C" CVector_GAIA_2ND func_001F9D00(const M&);
extern "C" void func_001FA0B0(M*, const CVector_GAIA_2ND&);
extern "C" void Matrix4_Multiply_InPlace(M*, const M&);
extern "C" void func_00990CB0(T* t, M* out, CVector_GAIA_2ND* off) {
    func_0039CCF0(t->o->u594, D_0099D618[0], out, t->o->u4D0);
    CVector_GAIA_2ND v(0.0f, 0.0f, 0.0f);
    M m;
    func_001FA490(&m, t->o->u4D0);
    func_001F9D70(&m, &v);
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 60.0f;
    if (off) func_001F92E0(&v, *off);
    M r;
    func_001FA490(&r, D_007C2DE0);
    func_001FA0B0(&r, func_001F9D00(*out));
    Matrix4_Multiply_InPlace(&r, m);
    func_001FA0B0(&r, v);
    func_001FA490(out, &r);
}
