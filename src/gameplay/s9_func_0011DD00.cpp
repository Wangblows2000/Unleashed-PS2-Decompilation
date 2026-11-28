#include "common.h"
struct P { char pad[0x18]; char* arr; s32 n; };
struct E { char pad[4]; P* p; };
struct T { char pad[0x34]; s32 i; };
extern char D_007AAFF0[];
extern "C" E* func_00157790(T* t, s32 i);
extern "C" void func_001576B0(T* t, void* a);
extern "C" s32 func_0011AB80(T* t, void* s);
extern "C" s32 func_0011DD00(T* t) {
    P* p = func_00157790(t, t->i)->p;
    if (p->n > 0) {
        func_001576B0(t, p->arr + (p->n - 1) * 8);
        return 1;
    }
    return func_0011AB80(t, D_007AAFF0);
}
