#include "common.h"
struct Ev { int a, b, c, d, e, f; };
extern "C" void func_002C1300(void*);
extern "C" void func_002C1FC0(void*, int, int);
extern "C" void func_002C1140(void*, Ev*);
extern "C" void func_002C1740(void* self, int k) {
    func_002C1300(self);
    func_002C1FC0(self, 6, 0);
    Ev e;
    e.b = 0; e.c = 3; e.d = 1000; e.e = 0; e.f = 0;
    if (k == 0) e.a = 0x4B;
    else if (k == 1) e.a = 0x4C;
    func_002C1140(self, &e);
}
