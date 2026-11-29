#include "common.h"
struct P { s32 a, b; };
struct Obj { f32 t; s32 x4, x8, xC, x10, x14, x18; char p1C[0x3C - 0x1C]; s32 x3C; s32 rem() { return x4 - x8; } };
extern "C" void* D_00872F48;
extern "C" s32 func_00680488(void);
extern "C" void* func_001ED970(void* p);
extern "C" void func_003B1E40(void* p, s32 a);
extern "C" void func_0038DD40(Obj* o, s32 b);
extern "C" void func_0038DD50(Obj* o, s32 n);
extern "C" s32 func_0038D8D0(Obj* o, s32 v);
extern "C" void func_003B1D70(void* p, s32 d);
extern "C" void func_003B1F00(void* p);
extern "C" void func_003B1C20(void* p);
extern "C" void func_003B1B50(void* p);
extern "C" void func_0038DB60(Obj* o, f32 dt) {
    if (o->xC == 0 && o->x10 != 0 && o->x3C != 0) {
        P tab[4] = { { 0, 5 }, { 1, 6 }, { 2, 2 }, { 3, 1 } };
        P* e = &tab[func_00680488() % 4];
        func_003B1E40(func_001ED970(D_00872F48), e->a);
        func_0038DD40(o, e->b);
        func_0038DD50(o, 0);
    }
    if (o->x18 != 0) return;
    s32 v = o->x14;
    if (v == 0) return;
    s32 st = func_0038D8D0(o, v);
    if (st == 1) {
        s32 d = o->rem();
        if (o->x3C == 0 && d > 1) func_003B1D70(func_001ED970(D_00872F48), d);
        func_003B1F00(func_001ED970(D_00872F48));
        o->x8++;
        if (o->rem() == 0) {
            func_003B1C20(func_001ED970(D_00872F48));
            func_0038DD50(o, 1);
            o->x18 = 1;
        } else {
            func_0038DD50(o, 1);
            o->xC = 0;
        }
    } else if (st == 2) {
        func_003B1B50(func_001ED970(D_00872F48));
        func_0038DD50(o, 2);
        o->x18 = 2;
    }
    o->t += dt;
}
