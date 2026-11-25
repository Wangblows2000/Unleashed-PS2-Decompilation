#include "common.h"
struct T { u8 p0[0xA84]; s32 unkA84; u8 p1[0xAD0 - 0xA88]; s32 unkAD0; u8 p2[0xBB8 - 0xAD4]; s32 unkBB8; s32 unkBBC; s32 unkBC0; };
extern "C" void func_0098D9A0(T* s) {
    s->unkBBC = 0;
    s->unkBB8 = 0;
    s->unkA84 = 0;
    s->unkBC0 = 0;
    s->unkAD0 = 0;
}
