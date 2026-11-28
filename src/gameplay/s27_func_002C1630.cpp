#include "common.h"
struct Ev { int a, b, c, d, e, f; };
extern "C" void func_002C1300(void*);
extern "C" void func_002C1EF0(void*, int, int, int);
extern "C" void* func_000E7FB0();
extern "C" void* func_000E7FA0(void*);
extern "C" void func_002C1140(void*, Ev*);
extern "C" void func_002C1630(char* self) {
    if (*(int*)(self + 0x19C) == 0) {
        func_002C1300(self);
        func_002C1EF0(self, 0, 0xF, 0);
        Ev e;
        e.a = 0x21; e.b = 0; e.c = 0; e.d = 1000; e.e = 0; e.f = 0;
        func_002C1140(func_000E7FA0(func_000E7FB0()), &e);
        *(int*)(self + 0x19C) = 1;
    }
}
