#include "common.h"
struct Ev { int a, b, c, d, e, f; };
extern "C" void func_002C1EF0(void*, int, int, int);
extern "C" void* func_000E7FB0();
extern "C" void* func_000E7FA0(void*);
extern "C" void func_002C1070(void*, Ev*, int, int);
extern "C" void func_002C16C0(char* self) {
    if (*(int*)(self + 0x19C) != 0) {
        func_002C1EF0(self, 0, 0x5A, 0);
        Ev e;
        e.b = 0; e.c = 0; e.d = 1000; e.e = 0; e.f = 0;
        func_002C1070(func_000E7FA0(func_000E7FB0()), &e, 0, 0x5A);
        *(int*)(self + 0x19C) = 0;
    }
}
