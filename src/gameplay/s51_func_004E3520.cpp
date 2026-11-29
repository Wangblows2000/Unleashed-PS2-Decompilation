#include "common.h"
extern "C" int func_004E3800(void*, int);
extern "C" void func_004E3A20(void*, int);
extern "C" int func_004E37D0(void*, int);
extern "C" void func_004E39E0(void*, int);
extern f32 D_00870268;
struct S { char p[8]; int a; int b; f32 f; };
extern "C" void func_004E3520(S* s) {
    if (func_004E3800(s, 0x8000)) {
        func_004E3A20(s, 1); s->f = s->f + D_00870268;
    } else if (func_004E37D0(s, s->b)) {
        func_004E39E0(s, 1);
    }
}
