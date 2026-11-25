#include "common.h"
struct T { u8 p0[0xBC4]; s32 unkBC4; s32 unkBC8; };
extern "C" s32 func_0098B060(T* s) {
    if (s->unkBC4 == 0) s->unkBC8 = 1;
    else s->unkBC8 = 0;
    return s->unkBC4;
}
