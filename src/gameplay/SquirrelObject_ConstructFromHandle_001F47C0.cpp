#include "common.h"
extern "C" int D_00872F70;
extern "C" char D_0084F410[];
extern "C" void func_00116B70(int, void*);
struct P { int a; f32 b; };
struct T { void* vt; int a; f32 b; };
extern "C" T* SquirrelObject_ConstructFromHandle(T* t, P p) {
    t->vt = D_0084F410;
    t->a = p.a;
    t->b = p.b;
    func_00116B70(D_00872F70, &t->a);
    return t;
}
/* SquirrelObject_ConstructFromHandle was func_001F47C0 (address 0x001F47C0); evidence: analysis/naming/names.csv */
