#include "common.h"
struct S { char pad0[0x210]; int w210; int a[0x20]; int b[0x20]; int c[0x20]; f32 f[0x20][3]; };
extern "C" void func_00508C60(S* s) {
    s->w210 = 0;
    for (int i = 0; i < 0x20; i++) {
        s->a[i] = -1;
        s->b[i] = 0;
        s->c[i] = 0;
        s->f[i][0] = 1.0f;
        s->f[i][1] = 1.0f;
        s->f[i][2] = 1.0f;
        *(int*)((char*)s + 0x560) = 0;
    }
}
