#include "common.h"
struct Obj { int f0; int f4; int pad[3]; int f14; };
struct Z { u32 d[16]; };
extern "C" void Matrix4_Multiply(Z*, void*, int);
extern "C" int func_005169E0(int, Z*);
extern "C" int func_003D7D90(Obj*);
extern "C" void func_0051E430(int, int, int);
extern "C" void func_005325B0(int, int, Z*, int);
extern "C" void func_00532F30(int, Z*, int, int, int);
extern "C" void func_00532A40(int, Z*, int, int, int);
extern "C" u8 D_0087C1E0[];
extern "C" void func_000D9CF0(int a, Obj* o, int c, int d) {
    Z z;
    Matrix4_Multiply(&z, D_0087C1E0, a);
    if (func_005169E0(o->f4, &z) != 1) {
        int h = o->f14;
        int v = func_003D7D90(o);
        func_0051E430(h, v, 0);
        func_005325B0(o->f14, o->f4, &z, 1);
        int p14 = o->f14;
        int p4 = o->f4;
        if (d & ~2) func_00532F30(p4, &z, p14, c, d);
        else func_00532A40(p4, &z, p14, c, d);
    }
}
