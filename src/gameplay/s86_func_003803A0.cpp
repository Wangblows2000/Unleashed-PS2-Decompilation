#include "common.h"
struct A { char p0[0x9FC]; f32 f9fc; char pa00[0x34]; int a34; int a38; char pa3c[0xC4]; f32 b00; char pb04[0x20]; int b24; };
extern f32 D_0087006C;
extern "C" int func_00380570(A*, int, int);
extern "C" int func_00278A50(A*);
extern "C" void func_0037E400(A*, const char*);
extern char D_007ECE78[];
extern "C" void func_003803A0(A* a, f32 t) {
    if (a->a34) {
        if (a->b24 == -1) a->b24 = func_00380570(a, 0x23FAE, 0);
        if (func_00278A50(a)) {
            a->b00 = a->b00 + D_0087006C * t;
        } else {
            f32 v = a->b00 - D_0087006C * t;
            a->b00 = v;
            if (v < 0.0f) a->b00 = 0.0f;
        }
        if (a->b00 > a->f9fc) {
            if (a->a38 == 0) func_0037E400(a, D_007ECE78);
        }
    }
}
