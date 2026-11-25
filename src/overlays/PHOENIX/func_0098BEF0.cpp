#include "common.h"
struct T { u8 p0[0xA60]; f32 unkA60; u8 p1[0xBBC - 0xA64]; s32 unkBBC; s32 unkBC0; };
extern "C" void func_0098BEF0(T* s) {
    s->unkBBC = 0;
    s->unkBC0 = 0;
    s->unkA60 = 7.0f;
}
