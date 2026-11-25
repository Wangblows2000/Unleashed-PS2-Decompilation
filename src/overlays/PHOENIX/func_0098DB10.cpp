#include "common.h"
struct T { u8 p0[0xA84]; s32 unkA84; u8 p1[0xAD0 - 0xA88]; s32 unkAD0; u8 p2[0xB30 - 0xAD4]; f32 unkB30; u8 p3[0xBB8 - 0xB34]; s32 unkBB8; s32 unkBBC; s32 unkBC0; };
extern "C" void func_0098DB10(T* s) {
    s->unkBBC = 0;
    s->unkBB8 = 0;
    s->unkA84 = 0;
    s->unkBC0 = 0;
    s->unkAD0 = 0;
    s->unkB30 = 20.0f;
}
