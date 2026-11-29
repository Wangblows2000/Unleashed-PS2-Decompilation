#include "common.h"
struct C_0086DC28;
extern "C" void func_001F94C0(C_0086DC28*);
struct C_0086DC28 {
    f32 x; f32 y; f32 z;
    C_0086DC28() { func_001F94C0(this); }
    virtual ~C_0086DC28() {}
};
struct M { u8 b[0x40]; };
struct S { void* u0; u8 p0[0xC]; M u10; u8 p1[0x98 - 0x50]; void* u98; };
extern s32 D_00872FAC;
extern "C" void func_001FA490(M*, void*);
extern "C" C_0086DC28 func_001F9D00(void*);
extern "C" C_0086DC28 func_001F9CF0(void*);
extern "C" C_0086DC28 func_009865D0(const C_0086DC28&, f32);
extern "C" C_0086DC28 func_009865E0(const C_0086DC28&, const C_0086DC28&);
extern "C" C_0086DC28 func_009865F0(const C_0086DC28&, const C_0086DC28&);
extern "C" void func_00201E90(void*, C_0086DC28*, C_0086DC28*, const C_0086DC28&, const C_0086DC28&, s32);
extern "C" void func_001F9D70(M*, const C_0086DC28&);
extern "C" void func_0099CBA0(S* s) {
    func_001FA490(&s->u10, s->u0);
    C_0086DC28 pos = func_001F9D00(s->u0);
    C_0086DC28 dir = func_001F9CF0(s->u0);
    C_0086DC28 a = func_009865F0(pos, func_009865D0(dir, 10.0f));
    C_0086DC28 b = func_009865E0(a, func_009865D0(dir, 20.0f));
    C_0086DC28 hit;
    C_0086DC28 nrm;
    func_00201E90(s->u98, &hit, &nrm, a, b, D_00872FAC);
    C_0086DC28 p = func_009865F0(hit, func_009865D0(nrm, 2.2f));
    func_001F9D70(&s->u10, p);
}
