#include "common.h"
extern "C" int func_002FB720(void* a, void* b);
extern "C" void func_002FB880(void* a, void* b);
struct Pr { void* p; void* q; };
struct Obj { char pad[0x20]; char m20[0x14]; Pr* arr; };
extern "C" void func_00345C70(Obj* self, void* a1, void* a2) {
    int r;
    int i;
    Pr* e1;
    Pr* e2;
    Pr** pp;
    void* v1;
    void* v2;
    r = func_002FB720(self->m20, a1);
    i = r;
    if (i < 0) i = 0;
    pp = &self->arr;
    e1 = *pp + i;
    e2 = e1;
    v1 = e2->p;
    v2 = v1;
    func_002FB880(v2, a2);
}
