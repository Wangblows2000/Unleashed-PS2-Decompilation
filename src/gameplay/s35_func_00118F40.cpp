#include "common.h"
class R { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); int rc; };
struct E { int flags; union { f32 f; R* p; } u; };
struct T { char pad[0x38]; int flags; union { f32 f; R* p; } u; };
extern "C" E* func_00157770(T* t, int i);
extern "C" void func_00157540(T* t);
extern "C" s32 func_0011AB80(T* t, char* s);
extern "C" char D_007AABB8[];
extern "C" s32 func_00118F40(T* t) {
    E s = *func_00157770(t, -1);
    if (s.flags == 0xA000020 || s.flags == 0x1000001) {
        f32 of = t->u.f;
        int old = t->flags;
        f32 nf = s.u.f;
        t->u.f = nf;
        int nfl = s.flags;
        t->flags = nfl;
        if (nfl & 0x8000000) t->u.p->rc++;
        if (old & 0x8000000) { R* r = (R*)*(R**)&of; if (--r->rc == 0) r->v1(); }
        func_00157540(t);
        return 0;
    }
    return func_0011AB80(t, D_007AABB8);
}
