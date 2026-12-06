#include "common.h"
struct Bt { int f0; int f4; char pad[8]; int f10; int f14; int f18; int f1C; };
struct D { int f0; int f4; int f8; };
extern D D_0087C190;
extern char D_0087C1E0[];
extern "C" void Matrix4_Multiply(void*, void*, int);
extern "C" int func_005169E0(int, void*);
extern "C" int func_003D7D90(Bt*);
extern "C" void func_0051E430(int, int, int);
extern "C" void func_0051D960(int, int, int, int, void*, void*, int);
extern "C" void func_00518E40(int, int, int, void*, void*, int);
extern "C" void func_005316A0(int, int, int, int, int);
extern "C" void func_0052CA90(int, int, int, int, int);
extern "C" void func_005239A0(int, int, int, int, int);
extern "C" void func_000D9DD0(int a, Bt* b, int c, int e) {
    char loc[0x40];
    D* g = &D_0087C190;
    Matrix4_Multiply(loc, D_0087C1E0, a);
    if (func_005169E0(b->f4, loc) != 1) {
        int t = b->f14;
        func_0051E430(t, func_003D7D90(b), 0);
        if (b->f18) func_0051D960(b->f10, b->f14, b->f4, b->f18, loc, g, 1);
        else func_00518E40(b->f10, b->f14, b->f4, loc, g, 1);
        if (b->f1C) func_005316A0(b->f1C, b->f10, b->f14, c, e);
        else {
            int z = b->f14;
            int y = b->f10;
            int x = b->f4;
            if (e & ~2) func_0052CA90(x, y, z, c, e);
            else func_005239A0(x, y, z, c, e);
        }
    }
}
