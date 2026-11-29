#include "common.h"
extern "C" void func_002C1F60(void*, int, int, int);
extern "C" void* func_000E7FB0();
extern "C" void* func_000E7FA0(void*);
extern "C" void func_002C1070(void*, void*, int, int);
struct S { int w0, w1, w2, w3, w4, w5; };
struct T { char p[0x190]; int f190, f194, f198; };
extern "C" void func_002C1560(T* t) {
    if (t->f190) {
        S a, b;
        func_002C1F60(t, 1, 0x96, 0);
        a.w1 = 3; a.w3 = 0; a.w2 = 2; a.w4 = 0; a.w5 = 0;
        func_002C1070(func_000E7FA0(func_000E7FB0()), &a, 2, 0x5A);
        b.w1 = 1; b.w3 = 0; b.w2 = 4; b.w4 = 0x1C2; b.w5 = 0;
        func_002C1070(func_000E7FA0(func_000E7FB0()), &b, 2, 0x5A);
        t->f190 = 0;
        t->f198 = t->f194;
        t->f194 = -1;
    }
}
