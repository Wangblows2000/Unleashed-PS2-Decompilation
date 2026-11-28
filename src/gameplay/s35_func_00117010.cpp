#include "common.h"
class R { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); int rc; };
struct E { int flags; union { f32 f; R* p; } u; };
struct T { char pad[0x80]; int k; };
extern "C" R* func_0013EAD0(int n);
extern "C" void func_0014ADD0(R* o, int a, int b);
extern "C" void func_001576B0(T* t, E* s);
extern "C" void func_00117010(T* t) {
    int k = t->k;
    R* o = func_0013EAD0(0x2C);
    int fl = 0xA000020;
    if (o) {
        func_0014ADD0(o, k, 0);
    }
    *(s32*)((char*)o + 0x18) = 0;
    E e;
    e.flags = fl;
    e.u.p = o;
    if (e.flags & 0x8000000) e.u.p->rc++;
    func_001576B0(t, &e);
    if (e.flags & 0x8000000) { if (--e.u.p->rc == 0) e.u.p->v1(); }
}
