#include "common.h"
extern "C" void func_001F9760(void*, const void*);
struct CVector_GAIA_2ND {
    f32 x, y, z;
    CVector_GAIA_2ND(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector_GAIA_2ND(const CVector_GAIA_2ND& o) { func_001F9760(this, &o); }
    virtual ~CVector_GAIA_2ND() {}
};
struct M { char b[0x40]; };
#define V8(n) virtual void v##n##a(); virtual void v##n##b(); virtual void v##n##c(); virtual void v##n##d(); \
    virtual void v##n##e(); virtual void v##n##f(); virtual void v##n##g(); virtual void v##n##h();
class UnkVirt_0098A340 {
public:
    char pad[0x1C];
    V8(0) V8(1) V8(2) V8(3)
    virtual f32 v32();
};
class T : public UnkVirt_0098A340 {
public:
    char p1[0x9A0 - 0x20];
    char u9A0[0x40];
    f32 x9E0, y9E4, z9E8;
    char p2[0xA00 - 0x9EC];
    CVector_GAIA_2ND uA00;
};
extern "C" char D_007C2DE0[];
extern "C" void func_001FA490(M*, const void*);
extern "C" void func_001F92F0(CVector_GAIA_2ND*, const CVector_GAIA_2ND&);
extern "C" void Vec3_Normalize(CVector_GAIA_2ND*);
extern "C" void func_001F94D0(CVector_GAIA_2ND*, f32);
extern "C" void func_001FA0B0(M*, const CVector_GAIA_2ND&);
extern "C" M func_001F9E20(const M&);
extern "C" void Matrix4_Multiply_InPlace(M*, const M&);
extern "C" void func_001FA0D0(M*, f32, f32, f32);
extern "C" void func_001FA020(M*, f32);
extern "C" void func_0098A340(T* s, M* out, f32* rot, f32* range) {
    func_001FA490(out, D_007C2DE0);
    CVector_GAIA_2ND a(s->uA00);
    CVector_GAIA_2ND d(s->x9E0, a.y, s->z9E8);
    func_001F92F0(&d, a);
    Vec3_Normalize(&d);
    func_001F94D0(&d, 5.0f);
    func_001FA0B0(out, d);
    M m;
    func_001FA490(&m, s->u9A0);
    Matrix4_Multiply_InPlace(out, func_001F9E20(m));
    func_001FA0D0(out, rot[0], rot[1], 0.0f);
    func_001FA020(out, rot[2]);
    f32 v = s->v32();
    f32 lo = range[0];
    f32 hi = range[1];
    d.x = 0.0f;
    d.y = 0.5f + -8.5f * ((v - lo) / (hi - lo));
    d.z = 0.0f;
    func_001FA0B0(out, d);
}
