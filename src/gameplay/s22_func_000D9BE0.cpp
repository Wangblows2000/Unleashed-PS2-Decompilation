#include "common.h"
struct Obj { int f0; int f4; int pad[2]; int f10; int f14; char pad2[0xD8]; int fF0; };
struct Z { u32 d[16]; };
struct K { int f0, f4, f8; };
extern "C" void Matrix4_Multiply(Z*, void*, int);
extern "C" void func_0051E430(int, int, int);
extern "C" int func_0039C490(int, int, Obj*);
extern "C" void func_005293C0(int, int, int, Z*);
extern "C" void func_0051D960(int, int, int, int, Z*, void*, int);
extern "C" void func_005316A0(int, int, int, int, int);
extern "C" u8 D_0087C1E0[];
extern "C" K D_0087C190;
extern "C" void func_000D9BE0(int a, int b, Obj* o, int* q, int c, int d, int sel) {
    Z z;
    K* k = &D_0087C190;
    Matrix4_Multiply(&z, D_0087C1E0, a);
    func_0051E430(o->f14, *(int*)(o->f4 + 0x28), 0);
    if (sel) {
        if (func_0039C490(b, k->f8, o)) func_005293C0(o->f10, *(int*)(b + 4), k->f8, &z);
        else func_0051D960(o->f10, o->f14, o->f4, o->fF0, &z, k, 1);
    }
    func_005316A0(*q, o->f10, o->f14, c, d);
}
