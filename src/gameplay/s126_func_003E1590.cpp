#include "common.h"
extern "C" int func_003E1CC0(void*);
extern "C" int func_003E1720(void*, int, int);
extern "C" void func_002178B0(void*, void*);
extern "C" void func_00218350(void*, void*, int);
extern "C" void func_002191E0(void*, void*, f32, f32, f32, f32);
extern "C" void func_00218A70(void*, void*, void*, int);
extern "C" u8 D_007F4BA0[];
extern "C" u8 D_007F4BB0[];
extern "C" u8 D_007F4BC8[];
struct T { char pad0[0x4FC]; char sub[4]; char pad1[0x90C - 0x500]; int a90C; };
extern "C" void func_003E1590(T* t) {
    if (func_003E1CC0(t)) {
        int arr[8] = { 4, 0, 6, 3, 2, 5, 1, 7 };
        int s1 = t->a90C;
        int s2 = func_003E1720(t, s1, 0);
        s1 = func_003E1720(t, s1, 1);
        if (s2 >= 0) {
            func_00218A70(t->sub, D_007F4BA0, D_007F4BC8, arr[s2]);
        } else {
            func_002178B0(t->sub, D_007F4BA0);
            func_00218350(t->sub, D_007F4BA0, 0);
            func_002191E0(t->sub, D_007F4BA0, 1.0f, 1.0f, 1.0f, 0.0f);
        }
        if (s1 >= 0) {
            func_00218A70(t->sub, D_007F4BB0, D_007F4BC8, arr[s1]);
        } else {
            func_002178B0(t->sub, D_007F4BB0);
            func_00218350(t->sub, D_007F4BB0, 0);
            func_002191E0(t->sub, D_007F4BB0, 1.0f, 1.0f, 1.0f, 0.0f);
        }
    }
}
