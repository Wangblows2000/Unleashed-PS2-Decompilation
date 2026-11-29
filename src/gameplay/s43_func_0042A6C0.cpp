#include "common.h"
struct It { int a, b, c; };
struct F { int padf[2]; It it; int pad; int* p2; int v2; int o2; int* p1; int v1; int o1; };
extern "C" void func_00109CA0(It*);
extern "C" void* func_00109540(void*, int);
extern "C" void func_001FD0F0(void*, It*, int);
extern "C" void func_00109B10(int*, It*, int*, int**);
extern "C" int func_0042A6C0(void* t) {
    F f;
    func_00109CA0(&f.it);
    func_001FD0F0(func_00109540(t, 0), &f.it, 0);
    if (f.it.a) {
        f.p1 = &f.it.b;
        f.v1 = f.it.c;
        func_00109B10(&f.o1, &f.it, &f.v1, &f.p1);
        return 1;
    } else {
        f.p2 = &f.it.b;
        f.v2 = f.it.c;
        func_00109B10(&f.o2, &f.it, &f.v2, &f.p2);
        return 0;
    }
}
