#include "common.h"
extern u8 D_00873574;
extern "C" void* func_00364F90();
extern "C" int func_003654E0(void*);
extern "C" void func_00467530(void*);
extern "C" void func_002178B0(void*, void*);
extern "C" void func_00217920(void*, void*);
extern "C" void func_003E47C0(void*);
extern "C" u8 D_007F4A78[];
extern "C" u8 D_007F4A68[];
struct T { char pad4[0x4FC]; char sub[4]; char pad5[0x8E4 - 0x500]; int a8E4; int a8E8; char pad1[0x90C - 0x8EC]; int a90C; int a910; char pad2[4]; int a918; char pad3[0x92C - 0x91C]; int a92C; };
extern "C" void func_003DF100(T* t) {
    int x = func_003654E0(func_00364F90());
    t->a8E4 = t->a90C;
    switch (x) {
    case 0x26: t->a90C = 0; break;
    case 0x27: t->a90C = 3; break;
    case 0x28: t->a90C = 1; break;
    case 0x29: t->a90C = 5; break;
    case 0x2A: t->a90C = 6; break;
    case 0x2B: t->a90C = 4; break;
    case 0x2C: t->a90C = 2; break;
    case 0x2D: t->a90C = 7; break;
    }
    if (D_00873574) func_00467530(t);
    t->a918 = 0;
    t->a8E8 = t->a910;
    t->a910 = 0;
    func_002178B0((char*)t + 0x4FC, D_007F4A78);
    func_003E47C0(t);
    if (t->a92C < 5) func_002178B0(t->sub, D_007F4A68);
    else func_00217920(t->sub, D_007F4A68);
}
