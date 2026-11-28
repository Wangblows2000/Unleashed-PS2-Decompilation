#include "common.h"
struct A { char pad[0x1C]; s32 v; };
struct B { char pad[0x24]; A* a; };
struct E { char pad[4]; B* b; };
struct T { char pad[0x34]; s32 i; };
extern "C" E* func_00157790(T* t, s32 i);
extern "C" void* func_001164D0(T* t, s32 n);
extern "C" void func_0011C7D0(void* a, T* t, s32 k);
extern "C" s32 func_0011CE80(T* t) {
    E* e = func_00157790(t, t->i + 1);
    s32 n = e->b->a->v * 2 + 2;
    s32 m = (n < 12) ? 12 : n;
    func_0011C7D0(func_001164D0(t, m), t, -2);
    return 1;
}
