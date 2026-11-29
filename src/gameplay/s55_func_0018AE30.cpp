#include "common.h"
extern "C" s32 func_00167510(s32 a, s32* p, f32* q, s32 c);
extern "C" f32 func_00167660(s32 a);
extern "C" f32 func_0018B3B0(void* a, f32 f);
extern "C" f32 func_0018AF10(void* a);
extern f32 D_00872E4C;
struct S { char p[0x114]; s32 h; char q[0x3B8 - 0x118]; s32 n; f32* arr; };
extern "C" f32 func_0018AE30(S* s) {
    if (s->n == 0) {
        s32 p1; f32 q1; f32 a;
        if (func_00167510(s->h, &p1, &q1, 0x44)) a = q1 * func_00167660(p1);
        else a = D_00872E4C;
        f32 lo = func_0018B3B0(s, a);
        s32 p2; f32 q2; f32 b;
        if (func_00167510(s->h, &p2, &q2, 0x43)) b = q2 * func_00167660(p2);
        else b = D_00872E4C;
        f32 hi = func_0018B3B0(s, b);
        f32 r = func_0018AF10(s);
        return lo + r * (hi - lo);
    }
    s32 j = *(volatile s32*)&s->n; j <<= 2; return *(f32*)((u8*)s->arr + j - 4);
}
