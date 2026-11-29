#include "common.h"
class UnkVirt_001633B0 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void* v9();
};
struct Nd { char pad[4]; Nd* next; UnkVirt_001633B0* obj; };
struct It { char* p; };
struct Obj { char pad[0x20]; s32 on; char head[8]; char* end; };
extern "C" void func_001660F0(It* it);
extern "C" s32 func_001659E0(void* a, s32 k);
extern "C" void func_001634B0(Obj* s, char* e, f32 x, Nd** v);
extern "C" void func_001633B0(Obj* s, s32 key, f32 x) {
    It it;
    Nd* n;
    It b, a, c;
    for (it.p = s->head; it.p != s->end; func_001660F0(&it)) {
        a.p = it.p;
        func_001660F0(&a);
        for (n = *(Nd**)(a.p + 0x18); c.p = it.p, func_001660F0(&c), n != (Nd*)(c.p + 0x14); n = n->next) {
            if (func_001659E0(n->obj->v9(), key)) {
                b.p = it.p;
                func_001660F0(&b);
                func_001634B0(s, b.p + 0x10, x, &n);
                return;
            }
        }
    }
}
