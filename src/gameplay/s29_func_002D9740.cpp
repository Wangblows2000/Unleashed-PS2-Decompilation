#include "common.h"
struct T { int p0; };
extern void* D_00873298;
extern "C" void func_002D9810(T*);
extern "C" void func_002D9840(T*);
extern "C" int func_002DB040(void*, int, int, void*, int);
extern "C" int func_002D9740(T* t, int b, int c) {
    void* g = D_00873298;
    if (g) {
        func_002D9810(t);
        if (!func_002DB040(g, b, c, (char*)t + 4, 2)) func_002D9840(t);
    } else {
        func_002D9840(t);
    }
    return 0;
}
