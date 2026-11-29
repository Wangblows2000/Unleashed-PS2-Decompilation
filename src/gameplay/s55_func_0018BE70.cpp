#include "common.h"
extern "C" s32 func_00167510(s32 a, s32* p, f32* q, s32 c);
extern "C" f32 func_00167660(s32 a);
extern "C" void func_00183F10(void* a);
extern "C" f32 func_001F93A0(void* a);
extern f32 D_00872E4C;
struct S { char p[0x114]; s32 h; char q[0x190 - 0x118]; char sub[0x464 - 0x190]; u8 flag; };
extern "C" f32 func_0018BE70(S* s) {
    s32 p1; f32 q1; f32 a;
    if (func_00167510(s->h, &p1, &q1, 0x4F)) a = q1 * func_00167660(p1);
    else a = D_00872E4C;
    s32 p2; f32 q2; f32 b;
    if (func_00167510(s->h, &p2, &q2, 0x50)) b = q2 * func_00167660(p2);
    else b = D_00872E4C;
    if (s->flag) func_00183F10(s);
    f32 c = func_001F93A0(s->sub + 0) / b;
    f32 d;
    if (1.0f < c) d = 1.0f; else d = c;
    s32 p3; f32 q3; f32 e;
    if (func_00167510(s->h, &p3, &q3, 0x51)) e = q3 * func_00167660(p3);
    else e = D_00872E4C;
    return a + d * e;
}
