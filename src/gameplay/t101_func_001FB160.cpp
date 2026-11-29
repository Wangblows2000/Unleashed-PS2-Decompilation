#include "common.h"
struct Obj { char pad0[0x54]; char* sub; char pad1[0x98-0x58]; char lk[1]; };
struct Src { Obj* o; };
extern "C" void func_005F38B0(void*);
extern "C" void func_005F38C0(void*);
extern "C" void func_0054A410(void*);
extern "C" void func_0054A4D0(void*);
struct G1 { Obj* p; G1(Src* a) { Obj* q = a->o; p = q; if (q) func_005F38B0(q); } ~G1() { Obj* q = p; if (q) func_005F38C0(q); } };
struct G2 { Obj* o; G2(Src* a) { Obj* q = a->o; o = q; if (q) { func_0054A410(q->lk); func_0054A410(q->sub + 8); } } ~G2() { Obj* q = o; if (q) { func_0054A4D0(q->sub + 8); func_0054A4D0(q->lk); } } };
struct V4;
extern "C" void func_001F17B0(V4*, const V4*);
extern "C" void func_001F1770(V4*, const V4*);
struct V4 {
    f32 v[4];
    V4(const V4& o) { func_001F17B0(this, &o); }
    V4& operator=(const V4& o) { func_001F1770(this, &o); return *this; }
};
struct Xf;
extern "C" void func_001F1800(Xf*);
extern "C" void func_001F17F0(void*);
extern "C" const V4* func_001F17E0(const Xf*, s32);
extern "C" V4* func_001F17A0(Xf*, s32);
struct M3 { char b[0x30]; M3() { func_001F1800((Xf*)this); } };
struct T4 { char b[0x10]; T4() { func_001F17F0(this); } };
struct Xf {
    M3 m;
    T4 t;
    Xf(const Xf& s);
};
struct W { char p0[8]; Src s; char pC[0x94]; Xf xA0; };
struct T { char p0[0x24]; W* f24; };
struct P16 { f32 v[4]; };
extern "C" P16 func_001F1240(s32);
extern "C" void func_0054CCD0(Xf*, const P16&);
extern "C" void func_005DAD30(W*, Xf*);
static inline void cp(Xf& d, const Xf& s) {
    V4 r0(*func_001F17E0(&s, 0));
    V4 r1(*func_001F17E0(&s, 1));
    V4 r2(*func_001F17E0(&s, 2));
    V4 r3(*func_001F17E0(&s, 3));
    *func_001F17A0(&d, 0) = r0;
    *func_001F17A0(&d, 1) = r1;
    *func_001F17A0(&d, 2) = r2;
    *func_001F17A0(&d, 3) = r3;
}
inline Xf::Xf(const Xf& s) { cp(*this, s); }
extern "C" void func_001FB160(T* t, s32 a) {
    G1 g1(&t->f24->s);
    G2 g2(&t->f24->s);
    Xf x(t->f24->xA0);
    func_0054CCD0(&x, func_001F1240(a));
    func_005DAD30(t->f24, &x);
}
