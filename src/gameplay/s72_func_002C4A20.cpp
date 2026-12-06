#include "common.h"
extern "C" void func_002C4B20();
extern "C" void func_002C4AD0();
extern "C" void __construct_array(void*, void*, void*, int, int);
struct E { int a; char p[4]; s16 h; char q[0x3C - 10]; };
struct T { u8 b0, b1, b2, b3, b4, b5, b6; char p0[0x14 - 7]; int f14, f18; char p1[0x24 - 0x1C]; int f24; E e[0x30]; };
extern "C" T* func_002C4A20(T* t) {
    __construct_array(&t->e[0], (void*)func_002C4B20, (void*)func_002C4AD0, 0x3C, 0x30);
    t->b0 = 0; t->b2 = 0; t->b3 = 1; t->b4 = 0; t->b5 = 100; t->b6 = 0; t->b1 = 100;
    for (int i = 0; i < 0x30; i++) { t->e[i].a = i; t->e[i].h = 0; }
    t->f14 = -1; t->f18 = 0; t->f24 = 10;
    return t;
}
