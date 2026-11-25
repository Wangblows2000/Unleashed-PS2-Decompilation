#include "common.h"
struct P { f32 a; f32 b; };
struct T { u8 p0[0xA04]; s32 unkA04; u8 p1[0xC10 - 0xA08]; s32 unkC10; u8 p2[0xE18 - 0xC14]; P unkE18[4]; };
extern "C" f32 func_00988DD0(T* s) {
    if (s->unkA04 == 2) return s->unkE18[s->unkC10].a;
    return s->unkE18[s->unkC10].b;
}
