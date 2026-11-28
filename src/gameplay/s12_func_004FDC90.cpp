#include "common.h"
struct It { int a; };
extern "C" void func_004FE1F0(It* o, void* a, void* b, void* c);
struct S12P { char pad[8]; int f8; int fc; int f10; };
extern "C" void func_004FDC90(S12P* s, int a, int b) {
    if (s->f8 != -0x6E) {
        It o;
        int x[2]; x[0] = a; x[1] = b;
        int* p = &s->f10;
        func_004FE1F0(&o, &s->fc, &p, x);
    }
}
