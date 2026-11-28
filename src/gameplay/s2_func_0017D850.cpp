#include "common.h"
struct V { s32 p0; s32 p4; s32 p8; };
struct W { s32 p0; s32 n; char* b; };
struct A {};
extern "C" void func_0017D8A0(V* d, char* b, char* e, A a);
extern "C" V* func_0017D850(V* self, W* o) {
    A a;
    self->p0 = 0;
    self->p4 = 0;
    self->p8 = 0;
    func_0017D8A0(self, o->b, o->b + o->n * 4, a);
    return self;
}
