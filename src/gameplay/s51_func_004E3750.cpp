#include "common.h"
extern "C" int func_004E3800(void*, int);
extern "C" void func_004E3A20(void*, int);
extern "C" int func_004E37D0(void*, int);
extern "C" void func_004E39E0(void*, int);
struct S { char p[8]; int a; int b; f32 f; };
extern "C" void func_004E3750(S* s) {
    if (func_004E3800(s, 0x80000)) {
        func_004E3A20(s, 1); s->f = s->f + 1.5f;
    } else if (func_004E37D0(s, s->b)) {
        func_004E39E0(s, 1);
    }
}
