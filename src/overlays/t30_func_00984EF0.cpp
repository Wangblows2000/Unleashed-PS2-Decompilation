#include "common.h"
struct G { s32 a; s32 b; u8 c; };
struct M594 { u8 p[0x110]; f32 f110; };
struct O {
    u8 p0[0x520]; u8 u520[0x10];
    u8 p1[0x594 - 0x530]; M594* u594;
    u8 p2[0x11A0 - 0x598]; s32 u11A0;
    u8 p3[0x1248 - 0x11A4]; s32 u1248;
};
extern "C" s32 func_002C5D30(s32, const void*, f32, s32, s32);
extern "C" s32 func_002C5C30(s32, s32, s32, s32);
extern G D_0099DE9C[];
#define TWO(A, B) \
    if ((t >= A && s->u1248 == 0) || (t >= B && s->u1248 == 1)) { s->u1248++; fl = 1; }
#define ONE(A) \
    if (t >= A && s->u1248 == 0) { s->u1248++; fl = 1; }
extern "C" void func_00984EF0(O* s) {
    f32 t = s->u594->f110;
    s32 fl = 0;
    switch (s->u11A0) {
    case 0x1D: case 0x23: case 0x22:
        TWO(5.0f, 20.0f)
        break;
    case 0x10:
        TWO(3.0f, 12.0f)
        break;
    case 0x1B:
        TWO(4.0f, 11.0f)
        break;
    case 8:
        ONE(10.0f)
        break;
    case 0xD:
        ONE(20.0f)
        break;
    case 0x14:
        ONE(40.0f)
        break;
    case 5:
        TWO(11.0f, 19.0f)
        break;
    }
    if (fl) {
        G* g = D_0099DE9C;
        if (g != 0) {
            if (g->c) func_002C5D30(g->a, s->u520, 500.0f, 0, 0);
            else func_002C5C30(g->b, 0, 0, 0);
        }
    }
}
