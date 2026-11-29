#include "common.h"
extern "C" void func_00194480(void*, s32);
struct Obj;
struct Z {};
extern "C" void func_00194770(Obj*, s32*, s32*);
struct Obj {
    s32 a, b;
    Obj(s32* x, s32* y, Z) { func_00194770(this, x, y); }
    ~Obj() { if (b) func_00194480(this, b); }
};
struct P { char pad[0x10]; f32 v; };
struct S { P* p; void* q; };
extern "C" void func_003EDF90(S*);
extern "C" void func_001FD8A0(void*, Obj*, void*, void*, s32);
extern "C" bool func_003EDEC0(S* s, void* a, void* b, f32 v) {
    if (s->p == 0) func_003EDF90(s);
    s->p->v = v;
    s32 t1, t2;
    Obj o(&t1, &t2, Z());
    func_001FD8A0(s->q, &o, a, b, 1);
    bool e = o.a == 0;
    if (e == false) return true;
    return false;
}
