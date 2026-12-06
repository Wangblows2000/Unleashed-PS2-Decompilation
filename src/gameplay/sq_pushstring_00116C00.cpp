#include "common.h"
class R { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); int rc; };
struct E { int flags; union { f32 f; R* p; } u; };
struct T { char pad[0x80]; int k; };
extern "C" R* func_0013EB80(int k);
extern "C" void SQVM_Push(T* t, E* s);
extern E D_00872DC0;
extern "C" void sq_pushstring(T* t, int a) {
    if (a) {
        E e;
        e.u.p = func_0013EB80(t->k);
        e.flags = 0x8000010;
        if (e.flags & 0x8000000) e.u.p->rc++;
        SQVM_Push(t, &e);
        if (e.flags & 0x8000000) { if (--e.u.p->rc == 0) e.u.p->v1(); }
    } else {
        SQVM_Push(t, &D_00872DC0);
    }
}
/* sq_pushstring was func_00116C00 (address 0x00116C00); evidence: analysis/naming/names.csv */
