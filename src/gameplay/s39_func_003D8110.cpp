#include "common.h"
struct P { int p0; int f4; int p8; int pC; int p10; int p14; int f18; };
struct O { char p0[4]; P* f4; char p8[4]; int fC; int f10; char p14[6]; u16 f1A; f32 f1C; f32 f20; f32 f24; };
extern "C" int func_003D8540(O*);
extern "C" void func_0051D590(int, f32, int, int);
extern "C" int func_003D7D90(P*);
extern "C" void func_0051DA10(f32, int, int, int, int);
extern "C" void func_003D8110(O* s) {
    s->f24 += s->f20;
    f32 v = s->f24;
    if (!(v < 1.0f)) { s->f24 = 1.0f; s->f1A &= 0xFFF7; }
    int a = s->f4->f4;
    func_0051D590(s->f10, s->f1C, a, func_003D8540(s));
    int b = s->f4->f18;
    func_0051DA10(s->f24, b, s->fC, s->f10, func_003D7D90(s->f4));
}
