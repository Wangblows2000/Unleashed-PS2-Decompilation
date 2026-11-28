#include "common.h"
class R { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); int rc; };
struct E { int flags; union { f32 f; R* p; } u; };
struct T { char pad[0x34]; int n; };
extern "C" E* func_00157790(T* t, int i);
extern "C" E* func_00157770(T* t, int i);
extern "C" void func_0014D9D0(T* t, E* e, E* r);
extern "C" void func_001576B0(T* t, E* s);
extern "C" void func_001190C0(T* t, int idx) {
    E* e;
    if (idx >= 0) e = func_00157790(t, idx + t->n - 1);
    else e = func_00157770(t, idx);
    E r;
    r.flags = 0x1000001;
    r.u.f = 0.0f;
    func_0014D9D0(t, e, &r);
    func_001576B0(t, &r);
    if (r.flags & 0x8000000) { if (--r.u.p->rc == 0) r.u.p->v1(); }
}
