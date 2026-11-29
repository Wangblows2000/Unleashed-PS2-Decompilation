#include "common.h"
struct F2 { f32 x, y; };
struct S50 { char pad[0xA0]; f32 fA0, fA4, fA8, fAC, fB0, fB4, fB8, fBC, fC0, fC4, fC8, fCC; char pad2[0x174]; u8 b244, b245, b246, b247; char pad3[0x3C]; s8 b284; };
extern f32 D_00872848;
extern f32 D_0087284C;
extern f32 D_00872850;
extern f32 D_00872854;
extern f32 D_00872858;
extern f32 D_0087285C;
extern f32 D_00872860;
extern f32 D_00872864;
extern "C" F2 func_00503FA0(S50* s, f32* a, f32* b, f32* c, f32* d);
extern "C" F2 func_00504100(S50* s, f32* a, f32* b, f32* c, f32* d);
extern "C" void func_00503D20(S50* s) {
    if (s->b284 == 0) return;
    s->fA0 = (f32)(u32)s->b246 / 128.0f - 1.0f;
    s->fA4 = (f32)(u32)s->b247 / 128.0f - 1.0f;
    const F2& a = func_00503FA0(s, &s->fA0, &s->fA4, &D_00872848, &D_0087284C);
    s->fA8 = a.x;
    s->fAC = a.y;
    const F2& b = func_00504100(s, &s->fA0, &s->fA4, &D_00872850, &D_00872854);
    s->fB0 = b.x;
    s->fB4 = b.y;
    s->fA4 = -s->fA4;
    s->fAC = -s->fAC;
    s->fB4 = -s->fB4;
    s->fB8 = (f32)(u32)s->b244 / 128.0f - 1.0f;
    s->fBC = (f32)(u32)s->b245 / 128.0f - 1.0f;
    const F2& c = func_00503FA0(s, &s->fB8, &s->fBC, &D_00872858, &D_0087285C);
    s->fC0 = c.x;
    s->fC4 = c.y;
    const F2& d = func_00504100(s, &s->fB8, &s->fBC, &D_00872860, &D_00872864);
    s->fC8 = d.x;
    s->fCC = d.y;
    s->fBC = -s->fA4;
    s->fC4 = -s->fAC;
    s->fCC = -s->fB4;
}
