#include "common.h"
struct CVector_LANCER;
extern "C" void func_001F9760(CVector_LANCER*, const CVector_LANCER*);
struct CVector_LANCER {
    f32 x; f32 y; f32 z;
    CVector_LANCER(const CVector_LANCER& o) { func_001F9760(this, &o); }
    virtual ~CVector_LANCER() {}
};
struct M { u8 b[0x40]; };
struct H { u8 p0[0xD0]; CVector_LANCER uD0; u8 p1[0x120 - 0xE0]; M u120; };
struct S { void* u0; u8 p0[0xC]; u8 u10[0x70]; u8 u80[0x10]; s32 u90; u8 u94[4]; };
extern H* D_00872F48;
extern "C" void func_001FA490(M*, const M*);
extern "C" CVector_LANCER func_001F9D00(void*);
extern "C" CVector_LANCER func_001F9CF0(void*);
extern "C" CVector_LANCER func_009865D0(const CVector_LANCER&, f32);
extern "C" CVector_LANCER func_009865E0(const CVector_LANCER&, const CVector_LANCER&);
extern "C" CVector_LANCER func_009865F0(const CVector_LANCER&, const CVector_LANCER&);
extern "C" void func_001F92F0(CVector_LANCER*, const CVector_LANCER&);
extern "C" s32 func_00680488(void);
extern "C" double func_00689008(s32);
extern "C" double func_00688D68(double, double);
extern "C" f32 func_00689188(double);
extern "C" void func_0099CBA0(S*);
extern "C" void* func_000D6BD0(u32);
class CC_0099B660 {
public:
    char pad[0x2A0];
    static void* operator new(u32 n) { return func_000D6BD0(n); }
    CC_0099B660(const CVector_LANCER& p, void* a, s32 b, void* c, s32 d, void* e);
};
extern "C" void func_0099CA20(S* s, s32 k) {
    M m;
    func_001FA490(&m, &D_00872F48->u120);
    CVector_LANCER dir = func_001F9CF0(&m);
    CVector_LANCER a(D_00872F48->uD0);
    CVector_LANCER b = func_001F9D00(s->u0);
    a.y = b.y;
    double d;
    if (k != 0) d = 1.2000000476837158;
    else d = func_00688D68(func_00689008(func_00680488() % 30), 10.0);
    CVector_LANCER c = func_009865F0(a, func_009865D0(func_009865E0(b, a), func_00689188(d)));
    func_001F92F0(&c, func_001F9D00(s->u0));
    c.y = *(f32*)((u8*)s + 0x68);
    func_0099CBA0(s);
    new CC_0099B660(c, s->u10, s->u90, s->u94, k, s->u80);
}
