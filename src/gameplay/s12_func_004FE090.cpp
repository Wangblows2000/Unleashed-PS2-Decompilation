#include "common.h"
struct It { int a; };
extern "C" void func_004FE0E0(It* o, void* a, void* b, void* c);
struct S12P { char pad[0xC]; int fc; int f10; int f14; };
struct L2 { int pad; int* p; int v; };
extern "C" void func_004FE090(S12P* s) {
    if (s->fc) {
        It o;
        L2 l;
        l.p = &s->f10;
        l.v = s->f14;
        func_004FE0E0(&o, &s->fc, &l.v, &l.p);
    }
}
