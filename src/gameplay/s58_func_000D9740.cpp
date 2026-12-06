#include "common.h"
struct P { char pad[0x28]; int f28; };
struct Bt { int f0; int f4; char pad[0xFC]; int f104; int f108; f32 f10C; };
struct Ct { int f0; P* f4; char pad[8]; int f10; int f14; char pad2[0xD8]; int fF0; };
struct D { int f0; int f4; int f8; };
extern D D_0087C190;
extern char D_0087C1E0[];
extern "C" void Matrix4_Multiply(void*, void*, int);
extern "C" int func_00516B50(int, f32, int, void*);
extern "C" void func_0051E430(int, int, int);
extern "C" int func_000DB470(Bt*, int, Ct*);
extern "C" void func_005293C0(int, int, int, void*);
extern "C" void func_0051D960(int, int, P*, int, void*, void*, int);
extern "C" void func_0052CA90(int, int, int, int, int);
extern "C" void func_005239A0(int, int, int, int, int);
extern "C" void func_000D9740(int a, Bt* b, Ct* c, int d, int e, int f) {
    char loc[0x40];
    D* g = &D_0087C190;
    Matrix4_Multiply(loc, D_0087C1E0, a);
    bool ok = (func_00516B50(b->f4, b->f10C, b->f104, loc) ^ 1) != 0; if (ok) {
        func_0051E430(c->f14, c->f4->f28, 0);
        if (f) {
            if (func_000DB470(b, g->f8, c)) func_005293C0(c->f10, b->f4, g->f8, loc);
            else func_0051D960(c->f10, c->f14, c->f4, c->fF0, loc, g, 1);
        }
        int z = c->f14;
        int y = c->f10;
        int x = b->f4;
        if (e & ~2) func_0052CA90(x, y, z, d, e);
        else func_005239A0(x, y, z, d, e);
    }
}
