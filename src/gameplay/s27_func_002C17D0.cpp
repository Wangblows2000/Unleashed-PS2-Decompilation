#include "common.h"
struct Ev { int a, b, c, d, e, f; };
extern "C" void func_002C1300(void*);
extern "C" void func_002C1FC0(void*, int, int);
extern "C" void func_002C1140(void*, Ev*);
extern "C" void func_002C17D0(void* self, int a, int b) {
    func_002C1300(self);
    func_002C1FC0(self, b, 0);
    Ev e;
    e.a = a; e.b = 0; e.c = 3; e.d = 1000; e.e = 0; e.f = 0;
    func_002C1140(self, &e);
}
