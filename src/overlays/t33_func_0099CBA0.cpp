#include "common.h"
struct CVector_LANCER;
extern "C" void func_001F94C0(CVector_LANCER*);
struct CVector_LANCER {
    f32 x; f32 y; f32 z;
    CVector_LANCER() { func_001F94C0(this); }
    virtual ~CVector_LANCER() {}
};
struct M { u8 b[0x40]; };
struct S { void* u0; u8 p0[0xC]; M u10; u8 p1[0x98 - 0x50]; void* u98; };
extern s32 D_00872FAC;
extern "C" void func_001FA490(M*, void*);
extern "C" CVector_LANCER func_001F9D00(void*);
extern "C" CVector_LANCER func_001F9CF0(void*);
extern "C" CVector_LANCER func_009865D0(const CVector_LANCER&, f32);
extern "C" CVector_LANCER func_009865E0(const CVector_LANCER&, const CVector_LANCER&);
extern "C" CVector_LANCER func_009865F0(const CVector_LANCER&, const CVector_LANCER&);
extern "C" void func_00201E90(void*, CVector_LANCER*, CVector_LANCER*, const CVector_LANCER&, const CVector_LANCER&, s32);
extern "C" void func_001F9D70(M*, const CVector_LANCER&);
extern "C" void func_0099CBA0(S* s) {
    func_001FA490(&s->u10, s->u0);
    CVector_LANCER pos = func_001F9D00(s->u0);
    CVector_LANCER dir = func_001F9CF0(s->u0);
    CVector_LANCER a = func_009865F0(pos, func_009865D0(dir, 10.0f));
    CVector_LANCER b = func_009865E0(a, func_009865D0(dir, 20.0f));
    CVector_LANCER hit;
    CVector_LANCER nrm;
    func_00201E90(s->u98, &hit, &nrm, a, b, D_00872FAC);
    CVector_LANCER p = func_009865F0(hit, func_009865D0(nrm, 2.2f));
    func_001F9D70(&s->u10, p);
}
