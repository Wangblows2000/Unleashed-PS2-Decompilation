#include "common.h"
extern "C" void __dla__FPv_thunk_Forward(void*, int);
struct T { char pad[0x14]; void* p14; int n18; char pad2[0x20-0x1C]; int n20; void* p24; char pad3[0x2C-0x28]; void* p2c; };
extern "C" void func_0015C020(T* t) {
    if (t) {
        if (t->p14) __dla__FPv_thunk_Forward(t->p14, t->n18 << 4);
        if (t->p2c) __dla__FPv_thunk_Forward(t->p2c, 0xD0);
        if (t->p24) __dla__FPv_thunk_Forward(t->p24, t->n20 << 3);
        __dla__FPv_thunk_Forward(t, 0x34);
    }
}
