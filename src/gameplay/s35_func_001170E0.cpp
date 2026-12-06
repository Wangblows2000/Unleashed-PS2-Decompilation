#include "common.h"
class R { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); int rc; };
struct E { int flags; union { f32 f; R* p; } u; };
struct T { char pad[0x80]; int k; };
extern "C" R* func_0013EAD0(int n);
extern "C" R* func_0010B540(int n, R* o);
extern "C" void SQArray_Construct(R* o, int a, int b);
extern "C" void SQVM_Push(T* t, E* s);
extern "C" void func_001170E0(T* t, int x) {
    int k = t->k;
    R* o = func_0013EAD0(0x24);
    R* q = func_0010B540(0x24, o);
    if (q) SQArray_Construct(q, k, x);
    E e;
    e.flags = 0x8000040;
    e.u.p = o;
    if (e.flags & 0x8000000) e.u.p->rc++;
    SQVM_Push(t, &e);
    if (e.flags & 0x8000000) { if (--e.u.p->rc == 0) e.u.p->v1(); }
}
