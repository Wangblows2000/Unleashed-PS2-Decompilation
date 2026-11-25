#include "common.h"
struct T { u8 p0[0xF80]; s32 unkF80[10]; s32 unkFA8[10]; };
extern "C" void func_009859A0(T* s, s32 i, s32 v) {
    if (s->unkF80[i] >= 0) s->unkFA8[i] = v;
}
