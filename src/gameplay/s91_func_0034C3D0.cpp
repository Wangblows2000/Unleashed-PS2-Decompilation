#include "common.h"
struct V91 { char pad[4]; int n; char* p; };
extern "C" void func_00341E70(char* o, int f);
extern "C" void func_0034C3D0(V91* self) {
    char** pp = &self->p;
    char* b = *pp;
    char* e = b + self->n * 0x50;
    goto test;
body:
    e -= 0x50;
    {
        char* o = e;
        V91* a = self;
        V91* c = a;
        func_00341E70(o, -1);
        (void)c;
    }
test:
    if (e > b) goto body;
    self->n = 0;
}
