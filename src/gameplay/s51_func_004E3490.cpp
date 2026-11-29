#include "common.h"
extern "C" int func_004E3800(void*, int);
extern "C" void func_004E3A20(void*, int);
extern "C" int func_004E37D0(void*, int);
extern "C" void func_004E39E0(void*, int);
extern f32 D_008701B4;
struct S { char p[8]; int a; int b; f32 f; char q[8]; int c; };
extern "C" void func_004E3490(S* s) {
    if (func_004E3800(s, 0x800)) {
        int n = s->c + 1;
        s->c = n;
        if (n < 3) { s->a = 0; }
        else { func_004E3A20(s, 1); s->f = s->f + D_008701B4; }
    } else if (func_004E37D0(s, s->b)) {
        func_004E39E0(s, 1);
    }
}
