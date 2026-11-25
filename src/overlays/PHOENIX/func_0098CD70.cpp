#include "common.h"
struct T { u8 p0[0xA84]; s32 unkA84; u8 p1[0xBB8 - 0xA88]; s32 unkBB8; s32 unkBBC; s32 unkBC0; };
extern "C" void func_0098CD70(T* s) {
    s->unkBBC = 0;
    s->unkBB8 = 0;
    s->unkA84 = 0;
    s->unkBC0 = 0;
}
