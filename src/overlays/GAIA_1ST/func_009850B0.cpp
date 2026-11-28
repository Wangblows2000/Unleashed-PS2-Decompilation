#include "common.h"
struct S { u8 p0[0xA9C]; u8 uA9C[1]; };
struct T { u8 p0[0xC8]; f32 fC8; u8 p1[0xED8 - 0xCC]; void* pED8; u8 p2[0x105C - 0xEDC]; s32 w105C; };
extern "C" void func_009850B0(T* s) {
    f32 f = s->fC8;
    if (f == 100.0f) s->w105C = 0;
    else if (f < 100.0f && f >= 75.0f) s->w105C = 1;
    else if (f < 75.0f && f >= 50.0f) s->w105C = 2;
    else s->w105C = 3;
    s->pED8 = (u8*)s + s->w105C * 228 + 0xA9C;
}
