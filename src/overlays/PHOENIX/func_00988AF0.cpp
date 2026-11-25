#include "common.h"
struct P { f32 a; f32 b; };
struct T { u8 p0[0xA64]; f32 unkA64; f32 unkA68; u8 p1[0xBCC - 0xA6C]; s32 unkBCC; u8 p2[0xC10 - 0xBD0]; s32 unkC10; u8 p3[0xE00 - 0xC14]; P unkE00[4]; };
extern "C" void func_00988AF0(T* s) {
    s->unkA64 = s->unkBCC == 0 ? s->unkE00[s->unkC10].a : s->unkE00[s->unkC10].b;
    s->unkA68 = s->unkA64 / 2.5f;
}
