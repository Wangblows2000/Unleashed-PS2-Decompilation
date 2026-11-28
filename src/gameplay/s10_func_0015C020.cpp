#include "common.h"
extern "C" void func_0011C870(void*, int);
struct T { char pad[0x14]; void* p14; int n18; char pad2[0x20-0x1C]; int n20; void* p24; char pad3[0x2C-0x28]; void* p2c; };
extern "C" void func_0015C020(T* t) {
    if (t) {
        if (t->p14) func_0011C870(t->p14, t->n18 << 4);
        if (t->p2c) func_0011C870(t->p2c, 0xD0);
        if (t->p24) func_0011C870(t->p24, t->n20 << 3);
        func_0011C870(t, 0x34);
    }
}
